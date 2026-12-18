/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 1 unit file note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"
typedef struct G48 { u32 flags; u32 x4; s8 c[4]; } G48;
extern G48 D_00457480;
extern s32 D_00457478;
void kn__ModelObj__drawShadow(s32, G48*, s16*, s32, s32);
void dk_octdrawfile_draw_object_shadow(s32 u, s32* p);  // 0x00148b40: definition moved into src/anon/unit_00147140.cpp
