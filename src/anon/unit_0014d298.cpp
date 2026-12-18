/*
 * System overview: two worker threads.
 * What it does in the game: a worker is started with a callback and stack in the first free of the
 *   two slots (its own semaphore, priority 40 plus the slot); its loop runs the callback and then
 *   waits on its semaphore forever; a shared semaphore lets the main thread wait for them; other
 *   functions set up the thread priority and semaphores, wake both workers and clear a slot.
 * Globals: D_0037a800. Connections: the PS2 kernel thread and semaphore calls.
 */
#include "../common/types.h"

// Two worker threads (0x14d298-0x14d680). Each runs a callback, then waits on its own semaphore;
// a shared semaphore lets the main thread wait for them.

struct SemaParam { s32 currentCount, maxCount, initCount, numWaitThreads; u32 attr, option; };
struct ThreadParam {
    s32 status;
    void (*func)(s32);
    void* stack;
    s32 stackSize;
    void* gpReg;
    s32 initPriority;
    s32 currentPriority;
    u32 attr, option;
    s32 waitType, waitId, wakeupCount;
};

extern "C" {
s32 CreateThread(ThreadParam*);
s32 ChangeThreadPriority(s32, s32);
s32 GetThreadId(void);
s32 CreateSema(SemaParam*);
s32 SignalSema(s32);
s32 iSignalSema(s32);
s32 WaitSema(s32);
s32 ReferSemaStatus(s32, SemaParam*);
s32 iReferSemaStatus(s32, SemaParam*);
s32 StartThread(s32, s32);  // StartThread
extern u8 D_0037a800;          // _gp
}

struct SEMA {
    SemaParam p;
    s32 id;
    SEMA() {
        p.currentCount = 0;
        p.initCount = 0;
        p.maxCount = 1;
        p.option = 0;
        p.numWaitThreads = 0;
        p.attr = 0;
    }
    void create() { id = CreateSema(&p); }
    void wait() { WaitSema(id); }
    void signal() {
        SemaParam st;
        ReferSemaStatus(id, &st);
        if (st.numWaitThreads) SignalSema(id);
    }
    void isignal() {
        SemaParam st;
        iReferSemaStatus(id, &st);
        if (st.numWaitThreads) iSignalSema(id);
    }
};

struct THREAD {
    s32 tid;
    ThreadParam tp;
    THREAD() {
        tp.func = 0;
        tp.stack = 0;
        tp.stackSize = 0;
        tp.initPriority = 0;
        tp.gpReg = &D_0037a800;
        tp.status = 0;
        tp.currentPriority = 0;
        tp.attr = 0;
        tp.option = 0;
        tp.waitType = 0;
        tp.waitId = 0;
        tp.wakeupCount = 0;
    }
};

struct WORKER : THREAD {
    SEMA sema;
    void (*cb)(void*);
    void* arg;
    ~WORKER() {}
};

extern "C" {
SEMA worker_sema;
WORKER worker_pool[2];

// Worker thread loop: runs the slot's callback, then waits on its semaphore, forever.
static void func_0014d298(s32 i) {
    WORKER* w = &worker_pool[i];
    for (;;) {
        if (w->cb) w->cb(w->arg);
        worker_pool[i].sema.wait();
    }
}

void worker_clear_slot(s32 i) {
    worker_pool[i].cb = 0;
    worker_pool[i].arg = 0;
}

// Worker thread setup: sets this thread's priority and creates the worker semaphore and slots.
void worker_system_init(void) {
    struct NoTail { ~NoTail() {} } nt;
    ChangeThreadPriority(GetThreadId(), 30);
    worker_sema.create();
    worker_clear_slot(0);
    worker_clear_slot(1);
}

// Starts a worker thread with `func(arg)` on stack `stack` of `size` bytes in the first
// free of the two worker slots: creates its semaphore and thread (priority 40 + slot)
// and starts it.
void worker_start(void* stack, s32 size, void (*func)(void*), void* arg) {
    s32 i;
    s32 off;
    for (i = 0, off = 0; i < 2; i++, off += 88) {
        WORKER* e = &worker_pool[i];
        if (e->cb == 0) {
            e->cb = func;
            e->arg = arg;
            e->sema.id = CreateSema((SemaParam*)((u8*)&worker_pool[0].sema.p + off));
            e->tp.func = func_0014d298;
            e->tp.stack = stack;
            e->tp.stackSize = size;
            e->tp.initPriority = i + 40;
            e->tid = CreateThread(&e->tp);
            StartThread(e->tid, i);
            return;
        }
    }
}

void worker_wait_all(void) {
    s32 i;
    for (i = 0; i < 2; i++) worker_pool[i].sema.wait();
}

// Wakes both worker threads.
void worker_signal_all(void) {
    s32 i;
    worker_sema.wait();
    for (i = 0; i < 2; i++) worker_pool[i].sema.signal();
}

void worker_isignal_main(void) {
    worker_sema.isignal();
}

}
