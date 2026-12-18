/*
 * System overview (header): Field layouts used by src/anon/unit_002c53c8.cpp (worldmap objects and
 *   worldmap::Player). Only the fields that file touches are named; the rest is padding.
 * Used by: src/anon/unit_002c53c8.cpp.
 * Types: WmExitTask, WmObj, WmTargetSrc, WmPlayer.
 */
// Field layouts used by src/anon/unit_002c53c8.cpp (worldmap objects and worldmap::Player).
// Only the fields that file touches are named; the rest is padding.
#ifndef UNIT_002C53C8_OBJ_H
#define UNIT_002C53C8_OBJ_H

#include <stddef.h>
#include "../yasui/libys/obj_obj.h"
#include "../yasui/libys/stdobj_obj.h"
#include "../yasui/libys/target_obj.h"
#include "../common/types.h"
#include "../yasui/libys/playercommand_obj.h"

#define WM53_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// Task block of the task started by dk__WM_EXIT__jumpGumiMenu (0x2c5418).
struct WmExitTask {
    u8 pad_0x0[0x4];
    u32 stage_no;  // 0x4: passed to setGumiBattleStageNo
};
WM53_CHECK(WmExitTask, stage_no, 0x4);

// World-map object built by 0x2c5508 on top of YS::STDOBJ (vtable 0x361ca0), 2560 bytes
// (the size the factory 0x2c5710 allocates).
struct WmObj : YsStdObj {
    u32 field_9f4;          // 0x9f4: fifth ctor argument, returned by 0x2c55a8
    u32 effect;             // 0x9f8: ryj::EFFECT* from ryj__PAX__start, killed in destroy
    u8 pad_0x9fc[0x4];
};
WM53_CHECK(WmObj, field_9f4, 0x9f4);
WM53_CHECK(WmObj, effect, 0x9f8);
typedef char check_WmObj_size[(sizeof(WmObj) == 0xa00) ? 1 : -1];

// Target record copied in Player::_OVR_exec_command_player (a YS::TARGET).
struct WmTargetSrc { u32 f0; YsTarget r; };

// WmCmdSlot (YS::RECOM at WmFieldCommand +0x9f8) is defined in playercommand_obj.h.

// Object reached through Player +0xb44 (passed to YS__FIELD_COMMAND__set_minigame).
typedef YsPlayerCommand WmFieldCommand;  // YS::FIELD_COMMAND (playercommand_obj.h)

// worldmap::Player (vtable 0x361d00), built on YS::PLAYER by 0x2c5850.
struct WmPlayer : YsObj {
    u8 pad_0x9b4[0x40];
    YsTarget target;                // 0x9f4: copied from target_src->r
    u8 pad_0xa08[0xb4];
    u32 flags_abc;                  // 0xabc: ctor sets 0x10
    u8 pad_0xac0[0x78];
    u32 field_b38;                  // 0xb38: passed to 0x2c6c60 by ObjCamera::start
    u8 pad_0xb3c[0x4];
    u8* target_src;                  // 0xb40: YS::TARGET source (word 0 kind, word 1 id)
    WmFieldCommand* field_cmd;      // 0xb44
    u8 pad_0xb48[0x28];
    u8 warp[0xbc4 - 0xb70];         // 0xb70: worldmap::Warp
    u32 field_bc4;                  // 0xbc4: cleared by the ctor
    u8 pad_0xbc8[0x8];
    u32 dash_effect;                // 0xbd0: YS::SINGLETON_EFFECT (start 0x2c5f78, endDash)
    u32 dark_effect[2];             // 0xbd4: YS::SINGLETON_EFFECT pair for checkDark
};
WM53_CHECK(WmPlayer, target, 0x9f4);
WM53_CHECK(WmPlayer, flags_abc, 0xabc);
WM53_CHECK(WmPlayer, field_b38, 0xb38);
WM53_CHECK(WmPlayer, target_src, 0xb40);
WM53_CHECK(WmPlayer, field_cmd, 0xb44);
WM53_CHECK(WmPlayer, warp, 0xb70);
WM53_CHECK(WmPlayer, field_bc4, 0xbc4);
WM53_CHECK(WmPlayer, dash_effect, 0xbd0);
WM53_CHECK(WmPlayer, dark_effect, 0xbd4);

#endif
