/*
 * Menu sprite helpers: Tz::MultiSeq, an array of 380-byte YI::SEQUENCE slots with their current
 * number and loop mode. Tz::LightCur (the glowing menu cursor) is in ../tozawa/light_cur_obj.h.
 * Used by unit_0028c878.cpp, unit_0023e5d0.cpp and unit_0025f6b8.cpp.
 */
// Struct layouts used by src/anon/unit_0028c878.cpp (Tz menu sprites, LightCur, MultiSeq).
#ifndef UNIT_0028C878_STRUCTS_HPP
#define UNIT_0028C878_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>
#include "../harata/libdk/sprite_obj.h"
#include "../tozawa/light_cur_obj.h"

#define U28C878_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// One YI::SEQUENCE slot in a MultiSeq array (380 bytes, stride 380).
struct Seq878 {
    u8 pad_0x0[0x114];
    s32 cur_number;      // passed to GetLoopMode / func_00239d30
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
U28C878_CHECK(Seq878, cur_number, 0x114);
U28C878_CHECK(Seq878, number, 0x158);
U28C878_CHECK(Seq878, field_15c, 0x15c);
U28C878_CHECK(Seq878, field_160, 0x160);
U28C878_CHECK(Seq878, field_164, 0x164);
U28C878_CHECK(Seq878, field_168, 0x168);
U28C878_CHECK(Seq878, field_16c, 0x16c);
typedef char check_Seq878_size[(sizeof(Seq878) == 0x17c) ? 1 : -1];

// Tz::LightCur: TzLightCur in ../tozawa/light_cur_obj.h.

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
    u32 image_freeze;       // passed to func_00236ca8
    u8 pad_0x2c[0x4c - 0x2c];
    s32 cur_seq;       // compared with GetLaySeq keys
};
U28C878_CHECK(SprInfo878, image_freeze, 0x28);
U28C878_CHECK(SprInfo878, cur_seq, 0x4c);

#endif
