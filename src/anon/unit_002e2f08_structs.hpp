/*
 * Header of the minigame data files read by Ti::MGUnitSeq and Ti::MapPathOpt (unit sequences and
 * paths for trap objects): TiSeqFileHdr has the record count at +8 and the record table after it.
 * Used by unit_002e2f08.cpp.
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
