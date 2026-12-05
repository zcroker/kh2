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

// 002aeb28 (was src/tozawa/jm_puzzle.cpp)
namespace Tz { // method 002aeb28
extern u8* jm_puzzle_work asm("jm_puzzle_work");
void memset(void*, u32, u32) asm("memset");
void JmPuzzle::InitInfo() {
    u32 s0 = 0x00360000;
    (void)s0;
    memset((void*)jm_puzzle_work, 0, 152);

    {
        u8* p = jm_puzzle_work;
        s32 m = -1;
        *(s8*)(p + 52) = (s8)m;
    }

    {
        s32 m = -257;
        u8* p = jm_puzzle_work;
        u32 w = *(u32*)(p + 52);
        w = w & (u32)m;
        *(u32*)(p + 52) = w;
    }

    {
        s32 m = -513;
        u8* p = jm_puzzle_work;
        u32 w = *(u32*)(p + 52);
        w = w & (u32)m;
        *(u32*)(p + 52) = w;
    }

    {
        s32 m = -2049;
        u8* p = jm_puzzle_work;
        u32 w = *(u32*)(p + 52);
        w = w & (u32)m;
        *(u32*)(p + 52) = w;
    }
}
}  // Tz

