/*
 * System overview: the script virtual machine objects (YS::VM).
 * What it does in the game: each running script (object AI, events, area scripts) gets a VM with
 *   its own stack; VMs can create and kill tagged child VMs, call back into the game through
 *   syscalls, and run an exit stream when destroyed. A global list holds all VMs.
 * Main functions: the YS::VM constructors and destructors, syscallback, the entry point lookup and
 *   run, child VM create/kill-by-tag, func_0016d080 (new VM for a script), list_delete_all,
 *   vm_refcount_alloc/retain (shared reference-counted blocks), static_init.
 * Globals: ys_vm_allocator, the global VM list, bd_trap_tables (probably the syscall tables),
 *   pad_ports, dk_vsync_func_frame_time.
 * Connections: the bdx script interpreter that runs the bytecode, and the YS object system.
 */
#include "../common/types.h"
#include "unit_0016c770_vm.hpp"

// YS::VM (0x16c770-0x16d2e0): the script VM objects (start/stop/call/callback/dup/end), the BD function
// table lookup and a few traps; incl. the never-written empty functions 0x16d198 and 0x16d2a0-0x16d2c8 and
// the frame-time getter 0x16d2d0. Each function keeps the declarations of the source it was matched in
// (namespace vN); every symbol is bound by asm label.

// 0016c770 (src/anon/tiny_jal_wrappers.cpp)
namespace v0 {
extern u8 D_0032b91c asm("D_0032b91c");
u32 YS__VM__list_delete_all(u32, u32, u32, u32) asm("YS__VM__list_delete_all");

extern u8 ys_vm_allocator asm("ys_vm_allocator");
// Deletes all script VMs and resets the VM list.
u32 func_0016c770(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r13 = 0u, r14 = 0u, r15 = 0u;
    r2 = YS__VM__list_delete_all(r4, r5, r6, r7);
    r13 = *(u32*)((u32)&D_0032b91c);
    *(u32*)((u32)&ys_vm_allocator) = r13;
    return r2;
}
}  // namespace v0

// 0016c7a0 (src/anon/batch_w18.cpp)
namespace v1 {
typedef u32 (*VFn3)(void*, u32, void*);
extern void* ys_vm_allocator asm("ys_vm_allocator");

u32 YS__VM__alloc(u32 a) {
    void* o = ys_vm_allocator;
    return (**(VFn3**)o)(o, a, __builtin_return_address(0));
}
}  // namespace v1

// 0016c7d8 (src/anon/tiny_auto80_solver.cpp)
namespace v2 {

extern u8 ys_vm_allocator asm("ys_vm_allocator");
// Frees a block through the script VM allocator (its second virtual function, the free slot).
u32 func_0016c7d8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 obj = *(u32*)((u32)&ys_vm_allocator);
    void (**vt)() = *(void (***)())obj;
    ((void (*)(u32, u32, u32, u32, u32, u32, u32, u32))vt[1])(obj, a0, a2, a3, a4, a5, a6, a7);
}
}  // namespace v2

// 0016c808 (src/anon/batch_w1809_nsa.cpp)
// shared by the functions below (was copied into each namespace)
struct W1809HeapVt;
struct W1809Heap;
struct W1809InfoC8;
struct W1809RefC8;
struct W1809ObjC8;
struct VObj;
struct Obj;
struct Arg;
struct W1809HeapVt { void* (*alloc)(W1809Heap*, u32, void*); };
struct W1809Heap { W1809HeapVt* vt; };
struct W1809InfoC8 { u8 pad[16]; s32 n10; u32 sz14; u32 sz18; };
struct W1809RefC8 { u8 pad[0x488]; s32 refs; };
struct W1809ObjC8 {
    W1809InfoC8* info; s32 f4; void* f8; void* fc; void* f10; void* f14; void* f18;
    s32 f1c, f20, f24; s32 f28; s32 f2c, f30; void* f34; W1809RefC8* f38;
};
struct VObj {
    u32* vtbl;

};
struct Obj {
    u32* vtbl;

};
struct Arg {
    u8 pad[40];

u32 flags;

};

