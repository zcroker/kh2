#ifndef GLOBAL_TASK_H
#define GLOBAL_TASK_H

#include "../common/types.h"
#include <stddef.h>

// Task manager types (code at 0x1022c0-0x102a70).

// Coroutine block of a thread task: 256-byte header, then the task's own stack.
struct TASK_CO {
    u8 pad_0x0[0xf0];
    u8 started;      // 0xf0: set once the coroutine has been entered
    u8 pad_0xf1[3];
    s32 wait;        // 0xf4: frames left to wait
    f32 timer;       // 0xf8: seconds left to wait
    s32 size;        // 0xfc: stack size in bytes
    u8 stack[1];     // 0x100
};

struct EvVObj;

// One task (72 bytes), as made by TASK_MANAGER__create_thread / func_00102c18.
// The one shared definition: the views YsGameOverTask (unit_001ada38_structs.hpp), YsU1bTask
// (unit_001b2780_obj.h), U1b87a0Task (unit_001b87a0_obj.h), EvObjTask (unit_0022d358_structs.hpp),
// EvTask (sasa/event_layout.hpp), Task2edb38 (unit_002ecdb0_structs.hpp) and YsSumTask (summon_obj.h)
// stopped at 0x34 (the finalizer); they were this task, not a separate thread block.
struct TASK {
    u32 fn;          // 0x00: task function
    union {
        u32 user[8]; // 0x04: words the creator fills in (thread arguments)
        struct {
            union {              // 0x04
                u8* arg;         // argument object (YsU1bTask)
                u32 obj;         // target actor (EvObjTask)
                s32 arg_s;       // read-work index (event_free_read_wk_task, old EvObjTask::arg)
                f32 arg_f;       // timer / argument word (old EvTask::field_4)
            };
            union {              // 0x08
                u32 work;        // allocated work (EvObjTask; old YsU1bTask::field_8)
                u8* work_p;      // old EvTask::work.p
                f32 work_f;      // old EvTask::work.f
                f32* work_fp;    // old EvTask::work.fp
                EvVObj* work_obj; // old EvTask::work.obj
            };
            s32 which;           // 0x0c: scale axis selector (EvObjTask)
        };
    };
    u32 manager;     // 0x24: owning TASK_MANAGER
    u32 flags;       // 0x28: matched by (mask, value) in the kill/exec walks
    u32 priority;    // 0x2c: list sort key
    union {          // 0x30: exit hook, called by TASK__finish (old TASK::exit_fn)
        u32 finalizer;
        void* finalizer_p;       // YsGameOverTask, EvTask, YsSumTask (old end_hook / field_30)
        void (*finalizer_fn)();  // YsU1bTask
    };
    u32 co;          // 0x34: TASK_CO block (0 for plain tasks)
    u32 next;        // 0x38
    u32 prev;        // 0x3c
    u32 field_40;
    u32 field_44;
};

// Task manager (288 bytes).
class TASK_MANAGER {
public:
    static void Create(void* mem, u32 size);

    u32 vtable;      // 0x00
    u32 allocator;   // 0x04
    u32 head;        // 0x08
    u32 tail;        // 0x0c
    u32 current;     // 0x10: task being run
    u8 pad_0x14[0xc];
    u8 jmpbuf[0xf0]; // 0x20: resume context used by the coroutine helpers
    u32 iter;        // 0x110: next task of the running walk
    u8 pad_0x114[0xc];
};

#define TASK_CHECK(T, f, o) typedef char check_##T##_##f[(offsetof(T, f) == (o)) ? 1 : -1]
TASK_CHECK(TASK_CO, started, 0xf0);
TASK_CHECK(TASK_CO, wait, 0xf4);
TASK_CHECK(TASK_CO, timer, 0xf8);
TASK_CHECK(TASK_CO, size, 0xfc);
TASK_CHECK(TASK, user, 0x04);
TASK_CHECK(TASK, manager, 0x24);
TASK_CHECK(TASK, flags, 0x28);
TASK_CHECK(TASK, priority, 0x2c);
TASK_CHECK(TASK, arg, 0x04);
TASK_CHECK(TASK, work, 0x08);
TASK_CHECK(TASK, which, 0x0c);
TASK_CHECK(TASK, finalizer, 0x30);
TASK_CHECK(TASK, co, 0x34);
TASK_CHECK(TASK, next, 0x38);
TASK_CHECK(TASK, field_44, 0x44);
TASK_CHECK(TASK_MANAGER, current, 0x10);
TASK_CHECK(TASK_MANAGER, jmpbuf, 0x20);
TASK_CHECK(TASK_MANAGER, iter, 0x110);
typedef char check_TASK_size[(sizeof(TASK) == 72) ? 1 : -1];
typedef char check_TASK_MANAGER_size[(sizeof(TASK_MANAGER) == 288) ? 1 : -1];

#endif
