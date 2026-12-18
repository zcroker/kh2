/*
 * System overview: closing of the simple status window (Tz::SimpleStat).
 * What it does in the game: Leave starts the window's fade-out animation unless it is already
 *   playing; another function hides it at once (the main sprite and every name, gauge and number
 *   sprite of the 4 party slots).
 * Globals: simple_stat_sprite, simple_stat_work. Connections: unit_0027e920.cpp.
 */
// Linked unit 0x0027e6e0-0x0027e920 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include "simple_stat_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/cmenu_ability.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_tutorial.hpp"
#include "../tozawa/cmenu_selector.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/obj2d.hpp"
#include "../tozawa/cmenu_config.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/simple_stat.hpp"

// 0027e6e0 (was src/tozawa/simple_stat.cpp)
namespace Tz { // method 0027e6e0
extern u32 simple_stat_sprite asm("simple_stat_sprite");
extern s8 simple_stat_index asm("simple_stat_index");
extern u8 simple_stat_table asm("simple_stat_table");
u32 dk_obj2d_is_registered(...) asm("dk_obj2d_is_registered");
u32 func_0028dac8(...) asm("func_0028dac8");
// Fades out the simple status window by starting its fade animation from the table
// entry, unless it is already playing.
/*TARGET 0027e6e0*/
void SimpleStat_FadeOut() asm("_Z13func_0027e6e0v");
void SimpleStat_FadeOut() {
    if (dk_obj2d_is_registered(simple_stat_sprite) == 0) {
        return;
    }
    s32 i = (s32)simple_stat_index;
    SimpleStatEnt* ptab = (SimpleStatEnt*)((u32)&simple_stat_table + i * 6);
    s16 target = ptab->fade_out_seq;
    if (dk_obj2d_is_registered(simple_stat_sprite) == 0) {
        return;
    }
    u32 p = simple_stat_sprite;
    if ((u32)((DkSprite*)p)->anim == (u32)(s32)target) {
        return;
    }
    func_0028dac8(p, (s32)target);
}
}  // Tz

// 0027e770 (was src/anon/batch_w114.cpp)
namespace n0027e770 {
// ---- 0027e770
typedef void (*VFn10)(u8*);
extern u8* simple_stat_sprite asm("simple_stat_sprite");
extern u8* simple_stat_work asm("simple_stat_work");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
void func_00139510(u8*) asm("func_00139510");
static inline void vstop(u8* o) { (*(VFn10*)((*(u8**)o) + 20))(o); }
void Tz__SimpleStat__Leave(void) asm("Tz__SimpleStat__Leave");
// Hides the simple status window: stops the main sprite and, for each of the 4 party
// slots, every registered name, gauge and number sprite.
/*TARGET 0027e770*/
void Tz__SimpleStat__Leave(void) asm("Tz__SimpleStat__Leave");
void Tz__SimpleStat__Leave(void) {
    s32 g, j, off;
    if (dk_obj2d_is_registered(simple_stat_sprite)) vstop(simple_stat_sprite);
    for (g = 0; g < 4; g++) {
        if (dk_obj2d_is_registered(simple_stat_work + g * 5116)) func_00139510(simple_stat_work + g * 5116);
        if (dk_obj2d_is_registered(simple_stat_work + g * 5116 + 436)) func_00139510(simple_stat_work + g * 5116 + 436);
        for (j = 0, off = g * 5116; j < 2; j++, off += 408) {
            if (dk_obj2d_is_registered((u8*)(off + (u32)simple_stat_work + 844))) vstop((u8*)(off + (u32)simple_stat_work + 844));
            if (dk_obj2d_is_registered((u8*)(off + (u32)simple_stat_work + 1660))) vstop((u8*)(off + (u32)simple_stat_work + 1660));
        }
        for (j = 0, off = g * 5116; j < 3; j++, off += 436) {
            if (dk_obj2d_is_registered((u8*)(off + (u32)simple_stat_work + 2476))) vstop((u8*)(off + (u32)simple_stat_work + 2476));
            if (dk_obj2d_is_registered((u8*)(off + (u32)simple_stat_work + 3784))) vstop((u8*)(off + (u32)simple_stat_work + 3784));
        }
    }
}
}  // namespace n0027e770