namespace v3 {
extern W1809Heap* ys_vm_allocator asm("ys_vm_allocator");
void* vm_refcount_alloc(s32) asm("vm_refcount_alloc");
void* vm_refcount_retain(void*) asm("vm_refcount_retain");

// Second copy of the script VM constructor: stores the info and references, allocates
// stack and work areas, sets up the shared variable block and adds a reference to `a3`.
void YS__VM__ctor_b(W1809ObjC8* o, W1809InfoC8* info, void* a2, W1809RefC8* a3) {
    o->f34 = a2;
    o->f38 = a3;
    o->info = info;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->f30 = 0;
    o->f2c = 0;
    void* p = ys_vm_allocator->vt->alloc(ys_vm_allocator, info->sz14 + 256, __builtin_return_address(0));
    o->f14 = p;
    o->f8 = p;
    p = ys_vm_allocator->vt->alloc(ys_vm_allocator, o->info->sz18 + 256, __builtin_return_address(0));
    o->f18 = p;
    o->fc = p;
    if (o->f34 == 0) {
        if (o->info->n10 > 0) o->f34 = vm_refcount_alloc(o->info->n10);
    }
    void* b = o->f34;
    o->f10 = b ? vm_refcount_retain(b) : 0;
    o->f4 = 0;
    if (o->f38) o->f38->refs++;
}
}  // namespace v3

// 0016c8f8 (src/anon/batch_w1809_nsa.cpp)
namespace v4 {
extern W1809Heap* ys_vm_allocator asm("ys_vm_allocator");
void* vm_refcount_alloc(s32) asm("vm_refcount_alloc");
void* vm_refcount_retain(void*) asm("vm_refcount_retain");

// Constructor of a script VM: stores the script info and references, allocates its stack
// and work areas (size from the info plus 256 each), allocates or retains the shared
// variable block and increments the reference count of `a3`.
void YS__VM__ctor(W1809ObjC8* o, W1809InfoC8* info, void* a2, W1809RefC8* a3) {
    o->f34 = a2;
    o->f38 = a3;
    o->info = info;
    o->f1c = 0;
    o->f20 = 0;
    o->f24 = 0;
    o->f30 = 0;
    o->f2c = 0;
    void* p = ys_vm_allocator->vt->alloc(ys_vm_allocator, info->sz14 + 256, __builtin_return_address(0));
    o->f14 = p;
    o->f8 = p;
    p = ys_vm_allocator->vt->alloc(ys_vm_allocator, o->info->sz18 + 256, __builtin_return_address(0));
    o->f18 = p;
    o->fc = p;
    if (o->f34 == 0) {
        if (o->info->n10 > 0) o->f34 = vm_refcount_alloc(o->info->n10);
    }
    void* b = o->f34;
    o->f10 = b ? vm_refcount_retain(b) : 0;
    o->f4 = 0;
    if (o->f38) o->f38->refs++;
}
}  // namespace v4

// 0016c9e8 (src/anon/batch_w76.cpp)
namespace v5 {
typedef void (*VFn)(void*);
void stream_init_fields(u8*, u32, u32, u32) asm("stream_init_fields");  // stream_init_fields
void func_001da558(u8*, void*, u32, u32) asm("func_001da558");
extern u8 bd_trap_tables asm("bd_trap_tables");
void YS__VM__dtor(u8*) asm("YS__VM__dtor");
void func_0016c7d8(u8*) asm("func_0016c7d8");
typedef void (*VFn2)(void*, u32);
extern void* ys_vm_allocator asm("ys_vm_allocator");
void vm_refcount_release(u32) asm("vm_refcount_release");
void func_0016ce90(u8*) asm("func_0016ce90");
static inline void Kill(u8* n) { if (n) { YS__VM__dtor(n); func_0016c7d8(n); } }

// Destructor of a script VM: runs its exit stream if any, kills all child VMs, frees its
// two buffers, releases its reference and marks it finished.
void YS__VM__dtor_b(u8* o)
{
    YsVm* vm = (YsVm*)o;
    if (vm->exit_stream) {
        stream_init_fields(o, vm->exit_stream, 0, 0);  // stream_init_fields
        func_001da558(o, &bd_trap_tables, 0, 0);
    }
    u8* n = (u8*)vm->kids_head;
    while (n) {
        u8* next = (u8*)((YsVm*)n)->next;
        Kill(n);
        n = next;
    }
    ((VFn2)((YsHeap*)ys_vm_allocator)->vt->free)(ys_vm_allocator, vm->buf_14);
    ((VFn2)((YsHeap*)ys_vm_allocator)->vt->free)(ys_vm_allocator, vm->buf_18);
    if (vm->ref_34) vm_refcount_release(vm->ref_34);
    func_0016ce90(o);
}
}  // namespace v5

