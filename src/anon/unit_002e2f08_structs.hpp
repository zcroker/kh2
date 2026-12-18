/*
 * System overview (header): Data layouts used by src/anon/unit_002e2f08.cpp (Ti::MGUnitSeq,
 *   Ti::MapPathOpt, Ti path traps).
 * Used by: src/anon/unit_002e2f08.cpp.
 * Types: TiSeqFileHdr.
 */
#pragma once
// Data layouts used by src/anon/unit_002e2f08.cpp (Ti::MGUnitSeq, Ti::MapPathOpt, Ti path traps).
#include <stddef.h>
#include "../common/types.h"
#include "../yasui/libys/bd_obj_ref.h"
#include "../yasui/libys/npc_obj.h"
#include "unit_00169f98_obj.h"
#include "unit_00197fe0_obj.h"

// Header of the Ti::MGUnitSeq and Ti::MapPathOpt data files: a count at 8, records from 0x10.
struct TiSeqFileHdr {
    u32 field_0;   // 0x0
    u32 field_4;   // 0x4
    s32 count;     // 0x8 number of records
    u32 field_c;   // 0xc
};
typedef char check_TiSeqFileHdr_count[(offsetof(TiSeqFileHdr, count) == 0x8) ? 1 : -1];
