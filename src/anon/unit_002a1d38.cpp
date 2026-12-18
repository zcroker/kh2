/*
 * System overview: Jiminy's Journal treasure page (Tz::JmTreasure).
 * What it does in the game: builds the lists of treasures, puzzle pieces and navigation entries
 * found per world, marks new entries, shows piece info and help text, and moves the cursor.
 * Main functions: Tz::JmTreasure (Init, Setup, Control, Exit, GetTreasureList, GetPieceList,
 * GetNaviList, SetupPieceInfo, CtrlPieceInfo, AdjustCurPos), Tz::JmDiagram::UpdateGra.
 * Connections: Tz::JmNewInfo (new/seen marks), Tz::Jiminy::AreaWorld2JmWorld, Tz::JmPuzzle.
 */
// Linked unit 0x002a1d38-0x002a3318 (one namespace per old matched source; class methods in their own namespace).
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

// 002a1d38 (was src/anon/batch_w3736.cpp)
namespace n002a1d38 {
void dk__Sprite__create(void*, s32, s32, void*, s32, s32) asm("dk__Sprite__create");
void func_00139620(void*) asm("func_00139620");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void YI__IMAGE__Init(void*, s32) asm("YI__IMAGE__Init");
s32 func_0023c4b8(s32, s32) asm("func_0023c4b8");
s32 func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023f988(s32, s32) asm("func_0023f988");
u8* func_002766d0(void) asm("func_002766d0");
void func_0028dcc0(void*, void*) asm("func_0028dcc0");
s8* jmdiagram_info3_entry(u16) asm("jmdiagram_info3_entry");
struct S2a1d38 { s16 a, b, c; };
struct T2a1d38 { s8 n; s8 p1; s8 kind; u8 pad[0x4d]; struct { u16 id; u8 p[6]; } e[1]; };
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern T2a1d38* jm_diagram_work asm("jm_diagram_work");
struct G1 { s32 dc; u8 e0; };
extern G1 jm_diagram_layfile asm("jm_diagram_layfile");
extern u8 jm_diagram_file_requested asm("jm_diagram_file_requested");
extern S2a1d38 D_00374b60[] asm("D_00374b60");
/*TARGET 002a1d38*/
void Tz__JmDiagram__UpdateGra(void) asm("Tz__JmDiagram__UpdateGra");
// Per-entry setup loop: plain for loop with indexed p/q (loop strength reduction builds the pointers).
void Tz__JmDiagram__UpdateGra(void) {
    u8* w = func_002766d0();
    if (jm_diagram_file_requested == 0) return;
    if (dk_obj2d_is_registered(w + 0x4398)) return;
    s32 k = tz_menu_priority + 3;
    s32 m = func_0023c4b8(func_0023f1b0(jiminy_layout), 0);
    s32 idx = jm_diagram_work->kind == 0x10;
    for (s32 i = 0; i < jm_diagram_work->n; i++) {
        u8* p = w + i * 0x198;
        u8* q = w + 0xdca0 + i * 0x1a0;
        u8* o = p + 0x4398;
        YI__IMAGE__Init(q, func_0023f988(jm_diagram_layfile.dc, jmdiagram_info3_entry(jm_diagram_work->e[i].id)[1]));
        bool on = 1; *(bool*)(q + 400) = on;
        dk__Sprite__create(o, k, m, q, D_00374b60[idx].a, 0);
        ((DkSprite*)(p + 0x4398))->sq_num = D_00374b60[idx].c;
        func_00139620(o);
        ((DkSprite*)(p + 0x4398))->field_195 = 1;
        ((DkSprite*)(p + 0x4398))->seq.flags.w |= 8;
        func_0028dcc0(o, p + 0x1098);
    }
}
}  // namespace n002a1d38

// 002a1ec8 (was src/anon/batch_w48.cpp)
namespace n002a1ec8 {
void func_0028dac8(void*, s32) asm("func_0028dac8");
struct T2a1 { s16 a; s16 b; s16 c; };
extern T2a1 D_00374b60[2] asm("D_00374b60");
extern s8* jm_diagram_work asm("jm_diagram_work");
void* func_002766d0(void) asm("func_002766d0");
// Journal diagram: fades out all 32 list rows.
/*TARGET 002a1ec8*/
void jmdiagram_fade_out_list(void) asm("jmdiagram_fade_out_list");
void jmdiagram_fade_out_list(void) {
    u8* p = (u8*)func_002766d0() + 17304;
    s32 idx = jm_diagram_work[2] == 16;
    T2a1* t = &D_00374b60[idx];
    for (s32 i = 31; i >= 0; i--) {
        func_0028dac8(p, t->b);
        p += 408;
    }
}
}  // namespace n002a1ec8

