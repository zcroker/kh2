#include "../common/types.h"
#include "task.h"

// Task manager (0x1022c0-0x102a70): TASK set-up, run and kill, coroutine tasks with their own
// stack (wait frames / wait time, resumed through the jmpbuf helpers at 0x105550-0x105728), the
// manager's priority-sorted task list, and the walks over it by flag mask. The current task
// (0x32b940) and the vtables (0x32b930, 0x32b950) are reached as data.

typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);

extern "C" {
// 0x102298: second copy of the TASK set-up below (C2/C1 constructor pair; never written before).
void func_00102298(u32 task_addr, u32 manager, u32 flags, u32 priority, u32 fn, u32 a5, u32 a6, u32 a7) {
    TASK* t = (TASK*)task_addr;
    *(volatile u32*)&t->manager = manager;
    t->fn = fn;
    *(volatile u32*)&t->flags = flags;
    t->priority = priority;
    *(volatile u32*)&t->field_44 = 0u;
    t->finalizer = 0u;
    *(volatile u32*)&t->co = 0u;
    *(volatile u32*)&t->field_40 = 0u;
}

// 0x1022c0: TASK set-up (manager, priority, flags, function).
void TASK__init(u32 task_addr, u32 manager, u32 flags, u32 priority, u32 fn, u32 a5, u32 a6, u32 a7) {
    TASK* t = (TASK*)task_addr;
    *(volatile u32*)&t->manager = manager;
    t->fn = fn;
    *(volatile u32*)&t->flags = flags;
    t->priority = priority;
    *(volatile u32*)&t->field_44 = 0u;
    t->finalizer = 0u;
    *(volatile u32*)&t->co = 0u;
    *(volatile u32*)&t->field_40 = 0u;
}

// 0x1022e8: TASK end: runs the exit hook, frees the coroutine block and the task.
void TASK__finish(TASK* task) {
    Fn0 fn = (Fn0)task->finalizer;
    if (fn != 0) {
        fn();
    }

    u32 arg = task->co;
    if (arg != 0) {
        u32 obj = task->manager;
        u32 vt = ((TASK_MANAGER*)obj)->vtable;
        Fn2 m = (Fn2)((u32*)vt)[1];
        m(obj, arg);
    }

    u32 obj = task->manager;
    u32 vt = ((TASK_MANAGER*)obj)->vtable;
    Fn2 m = (Fn2)((u32*)vt)[1];
    m(obj, (u32)task);
}

// 0x102350: runs one task: plain tasks call their function, coroutine tasks resume on their stack.
struct C102350 { u8 pad[240]; u8 started; u8 pad2[3]; s32 wait; f32 timer; s32 size; u8 stack[1]; };
struct T102350;
struct T102350 { void (*fn)(T102350*); u8 pad[32]; u8* q; u8 pad2[12]; C102350* co; };
extern f32 dk_vsync_func_frame_time;
void u32_stack_push__102350(u8*) asm("u32_stack_push");
s32 setjmp_qregs__102350(u8*) asm("setjmp_qregs");
void u32_stack_pop__102350(void) asm("u32_stack_pop");
void longjmp_qregs__102350(C102350*) asm("_Z13longjmp_qregsPv");
C102350* u32_stack_top__102350(void) asm("u32_stack_top");
// Runs a task (coroutine): switches to its own stack and resumes it where it stopped, or
// starts it, then returns to the caller when it waits.
void TASK__exec(T102350* t)
{
    C102350* c;
    s32 jmp_result;
    if (t->co == 0) {
        t->fn(t);
        return;
    }
    u32_stack_push__102350(t->q + 32);
    jmp_result = setjmp_qregs__102350(t->q + 32);
    if (jmp_result != 0) {
        if (jmp_result == 1) t->fn = 0;
    } else {
        c = t->co;
        if (!c->started) {
            c->started = 1;
            // Switch to the coroutine's own stack (hand-written stack swap).
            asm volatile("move $sp,%0" : : "r"((u8*)t->co + t->co->size + 256));
            t->fn(t);
            longjmp_qregs__102350(u32_stack_top__102350());
        } else if (c->wait > 0) {
            c->wait--;
        } else if (c->timer > 0.0f) {
            c->timer -= dk_vsync_func_frame_time;
        } else {
            longjmp_qregs__102350(c);
        }
    }
    u32_stack_pop__102350();
}

// 0x102448: Tz::TaskYield: waits a1 frames, then yields back to the manager.
u32 func_00105620_u(u32, u32, u32, u32) asm("swap_context_qregs");
// Makes a task wait some frames and gives control back to the task manager.
u32 func_00102448(u32 task_addr, u32 wait_frames, u32 a2, u32 a3) {
    TASK* t = (TASK*)task_addr;
    *(u32*)&((TASK_CO*)t->co)->wait = wait_frames;
    return func_00105620_u(t->co, (u32)((TASK_MANAGER*)t->manager)->jmpbuf, a2, a3);
}

// 0x102470: waits x seconds (less one frame), then yields.
void swap_context_qregs(u8*, u8*);
// The u8*/f32 union pun (kept from the matched form) makes gcc reload t->co after the store.
union U102470 { u8* p; f32 f; };
void TASK__sleep_2(TASK* t, f32 x) {
    ((U102470*)&((TASK_CO*)((U102470*)&t->co)->p)->timer)->f = x - dk_vsync_func_frame_time;
    swap_context_qregs(((U102470*)&t->co)->p, ((TASK_MANAGER*)((U102470*)&t->manager)->p)->jmpbuf);
}
}

