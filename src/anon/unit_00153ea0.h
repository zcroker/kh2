#pragma once

#include "../common/types.h"

// Memory layouts of the dk gauge objects (FACE, GAUGE_ENEMY, GAUGE_FRIEND, GAUGE_PLAYER) as
// unit_00153ea0.cpp sees them. Only the fields that file touches are named; the rest is padding.

#define DKG_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define DKG_CHECK(T, f, off) typedef char dkg_check_##T##_##f[(DKG_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Part of the YS::SHEET an owner object points at (YsPartyObj.sheet), as the gauges read it.
struct DkGaugeSheet {
    u32 field_0;                // 0x000 copied into the gauge on cure/reload
    u32 field_4;                // 0x004 divisor of DkGaugeParty.field_24 in gauge_friend_update_hp_rings
    u8 pad_0x8[0x180 - 0x8];
    u32 field_180;              // 0x180 bar scale 10 (dk__GAUGE_PLAYER__updateMP)
    u32 field_184;              // 0x184 bar scale 9 (dk__GAUGE_PLAYER__updateMP)
    u8 pad_0x188[0x1af - 0x188];
    u8 field_1af;               // 0x1af state code (0..4)
    u8 field_1b0;               // 0x1b0 passed to dk__GAUGE_PLAYER__createDriveCircle
    u8 field_1b1;               // 0x1b1
    u8 field_1b2;               // 0x1b2 drive is full when field_1b1 >= field_1b2
    u8 field_1b3;               // 0x1b3 divisor of field_1b8
    f32 field_1b4;              // 0x1b4
    f32 field_1b8;              // 0x1b8
    u8 pad_0x1bc[0x250 - 0x1bc];
    u32 flags_250;              // 0x250
};
DKG_CHECK(DkGaugeSheet, field_4, 0x4);
DKG_CHECK(DkGaugeSheet, field_180, 0x180);
DKG_CHECK(DkGaugeSheet, field_184, 0x184);
DKG_CHECK(DkGaugeSheet, field_1af, 0x1af);
DKG_CHECK(DkGaugeSheet, field_1b0, 0x1b0);
DKG_CHECK(DkGaugeSheet, field_1b2, 0x1b2);
DKG_CHECK(DkGaugeSheet, field_1b1, 0x1b1);
DKG_CHECK(DkGaugeSheet, field_1b3, 0x1b3);
DKG_CHECK(DkGaugeSheet, field_1b4, 0x1b4);
DKG_CHECK(DkGaugeSheet, field_1b8, 0x1b8);
DKG_CHECK(DkGaugeSheet, flags_250, 0x250);

// The owner object of a party gauge (the same layout as YsPartyObj in yasui/libys/party_obj.h
// at these offsets). sheet is kept as an address word: as a pointer type it changes the load order
// in dk__GAUGE_FRIEND__setDamage.
struct DkGaugeOwner {
    u8 pad_0x0[0x48c];
    u32 sheet;                  // 0x48c DkGaugeSheet* (YS::SHEET)
    u8 pad_0x490[0x588 - 0x490];
    u32 flags_588;              // 0x588
};
DKG_CHECK(DkGaugeOwner, sheet, 0x48c);
DKG_CHECK(DkGaugeOwner, flags_588, 0x588);

#define DKG_SHEET(o) ((DkGaugeSheet*)(o)->sheet)

// dk::Sprite work (0x198 bytes; arrays of them use a stride of 408).
struct DkSprite {
    u8 pad_0x0[0x184];
    s32 field_184;              // 0x184 compared with the sq numbers in GAUGE_PLAYER::reload
    s32 sq_num;                 // 0x188 sequence number
    void* parent;               // 0x18c
    s32 field_190;              // 0x190
    u8 field_194;               // 0x194
    u8 field_195;               // 0x195 set to 1 by Tz::Pause::StartFade
    u8 pad_0x196[2];
};
DKG_CHECK(DkSprite, field_195, 0x195);
DKG_CHECK(DkSprite, field_184, 0x184);
DKG_CHECK(DkSprite, sq_num, 0x188);
DKG_CHECK(DkSprite, parent, 0x18c);
DKG_CHECK(DkSprite, field_190, 0x190);
DKG_CHECK(DkSprite, field_194, 0x194);
typedef char dkg_check_DkSprite_size[(sizeof(DkSprite) == 0x198) ? 1 : -1];

// dk::FACE: a sprite with its own image (0x350 bytes; arrays of them use a stride of 848).
struct DkFace {
    DkSprite spr;               // 0x000
    u8 pad_0x198[8];
    u8 image[0x1a0];            // 0x1a0 YI::IMAGE
    s32 field_340;              // 0x340 number of entries summed in dk_face_calc_image_buffer_addrs
    u8 has_image;               // 0x344 set when the face image was loaded
    u8 pad_0x345[0xb];
};
DKG_CHECK(DkFace, image, 0x1a0);
DKG_CHECK(DkFace, field_340, 0x340);
DKG_CHECK(DkFace, has_image, 0x344);
typedef char dkg_check_DkFace_size[(sizeof(DkFace) == 0x350) ? 1 : -1];

