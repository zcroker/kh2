/*
 * System overview: one small setter from the YS area file.
 * What it does in the game: ys_area_bgm_set copies a 4-byte BGM setting (probably the field and
 *   battle music ids of the area) into the global that the music code reads.
 * Connections: the rest of the YS area file (0x1a8618-0x1abad8) and dk::BGM.
 */
// Linked unit 0x1a9110-0x1a9130 (YS file 0x1a8618-0x1abad8, part).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"

#ifndef QCOPY
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#endif

// 001a9110 (from src/anon/batch_w1726_g.cpp)
namespace n001a9110 {
struct U4 { u8 b[4]; };
extern U4 ys_area_bgm asm("ys_area_bgm");
void ys_area_bgm_set(U4* p) asm("ys_area_bgm_set");
void ys_area_bgm_set(U4* p) { ys_area_bgm = *p; }
} // n001a9110

