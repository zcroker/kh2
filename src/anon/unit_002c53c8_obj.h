// Field layouts used by src/anon/unit_002c53c8.cpp (worldmap objects and worldmap::Player).
// Only the fields that file touches are named; the rest is padding.
#ifndef UNIT_002C53C8_OBJ_H
#define UNIT_002C53C8_OBJ_H

#include <stddef.h>
#include "../common/types.h"

#define WM53_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Task block of the task started by dk__WM_EXIT__jumpGumiMenu (0x2c5418).
struct WmExitTask {
    u8 pad_0x0[0x4];
    u32 stage_no;  // 0x4: passed to setGumiBattleStageNo
};
WM53_CHECK(WmExitTask, stage_no, 0x4);

// World-map object built by 0x2c5508 on top of YS::STDOBJ (vtable 0x361ca0), 2560 bytes
// (the size the factory 0x2c5710 allocates).
struct WmObj {
    u32 vtbl;               // 0x0
    u8 pad_0x4[0x104];
    u32 flags_108;          // 0x108: hide_obj sets 0x42, show_obj clears them
    u32 flags_10c;          // 0x10c: ctor sets 0x200; hide/show set/clear 0x100
    u8 pad_0x110[0x9f4 - 0x110];
    u32 field_9f4;          // 0x9f4: fifth ctor argument, returned by 0x2c55a8
    u32 effect;             // 0x9f8: ryj::EFFECT* from ryj__PAX__start, killed in destroy
    u8 pad_0x9fc[0xa00 - 0x9fc];
};
WM53_CHECK(WmObj, flags_108, 0x108);
WM53_CHECK(WmObj, flags_10c, 0x10c);
WM53_CHECK(WmObj, field_9f4, 0x9f4);
WM53_CHECK(WmObj, effect, 0x9f8);
typedef char check_WmObj_size[(sizeof(WmObj) == 0xa00) ? 1 : -1];

// Target record copied in Player::_OVR_exec_command_player (a YS::TARGET).
struct WmQuad { u32 v[4]; };
struct WmTarget { u32 a; WmQuad b; };
struct WmTargetSrc { u32 f0; WmTarget r; };

// Sub-object at WmFieldCommand +0x9f8.
struct WmCmdSlot {
    u8 pad_0x0[0x26];
    u16 field_26;                   // 0x26: command elem id for YS__COMMAND_ELEM__Get
    u8 pad_0x28[0x4];
    s32* field_2c;                  // 0x2c
};
WM53_CHECK(WmCmdSlot, field_26, 0x26);
WM53_CHECK(WmCmdSlot, field_2c, 0x2c);

// Object reached through Player +0xb44 (passed to YS__FIELD_COMMAND__set_minigame).
struct WmFieldCommand {
    u8 pad_0x0[0xc];
    u8 field_c[0x4ac - 0xc];        // 0xc: passed to landingGumi / landingWorld
    u8 menu[0x9f8 - 0x4ac];         // 0x4ac: YS::COMMAND_MENU
    WmCmdSlot slot;                 // 0x9f8
};
WM53_CHECK(WmFieldCommand, field_c, 0xc);
WM53_CHECK(WmFieldCommand, menu, 0x4ac);
WM53_CHECK(WmFieldCommand, slot, 0x9f8);

// worldmap::Player (vtable 0x361d00), built on YS::PLAYER by 0x2c5850.
struct WmPlayer {
    void** vt;                      // 0x0
    u8 pad_0x4[0x1c];
    f32 field_20[4];                // 0x20: zeroed by touch_barrier
    u8 pad_0x30[0x588 - 0x30];
    u32 flags_588;                  // 0x588: ctor sets 0x20000000
    u8 pad_0x58c[0x9f4 - 0x58c];
    WmTarget target;                // 0x9f4: copied from field_b40->r
    u8 pad_0xa08[0xabc - 0xa08];
    u32 flags_abc;                  // 0xabc: ctor sets 0x10
    u8 pad_0xac0[0xb38 - 0xac0];
    u32 field_b38;                  // 0xb38: passed to 0x2c6c60 by ObjCamera::start
    u8 pad_0xb3c[0x4];
    u8* field_b40;                  // 0xb40: YS::TARGET source (word 0 kind, word 1 id)
    WmFieldCommand* field_cmd;      // 0xb44
    u8 pad_0xb48[0xb70 - 0xb48];
    u8 warp[0xbc4 - 0xb70];         // 0xb70: worldmap::Warp
    u32 field_bc4;                  // 0xbc4: cleared by the ctor
    u8 pad_0xbc8[0xbd0 - 0xbc8];
    u32 dash_effect;                // 0xbd0: YS::SINGLETON_EFFECT (start 0x2c5f78, endDash)
    u32 dark_effect[2];             // 0xbd4: YS::SINGLETON_EFFECT pair for checkDark
};
WM53_CHECK(WmPlayer, field_20, 0x20);
WM53_CHECK(WmPlayer, flags_588, 0x588);
WM53_CHECK(WmPlayer, target, 0x9f4);
WM53_CHECK(WmPlayer, flags_abc, 0xabc);
WM53_CHECK(WmPlayer, field_b38, 0xb38);
WM53_CHECK(WmPlayer, field_b40, 0xb40);
WM53_CHECK(WmPlayer, field_cmd, 0xb44);
WM53_CHECK(WmPlayer, warp, 0xb70);
WM53_CHECK(WmPlayer, field_bc4, 0xbc4);
WM53_CHECK(WmPlayer, dash_effect, 0xbd0);
WM53_CHECK(WmPlayer, dark_effect, 0xbd4);

#endif