// 0016cab8 (src/anon/batch_w77.cpp)
namespace v6 {
struct VObj { void** vt; };
typedef void (*RelFn)(VObj*, u32);
struct Node { u8 pad[20]; u32 h20; u32 h24; u8 pad28[8]; u32 f36; Node* next; Node* child; u8 pad48[4]; u32 f52; };
extern VObj* ys_vm_allocator asm("ys_vm_allocator");
extern u8 bd_trap_tables asm("bd_trap_tables");
void stream_init_fields(Node*, u32, s32, s32) asm("stream_init_fields");  // stream_init_fields
void func_001da558(Node*, void*, s32, s32) asm("func_001da558");
void func_0016c7d8(Node*) asm("func_0016c7d8");
void vm_refcount_release(u32) asm("vm_refcount_release");
void func_0016ce90(Node*) asm("func_0016ce90");
void YS__VM__dtor(Node* p) asm("YS__VM__dtor");
static inline void Kill(Node* c)
{
    if (c) {
        YS__VM__dtor(c);
        func_0016c7d8(c);
    }
}

// Destructor of a script VM: runs its exit stream if any, kills all child VMs, frees its
// two buffers, releases its reference and marks it finished.
void YS__VM__dtor(Node* p)
{
    if (p->f36) {
        stream_init_fields(p, p->f36, 0, 0);  // stream_init_fields
        func_001da558(p, &bd_trap_tables, 0, 0);
    }
    Node* c = p->child;
    while (c) {
        Node* n = c->next;
        Kill(c);
        c = n;
    }
    ((RelFn)ys_vm_allocator->vt[1])(ys_vm_allocator, p->h20);
    ((RelFn)ys_vm_allocator->vt[1])(ys_vm_allocator, p->h24);
    if (p->f52) vm_refcount_release(p->f52);
    func_0016ce90(p);
}
}  // namespace v6

// 0016cb88 (src/anon/tiny_wrappers_more.cpp)
namespace v7 {
u32 keyval_table_find(u32, u32, u32, u32) asm("keyval_table_find");

u32 func_0016cb88(u32 a0, u32 a1, u32 a2, u32 a3) {
    return keyval_table_find(a0, a1, a2, a3);
}
}  // namespace v7

// 0016cba0 (src/anon/batch_w4.cpp)
namespace v8 {
extern "C" void stream_init_fields(void*, u32) asm("stream_init_fields");  // stream_init_fields
extern "C" void func_0016ce90(void*, u32) asm("func_0016ce90");

// Script VM: starts running code at a position (positive) or calls a built-in (negative).
void YS__VM__call_pc(u32 a0, u32 a1, u32 a2, u32 a3) {
    ((YsVm*)a0)->flags = 0;
    if ((s32)a1 > 0) stream_init_fields((void*)a0, a1);  // stream_init_fields
    else func_0016ce90((void*)a0, a1);
}
}  // namespace v8

// 0016cbc8 (src/anon/tiny_auto80_fptr4.cpp)
namespace v9 {
u32 func_0016cb88(u32, u32, u32, u32) asm("func_0016cb88");
u32 YS__VM__call_pc(u32, u32, u32, u32) asm("YS__VM__call_pc");

// Looks up the script entry point for `a1` and runs it in the VM.
u32 func_0016cbc8(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r16, r17, r18;
    r16 = r4;
    r17 = r6;
    r18 = r7;
    u32 (*fp_call4_0016cb88)(u32, u32, u32, u32) = func_0016cb88;
    r2 = fp_call4_0016cb88(r4, r5, r6, r7);
    r4 = r16;
    r6 = r17;
    r7 = r18;
    r5 = r2;
    return YS__VM__call_pc(r4, r5, r6, r7);
}
}  // namespace v9

