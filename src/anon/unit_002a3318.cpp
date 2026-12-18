/*
 * System overview: the list refresh of the Jiminy's Journal treasures page.
 * What it does in the game: Tz::JmTreasure::UpdateList sets the scroll bar, builds the name text of
 *   each entry (or "???" when not found yet) and updates the pictures and help text.
 * Globals: jm_treasure_list, jm_treasure_work, jiminy_scroll_bar. Connections: the rest of the page
 *   in unit_002a3648.cpp.
 */
// Linked unit 0x002a3318-0x002a3648 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include <stdarg.h>
#include "../tozawa/jm_diagram.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/jm_treasure.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"

// 002a3318 (was src/anon/batch_w2420_nsa.cpp)
namespace n002a3318 {
struct Ent2a3 { u8 b0; u8 n; u8 b2; u8 b3; u8 pad[4]; };
struct G2a3 { u8 pad[0x1000]; Ent2a3 ent[15]; u8 pad2[0x1084 - 0x1078]; s32 lim; };
extern G2a3* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
extern u32 D_00374ba0 asm("D_00374ba0");
extern u32 D_00374ba4 asm("D_00374ba4");
extern s32 D_00374b9c asm("D_00374b9c");
extern s32 D_00374b98 asm("D_00374b98");
u8* func_002766d0(void) asm("func_002766d0");
void Tz__ScrollBar__SetPos(s32, s32) asm("Tz__ScrollBar__SetPos");
void memset(void*, s32, s32) asm("memset");
void func_00138c10(void*, s32) asm("func_00138c10");
u32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
s32 func_002954e0(s32) asm("func_002954e0");
void* YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
void* Tz__MenuUtil__MakeQuestionStr(u32, void*, s32) asm("Tz__MenuUtil__MakeQuestionStr");
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
void Tz__JmTreasure__UpdateGraList(void) asm("Tz__JmTreasure__UpdateGraList");
void Tz__JmTreasure__UpdateItemMess(void) asm("Tz__JmTreasure__UpdateItemMess");
// Refreshes the Journal Treasures list: sets the scroll bar, builds the name text of
// each entry (or "???" when not found yet) and updates the pictures and the help text.
/*TARGET 002a3318*/
void Tz__JmTreasure__UpdateList(void) asm("Tz__JmTreasure__UpdateList");
void Tz__JmTreasure__UpdateList(void) {
    s32 i, k, sum;
    u32 t;
    u8* o;
    u8* base = func_002766d0();
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, jm_treasure_work->lim);
    memset(jm_treasure_list + 0x982c, 0, 32);
    for (i = 0; i < 9; i++) {
        o = jm_treasure_list + i * 0x1b4 + 0x7974;
        func_00138c10(o, 2);
        ((DkSpriteMessage*)o)->text = 0;
        o = jm_treasure_list + i * 0x1b4 + 0x88c8;
        func_00138c10(o, 2);
        ((DkSpriteMessage*)o)->text = 0;
        func_00138c10(base + 0xa998 + i * 0x198, 2);
    }
    memset(base + 0x110a0, 0, 640);
    sum = 0;
    {
        for (i = 0; i < 15; i++) {
            if (jm_treasure_work->ent[i].n) {
                if (sum >= jm_treasure_work->lim) break;
                sum += jm_treasure_work->ent[i].n;
            }
        }
        k = i;
    }
    for (i = 0; i < 9 && k < 15; i++) {
        if (i + jm_treasure_work->lim != sum) continue;
        o = jm_treasure_list + i * 0x1b4 + 0x7974;
        func_00138c10(o, 72);
        t = Tz__JmWorldSel__GetId2WorldName(k, 1);
        if (func_002954e0(k)) *(void**)(o + 0x198) = YS__MESSAGE__Get(t);
        else *(void**)(o + 0x198) = Tz__MenuUtil__MakeQuestionStr(t, base + i * 64 + 0x110a0, 64);
        if (!jm_treasure_work->ent[k].b0) {
            t = (u32)(jm_treasure_list + i * 0x1b4 + 0x88c8);
            *(void**)((u8*)t + 0x198) = YS__MESSAGE__Get(menu_mode_is_7_or_26() ? D_00374ba0 : D_00374ba4);
        }
        if (func_002954e0(k)) {
            if (jm_treasure_work->ent[k].b2) {
                if (jm_treasure_work->ent[k].b3) t = D_00374b9c;
                else t = D_00374b98;
                func_00138c10(base + i * 0x198 + 0xa998, t);
            }
        }
        sum += jm_treasure_work->ent[k].n;
        {
            s32 j;
            for (j = k + 1; j < 15; j++) {
                if (jm_treasure_work->ent[j].n) break;
            }
            k = j;
        }
    }
    Tz__JmTreasure__UpdateGraList();
    Tz__JmTreasure__UpdateItemMess();
}
}  // namespace n002a3318

