/*
 * System overview (header): Jiminy journal flag block (0x968 bytes, allocated by
 *   Tz::JmNewInfo::Init; pointer at jm_new_info_flags, a second block with the same layout at
 *   jm_complete_flags). Each field is a bit array (bit n = word n>>5, mask 1<<(n&31)).
 * Used by: src/anon/unit_002a99c8.cpp.
 * Types: JmSram, JmDataHdr, JmInfoEnt, JigsawEnt, TreasureEnt.
 */
#ifndef UNIT_002A99C8_STRUCTS_HPP
#define UNIT_002A99C8_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

// Jiminy journal flag block (0x968 bytes, allocated by Tz::JmNewInfo::Init; pointer at jm_new_info_flags,
// a second block with the same layout at jm_complete_flags). Each field is a bit array (bit n = word n>>5,
// mask 1<<(n&31)). Array lengths only mark where the next known field starts; code indexes past them.
struct JmSram {
    u32 bits_0[17];       // 0x000
    u32 bits_44[16];      // 0x044, one word per entry (indexed by entry key)
    u32 bits_84[1];       // 0x084
    u32 bits_88[3];       // 0x088
    u32 bits_94[6];       // 0x094
    u32 bits_ac[16];      // 0x0ac, one word per entry (indexed by entry key)
    u32 bits_ec[16];      // 0x0ec
    u32 bits_12c[4];      // 0x12c
    u32 bits_13c[1];      // 0x13c
    u32 bits_140[1];      // 0x140
    u32 bits_144[10][2];  // 0x144, two words per entry
    u32 bits_194[10][2];  // 0x194, two words per entry
    u8 pad_1e4[0x968 - 0x1e4];
};
typedef char check_JmSram_44[(offsetof(JmSram, bits_44) == 0x44) ? 1 : -1];
typedef char check_JmSram_84[(offsetof(JmSram, bits_84) == 0x84) ? 1 : -1];
typedef char check_JmSram_88[(offsetof(JmSram, bits_88) == 0x88) ? 1 : -1];
typedef char check_JmSram_94[(offsetof(JmSram, bits_94) == 0x94) ? 1 : -1];
typedef char check_JmSram_ac[(offsetof(JmSram, bits_ac) == 0xac) ? 1 : -1];
typedef char check_JmSram_ec[(offsetof(JmSram, bits_ec) == 0xec) ? 1 : -1];
typedef char check_JmSram_12c[(offsetof(JmSram, bits_12c) == 0x12c) ? 1 : -1];
typedef char check_JmSram_13c[(offsetof(JmSram, bits_13c) == 0x13c) ? 1 : -1];
typedef char check_JmSram_140[(offsetof(JmSram, bits_140) == 0x140) ? 1 : -1];
typedef char check_JmSram_144[(offsetof(JmSram, bits_144) == 0x144) ? 1 : -1];
typedef char check_JmSram_194[(offsetof(JmSram, bits_194) == 0x194) ? 1 : -1];
typedef char check_JmSram_size[(sizeof(JmSram) == 0x968) ? 1 : -1];

// Header of a table returned by Tz::JmInfo::GetData(n) (func_00294000); the entries follow at +0x10.
struct JmDataHdr {
    u32 field_0;
    u32 field_4;
    s32 count;            // number of entries
    u32 field_c;
};
typedef char check_JmDataHdr_count[(offsetof(JmDataHdr, count) == 8) ? 1 : -1];
typedef char check_JmDataHdr_size[(sizeof(JmDataHdr) == 0x10) ? 1 : -1];

// 36-byte entry of the Tz::JmInfo::GetData(3) table (after JmDataHdr).
struct JmInfoEnt {
    s8 id;                // 0x00 compared with the page id
    u8 pad_1[3];
    u16 flag;             // 0x04 bit index into jm_new_info_flags / jm_complete_flags
    u8 pad_6[0x24 - 6];
};
typedef char check_JmInfoEnt_flag[(offsetof(JmInfoEnt, flag) == 4) ? 1 : -1];
typedef char check_JmInfoEnt_size[(sizeof(JmInfoEnt) == 0x24) ? 1 : -1];

// Entry walked by YS::JIGSAW::Each.
struct JigsawEnt {
    u8 field_0;
    u8 field_1;
    u8 pad_2[2];
    u8 area_world;        // 0x04 passed to Tz::Jiminy::AreaWorld2JmWorld
    u8 pad_5[3];
    u16 id;               // 0x08
};
typedef char check_JigsawEnt_area_world[(offsetof(JigsawEnt, area_world) == 4) ? 1 : -1];
typedef char check_JigsawEnt_id[(offsetof(JigsawEnt, id) == 8) ? 1 : -1];

// Entry walked by YS::TREASURE::TABLE::Each.
struct TreasureEnt {
    u8 field_0;
    u8 field_1;
    u16 item;             // passed to YS::ITEM_TABLE::Get
    u8 field_4;
    u8 area_world;        // passed to Tz::Jiminy::AreaWorld2JmWorld
    u8 pad_6[2];
    u16 progress_flag;    // YS::PROGRESS::CheckFlag id; 0 and 0x800 = none
};
typedef char check_TreasureEnt_item[(offsetof(TreasureEnt, item) == 2) ? 1 : -1];
typedef char check_TreasureEnt_8[(offsetof(TreasureEnt, progress_flag) == 8) ? 1 : -1];

#endif
