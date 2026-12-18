/*
 * The Characters pages of Jiminy's Journal (Tz::JmDic) and the Ansem reports. The global
 * jm_dic_work holds the world id and the list of entry ids shown; the info record names the unit
 * to load for the character model. Used by unit_0029d008.cpp.
 */
#pragma once
// Data layouts used by src/anon/unit_0029d008.cpp (Tz::JmDic, Jiminy dictionary pages).
#include <stddef.h>
#include "../common/types.h"
#include "unit_002748a0_structs.hpp"
#include "tiny_auto80_queue_objs.hpp"

// Global jm_dic_work (same layout as the local G29d / W1650List views in the unit).
struct JmDicWork {
    u8 pad_0[4];
    s8 field_4;      // 0x4 world id
    s8 cnt;          // 0x5 number of ids
    u16 pad_6;
    s16 ids[0x80];   // 0x8 info3 ids (index from Tz::Jiminy::GetSelectPos)
};
typedef char check_JmDicWork_ids[(offsetof(JmDicWork, ids) == 0x8) ? 1 : -1];

// Record returned by jmdic_info3_entry.
struct JmInfo3Entry {
    u8 field_0;      // 0x0
    s8 load_unit;    // 0x1 unit id given to Tz::UnitLoad
    s8 field_2;      // 0x2
    u8 pad_3[9];
    u16 field_c;     // 0xc looked up with find_halfword_in_table
};
typedef char check_JmInfo3Entry_c[(offsetof(JmInfo3Entry, field_c) == 0xc) ? 1 : -1];
