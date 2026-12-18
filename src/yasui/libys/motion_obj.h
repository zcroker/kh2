/*
 * System overview: the motion (animation) player embedded in every object, field layout only.
 * What it models: YS::MOTION, 0x198 bytes at YS::OBJ+0x140: the current motion, queued motion
 * requests (YsMotionReq: id, blend time, start frame, callback), sound effects started by motions
 * (YsMotionSe) and the list links (YsMotionList).
 * Connections: code is in motion.cpp and unit_00180408.cpp; included by obj_obj.h.
 */
#pragma once

#include "../../common/types.h"
#include "../../common/bar_entry.h"

#define YS_MOTION_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_MOTION_CHECK(T, f, off) typedef char check_##T##_##f[(YS_MOTION_OFFSETOF(T, f) == (off)) ? 1 : -1]

// YS::MOTION (motion playback of an object, 0x198 bytes): the one shared layout. It sits at +0x140
// of every YS::OBJ (YsObj::motion_obj in obj_obj.h; the flat motion_* / flags_160 fields there are
// the same bytes). Fields named from motion.cpp and unit_00180408.cpp (second part of motion.cpp);
// the rest is padding. Included by obj_obj.h, so it must not include any YS::OBJ header.

// One entry of the motion request queue (YS::MOTION::push_queue returns a pointer to one).
struct YsMotionReq {
    s32 id;          // 0x00
    f32 blend;       // 0x04 blend time when starting the motion
    f32 start;       // 0x08 start time (frame) in the motion
    void* fn;        // 0x0c callback run when the request is taken
    u32 flags;       // 0x10 bit 0 set by cont_push
};
YS_MOTION_CHECK(YsMotionReq, flags, 0x10);


struct YsMotion;

// One entry of the sound table filled by YS::MOTION::play_se.
struct YsMotionSe {
    u32 obj;                    // 0x0 handle from YS__STDOBJ__call_se, 0 = free
    u32 key;                    // 0x4 sound key of the playing entry
};

// List of synced motions (YS::MOTION::sync / unsync), linked through YsMotion::sync_next.
struct YsMotionList {
    YsMotion* head;  // 0x00
    YsMotion* tail;  // 0x04 last motion in the list
};

struct YsMotion {
    u8* mset;                   // 0x000 YS::MOTIONSET (free_mset, is_raw)
    u8* hook;                   // 0x004 YS__MOTION__set_hook; set from func_001a97b8(mset, id_to_num())
    u8* obj;                    // 0x008 owning object
    u8* anim;                   // 0x00c animation object with a vtable, 0 = no motion
    u32 anmatr;                 // 0x010 animation attribute flags, probably from the motion file
    s32 cur;                    // 0x014 current motion number
    u8 pad_0x18[8];
    u32 anmatr_20;              // 0x020 masked by reset_anmatr_flag
    u32 flags_24;               // 0x024 bits 0/1 cleared by reset_anmatr_flag
    u32 anmatr_28;              // 0x028 cleared by reset_anmatr_flag
    f32 length;                 // 0x02c returned by get_length for the current motion
    f32 time;                   // 0x030 current playback time in frames (advanced by dt * speed)
    f32 hold;                   // 0x034 loop end time: once time >= hold, time wraps back to loop_start and hold is cleared (0 = none)
    u8 pad_0x38[4];
    u8 queue_3c[0x58];          // 0x03c request queue (4 YsMotionReq + head/tail)
    YsMotionList sync;          // 0x094 list of synced motions (sync / unsync)
    YsMotion* sync_next;        // 0x09c next in the owner's sync list
    f32 field_a0[4];            // 0x0a0 vector cleared by clear_vec_at160
    u8 pad_0xb0[0x20];
    u32 context_d0;             // 0x0d0 kn::Motion context (destroyMotionContext)
    u32 context_d4;             // 0x0d4 kn::Motion context (destroyMotionContext)
    u8 field_d8[0x18];          // 0x0d8 passed to func_001447e0
    u32 capture_a;              // 0x0f0 MOTION::_capture arg a (passed on by capture / start_or_capture)
    u8 pad_0xf4[8];
    u32 capture_b;              // 0x0fc MOTION::_capture arg b
    u32 capture_mset;           // 0x100 mset of the capturing motion, 0 = not captured (motion_start_or_capture)
    u8 pad_0x104[4];
    YsMotionSe se[8];           // 0x108 play_se table
    s32* ref;                   // 0x148 counter incremented by _capture, dropped by motion_release
    s32 disable_effect[16];     // 0x14c effect ids, -1 = free
    u8* effect_head;            // 0x18c list of linked effects (next at +0x2c)
    u8* effect_tail;            // 0x190 last linked effect
    void (*on_end)(void*);      // 0x194 called with obj by motion_release, then cleared
};
YS_MOTION_CHECK(YsMotion, hook, 0x4);
YS_MOTION_CHECK(YsMotion, obj, 0x8);
YS_MOTION_CHECK(YsMotion, cur, 0x14);
YS_MOTION_CHECK(YsMotion, anmatr_20, 0x20);
YS_MOTION_CHECK(YsMotion, flags_24, 0x24);
YS_MOTION_CHECK(YsMotion, length, 0x2c);
YS_MOTION_CHECK(YsMotion, time, 0x30);
YS_MOTION_CHECK(YsMotion, queue_3c, 0x3c);
YS_MOTION_CHECK(YsMotion, sync, 0x94);
YS_MOTION_CHECK(YsMotion, sync_next, 0x9c);
YS_MOTION_CHECK(YsMotion, field_a0, 0xa0);
YS_MOTION_CHECK(YsMotion, context_d0, 0xd0);
YS_MOTION_CHECK(YsMotion, field_d8, 0xd8);
YS_MOTION_CHECK(YsMotion, capture_a, 0xf0);
YS_MOTION_CHECK(YsMotion, capture_b, 0xfc);
YS_MOTION_CHECK(YsMotion, capture_mset, 0x100);
YS_MOTION_CHECK(YsMotion, se, 0x108);
YS_MOTION_CHECK(YsMotion, ref, 0x148);
YS_MOTION_CHECK(YsMotion, disable_effect, 0x14c);
YS_MOTION_CHECK(YsMotion, effect_head, 0x18c);
YS_MOTION_CHECK(YsMotion, on_end, 0x194);
typedef char check_YsMotion_size[(sizeof(YsMotion) == 0x198) ? 1 : -1];

#define YS_MOTION(p) ((YsMotion*)(p))
