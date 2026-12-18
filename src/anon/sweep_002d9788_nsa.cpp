/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 1 unit file note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Functions: vset.
 */
#include "../common/types.h"
typedef struct V4 { f32 x, y, z, w; } V4;
typedef struct O4s { u8 pad[8]; u32 fl; } O4s;
typedef struct O4 { u8 pad[0xc]; O4s* s; u8 pad2[0x108 - 0x10]; u32 fl; } O4;
void func_001780d8(O4*);
void func_00198860(O4*, s32);
void func_0016bd60(O4*, s32);
void YS__OBJ__set_xyzrot(O4*, V4*);
void func_0017a7d8(O4*);
static inline void vset(V4* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
void Ti__MGHachimitsuPlayer___OVR_initialize(O4* p);  // 0x002d9788: definition moved into src/anon/unit_002d96d8.cpp
