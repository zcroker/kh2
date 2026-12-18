/*
 * System overview (header): YS::OBJ layout as seen through raw offsets in unit_00169f98.cpp. Only
 *   fields that unit_00169f98.cpp touches are named; everything else is padding.
 * Used by: src/anon/unit_00169f98.cpp.
 * Types: U169UnitData, U169ObjCtl, U169Obj, U169BarEntry, U169Collision, U169Sub818Rec, U169Sub818,
 *   U169PrefParty.
 */
#ifndef UNIT_00169F98_OBJ_H
#define UNIT_00169F98_OBJ_H
// YS::OBJ layout as seen through raw offsets in unit_00169f98.cpp.
// Only fields that unit_00169f98.cpp touches are named; everything else is padding.
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/objentry_obj.h"

#define U169_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define U169_CHECK(T, f, off) typedef char check_##T##_##f[(U169_OFFSETOF(T, f) == (off)) ? 1 : -1]


// Unit data record stored at U169Obj.unit_arg[0] by _OVR_set_unit_data.
struct U169UnitData {
    u8 pad_0x0[0x1c];
    u8 appear_way;           // 0x1c get_appear_way
    u8 pad_0x1d;
    u16 serial;              // 0x1e get_serial
    u32 arg[2];              // 0x20 copied to U169Obj.unit_arg[1..2]
    u16 field_28;            // 0x28
    u8 pad_0x2a[0x31 - 0x2a];
    u8 field_31;             // 0x31
};

// Object at U169Obj.ctl (0x0c); called through its vtable.
struct U169ObjCtl {
    void** vt;               // 0x00
    u32 field_4;             // 0x04
    u32 flags_8;             // 0x08
};

struct U169Obj : YsObj {
    u8 pad_0x9b4[0x114];
    u32 field_ac8;           // 0xac8
    u32 field_acc;           // 0xacc
};

U169_CHECK(U169UnitData, appear_way, 0x1c);
U169_CHECK(U169UnitData, serial, 0x1e);
U169_CHECK(U169UnitData, arg, 0x20);
U169_CHECK(U169UnitData, field_28, 0x28);
U169_CHECK(U169UnitData, field_31, 0x31);
U169_CHECK(U169ObjCtl, flags_8, 0x8);
U169_CHECK(U169Obj, field_ac8, 0xac8);
U169_CHECK(U169Obj, field_acc, 0xacc);

// Entry returned by bar_find_nth on U169Obj.objdata_bar (type 3).
struct U169BarEntry {
    u8 pad_0x0[8];
    u32 vm_program;             // 0x08 VM program given to YS__OBJ__start_vm (0 = none)
};
U169_CHECK(U169BarEntry, vm_program, 0x8);

// Record returned by YS__OBJ__search_collision (YS__OBJ__get_collision15_bone_matrix).
struct U169Collision {
    u8 pad_0x0[6];
    u16 bone;                // 0x06 bone index for YS__OBJ__get_bone_matrix
    s16 field_8;             // 0x08 returned as a float
};
U169_CHECK(U169Collision, bone, 0x6);
U169_CHECK(U169Collision, field_8, 0x8);

// Object at U169Obj.field_818 (same view as YsTrapSub818 in unit_00171e58_obj.h).
struct U169Sub818Rec {
    u16 field_0;             // 0x00
    u16 id;                  // 0x02 matched by func_0016b860
};
struct U169Sub818 {
    u32 field_0;             // 0x00
    u32 flags_4;             // 0x04
    U169Sub818Rec* rec;      // 0x08
};
U169_CHECK(U169Sub818, rec, 0x8);

// Party tuning record returned by YS__PREF__Party.
struct U169PrefParty {
    u8 pad_0x0[0x30];
    f32 eye_height;            // 0x30 subtracted from the y of the subjective camera position
};
U169_CHECK(U169PrefParty, eye_height, 0x30);

#endif
