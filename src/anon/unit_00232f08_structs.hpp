/*
 * Event (cutscene) script commands for actors and motions (sa::EVENT). The event object entry has
 * the object's resource id and the object once it has appeared; the read work is a partial view of
 * the event file reader. Used by unit_00232f08.cpp.
 */
// Small struct views used by unit_00232f08 (sa::EVENT sequence commands).
#pragma once
#include "../common/types.h"
#include <stddef.h>
#include "../sasa/event_layout.hpp"   // EvCmdH, EvVObj (the task is TASK, global/task.h)

#define U232F08_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Event object entry returned by func_00227d10.
struct EvObjEnt {
    u32 res;                // 0x0 object resource id (| 0x40000000 for YS__OBJENTRY__Appear)
    u32 field_4;            // 0x4
    u8* obj;                // 0x8 the object once it has appeared
};
U232F08_CHECK(EvObjEnt, obj, 0x8);

// Read work returned by sa__EVENT__get_read_wk_by_name_sub (partial view).
struct EvReadWk {
    u8 pad_0x0[8];
    u8 field_8;             // 0x08 0: the delete-mark task is started
    u8 pad_0x9[0xb];
    u32 binarc;           // 0x14 passed to func_0017f430
};
U232F08_CHECK(EvReadWk, field_8, 0x8);
U232F08_CHECK(EvReadWk, binarc, 0x14);
