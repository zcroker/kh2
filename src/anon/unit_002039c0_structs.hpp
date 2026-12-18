/*
 * Work areas of small particle ("ppp") helpers: the pppRyjShipolyBone work area (an init flag and
 * a buffer freed by its destroy step) and a MegaBirth emitter with a matrix head, whose pointers
 * are needed by some birth types. Used by unit_002039c0.cpp.
 */
#ifndef UNIT_002039C0_STRUCTS_HPP
#define UNIT_002039C0_STRUCTS_HPP
// ppp work areas used by unit_002039c0.cpp.
#include "../common/types.h"
#include <stddef.h>

// pppRyjShipolyBone work area (at obj + PppCmd::offs[1] + 0xa0).
struct PppShipolyWork {
    s32 field_0;          // 0x0
    u8 field_4;           // 0x4
    u8 field_5;           // 0x5 set to 1 on init
    u8 pad_6[2];
    s32 buf;              // 0x8 pppAlloc buffer, freed by pppRyjDrawShipolyBoneDes
};
typedef char check_PppShipolyWork_buf[(offsetof(PppShipolyWork, buf) == 8) ? 1 : -1];

// MegaBirth emitter with a matrix head (EmG in unit_00204dd8.cpp), read by megabirth_can_emit.
struct PppMbEmitMtx {
    f32 m[4][4];          // 0x00
    f32 v[4];             // 0x40
    u8* parts;            // 0x50
    u8* p84;              // 0x54 needed by birth types 1, 2, 3
    u8* p88;              // 0x58 needed when def byte 201 is set
    s32 count;            // 0x5c
};
typedef char check_PppMbEmitMtx_parts[(offsetof(PppMbEmitMtx, parts) == 0x50) ? 1 : -1];
typedef char check_PppMbEmitMtx_p88[(offsetof(PppMbEmitMtx, p88) == 0x58) ? 1 : -1];

#endif
