// Layouts used by src/anon/unit_00145600.cpp (dk::OctDrawFile and its draw-list nodes).
#ifndef UNIT_00145600_OBJ_HPP
#define UNIT_00145600_OBJ_HPP
#include "../common/types.h"
#include <stddef.h>

// Object linked into an OctDrawFile slot list / draw list.
struct OdfNode {
    u8 pad_0x0[0xf8];
    u32 flags;            // 0xf8
    u8 pad_0xfc[0x110 - 0xfc];
    OdfNode* next;        // 0x110 next node in the same slot
    u8 pad_0x114[0x118 - 0x114];
    u16 slot;             // 0x118 index into OctDrawFile::slots
    u16 field_11a;        // 0x11a
    u16 draw_index;       // 0x11c position in OctDrawFile::draw_list
};
typedef char check_odfn_flags[(offsetof(OdfNode, flags) == 0xf8) ? 1 : -1];
typedef char check_odfn_next[(offsetof(OdfNode, next) == 0x110) ? 1 : -1];
typedef char check_odfn_slot[(offsetof(OdfNode, slot) == 0x118) ? 1 : -1];
typedef char check_odfn_draw_index[(offsetof(OdfNode, draw_index) == 0x11c) ? 1 : -1];

// 48-byte slot; head of a singly linked OdfNode list.
struct OdfSlot {
    u8 pad_0x0[0x2c];
    OdfNode* head;        // 0x2c
};
typedef char check_odfs_size[(sizeof(OdfSlot) == 0x30) ? 1 : -1];

// One draw-list entry (8 bytes).
struct OdfDrawEntry {
    OdfNode* node;        // 0x0
    u32 flags;            // 0x4
};

struct OctDrawFile {
    u8 pad_0x0[0x4];
    OdfSlot* slots;       // 0x4
    u8* ents28;           // 0x8 array of 28-byte entries
    u8 pad_0xc[0x10 - 0xc];
    s32 n_slots;          // 0x10
    s32 n_ents28;         // 0x14
    u8 pad_0x18[0x1c - 0x18];
    u16* idx_list;        // 0x1c
    u8 pad_0x20[0x770 - 0x20];
    s32 n_occl;           // 0x770 used entries of the 80-byte frustums at 0x270
    u8 pad_0x774[0x790 - 0x774];
    u8* vtbl_790;         // 0x790
    u8 pad_0x794[0x820 - 0x794];
    u8* vtbl_820;         // 0x820
    u8 pad_0x824[0x4360 - 0x824];
    OdfDrawEntry draw_list[512];  // 0x4360
    s32 n_draw;           // 0x5360
    s32 hit_table_address; // 0x5364
    s32 draw_map_model;   // 0x5368
    u8 pad_0x536c[0x5370 - 0x536c];
    u32 field_5370;       // 0x5370
    u32 field_5374;       // 0x5374
};
typedef char check_odf_slots[(offsetof(OctDrawFile, slots) == 0x4) ? 1 : -1];
typedef char check_odf_n_slots[(offsetof(OctDrawFile, n_slots) == 0x10) ? 1 : -1];
typedef char check_odf_n_ents28[(offsetof(OctDrawFile, n_ents28) == 0x14) ? 1 : -1];
typedef char check_odf_idx_list[(offsetof(OctDrawFile, idx_list) == 0x1c) ? 1 : -1];
typedef char check_odf_n_occl[(offsetof(OctDrawFile, n_occl) == 0x770) ? 1 : -1];
typedef char check_odf_vtbl_790[(offsetof(OctDrawFile, vtbl_790) == 0x790) ? 1 : -1];
typedef char check_odf_vtbl_820[(offsetof(OctDrawFile, vtbl_820) == 0x820) ? 1 : -1];
typedef char check_odf_draw_list[(offsetof(OctDrawFile, draw_list) == 0x4360) ? 1 : -1];
typedef char check_odf_n_draw[(offsetof(OctDrawFile, n_draw) == 0x5360) ? 1 : -1];
typedef char check_odf_hit[(offsetof(OctDrawFile, hit_table_address) == 0x5364) ? 1 : -1];
typedef char check_odf_dmm[(offsetof(OctDrawFile, draw_map_model) == 0x5368) ? 1 : -1];
typedef char check_odf_5370[(offsetof(OctDrawFile, field_5370) == 0x5370) ? 1 : -1];
typedef char check_odf_5374[(offsetof(OctDrawFile, field_5374) == 0x5374) ? 1 : -1];

#endif
