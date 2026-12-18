/*
 * System overview: the octree draw file (dk::OctDrawFile), field layout only.
 * What it models: map geometry split into drawable objects (DkOctDrawObj: bounding box, flags,
 * LOD level and ranges, slot and draw list index) that are linked into slot lists (DkOctSlot),
 * for culling and level-of-detail when drawing the map.
 * Connections: dk__Octree and dk__Aabbox do the culling.
 */
#pragma once
// dk::OctDrawFile field layouts: the one shared definition of the class and its draw objects.
// Replaces the views OctDrawFile / OdfNode / OdfSlot / OdfDrawEntry (unit_00145600_obj.hpp) and
// OctDrawFile / OctDrawObj / OctDrawGroup (unit_00147140_structs.hpp).
#include "../../common/types.h"
#include <stddef.h>

// One drawable object of dk::OctDrawFile, linked into a slot list (DkOctSlot::head).
struct DkOctDrawObj {
    u32 model;            // 0x000 passed as the model to kn__ModelObj__drawWithDisplayFlag
    u8 pad_0x4[4];
    u32 draw_param;            // 0x008 bit2 set/cleared by octdrawfile_draw_request_set_flag4/clear_flag4; address passed to drawWithDisplayFlag
    u8 pad_0xc[0xc];
    u64 field_18;           // 0x018
    u64 field_20;           // 0x020
    u8 pad_0x28[0x10];
    u32 field_38;           // 0x038
    u8 pad_0x3c[4];
    f32 world_mtx[16];       // 0x040 4x4 matrix (made camera relative by calcCameraRelative)
    u8 pad_0x80[0x40];
    f32 field_c0[4];        // 0x0c0 vector (made camera relative by calcCameraRelative)
    u8 aabb[0x1b];          // 0x0d0 bounding box, passed to dk__Aabbox__intersectInBox
    u8 field_eb;            // 0x0eb
    u8 pad_0xec[0xc];
    u32 flags;              // 0x0f8 bit0, bit1, bit2, bit12 tested by the draw code
    u8 pad_0xfc[4];
    u32 field_100;          // 0x100
    u8 pad_0x104[9];
    u8 lod_level;           // 0x10d written by calcLODLevel
    u8 state[2];            // 0x10e indexed by DkOctDrawFile::idx
    DkOctDrawObj* next;     // 0x110 next object in the same slot
    f32* lod_ranges;        // 0x114 [14..17] are the LOD thresholds
    u16 slot;               // 0x118 index into DkOctDrawFile::slots (set by dk__Octree__findDrawObject)
    u16 field_11a;          // 0x11a
    u16 draw_index;         // 0x11c position in DkOctDrawFile::draw_list
    u8 pad_0x11e;
    u8 table_slot;          // 0x11f preferred slot in the dk_octdrawfile_slot_table table
    u32 field_120;          // 0x120
};
typedef char check_odo_8[(offsetof(DkOctDrawObj, draw_param) == 0x08) ? 1 : -1];
typedef char check_odo_18[(offsetof(DkOctDrawObj, field_18) == 0x18) ? 1 : -1];
typedef char check_odo_20[(offsetof(DkOctDrawObj, field_20) == 0x20) ? 1 : -1];
typedef char check_odo_38[(offsetof(DkOctDrawObj, field_38) == 0x38) ? 1 : -1];
typedef char check_odo_40[(offsetof(DkOctDrawObj, world_mtx) == 0x40) ? 1 : -1];
typedef char check_odo_c0[(offsetof(DkOctDrawObj, field_c0) == 0xc0) ? 1 : -1];
typedef char check_odo_aabb[(offsetof(DkOctDrawObj, aabb) == 0xd0) ? 1 : -1];
typedef char check_odo_eb[(offsetof(DkOctDrawObj, field_eb) == 0xeb) ? 1 : -1];
typedef char check_odo_flags[(offsetof(DkOctDrawObj, flags) == 0xf8) ? 1 : -1];
typedef char check_odo_100[(offsetof(DkOctDrawObj, field_100) == 0x100) ? 1 : -1];
typedef char check_odo_lod[(offsetof(DkOctDrawObj, lod_level) == 0x10d) ? 1 : -1];
typedef char check_odo_state[(offsetof(DkOctDrawObj, state) == 0x10e) ? 1 : -1];
typedef char check_odo_next[(offsetof(DkOctDrawObj, next) == 0x110) ? 1 : -1];
typedef char check_odo_lodr[(offsetof(DkOctDrawObj, lod_ranges) == 0x114) ? 1 : -1];
typedef char check_odo_slot[(offsetof(DkOctDrawObj, slot) == 0x118) ? 1 : -1];
typedef char check_odo_draw_index[(offsetof(DkOctDrawObj, draw_index) == 0x11c) ? 1 : -1];
typedef char check_odo_table_slot[(offsetof(DkOctDrawObj, table_slot) == 0x11f) ? 1 : -1];
typedef char check_odo_120[(offsetof(DkOctDrawObj, field_120) == 0x120) ? 1 : -1];
typedef char check_odo_size[(sizeof(DkOctDrawObj) == 0x128) ? 1 : -1];

