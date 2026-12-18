/*
 * System overview: the treasure list of Jiminy's Journal (Tz::JmTreasure).
 * What it does in the game: redraws the grid of treasure cells around the selected item, sets the
 *   name and text of the selected treasure, shows the help message for the menu mode and sets the
 *   "new" mark of the current world's entry.
 * Main functions: Tz::JmTreasure::UpdateGraList, UpdateItemMess, UpdateNewMark, select_id_by_check.
 * Globals: jm_treasure_work, jm_treasure_list.
 * Connections: Tz::JmNewInfo, Tz::MenuUtil, YS::ITEM_TABLE and YS::MESSAGE.
 */
// Linked unit 0x002a3648-0x002a3ba8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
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

// 002a3648 (was src/anon/batch_w3811_mam.cpp)
namespace n002a3648 {
struct It2a3 { u8 a; u8 on; u8 p[6]; };
struct Grp2a3 { u8 n; u8 cnt; u8 p[2]; It2a3* items; };
struct Big2a3 { u8 p0[0x1000]; Grp2a3 g[16]; u8 p1080[4]; s32 sel; };
extern Big2a3* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
void func_00138c10(u8*, s32) asm("func_00138c10");
s32 menu_mode_is_8_or_33(void) asm("menu_mode_is_8_or_33");
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
/*TARGET 002a3648*/
// Redraws a 9-row list of 8 cells: clears every cell, finds the group holding the selected item,
// then draws the items from that group onwards, highlighted ones with a second style.
void Tz__JmTreasure__UpdateGraList(void) asm("Tz__JmTreasure__UpdateGraList");
// Redraws a 9-row list of 8 cells: clears every cell, finds the group holding the selected item,
// then draws the items from that group onwards, highlighted ones with a second style.
void Tz__JmTreasure__UpdateGraList(void)
{
    s32 i, j;
    s32 on, off;
    s32 pos, k, g;
    It2a3* items;
    u8* d;
    for (i = 0; i < 9; i++)
        for (j = 0; j < 8; j++) {
            d = (u8*)(i * 0xcc0 + j * 0x198 + (u32)jm_treasure_list);
            func_00138c10(d, 2);
        }
    if (menu_mode_is_8_or_33()) {
        off = 68;
        on = 67;
    } else if (menu_mode_is_7_or_26()) {
        off = 74;
        on = 73;
    } else {
        off = 62;
        on = 61;
    }
    pos = 0;
    k = 0;
    for (i = 0; i < 15; i++) {
        if (jm_treasure_work->g[i].cnt) {
            pos = 0;
            for (j = 0; j < jm_treasure_work->g[i].cnt; j++, k++) {
                if (jm_treasure_work->sel == k) break;
                if (j == jm_treasure_work->g[i].cnt - 1) pos += jm_treasure_work->g[i].n & 7;
                else pos += 8;
            }
            if (j < jm_treasure_work->g[i].cnt) break;
        }
    }
    g = i;
    items = jm_treasure_work->g[g].items;
    for (i = 0; i < 9 && g < 15; i++) {
        s32 n = jm_treasure_work->g[g].n;
        s32 cnt = 8;
        if (n < pos + 8) cnt = n - pos;
        for (j = 0; j < cnt; j++, pos++) {
            d = (u8*)(i * 0xcc0 + j * 0x198 + (u32)jm_treasure_list);
            func_00138c10(d, items[pos].on ? off : on);
        }
        if (pos >= jm_treasure_work->g[g].n) {
            for (j = g + 1; j < 15; j++)
                if (jm_treasure_work->g[j].cnt) break;
            g = j;
            pos = 0;
            items = jm_treasure_work->g[g].items;
        }
    }
}
}  // namespace n002a3648

// 002a3908 (gap: empty function)
namespace g002a3908 {
void func_002a3908(void) asm("func_002a3908");
void func_002a3908(void) {}
}  // namespace g002a3908

// 002a3910 (was src/anon/tiny_auto80_queue.cpp)
namespace n002a3910 {
u32 menu_mode_is_7_or_26(...) asm("menu_mode_is_7_or_26");
u32 func_00276c50(...) asm("func_00276c50");
u32 menu_mode_is_8_or_33() asm("menu_mode_is_8_or_33");
// Journal treasure page: shows help message 20346, 18676 or 18677 depending on the menu
// mode.
/*TARGET 002a3910*/
u32 select_id_by_check() asm("_Z18select_id_by_checkv");
u32 select_id_by_check() {
    u32 a0;
    u32 v0;

    if (menu_mode_is_8_or_33() != 0) {
        a0 = 20346;
        goto call;
    }

    v0 = menu_mode_is_7_or_26();
    a0 = 18676;
    if (v0 == 0) {
        a0 = 18677;
    }

call:
    return func_00276c50(a0, 0);
}
}  // namespace n002a3910

