#pragma once

#include "../../common/types.h"
#include "party_obj.h"

// Memory layout of a YS::MOTION object (motion playback of an object; it sits at +0x140 of the
// owning object, see YsPartyObj::motion_140), as seen from motion.cpp.
// Only the fields motion.cpp touches through raw offsets are named; the rest is padding.

// One entry of the motion request queue (YS::MOTION::push_queue returns a pointer to one).
struct YsMotionReq {
    s32 id;          // 0x00
    f32 blend;       // 0x04
    f32 start;       // 0x08
    void* fn;        // 0x0c
    u32 flags;       // 0x10 bit 0 set by cont_push
};
YS_CHECK_OFFSET(YsMotionReq, flags, 0x10);

// Entry of a BAR archive (returned by bar_find_nth / bar_find_named).
struct YsBarEntry {
    u32 field_0;     // 0x00
    u32 field_4;     // 0x04
    u32 data;        // 0x08 entry data
    u32 field_c;     // 0x0c
};
YS_CHECK_OFFSET(YsBarEntry, data, 0x8);

struct YsMotion;

// List of synced motions (YS::MOTION::sync / unsync), linked through YsMotion::sync_next.
struct YsMotionList {
    YsMotion* head;  // 0x00
    YsMotion* tail;  // 0x04
};

struct YsMotion {
    u8* mset;                   // 0x000 YS::MOTIONSET (free_mset, is_raw)
    u8* field_4;                // 0x004 set from func_001a97b8(mset, id_to_num())
    u8* obj;                    // 0x008 owning object
    u8* anim;                   // 0x00c animation object with a vtable
    u32 anmatr;                 // 0x010
    s32 cur;                    // 0x014 current motion number
    u8 pad_0x18[0xc];
    u32 flags_24;               // 0x024
    u8 pad_0x28[8];
    f32 time;                   // 0x030
    f32 hold;                   // 0x034
    u8 pad_0x38[4];
    u8 queue_3c[0x58];          // 0x03c request queue (4 YsMotionReq + head/tail)
    YsMotionList sync;          // 0x094 list of synced motions (sync / unsync)
    YsMotion* sync_next;        // 0x09c next in the owner's sync list
    f32 field_a0[4];            // 0x0a0 vector cleared by clear_vec_at160
    u8 pad_0xb0[0x20];
    u32 context_d0;             // 0x0d0 kn::Motion context (destroyMotionContext)
    u32 context_d4;             // 0x0d4 kn::Motion context (destroyMotionContext)
    u8 field_d8[0x18];          // 0x0d8 passed to func_001447e0
    u32 field_f0;               // 0x0f0
    u8 pad_0xf4[8];
    u32 field_fc;               // 0x0fc
    u32 field_100;              // 0x100
    u8 pad_0x104[0x44];
    s32* ref;                   // 0x148 counter incremented by _capture
};
YS_CHECK_OFFSET(YsMotion, field_4, 0x4);
YS_CHECK_OFFSET(YsMotion, cur, 0x14);
YS_CHECK_OFFSET(YsMotion, flags_24, 0x24);
YS_CHECK_OFFSET(YsMotion, time, 0x30);
YS_CHECK_OFFSET(YsMotion, queue_3c, 0x3c);
YS_CHECK_OFFSET(YsMotion, sync, 0x94);
YS_CHECK_OFFSET(YsMotion, sync_next, 0x9c);
YS_CHECK_OFFSET(YsMotion, field_a0, 0xa0);
YS_CHECK_OFFSET(YsMotion, context_d0, 0xd0);
YS_CHECK_OFFSET(YsMotion, field_d8, 0xd8);
YS_CHECK_OFFSET(YsMotion, field_f0, 0xf0);
YS_CHECK_OFFSET(YsMotion, field_fc, 0xfc);
YS_CHECK_OFFSET(YsMotion, ref, 0x148);

#define YS_MOTION(p) ((YsMotion*)(p))
