/*
 * System overview (header): Small records reached through BD_VALUE script arguments in
 *   unit_0016d2e0.cpp.
 * Used by: src/anon/unit_0016d2e0.cpp.
 * Types: BdVec3f, GmThreadNode.
 */
#pragma once
// Small records reached through BD_VALUE script arguments in unit_0016d2e0.cpp.
#include "../common/types.h"
#include <stddef.h>

/* A plain float vector passed by pointer in a BD_VALUE slot. */
struct BdVec3f {
    f32 x, y, z;
};

/* Object returned by obj_list_insert (gm thread list); only the field written here. */
struct GmThreadNode {
    u8 pad_00[0x24];
    u32 field_24;       /* 0x24 set from the 3rd script argument */
};
typedef char check_GmThreadNode_24[(offsetof(GmThreadNode, field_24) == 0x24) ? 1 : -1];
