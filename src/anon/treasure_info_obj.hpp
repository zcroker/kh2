/*
 * The treasure and prize info windows (dk::TREASURE_INFO). TreasureObj is one window: two sprites,
 * a countdown timer, the item id (-1 = none), its item picture and the message id. TreasureInfoMgr
 * (pointer in dk_treasure_info_manager) owns the windows and a 16-entry ring of TreasurePrizeEntry
 * records for prizes waiting to be shown. Used by unit_001374c8.cpp.
 */
#pragma once

#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"

struct TreasureSubImage {
    u8* vtable;             // 0x000
    u8 pad_4[8];
    u8 field_c[0x14];       // 0x00c
};

struct TreasureObj {
    DkSprite sp;  // 0x000
    u32 field_198;          // 0x198
    u8 pad_19c[0xc];
    u32 field_1a8;          // 0x1a8
    u8 pad_1ac[4];
    u32 field_1b0;          // 0x1b0
    union {
        f32 timer;          // 0x1b4, counts down by the frame step
        u32 timer_bits;
    };
    s32 item_id;            // 0x1b8, -1 = none (passed to YS::ITEMPIC)
    u8 pad_1bc[4];
    TreasureSubImage sub_image; // 0x1c0
    u8 image[0x1a0];        // 0x1e0
    DkSprite sprite2; // 0x380
    u32 image_data;         // 0x518, from YS__ITEMPIC__GetImageData
    u32 msg_id;             // 0x51c, passed to MESSAGEDRAW
};

typedef char check_to_198[(offsetof(TreasureObj, field_198) == 0x198) ? 1 : -1];
typedef char check_to_1a8[(offsetof(TreasureObj, field_1a8) == 0x1a8) ? 1 : -1];
typedef char check_to_timer[(offsetof(TreasureObj, timer) == 0x1b4) ? 1 : -1];
typedef char check_to_item[(offsetof(TreasureObj, item_id) == 0x1b8) ? 1 : -1];
typedef char check_to_sub[(offsetof(TreasureObj, sub_image) == 0x1c0) ? 1 : -1];
typedef char check_to_image[(offsetof(TreasureObj, image) == 0x1e0) ? 1 : -1];
typedef char check_to_sp2[(offsetof(TreasureObj, sprite2) == 0x380) ? 1 : -1];
typedef char check_to_imgd[(offsetof(TreasureObj, image_data) == 0x518) ? 1 : -1];
typedef char check_to_msg[(offsetof(TreasureObj, msg_id) == 0x51c) ? 1 : -1];
typedef char check_to_size[(sizeof(TreasureObj) == 0x520) ? 1 : -1];

// 476-byte entry of the prize ring in TreasureInfoMgr.
struct TreasurePrizeEntry {
    DkSprite sp;  // 0x000
    u32 field_198;          // 0x198
    u8 pad_19c[0x40];
};

// dk::TREASURE_INFO manager (18320 bytes, pointer in dk_treasure_info_manager).
struct TreasureInfoMgr {
    void* vtable;           // 0x0000
    u8 pad_4[8];
    u32 field_c;            // 0x000c
    u8 pad_10[0x10];
    s32 field_20;           // 0x0020
    u8 pad_24[0xc];
    s32 field_30;           // 0x0030
    s32 field_34;           // 0x0034
    u8 pad_38[8];
    u8 box_infos[8][1328];  // 0x0040
    s32 field_29c0;         // 0x29c0
    s32 prize_head;         // 0x29c4, ring write index (mod 16)
    s32 prize_tail;         // 0x29c8, ring read index
    TreasurePrizeEntry prizes[16]; // 0x29cc
    u8 pad_47cc[4];
};

typedef char check_tpe_size[(sizeof(TreasurePrizeEntry) == 476) ? 1 : -1];
typedef char check_tim_29c0[(offsetof(TreasureInfoMgr, field_29c0) == 0x29c0) ? 1 : -1];
typedef char check_tim_head[(offsetof(TreasureInfoMgr, prize_head) == 0x29c4) ? 1 : -1];
typedef char check_tim_prizes[(offsetof(TreasureInfoMgr, prizes) == 0x29cc) ? 1 : -1];
typedef char check_tim_30[(offsetof(TreasureInfoMgr, field_30) == 0x30) ? 1 : -1];
typedef char check_tim_size[(sizeof(TreasureInfoMgr) == 18320) ? 1 : -1];
