/*
 * The command indication (YS::INDICATION, a kind of YS::FIELD_COMMAND) and the player object it
 * reads. YsIndication holds the show/hide flag and a pointer to the player once set up;
 * YsIndPlayer is the player as seen here (vtable, its YS::SHEET and the field command data). Used
 * by unit_001d68e0.cpp.
 */
#ifndef UNIT_001D68E0_OBJ_H
#define UNIT_001D68E0_OBJ_H
#include "../common/types.h"
#include <stddef.h>

// Player object as seen from YS::INDICATION (only the fields used here).
struct YsIndPlayer {
    u8** vtbl;                 // 0x0 vtable (slot +64 polled while counter == 1)
    u8 pad_0x4[0x48c - 0x4];
    u32 sheet;                 // 0x48c YS::SHEET (0 = none)
    u8 pad_0x490[0xb38 - 0x490];
    u32 field_b38;             // 0xb38 passed to YS__FIELD_COMMAND__initialize
};

// YS::INDICATION (derives from YS::FIELD_COMMAND / PLAYER_COMMAND).
struct YsIndication {
    u8 pad_0x0[0x20];
    u32 flags_20;              // 0x20 bit 0 toggled by show/hide pair
    u8 pad_0x24[0x9e0 - 0x24];
    YsIndPlayer* field_9e0;    // 0x9e0 player when already initialised
    u8 pad_0x9e4[0x9f8 - 0x9e4];
    u8 field_9f8[0xa18 - 0x9f8]; // 0x9f8 sub-object passed to recom_release_and_init
    u32 flags_a18;             // 0xa18 bit 0
    u8 pad_0xa1c[0xac0 - 0xa1c];
    u8 lockon[0xaf0 - 0xac0];  // 0xac0 YS::LOCKON
    u32 flags;                 // 0xaf0 bit 0 lockon on, bit 1 shown
    YsIndPlayer* player;       // 0xaf4 current player (0 = not started)
    u8 counter;                // 0xaf8 frames until func_001d6ab0
};

// YS::SUMMON_TABLE entry (64 bytes) and table (sys_sumn).
struct YsSummonEnt {
    u16 id;                    // 0x0 compared with the requested id
    u16 item_id;               // 0x2 passed to func_001a3570
    u8 pad_0x4[0x40 - 0x4];
};
struct YsSummonTable {
    u32 field_0;               // 0x0
    s32 count;                 // 0x4 number of entries
    YsSummonEnt e[1];          // 0x8
};

// Entry returned by YS__FORM_LEVEL__GetSummonTable.
struct YsSummonLevelEnt {
    u16 field_0;               // 0x0
    u16 item;                  // 0x2 item given on level up (0 = none)
    s32 exp;                   // 0x4 experience needed for this level
};

// Save data at saveram_battle (only the fields used here).
struct YsSaveData {
    u8 pad_0x0[0x1036];
    u8 summon_level;           // 0x1036 raised on summon level up
    u8 pad_0x1037[0x11f4 - 0x1037];
    s32 summon_exp;            // 0x11f4 summon experience toward next level
};

#define U1D68E0_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
U1D68E0_CHECK(YsIndPlayer, sheet, 0x48c);
U1D68E0_CHECK(YsIndPlayer, field_b38, 0xb38);
U1D68E0_CHECK(YsIndication, flags_20, 0x20);
U1D68E0_CHECK(YsIndication, field_9e0, 0x9e0);
U1D68E0_CHECK(YsIndication, field_9f8, 0x9f8);
U1D68E0_CHECK(YsIndication, flags_a18, 0xa18);
U1D68E0_CHECK(YsIndication, lockon, 0xac0);
U1D68E0_CHECK(YsIndication, flags, 0xaf0);
U1D68E0_CHECK(YsIndication, player, 0xaf4);
U1D68E0_CHECK(YsIndication, counter, 0xaf8);
U1D68E0_CHECK(YsSummonEnt, item_id, 0x2);
typedef char check_YsSummonEnt_size[(sizeof(YsSummonEnt) == 0x40) ? 1 : -1];
U1D68E0_CHECK(YsSummonTable, count, 0x4);
U1D68E0_CHECK(YsSummonTable, e, 0x8);
U1D68E0_CHECK(YsSummonLevelEnt, item, 0x2);
U1D68E0_CHECK(YsSummonLevelEnt, exp, 0x4);
U1D68E0_CHECK(YsSaveData, summon_level, 0x1036);
U1D68E0_CHECK(YsSaveData, summon_exp, 0x11f4);

#endif
