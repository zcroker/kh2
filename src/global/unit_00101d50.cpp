#include "../common/types.h"

// Game entry (0x101d50-0x102298): main() sets up the task manager on a 64 KB static heap, starts
// every subsystem and runs the task manager once per frame for ever. The rest is the process list:
// a PROC owns its own task manager; PROC::start (vtable slot 0) stops the processes that share one
// of its mask bits and starts a coroutine task (func_00101ea8) that waits until no other process
// with those bits is listed, links the PROC in, calls init, runs its tasks until the state is 3,
// calls end, drains and frees its task manager, then unlinks it.

struct TASK_MANAGER;
struct TASK;
struct PROC;

extern "C" {
void sound_system_init(void);
void func_00105a10(void);
TASK_MANAGER* func_00102508(void*, u32);
void YS__CACHE_BUFF__init_heap(void);
void sceDmaReset(u32);
void sceVpu0Reset(void);
void rand_seed(u32);
void iop_reboot_and_load_modules(void);
void dk_boot_init_dbuf(void);
void YS__CACHE_BUFF__start_thread(void);
void REGION__Detect(void);
void TITLE__BootInit(void);
void func_00168f18(void);
void dk_boot_start_tasks(void);
void ryj__EFFECT__boot_init_nop(void);
void sa__EVENT__BootInit(void);
void yi_reset_all(void);
void func_0011b3e0(void);
void TITLE__Init(void);
void FIELD__Init(void);
void MENU__initialize(void);
void SHOP__Init(void);
void Tz__MenuCommon__BootInit(void);
void GUMIBATTLE__Init(void);
void GUMIMENU__Init(void);
void dk_wm_gumi_noop(void);
void SAVERAM__Init(void*);
void TASK_MANAGER__execAllTasks(TASK_MANAGER*);
void func_00102448(TASK*, u32);
void TASK_MANAGER__killAllTasks(TASK_MANAGER*);
void TASK_MANAGER__destroy(TASK_MANAGER*);
s32 TASK_MANAGER__countTasks(TASK_MANAGER*);
TASK* TASK_MANAGER__create_thread(TASK_MANAGER*, u32, u32, void (*)(TASK*), u32);
void pad_lock_all(void);
void func_0014a4b0(void);
void pad_unlock_all(void);
void dk__SoftReset__enable(void);

void func_00101d50(void);
void func_00101d68(void);
void func_00101ea8(TASK*);
void func_001021d0(void);
void GAME_MODE__enable(void);
}

struct TASK {
    u32 _0;
    PROC* owner;    // 04
};

struct PROC {
    virtual void start();               // 0x102080
    virtual void init(TASK* t);         // 0x102130
    virtual void end(TASK* t);          // 0x102158
    TASK_MANAGER* tasks;                // 04
    u32 _08;
    PROC* next;                         // 0c
    u32 _10;
    u32 mask;                           // 14
    u32 prio;                           // 18
    s32 state;                          // 1c: 1 running, 3 stopping
    void (*init_fn)(TASK*);             // 20
    void (*end_fn)(TASK*);              // 24
    u32 stack;                          // 28
};

struct PROC_LIST {
    PROC* head;
    PROC* tail;
    PROC_LIST() { head = tail = 0; }
    PROC* next(PROC* p) {
        if (!p) return head;
        return p->next;
    }
    void push_front(PROC* p) {
        if (!head) {
            tail = p;
            head = p;
            p->next = 0;
        } else {
            p->next = head;
            head = p;
        }
    }
    // Inlined into func_00101ea8 like the original.
    __attribute__((always_inline)) void remove(PROC* p) {
        PROC* prev;
        if (p == head) {
            head = p->next;
            prev = 0;
        } else {
            prev = head;
            while (prev->next != p) prev = prev->next;
            prev->next = p->next;
        }
        if (p == tail) tail = prev;
        p->next = 0;
    }
};

TASK_MANAGER* D_0032b91c;
u32 main_frame_counter;
static u8 s_heap[0x10000];
static PROC_LIST s_procs;

