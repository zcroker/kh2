/*
 * System overview (header): Raw layouts of YI::IMAGE (0x1a0 bytes) and YI::IMAGE_FREEZE (0x18
 *   bytes) as used by src/anon/unit_00236180.cpp. Field names follow their use in that file only.
 * Used by: src/anon/unit_00236180.cpp.
 * Types: YiImageRaw, YiImageFreezeRaw.
 */
#pragma once
// Raw layouts of YI::IMAGE (0x1a0 bytes) and YI::IMAGE_FREEZE (0x18 bytes) as used by
// src/anon/unit_00236180.cpp. Field names follow their use in that file only.
#include "../common/types.h"
#include <stddef.h>

// YI::IMAGE: texture + CLUT upload descriptor (vtable yi_image_vtable).
struct YiImageRaw {
    u32 vtbl;          // 0x00
    s32 tex_bp;        // 0x04 SetTexBP
    s32 tex_w;         // 0x08
    s32 tex_h;         // 0x0c
    s32 field_10;      // 0x10
    s32 field_14;      // 0x14
    s32 field_18;      // 0x18
    s32 tex_psm;       // 0x1c key for GetTexSize
    s32 clut_bp;       // 0x20 SetClutBP
    s32 clut_w;        // 0x24
    s32 clut_h;        // 0x28
    s32 field_2c;      // 0x2c
    union {
        struct {
            u32 clut_psm;  // 0x30 key for GetClutSize
            u32 flags;     // 0x34 bit0/bit1: texture/CLUT upload switches
        } w;
        u64 q;             // 0x30 read as one doubleword by the upload code
    } u30;
    u32 tex_data;      // 0x38
    u32 clut_data;     // 0x3c
    u8 tex_xfer[0x60]; // 0x40 sceGsLoadImage for the texture
    u8 clut_xfer[0x60];// 0xa0 sceGsLoadImage for the CLUT
    u8 pad_100[0x90];  // 0x100 GIF packet
    u8 use_cache;      // 0x190 nonzero: upload through YI__IMAGE_CACHE__Load
    u8 pad_191[3];
    u32 field_194;     // 0x194
    s8* gray_done;     // 0x198 set to 1 by ClutGray
    u8 pad_19c[4];
};

// YI::IMAGE_FREEZE (vtable yi_image_freeze_vtable): owns an array of YiImageRaw.
struct YiImageFreezeRaw {
    u32 vtbl;          // 0x00
    u32 field_4;       // 0x04
    u32 field_8;       // 0x08
    u32 field_c;       // 0x0c table of 8-byte entries
    s32 image_count;   // 0x10
    u32 images;        // 0x14 YiImageRaw[image_count] (array new: count at -4)
};

typedef char check_YiImageRaw_size[(sizeof(YiImageRaw) == 0x1a0) ? 1 : -1];
typedef char check_YiImageRaw_tex_psm[(offsetof(YiImageRaw, tex_psm) == 0x1c) ? 1 : -1];
typedef char check_YiImageRaw_clut_psm[(offsetof(YiImageRaw, u30) == 0x30) ? 1 : -1];
typedef char check_YiImageRaw_tex_data[(offsetof(YiImageRaw, tex_data) == 0x38) ? 1 : -1];
typedef char check_YiImageRaw_clut_xfer[(offsetof(YiImageRaw, clut_xfer) == 0xa0) ? 1 : -1];
typedef char check_YiImageRaw_field_190[(offsetof(YiImageRaw, use_cache) == 0x190) ? 1 : -1];
typedef char check_YiImageRaw_gray_done[(offsetof(YiImageRaw, gray_done) == 0x198) ? 1 : -1];
typedef char check_YiImageFreezeRaw_images[(offsetof(YiImageFreezeRaw, images) == 0x14) ? 1 : -1];
typedef char check_YiImageFreezeRaw_size[(sizeof(YiImageFreezeRaw) == 0x18) ? 1 : -1];
