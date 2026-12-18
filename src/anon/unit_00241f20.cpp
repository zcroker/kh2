/*
 * System overview: the table of files written into a memory card save folder.
 * What it does in the game: lists the icon.sys file, the icon file and the save data with their
 *   sizes; the memory card code uses it when creating a save.
 * Globals: the 3-entry name table (built by the static initialiser), mcard_icon_sys_name,
 *   mcard_icon_name.
 * Connections: the memory card screens (Tz::MCard, unit_00241e18.cpp).
 */
#include "../common/types.h"

// Save-file name table, built by gcc's static initialiser (0x241f20) with its _GLOBAL__I_ stub (0x241f78).
struct Ent { char* name; s32 size; };
extern char* mcard_icon_sys_name;
extern char* mcard_icon_name;
static Ent mcard_file_size_table[3] = { {mcard_icon_sys_name, 964}, {mcard_icon_name, 0x8a58}, {0, 0x10fc0} };
