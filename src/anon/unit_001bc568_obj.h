#pragma once

#include "../common/types.h"

// Memory layouts used by unit_001bc568.cpp (YS::COMMAND_MENU, YS::PLAYER_COMMAND and the objects
// they point at). Only the fields that file touches are named; the rest is padding.

#define YSC_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YSC_CHECK(T, f, off) typedef char check_##T##_##f[(YSC_OFFSETOF(T, f) == (off)) ? 1 : -1]

struct YsCmdPlayer;

// Object at YS::OBJ +0xc.
struct YsCmdObjSub {
    u8 pad_0[8];
    u32 flags;                  // 0x8
};

// YS::OBJ (the player object a PLAYER_COMMAND belongs to, prize targets).
struct YsCmdObj {
    void** vtbl;                // 0x0
    u8 pad_4[8];
    YsCmdObjSub* field_c;       // 0xc
    u8 pad_10[0x48c - 0x10];
    u8* sheet;                  // 0x48c YS::SHEET
    u8 pad_490[0x588 - 0x490];
    u32 flags_588;              // 0x588
    u8 pad_58c[0xacc - 0x58c];
    s32 field_acc;              // 0xacc prize counter
    u8 pad_ad0[0xb40 - 0xad0];
    u8* field_b40;              // 0xb40
    u8 pad_b44[0xb50 - 0xb44];
    s32 field_b50;              // 0xb50 mode
};
YSC_CHECK(YsCmdObj, field_c, 0xc);
YSC_CHECK(YsCmdObj, sheet, 0x48c);
YSC_CHECK(YsCmdObj, flags_588, 0x588);
YSC_CHECK(YsCmdObj, field_acc, 0xacc);
YSC_CHECK(YsCmdObj, field_b40, 0xb40);
YSC_CHECK(YsCmdObj, field_b50, 0xb50);

// YS::COMMAND_ELEM (command table record, from YS__COMMAND_ELEM__Get).
struct YsCmdElem {
    u16 field_0;    // 0x0
    u16 kind;       // 0x2
    s16 field_4;    // 0x4
    s8 submenu;     // 0x6 menu opened by this command (< 0: none)
    u8 field_7;     // 0x7
    u8 pad_8[0x1c - 0x8];
    u8 field_1c;    // 0x1c
};
YSC_CHECK(YsCmdElem, submenu, 0x6);
YSC_CHECK(YsCmdElem, field_1c, 0x1c);

// YS::COMMAND_SLOT, 12 bytes (an entry of a command menu).
struct YsCmdSlot {
    u16 flags;      // 0x0 (bit 0: linked)
    u16 id;         // 0x2 COMMAND_ELEM id
    u8 field_4;     // 0x4
    u8 state;       // 0x5 (< 4: usable)
    u8 field_6;     // 0x6
    u8 pad_7;
    u32 field_8;    // 0x8
};
YSC_CHECK(YsCmdSlot, state, 0x5);
YSC_CHECK(YsCmdSlot, field_8, 0x8);

// YS::COMMAND_MENU, 116 bytes.
struct YsCmdMenu {
    s32 index;          // 0x0 menu number inside the PLAYER_COMMAND
    YsCmdPlayer* owner; // 0x4
    s32 count;          // 0x8
    YsCmdSlot slot[8];  // 0xc
    s32 cursor;         // 0x6c
    u32 cursor_id;      // 0x70 id of the slot under the cursor
};
YSC_CHECK(YsCmdMenu, slot, 0xc);
YSC_CHECK(YsCmdMenu, cursor, 0x6c);
YSC_CHECK(YsCmdMenu, cursor_id, 0x70);

// Pad state read by the menus.
struct YsCmdPad {
    u64 field_0;    // 0x0
    u64 trig;       // 0x8 button bits
};

// Override entry of a PLAYER_COMMAND, 36 bytes.
struct YsCmdOverride {
    YsCmdSlot slot;     // 0x0
    u32 data[5];        // 0xc
    u8 level;           // 0x20
    u8 pad_21[3];
};
YSC_CHECK(YsCmdOverride, data, 0xc);
YSC_CHECK(YsCmdOverride, level, 0x20);