extern u8 save_data[];
extern PROC title_mode;

void func_00101d50(void) {
    sound_system_init();
}

// Boot setup of the game: resets DMA and VU0, starts the cache buffer heap and thread,
// seeds the random generator, reboots the IOP and loads its modules, and sets up the
// display buffers.
void func_00101d68(void) {
    func_00105a10();
    D_0032b91c = func_00102508(s_heap, sizeof(s_heap));
    YS__CACHE_BUFF__init_heap();
    sceDmaReset(1);
    sceVpu0Reset();
    rand_seed(0x00875b2f);
    iop_reboot_and_load_modules();
    dk_boot_init_dbuf();
    YS__CACHE_BUFF__start_thread();
    REGION__Detect();
    TITLE__BootInit();
    func_00168f18();
    func_00101d50();
    dk_boot_start_tasks();
    ryj__EFFECT__boot_init_nop();
    sa__EVENT__BootInit();
    yi_reset_all();
    func_0011b3e0();
    TITLE__Init();
    FIELD__Init();
    MENU__initialize();
    SHOP__Init();
    Tz__MenuCommon__BootInit();
    GUMIBATTLE__Init();
    GUMIMENU__Init();
    dk_wm_gumi_noop();
    SAVERAM__Init(save_data);
    title_mode.start();
    for (;;) {
        TASK_MANAGER__execAllTasks(D_0032b91c);
        main_frame_counter = (main_frame_counter + 1) % 1000;
    }
}

// Runs the process that owns task `t`: waits until no other running process shares its mask, calls
// init, runs its tasks each frame until its state becomes 3, then kills the tasks, calls end,
// waits for them to finish and removes the process.
void func_00101ea8(TASK* t) {
    PROC* self = t->owner;
    for (;;) {
        PROC* p = 0;
        while ((p = s_procs.next(p)) != 0) {
            if (p->mask & self->mask) break;
        }
        if (!p) break;
        func_00102448(t, 0);
    }
    self->state = 1;
    s_procs.push_front(self);
    self->init(t);
    while (self->state != 3) {
        if (self->state == 1) TASK_MANAGER__execAllTasks(self->tasks);
        func_00102448(t, 0);
    }
    TASK_MANAGER__killAllTasks(self->tasks);
    self->end(t);
    while (TASK_MANAGER__countTasks(self->tasks) > 0) {
        TASK_MANAGER__execAllTasks(self->tasks);
        func_00102448(t, 0);
    }
    TASK_MANAGER__destroy(self->tasks);
    self->tasks = 0;
    self->state = 0;
    s_procs.remove(self);
}

// Starts a process: marks every process sharing its mask as running and creates its task
// thread.
void PROC::start() {
    if (state != 3) {
        PROC* p = 0;
        while ((p = s_procs.next(p)) != 0) {
            if (p->mask & mask) {
                p->state = 3;
                func_001021d0();
            }
        }
        TASK_MANAGER__create_thread(D_0032b91c, mask, prio, func_00101ea8, stack)->owner = this;
    }
}

void PROC::init(TASK* t) {
    if (init_fn) init_fn(t);
}

void PROC::end(TASK* t) {
    if (end_fn) end_fn(t);
}

// Collects every running process; returns the count.
extern "C" s32 GAME_MODE__getExecMode(PROC** out) {
    PROC* p = 0;
    s32 count = 0;
    while ((p = s_procs.next(p)) != 0) {
        if (p->state == 1) {
            *out++ = p;
            count++;
        }
    }
    return count;
}

void func_001021d0(void) {
    pad_lock_all();
    func_0014a4b0();
}

void GAME_MODE__enable(void) {
    pad_unlock_all();
    dk__SoftReset__enable();
}

// First running process, or 0.
extern "C" PROC* GAME_MODE__getCurrent(void) {
    PROC* p = 0;
    while ((p = s_procs.next(p)) != 0) {
        if (p->state == 1) return p;
    }
    return 0;
}
