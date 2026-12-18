/*
 * System overview (header): Layouts of the YS::UNIT_GROUP object, its definition record and the
 *   battle object fields used in unit_00199688.cpp. Names are by use where clear, otherwise by
 *   offset.
 * Used by: src/anon/unit_00199688.cpp.
 * Types: UgDefEntry, UgDef, UgListObj, UgPath, UnitGroup.
 */
// Layouts of the YS::UNIT_GROUP object, its definition record and the battle object fields
// used in unit_00199688.cpp. Names are by use where clear, otherwise by offset.
#ifndef UNIT_00199688_STRUCTS_HPP
#define UNIT_00199688_STRUCTS_HPP
#include "../yasui/libys/btlobj_obj.h"
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"
#include <stddef.h>

#define U199688_CHECK(T, f, off) typedef char check199688_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One 64-byte member record of a unit group definition.
struct UgDefEntry {
    u32 obj;            // 0x00 object entry id (func_0016e920 / YS__OBJENTRY__Appear)
    f32 x;              // 0x04 appear position
    f32 y;              // 0x08 appear position y
    f32 z;              // 0x0c appear position z
    f32 field_10;       // 0x10
    f32 angle_14;       // 0x14 appear angle is pi minus this
    f32 field_18;       // 0x18
    u8 kind;            // 0x1c entry kind (switch in the appear code; 2 = level-gated)
    u8 field_1d;
    u16 id;             // 0x1e
    u8 pad_0x20[0x10];
    u8 lv;              // 0x30 minimum group level for the entry to appear
    u8 pad_0x31[0x0f];
};

// Definition record a unit group points to (UnitGroup::def).
struct UgDef {
    u8 type;            // 0x00 group type (6 skips some members)
    u8 field_1;
    u16 id;             // 0x02
    u16 count;          // 0x04 number of entries in e[]
    u16 field_6;
    u16 path_count;     // 0x08 number of path ids in UnitGroup::paths
    u8 pad_0x0a[0x12];
    u32 end_signal;       // 0x1c signal raised with YS__SIGNAL__Call when the group is wiped out
    u16 field_20;       // 0x20
    u8 field_22;        // 0x22
    u8 levelup_at;        // 0x23 level threshold for check_levelup
    u8 levelup_lv;        // 0x24 level passed to check_levelup
    u8 pad_0x25[0x07];
    UgDefEntry e[1];    // 0x2c
};

// Object linked into UnitGroup::list (vtable slot 1 deletes it, next at +0x60).
struct UgListObj {
    void (**vt)(void*); // 0x00
    u8 pad_0x04[0x60 - 0x04];
    UgListObj* next;    // 0x60 next object in the group's list
};
U199688_CHECK(UgListObj, next, 0x60);
U199688_CHECK(UgDefEntry, angle_14, 0x14);
U199688_CHECK(UgDefEntry, kind, 0x1c);

// Path record (YS__UNIT_GROUP__get_path_by_id): 8-byte header, then count 12-byte points.
struct UgPath {
    u8 field_0;
    u8 field_1;
    u16 count;          // 0x02 number of 12-byte points after the header
    u8 field_4;
    u8 id;              // 0x05
    u8 pad_0x06[2];
};
U199688_CHECK(UgPath, id, 0x5);

struct UnitGroup {
    u32 field_0;
    u32 flags;          // 0x04 bit 0: disabled
    UgDef* def;         // 0x08
    void* list;         // 0x0c head of the UgListObj list of spawned members
    u32 field_10;
    f32 field_14;       // 0x14
    s32 field_18;       // 0x18
    s32 field_1c;       // 0x1c
    u8 level;           // 0x20 current group level (raised by level-up, capped at 200)
    u8 pad_0x21[0x0b];
    u16* paths;         // 0x2c path id table (def->path_count entries)
    u32 rtn_param;      // 0x30 value returned by YS::UNIT_GROUP::get_rtn_param
};

// Battle object reached from the unit group code: YS::BTLOBJ (yasui/libys/btlobj_obj.h).
typedef YsBtlObj UgBtlObj;

U199688_CHECK(UgDefEntry, kind, 0x1c);
U199688_CHECK(UgDefEntry, id, 0x1e);
U199688_CHECK(UgDefEntry, lv, 0x30);
typedef char check199688_UgDefEntry_size[(sizeof(UgDefEntry) == 64) ? 1 : -1];
U199688_CHECK(UgDef, id, 0x02);
U199688_CHECK(UgDef, count, 0x04);
U199688_CHECK(UgDef, path_count, 0x08);
U199688_CHECK(UgDef, end_signal, 0x1c);
U199688_CHECK(UgDef, field_20, 0x20);
U199688_CHECK(UgDef, field_22, 0x22);
U199688_CHECK(UgDef, levelup_lv, 0x24);
U199688_CHECK(UgDef, e, 0x2c);
U199688_CHECK(UnitGroup, flags, 0x04);
U199688_CHECK(UnitGroup, def, 0x08);
U199688_CHECK(UnitGroup, list, 0x0c);
U199688_CHECK(UnitGroup, field_14, 0x14);
U199688_CHECK(UnitGroup, field_18, 0x18);
U199688_CHECK(UnitGroup, level, 0x20);
U199688_CHECK(UnitGroup, paths, 0x2c);
U199688_CHECK(UnitGroup, rtn_param, 0x30);
U199688_CHECK(UgBtlObj, group_id, 0xaa8);

#endif
