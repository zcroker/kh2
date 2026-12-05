// Object returned by func_00102c80 (only the task manager word is known).
#pragma once
#include "../common/types.h"

struct TaskMgrHolder {
    u32 field_0;
    u32 task_mgr;   // 0x4 TASK_MANAGER passed to func_00102788 / create_thread / killTasks
};
typedef char check_TaskMgrHolder_task_mgr[(((u32)&((TaskMgrHolder*)0)->task_mgr) == 0x4) ? 1 : -1];
