/*
 * Battle save data. YS::PARTRAM (0x114 bytes, 13 of them at the start of YS::SAVERAM_BATTLE) is
 * one party member's saved battle state: level, item slots and recharge tables. Also the object
 * fields that YS::ANMATR touches. Used by unit_00188848.cpp.
 */
#pragma once
// YS::PARTRAM, YS::SAVERAM_BATTLE and the object fields YS::ANMATR touches (unit_00188848.cpp).
#include "../common/types.h"
#include "../yasui/libys/playercommand_obj.h"

#define U188848_CHECK(T, f, off) typedef char check_##T##_##f[((u32)&((T*)0)->f == (off)) ? 1 : -1]

// YS::PARTRAM (0x114 bytes, 13 of them at the start of YS::SAVERAM_BATTLE).
struct YsPartRam {
    u8 pad_0[0x4];
    u8 field_4[4];            // 0x4 set to 100 by the constructor
    u8 pad_8[0x1];
    u8 field_9[6];            // 0x9 cleared
    u8 level;                 // 0xf 1 on create; get_next_exp stops at 99
    u8 field_10;              // 0x10
    u8 field_11;              // 0x11
    u8 count_12;              // 0x12 used entries of the two u16 tables (recharge)
    u8 pad_13[0x21];
    u16 item_34[8];           // 0x34 filled from item_44 by recharge
    u16 item_44[6];           // 0x44
    u16 field_50[2];          // 0x50
    u16 ability[80];          // 0x54 AbilitySlot (id:15, on:1); add_ability fills the first free one
    u8 friend_saveram[0x20];  // 0xf4 kn::FriendSaveRam
};
U188848_CHECK(YsPartRam, field_4, 0x4);
U188848_CHECK(YsPartRam, field_9, 0x9);
U188848_CHECK(YsPartRam, level, 0xf);
U188848_CHECK(YsPartRam, field_10, 0x10);
U188848_CHECK(YsPartRam, field_11, 0x11);
U188848_CHECK(YsPartRam, count_12, 0x12);
U188848_CHECK(YsPartRam, item_34, 0x34);
U188848_CHECK(YsPartRam, item_44, 0x44);
U188848_CHECK(YsPartRam, field_50, 0x50);
U188848_CHECK(YsPartRam, ability, 0x54);
U188848_CHECK(YsPartRam, friend_saveram, 0xf4);
typedef char check_YsPartRam_size[(sizeof(YsPartRam) == 0x114) ? 1 : -1];

// Small object reached from the ANMATR object (+0x00c): only its flag word is read.
struct YsAnmFlags {
    u8 pad_0[0x8];
    u32 flags_8;              // 0x8
};
U188848_CHECK(YsAnmFlags, flags_8, 0x8);

