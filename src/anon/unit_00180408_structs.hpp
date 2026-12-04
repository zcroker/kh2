#pragma once
// Field layout of YS::MOTION as seen from src/anon/unit_00180408.cpp (second part of motion.cpp).
// Same object as YsMotion in src/yasui/libys/motion_obj.h (names kept the same), extended up to
// 0x198 with the fields this file touches. Only offsets seen here are named.
#include "../common/types.h"

#define M180_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define M180_CHECK(T, f, off) typedef char check_##T##_##f[(M180_OFFSETOF(T, f) == (off)) ? 1 : -1]

// One entry of the sound table filled by YS::MOTION::play_se.
struct YsMotionSe {
    u32 obj;                    // 0x0 handle from YS__STDOBJ__call_se, 0 = free
    u32 key;                    // 0x4
};

struct YsMotion180 {
    u8* mset;                   // 0x000 YS::MOTIONSET
    u8* field_4;                // 0x004
    u8* obj;                    // 0x008 owning object
    u8* anim;                   // 0x00c animation object with a vtable, 0 = no motion
    u32 anmatr;                 // 0x010
    s32 cur;                    // 0x014 current motion id
    u8 pad_0x18[8];
    u32 anmatr_20;              // 0x020 masked by reset_anmatr_flag
    u32 flags_24;               // 0x024 bits 0/1 cleared by reset_anmatr_flag
    u32 anmatr_28;              // 0x028 cleared by reset_anmatr_flag
    f32 length;                 // 0x02c returned by get_length for the current motion
    f32 time;                   // 0x030
    f32 hold;                   // 0x034
    u8 pad_0x38[0xf0 - 0x38];
    u32 field_f0;               // 0x0f0
    u8 pad_0xf4[8];
    u32 field_fc;               // 0x0fc
    u32 field_100;              // 0x100
    u8 pad_0x104[4];
    YsMotionSe se[8];           // 0x108 play_se table
    s32* ref;                   // 0x148 counter dropped by motion_release
    s32 disable_effect[16];     // 0x14c effect ids, -1 = free
    u8* effect_head;            // 0x18c list of linked effects (next at +0x2c)
    u8* effect_tail;            // 0x190
    void (*on_end)(void*);      // 0x194 called with obj by motion_release, then cleared
};
M180_CHECK(YsMotion180, obj, 0x8);
M180_CHECK(YsMotion180, cur, 0x14);
M180_CHECK(YsMotion180, anmatr_20, 0x20);
M180_CHECK(YsMotion180, length, 0x2c);
M180_CHECK(YsMotion180, time, 0x30);
M180_CHECK(YsMotion180, field_f0, 0xf0);
M180_CHECK(YsMotion180, field_fc, 0xfc);
M180_CHECK(YsMotion180, field_100, 0x100);
M180_CHECK(YsMotion180, se, 0x108);
M180_CHECK(YsMotion180, ref, 0x148);
M180_CHECK(YsMotion180, disable_effect, 0x14c);
M180_CHECK(YsMotion180, effect_head, 0x18c);
M180_CHECK(YsMotion180, on_end, 0x194);

// Object that owns a YS::MOTION at 0x140 (seen from YS::MOTION::capture).
struct YsMotionOwner180 {
    u8 pad_0x0[0x140];
    YsMotion180 motion;         // 0x140
};
M180_CHECK(YsMotionOwner180, motion, 0x140);
