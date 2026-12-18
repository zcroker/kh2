/*
 * System overview: the disc file loader.
 * What it does in the game: every file the game reads (areas, models, messages, overlays) goes
 * through here. Requests (read, read part, read .bar, read into a reserved buffer, load the gumi
 * index) go on one list; a worker thread reads them from the disc one at a time, picking the
 * request nearest to the drive head, and a task calls each request's callback when it is done.
 * Main class: YS::FILE (GetSize, IsReading, ReadBar). Key functions: YS__FILE__Init, Read,
 * ReadPart, ReadBack/ReadBack_2/ReadBackReserved, ReadBarBack, LoadGumiIndex, Write,
 * ReadThread, walk_requests, file_queue_pick_nearest, bar_relocate.
 * Globals: D_0032b91c (the allocator object: slot 0 allocates, slot 1 frees), ys_file_reserved_buf and
 * ys_file_reserved_buf_end (fixed load buffers, probably overlay areas).
 * Connections: the IDX archive layer (idx_load, idx_read_async/sync, idx_stream_open/close),
 * interrupt enable/disable (DIntr/EIntr). Used by almost every system, e.g. YS::DATABUFF,
 * dk::MapFile, dk::BGSE, title/gumi mode loaders.
 */
#include "file.hpp"

// YS::FILE (0x168218-0x168aa0): the file loader. Requests (read, read part, read bar, load overlay)
// go on one list; a worker thread reads them from the disc one at a time, and a task calls each
// request's callback when its read is done, then frees it.

struct TASK;

// The allocator object (0x32b91c): vtable slot 0 allocates, slot 1 frees.
struct ALLOC;
struct ALLOC_VT {
    void* (*Alloc)(ALLOC*, u32, void*);
    void (*Free)(ALLOC*, void*);
};
struct ALLOC { ALLOC_VT* vt; };

extern "C" {
extern ALLOC* D_0032b91c;
extern u8 ys_file_reserved_buf[];
extern u8 ys_file_reserved_buf_end[];
void DIntr(void);
void EIntr(void);
void func_003058a0(s32);         // FlushCache
u32 idx_get_file_block(const char*);
u32 idx_read_file(const char*, void*);
u32 idx_read_sectors(const char*, void*, u32, u32);
u32 func_001ae4b8(void);
void bar_relocate(void*);
void memset(void*, s32, u32);  // memset
void func_01f1801c(void);
void worker_start(void*, u32, void (*)(void), u32);
void worker_wait_all(void);
void func_00102788(ALLOC*, u32, u32, void (*)(TASK*));
void idx_load(s32);
void idx_load_gumi(void*);
u32 idx_get_file_length(const char*);
u32 func_002ff3fc(const char*);       // strlen
void strcpy(char*, const char*);  // strcpy
void* idx_stream_open(void);
void idx_stream_close(void*);
u32 idx_read_sync(void*, void*, u32);
void idx_read_async(void*, u32, u32, u32, u32);
}

typedef void (*REQ_CB)(void*, u32, u32);

// One request (76 bytes).
struct REQ {
    REQ* next;       // 0
    s32 state;       // 4: 0 waiting, 1 reading, 2 done
    char name[40];   // 8
    s32 mode;        // 48: 0 read, 1 read bar, 2 overlay
    void* buf;       // 52
    REQ_CB cb;       // 56
    u32 arg;         // 60
    u32 size;        // 64: bytes read
    u32 ofs;         // 68
    u16 pad72;
    u16 n;           // 74: sectors to read (0: whole file)
    REQ(u32 m, const char* s);
    static void* operator new(u32 sz, void* ra) { return D_0032b91c->vt->Alloc(D_0032b91c, sz, ra); }
};

struct REQ_LIST {
    REQ* head;
    REQ* tail;
    REQ_LIST() { tail = 0; head = 0; }
    REQ* Next(REQ* p) { if (!p) return head; return p->next; }
};

struct DRIVE { u32 a, b, c, d; };

extern "C" {
DRIVE D_0034d800[4] = {};
}
REQ_LIST D_0034d840;
#define s_list D_0034d840
static u8 s_stack[0x1000] __attribute__((aligned(16)));

extern "C" {

// The waiting request with the lowest disc position.
REQ* file_queue_pick_nearest(void) {
    REQ* best = 0;
    REQ* n = 0;
    u32 bestv = -1;
    DIntr();
    while ((n = s_list.Next(n))) {
        u32 block = idx_get_file_block(n->name);
        if (n->state) continue;
        if (best == 0 || block < bestv) { bestv = block; best = n; }
    }
    EIntr();
    return best;
}

// Reads a whole file into a buffer and returns its size.
u32 YS__FILE__Read(const char* name, void* buf) {
    u32 read_size = idx_read_file(name, buf);
    func_003058a0(0);
    return read_size;
}

// Reads part of a file into a buffer and returns its size.
u32 YS__FILE__ReadPart(const char* name, void* buf, u32 ofs, u16 n) {
    u32 read_size = idx_read_sectors(name, buf, ofs, n);
    func_003058a0(0);
    return read_size;
}

}  // extern "C"

