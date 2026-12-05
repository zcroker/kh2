// Struct layouts used by src/anon/unit_0016e8f8.cpp (YS::CACHE_BUFF header list).
#ifndef UNIT_0016E8F8_STRUCTS_HPP
#define UNIT_0016E8F8_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

// One entry of the YS::CACHE_BUFF linked list (head pointer ys_cache_buff_list).
struct YsCacheHeader {
    u8 type;          // 0x00: 1 = ReadRequestApdx, 2 = ReadRequestPack
    u8 state;         // 0x01: 0 idle, 3 done (IsFlushingList)
    u16 ref_count;    // 0x02: incremented by Alloc
    char name[32];    // 0x04: strcpy'd in init
    u32 flags;        // 0x24
    s32 priority;     // 0x28: returned by GetPriority, compared by Destroy
    u32 size;         // 0x2c
    u32 addr;         // 0x30: returned by Alloc
    u32 field_34;     // 0x34
    union {
        u32 field_38;
        struct { s16 field_38_lo; s16 field_3a; } s;
    } u38;            // 0x38
    YsCacheHeader* next; // 0x3c
};

#define U16E8F8_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
U16E8F8_CHECK(YsCacheHeader, state, 0x01);
U16E8F8_CHECK(YsCacheHeader, ref_count, 0x02);
U16E8F8_CHECK(YsCacheHeader, name, 0x04);
U16E8F8_CHECK(YsCacheHeader, flags, 0x24);
U16E8F8_CHECK(YsCacheHeader, priority, 0x28);
U16E8F8_CHECK(YsCacheHeader, size, 0x2c);
U16E8F8_CHECK(YsCacheHeader, addr, 0x30);
U16E8F8_CHECK(YsCacheHeader, field_34, 0x34);
U16E8F8_CHECK(YsCacheHeader, u38, 0x38);
U16E8F8_CHECK(YsCacheHeader, next, 0x3c);
typedef char check_YsCacheHeader_size[(sizeof(YsCacheHeader) == 0x40) ? 1 : -1];

// Object entry record (Tz::JmInfo::GetCharaData / YS::OBJENTRY path builders).
struct YsObjEntry {
    u32 id;              // 0x00
    u8 type;             // 0x04: switched on by ReadRequest, indexes D_0036c278
    u8 pad_05[3];
    char name[32];       // 0x08: used by make_apdx_path / make_mset_path
    char mset_name[32];  // 0x28: is_exist_mset tests its first char
    union {
        u8 flags;        // 0x48: bit 0 tested before make_apdx_path
        u16 flags16;     // 0x48: bit 3 = place in the air (YS__UNIT_GROUP__RandomPos)
    };
    u8 pad_4a[2];
    u16 field_4c;        // 0x4c: get_partram key
    u16 field_4e;        // 0x4e: passed to YS::WEAPON_ENTRY::Get
    u8 pad_50[7];
    s8 field_57;         // 0x57
    u16 field_58[4];     // 0x58
};
U16E8F8_CHECK(YsObjEntry, type, 0x04);
U16E8F8_CHECK(YsObjEntry, name, 0x08);
U16E8F8_CHECK(YsObjEntry, mset_name, 0x28);
U16E8F8_CHECK(YsObjEntry, flags, 0x48);
U16E8F8_CHECK(YsObjEntry, field_4c, 0x4c);
U16E8F8_CHECK(YsObjEntry, field_4e, 0x4e);
U16E8F8_CHECK(YsObjEntry, field_57, 0x57);
U16E8F8_CHECK(YsObjEntry, field_58, 0x58);
typedef char check_YsObjEntry_size[(sizeof(YsObjEntry) == 0x60) ? 1 : -1];

#endif
