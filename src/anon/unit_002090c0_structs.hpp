/*
 * Work area of the pppRyjMegaBirthModel particle program (a model particle emitter in the effect
 * scripts). EmH holds a cleared quadword and the particle buffers that the destructor frees with
 * pppFree. Used by unit_002090c0.cpp.
 */
#pragma once
// Data layouts used by src/anon/unit_002090c0.cpp (pppRyjMegaBirthModel work area).
#include <stddef.h>
#include "../common/types.h"
#include "unit_001fb350_obj.h"

typedef unsigned int u128g __attribute__((mode(TI)));

// Work area of pppRyjMegaBirthModel (at PppPObj::work + PppCmd::offs[2]).
struct EmH {
    u128g v;      // 0x00 cleared as one quadword
    u8* parts;    // 0x10 pppFree'd by the destructor
    u8* p20;      // 0x14 pppFree'd by the destructor
    u8* p24;      // 0x18 pppFree'd by the destructor
    s32 count;    // 0x1c
    u16 h32;      // 0x20
    u16 h34;      // 0x22
};
PPP1FB_CHECK(EmH, parts, 0x10);
PPP1FB_CHECK(EmH, p24, 0x18);
PPP1FB_CHECK(EmH, h34, 0x22);