// 002a1f40 (was src/anon/batch_w20.cpp)
namespace n002a1f40 {
u32 func_00287bc0(void) asm("func_00287bc0");
void func_00276c50(u32, u32) asm("func_00276c50");
extern u32 jm_diagram_help_msg_mode6 asm("jm_diagram_help_msg_mode6");
extern u32 jm_diagram_help_msg_default asm("jm_diagram_help_msg_default");
/*TARGET 002a1f40*/
// 0x00288be8: definition moved into src/anon/unit_00288b00.cpp

void jmdiagram_draw_help_mess(void) asm("jmdiagram_draw_help_mess");
// 0x00288be8: definition moved into src/anon/unit_00288b00.cpp

void jmdiagram_draw_help_mess(void) {
    u32 a;
    if (func_00287bc0() == 6) a = jm_diagram_help_msg_mode6; else a = jm_diagram_help_msg_default;
    func_00276c50(a, 0);
}
}  // namespace n002a1f40

// 002a1f80 (gap: empty query)
namespace g002a1f80 {
s32 func_002a1f80(void) asm("func_002a1f80");
s32 func_002a1f80(void) { return 0; }
}  // namespace g002a1f80

// 002a1f88 (was src/anon/batch_w1585_g.cpp)
// shared by the functions below (was copied into each namespace)
struct E8;
struct Big;
struct Lay;
struct BigV;
struct Pad2a23a0;
struct Ent8;
struct EntTbl;
struct E8 { u32 a, b; };
struct Big { u8 pad[0x108c]; E8 e[10]; };
struct Lay { u8 pad[40]; void* img; };
struct BigV { u8 pad[0x1080]; s32 v; };
struct Pad2a23a0 { u64 a; u64 b; u64 c; u64 d; };
struct Ent8 { u8 f0, f1, f2, f3; u16 f4, f6; };
struct EntTbl { Ent8 list[512]; Ent8 sub[15]; s32 count; s32 active; };

namespace n002a1f88 {
void* tz_lsys(void) asm("_ZN2Tz17LoadDataGetSystemEv");
void* menu_alloc(void) asm("_ZN4MENU15GetObjAllocatorEv");
void* tz_alloc(u32, void*) asm("_ZN2Tz13LoadDataAllocEjj");
void func_003241a0(void*) asm("func_003241a0");
/* 002a1f88 */
extern Big* jm_treasure_work asm("jm_treasure_work");
extern void* jm_treasure_list asm("jm_treasure_list");
// Journal treasure screen setup: allocates and clears its work and treasure list.
/*TARGET 002a1f88*/
void Tz__JmTreasure__Init(void) asm("Tz__JmTreasure__Init");
void Tz__JmTreasure__Init(void) {
    Big* p = (Big*)tz_alloc(0x10dc, tz_lsys());
    E8* e = p->e;
    s32 n = 9;
    do { e->a = 0; e->b = 0; n--; e++; } while (n != -1);
    jm_treasure_work = p;
    void* q = tz_alloc(0x984c, menu_alloc());
    func_003241a0(q);
    jm_treasure_list = q;
}
}  // namespace n002a1f88

// 002a2010 (was src/anon/batch_w1599.cpp)
namespace n002a2010 {
struct El {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~El();
    u8 pad[432];
};
struct Ab {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~Ab();
    u8 pad[0x194];
};
extern void* jm_treasure_work asm("jm_treasure_work");
extern u8* jm_treasure_list asm("jm_treasure_list");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
void func_00106420(void*) asm("func_00106420");
void dk__Sprite__dtor_2(void*) asm("dk__Sprite__dtor_2");
void func_00239870(void*) asm("func_00239870");
// Leaves the Journal Treasures page: destroys its sprites and 2D objects.
/*TARGET 002a2010*/
void Tz__JmTreasure__Exit(void) asm("Tz__JmTreasure__Exit");
void Tz__JmTreasure__Exit(void) {
    if (jm_treasure_work) { func_00106420(jm_treasure_work); jm_treasure_work = 0; }
    u8* q = jm_treasure_list;
    if (q) {
        if (q + 0x88c8) {
            El* e = (El*)(q + 0x981c);
            El* end = (El*)(q + 0x88c8);
        t1:
            if (end == e) goto o1;
            e--;
            e->~El();
            goto t1;
        o1:;
        }
        if (q + 0x7974) {
            El* e = (El*)(q + 0x88c8);
            El* end = (El*)(q + 0x7974);
        t2:
            if (end == e) goto o2;
            e--;
            e->~El();
            goto t2;
        o2:;
        }
        Ab* a = (Ab*)(q + 0x72c0);
        dk__Sprite__dtor_2(q + 0x77c0);
        dk__Sprite__dtor_2(q + 0x760c);
        dk__Sprite__dtor_2(q + 0x7458);
        *(u8**)(q + 0x72c0) = dk_sprite_vtable;
        func_00239870(q + 0x72d8);
        *(u8**)(q + 0x72c0) = dk_obj2d_vtable;
        if (q) {
        t3:
            if ((Ab*)q == a) goto o3;
            a--;
            a->~Ab();
            goto t3;
        o3:;
        }
        func_00106420(q);
        jm_treasure_list = 0;
    }
}
}  // namespace n002a2010