namespace YS {

// Reads a .bar file into a buffer and relocates it.
u32 FILE::ReadBar(const char* name, void* buf) {
    u32 read_size = YS__FILE__Read(name, buf);
    if (read_size) bar_relocate(buf);
    return read_size;
}

}  // namespace YS

extern "C" {

u32 YS__FILE__Write(void) {
    return func_001ae4b8();
}

// Queues a file read into the given buffer with a callback.
void YS__FILE__ReadBack(const char* name, void* buf, REQ_CB cb, u32 arg) {
    REQ* req = new (__builtin_return_address(0)) REQ(0, name);
    req->buf = buf;
    req->cb = cb;
    req->arg = arg;
}

// Queues a file read into a buffer with a callback.
void YS__FILE__ReadBack_2(const char* name, void* buf, u32 ofs, u16 n, REQ_CB cb, u32 arg) {
    REQ* req = new (__builtin_return_address(0)) REQ(0, name);
    req->buf = buf;
    req->cb = cb;
    req->arg = arg;
    req->ofs = ofs;
    req->n = n;
}

// Queues a read of one file from a .bar archive into the given buffer with a callback.
void YS__FILE__ReadBarBack(const char* name, void* buf, REQ_CB cb, u32 arg) {
    REQ* req = new (__builtin_return_address(0)) REQ(1, name);
    req->buf = buf;
    req->cb = cb;
    req->arg = arg;
}

// Queues a read of the named file into the reserved back buffer (cleared first), with a callback run when it is
// done.
void YS__FILE__ReadBackReserved(const char* name, REQ_CB cb, u32 arg) {
    memset(ys_file_reserved_buf, 0, ys_file_reserved_buf_end - ys_file_reserved_buf);
    REQ* req = new (__builtin_return_address(0)) REQ(2, name);
    req->buf = ys_file_reserved_buf;
    req->cb = cb;
    req->arg = arg;
}

// The reader thread.
void YS__FILE__ReadThread(void) {
    for (;;) {
        func_003058a0(0);
        REQ* j;
        while ((j = file_queue_pick_nearest()) != 0) {
            j->state = 1;
            if (j->n) j->size = YS__FILE__ReadPart(j->name, j->buf, j->ofs, j->n);
            else j->size = YS__FILE__Read(j->name, j->buf);
            j->state = 2;
        }
        worker_wait_all();
    }
}

// The task: runs the callbacks of the finished requests and frees them.
void func_00168678(TASK*) {
    REQ* p = s_list.head;
    while (p) {
        REQ* next = p->next;
        if (p->state == 2) {
            func_003058a0(0);
            switch (p->mode) {
            case 0:
                if (p->cb) p->cb(p->buf, p->size, p->arg);
                break;
            case 1:
                if (p->size) bar_relocate(p->buf);
                else p->buf = 0;
                if (p->cb) p->cb(p->buf, p->size, p->arg);
                break;
            case 2:
                func_003058a0(2);
                func_01f1801c();
                if (p->cb) ((void (*)(u32))p->cb)(p->arg);
                break;
            }
            REQ* prev;
            if (p == s_list.head) {
                s_list.head = p->next;
                prev = 0;
            } else {
                prev = s_list.head;
                while (prev->next != p) prev = prev->next;
                prev->next = p->next;
            }
            if (p == s_list.tail) s_list.tail = prev;
            p->next = 0;
            D_0032b91c->vt->Free(D_0032b91c, p);
        }
        p = next;
    }
}

// Starts the file read thread and resets the read slots.
void YS__FILE__Init(s32 a) {
    if (a == -1) {
        worker_start(s_stack, 4096, YS__FILE__ReadThread, 0);
        func_00102788(D_0032b91c, 0, 0x61a80, func_00168678);
        for (s32 i = 0; i < 4; i++) D_0034d800[i].c = 0;
    }
    idx_load(a);
}

void YS__FILE__LoadGumiIndex(void* bd) {
    idx_load_gumi(bd);
}

}  // extern "C"

namespace YS {

u32 FILE::IsReading(void) {
    return s_list.head != 0;
}

u32 FILE::GetSize(const char* name) {
    return idx_get_file_length(name);
}

}  // namespace YS

// File request constructor: stores mode and name, clears the read state and pushes the
// request at the head of the file request list.
REQ::REQ(u32 m, const char* s) {
    mode = m;
    state = 0;
    ofs = 0;
    n = 0;
    func_002ff3fc(s);
    strcpy(name, s);
    if (!s_list.head) {
        s_list.tail = this;
        s_list.head = this;
        next = 0;
    } else {
        next = s_list.head;
        s_list.head = this;
    }
}

extern "C" {

void* func_001689d0(void) { return idx_stream_open(); }
void func_001689e8(void* p) { idx_stream_close(p); }
u32 func_00168a00(void* p, void* buf, u32 size) { return idx_read_sync(p, buf, size); }
void func_00168a18(void* p, u32 buf, u32 size, u32 a, u32 e) { idx_read_async(p, buf, size, a, e); }

void YS__FILE__walk_requests(void) {
    for (REQ* p = 0; (p = s_list.Next(p)); ) {
    }
}

}  // extern "C"
