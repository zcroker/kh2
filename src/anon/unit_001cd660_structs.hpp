/*
 * The attack chooser and crowd events. YS::CHOOSE_ATTACK holds the owner object, an attack table
 * (count plus 0x48-byte entries) and a bit set of enabled entries; YS::CROWD_EVENT is a YS::STDOBJ
 * that points to its parent crowd object. Used by unit_001cd660.cpp.
 */
#pragma once
// Data layouts used by src/anon/unit_001cd660.cpp (YS::CHOOSE_ATTACK, YS::CROWD_EVENT).
#include <stddef.h>
#include "../common/types.h"
#include "../yasui/libys/party_obj.h"
#include "unit_00185d10_obj.h"

// YS::CHOOSE_ATTACK as read by select_entry.
struct YsChooseAttack {
    u8 pad_0x0[0x40];
    u8* obj;              // 0x40 owner (its field_154 is compared with the entry id)
    void* table;          // 0x44 attack table (count + 0x48-byte entries)
    u8 pad_0x48[0x18];
    u32 enabled[1];       // 0x60 bit set: one bit per table entry
};
YS_CHECK_OFFSET(YsChooseAttack, obj, 0x40);
YS_CHECK_OFFSET(YsChooseAttack, table, 0x44);
YS_CHECK_OFFSET(YsChooseAttack, enabled, 0x60);

// YS::CROWD_EVENT (a YS::STDOBJ subclass); only its own members past the base are named.
struct YsCrowdEvent {
    u8 pad_0x0[0x9f4];
    u8* crowd;            // 0x9f4 parent YS::CROWDOBJ (inc_child/dec_child)
    void* effect_param;   // 0x9f8 D_01d5b9e0, passed to YS::CROWDEFFECT
};
YS_CHECK_OFFSET(YsCrowdEvent, crowd, 0x9f4);
YS_CHECK_OFFSET(YsCrowdEvent, effect_param, 0x9f8);

// YS::CROWDOBJ as seen from YS::CROWD_EVENT.
struct YsCrowdObj {
    u8 pad_0x0[0x9f4];
    u8* pool;             // 0x9f4 YS::SIZEBLOCK pool for the crowd effects (allocator at +0x14)
};
YS_CHECK_OFFSET(YsCrowdObj, pool, 0x9f4);
