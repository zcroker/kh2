/*
 * Work areas of particle ("ppp") programs for thunder effects and part transforms. WorkShipolyDes
 * is the pppEiDrawShipolyDes work area (a buffer freed with pppFree); PppTblEnt is a 16-byte entry
 * of the part manager table, pointing to the object base of the work areas. Used by
 * unit_001f45f8.cpp.
 */
#pragma once
// Work area layouts for unit_001f45f8 (ppp programs). Only touched fields are named.
#include <stddef.h>
#include "../common/types.h"

#define PPP1F45_CHECK(T, f, off) typedef char check1f45_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]

// pppEiDrawShipolyDes work area (PppPObj::work + PppCmd::offs[3]).
struct WorkShipolyDes {
    u8 pad_0x0[8];
    u32 buf;               // 0x08 pppFree'd buffer, cleared after free
};
PPP1F45_CHECK(WorkShipolyDes, buf, 0x8);

// 16-byte entry of the table at PppMng::tbl (ppp_part_mng + 0x80).
struct PppTblEnt {
    s32 field_0;           // 0x00
    u8* base;              // 0x04 object base; work areas at base + ofs + 0xa0
    s32 field_8;           // 0x08
    s32 field_c;           // 0x0c
};
PPP1F45_CHECK(PppTblEnt, base, 0x4);
typedef char check1f45_PppTblEnt_size[(sizeof(PppTblEnt) == 0x10) ? 1 : -1];
