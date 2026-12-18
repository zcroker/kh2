/*
 * System overview: the entry point of the camp (pause) menu (Tz::CampMenu).
 * What it does in the game: Tz::CampMenu::Init opens the menu on a given screen: it sets the pause
 *   sound, saves the draw priority, starts the menu base and cursor, and runs that screen's init.
 * Connections: all the camp menu pages (Tz::Cm*), the menu sound code and the 2D library.
 */
// Linked unit 0x00252fe8-0x002530c8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/smenu_cana.hpp"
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
#include "../tozawa/campmenu.hpp"
#include "../tozawa/cmenu_data.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"

// 00252fe8 (was src/anon/batch_owner1023_nsi.cpp)
namespace n00252fe8 {
void Tz__MenuCommon__SetOneInter() asm("Tz__MenuCommon__SetOneInter");
s32 func_002888c8() asm("func_002888c8");
s32 campmenu_get_pause_sound_mode(s32) asm("campmenu_get_pause_sound_mode");
void Tz__MenuSound__SetPause(s32) asm("Tz__MenuSound__SetPause");
s32 func_0028cbf8() asm("func_0028cbf8");
s16 func_0028d0c8(s32) asm("func_0028d0c8");
void Tz__MenuBase__Init(s32, s32, s32) asm("Tz__MenuBase__Init");
s32 func_00103570() asm("func_00103570");
void Tz__MenuCursor__Init(s32, s32) asm("Tz__MenuCursor__Init");
void Tz__CampMenu__InitPriority() asm("Tz__CampMenu__InitPriority");
void Tz__MenuSound__SetCommonSE(s32) asm("Tz__MenuSound__SetCommonSE");
struct W1595Fns { void (*f0)(); void (*f4)(); };
W1595Fns* campmenu_find_entry(s32) asm("campmenu_find_entry");
extern volatile s32 D_0035f3d4v asm("tz_menu_priority");
struct W1595Pair { s16 a, b; };
extern W1595Pair campmenu_saved_priority asm("campmenu_saved_priority");
// Opens the camp (pause) menu with screen `id`: sets the pause sound, saves the
// priority, starts the menu base and cursor and runs the screen's init.
/*TARGET 00252fe8*/
void Tz__CampMenu__Init(s32 id) asm("Tz__CampMenu__Init");
void Tz__CampMenu__Init(s32 id) {
    Tz__MenuCommon__SetOneInter();
    s32 k = id;
    if (id == 10) k = func_002888c8();
    if (k != 9 && k != 15 && k != 8) Tz__MenuSound__SetPause(campmenu_get_pause_sound_mode(k));
    campmenu_saved_priority.a = D_0035f3d4v;
    campmenu_saved_priority.b = !func_0028cbf8() ? -1 : func_0028d0c8(0);
    Tz__MenuBase__Init(id, 4, 0);
    Tz__MenuCursor__Init(func_00103570(), 3);
    Tz__CampMenu__InitPriority();
    Tz__MenuSound__SetCommonSE(1);
    campmenu_find_entry(id)->f4();
}
}  // namespace n00252fe8

