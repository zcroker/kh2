/*
 * System overview (header): jm_diagram_work / jm_diagram_layout records (Jiminy journal character
 *   diagram), unit_002a0908.cpp.
 * Used by: src/anon/unit_002a0908.cpp.
 * Types: JmDiagramItem, JmDiagramWork, JmDiagramLayout, JmInfo3Entry.
 */
#pragma once
// jm_diagram_work / jm_diagram_layout records (Jiminy journal character diagram), unit_002a0908.cpp.
#include "../common/types.h"
#include "./unit_0014ecb8_structs.hpp"
#include <stddef.h>

struct JmDiagramItem { u16 id; s16 x; s16 y; s16 pad; };

/* What jm_diagram_work points to. */
struct JmDiagramWork {
    s8 n;                   /* 0x00 item count */
    u8 sel;                 /* 0x01 selected item (read signed) */
    s8 kind;                /* 0x02 */
    u8 pad_3;
    char name[64];          /* 0x04 name text of the selected item */
    s16 field_44;           /* 0x44 */
    s16 field_46;           /* 0x46 */
    s16 field_48;           /* 0x48 */
    s16 field_4a;           /* 0x4a */
    s16 field_4c;           /* 0x4c */
    s16 field_4e;           /* 0x4e */
    JmDiagramItem it[1];    /* 0x50 */
};
typedef char check_JmDiagramWork_name[(offsetof(JmDiagramWork, name) == 0x4) ? 1 : -1];
typedef char check_JmDiagramWork_field_44[(offsetof(JmDiagramWork, field_44) == 0x44) ? 1 : -1];
typedef char check_JmDiagramWork_it[(offsetof(JmDiagramWork, it) == 0x50) ? 1 : -1];

/* What jm_diagram_layout points to. */
struct JmDiagramLayout {
    DkSprite sprite_0;        /* 0x000 */
    DkSprite active;          /* 0x198 built by Tz::JmDiagram::CreateActive */
    DkSprite cursor;          /* 0x330 built by Tz::JmDiagram::CreateCursor */
    DkSpriteExLayout name_sprite;   /* 0x4c8 shows JmDiagramWork::name */
};
typedef char check_JmDiagramLayout_active[(offsetof(JmDiagramLayout, active) == 0x198) ? 1 : -1];
typedef char check_JmDiagramLayout_cursor[(offsetof(JmDiagramLayout, cursor) == 0x330) ? 1 : -1];
typedef char check_JmDiagramLayout_name_sprite[(offsetof(JmDiagramLayout, name_sprite) == 0x4c8) ? 1 : -1];

/* Record returned by jmdiagram_info3_entry(id). */
struct JmInfo3Entry {
    u8 pad_0[2];
    s8 field_2;             /* 0x02 */
    u8 pad_3[3];
    u16 name_msg;            /* 0x06 message id */
    u8 pad_8[8];
    u16 flags;              /* 0x10 */
};
typedef char check_JmInfo3Entry_field_6[(offsetof(JmInfo3Entry, name_msg) == 0x6) ? 1 : -1];
typedef char check_JmInfo3Entry_flags[(offsetof(JmInfo3Entry, flags) == 0x10) ? 1 : -1];