// 0x1024a8: kills a task (clears its function).
struct IntSlot {
    s32 value;
};
void printf_1024a8(void* self) asm("TASK__kill");
void printf_1024a8(void* self) { reinterpret_cast<IntSlot*>(self)->value = 0; }

extern "C" {
// 0x1024b0: builds the task manager (288 bytes) from the allocator.
extern u8 D_0032b950[];
struct Allocator { void* (**vt)(Allocator*, u32, void*); };
// Allocates and sets up an empty task manager.
u32* TASK_MANAGER__allocTask(Allocator* a) {
    TASK_MANAGER* p = (TASK_MANAGER*)a->vt[0](a, 288, __builtin_return_address(0));
    p->allocator = (u32)a;
    p->iter = 0;
    p->tail = 0;
    p->head = 0;
    p->current = 0;
    p->vtable = (u32)D_0032b950;
    return (u32*)p;
}
}

// 0x102508: TASK_MANAGER::Create(void*, unsigned int).
extern "C" void* func_00106178(void* mem, u32 size);
extern "C" void func_001024b0_v(void* alloc) asm("TASK_MANAGER__allocTask");
void TASK_MANAGER::Create(void* mem, u32 size) {
    func_001024b0_v(func_00106178(mem, size));  // kn::MemoryAllocator::createMemoryAllocator
}

// 0x102528: inserts a task into the list sorted by priority.
namespace n00102528 {
struct LNode { u8 p0[44]; s32 key; u8 p48[8]; LNode* link[2]; };  // link[0]=next, link[1]=prev
struct LHead { LNode* head; LNode* tail; };
struct LList { u8 p0[8]; LHead ls; u8 p16[256]; LNode* cur; };
static inline LNode* LNext(LHead* l, LNode* n) { if (!n) return l->head; return n->link[0]; }
// Inserts task node `n` into the task list `l`, keeping the list sorted by key.
extern "C" void TASK_MANAGER__insertTask(LList* l, LNode* n);
void TASK_MANAGER__insertTask(LList* l, LNode* n)
{
    LNode* pv = 0;
    LNode* c = 0;
    LHead* h;
    while ((c = LNext(&l->ls, c))) {
        if (n->key < c->key) break;
        pv = c;
    }
    if (c && l->cur == c) l->cur = n;
    h = &l->ls;
    if (!pv) {
        if (!l->ls.head) {
            h->tail = n;
            l->ls.head = n;
            n->link[0] = 0;
            n->link[1] = 0;
        } else {
            l->ls.head->link[1] = n;
            n->link[1] = 0;
            n->link[0] = l->ls.head;
            l->ls.head = n;
        }
    } else if (pv == h->tail) {
        pv->link[0] = n;
        n->link[1] = h->tail;
        n->link[0] = 0;
        h->tail = n;
    } else {
        n->link[1] = pv;
        n->link[0] = pv->link[0];
        pv->link[0]->link[1] = n;
        pv->link[0] = n;
    }
}
}  // namespace n00102528

