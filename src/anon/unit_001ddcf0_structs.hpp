/*
 * System overview (header): Struct layouts used by src/anon/unit_001ddcf0.cpp (ryj::PAX effect
 *   sets, users and managers).
 * Used by: src/anon/unit_001ddcf0.cpp.
 * Types: U1DDCF0_PaxData, U1DDCF0_PaxHeader, U1DDCF0_PaxEntry, U1DDCF0_PaxSet, U1DDCF0_Effect,
 *   U1DDCF0_PaxUser, U1DDCF0_PaxManager.
 */
// Struct layouts used by src/anon/unit_001ddcf0.cpp (ryj::PAX effect sets, users and managers).
#ifndef UNIT_001DDCF0_STRUCTS_HPP
#define UNIT_001DDCF0_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U1DDCF0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// PAX data block: the word at 0x0c is the offset of its EFFECT_DATA from the block start.
struct U1DDCF0_PaxData {
    u8 pad_0[0xc];
    u32 effect_off;         // 0x0c offset of the EFFECT_DATA from the start of the block
};
U1DDCF0_CHECK(U1DDCF0_PaxData, effect_off, 0xc);

// PAX header: number of entries at 0x08.
struct U1DDCF0_PaxHeader {
    u8 pad_0[8];
    s32 count;              // 0x08 number of entries
};
U1DDCF0_CHECK(U1DDCF0_PaxHeader, count, 0x8);

// 80-byte PAX entry.
struct U1DDCF0_PaxEntry {
    u16 field_0;            // 0x00
    u16 id;                 // 0x02 looked up by ryj__PAX__start
    u8 group;               // 0x04 matched by start_group / kill_group
    u8 pad_5[3];
    u64 mask;               // 0x08 matched by func_001de2e0
    u8 pad_10[0x50 - 0x10];
};
U1DDCF0_CHECK(U1DDCF0_PaxEntry, id, 0x2);
U1DDCF0_CHECK(U1DDCF0_PaxEntry, group, 0x4);
U1DDCF0_CHECK(U1DDCF0_PaxEntry, mask, 0x8);
typedef char check_size_U1DDCF0_PaxEntry[(sizeof(U1DDCF0_PaxEntry) == 80) ? 1 : -1];

// PAX set: header and entry table.
struct U1DDCF0_PaxSet {
    u32 hdr;                // 0x00 U1DDCF0_PaxHeader*
    u32 entries;            // 0x04 U1DDCF0_PaxEntry[]
};
U1DDCF0_CHECK(U1DDCF0_PaxSet, entries, 0x4);

// Effect object a PAX user drives: flag word at 0x08 (bit 26 tested).
struct U1DDCF0_Effect {
    u8 pad_0[8];
    s32 flags;              // 0x08 effect flag word (bit 26 tested)
};
U1DDCF0_CHECK(U1DDCF0_Effect, flags, 0x8);

// PAX user node (list at PAX manager+0x0c).
struct U1DDCF0_PaxUser {
    u8 pad_0[0x40];
    u32 effect;             // 0x40 U1DDCF0_Effect*
    u32 entry;              // 0x44 U1DDCF0_PaxEntry*
    u8 pad_48[0x60 - 0x48];
    u32 next;               // 0x60 next PAX user in the manager list
};
U1DDCF0_CHECK(U1DDCF0_PaxUser, effect, 0x40);
U1DDCF0_CHECK(U1DDCF0_PaxUser, entry, 0x44);
U1DDCF0_CHECK(U1DDCF0_PaxUser, next, 0x60);

// PAX manager (global list at ryj_pax_list).
struct U1DDCF0_PaxManager {
    u8 pad_0[0xc];
    u32 users;              // 0x0c head of the user list
    u8 pad_10[4];
    u32 next;               // 0x14 next PAX manager in ryj_pax_list
};
U1DDCF0_CHECK(U1DDCF0_PaxManager, users, 0xc);
U1DDCF0_CHECK(U1DDCF0_PaxManager, next, 0x14);

#endif