// 002a3950 (was src/anon/batch_w270.cpp)
namespace n002a3950 {
struct W270Le { u8 b0; u8 b1; u8 pad[4]; u16 h6; };
struct W270Ls { u8 flag; u8 pad[3]; W270Le* list; };
struct W270Lt { u8 pad[4096]; W270Ls ent[1]; };
struct W270It { u8 pad[8]; u16 h8; };
extern W270Lt* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
s32 Tz__JmTreasure__Cur2WorldId(s32) asm("Tz__JmTreasure__Cur2WorldId");
s32 jm_treasure_cursor_to_world_pos(s32) asm("jm_treasure_cursor_to_world_pos");
s32 menu_mode_is_8_or_33(void) asm("menu_mode_is_8_or_33");
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
W270It* YS__ITEM_TABLE__Get(u32) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
void Tz__MenuUtil__MakeQuestionStr(u32, u8*, s32) asm("Tz__MenuUtil__MakeQuestionStr");
void* W270_tail4(u32) asm("_Z16YS__MESSAGE__Getjjjj");
void W270_dup(void*, u8*) asm("_ZNK2YS7MESSAGE3dupEPc");
void W270_ctarget2(u8*, u32, s32) asm("_Z21YS__ITEM__MakeMessagejjjj");
void W270_wtarget(u8*, u32, u32) asm("_Z6memsetjjjj");
// Jiminy's Journal treasure page: sets the text of the selected treasure entry: its name
// (by menu mode: puzzle piece, map, or item) when found, or a "???" style placeholder
// when not.
/*TARGET 002a3950*/
void Tz__JmTreasure__UpdateItemMess(void) asm("Tz__JmTreasure__UpdateItemMess");
void Tz__JmTreasure__UpdateItemMess(void) {
    s32 a = Tz__JmTreasure__Cur2WorldId(-1);
    if (!jm_treasure_work->ent[a].flag) {
        W270_wtarget(jm_treasure_list + 0x982c, 0, 32);
        return;
    }
    s32 b = jm_treasure_cursor_to_world_pos(-1);
    W270Le* e = (W270Le*)((u32)(b * 8) + (u32)jm_treasure_work->ent[a].list);
    u32 id = e->h6;
    if (e->b1) {
        if (menu_mode_is_8_or_33()) {
            W270_dup(W270_tail4(id), jm_treasure_list + 0x982c);
        } else if (menu_mode_is_7_or_26()) {
            W270_ctarget2(jm_treasure_list + 0x982c, id, -1);
        } else {
            W270_dup(W270_tail4(YS__ITEM_TABLE__Get(id)->h8), jm_treasure_list + 0x982c);  // table24_find_by_id
        }
    } else {
        if (menu_mode_is_8_or_33()) Tz__MenuUtil__MakeQuestionStr(id, jm_treasure_list + 0x982c, 64);
        else Tz__MenuUtil__MakeQuestionStr(YS__ITEM_TABLE__Get(id)->h8, jm_treasure_list + 0x982c, 64);
    }
}
}  // namespace n002a3950

// 002a3aa8 (was src/anon/batch_w78.cpp)
namespace n002a3aa8 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
s32 Tz__JmTreasure__Cur2WorldId(s32) asm("Tz__JmTreasure__Cur2WorldId");
s32 menu_mode_is_8_or_33(void) asm("menu_mode_is_8_or_33");
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
void Tz__JmNewInfo__SetPuzzleInfoFlg(s32) asm("Tz__JmNewInfo__SetPuzzleInfoFlg");
void Tz__JmNewInfo__SetTreasureFlg(s32) asm("Tz__JmNewInfo__SetTreasureFlg");
void Tz__JmNewInfo__SetNaviFlg(s32) asm("Tz__JmNewInfo__SetNaviFlg");
void Tz__JmTreasure__UpdateList(void) asm("Tz__JmTreasure__UpdateList");
extern u8* jm_treasure_work asm("jm_treasure_work");
struct W78Slot8 { u8 a, b, on, done; u8 pad[4]; };
// Jiminy's Journal treasure page: if the current world's entry is on but not yet marked,
// sets its "new" flag (puzzle, treasure or navi flag, by menu mode) and marks it done,
// then rebuilds the list.
/*TARGET 002a3aa8*/
void Tz__JmTreasure__UpdateNewMark(void) asm("Tz__JmTreasure__UpdateNewMark");
void Tz__JmTreasure__UpdateNewMark(void) {
    s32 id = Tz__JmTreasure__Cur2WorldId(-1);
    if (menu_mode_is_8_or_33()) {
        W78Slot8* e = (W78Slot8*)(id * 8 + (u32)jm_treasure_work + 4096);
        if (e->on && !e->done) {
            Tz__JmNewInfo__SetPuzzleInfoFlg(id);
            ((W78Slot8*)(id * 8 + (u32)jm_treasure_work + 4096))->done = 1;
        }
    } else if (menu_mode_is_7_or_26()) {
        W78Slot8* e = (W78Slot8*)(id * 8 + (u32)jm_treasure_work + 4096);
        if (e->on && !e->done) {
            Tz__JmNewInfo__SetTreasureFlg(id);
            ((W78Slot8*)(id * 8 + (u32)jm_treasure_work + 4096))->done = 1;
        }
    } else {
        W78Slot8* e = (W78Slot8*)(id * 8 + (u32)jm_treasure_work + 4096);
        if (e->on && !e->done) {
            Tz__JmNewInfo__SetNaviFlg(id);
            ((W78Slot8*)(id * 8 + (u32)jm_treasure_work + 4096))->done = 1;
        }
    }
    Tz__JmTreasure__UpdateList();
}
}  // namespace n002a3aa8