extern "C" {
// 0x1025f8: unlinks a task and ends it.
struct Nd223 { u8 p[0x38]; Nd223* link[2]; };  // link[0]=next, link[1]=prev (as in 0x102528)
struct Ls223 { Nd223* head; Nd223* tail; };
struct Ow223 { u32 f0; u32 f4; Ls223 l; u8 q[0x110 - 16]; Nd223* cur; };
extern void func_001022e8_n(Nd223*) asm("TASK__finish");

// Removes a task from the task list, moving the current pointer if needed.
void TASK_MANAGER__removeTask(Ow223* o, Nd223* n) asm("_Z24TASK_MANAGER__removeTaskPv");
void TASK_MANAGER__removeTask(Ow223* o, Nd223* n) {
    if (n == o->cur) o->cur = n == 0 ? o->l.head : n->link[0];
    Ls223* l = &o->l;
    if (n->link[1] == 0) l->head = n->link[0]; else n->link[1]->link[0] = n->link[0];
    if (n->link[0] == 0) l->tail = n->link[1]; else n->link[0]->link[1] = n->link[1];
    n->link[1] = 0; n->link[0] = 0;
    func_001022e8_n(n);
}

// 0x102670
void func_001025f8_bd(BD_VALUE*) asm("TASK_MANAGER__removeTask");
void to_1025f8(BD_VALUE* bd) { func_001025f8_bd(bd); }

// 0x102688: kills every task whose flags match (mask, value).
struct N102688 { u8 pad[40]; u32 fl; u8 pad2[12]; N102688* next; };
struct M102688 { u32 f0; u32 f4; N102688* head; };
void TASK_MANAGER__removeTask__102688(M102688*, N102688*) asm("TASK_MANAGER__removeTask");
static inline N102688* Next102688(M102688* m, N102688* p, u32 mask, u32 v)
{
    do {
        p = !p ? m->head : p->next;
    } while (p && (p->fl & mask) != v);
    return p;
}
// Removes every task that matches the mask and value.
void TASK_MANAGER__killTasks(M102688* m, u32 mask, u32 value, u32) asm("_Z23TASK_MANAGER__killTasksjjjj");
void TASK_MANAGER__killTasks(M102688* m, u32 mask, u32 value, u32)
{
    N102688* p = Next102688(m, 0, mask, value);
    while (p) {
        N102688* n = Next102688(m, p, mask, value);
        TASK_MANAGER__removeTask__102688(m, p);
        p = n;
    }
}

// 0x102730: kills every task.
u32 func_00102688_u(u32, u32, u32, u32) asm("TASK_MANAGER__killTasks");
u32 TASK_MANAGER__killAllTasks(u32 manager, u32 a1, u32 a2, u32 a3) {
    return func_00102688_u(manager, 0x00000000u, 0x00000000u, a3);
}

// 0x102750: kills every task, then frees the manager (vtable slot 1 with (this, this)).
void func_00102730_v(void*) asm("TASK_MANAGER__killAllTasks");
void TASK_MANAGER__destroy(void** p) {
    func_00102730_v(p);
    (*(void (**)(void*, void*))(*(u8**)p + 4))(p, p);
}

// 0x102788: TASK_MANAGER::create_task(int, int, void (*)(TASK*)).
void* create_task(void* self, int a, int b, void* fn) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
void func_001022c0_t(void*, void*, int, int, void*) asm("TASK__init");
void func_00102528_t(void*, void*) asm("TASK_MANAGER__insertTask");
// Creates a task of the given priority and type with the given function and adds it to the task manager.
void* create_task(void* self, int a, int b, void* fn) {
    typedef void* (*AllocFn)(void*, int, void*);
    void* t = (**(AllocFn**)self)(self, 72, __builtin_return_address(0));
    func_001022c0_t(t, self, a, b, fn);
    func_00102528_t(self, t);
    return t;
}

// 0x102818: creates a coroutine task with its own stack of `size` bytes.
u8* func_00102788(void*, u32, u32, u32);
typedef u8* (*AllocFn)(void*, u32, void*);
// Creates a task that runs as its own coroutine thread, allocating its stack together
// with the task.
u8* TASK_MANAGER__create_thread(void** heap, u32 flags, u32 priority, u32 fn, u32 size) {
    TASK_CO* blk = (TASK_CO*)(*(AllocFn*)*heap)(heap, size + 256, __builtin_return_address(0));
    TASK* task = (TASK*)func_00102788(heap, flags, priority, fn);
    *(u32*)&blk->size = size;
    blk->started = 0;
    *(u32*)&blk->wait = 0;
    *(u32*)&blk->timer = 0;
    task->co = (u32)blk;
    return (u8*)task;
}

// 0x1028b0: runs every task whose flags match (mask, value); ended tasks are unlinked.
struct Task2 { s32 state; u8 pad[36]; u32 flags; u8 pad2[12]; Task2* next; };
struct Mgr2 { u8 pad[8]; Task2* head; u8 pad2[4]; Task2* cur; u8 pad3[252]; Task2* it; };
union UT2 { Task2* p; u8 c; };
extern UT2 task_manager_current_task;
void func_00102350_x1325(Task2*) asm("TASK__exec");
void func_001025f8_m(Mgr2*, Task2*) asm("TASK_MANAGER__removeTask");
static inline Task2* Next2(Mgr2* m, Task2* t, u32 mask, u32 val)
{
    do {
        t = !t ? m->head : t->next;
    } while (t && (t->flags & mask) != val);
    return t;
}
// Runs every task in the task manager whose flags match `val` under `mask`, making each
// the current task while it runs and removing tasks that finished.
void TASK_MANAGER__execTasks(Mgr2* m, u32 mask, u32 val) asm("_Z23TASK_MANAGER__execTasksjjjj");
void TASK_MANAGER__execTasks(Mgr2* m, u32 mask, u32 val)
{
    Task2* t = Next2(m, 0, mask, val);
    while (t) {
        m->it = Next2(m, t, mask, val);
        Task2* saved = task_manager_current_task.p;
        task_manager_current_task.p = t;
        m->cur = t;
        func_00102350_x1325(t);
        task_manager_current_task.p = saved;
        m->cur = 0;
        if (!t->state) func_001025f8_m(m, t);
        Task2* n = m->it;
        if (n && (n->flags & mask) != val) {
            n = Next2(m, n, mask, val);
            m->it = n;
        }
        t = n;
    }
}

// 0x1029e8: runs every task.
u32 func_001028b0_u(u32, u32, u32, u32) asm("TASK_MANAGER__execTasks");
u32 TASK_MANAGER__execAllTasks(u32 manager, u32 a1, u32 a2, u32 a3) {
    return func_001028b0_u(manager, 0x00000000u, 0x00000000u, a3);
}

// 0x102a08: counts the tasks (list head, linked through next).
static inline TASK* next_node(TASK_MANAGER* p, TASK* q) {
    if (!q) return (TASK*)p->head;
    return (TASK*)q->next;
}

s32 TASK_MANAGER__countTasks(TASK_MANAGER* p) {
    s32 n = 0;
    TASK* q = 0;
    while ((q = next_node(p, q))) n++;
    return n;
}

// 0x102a38: is a task with this function in the list?
struct Node38 { u32 key; u8 _4[52]; Node38* next; };
struct List8 { u32 _0; u32 _4; Node38* head; };
// Returns whether the task list holds a task with the given key.
int TASK_MANAGER__hasTask(List8* list, u32 key) {  // list_contains_id
    Node38* n = 0;
    while ((n = !n ? list->head : n->next) != 0) {
        if (n->key == key) return 1;
    }
    return 0;
}
}