// 0016cc18 (src/anon/batch_w3758.cpp)
namespace v10 {
struct S64 { u32 w[7]; u32 f; u32 pad[8]; };
extern s32 D_0034d8a4 asm("D_0034d8a4");
extern s32 D_0034d8a0 asm("D_0034d8a0");
void YS__VM__ctor(S64*, u32, u32, u32) asm("YS__VM__ctor");
void stream_init_fields(S64*, s32, s32, s32) asm("stream_init_fields");
s32 YS__VM__exec(S64*, u32*) asm("YS__VM__exec");
void YS__VM__dtor(S64*) asm("YS__VM__dtor");

// p is const: a const parameter's pseudo is RTX_UNCHANGING, so regmove does not rewrite the q ? q : p
// result into p's call-crossing pseudo, and sched1 keeps the select after stream_init_fields.
void YS__VM__syscallback(u32* const p, s32 n, s32 b, s32 c, u32* q) {
    S64 s;
    YS__VM__ctor(&s, p[0], p[13], p[14]);
    s32 s0 = D_0034d8a4;
    s32 s1 = D_0034d8a0;
    s.f |= 1;
    if (n > 0) {
        stream_init_fields(&s, n, b, c);
        YS__VM__exec(&s, q ? q : p);
    }
    D_0034d8a4 = s0;
    D_0034d8a0 = s1;
    YS__VM__dtor(&s);
}
}  // namespace v10

// 0016cce8 (src/anon/auto80_199_queue.cpp)
namespace v11 {
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
u32 func_0016cce8(...) asm("func_0016cce8");
u32 func_0016cb88(...) asm("func_0016cb88");
u32 YS__VM__syscallback(u32, u32, u32, u32, u32) asm("YS__VM__syscallback");
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef u32 (*Method1)(u32);

// Script VM: looks up the callback id of the VM and passes the call on to the VM syscall
// handler.
u32 func_0016cce8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 s0 = a0;
    u32 s1 = a2;
    u32 s2 = a3;
    u32 s3 = a4;

    u32 v0 = func_0016cb88(s0);
    return YS__VM__syscallback(s0, v0, s1, s2, s3);
}
}  // namespace v11

// 0016cd48 (src/anon/batch_w268.cpp)
namespace v12 {
struct W268Vm;
struct W268VmList { W268Vm* head; W268Vm* tail; };
struct W268Vm { u8 pad[0x1c]; u32 flags; u8 p20[8]; W268Vm* next; W268VmList kids; };
extern W268Vm* D_0034d8a4 asm("D_0034d8a4");
extern W268Vm* D_0034d8a0 asm("D_0034d8a0");
extern u8 bd_trap_tables[] asm("bd_trap_tables");
s32 func_001da558(W268Vm*, void*, s32, s32) asm("func_001da558");
void func_0016ce90(W268Vm*) asm("func_0016ce90");
void YS__VM__dtor(W268Vm*) asm("YS__VM__dtor");
void func_0016c7d8(W268Vm*) asm("func_0016c7d8");

// Runs a script VM object, then its child VMs, destroying children that report they have finished.
// Returns 1 when the VM has finished (flag 2 set) and has no children left, else 0.
s32 YS__VM__exec(W268Vm* vm, W268Vm* parent)
{
    if (!(vm->flags & 2)) {
        D_0034d8a4 = vm;
        D_0034d8a0 = parent ? parent : vm;
        s32 r = func_001da558(vm, bd_trap_tables, 0, 0);
        D_0034d8a4 = 0;
        D_0034d8a0 = 0;
        if (r != 1) func_0016ce90(vm);
    }
    W268Vm* c = vm->kids.head;
    while (c) {
        W268Vm* nx = c->next;
        if (YS__VM__exec(c, vm) == 1) {
            W268VmList* l = &vm->kids;
            W268Vm* prev;
            if (c == l->head) {
                l->head = c->next;
                prev = 0;
            } else {
                prev = l->head;
                while (prev->next != c) prev = prev->next;
                prev->next = c->next;
            }
            if (c == l->tail) l->tail = prev;
            c->next = 0;
            if (c) {
                YS__VM__dtor(c);
                func_0016c7d8(c);
            }
        }
        c = nx;
    }
    if (vm->flags & 2) {
        if (vm->kids.head == 0) return 1;
    }
    return 0;
}
}  // namespace v12

