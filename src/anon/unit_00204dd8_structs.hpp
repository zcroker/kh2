/*
 * Input record of the MegaBirth particle emitter with a matrix head (ppp effect scripts): particle
 * count, birth type (how the start matrix is built), a direction and flags that ask for extra per-
 * particle arrays. Used by unit_00204dd8.cpp.
 */
#ifndef UNIT_00204DD8_STRUCTS_HPP
#define UNIT_00204DD8_STRUCTS_HPP
// ppp MegaBirth (matrix head) program input record used by unit_00204dd8.cpp.
#include "../common/types.h"
#include <stddef.h>

struct PppMbMtxDef {
    u8 pad_0x0[0x1c];
    u16 count;         // 0x1c number of particles to allocate
    u8 pad_0x1e[8];
    u8 birth_type;     // 0x26 odd: unit matrix scaled by ppp_part_scale, even: copy ppp_part_matrix
    u8 pad_0x27[0x71];
    f32 dir[3];        // 0x98 direction, normalised into the emitter's v[]
    u8 pad_0xa4[0x25];
    u8 has_particle_array;       // 0xc9 non-zero: allocate the 32-byte per-particle array (p88)
    u8 pad_0xca[2];
    u8 field_cc;       // 0xcc 1..3 also allocate p84; non-zero skips megabirth_mul_work_matrices
};
typedef char check_PppMbMtxDef_count[(offsetof(PppMbMtxDef, count) == 0x1c) ? 1 : -1];
typedef char check_PppMbMtxDef_birth_type[(offsetof(PppMbMtxDef, birth_type) == 0x26) ? 1 : -1];
typedef char check_PppMbMtxDef_dir[(offsetof(PppMbMtxDef, dir) == 0x98) ? 1 : -1];
typedef char check_PppMbMtxDef_field_c9[(offsetof(PppMbMtxDef, has_particle_array) == 0xc9) ? 1 : -1];
typedef char check_PppMbMtxDef_field_cc[(offsetof(PppMbMtxDef, field_cc) == 0xcc) ? 1 : -1];

#endif
