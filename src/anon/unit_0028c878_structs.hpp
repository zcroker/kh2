// Struct layouts used by src/anon/unit_0028c878.cpp (Tz menu sprites, LightCur, MultiSeq).
#ifndef UNIT_0028C878_STRUCTS_HPP
#define UNIT_0028C878_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

#define U28C878_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One YI::SEQUENCE slot in a MultiSeq array (380 bytes, stride 380).
struct Seq878 {
    u8 pad_0x0[0x114];
    s32 field_114;      // passed to GetLoopMode / func_00239d30
    u8 pad_0x118[0x158 - 0x118];
    u32 number;         // compared and passed to YI::SEQUENCE::SetNumber
    u32 field_15c;
    u8 field_160;
    u8 pad_0x161[3];
    f32 field_164;
    u32 field_168;
    u32 field_16c;
    u8 pad_0x170[0x17c - 0x170];
};
U28C878_CHECK(Seq878, field_114, 0x114);
U28C878_CHECK(Seq878, number, 0x158);
U28C878_CHECK(Seq878, field_15c, 0x15c);
U28C878_CHECK(Seq878, field_160, 0x160);
U28C878_CHECK(Seq878, field_164, 0x164);
U28C878_CHECK(Seq878, field_168, 0x168);
U28C878_CHECK(Seq878, field_16c, 0x16c);
typedef char check_Seq878_size[(sizeof(Seq878) == 0x17c) ? 1 : -1];

// dk::Sprite based menu object (Tz::Select / Tz::MenuCursor element, stride 408).
struct Spr878 {
    void* vt;
    u8 pad_0x4[8];
    u32 flags;          // bit 0x100 skips LightCur::update
    u8 pad_0x10[8];
    u8 seq[0x184 - 0x18]; // embedded sequence (its field_114 is at seq+0x114)
    s32 field_184;      // compared with the argument of Select::SetSequence
    s32 field_188;
    u32 field_18c;      // set by MenuCursor::AttachSprite / SetParent
    u32 field_190;      // set by MenuCursor::SetParentSeq
    u8 pad_0x194[4];
};
U28C878_CHECK(Spr878, flags, 0xc);
U28C878_CHECK(Spr878, seq, 0x18);
U28C878_CHECK(Spr878, field_184, 0x184);
U28C878_CHECK(Spr878, field_188, 0x188);
U28C878_CHECK(Spr878, field_18c, 0x18c);
U28C878_CHECK(Spr878, field_190, 0x190);
typedef char check_Spr878_size[(sizeof(Spr878) == 0x198) ? 1 : -1];

// Tz::LightCur: a Spr878 plus its own fields.
struct LightCur878 {
    Spr878 base;
    s16 field_198;
    u8 pad_0x19a[2];
    u8 field_19c;
    u8 field_19d;
    u8 pad_0x19e[2];
    f32 field_1a0;      // reset to 30.0f, counts up to 30.0f in update
    u32 field_1a4;
    u32 field_1a8;
    u32 field_1ac;
    u32 field_1b0;
    u32 field_1b4;
    u32 field_1b8;
};
U28C878_CHECK(LightCur878, field_198, 0x198);
U28C878_CHECK(LightCur878, field_19c, 0x19c);
U28C878_CHECK(LightCur878, field_1a0, 0x1a0);
U28C878_CHECK(LightCur878, field_1b8, 0x1b8);

// Tz::MultiSeq.
struct MultiSeq878 {
    void* vt;
    u8 pad_0x4[0x18 - 0x4];
    s32 num;            // element count of seqs (set by create)
    s32 field_1c;
    s32 field_20;
    s32 offset_x;       // set by setParamXYToOffset
    s32 offset_y;
    f32 field_2c;
    u32 parent;         // set by setParent
    u8 pad_0x34[4];
    Seq878* seqs;       // array of num sequences
};
U28C878_CHECK(MultiSeq878, num, 0x18);
U28C878_CHECK(MultiSeq878, field_1c, 0x1c);
U28C878_CHECK(MultiSeq878, offset_x, 0x24);
U28C878_CHECK(MultiSeq878, offset_y, 0x28);
U28C878_CHECK(MultiSeq878, field_2c, 0x2c);
U28C878_CHECK(MultiSeq878, parent, 0x30);
U28C878_CHECK(MultiSeq878, seqs, 0x38);

// Object returned by func_0023f1b0 (sprite bank / layout info).
struct SprInfo878 {
    u8 pad_0x0[0x28];
    u32 field_28;       // passed to func_00236ca8
    u8 pad_0x2c[0x4c - 0x2c];
    s32 field_4c;       // compared with GetLaySeq keys
};
U28C878_CHECK(SprInfo878, field_28, 0x28);
U28C878_CHECK(SprInfo878, field_4c, 0x4c);

#endif