// 0016ce90 (src/anon/tiny_auto80_queue.cpp)
namespace v13 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);

// Marks a script VM as finished (flag 0x2) once, lowering its owner's reference count if
// it has one.
void func_0016ce90(u32 a0) {
    YsVm* vm = (YsVm*)a0;
    u32 flags = vm->flags;
    u32 t7 = (u32)(flags & 2u);
    if (t7 != 0u) {
        return;
    }
    u32 vmOwner = vm->owner;
    if (vmOwner == 0u) {
        t7 = (u32)(flags | 2u);
    } else {
        t7 = ((YsVmOwner*)vmOwner)->refs;
        t7 = (u32)((s32)t7 + (-1));
        ((YsVmOwner*)vmOwner)->refs = t7;
        flags = vm->flags;
        t7 = (u32)(flags | 2u);
    }
    vm->flags = t7;
}
}  // namespace v13

// 0016ced0 (src/anon/auto200_999.cpp)
namespace v14 {
typedef void (*Fn_00322908)(u32, u32);
extern u32 ys_vm_list asm("ys_vm_list");

// Adds script VM `a0` to the end of the global VM list.
void YS__VM__list_append(u32 a0) {  // list_append
    YsVmList* list = (YsVmList*)&ys_vm_list;
    u32 tail = list->tail;
    if (tail != 0) {
        goto nonempty;
    }
    list->tail = a0;
    list->head = a0;
    ((YsVm*)a0)->next = 0;
    return;

nonempty:
    ((YsVm*)tail)->next = a0;
    ((YsVm*)a0)->next = 0;
    list->tail = a0;
}
}  // namespace v14

// 0016cf00 (src/anon/auto80_199_queue.cpp)
namespace v15 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 YS__VM__alloc(u32) asm("YS__VM__alloc");
void YS__VM__ctor(u32, u32, u32, u32) asm("YS__VM__ctor");
void stream_init_fields(u32, u32, u32, u32) asm("stream_init_fields");
u32 func_0016cf00(...) asm("func_0016cf00");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Creates a child script VM with tag `a1` from parent `a0`'s info and owner, marks it as
// a child and starts it on stream `a2` with args `a3`/`a4`. Returns the new VM.
u32 func_0016cf00(u8* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    YsVm* parent = (YsVm*)((u32)a0);
    u32 s2 = a2;
    u32 s3 = a3;
    u32 tag = a1;
    u32 s5 = a4;

    u32 result = YS__VM__alloc(64);
    YS__VM__ctor(result, parent->info, parent->ref_34, parent->owner);

    u32 flags = ((YsVm*)result)->flags;
    ((YsVm*)result)->tag = tag;
    ((YsVm*)result)->flags = flags | 1;

    stream_init_fields(result, s2, s3, s5);  // stream_init_fields
    return result;
}
}  // namespace v15

// 0016cfa0 (src/anon/tiny_auto80_queue.cpp)
namespace v16 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 func_0016cf00(...) asm("func_0016cf00");

// Creates a new script VM child and adds it to the end of the parent's child list.
void obj_list_insert(u32 a0) {  // obj_list_insert
    YsVm* s0 = (YsVm*)a0;
    u32 v0 = func_0016cf00(a0);
    YsVmList* kids_head = (YsVmList*)&s0->kids_head;
    u32 t6 = kids_head->tail;
    if (t6 != 0u) {
        ((YsVm*)t6)->next = v0;
    } else {
        kids_head->tail = v0;
        s0->kids_head = v0;
        ((YsVm*)v0)->next = 0u;
        return;
    }
    ((YsVm*)v0)->next = 0u;
    kids_head->tail = v0;
}
}  // namespace v16

