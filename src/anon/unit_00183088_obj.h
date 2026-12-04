#ifndef UNIT_00183088_OBJ_H
#define UNIT_00183088_OBJ_H
// YS::OBJ layout as seen through raw offsets in unit_00183088.cpp (movement, ground and path helpers,
// YS::WEAPON constructor). Only the fields that unit_00183088.cpp touches are named; the rest is padding.
#include "../common/types.h"

#define YS_MOVE_OFFSETOF(T, f) ((u32)&((T*)0)->f)
#define YS_MOVE_CHECK(T, f, off) typedef char check_##T##_##f[(YS_MOVE_OFFSETOF(T, f) == (off)) ? 1 : -1]

// Controller object at YsMoveObj.ctl (0x0c); called through its vtable.
struct YsMoveCtl {
    void** vt;             // 0x00
    u32 field_4;           // 0x04
    u32 flags_8;           // 0x08 bit 0 and bit 5 tested
};

struct YsMoveObj {
    void** vt;             // 0x000
    u8 pad_0x4[0xc - 0x4];
    YsMoveCtl* ctl;        // 0x00c
    f32 movement[4];       // 0x010 unit direction (set_movement); [3] is its speed
    f32 field_20[4];       // 0x020 copied from field_860 (fly_to_jump)
    u8 pad_0x30[0xd0 - 0x30];
    f32 field_d0;          // 0x0d0 jump time (fly_to_jump)
    u32 field_d4;          // 0x0d4
    f32 field_d8;          // 0x0d8
    u32 field_dc;          // 0x0dc
    f32 field_e0;          // 0x0e0 returned by func_00184a90
    u8 pad_0xe4[0x108 - 0xe4];
    u32 flags_108;         // 0x108
    u32 flags_10c;         // 0x10c
    u8 pad_0x110[0x140 - 0x110];
    u8 motion[0x28];       // 0x140 YS::MOTION sub-object
    u32 flags_168;         // 0x168 (motion flags; bit 4 tested)
    u8 pad_0x16c[0x3b0 - 0x16c];
    u32 field_3b0;         // 0x3b0
    u8 pad_0x3b4[0x508 - 0x3b4];
    u8* path;              // 0x508 Ti::Path
    u8 pad_0x50c[0x540 - 0x50c];
    f32 pos[4];            // 0x540 position
    f32 field_550[4];      // 0x550 passed to Ti__Path__get_next_movement; [3] is the rotation (add_rot)
    u8 pad_0x560[0x570 - 0x560];
    u8* field_570;         // 0x570 another object (skipped by the collision loop)
    u8 pad_0x574[0x588 - 0x574];
    u32 flags_588;         // 0x588
    u8 pad_0x58c[0x600 - 0x58c];
    s64 field_600;         // 0x600 bit-field word (ground search kind in bits 3..)
    u8 pad_0x608[0x610 - 0x608];
    union {
        f32 f;
        u32 u;
    } field_610;           // 0x610 written as a float or as 0
    u8 pad_0x614[0x630 - 0x614];
    f32 up[4];             // 0x630 up axis (calc_land_movement)
    u8 pad_0x640[0x648 - 0x640];
    u32 field_648;         // 0x648 returned by get_ground
    u8 pad_0x64c[0x66c - 0x64c];
    f32 field_66c;         // 0x66c second rotation (add_rot)
    u8 pad_0x670[0x740 - 0x670];
    u8 aabb[0x20];         // 0x740 dk::Aabbox
    u8 pad_0x760[0x7a0 - 0x760];
    u8 objdata[0x70];      // 0x7a0 YS::OBJDATA
    u32 field_810;         // 0x810
    u8 pad_0x814[0x818 - 0x814];
    u8* unit_group;        // 0x818 YS::UNIT_GROUP (get_path_by_id)
    u8 pad_0x81c[0x828 - 0x81c];
    u32 clsn;              // 0x828 passed to YS__OBJCLSN__check
    u8 pad_0x82c[0x840 - 0x82c];
    f32 prev_pos[4];       // 0x840 compared with pos (is_moved_xz)
    u8 pad_0x850[0x860 - 0x850];
    f32 field_860[4];      // 0x860 jump target (fly_to_jump)
    u8 pad_0x870[0x880 - 0x870];
    f32 move_request[4];   // 0x880 unit direction (move_request); [3] is its speed
    u8 pad_0x890[0x8b0 - 0x890];
    u32 field_8b0;         // 0x8b0 non-zero when aabb is used
    u8 pad_0x8b4[0x9f4 - 0x8b4];
    u8* owner;             // 0x9f4 YS::WEAPON owner
    u32 field_9f8;         // 0x9f8
    u32 field_9fc;         // 0x9fc
    u32 field_a00;         // 0xa00
};
YS_MOVE_CHECK(YsMoveObj, ctl, 0xc);
YS_MOVE_CHECK(YsMoveObj, movement, 0x10);
YS_MOVE_CHECK(YsMoveObj, field_20, 0x20);
YS_MOVE_CHECK(YsMoveObj, field_d0, 0xd0);
YS_MOVE_CHECK(YsMoveObj, field_e0, 0xe0);
YS_MOVE_CHECK(YsMoveObj, flags_108, 0x108);
YS_MOVE_CHECK(YsMoveObj, flags_10c, 0x10c);
YS_MOVE_CHECK(YsMoveObj, motion, 0x140);
YS_MOVE_CHECK(YsMoveObj, flags_168, 0x168);
YS_MOVE_CHECK(YsMoveObj, field_3b0, 0x3b0);
YS_MOVE_CHECK(YsMoveObj, path, 0x508);
YS_MOVE_CHECK(YsMoveObj, pos, 0x540);
YS_MOVE_CHECK(YsMoveObj, field_550, 0x550);
YS_MOVE_CHECK(YsMoveObj, field_570, 0x570);
YS_MOVE_CHECK(YsMoveObj, flags_588, 0x588);
YS_MOVE_CHECK(YsMoveObj, field_600, 0x600);
YS_MOVE_CHECK(YsMoveObj, field_610, 0x610);
YS_MOVE_CHECK(YsMoveObj, up, 0x630);
YS_MOVE_CHECK(YsMoveObj, field_648, 0x648);
YS_MOVE_CHECK(YsMoveObj, field_66c, 0x66c);
YS_MOVE_CHECK(YsMoveObj, aabb, 0x740);
YS_MOVE_CHECK(YsMoveObj, objdata, 0x7a0);
YS_MOVE_CHECK(YsMoveObj, field_810, 0x810);
YS_MOVE_CHECK(YsMoveObj, unit_group, 0x818);
YS_MOVE_CHECK(YsMoveObj, clsn, 0x828);
YS_MOVE_CHECK(YsMoveObj, prev_pos, 0x840);
YS_MOVE_CHECK(YsMoveObj, field_860, 0x860);
YS_MOVE_CHECK(YsMoveObj, move_request, 0x880);
YS_MOVE_CHECK(YsMoveObj, field_8b0, 0x8b0);
YS_MOVE_CHECK(YsMoveObj, owner, 0x9f4);
YS_MOVE_CHECK(YsMoveObj, field_a00, 0xa00);

#endif
