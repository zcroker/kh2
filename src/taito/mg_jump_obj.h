#ifndef TAITO_MG_JUMP_OBJ_H
#define TAITO_MG_JUMP_OBJ_H
// Field layout of Ti::MGJump (Pooh jump minigame) and of its settings block (Ti::MGJump::config,
// func_002dc7c8, returns the pointer at this+0x70).
// Replaces the views MgJumpCfg, MgJump (unit_002da040_structs.hpp), MgJumpConfig, MgJumpObj
// (unit_002de3c8_structs.hpp) and Ti::MGJumpLayout (mg_jump.hpp).
// Not the same block: MGOConfig (unit_002d4548_structs.hpp) is Ti::MGOarashi's settings block
// (Ti::MGOarashi::config returns this+0x64, another field of another class; 0xac is a tornado timer there).
#include "../common/types.h"

#define TI_MGJ_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

// Ti::MGJump settings block (0x108 bytes).
struct TiMgJumpConfig {
    f32 field_0;            // 0x00
    u8 pad_0x04[0xc];
    f32 field_10[12];       // 0x10, indexed table
    f32 field_40[13];       // 0x40, indexed table
    f32 field_74;           // 0x74
    u8 pad_0x78[0x18];
    f32 field_90;           // 0x90, stored to K::f92 when the flag is clear
    f32 stick_scale_step;   // 0x94, per-frame step of MGJumpPlayer stick_scale
    f32 stick_scale_min;    // 0x98, lower clamp of MGJumpPlayer stick_scale
    f32 stick_scale_max;    // 0x9c, upper clamp of MGJumpPlayer stick_scale
    f32 field_a0;           // 0xa0, divisor of TiMgJump::field_8068
    f32 cam_angle_end;           // 0xa4, camera angle end
    f32 cam_angle_start;           // 0xa8, camera angle start
    f32 freeze_time;        // 0xac, copied into a gimmick object's timer by MGJumpGimObj::freeze
    u8 pad_0xb0[0x4];
    f32 field_b4;           // 0xb4, used instead of field_0 when TiMgJump::use_alt_config is set
    f32 field_b8;           // 0xb8, stored to K::f92 when the flag is set
    f32 field_bc;           // 0xbc
    f32 field_c0;           // 0xc0
    f32 field_c4;           // 0xc4
    f32 field_c8;           // 0xc8
    f32 voice_param;        // 0xcc, f32 argument of Ti::play_voice_rand
    u8 pad_0xd0[0x8];
    f32 tigger_step;        // 0xd8, x step per direction in ACTION_PO_JUMP_TIGGER::control
    f32 tigger_start_a;     // 0xdc, first float of set_float24_scaled in Tigger start/on_land
    f32 tigger_start_b;     // 0xe0, second float of set_float24_scaled in Tigger start/on_land
    f32 tigger_way_a;       // 0xe4, first float of ACTION_PO_JUMP::decide_way (Tigger)
    f32 tigger_way_b;       // 0xe8, second float of ACTION_PO_JUMP::decide_way (Tigger)
    f32 tigger_near_dist;   // 0xec, distance check against the player (Tigger)
    f32 roo_step;           // 0xf0, x step per direction in ACTION_PO_JUMP_ROO::control
    f32 roo_start_a;        // 0xf4, first float of set_float24_scaled in Roo start/on_land
    f32 roo_start_b;        // 0xf8, second float of set_float24_scaled in Roo start/on_land
    f32 roo_way_a;          // 0xfc, first float of ACTION_PO_JUMP::decide_way (Roo)
    f32 roo_way_b;          // 0x100, second float of ACTION_PO_JUMP::decide_way (Roo)
    f32 roo_near_dist;      // 0x104, distance check against the player (Roo)
};
TI_MGJ_CHECK(TiMgJumpConfig, field_10, 0x10);
TI_MGJ_CHECK(TiMgJumpConfig, field_40, 0x40);
TI_MGJ_CHECK(TiMgJumpConfig, field_74, 0x74);
TI_MGJ_CHECK(TiMgJumpConfig, field_90, 0x90);
TI_MGJ_CHECK(TiMgJumpConfig, stick_scale_step, 0x94);
TI_MGJ_CHECK(TiMgJumpConfig, stick_scale_max, 0x9c);
TI_MGJ_CHECK(TiMgJumpConfig, field_a0, 0xa0);
TI_MGJ_CHECK(TiMgJumpConfig, cam_angle_end, 0xa4);
TI_MGJ_CHECK(TiMgJumpConfig, cam_angle_start, 0xa8);
TI_MGJ_CHECK(TiMgJumpConfig, freeze_time, 0xac);
TI_MGJ_CHECK(TiMgJumpConfig, field_b4, 0xb4);
TI_MGJ_CHECK(TiMgJumpConfig, field_b8, 0xb8);
TI_MGJ_CHECK(TiMgJumpConfig, field_bc, 0xbc);
TI_MGJ_CHECK(TiMgJumpConfig, voice_param, 0xcc);
TI_MGJ_CHECK(TiMgJumpConfig, tigger_step, 0xd8);
TI_MGJ_CHECK(TiMgJumpConfig, tigger_near_dist, 0xec);
TI_MGJ_CHECK(TiMgJumpConfig, roo_step, 0xf0);
TI_MGJ_CHECK(TiMgJumpConfig, roo_near_dist, 0x104);
typedef char check_TiMgJumpConfig_size[(sizeof(TiMgJumpConfig) == 0x108) ? 1 : -1];

// Ti::MGJump (the fields used so far; 0x8078 bytes).
struct TiMgJump {
    u8 pad_0x00[0x64];
    f32 fov;                // 0x64, passed to kn::Projection::setFOV
    f32 cam_radius;           // 0x68, camera orbit radius
    f32 cam_x_scale;           // 0x6c, camera x scale
    s32 config;             // 0x70, settings block (TiMgJumpConfig*), returned by Ti::MGJump::config
    u8 pad_0x74[0xc];
    s32 play_mode;           // 0x80, 2 in mission mode
    u8 pad_0x84[0x8000 - 0x84];
    u8 pad_0x8000[0x60];
    u8 field_8060;          // 0x8060
    u8 pad_0x8061[0x7];
    f32 field_8068;         // 0x8068
    u8 field_806c;          // 0x806c
    u8 pad_0x806d[0x3];
    s32 use_alt_config;         // 0x8070, flag: use field_b4 / field_b8 of the settings
    s32 combo_count;        // 0x8074
};
TI_MGJ_CHECK(TiMgJump, fov, 0x64);
TI_MGJ_CHECK(TiMgJump, config, 0x70);
TI_MGJ_CHECK(TiMgJump, play_mode, 0x80);
TI_MGJ_CHECK(TiMgJump, field_8060, 0x8060);
TI_MGJ_CHECK(TiMgJump, field_8068, 0x8068);
TI_MGJ_CHECK(TiMgJump, field_806c, 0x806c);
TI_MGJ_CHECK(TiMgJump, use_alt_config, 0x8070);
TI_MGJ_CHECK(TiMgJump, combo_count, 0x8074);
typedef char check_TiMgJump_size[(sizeof(TiMgJump) == 0x8078) ? 1 : -1];

#endif
