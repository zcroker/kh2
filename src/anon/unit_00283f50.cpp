/*
 * System overview: two small camp menu (Tz) helpers.
 * What it does in the game: Tz::CmTutorial::Setup and a helper load the picture file of the current
 *   tutorial page and set up its image; ChgMember::Load frees the party member change data when it
 *   is loaded and clears its load slot (5100).
 * Connections: the file loader and the camp menu tutorial and party member screens.
 */
// Linked unit 0x00283f50-0x00284088 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../tozawa/gumi_pause.hpp"
#include "../tozawa/cmenu_config.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tz/ui_accessors.hpp"
#include "../tozawa/item_info.hpp"
#include "../tozawa/multi_seq.hpp"
#include "../tozawa/party_info.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/chg_member.hpp"

// 00283f50 (was src/anon/auto80_199_queue.cpp)
namespace n00283f50 {
// 0x0016fba0: definition moved into src/anon/unit_0016e8f8.cpp

void func_00170888(u32 a0) asm("_Z13func_00170888j");
u32 func_00253b30(u32 a0, u32 a1) asm("_Z13func_00253b30jj");
// Tutorial screen setup: loads the image file for the current tutorial page.
/*TARGET 00283f50*/
void Tz__CmTutorial__Setup(void) asm("_Z21Tz__CmTutorial__Setupv");
void Tz__CmTutorial__Setup(void) {
    u8 work0[128];
    u8 work1[32];
    u8* p = (u8*)cm_tutorial_state;
    p += (s32)(s8)p[14];

    cmtutorial_make_gra_name((u32)work1, (s32)(s8)p[4]);
    func_00253b30((u32)work0, (u32)work1);
    func_00170518((u32)work0, 5100, 0);
    func_00170888(0);
}
}  // namespace n00283f50

// 00283fb0 (was src/anon/auto80_199_queue.cpp)
namespace n00283fb0 {
u32 func_00253b30(u32 a0, u32 a1) asm("_Z13func_00253b30jj");
struct TutImageV { u8 p0[400]; u8 f_190; };
// Loads the tutorial picture file for the current tutorial page and sets up its image.
/*TARGET 00283fb0*/
void func_00283fb0(void) asm("_Z13func_00283fb0v");
void func_00283fb0(void) {
    u8 work0[128];
    u8 work1[32];
    u8* p = (u8*)cm_tutorial_state;

    cmtutorial_make_gra_name((u32)work1, (s32)(s8)p[(s32)(s8)p[14] + 4]);
    func_00253b30((u32)work0, (u32)work1);

    Tz__MenuFile__alloc(D_0035f2b0, (u32)work0, 24);
    YI__IMAGE__Init(cm_tutorial_work, func_00290948(D_0035f2b0, 0));

    ((TutImageV*)cm_tutorial_work)->f_190 = 1;
}
}  // namespace n00283fb0

// 00284048 (was src/tozawa/chg_member.cpp)
namespace Tz { // method 00284048
extern u32 D_0035f2b0 asm("D_0035f2b0");
u32 func_00170320(...) asm("func_00170320");
u32 func_00290940(...) asm("func_00290940");
void func_00290a60(...) asm("func_00290a60");
// Frees the member change data when loaded and clears load slot 5100.
/*TARGET 00284048*/
u32 ChgMember::Load() {
    if (func_00290940(*(u32*)(u32)&D_0035f2b0) != 0u) {
        func_00290a60(*(u32*)(u32)&D_0035f2b0);
    }
    return func_00170320(5100u);
}
}  // Tz

