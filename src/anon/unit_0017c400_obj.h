#ifndef UNIT_0017C400_OBJ_H
#define UNIT_0017C400_OBJ_H
#include "../common/types.h"
#include <stddef.h>

// The YS::OBJ fields that unit_0017c400.cpp reads through a raw pointer (the jump action code).
// Names are by offset only where the use is not clear.
struct YsObj17c400 {
    u8 pad_0x0[0xc];
    u8* info;                 // 0x0c: object with a vtable (slot 2 called by party_jump); bit 0 of +8 is a flag
    f32 field_10[4];          // 0x10: quad copied whole by party_jump
    f32 field_20[4];          // 0x20: quad, overwritten from field_c0 by YS__ACTION_JUMP__start
    u8 pad_0x30[0xc0 - 0x30];
    f32 field_c0[3];          // 0xc0: jump direction (quad with field_cc)
    f32 field_cc;             // 0xcc
    f32 field_d0;             // 0xd0
    f32 field_d4;             // 0xd4
    f32 field_d8;             // 0xd8
    f32 field_dc;             // 0xdc
    u8 pad_0xe0[0x100 - 0xe0];
    s32 field_100;            // 0x100: motion id (4 = jump motion; < 0 = none)
    u32 field_104;            // 0x104
    u32 flags_108;            // 0x108
    u32 flags_10c;            // 0x10c
    u8 pad_0x110[0x140 - 0x110];
    u8 motion[0x20];          // 0x140: YS::MOTION (passed to YS__MOTION__start_2)
    u32 flags_160;            // 0x160
    u8 pad_0x164[4];
    u32 flags_168;            // 0x168
    u8 pad_0x16c[0x514 - 0x16c];
    u8 field_514;             // 0x514
    u8 pad_0x515[0x588 - 0x515];
    u32 flags_588;            // 0x588
    u8 pad_0x58c[0x7f8 - 0x58c];
    u32 flags_7f8;            // 0x7f8
};

typedef char check_ys17c400_info[(offsetof(YsObj17c400, info) == 0xc) ? 1 : -1];
typedef char check_ys17c400_10[(offsetof(YsObj17c400, field_10) == 0x10) ? 1 : -1];
typedef char check_ys17c400_20[(offsetof(YsObj17c400, field_20) == 0x20) ? 1 : -1];
typedef char check_ys17c400_c0[(offsetof(YsObj17c400, field_c0) == 0xc0) ? 1 : -1];
typedef char check_ys17c400_cc[(offsetof(YsObj17c400, field_cc) == 0xcc) ? 1 : -1];
typedef char check_ys17c400_d0[(offsetof(YsObj17c400, field_d0) == 0xd0) ? 1 : -1];
typedef char check_ys17c400_d8[(offsetof(YsObj17c400, field_d8) == 0xd8) ? 1 : -1];
typedef char check_ys17c400_100[(offsetof(YsObj17c400, field_100) == 0x100) ? 1 : -1];
typedef char check_ys17c400_104[(offsetof(YsObj17c400, field_104) == 0x104) ? 1 : -1];
typedef char check_ys17c400_108[(offsetof(YsObj17c400, flags_108) == 0x108) ? 1 : -1];
typedef char check_ys17c400_10c[(offsetof(YsObj17c400, flags_10c) == 0x10c) ? 1 : -1];
typedef char check_ys17c400_140[(offsetof(YsObj17c400, motion) == 0x140) ? 1 : -1];
typedef char check_ys17c400_160[(offsetof(YsObj17c400, flags_160) == 0x160) ? 1 : -1];
typedef char check_ys17c400_168[(offsetof(YsObj17c400, flags_168) == 0x168) ? 1 : -1];
typedef char check_ys17c400_514[(offsetof(YsObj17c400, field_514) == 0x514) ? 1 : -1];
typedef char check_ys17c400_588[(offsetof(YsObj17c400, flags_588) == 0x588) ? 1 : -1];
typedef char check_ys17c400_7f8[(offsetof(YsObj17c400, flags_7f8) == 0x7f8) ? 1 : -1];

#endif