// YS::PLAYER_COMMAND.
struct YsCmdPlayer {
    void** vtbl;                // 0x0
    u8 pad_4[4];                // 0x4 YS::COMMAND
    u32 field_8;                // 0x8 request bits
    u8 pad_c[0x20 - 0xc];
    u32 flags;                  // 0x20
    YsCmdMenu menu[19];         // 0x24
    YsCmdMenu** sp;             // 0x8c0 top of the open-menu stack (0 when empty)
    YsCmdOverride over[7];      // 0x8c4
    u8 special[0x20];           // 0x9c0 YS::SPECIAL_COMMAND
    YsCmdObj* obj;              // 0x9e0 player object
    YsCmdPad* pad;              // 0x9e4
    YsCmdMenu* stack[4];        // 0x9e8 open-menu stack
    u8 field_9f8[0xa18 - 0x9f8];// 0x9f8 YS::RECOM
    s32 field_a18;              // 0xa18
    u8 field_a1c[0xa40 - 0xa1c];// 0xa1c
    f32 field_a40;              // 0xa40
    u16 field_a44[7];           // 0xa44
    u8 field_a52[0xa5c - 0xa52];// 0xa52 summon list
    u32 target[3];              // 0xa5c target object per slot of menu[4]
    u8 changein_tgt[3][20];     // 0xa68 YS::TARGET per slot of menu[8]
    s32 field_aa4;              // 0xaa4 menu number
    u32 field_aa8;              // 0xaa8
    u32 field_aac;              // 0xaac
    u32 field_ab0;              // 0xab0 bit mask
};
YSC_CHECK(YsCmdPlayer, field_8, 0x8);
YSC_CHECK(YsCmdPlayer, flags, 0x20);
YSC_CHECK(YsCmdPlayer, menu, 0x24);
YSC_CHECK(YsCmdPlayer, sp, 0x8c0);
YSC_CHECK(YsCmdPlayer, over, 0x8c4);
YSC_CHECK(YsCmdPlayer, special, 0x9c0);
YSC_CHECK(YsCmdPlayer, obj, 0x9e0);
YSC_CHECK(YsCmdPlayer, pad, 0x9e4);
YSC_CHECK(YsCmdPlayer, stack, 0x9e8);
YSC_CHECK(YsCmdPlayer, field_a18, 0xa18);
YSC_CHECK(YsCmdPlayer, field_a40, 0xa40);
YSC_CHECK(YsCmdPlayer, field_a44, 0xa44);
YSC_CHECK(YsCmdPlayer, field_a52, 0xa52);
YSC_CHECK(YsCmdPlayer, target, 0xa5c);
YSC_CHECK(YsCmdPlayer, changein_tgt, 0xa68);
YSC_CHECK(YsCmdPlayer, field_aa4, 0xaa4);
YSC_CHECK(YsCmdPlayer, field_ab0, 0xab0);

// YS::PRIZEBOX (a YS::OBJ, 0x9f0 bytes, allocated by YS__PRIZEBOX__Appear).
struct YsPrizeBox {
    void** vtbl;                // 0x0
    u8 pad_4[0x20 - 0x4];
    f32 vel[4];                 // 0x20 velocity (x, y, z)
    u8 pad_30[0x3c - 0x30];
    f32 scale;                  // 0x3c
    u8 pad_40[0x108 - 0x40];
    u32 flags_108;              // 0x108
    u8 pad_10c[0x588 - 0x10c];
    u32 flags_588;              // 0x588 (0x40000: prize box)
    u8 pad_58c[0x9b4 - 0x58c];
    u32 item;                   // 0x9b4 item id
    f32 scale_base;             // 0x9b8
    f32 time;                   // 0x9bc fly-to-getter time left
    f32 time_max;               // 0x9c0
    u8 pad_9c4[0x9d0 - 0x9c4];
    f32 dir[4];                 // 0x9d0 offset from the getter at pickup
    u32 state;                  // 0x9e0 bits (1: landed, 4: taken)
    s32 bounce;                 // 0x9e4 bounce count
    YsCmdObj* getter;           // 0x9e8
    u8 pad_9ec[4];
};
YSC_CHECK(YsPrizeBox, vel, 0x20);
YSC_CHECK(YsPrizeBox, scale, 0x3c);
YSC_CHECK(YsPrizeBox, flags_108, 0x108);
YSC_CHECK(YsPrizeBox, flags_588, 0x588);
YSC_CHECK(YsPrizeBox, item, 0x9b4);
YSC_CHECK(YsPrizeBox, time_max, 0x9c0);
YSC_CHECK(YsPrizeBox, dir, 0x9d0);
YSC_CHECK(YsPrizeBox, getter, 0x9e8);
typedef char check_YsPrizeBox_size[(sizeof(YsPrizeBox) == 0x9f0) ? 1 : -1];

#define YS_PRIZE(p) ((YsPrizeBox*)(p))
#define YS_CMDOBJ(p) ((YsCmdObj*)(p))
#define YS_CMDMENU(p) ((YsCmdMenu*)(p))
#define YS_CMDPLAYER(p) ((YsCmdPlayer*)(p))
