/*
 * System overview (header): Field layouts used by src/anon/unit_0011c128.cpp (kn::ModelObj,
 *   kn::Model, kn::IKAdjust). Only the fields seen in that file are named; the rest is padding.
 *   Sizes are the known minimum.
 * Used by: src/anon/unit_0011c128.cpp.
 * Types: KnModelObj, KnDataNode, KnModel, KnIKAdjust, KnHrcBone, KnModelPart, KnModelHeader,
 *   KnDrawArg.
 */
// Field layouts used by src/anon/unit_0011c128.cpp (kn::ModelObj, kn::Model, kn::IKAdjust).
// Only the fields seen in that file are named; the rest is padding. Sizes are the known minimum.
#ifndef UNIT_0011C128_STRUCTS_HPP
#define UNIT_0011C128_STRUCTS_HPP

#include "../common/types.h"
#include <stddef.h>

// kn::ModelObj (functions kn__ModelObj__*, 0x11c2d0 init, 0x11c438 unlink).
struct KnModelObj {
    u32 next;          // 0x000 next object in the live-object list kn_model_obj_list
    u32 next_in_model; // 0x004 next object in the owning model's list (Model::obj_list)
    u32 field_8;       // 0x008
    u32 flags;         // 0x00c bit 0, bit 1 (stealth state)
    void* allocator;   // 0x010 vtable slot 0 allocates, slot 1 frees
    void* model;       // 0x014 owning kn::Model (virtual calls)
    void* last_motion;    // 0x018 last motion source given to 0x11c4e8
    u32 field_1c;      // 0x01c
    u32 field_20;      // 0x020
    u32 field_24;      // 0x024
    u32 pending_block;      // 0x028 pending block, freed through allocator
    u8* matrices;      // 0x02c table of 64-byte matrices (getGMatrix)
    u32 field_30;      // 0x030
    u32 field_34;      // 0x034
    u32 anim_list;     // 0x038 first animation work (walked with getNext)
    u32 field_3c;      // 0x03c
    u8 field_40[0x40]; // 0x040 passed to the draw virtuals
    u8 work_mtx[0x40]; // 0x080 work matrix
    u8 pad_c0[0x40];   // 0x0c0
    u32 field_100;     // 0x100
    u32 part_index;     // 0x104 part index passed to the model's part virtuals
    u32 field_108;     // 0x108
    u32 field_10c;     // 0x10c
    u8 pad_110[0x14];  // 0x110
    u32 data_list;     // 0x124 list of keyed data nodes (0x11ec28, 0x11ecc8, 0x11ed48)
};

// Node of KnModelObj::data_list (0x11ec28 allocates it with the data copied after the header).
struct KnDataNode {
    u32 key;  // 0x0 lookup key of the data node
    u32 size; // 0x4 bytes of data at 0x10
    u32 prev; // 0x8 previous node address, 0 at the head
    u32 next; // 0xc next node address, 0 at the tail
};

// kn::Model (ctor 0x11ee18, initModelObj, getNextModelObj).
struct KnModel {
    u32 vt;       // 0x0 vtable word
    u8* header;   // 0x4 model data (u16 part count at +0x10)
    u32 obj_list; // 0x8 first KnModelObj
    u32 flags;    // 0xc model flags (bit 0, bit 1 set and cleared by the model code)
};

// kn::IKAdjust.
struct KnIKAdjust {
    u8 pad_0[0x10];
    union {
        u64 flags;   // 0x10 bit 53: terminator
        u32 flags_lo; // 0x10 low word (cleared by kn__Motion__clearIKAdjustResult)
    };
    u8 pad_18[6];
    u16 bone;    // 0x1e bone index
};

typedef char check_KnModelObj_flags[(offsetof(KnModelObj, flags) == 0xc) ? 1 : -1];
typedef char check_KnModelObj_model[(offsetof(KnModelObj, model) == 0x14) ? 1 : -1];
typedef char check_KnModelObj_pending_block[(offsetof(KnModelObj, pending_block) == 0x28) ? 1 : -1];
typedef char check_KnModelObj_anim_list[(offsetof(KnModelObj, anim_list) == 0x38) ? 1 : -1];
typedef char check_KnModelObj_field_40[(offsetof(KnModelObj, field_40) == 0x40) ? 1 : -1];
typedef char check_KnModelObj_work_mtx[(offsetof(KnModelObj, work_mtx) == 0x80) ? 1 : -1];
typedef char check_KnModelObj_field_100[(offsetof(KnModelObj, field_100) == 0x100) ? 1 : -1];
typedef char check_KnModelObj_field_10c[(offsetof(KnModelObj, field_10c) == 0x10c) ? 1 : -1];
typedef char check_KnModelObj_data_list[(offsetof(KnModelObj, data_list) == 0x124) ? 1 : -1];
typedef char check_KnDataNode_next[(offsetof(KnDataNode, next) == 0xc) ? 1 : -1];
typedef char check_KnModel_flags[(offsetof(KnModel, flags) == 0xc) ? 1 : -1];
typedef char check_KnIKAdjust_flags[(offsetof(KnIKAdjust, flags) == 0x10) ? 1 : -1];
typedef char check_KnIKAdjust_size[(sizeof(KnIKAdjust) == 0x20) ? 1 : -1];
typedef char check_KnIKAdjust_bone[(offsetof(KnIKAdjust, bone) == 0x1e) ? 1 : -1];

// One 64-byte hierarchy entry returned by the model's vtable slot 8 (getHrcParent).
struct KnHrcBone {
    u32 field_0;   // 0x0
    s16 parent;    // 0x4 parent index (< 0: none)
    s16 field_6;   // 0x6
    u64 flags;     // 0x8 bone flags (bit 53 = terminator)
    u8 pad_10[0x30];
};

// One 16-byte part record of the model data (starts at KnModelHeader+0x20).
struct KnModelPart {
    u8 pad_0[6];
    u16 flags_6;   // 0x6 bit 0 sets KnModel::flags bit 1
    u32 field_8;   // 0x8 > 0xffff sets KnModel::flags bit 0
    u8 pad_c[4];
};

// Model data at KnModel::header.
struct KnModelHeader {
    u32 field_0;     // 0x00
    u32 blend_mode;     // 0x04 blend mode given to gs_alpha_for_blend_mode / gs_test_for_blend_mode
    u8 pad_8[0x8];
    u16 part_count;  // 0x10 number of entries in parts
    u8 pad_12[0xe];
    KnModelPart parts[1];  // 0x20 model parts (part_count entries)
};

// Second argument of kn::ModelObj::draw_ (only the field passed on to the draw virtuals).
struct KnDrawArg {
    u8 pad_0[0x34];
    u32 field_34;  // 0x34
};

typedef char check_KnHrcBone_size[(sizeof(KnHrcBone) == 64) ? 1 : -1];
typedef char check_KnModelPart_size[(sizeof(KnModelPart) == 16) ? 1 : -1];
typedef char check_KnModelHeader_parts[(offsetof(KnModelHeader, parts) == 0x20) ? 1 : -1];
typedef char check_KnDrawArg_field_34[(offsetof(KnDrawArg, field_34) == 0x34) ? 1 : -1];

#endif