// 0016cff0 (src/anon/auto80_199_queue.cpp)
namespace v17 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
void list_unlink_off40_b(u32, u32) asm("list_unlink_off40_b");
u32 YS__VM__dtor(...) asm("YS__VM__dtor");
u32 func_0016c7d8(...) asm("func_0016c7d8");
void func_0016cff0(u32, u32, u32) asm("func_0016cff0");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Kills every child VM of `a0` whose tag masked with `a1` equals `a2`: unlinks,
// destructs and frees it.
void func_0016cff0(u8* a0, u32 a1, u32 a2) {
    u32 value = a2;
    u32 mask = a1;
    YsVm* vm = (YsVm*)a0;
    u32 kid = ((YsVm*)a0)->kids_head;

    while (kid != 0) {
        u32 next = ((YsVm*)kid)->next;
        if ((((YsVm*)kid)->tag & mask) == value) {
            list_unlink_off40_b((u32)&vm->kids_head, kid);
            if (kid != 0) {
                YS__VM__dtor(kid);
                func_0016c7d8(kid);
            }
        }
        kid = next;
    }
}
}  // namespace v17

// 0016d080 (src/anon/auto80_199_queue.cpp)
namespace v18 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_0016d080(u32, u32) asm("func_0016d080");
u32 YS__VM__alloc(u32) asm("YS__VM__alloc");
void YS__VM__ctor(u32, u32, u32, u32) asm("YS__VM__ctor");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Creates a new script VM for the given script.
u32 func_0016d080(u32 a0, u32 a1) {
    u32 s0 = a0;
    u32 s2 = a1;
    u32 result = YS__VM__alloc(64);
    YS__VM__ctor(result, s0, 0, s2);
    return result;
}
}  // namespace v18

// 0016d0d8 (src/anon/batch_w1667.cpp)
namespace v19 {
extern u32 bd_trap_tables[] asm("bd_trap_tables");

void bd_trap_table_set(u32 a, u32 b, u32 c, u32 d) asm("_Z17bd_trap_table_setjjjj");
void bd_trap_table_set(u32 a, u32 b, u32 c, u32 d) { bd_trap_tables[a] = b; }
}  // namespace v19

// 0016d0f0 (src/anon/tiny_wrappers_more.cpp)
namespace v20 {
u32 bd_trap_table_set(u32, u32, u32, u32) asm("bd_trap_table_set");

u32 bd_trap_table_set_3(u32 a0, u32 a1, u32 a2, u32 a3) {
    return bd_trap_table_set(0x00000003u, a0, a2, a3);
}
}  // namespace v20

// 0016d110 (src/anon/batch_w1531.cpp)
namespace v21 {
struct W1531_TT { u8 pad[0x28]; W1531_TT* next; };
struct W1531_TL { W1531_TT* head; s32 count; };
extern W1531_TL ys_vm_list asm("ys_vm_list");
void YS__VM__dtor(W1531_TT*) asm("YS__VM__dtor");
void func_0016c7d8(W1531_TT*) asm("func_0016c7d8");

// Deletes every script VM in the global VM list and empties the list.
void YS__VM__list_delete_all(void) asm("_Z23YS__VM__list_delete_allv");
void YS__VM__list_delete_all(void) {
    W1531_TT* nx;
    W1531_TT* cur = ys_vm_list.head;
    W1531_TT* it = cur;
    if (cur) {
        do {
            if (!it) nx = ys_vm_list.head; else nx = it->next;
            it = nx;
            if (cur) { YS__VM__dtor(cur); func_0016c7d8(cur); }
            cur = nx;
        } while (nx);
    }
    ys_vm_list.head = 0;
    ys_vm_list.count = 0;
}
}  // namespace v21

// 0016d198 (never written before; empty function)
namespace v_d198 {
void func_0016d198(void) asm("func_0016d198");
void func_0016d198(void) {}
}  // namespace v_d198

// 0016d1a0 (src/anon/tiny_auto80_queue.cpp)
namespace v22 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern u8 ys_vm_allocator asm("ys_vm_allocator");

// Script VM: allocates a block with a reference count.
void vm_refcount_alloc(u32 a0) {
    u32 size = a0;
    u32 caller = (u32)__builtin_return_address(0);
    u32 heap = *(u32*)&ys_vm_allocator;
    YsHeapVt* heapVt = (YsHeapVt*)((u32)((YsHeap*)heap)->vt);
    u32 alloc = heapVt->alloc;
    u32 block = ((u32(*)(u32,u32,u32))alloc)(heap, (u32)((s32)size + (16)), caller);
    ((YsRefBlock*)block)->refs = 0u;
}
}  // namespace v22

