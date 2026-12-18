/*
 * Multi-part models (kn::ModelMulti, 0x2c bytes): a character or object model made of several
 * model groups that share one skeleton. The model points at a data blob with a zero-terminated
 * table of offsets to its sub models and keeps their count; the sub models are only reached
 * through their vtables. Used by unit_00123990.cpp.
 */
// Structs for src/anon/unit_00123990.cpp (kn::ModelMulti, kn::Motion and a matrix-holding object).
#pragma once
#include "../common/types.h"
#include <stddef.h>

// Data blob a kn::ModelMulti points at: a zero-terminated table of byte offsets
// (from the blob start) to the sub models, at +0x10.
struct KnModelMultiData {
    u8 pad_00[0x10];
    s32 model_offs[1];  // 0x10, ends with 0
};
typedef char check_KnModelMultiData_offs[(offsetof(KnModelMultiData, model_offs) == 0x10) ? 1 : -1];

// A sub model reached through kn::ModelMulti::getModel; only its vtable is used here.
struct KnSubModel {
    void** vtbl;
};

// kn::ModelMulti object (size 0x2c).
struct KnModelMulti {
    void* vtbl;                  // 0x00
    KnModelMultiData* data;      // 0x04
    u8 pad_08[8];                // 0x08
    s32 model_num;               // 0x10, models in data->model_offs
    s32 field_14[3];             // 0x14, running sum of vtbl slot 2 over the models
    s32 group_sum[3];            // 0x20, running sum of vtbl slot 12 (group count) over the models
};
typedef char check_KnModelMulti_data[(offsetof(KnModelMulti, data) == 0x4) ? 1 : -1];
typedef char check_KnModelMulti_num[(offsetof(KnModelMulti, model_num) == 0x10) ? 1 : -1];
typedef char check_KnModelMulti_14[(offsetof(KnModelMulti, field_14) == 0x14) ? 1 : -1];
typedef char check_KnModelMulti_gs[(offsetof(KnModelMulti, group_sum) == 0x20) ? 1 : -1];
typedef char check_KnModelMulti_size[(sizeof(KnModelMulti) == 0x2c) ? 1 : -1];

// kn::Motion object (size 0x18): vtable kn_motion_vtable, ctor stores one argument and clears the rest.
struct KnMotion {
    u32 vtbl;       // 0x00
    u32 field_04;   // 0x04, ctor argument
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
};
typedef char check_KnMotion_size[(sizeof(KnMotion) == 0x18) ? 1 : -1];

// Object used by 00124810..00124b10: a matrix array plus a skeleton object.
struct Obj00124810 {
    void* vtbl;          // 0x00
    u8* mats;            // 0x04, 64-byte matrices, one per bone
    u8 pad_08[8];        // 0x08
    u32 field_10;        // 0x10
    void* skel;          // 0x14, object with vtable (slot 7 count, slot 8 bone array)
    u8 field_18;         // 0x18
    u8 mats_done;        // 0x19, set once skeleton_calc_matrices has filled mats
};
typedef char check_Obj00124810_mats[(offsetof(Obj00124810, mats) == 0x4) ? 1 : -1];
typedef char check_Obj00124810_10[(offsetof(Obj00124810, field_10) == 0x10) ? 1 : -1];
typedef char check_Obj00124810_skel[(offsetof(Obj00124810, skel) == 0x14) ? 1 : -1];
typedef char check_Obj00124810_18[(offsetof(Obj00124810, field_18) == 0x18) ? 1 : -1];
typedef char check_Obj00124810_19[(offsetof(Obj00124810, mats_done) == 0x19) ? 1 : -1];