// The YS::OBJ (party/player) fields YS::ANMATR reads and writes.
struct YsAnmObj {
    u32 vt;                   // 0x0
    u8 pad_4[0x8];
    YsAnmFlags* field_c;      // 0xc bit 2: busy
    u8 pad_10[0x130];
    u8 motion_140[0x14];      // 0x140 YS::MOTION sub-object
    u8 pad_154[0xc];
    u32 flags_160;            // 0x160 bit 0x40: busy
    u8 pad_164[0x19c];
    u8 field_300[4];          // 0x300 sub-object (func_00188120 "revenge"; size unknown)
    u8 pad_304[0xb0];
    u8 recom_flag_3b4[4];     // 0x3b4 YS::RECOM_FLAG (size unknown)
    u8 pad_3b8[0xbc];
    u8 collision_flag_474[4]; // 0x474 YS::COLLISION_FLAG (size unknown)
    u8 pad_478[0xc];
    u32 msg_target;            // 0x484 message target
    u8 pad_488[0x8c];
    u8 field_514;             // 0x514 pending action, cleared by op 0
    u8 pad_515[0x3b];
    u8 field_550[4];          // 0x550 airslide argument (size unknown)
    u8 pad_554[0x34];
    u32 flags_588;            // 0x588
    u8 pad_58c[0x26c];
    u32 flags_7f8;            // 0x7f8 bit 0x10 blocks the fades
    u8 pad_7fc[0x30];
    u8 fade_82c[8];           // 0x82c YS::FADE
    u8 pad_834[0x17c];
    f32 field_9b0;            // 0x9b0
    u8* field_9b4;            // 0x9b4 record with an s16 id at +2
    u8 pad_9b8[0x104];
    u32 field_abc[3];         // 0xabc [1] and [2] cleared by ANMATR reset
    u8 pad_ac8[0x28];
    f32 field_af0;            // 0xaf0
    f32 field_af4;            // 0xaf4
    u8 pad_af8[0x30];
    u32 magic;            // 0xb28 magic handle (YS__MAGIC__shot)
    u8 pad_b2c[0x18];
    YsPlayerCommand* command; // 0xb44 YS::PLAYER_COMMAND (playercommand_obj.h)
};
U188848_CHECK(YsAnmObj, vt, 0x0);
U188848_CHECK(YsAnmObj, field_c, 0xc);
U188848_CHECK(YsAnmObj, motion_140, 0x140);
U188848_CHECK(YsAnmObj, flags_160, 0x160);
U188848_CHECK(YsAnmObj, field_300, 0x300);
U188848_CHECK(YsAnmObj, recom_flag_3b4, 0x3b4);
U188848_CHECK(YsAnmObj, collision_flag_474, 0x474);
U188848_CHECK(YsAnmObj, msg_target, 0x484);
U188848_CHECK(YsAnmObj, field_514, 0x514);
U188848_CHECK(YsAnmObj, field_550, 0x550);
U188848_CHECK(YsAnmObj, flags_588, 0x588);
U188848_CHECK(YsAnmObj, flags_7f8, 0x7f8);
U188848_CHECK(YsAnmObj, fade_82c, 0x82c);
U188848_CHECK(YsAnmObj, field_9b0, 0x9b0);
U188848_CHECK(YsAnmObj, field_9b4, 0x9b4);
U188848_CHECK(YsAnmObj, field_abc, 0xabc);
U188848_CHECK(YsAnmObj, field_af0, 0xaf0);
U188848_CHECK(YsAnmObj, field_af4, 0xaf4);
U188848_CHECK(YsAnmObj, magic, 0xb28);
U188848_CHECK(YsAnmObj, command, 0xb44);

// YS::ANMATR: only the owner object and one byte are touched here.
struct YsAnmatr {
    u8 pad_0[0x8];
    YsAnmObj* obj;            // 0x8
    u8 pad_c[0xec];
    u8 field_f8;              // 0xf8 cleared by Reset
};
U188848_CHECK(YsAnmatr, obj, 0x8);
U188848_CHECK(YsAnmatr, field_f8, 0xf8);

// YS::SAVERAM_BATTLE (element views used by its constructors).
struct E18a { u8 b[276]; };   // YS::PARTRAM (YsPartRam)
struct E18b { u8 b[56]; };    // YS::FORMRAM
struct E18c { u8 b[4]; };     // YS::MEMBER
struct E18d { u8 on; u8 pad[3]; s32 v; };
struct Obj18 {
    E18a a[13]; u8 pad0[0]; E18b b[10]; u8 pad1[0];
    u8 c4148, c4149, c4150, c4151, c4152, c4153, c4154; u8 pad2[9];
    E18c c[19]; u8 pad3[320]; s32 w4560[8]; s32 w4592; u8 pad4[20]; s16 h4616[4]; u8 pad5[4];
    s32 w4628[8]; s32 w4660[8]; s32 w4692; u8 pad6[512];
    u16 rccount[1];             // 0x1458 indexed by inc_rccount (length unknown)
    u8 pad6b[1600 - 512 - 2];
    s32 w6296[10]; u8 pad7[4];
    E18d d[64]; u8 sub6852[26]; u8 sub6878[28]; s16 h6906;
};
U188848_CHECK(Obj18, b, 3588);
U188848_CHECK(Obj18, c4148, 4148);
U188848_CHECK(Obj18, c, 4164);
U188848_CHECK(Obj18, w4560, 4560);
U188848_CHECK(Obj18, h4616, 4616);
U188848_CHECK(Obj18, w4692, 4692);
U188848_CHECK(Obj18, rccount, 0x1458);
U188848_CHECK(Obj18, w6296, 6296);
U188848_CHECK(Obj18, d, 6340);
U188848_CHECK(Obj18, sub6878, 6878);
U188848_CHECK(Obj18, h6906, 6906);