// 002a2148 (was src/anon/misc_2.cpp)
namespace n002a2148 {
/*TARGET 002a2148*/
// 0x0029ee30: definition moved into src/anon/unit_0029d008.cpp

void Tz__JmTreasure__FadeOutAll(void* self) asm("_Z26Tz__JmTreasure__FadeOutAllPv");
// 0x0029ee30: definition moved into src/anon/unit_0029d008.cpp

void Tz__JmTreasure__FadeOutAll(void* self) {}
}  // namespace n002a2148

// 002a2150 (was src/tozawa/jm_treasure.cpp)
namespace Tz { // method 002a2150
u32 func_00287bc0_t(...) asm("func_00287bc0");
void Tz__JmTreasure__LeaveList(...) asm("Tz__JmTreasure__LeaveList");
void func_00274ac8(...) asm("_ZN2Tz6Jiminy13JmCommonLeaveEv");
// Leaves the Journal treasure list and closes its sprites when a treasure page is open.
/*TARGET 002a2150*/
void JmTreasure_LeaveAll(void) asm("_ZN2Tz10JmTreasure8LeaveAllEv");
void JmTreasure_LeaveAll(void) {
    u32 v0 = func_00287bc0_t();
    if (v0 == 7 || v0 == 26 || v0 == 9 || v0 == 34 || v0 == 8 || v0 == 33) {
        Tz__JmTreasure__LeaveList();
        func_00274ac8();
    }
}
}  // Tz

