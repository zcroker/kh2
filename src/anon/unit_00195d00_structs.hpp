/*
 * Save points (YS::SAVEPOINT, a YS::STDOBJ) and helpers: the controller object, the motion and the
 * effect handle of the save point. Also uses YsVm and TASK. Used by unit_00195d00.cpp.
 */
// Small struct views used by unit_00195d00 (YS::SAVEPOINT and helpers).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "unit_0016c770_vm.hpp"         // YsVm
#include "../sasa/event_layout.hpp"     // TASK (func_00102c18 task, global/task.h)

#define U195D00_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// YS::SAVEPOINT (a YS::STDOBJ). Only the fields used in this unit.
struct YsSavePoint {
    void* vtbl;             // 0x000
    u8 pad_0x4[8];
    void* ctl;              // 0x00c controller object (vtable slot 2 called by func_00195dc8)
    u8 pad_0x10[0x130];
    u8 motion[0x448];       // 0x140 YS::MOTION (size unknown)
    u32 flags_588;          // 0x588
    u8 pad_0x58c[0x468];
    u32 pax_9f4;            // 0x9f4 effect handle from YS__OBJ__start_pax(p, 1, ...)
    u32 pax_9f8;            // 0x9f8 effect handle from YS__OBJ__start_pax(p, 2, ...)
    u8 effect_request;           // 0x9fc requests the 0x9f8 effect for one frame
    u8 field_9fd;           // 0x9fd
};
U195D00_CHECK(YsSavePoint, ctl, 0xc);
U195D00_CHECK(YsSavePoint, motion, 0x140);
U195D00_CHECK(YsSavePoint, flags_588, 0x588);
U195D00_CHECK(YsSavePoint, pax_9f4, 0x9f4);
U195D00_CHECK(YsSavePoint, pax_9f8, 0x9f8);
U195D00_CHECK(YsSavePoint, field_9fd, 0x9fd);
