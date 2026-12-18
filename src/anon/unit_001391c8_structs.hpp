/*
 * The data behind dk::Obj2D, the base of 2D HUD and menu objects. Each object is a node in its
 * manager's two lists, with flags (leave, hide, pause), a group value and the task made by link().
 * The two managers at dk_obj2d_managers (stride 0x70) hold the lists. Used by unit_001391c8.cpp,
 * unit_001374c8.cpp, unit_002b3ac8.cpp, unit_002c2228.cpp and more.
 */
#pragma once

#include "../common/types.h"
#include <stddef.h>

// Data layout behind dk::Obj2D (the class in harata/libdk/obj2d.hpp has no fields).
struct Obj2DData {
    void* vtable;       // 0x00
    u32 next;           // 0x04 next node in the manager's object list (link() appends here)
    u32 next_queue;     // 0x08 next node in the manager's second list (offset 0x0c)
    u32 flags;          // 0x0c bit0 leave, bit1 hide, bit5 pause, ...
    s32 group;          // 0x10 create() state value; leaveGroup() compares it
    u32 task;           // 0x14 TASK created by link()
};
typedef char check_obj2d_next[(offsetof(Obj2DData, next) == 0x04) ? 1 : -1];
typedef char check_obj2d_next_queue[(offsetof(Obj2DData, next_queue) == 0x08) ? 1 : -1];
typedef char check_obj2d_flags[(offsetof(Obj2DData, flags) == 0x0c) ? 1 : -1];
typedef char check_obj2d_group[(offsetof(Obj2DData, group) == 0x10) ? 1 : -1];
typedef char check_obj2d_task[(offsetof(Obj2DData, task) == 0x14) ? 1 : -1];

struct Obj2DList {
    u32 head;
    u32 tail;
};

// One of the two Obj2D managers at dk_obj2d_managers (stride 0x70); dk_obj2d_heap points at the current one.
struct Obj2DManager {
    u32 task_manager;   // 0x00 TASK_MANAGER from TASK_MANAGER__allocTask
    Obj2DList list;     // 0x04 object list (Obj2DData::next)
    Obj2DList queue;    // 0x0c second list (Obj2DData::next_queue)
    u32 allocator;      // 0x14 returned by Obj2D::GetAllocator
    u8 pad_0x18[0x48];
    u32 cur;            // 0x60 node being processed
    u32 field_64;       // 0x64
    u8 pad_0x68[0x8];
};
typedef char check_mgr_list[(offsetof(Obj2DManager, list) == 0x04) ? 1 : -1];
typedef char check_mgr_queue[(offsetof(Obj2DManager, queue) == 0x0c) ? 1 : -1];
typedef char check_mgr_allocator[(offsetof(Obj2DManager, allocator) == 0x14) ? 1 : -1];
typedef char check_mgr_cur[(offsetof(Obj2DManager, cur) == 0x60) ? 1 : -1];
typedef char check_mgr_field_64[(offsetof(Obj2DManager, field_64) == 0x64) ? 1 : -1];
typedef char check_mgr_size[(sizeof(Obj2DManager) == 0x70) ? 1 : -1];

// TASK fields used by the Obj2D task callbacks.
struct Obj2DTask {
    u32 field_0;        // 0x00
    u32 manager;        // 0x04 owning Obj2DManager
    u32 obj;            // 0x08 Obj2DData for per-object tasks
    u8 pad_0x0c[0x24];
    u32 finalizer;      // 0x30
};
typedef char check_task_manager[(offsetof(Obj2DTask, manager) == 0x04) ? 1 : -1];
typedef char check_task_obj[(offsetof(Obj2DTask, obj) == 0x08) ? 1 : -1];
typedef char check_task_finalizer[(offsetof(Obj2DTask, finalizer) == 0x30) ? 1 : -1];
