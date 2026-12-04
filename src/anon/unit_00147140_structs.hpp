#pragma once

#include "../common/types.h"
#include <stddef.h>

// One drawable object of dk::OctDrawFile (seen through the draw, LOD and queue functions).
struct OctDrawObj {
    u32 field_0;            // 0x00 passed as the model to kn__ModelObj__drawWithDisplayFlag
    u8 pad_0x4[4];
    u32 field_8;            // 0x08 bit2 set/cleared by octdrawfile_draw_request_set_flag4/octdrawfile_draw_request_clear_flag4; address passed to drawWithDisplayFlag
    u8 pad_0xc[0xc];
    u64 field_18;           // 0x18
    u64 field_20;           // 0x20
    u8 pad_0x28[0x10];
    u32 field_38;           // 0x38
    u8 pad_0x3c[4];
    f32 field_40[16];       // 0x40 4x4 matrix (made camera relative by calcCameraRelative)
    u8 pad_0x80[0x40];
    f32 field_c0[4];        // 0xc0 vector (made camera relative by calcCameraRelative)
    u8 aabb[0x1b];          // 0xd0 bounding box, passed to dk__Aabbox__intersectInBox
    u8 field_eb;            // 0xeb
    u8 pad_0xec[0xc];
    u32 flags;              // 0xf8 bit0, bit1, bit2, bit12 tested here
    u8 pad_0xfc[4];
    u32 field_100;          // 0x100
    u8 pad_0x104[9];
    u8 lod_level;           // 0x10d written by calcLODLevel
    u8 state[2];            // 0x10e indexed by OctDrawFile::idx
    OctDrawObj* next;       // 0x110 next object in the list
    f32* lod_ranges;        // 0x114 [14..17] are the LOD thresholds
    u8 pad_0x118[4];
    u16 group;              // 0x11c index into OctDrawFile::groups
    u8 pad_0x11e;
    u8 slot;                // 0x11f preferred slot in the D_003a99f0 table
    u32 field_120;          // 0x120
};
typedef char check_odo_8[(offsetof(OctDrawObj, field_8) == 0x08) ? 1 : -1];
typedef char check_odo_18[(offsetof(OctDrawObj, field_18) == 0x18) ? 1 : -1];
typedef char check_odo_20[(offsetof(OctDrawObj, field_20) == 0x20) ? 1 : -1];
typedef char check_odo_38[(offsetof(OctDrawObj, field_38) == 0x38) ? 1 : -1];
typedef char check_odo_40[(offsetof(OctDrawObj, field_40) == 0x40) ? 1 : -1];
typedef char check_odo_c0[(offsetof(OctDrawObj, field_c0) == 0xc0) ? 1 : -1];
typedef char check_odo_aabb[(offsetof(OctDrawObj, aabb) == 0xd0) ? 1 : -1];
typedef char check_odo_eb[(offsetof(OctDrawObj, field_eb) == 0xeb) ? 1 : -1];
typedef char check_odo_flags[(offsetof(OctDrawObj, flags) == 0xf8) ? 1 : -1];
typedef char check_odo_100[(offsetof(OctDrawObj, field_100) == 0x100) ? 1 : -1];
typedef char check_odo_lod[(offsetof(OctDrawObj, lod_level) == 0x10d) ? 1 : -1];
typedef char check_odo_state[(offsetof(OctDrawObj, state) == 0x10e) ? 1 : -1];
typedef char check_odo_next[(offsetof(OctDrawObj, next) == 0x110) ? 1 : -1];
typedef char check_odo_lodr[(offsetof(OctDrawObj, lod_ranges) == 0x114) ? 1 : -1];
typedef char check_odo_group[(offsetof(OctDrawObj, group) == 0x11c) ? 1 : -1];
typedef char check_odo_slot[(offsetof(OctDrawObj, slot) == 0x11f) ? 1 : -1];
typedef char check_odo_120[(offsetof(OctDrawObj, field_120) == 0x120) ? 1 : -1];
typedef char check_odo_size[(sizeof(OctDrawObj) == 0x128) ? 1 : -1];

struct OctDrawGroup {
    u32 flags;              // bit0 set by dk__OctDrawFile__drawRequestOneObject
    u32 field_4;
};

// dk::OctDrawFile data, the fields used in this unit.
struct OctDrawFile {
    u8 pad_0x0[0x1b0];
    u8 field_1b0[0x5c4];    // 0x1b0 address passed to drawWithDisplayFlag
    f32 field_774;          // 0x774
    u8 field_778;           // 0x778
    u8 pad_0x779[0x3beb];
    OctDrawGroup groups[513];   // 0x4364 indexed by OctDrawObj::group
    s32 idx;                // 0x536c selects OctDrawObj::state[]
    OctDrawObj* field_5370; // 0x5370
    OctDrawObj* field_5374; // 0x5374
    u8 pad_0x5378[4];
    s32 table_count;        // 0x537c number of objects in the D_003a99f0 table
};
typedef char check_odf_1b0[(offsetof(OctDrawFile, field_1b0) == 0x1b0) ? 1 : -1];
typedef char check_odf_774[(offsetof(OctDrawFile, field_774) == 0x774) ? 1 : -1];
typedef char check_odf_778[(offsetof(OctDrawFile, field_778) == 0x778) ? 1 : -1];
typedef char check_odf_groups[(offsetof(OctDrawFile, groups) == 0x4364) ? 1 : -1];
typedef char check_odf_idx[(offsetof(OctDrawFile, idx) == 0x536c) ? 1 : -1];
typedef char check_odf_5370[(offsetof(OctDrawFile, field_5370) == 0x5370) ? 1 : -1];
typedef char check_odf_5374[(offsetof(OctDrawFile, field_5374) == 0x5374) ? 1 : -1];
typedef char check_odf_count[(offsetof(OctDrawFile, table_count) == 0x537c) ? 1 : -1];

// Screen description read by dk__set_screen_offset.
struct DkScreenOffset {
    u8 pad_0x0[0x14];
    s16 x;                  // 0x14 subtracted from 0x7000
    s16 y;                  // 0x16 subtracted from 0x7300
};
typedef char check_dso_x[(offsetof(DkScreenOffset, x) == 0x14) ? 1 : -1];