// 48-byte slot; head of a singly linked DkOctDrawObj list.
struct DkOctSlot {
    u8 pad_0x0[0x2c];
    DkOctDrawObj* head;     // 0x2c
};
typedef char check_odfs_size[(sizeof(DkOctSlot) == 0x30) ? 1 : -1];

// One draw-list entry (8 bytes). bit0 of flags is set by dk__OctDrawFile__drawRequestOneObject.
struct DkOctDrawEntry {
    DkOctDrawObj* node;     // 0x0 draw object
    u32 flags;              // 0x4 bit 0 set by drawRequestOneObject
};

// dk::OctDrawFile: allocated with 0x5380 bytes by dk__Octree__create.
struct DkOctDrawFile {
    u8 pad_0x0[0x4];
    DkOctSlot* slots;       // 0x0004 slot array (n_slots entries)
    u8* ents28;             // 0x0008 array of 28-byte entries
    u8 pad_0xc[0x10 - 0xc];
    s32 n_slots;            // 0x0010 number of slots
    s32 n_ents28;           // 0x0014 number of ents28 entries
    u8 pad_0x18[0x1c - 0x18];
    u16* idx_list;          // 0x001c draw index list (bit 15 set on case-2 entries)
    u8 pad_0x20[0x1b0 - 0x20];
    u8 camera[0xc0];     // 0x01b0 address passed to drawWithDisplayFlag (drawSkyObject)
    u8 frustums[0x500];     // 0x0270 80-byte occlusion frustums
    s32 n_occl;             // 0x0770 used entries of frustums
    f32 field_774;          // 0x0774
    u8 field_778;           // 0x0778
    u8 pad_0x779[0x790 - 0x779];
    u8* vtbl_790;           // 0x0790 vtable of the embedded object at 0x790
    u8 pad_0x794[0x820 - 0x794];
    u8* vtbl_820;           // 0x0820 vtable of the embedded object at 0x820
    u8 pad_0x824[0x4360 - 0x824];
    DkOctDrawEntry draw_list[512]; // 0x4360 indexed by DkOctDrawObj::draw_index
    s32 n_draw;             // 0x5360 used entries of draw_list
    s32 hit_table_address;  // 0x5364 hit table address (sethitTableAddress)
    s32 draw_map_model;     // 0x5368 nonzero: draw the map model (setDrawMapModel)
    s32 idx;                // 0x536c selects DkOctDrawObj::state[]
    DkOctDrawObj* sky_obj; // 0x5370 sky object (dk_octdrawfile_set_sky_object, a2 == 0)
    DkOctDrawObj* sky_obj_alt; // 0x5374 sky object (a2 != 0)
    u8 pad_0x5378[4];
    s32 table_count;        // 0x537c number of objects in the dk_octdrawfile_slot_table table
};
typedef char check_odf_slots[(offsetof(DkOctDrawFile, slots) == 0x4) ? 1 : -1];
typedef char check_odf_n_slots[(offsetof(DkOctDrawFile, n_slots) == 0x10) ? 1 : -1];
typedef char check_odf_n_ents28[(offsetof(DkOctDrawFile, n_ents28) == 0x14) ? 1 : -1];
typedef char check_odf_idx_list[(offsetof(DkOctDrawFile, idx_list) == 0x1c) ? 1 : -1];
typedef char check_odf_1b0[(offsetof(DkOctDrawFile, camera) == 0x1b0) ? 1 : -1];
typedef char check_odf_frustums[(offsetof(DkOctDrawFile, frustums) == 0x270) ? 1 : -1];
typedef char check_odf_n_occl[(offsetof(DkOctDrawFile, n_occl) == 0x770) ? 1 : -1];
typedef char check_odf_774[(offsetof(DkOctDrawFile, field_774) == 0x774) ? 1 : -1];
typedef char check_odf_778[(offsetof(DkOctDrawFile, field_778) == 0x778) ? 1 : -1];
typedef char check_odf_vtbl_790[(offsetof(DkOctDrawFile, vtbl_790) == 0x790) ? 1 : -1];
typedef char check_odf_vtbl_820[(offsetof(DkOctDrawFile, vtbl_820) == 0x820) ? 1 : -1];
typedef char check_odf_draw_list[(offsetof(DkOctDrawFile, draw_list) == 0x4360) ? 1 : -1];
typedef char check_odf_n_draw[(offsetof(DkOctDrawFile, n_draw) == 0x5360) ? 1 : -1];
typedef char check_odf_hit[(offsetof(DkOctDrawFile, hit_table_address) == 0x5364) ? 1 : -1];
typedef char check_odf_dmm[(offsetof(DkOctDrawFile, draw_map_model) == 0x5368) ? 1 : -1];
typedef char check_odf_idx[(offsetof(DkOctDrawFile, idx) == 0x536c) ? 1 : -1];
typedef char check_odf_5370[(offsetof(DkOctDrawFile, sky_obj) == 0x5370) ? 1 : -1];
typedef char check_odf_5374[(offsetof(DkOctDrawFile, sky_obj_alt) == 0x5374) ? 1 : -1];
typedef char check_odf_count[(offsetof(DkOctDrawFile, table_count) == 0x537c) ? 1 : -1];
typedef char check_odf_size[(sizeof(DkOctDrawFile) == 0x5380) ? 1 : -1];
