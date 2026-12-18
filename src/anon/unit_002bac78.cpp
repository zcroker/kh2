/*
 * System overview: Request queue (0x2bac78-0x2bb070): up to 32 requests, run one after another by a
 *   task. Each request starts one of four kinds of job, waits until it is done, then calls back.
 * Classes: TRANSFER (2).
 * Functions: TRANSFER::init, TRANSFER::sendTask, transfer_enqueue, transfer_is_busy,
 *   transfer_request, func_002bad18.
 * Uses: SOUND, TASK_MANAGER, sound_bgm_transfer, sound_wave_transfer, ssl_transfer_pending_count.
 */
#include "../common/types.h"

// Request queue (0x2bac78-0x2bb070): up to 32 requests, run one after another by a task.
// Each request starts one of four kinds of job, waits until it is done, then calls back.

struct REQ {
    void (*cb)(s32);  // 0
    s32 arg;          // 4
    u32 next;         // 8  queue link (links held as integers, as in the original)
    u32 doneNext;     // 12 done list link
    s32 a;            // 16
    s32 type;         // 20
    s32 b;            // 24
    s32 c;            // 28
};

struct REQ_QUEUE {
    u32 head;
    u32 tail;
    REQ_QUEUE() { clear(); }
    void clear() { tail = 0; head = 0; }
    u32 iter(u32 p) {
        if (!p) return head;
        return ((REQ*)p)->next;
    }
};

struct REQ_DONE {
    u32 head;
    u32 tail;
    REQ_DONE() { clear(); }
    void clear() { tail = 0; head = 0; }
    u32 iter(u32 p) {
        if (!p) return head;
        return ((REQ*)p)->doneNext;
    }
};

struct REQ_POOL {
    REQ e[32];
    s32 free[32];
    s32 n;
    REQ_POOL() {
        REQ_POOL* p = this;
        s32 i;
        for (i = 0; i < 32; i++) p->free[i] = i;
        p->n = 32;
    }
};

static REQ_QUEUE s_queue;
static REQ_DONE s_done;
static REQ_POOL s_pool;

extern "C" {
extern s32 D_0032b91c;
void TASK_MANAGER__create_thread(s32, s32, s32, void (*)(s32), s32);
void func_00102448(s32, s32);  // TaskYield
s32 ssl_transfer_pending_count(void);
void SOUND__iopVoiceTransfer(s32, s32, s32);
void sound_wave_transfer(s32, s32, s32);
void sound_bgm_transfer(s32, s32, s32);
void SOUND__sebTransfer(s32, s32, s32);

void TRANSFER__sendTask(s32 task);

// Adds request `e` to the end of the transfer queue after filling in its type, arguments
// and done callback; an empty queue gets it as both head and tail.
void transfer_enqueue(REQ* e, s32 a, s32 type, s32 b, s32 c, void (*cb)(s32), s32 arg) {
    e->type = type;
    e->a = a;
    e->b = b;
    e->c = c;
    e->cb = cb;
    e->arg = arg;
    if (!s_queue.tail) {
        s_queue.tail = (u32)e;
        s_queue.head = (u32)e;
        e->next = 0;
    } else {
        ((REQ*)s_queue.tail)->next = (u32)e;
        e->next = 0;
        s_queue.tail = (u32)e;
    }
}

// Starts the request queue: clears its lists and creates the send thread.
void TRANSFER__init(void) {
    s_queue.clear();
    s_done.clear();
    TASK_MANAGER__create_thread(D_0032b91c, 0, 0x7a508, TRANSFER__sendTask, 0x1800);
}

static void func_002bad18(void) {
}

#define R(x) ((REQ*)(x))

// The task: runs each queued request, waits until it is done, then unlinks the finished
// requests and gives them back to the pool.
void TRANSFER__sendTask(s32 task) {
    for (;;) {
        s_done.tail = 0;
        s_done.head = 0;
        u32 r = 0;
        while ((r = !r ? s_queue.head : R(r)->next) != 0) {
            switch (R(r)->type) {
            case 0: SOUND__sebTransfer(R(r)->a, R(r)->b, R(r)->c); break;
            case 1: sound_wave_transfer(R(r)->a, R(r)->b, R(r)->c); break;
            case 2: sound_bgm_transfer(R(r)->a, R(r)->b, R(r)->c); break;
            case 3: SOUND__iopVoiceTransfer(R(r)->a, R(r)->b, R(r)->c); break;
            }
            while (ssl_transfer_pending_count()) func_00102448(task, 0);
            if (s_done.tail == 0) {
                s_done.tail = r;
                s_done.head = r;
                R(r)->doneNext = 0;
            } else {
                R(s_done.tail)->doneNext = r;
                R(r)->doneNext = 0;
                s_done.tail = r;
            }
            s32 arg = R(r)->arg;
            if (R(r)->cb) R(r)->cb(arg);
        }
        while ((r = !r ? s_done.head : R(r)->doneNext) != 0) {
            u32 prev;
            if (r == s_queue.head) {
                prev = 0;
                s_queue.head = R(r)->next;
            } else {
                prev = s_queue.head;
                while (R(prev)->next != r) prev = R(prev)->next;
                R(prev)->next = R(r)->next;
            }
            if (r == s_queue.tail) s_queue.tail = prev;
            R(r)->next = 0;
            s_pool.free[s_pool.n++] = R(r) - s_pool.e;
        }
        func_00102448(task, 0);
    }
}

s32 transfer_is_busy(void) {
    return s_queue.head != 0;
}

void transfer_request(s32 a, s32 type, s32 b, s32 c, void (*cb)(s32), s32 arg) {
    transfer_enqueue(&s_pool.e[s_pool.free[--s_pool.n]], a, type, b, c, cb, arg);
}

}
