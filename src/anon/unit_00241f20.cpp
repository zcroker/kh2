/*
 * System overview: Save-file name table, built by gcc's static initialiser (0x241f20) with its
 *   _GLOBAL__I_ stub (0x241f78).
 * Uses: mcard_icon_name, mcard_icon_sys_name.
 */
#include "../common/types.h"

// Save-file name table, built by gcc's static initialiser (0x241f20) with its _GLOBAL__I_ stub (0x241f78).
struct Ent { char* name; s32 size; };
extern char* mcard_icon_sys_name;
extern char* mcard_icon_name;
static Ent D_01dae688[3] = { {mcard_icon_sys_name, 964}, {mcard_icon_name, 0x8a58}, {0, 0x10fc0} };