// dk::GAUGE_ENEMY.
struct DkGaugeEnemy {
    u8 pad_0x0[0xc];
    u32 flags;                  // 0x00c bit 0x100 skips update
    u8 pad_0x10[0x10];
    s32 pos_x;                  // 0x020
    s32 pos_y;                  // 0x024
    u8 pad_0x28[0x3cc0 - 0x28];
    s32 hp;                     // 0x3cc0
    s32 max_hp;                 // 0x3cc4
    s32 field_3cc8;             // 0x3cc8
    s32 field_3ccc;             // 0x3ccc
    s32 field_3cd0;             // 0x3cd0 (max_hp - 1) / 200, number of bars
    s32 field_3cd4;             // 0x3cd4
    s32 field_3cd8;             // 0x3cd8
    s32 field_3cdc;             // 0x3cdc
    u8 field_3ce0;              // 0x3ce0
    u8 field_3ce1;              // 0x3ce1
};
DKG_CHECK(DkGaugeEnemy, flags, 0xc);
DKG_CHECK(DkGaugeEnemy, pos_x, 0x20);
DKG_CHECK(DkGaugeEnemy, hp, 0x3cc0);
DKG_CHECK(DkGaugeEnemy, max_hp, 0x3cc4);
DKG_CHECK(DkGaugeEnemy, field_3cc8, 0x3cc8);
DKG_CHECK(DkGaugeEnemy, field_3ccc, 0x3ccc);
DKG_CHECK(DkGaugeEnemy, field_3cd0, 0x3cd0);
DKG_CHECK(DkGaugeEnemy, field_3cdc, 0x3cdc);
DKG_CHECK(DkGaugeEnemy, field_3ce0, 0x3ce0);
DKG_CHECK(DkGaugeEnemy, field_3ce1, 0x3ce1);

// Common head of dk::GAUGE_FRIEND and dk::GAUGE_PLAYER.
struct DkGaugeParty {
    u8 pad_0x0[0xc];
    u32 flags;                  // 0x00c bit 0x100 skips update
    u8 pad_0x10[8];
    s32 field_18;               // 0x018 face type
    u8 pad_0x1c[4];
    u8 field_20;                // 0x020
    u8 pad_0x21[3];
    u32 field_24;               // 0x024
    u32 field_28;               // 0x028
    u8 pad_0x2c[4];
    s32 field_30;               // 0x030 index passed (+1) to func_0013dda0
    DkGaugeOwner* owner;          // 0x034 object from func_0013dda0
    u8 pad_0x38[8];
    DkFace face;                // 0x040
};
DKG_CHECK(DkGaugeParty, flags, 0xc);
DKG_CHECK(DkGaugeParty, field_18, 0x18);
DKG_CHECK(DkGaugeParty, field_20, 0x20);
DKG_CHECK(DkGaugeParty, field_24, 0x24);
DKG_CHECK(DkGaugeParty, field_28, 0x28);
DKG_CHECK(DkGaugeParty, field_30, 0x30);
DKG_CHECK(DkGaugeParty, owner, 0x34);
DKG_CHECK(DkGaugeParty, face, 0x40);

// dk::GAUGE_FRIEND.
struct DkGaugeFriend : DkGaugeParty {
    u8 pad_0x390[4];
    DkSprite spr_394;           // 0x394
    u8 pad_0x52c[0x15a0 - 0x52c];
    u8 field_15a0;              // 0x15a0
    u8 field_15a1;              // 0x15a1
    u8 field_15a2;              // 0x15a2
};
DKG_CHECK(DkGaugeFriend, spr_394, 0x394);
DKG_CHECK(DkGaugeFriend, field_15a0, 0x15a0);
DKG_CHECK(DkGaugeFriend, field_15a2, 0x15a2);

// dk::GAUGE_PLAYER.
struct DkGaugePlayer : DkGaugeParty {
    u8 pad_0x390[0x3cf0 - 0x390];
    u32 field_3cf0;             // 0x3cf0 state code compared with DkGaugeSheet.field_1af
    u8 field_3cf4;              // 0x3cf4
    u8 field_3cf5;              // 0x3cf5
    u8 field_3cf6;              // 0x3cf6
    u8 field_3cf7;              // 0x3cf7
    u8 field_3cf8;              // 0x3cf8
    u8 pad_0x3cf9;
    u8 field_3cfa;              // 0x3cfa
    u8 field_3cfb;              // 0x3cfb
};
DKG_CHECK(DkGaugePlayer, field_3cf0, 0x3cf0);
DKG_CHECK(DkGaugePlayer, field_3cf4, 0x3cf4);
DKG_CHECK(DkGaugePlayer, field_3cf8, 0x3cf8);
DKG_CHECK(DkGaugePlayer, field_3cfa, 0x3cfa);
DKG_CHECK(DkGaugePlayer, field_3cfb, 0x3cfb);

// The task gauge_player_summon_face_task runs on: word 1 is the player gauge.
struct DkGaugeTask {
    u32 field_0;
    u32 gauge;                  // 0x004 DkGaugePlayer*
};
DKG_CHECK(DkGaugeTask, gauge, 0x4);
