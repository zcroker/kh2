/*
 * System overview: the object entry record (one 0x60-byte row of the object table).
 * What it models: the static description of an object kind that YS::OBJ+0x08 points at: id, type
 * and sub type, skeleton count, model name and motion set name (used to build file paths), part
 * number and weight. Read by the YS::OBJ::get_* methods and by YS::CACHE_BUFF when loading.
 * Main struct: YsObjEntry.
 */
#pragma once
// YS::OBJ entry record (0x60 bytes, the entry table stride; YS::OBJ+0x08 points at one; read by the
// YS::OBJ::get_* methods): the one shared field layout.
// Replaces the views U169ObjEntry (unit_00169f98), YsObjEntry (unit_0016e8f8), StdObjEntry
// (unit_00197fe0), YsObjInfo (unit_0019ba60) and U170Sub8 (unit_00170f58).
#include "../../common/types.h"
#include <stddef.h>

struct YsObjEntry {
    u32 id;                  // 0x00 get_entry_id
    u8 type;                 // 0x04 get_type; switched on by YS::CACHE_BUFF::ReadRequest, indexes D_0036c278
    u8 sub_type;             // 0x05 get_sub_type
    u8 field_6;              // 0x06
    u8 skeleton_num;         // 0x07 get_skeleton_num
    char name[32];           // 0x08 used by make_apdx_path / make_mset_path
    char mset_name[32];      // 0x28 is_exist_mset tests its first char
    union {
        u8 flags;            // 0x48 bit 0 tested before make_apdx_path
        u16 flags16;         // 0x48 bit 3 = place in the air (YS__OBJ__is_entry_fly, YS__UNIT_GROUP__RandomPos);
                             //      bit 6 passed to YS::OBJOCC::init
    };
    u8 field_4a;             // 0x4a
    u8 pad_0x4b[1];
    u16 part_num;            // 0x4c get_part_num; get_partram key
    u16 field_4e;            // 0x4e passed to YS__PREF__Party, YS::WEAPON_ENTRY::Get, func_00195858
    f32 weight;              // 0x50 YS__OBJ__get_weight
    u8 field_54;             // 0x54
    u8 pad_0x55[2];
    s8 field_57;             // 0x57
    u16 field_58[4];         // 0x58
};
typedef char check_YsObjEntry_type[(offsetof(YsObjEntry, type) == 0x04) ? 1 : -1];
typedef char check_YsObjEntry_skeleton_num[(offsetof(YsObjEntry, skeleton_num) == 0x07) ? 1 : -1];
typedef char check_YsObjEntry_name[(offsetof(YsObjEntry, name) == 0x08) ? 1 : -1];
typedef char check_YsObjEntry_mset_name[(offsetof(YsObjEntry, mset_name) == 0x28) ? 1 : -1];
typedef char check_YsObjEntry_flags[(offsetof(YsObjEntry, flags16) == 0x48) ? 1 : -1];
typedef char check_YsObjEntry_field_4a[(offsetof(YsObjEntry, field_4a) == 0x4a) ? 1 : -1];
typedef char check_YsObjEntry_part_num[(offsetof(YsObjEntry, part_num) == 0x4c) ? 1 : -1];
typedef char check_YsObjEntry_field_4e[(offsetof(YsObjEntry, field_4e) == 0x4e) ? 1 : -1];
typedef char check_YsObjEntry_weight[(offsetof(YsObjEntry, weight) == 0x50) ? 1 : -1];
typedef char check_YsObjEntry_field_54[(offsetof(YsObjEntry, field_54) == 0x54) ? 1 : -1];
typedef char check_YsObjEntry_field_57[(offsetof(YsObjEntry, field_57) == 0x57) ? 1 : -1];
typedef char check_YsObjEntry_field_58[(offsetof(YsObjEntry, field_58) == 0x58) ? 1 : -1];
typedef char check_YsObjEntry_size[(sizeof(YsObjEntry) == 0x60) ? 1 : -1];
