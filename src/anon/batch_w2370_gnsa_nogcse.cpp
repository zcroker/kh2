/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 1 unit file note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

struct WHdr_w2370 { u8 pad[12]; s32 count; };
void dpd_setup(u32);

// Relocates a loaded data block: patches the non-null offsets in its 32-byte
// entries to absolute addresses, then hands each listed offset to 001e4f40.
void ryj__EFFECT_DATA__Setup(u32 a0, u32 a1, u32 a2, u32 a3);  // 0x001dc098: definition moved into src/anon/unit_001dbfd8.cpp
