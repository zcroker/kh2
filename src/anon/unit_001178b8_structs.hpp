/*
 * System overview (header): Data layout of kn::Stitch (a kn::FriendPersonality subclass) as used in
 *   unit_001178b8.cpp. ../naka/libkn/stitch.hpp declares the class without data members.
 * Used by: src/anon/unit_001178b8.cpp.
 * Types: KnStitch.
 */
#pragma once
// Data layout of kn::Stitch (a kn::FriendPersonality subclass) as used in unit_001178b8.cpp.
// ../naka/libkn/stitch.hpp declares the class without data members.
#include <stddef.h>
#include "../common/types.h"

struct KnStitch {
    u32 vt;                 // 0x000 kn_stitch_vtable
    u8 pad_4[8];
    s32 field_c;            // 0x00c set to 7 by the constructor
    void* field_10;         // 0x010 D_00347588
    void* special_param;    // 0x014 kn__FriendPersonality__getSpecialParam(this, 128)
    u8 pad_18[8];
    u8 slots[24][0x40];     // 0x020 24 slots of 64 bytes (entry64_clear_fields)
    void* handle_620;       // 0x620 released with func_0018f028
    u8 pad_624[4];
    f32 move_speed;          // 0x628 15.0 on construction
    f32 turn_speed;          // 0x62c pi/16 on construction
    u32 field_630;          // 0x630
    u8 pad_634[0xc];
    f32 vec_640[4];         // 0x640 cleared, z = 1024
    f32 vec_650[4];         // 0x650 cleared, z = 1024
    u8 pad_660[0x10];
    u32 field_670;          // 0x670
    f32 field_674;          // 0x674 copied from the special parameter
    u8 pad_678[0x48];
    f32 mtx_6c0[4][4];      // 0x6c0 identity on construction
    u8 pad_700[0x88];
    s32 field_788;          // 0x788
};
#define KN_STITCH_CHECK(f, off) typedef char check_KnStitch_##f[(offsetof(KnStitch, f) == (off)) ? 1 : -1]
KN_STITCH_CHECK(field_c, 0xc);
KN_STITCH_CHECK(special_param, 0x14);
KN_STITCH_CHECK(slots, 0x20);
KN_STITCH_CHECK(handle_620, 0x620);
KN_STITCH_CHECK(move_speed, 0x628);
KN_STITCH_CHECK(field_630, 0x630);
KN_STITCH_CHECK(vec_640, 0x640);
KN_STITCH_CHECK(vec_650, 0x650);
KN_STITCH_CHECK(field_670, 0x670);
KN_STITCH_CHECK(field_674, 0x674);
KN_STITCH_CHECK(mtx_6c0, 0x6c0);
KN_STITCH_CHECK(field_788, 0x788);
#undef KN_STITCH_CHECK
