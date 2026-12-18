/*
 * System overview (header): Views of the KeTh* bullet-pool records used by unit_00221e28.cpp.
 * Used by: src/anon/unit_00221e28.cpp.
 * Types: KeThBpNode, KeThResHd, KeThCp.
 */
#pragma once
// Views of the KeTh* bullet-pool records used by unit_00221e28.cpp.
#include "../common/types.h"
#include <stddef.h>

/* One pooled node (same object as VifPkt_w2370 / Node_w1796 in unit_00221e28.cpp). */
struct KeThBpNode {
    KeThBpNode* next;   /* 0x00 free-list / owner-list link */
    void* prev;         /* 0x04 previous node or owning KeThCp */
    u8 pad_08[0x28];
    s32 field_30;       /* 0x30 */
    u8 pad_34[0xa];
    u16 flags;          /* 0x3e */
    u8 field_40[0x10];  /* 0x40 xyz vector */
    u8 pad_50[0xc];
    s32 field_5c;       /* 0x5c */
    u8 field_60[0x10];  /* 0x60 xyz vector */
};
typedef char check_KeThBpNode_flags[(offsetof(KeThBpNode, flags) == 0x3e) ? 1 : -1];
typedef char check_KeThBpNode_5c[(offsetof(KeThBpNode, field_5c) == 0x5c) ? 1 : -1];
typedef char check_KeThBpNode_60[(offsetof(KeThBpNode, field_60) == 0x60) ? 1 : -1];

/* Pool header: nodes start right after it (at 0x10). */
struct KeThResHd {
    u8 node_count;        /* 0x00 */
    u8 item_count;        /* 0x01 items per node */
    u16 stride;           /* 0x02 node size in bytes */
    KeThBpNode* free_list;/* 0x04 */
    u8 pad_08[0x8];
};
typedef char check_KeThResHd_size[(sizeof(KeThResHd) == 0x10) ? 1 : -1];

/* Owner list of nodes. */
struct KeThCp {
    KeThBpNode* head;   /* 0x00 */
    u8 flags;           /* 0x04 */
};
typedef char check_KeThCp_flags[(offsetof(KeThCp, flags) == 4) ? 1 : -1];