// 0016d1d8 (src/anon/tiny_leaf.cpp)
namespace v23 {

// Adds a reference to a shared block and returns its data.
u32 vm_refcount_retain(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r15 = ((YsRefBlock*)r4)->refs;
    r2 = (u32)((YsRefBlock*)r4)->data;
    r15 = (u32)((s32)r15 + (1));
    ((YsRefBlock*)r4)->refs = r15;
    return r2;
}
}  // namespace v23

// 0016d1f0 (src/anon/tiny_auto80_queue.cpp)
namespace v24 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
extern u8 ys_vm_allocator asm("ys_vm_allocator");
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);

// Drops one reference of a script VM block and frees it when it reaches 0.
void vm_refcount_release(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // ref_release
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r14, r15;
    r5 = r4;
    r15 = ((YsRefBlock*)r4)->refs;
    r15 = (u32)((s32)r15 + (-1));
    ((YsRefBlock*)r4)->refs = r15;
    if (r15 == 0u) {
        r4 = *(u32*)&ys_vm_allocator;
        r14 = (u32)((YsHeap*)r4)->vt;
        u32 f = ((YsHeapVt*)r14)->free;
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))(u32)f)(r4, r5, r6, r7, r8, r9, r10, r11);
    }
}
}  // namespace v24

// 0016d230 (src/anon/batch_w24.cpp)
namespace v25 {
struct LNode { u32 _0; LNode* next; };
struct LMgr { u32 _0; LNode* head; u8 _8[92]; u32 cur; };
extern LMgr* dk_obj2d_heap asm("dk_obj2d_heap");
static inline s32 list_has(LNode** hp, u32 a) {
    LNode* n = 0;
    while ((n = !n ? *(LNode* volatile*)hp : n->next) != 0) {
        if ((u32)n == a) return 1;
    }
    return 0;
}
u8 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
u8 dk_obj2d_is_registered(u32 a, u32, u32, u32) asm("dk_obj2d_is_registered");
void pad_ports_send_tag_all(u32, u32, u32, u32) asm("_Z22pad_ports_send_tag_alljjjj");
void sif_send_tag(u8*, u32) asm("sif_send_tag");
extern u8 pad_ports[] asm("pad_ports");
void pad_ports_send_tag_all(u32 a, u32, u32, u32) asm("pad_ports_send_tag_all");
void YS__VM__static_init(u32, u32, u32, u32) asm("_Z19YS__VM__static_initjjjj");
extern u32 ys_vm_allocator asm("ys_vm_allocator");
extern u32 D_0032b91c asm("D_0032b91c");
struct W2 { u32 a; u32 b; };
extern W2 ys_vm_list asm("ys_vm_list");

// Static setup for the script VM: sets the VM allocator and clears the VM list.
void YS__VM__static_init(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) ys_vm_allocator = D_0032b91c;
    if (b == 0xffff && a == 1) {
        ys_vm_list.b = 0;
        ys_vm_list.a = 0;
    }
}
}  // namespace v25

// 0016d280 (src/anon/tiny_wrappers_more.cpp)
namespace v26 {
u32 YS__VM__static_init(u32, u32, u32, u32) asm("YS__VM__static_init");

u32 func_0016d280(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__VM__static_init(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace v26

// 0016d2a0 .. 0016d2d0 (never written before; empty trap functions and a frame-time getter)
namespace v_d2a0 {
void func_0016d2a0(void) asm("func_0016d2a0");
void func_0016d2a0(void) {}
void func_0016d2a8(void) asm("func_0016d2a8");
void func_0016d2a8(void) {}
void func_0016d2b0(void) asm("func_0016d2b0");
void func_0016d2b0(void) {}
void func_0016d2b8(void) asm("func_0016d2b8");
void func_0016d2b8(void) {}
void func_0016d2c0(void) asm("func_0016d2c0");
void func_0016d2c0(void) {}
void func_0016d2c8(void) asm("func_0016d2c8");
void func_0016d2c8(void) {}
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void func_0016d2d0(f32* bd) asm("func_0016d2d0");
void func_0016d2d0(f32* bd) { *bd = dk_vsync_func_frame_time; }
}  // namespace v_d2a0
