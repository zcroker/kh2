/*
 * System overview: part of the Journal's puzzle page (JmPuzzle).
 * What it does in the game: JmPuzzle::InitInfo clears the puzzle page work and sets its starting
 *   flags.
 * Connections: the other Journal (Jm) pages and the puzzle piece data.
 */
// Linked unit 0x002aeb28-0x002aeba0 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/jm_newinfo.hpp"
#include "../tozawa/jm_complete.hpp"
#include "../tozawa/jm_puzzle.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "jm_puzzle_work.hpp"

// 002aeb28 (was src/tozawa/jm_puzzle.cpp)
namespace Tz { // method 002aeb28
extern JmPuzzleWork* jm_puzzle_work asm("jm_puzzle_work");
void memset(void*, u32, u32) asm("memset");
// Resets the Journal puzzle info: clears the work and sets the starting flags.
void JmPuzzle::InitInfo() {
    u32 s0 = 0x00360000;
    (void)s0;
    memset((void*)jm_puzzle_work, 0, 152);

    {
        JmPuzzleWork* p = jm_puzzle_work;
        s32 m = -1;
        p->flags_b = (s8)m;
    }

    {
        s32 m = -257;
        JmPuzzleWork* p = jm_puzzle_work;
        u32 w = p->flags;
        w = w & (u32)m;
        p->flags = w;
    }

    {
        s32 m = -513;
        JmPuzzleWork* p = jm_puzzle_work;
        u32 w = p->flags;
        w = w & (u32)m;
        p->flags = w;
    }

    {
        s32 m = -2049;
        JmPuzzleWork* p = jm_puzzle_work;
        u32 w = p->flags;
        w = w & (u32)m;
        p->flags = w;
    }
}
}  // Tz

