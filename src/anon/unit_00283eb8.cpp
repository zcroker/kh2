/*
 * System overview: a helper of the camp menu tutorial screen.
 * What it does in the game: cmtutorial_make_gra_name formats the picture file name of a tutorial
 *   page from cm_tutorial_table, picking the language column (or a default when the entry has no
 *   version for that language).
 * Globals: cm_tutorial_table.
 * Connections: Tz::CmTutorial::Setup (unit_00283f50.cpp) loads the file.
 */
// Linked unit 0x00283eb8-0x00283f50 (one namespace per old matched source; class methods in their own namespace).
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

// 00283eb8 (was src/anon/batch_w3827_nsi.cpp)
namespace n00283eb8 {
struct E1 { u32 p; u8 b[3]; u8 f; };
extern E1 cm_tutorial_table[] asm("cm_tutorial_table");
extern s8 cm_tutorial_lang_chars[] asm("cm_tutorial_lang_chars");
extern char str_bar_lang_fmt[] asm("str_bar_lang_fmt");
u32 func_00283a58(void) asm("func_00283a58");
void sprintf(char*, const char*, ...) asm("sprintf");
// Picks the language column: the callee's answer, or 2 when the entry has no usable flag for it.
static inline s32 gra_lang(u8 f) {
    s32 v = func_00283a58();
    if (f & 0xfb) {
        if (v != 1 || (f & 2)) return v;
    }
    return 2;
}
/*TARGET 00283eb8*/
// Formats entry a1 of the cm_tutorial_table table into a0.
void cmtutorial_make_gra_name(char* a0, s32 a1) asm("cmtutorial_make_gra_name");
// Formats entry a1 of the cm_tutorial_table table into a0.
void cmtutorial_make_gra_name(char* a0, s32 a1) {
    s32 v = gra_lang(cm_tutorial_table[a1].f);
    sprintf(a0, str_bar_lang_fmt, cm_tutorial_table[a1].p, cm_tutorial_lang_chars[v]);
}
}  // namespace n00283eb8