// 002a21b0 (was src/anon/batch_w1585_g.cpp)
namespace n002a21b0 {
/* 002a1f88 */
extern Big* jm_treasure_work asm("jm_treasure_work");
/* 002a21b0 */
u8* jm_parent(void) asm("_ZN2Tz6Jiminy9GetParentEv");
u8* jm_seqtbl(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
u8* jm_scrbar(void) asm("_ZN2Tz6Jiminy15GetScrBarSeqTblEv");
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
void Tz__JmTreasure__GetTreasureList(void) asm("Tz__JmTreasure__GetTreasureList");
void Tz__JmTreasure__GetNaviList(void) asm("Tz__JmTreasure__GetNaviList");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void obj_xyoff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
void Tz__JmTreasure__CreateList(void) asm("Tz__JmTreasure__CreateList");
void* lay_get(s32) asm("_ZN2Tz6Layout9getLayoutEv");
s32 yi_unit(void*, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
s32 yi_img(void*, s32) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__JmTreasure__AdjustCurPos(void) asm("Tz__JmTreasure__AdjustCurPos");
void Tz__JmTreasure__UpdateNewMark(void) asm("Tz__JmTreasure__UpdateNewMark");
void select_id_by_check(void) asm("select_id_by_check");
void sel_set(s32) asm("_ZN2Tz8Selector8SetStateEi");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
// Builds the Journal treasure page: gets the treasure and navigation lists, creates the
// selector history and cover and fills the selector.
/*TARGET 002a21b0*/
void Tz__JmTreasure__Setup(void) asm("Tz__JmTreasure__Setup");
void Tz__JmTreasure__Setup(void) {
    u8* par = jm_parent();
    u8* seq = jm_seqtbl();
    if (menu_mode_is_7_or_26()) Tz__JmTreasure__GetTreasureList();
    else Tz__JmTreasure__GetNaviList();
    if (!Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    s16 h[4];
    for (s32 i = 0; i < 4; i++) h[i] = 2;
    s32 n = tz_menu_priority;
    u8* seq2 = seq + 1224;
    Tz__Jiminy__CreateCover();
    n--;
    pz_cfo(seq, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 59, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    pz_cfo(seq2, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 69, -1, 0);
    obj_xyoff(seq2);
    mc_as(seq2, par);
    Tz__JmTreasure__CreateList();
    s32 u = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 im = yi_img(((Lay*)lay_get(jiminy_layout))->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, n, u, im, jm_scrbar(), ((BigV*)jm_treasure_work)->v, 9, seq2, 0);
    Tz__JmTreasure__AdjustCurPos();
    Tz__JmTreasure__UpdateNewMark();
    select_id_by_check();
    sel_set(0);
}
}  // namespace n002a21b0

// 002a23a0 (was src/anon/batch_w1607.cpp)
namespace n002a23a0 {
Pad2a23a0* func_00167f18(s32) asm("func_00167f18");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
s32 func_00276358(void) asm("func_00276358");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 state_is_150(void) asm("state_is_150");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287da0(void) asm("func_00287da0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_002925c0(void) asm("func_002925c0");
s32 func_00292630(void) asm("func_00292630");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
void Tz__JmTreasure__FadeOutAll(void) asm("Tz__JmTreasure__FadeOutAll");
void func_002a2150(void) asm("func_002a2150");
s32 Tz__JmTreasure__isExistList(void) asm("Tz__JmTreasure__isExistList");
void Tz__JmTreasure__CreateCursor(void) asm("Tz__JmTreasure__CreateCursor");
void jmtreasure_leave_cursor(void) asm("jmtreasure_leave_cursor");
void Tz__JmTreasure__MoveCurcor(Pad2a23a0*) asm("Tz__JmTreasure__MoveCurcor");
// Control loop of the Journal Treasures page: reads input, moves through the treasure
// list, switches world or page and returns to the parent on cancel.
/*TARGET 002a23a0*/
void Tz__JmTreasure__Control(void) asm("Tz__JmTreasure__Control");
void Tz__JmTreasure__Control(void) {
    Pad2a23a0* pad = func_00167f18(0);
    s32 st = func_00287cd0();
    s32 sub = func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || Tz__Jiminy__isExistSeqTbl() || Tz__JmTreasure__isExistList()) {
            if (pad->b & 0xc1fc) {
                menu_pad_mask_add(0);
                func_002a2150();
            }
        } else if (func_00292630() == 0) {
            func_002a2150();
            func_00287c30();
            sub = func_00287bc0();
            Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
            Tz__Jiminy__LoadData(sub);
            func_002925c0();
            if (sub == 13) {
                Tz__JmCollection__Setup();
                return;
            }
            if (sub == st) {
                Tz__JmReport__Setup();
            }
        }
    } else {
        if ((pad->b & 0xc1fc) && state_is_150() == 0) {
            Tz__Jiminy__SetParentSeqNum(0, 2);
        }
        if (st == 0 && state_is_150()) {
            Tz__JmTreasure__CreateCursor();
            func_00287cc0(1);
        }
        if (pad->d & 0xc0f0) {
            Tz__JmTreasure__MoveCurcor(pad);
        } else {
            u64 b = pad->b;
            if (b & 0x100) {
                func_00242618(5, 1);
                jmtreasure_leave_cursor();
                func_00287da0();
            } else if (b & 8) {
                s32 m;
                func_00242618(3, 1);
                Tz__SelHist__FadeOut(0);
                Tz__JmTreasure__FadeOutAll();
                Tz__Jiminy__FadeOutHelp();
                jmtreasure_leave_cursor();
                Tz__Jiminy__SetParentSeqNum(1, 1);
                if (sub == 26 || sub == 34) m = 13; else m = 2;
                func_00287c00(m);
                func_00287cc0(2);
            }
        }
        if (func_00288040()) {
            global_zero_4dwords();
        }
    }
}
}  // namespace n002a23a0

// 002a2600 (was src/anon/batch_w1585_g.cpp)
namespace n002a2600 {
/* 002a1f88 */
extern Big* jm_treasure_work asm("jm_treasure_work");
/* 002a21b0 */
u8* jm_parent(void) asm("_ZN2Tz6Jiminy9GetParentEv");
u8* jm_seqtbl(void) asm("_ZN2Tz6Jiminy9GetSeqTblEv");
u8* jm_scrbar(void) asm("_ZN2Tz6Jiminy15GetScrBarSeqTblEv");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
void pz_cfo(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void obj_xyoff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void mc_as(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
void Tz__JmTreasure__CreateList(void) asm("Tz__JmTreasure__CreateList");
void* lay_get(s32) asm("_ZN2Tz6Layout9getLayoutEv");
s32 yi_unit(void*, s32) asm("_ZN2YI6LAYOUT15GetSequenceUnitEi");
s32 yi_img(void*, s32) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
void Tz__ScrollBar__Create(s32, s32, s32, s32, u8*, s32, s32, u8*, s32) asm("Tz__ScrollBar__Create");
void Tz__JmTreasure__AdjustCurPos(void) asm("Tz__JmTreasure__AdjustCurPos");
void Tz__JmTreasure__UpdateNewMark(void) asm("Tz__JmTreasure__UpdateNewMark");
void select_id_by_check(void) asm("select_id_by_check");
void sel_set(s32) asm("_ZN2Tz8Selector8SetStateEi");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 jiminy_scroll_bar asm("jiminy_scroll_bar");
/* 002a2600 */
s32 mb_mode(void) asm("_ZN2Tz8MenuBase7GetModeEv");
void Tz__JmTreasure__GetPieceList(void) asm("Tz__JmTreasure__GetPieceList");
s32 halfword_table_374cb0(s32) asm("halfword_table_374cb0");
// Builds the puzzle piece list of the Journal treasure page: creates the selector
// history and cover, then adds each owned piece with its image and position.
/*TARGET 002a2600*/
void Tz__JmTreasure__SetupPieceInfo(void) asm("Tz__JmTreasure__SetupPieceInfo");
void Tz__JmTreasure__SetupPieceInfo(void) {
    s32 m = mb_mode();
    u8* par = jm_parent();
    u8* seq = jm_seqtbl();
    Tz__JmTreasure__GetPieceList();
    if (m == 8 && !Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    if (m == 33 && !Tz__SelHist__isExist(1)) Tz__SelHist__Create(1, halfword_table_374cb0(1), 0);
    s16 h[4];
    for (s32 i = 0; i < 4; i++) h[i] = 2;
    s32 n = tz_menu_priority;
    u8* seq2 = seq + 1224;
    Tz__Jiminy__CreateCover();
    n--;
    pz_cfo(seq, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 59, -1, 0);
    obj_xyoff(seq);
    mc_as(seq, par);
    pz_cfo(seq2, n, jiminy_item_seq, jiminy_item_image, jiminy_layout, 69, -1, 0);
    obj_xyoff(seq2);
    mc_as(seq2, par);
    Tz__JmTreasure__CreateList();
    s32 u = yi_unit(lay_get(jiminy_layout), jiminy_item_seq);
    s32 im = yi_img(((Lay*)lay_get(jiminy_layout))->img, jiminy_item_image);
    Tz__ScrollBar__Create(jiminy_scroll_bar, n, u, im, jm_scrbar(), ((BigV*)jm_treasure_work)->v, 9, seq2, 0);
    Tz__JmTreasure__AdjustCurPos();
    Tz__JmTreasure__UpdateNewMark();
    select_id_by_check();
    sel_set(0);
}
}  // namespace n002a2600

// 002a2818 (was src/anon/batch_w1607.cpp)
namespace n002a2818 {
Pad2a23a0* func_00167f18(s32) asm("func_00167f18");
void func_00242618(s32, s32) asm("func_00242618");
void Tz__Jiminy__LoadData(s32) asm("Tz__Jiminy__LoadData");
void Tz__Jiminy__SetParentSeqNum(s32, s32) asm("Tz__Jiminy__SetParentSeqNum");
s32 func_00276358(void) asm("func_00276358");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 state_is_150(void) asm("state_is_150");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_00287c00(s32) asm("func_00287c00");
void func_00287c30(void) asm("func_00287c30");
void func_00287cc0(s32) asm("func_00287cc0");
s32 func_00287cd0(void) asm("func_00287cd0");
void func_00287da0(void) asm("func_00287da0");
void menu_pad_mask_add(s32) asm("menu_pad_mask_add");
void global_zero_4dwords(void) asm("global_zero_4dwords");
s32 func_00288040(void) asm("func_00288040");
void Tz__SelHist__FadeOut(s32) asm("Tz__SelHist__FadeOut");
void func_002925c0(void) asm("func_002925c0");
s32 func_00292630(void) asm("func_00292630");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmTreasure__FadeOutAll(void) asm("Tz__JmTreasure__FadeOutAll");
void func_002a2150(void) asm("func_002a2150");
s32 Tz__JmTreasure__isExistList(void) asm("Tz__JmTreasure__isExistList");
void Tz__JmTreasure__CreateCursor(void) asm("Tz__JmTreasure__CreateCursor");
void jmtreasure_leave_cursor(void) asm("jmtreasure_leave_cursor");
void Tz__JmTreasure__MoveCurcor(Pad2a23a0*) asm("Tz__JmTreasure__MoveCurcor");
void Tz__JmPuzzle__SetupTop(void) asm("Tz__JmPuzzle__SetupTop");
// Per-frame control of the puzzle piece info on the Journal treasure page:
// waits for input and goes back to the treasure list.
/*TARGET 002a2818*/
void Tz__JmTreasure__CtrlPieceInfo(void) asm("Tz__JmTreasure__CtrlPieceInfo");
void Tz__JmTreasure__CtrlPieceInfo(void) {
    Pad2a23a0* pad = func_00167f18(0);
    s32 st = func_00287cd0();
    s32 sub = func_00287bc0();
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || Tz__Jiminy__isExistSeqTbl() || Tz__JmTreasure__isExistList()) {
            if (pad->b & 0xc1fc) {
                menu_pad_mask_add(0);
                func_002a2150();
            }
        } else if (func_00292630() == 0) {
            func_002a2150();
            func_00287c30();
            sub = func_00287bc0();
            Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
            Tz__Jiminy__LoadData(sub);
            func_002925c0();
            if (sub == 27) {
                Tz__JmPuzzle__SetupTop();
                return;
            }
            if (sub == st) {
                Tz__JmReport__Setup();
            }
        }
    } else {
        if ((pad->b & 0xc1fc) && state_is_150() == 0) {
            Tz__Jiminy__SetParentSeqNum(0, 2);
        }
        if (st == 0 && state_is_150()) {
            Tz__JmTreasure__CreateCursor();
            func_00287cc0(1);
        }
        if (pad->d & 0xc0f0) {
            Tz__JmTreasure__MoveCurcor(pad);
        } else {
            u64 b = pad->b;
            if (b & 0x100) {
                func_00242618(5, 1);
                jmtreasure_leave_cursor();
                func_00287da0();
            } else if (b & 8) {
                s32 m;
                func_00242618(3, 1);
                if (sub == 33) {
                    Tz__SelHist__FadeOut(1);
                    m = 27;
                } else {
                    Tz__SelHist__FadeOut(0);
                    m = 2;
                }
                func_00287c00(m);
                Tz__JmTreasure__FadeOutAll();
                Tz__Jiminy__FadeOutHelp();
                jmtreasure_leave_cursor();
                Tz__Jiminy__SetParentSeqNum(1, 1);
                func_00287cc0(2);
            }
        }
        if (func_00288040()) {
            global_zero_4dwords();
        }
    }
}
}  // namespace n002a2818

// 002a2a80 (was src/anon/batch_w1957_nsa.cpp)
namespace n002a2a80 {
struct ItemRec { u8 f0, f1; u16 id; u8 f4; u8 f5; u16 f6; u16 f8; };
union TblPtr { EntTbl* p; u32 w; u16 h; u8 b; };
extern TblPtr jm_treasure_work asm("jm_treasure_work");
u32 func_00276c18(void) asm("func_00276c18");
void memset(void*, s32, s32) asm("memset");
ItemRec* YS__TREASURE__TABLE__Each(ItemRec*) asm("YS__TREASURE__TABLE__Each");
s32 func_00181500(u16) asm("func_00181500");
s32 func_002a4390(ItemRec*) asm("func_002a4390");
u8 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
void Tz__JmTreasure__SortList(void) asm("Tz__JmTreasure__SortList");
s32 Tz__JmNewInfo__isTreasureNew(s32) asm("Tz__JmNewInfo__isTreasureNew");
s32 Tz__JmNewInfo__isTreasureHist(s32) asm("Tz__JmNewInfo__isTreasureHist");
// Builds the treasure chest list of the Journal Treasures page: walks the treasure
// table, keeps the opened ones, maps them to Journal worlds, sorts them and sets the new
// marks.
/*TARGET 002a2a80*/
void Tz__JmTreasure__GetTreasureList(void) asm("Tz__JmTreasure__GetTreasureList");
void Tz__JmTreasure__GetTreasureList(void) {
    ItemRec* it = 0;
    s32 idx = 0;
    s32 n = 0;
    s32 cnt = 0;
    s32 r;
    u32 all = func_00276c18();
    memset(jm_treasure_work.p, 0, 4316);
    for (;;) {
        it = YS__TREASURE__TABLE__Each(it);
        if (!it) break;
        if (it->f4 == 0 && it->f8 != 0 && it->f8 != 2048) {
            if (func_00181500(it->f8) || all) {
                r = func_002a4390(it);
                u8 v = Tz__Jiminy__AreaWorld2JmWorld(it->f5);
                jm_treasure_work.p->list[n].f0 = v;
                if (r) cnt++;
                jm_treasure_work.p->list[n].f4 = idx;
                jm_treasure_work.p->list[n].f6 = it->id;
                jm_treasure_work.p->list[n].f1 = r != 0;
                n++;
            }
        }
        idx++;
    }
    jm_treasure_work.p->count = n;
    jm_treasure_work.p->active = cnt;
    Tz__JmTreasure__SortList();
    for (s32 i = 0; i < 15; i++) {
        r = i * 8;
        Ent8* e = (Ent8*)(r + (u32)jm_treasure_work.p + 4096);
        if (e->f0 == 0) {
            e->f2 = 0;
            jm_treasure_work.p->sub[i].f3 = 0;
        } else {
            e->f2 = Tz__JmNewInfo__isTreasureNew(i) != 0;
            jm_treasure_work.p->sub[i].f3 = Tz__JmNewInfo__isTreasureHist(i) != 0;
        }
    }
}
}  // namespace n002a2a80

// 002a2c40 (was src/anon/batch_w110.cpp)
namespace n002a2c40 {
struct ItemRec { u8 f0, f1; u16 id; u8 pad4; u8 f5; };
struct ItemDef { u8 f0, f1, type; };
union TblPtr { EntTbl* p; u32 w; u16 h; u8 b; };
extern TblPtr jm_treasure_work asm("jm_treasure_work");
u32 func_00276c18(void) asm("func_00276c18");
void memset(void*, s32, s32) asm("memset");
ItemRec* YS__TREASURE__TABLE__Each(ItemRec*) asm("YS__TREASURE__TABLE__Each");
ItemDef* YS__ITEM_TABLE__Get(u16) asm("YS__ITEM_TABLE__Get");
// table24_find_by_id
s32 func_002a43b0(ItemRec*) asm("func_002a43b0");
u8 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
void Tz__JmTreasure__SortList(void) asm("Tz__JmTreasure__SortList");
s32 Tz__JmNewInfo__isNaviNew(s32) asm("Tz__JmNewInfo__isNaviNew");
s32 Tz__JmNewInfo__isNaviHist(s32) asm("Tz__JmNewInfo__isNaviHist");
/*TARGET 002a2c40*/
// Rebuilds the item list table (entries of type 22) and refreshes the 15 slot flags.
void Tz__JmTreasure__GetNaviList(void) asm("Tz__JmTreasure__GetNaviList");
// Rebuilds the item list table (entries of type 22) and refreshes the 15 slot flags.
void Tz__JmTreasure__GetNaviList(void) {
    ItemRec* it = 0;
    s32 idx = 0;
    s32 n = 0;
    s32 cnt = 0;
    u32 all = func_00276c18();
    memset(jm_treasure_work.p, 0, 4316);
    for (;;) {
        it = YS__TREASURE__TABLE__Each(it);
        if (!it) break;
        if (YS__ITEM_TABLE__Get(it->id)->type == 22) {  // table24_find_by_id
            s32 r = func_002a43b0(it);
            if (r || all) {
                u8 v = Tz__Jiminy__AreaWorld2JmWorld(it->f5);
                jm_treasure_work.p->list[n].f0 = v;
                if (r) cnt++;
                jm_treasure_work.p->list[n].f4 = idx;
                jm_treasure_work.p->list[n].f6 = it->id;
                jm_treasure_work.p->list[n].f1 = r != 0;
                n++;
            }
        }
        idx++;
    }
    jm_treasure_work.p->count = n;
    jm_treasure_work.p->active = cnt;
    Tz__JmTreasure__SortList();
    for (s32 i = 0; i < 15; i++) {
        Ent8* e = (Ent8*)(i * 8 + (u32)jm_treasure_work.p + 4096);
        if (e->f0 == 0) {
            e->f2 = 0;
            jm_treasure_work.p->sub[i].f3 = 0;
        } else {
            e->f2 = Tz__JmNewInfo__isNaviNew(i) != 0;
            jm_treasure_work.p->sub[i].f3 = Tz__JmNewInfo__isNaviHist(i) != 0;
        }
    }
}
}  // namespace n002a2c40

// 002a2de8 (was src/anon/batch_w1910.cpp)
namespace n002a2de8 {
struct Ent { u8 a; u8 b; u16 v; u8 c4; };
struct Bits {
    u32 w[2];
    s32 Test(u32 b) { return w[b >> 5] & (1 << (b & 31)); }
    void Set(u32 b) { u32* p = &w[b >> 5]; *p |= 1 << (b & 31); }
};
struct Rec { u8 id; s8 f; u8 c2; u8 c3; s16 n; u16 v; };
struct Tbl { Rec r[512]; Rec s[15]; s32 count; s32 cnt2; u8 pad[12]; Bits bits[10]; };
union TU { Tbl* p; s16 h; u8 c; };
extern TU jm_treasure_work asm("jm_treasure_work");
s32 func_00276c18(void) asm("func_00276c18");
void memset(void*, s32, s32) asm("memset");
Ent* YS__JIGSAW__Each(Ent*) asm("YS__JIGSAW__Each");
s32 func_001d9d88(Ent*) asm("func_001d9d88");
s32 jmtreasure_is_jigsaw_get(Ent*) asm("jmtreasure_is_jigsaw_get");
u8 Tz__Jiminy__AreaWorld2JmWorld(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
void Tz__JmTreasure__SortList(void) asm("Tz__JmTreasure__SortList");
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32) asm("Tz__JmNewInfo__isPuzzleInfoNew");
s32 Tz__JmNewInfo__isPuzzleInfoHist(s32) asm("Tz__JmNewInfo__isPuzzleInfoHist");
// Builds the puzzle piece list of the Journal Treasures page: walks the jigsaw table,
// keeps the pieces found, maps them to Journal worlds, sorts them and sets the new
// marks.
/*TARGET 002a2de8*/
void Tz__JmTreasure__GetPieceList(void) asm("Tz__JmTreasure__GetPieceList");
void Tz__JmTreasure__GetPieceList(void) {
    Ent* e; s32 n; s32 cnt; s32 cnt2; s32 flag; s32 i;
    flag = func_00276c18();
    memset(jm_treasure_work.p, 0, 4316);
    e = 0;
    n = 0;
    cnt = 0;
    cnt2 = 0;
top:
    e = YS__JIGSAW__Each(e);
    if (!e) goto out;
    if (func_001d9d88(e) || flag) {
        if (!jm_treasure_work.p->bits[e->a].Test(e->b)) {
            s32 r = jmtreasure_is_jigsaw_get(e);
            u8 id = Tz__Jiminy__AreaWorld2JmWorld(e->c4);
            if (r) cnt2++;
            jm_treasure_work.p->r[cnt].id = id;
            jm_treasure_work.p->r[cnt].n = n;
            jm_treasure_work.p->r[cnt].v = e->v;
            jm_treasure_work.p->r[cnt].f = r != 0;
            cnt++;
            jm_treasure_work.p->bits[e->a].Set(e->b);
        }
    }
    n++;
    goto top;
out:
    jm_treasure_work.p->count = cnt;
    jm_treasure_work.p->cnt2 = cnt2;
    Tz__JmTreasure__SortList();
    for (i = 0; i < 15; i++) {
        if (!jm_treasure_work.p->r[i + 512].id) {
            jm_treasure_work.p->r[i + 512].c2 = 0;
            jm_treasure_work.p->r[i + 512].c3 = 0;
        } else {
            jm_treasure_work.p->r[i + 512].c2 = Tz__JmNewInfo__isPuzzleInfoNew(i) != 0;
            jm_treasure_work.p->r[i + 512].c3 = Tz__JmNewInfo__isPuzzleInfoHist(i) != 0;
        }
    }
}
}  // namespace n002a2de8

// 002a2ff8 (was src/anon/batch_wcx2.cpp)
namespace n002a2ff8 {
#define first(b) ((b)->fd)
// --------------------
// Sort the item list by kind, then by id within each kind; build per-kind groups and page counts.
struct Item2a2ff8 { u8 kind; u8 b1; u8 b2; u8 b3; u16 id; u16 x6; };
struct Grp2a2ff8 { u8 count; u8 pages; u16 pad; Item2a2ff8* first; };
struct Mgr2a2ff8 { Item2a2ff8 items[512]; Grp2a2ff8 grp[15]; s32 num; s32 x4220; s32 total; };
union MgrP2a2ff8 { Mgr2a2ff8* p; u32 u; u8 c; };
extern MgrP2a2ff8 jm_treasure_work asm("jm_treasure_work");
#define G2a2ff8 jm_treasure_work.p
s32 menu_mode_is_7_or_26(void) asm("menu_mode_is_7_or_26");
s32 Tz__JmTreasure__isNoneTreasureWorld(s32 i) asm("Tz__JmTreasure__isNoneTreasureWorld");
s32 func_002954e0(s32 i) asm("func_002954e0");
// Sorts the Journal treasure list by world, skipping worlds without treasures.
/*TARGET 002a2ff8*/
void Tz__JmTreasure__SortList(void) asm("Tz__JmTreasure__SortList");
void Tz__JmTreasure__SortList(void)
{
    s32 i, j, n;
    Item2a2ff8 t;

    for (i = 0; i < G2a2ff8->num; i++) {
        for (j = i + 1; j < G2a2ff8->num; j++) {
            if (G2a2ff8->items[i].kind > G2a2ff8->items[j].kind) {
                t = G2a2ff8->items[i];
                G2a2ff8->items[i] = G2a2ff8->items[j];
                G2a2ff8->items[j] = t;
            }
        }
    }
    for (i = 0; i < G2a2ff8->num; i++) {
        for (j = i + 1; j < G2a2ff8->num; j++) {
            if (G2a2ff8->items[i].kind != G2a2ff8->items[j].kind) break;
            if (G2a2ff8->items[i].id > G2a2ff8->items[j].id) {
                t = G2a2ff8->items[i];
                G2a2ff8->items[i] = G2a2ff8->items[j];
                G2a2ff8->items[j] = t;
            }
        }
    }
    for (i = 0; i < G2a2ff8->num; i += n) {
        u8 k = G2a2ff8->items[i].kind;
        G2a2ff8->grp[k].first = &G2a2ff8->items[i];
        n = 1;
        for (j = i + 1; j < G2a2ff8->num; j++) {
            if (G2a2ff8->items[i].kind != G2a2ff8->items[j].kind) break;
            n++;
        }
        G2a2ff8->grp[k].count = n;
        G2a2ff8->grp[k].pages = n / 8;
        if (n % 8) G2a2ff8->grp[k].pages++;
    }
    for (i = 0; i < 15; i++) {
        if (menu_mode_is_7_or_26() && Tz__JmTreasure__isNoneTreasureWorld(i)) continue;
        if (G2a2ff8->grp[i].pages == 0) {
            if (func_002954e0(i)) G2a2ff8->grp[i].pages = 1;
        }
        G2a2ff8->total += G2a2ff8->grp[i].pages;
    }
}
}  // namespace n002a2ff8
#undef first
#undef G2a2ff8

