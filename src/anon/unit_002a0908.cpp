/*
 * System overview: Jiminy's Journal character diagram page (Tz::JmDiagram).
 * What it does in the game: loads the diagram files, creates the cursor, moves between the
 * characters on the diagram, shows each character's name and new/seen info.
 * Main functions: Tz::JmDiagram (Setup, CreateCursor, CreateActive, MoveCursor, CtrlSel,
 * CalcSelIdx, GetCharaIdx, SetCharaName, GetNewInfo, LeaveAll), LayFile_free.
 * Connections: Tz::Jiminy main frame; old sources tozawa/jm_diagram.cpp and layfile.cpp.
 */
// Linked unit 0x002a0908-0x002a1d38 (one namespace per old matched source; class methods in their own namespace).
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
#include "./unit_002a0908_structs.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/jm_treasure.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"

// 002a0908 (was src/anon/batch_w3733_nsa.cpp)
namespace n002a0908 {
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void func_001395f8(u8*) asm("func_001395f8");
void func_00139620(u8*) asm("func_00139620");
u8* func_00276348(void) asm("func_00276348");
u8* func_002766d0(void) asm("func_002766d0");
void Tz__Jiminy__CreateCover(void) asm("Tz__Jiminy__CreateCover");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_0028d980(u8*, s32, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d980");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void Tz__SelHist__Create(s32, s32, s32) asm("Tz__SelHist__Create");
s32 Tz__SelHist__isExist(s32) asm("Tz__SelHist__isExist");
void Tz__JmDiagram__SetCharaName(void) asm("Tz__JmDiagram__SetCharaName");
void Tz__JmDiagram__GetCharaIdx(s32, s32) asm("Tz__JmDiagram__GetCharaIdx");
u8* jmdiagram_info3_entry(u16) asm("jmdiagram_info3_entry");
void func_002a1cd8(void) asm("func_002a1cd8");
void jmdiagram_draw_help_mess(void) asm("jmdiagram_draw_help_mess");
s32 Tz__JmNewInfo__isCharaNew(u16) asm("Tz__JmNewInfo__isCharaNew");
s32 Tz__JmNewInfo__isCharaHist(u16) asm("Tz__JmNewInfo__isCharaHist");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_layout asm("jiminy_layout");
extern s32 tz_menu_priority asm("tz_menu_priority");
union U5d4 { u8* p; s16 h; u8 c; };
union U5d8 { u8* p; s32 i; };
extern U5d4 jm_diagram_work asm("jm_diagram_work");
extern U5d8 jm_diagram_layout asm("jm_diagram_layout");
extern s32 D_00374b4c asm("D_00374b4c");
extern s32 D_00374b50 asm("D_00374b50");
extern s32 D_00374b54 asm("D_00374b54");
extern s32 D_00374b58 asm("D_00374b58");
extern s16 D_00374b70[] asm("D_00374b70");
typedef JmDiagramItem It8;
typedef JmDiagramWork Sel5d4;
/*TARGET 002a0908*/
// Builds the selection menu items.
void Tz__JmDiagram__Setup(s32 sel) asm("Tz__JmDiagram__Setup");
// Builds the selection menu items.
void Tz__JmDiagram__Setup(s32 sel)
{
    u8* w = func_00276348();
    u8* base = func_002766d0();
    Tz__JmDiagram__GetCharaIdx(func_00287bc0() != 6, -1);
    func_002a1cd8();
    if (!Tz__SelHist__isExist(0)) Tz__SelHist__Create(0, -1, 0);
    s32 z = tz_menu_priority;
    s32 zm = z - 1;
    jm_diagram_work.p[1] = sel;
    if (sel < 0) {
        ((JmDiagramWork*)jm_diagram_work.p)->field_44 = 0;
        ((JmDiagramWork*)jm_diagram_work.p)->field_46 = 0;
    }
    Tz__Jiminy__CreateCover();
    func_0028d8c0(base, zm, jiminy_item_seq, jiminy_item_image, jiminy_layout, 83, -1, 0);
    s32 i = 0;
    func_00139620(base);
    func_0028dcc0(base, w);
    func_0028d8c0(jm_diagram_layout.p, z, jiminy_item_seq, jiminy_item_image, jiminy_layout, 84, -1, 0);
    ((JmDiagramWork*)jm_diagram_work.p)->field_48 = -999;
    ((JmDiagramWork*)jm_diagram_work.p)->field_4c = -999;
    ((JmDiagramWork*)jm_diagram_work.p)->field_4a = -999;
    ((JmDiagramWork*)jm_diagram_work.p)->field_4e = -999;
    func_0028d980((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite, z, jiminy_item_seq, jiminy_item_image, jiminy_layout, 85, -1, -1, 0);
    func_0028dcc0((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite, w);
    func_00139620((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite);
    ((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite.field_1b0 = 2;
    ((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite.field_1ac = 3;
    ((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite.flags = 0x60000008;
    func_001395f8((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->name_sprite);
    s32 y = tz_menu_priority;
    zm = y + 2;
    s32 flag = ((s8*)jm_diagram_work.p)[2] == 16;
    if (i < ((s8*)jm_diagram_work.p)[0]) {
        s32 f6 = flag * 6;
        s32 z6 = y + 6;
        u8* q = base;
        s8* np; s32 nn;
        do {
            u8* o1 = q + 4248;
            u8* it = jmdiagram_info3_entry(((Sel5d4*)jm_diagram_work.p)->it[i].id);
            s32 c = D_00374b70[f6 + ((JmInfo3Entry*)it)->field_2];
            func_0028d8c0(o1, zm, jiminy_item_seq, jiminy_item_image, jiminy_layout, c, -1, 0);
            c = 2;
            func_0028dcc0(o1, base);
            func_00138c68(o1, ((Sel5d4*)jm_diagram_work.p)->it[i].x, ((Sel5d4*)jm_diagram_work.p)->it[i].y);
            u8* o2 = q + 0xa998;
            u16 id = ((Sel5d4*)jm_diagram_work.p)->it[i].id;
            if (Tz__JmNewInfo__isCharaNew(id)) {
                if (Tz__JmNewInfo__isCharaHist(id)) {
                    if (flag) c = D_00374b58; else c = D_00374b50;
                } else {
                    if (flag) c = D_00374b54; else c = D_00374b4c;
                }
            }
            q += 408;
            func_0028d8c0(o2, z6, jiminy_item_seq, jiminy_item_image, jiminy_layout, c, -1, 0);
            { s32 m = 408; m = i * m; i++; func_0028dcc0(o2, base + m + 4248); }
            { u8* s = o2 + 24; ((YiSequence*)s)->flags.w |= 8; }
            np = (s8*)jm_diagram_work.p; nn = np[0];
        } while (i < nn);
    }
    Tz__JmDiagram__SetCharaName();
    jmdiagram_draw_help_mess();
}
}  // namespace n002a0908

// 002a0cb8 (was src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n002a0cb8 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
// 0x0025fb48: definition moved into src/anon/unit_0025f6b8.cpp

// ---- 002a0cb8
struct Pad2a0 { u64 trig; u64 rep; };
struct Ent2a0 { u16 a; u16 b; u16 c; u16 d; };
struct Win2a0 { u8 pad0; s8 idx; u8 pad1[70]; s16 x; s16 w; s16 y; s16 h; Ent2a0 ent[1]; };
extern u8 D_0035f5e1 asm("D_0035f5e1");
extern u8 jm_diagram_file_requested asm("jm_diagram_file_requested");
// Read through a union: the original reloads it after every halfword store (no strict aliasing).
extern union { Win2a0* p; s16 h; } D_0035f5d4_0cb8 asm("jm_diagram_work");
extern union { u8* p; s16 h; } D_0035f5d8_0cb8 asm("jm_diagram_layout");
Pad2a0* func_00167f18_0cb8(s32 a) asm("func_00167f18");
s32 func_00287cd0(void) asm("func_00287cd0");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_002a1cd8(void) asm("func_002a1cd8");
void func_002a1bf8(void) asm("func_002a1bf8");
void Tz__JmDiagram__UpdateGra(void) asm("Tz__JmDiagram__UpdateGra");
s32 Tz__Jiminy__isExistParent(void) asm("Tz__Jiminy__isExistParent");
s32 Tz__Jiminy__isExistSeqTbl(void) asm("Tz__Jiminy__isExistSeqTbl");
void menu_pad_mask_add(s32 a) asm("menu_pad_mask_add");
s32 func_00287c10(void) asm("func_00287c10");
void Tz__JmDiagram__LeaveAll(s32 m) asm("Tz__JmDiagram__LeaveAll");
s32 func_00292630(void) asm("func_00292630");
void jmdiagram_file_free(void) asm("jmdiagram_file_free");
void func_00287c30(void) asm("func_00287c30");
s32 func_00276358(void) asm("func_00276358");
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b) asm("Tz__Jiminy__SetParentSeqNum");
void Tz__Jiminy__LoadData(s32 a) asm("Tz__Jiminy__LoadData");
// state_dispatch_0_1_2
void func_002925c0(void) asm("func_002925c0");
void Tz__JmReport__Setup(void) asm("Tz__JmReport__Setup");
void Tz__JmCollection__Setup(void) asm("Tz__JmCollection__Setup");
void Tz__JmNewInfo__SetCharaFlg(u16 a) asm("Tz__JmNewInfo__SetCharaFlg");
void Tz__JmDic__SetupDiagramCharaInfo(Win2a0* w, s32 m) asm("Tz__JmDic__SetupDiagramCharaInfo");
void func_00138cb8(u8* p, s32* x, s32* y) asm("func_00138cb8");
s16 func_0023aa18_0cb8(u8* p) asm("func_0023aa18");
s16 func_0023aa38_0cb8(u8* p) asm("func_0023aa38");
s32 state_is_150(void) asm("state_is_150");
// state_is_150
void Tz__Jiminy__SetLoopMainFrame(void) asm("Tz__Jiminy__SetLoopMainFrame");
void func_00287c90(s32 a) asm("func_00287c90");
s32 func_00139d78_0cb8(u8* p) asm("dk_obj2d_is_registered");
void Tz__JmDiagram__CreateCursor(void) asm("Tz__JmDiagram__CreateCursor");
void Tz__JmDiagram__CalcSelIdx(void) asm("Tz__JmDiagram__CalcSelIdx");
void Tz__JmDiagram__SetCharaName(void) asm("Tz__JmDiagram__SetCharaName");
void Tz__JmDiagram__CreateActive(void) asm("Tz__JmDiagram__CreateActive");
void Tz__JmDiagram__MoveCursor(Pad2a0* p) asm("Tz__JmDiagram__MoveCursor");
s32 func_00242618_0cb8(s32 a, s32 b) asm("func_00242618");
void func_002a1398(void) asm("func_002a1398");
void func_00287da0(void) asm("func_00287da0");
void Tz__SelHist__FadeOut(s32 a) asm("Tz__SelHist__FadeOut");
// record884_refresh_by_index
void func_002a0780(void) asm("func_002a0780");
void Tz__Jiminy__FadeOutHelp(void) asm("Tz__Jiminy__FadeOutHelp");
void func_00287c00(s32 m) asm("func_00287c00");
void func_00287cc0(s32 s) asm("func_00287cc0");
s32 func_00242848(s32 a) asm("func_00242848");
s32 func_00288040(void) asm("func_00288040");
void global_zero_4dwords(void) asm("global_zero_4dwords");
/*TARGET 002a0cb8*/
// global_zero_4dwords

void Tz__JmDiagram__CtrlSel(void) asm("Tz__JmDiagram__CtrlSel");
// global_zero_4dwords

void Tz__JmDiagram__CtrlSel(void) {
    Pad2a0* pad = func_00167f18_0cb8(0);
    s32 st = func_00287cd0();
    s32 mode = func_00287bc0();
    if (st != 2) {
        if (!D_0035f5e1) func_002a1cd8();
        if (!jm_diagram_file_requested) func_002a1bf8();
        if (jm_diagram_file_requested) Tz__JmDiagram__UpdateGra();
    }
    if (st == 2) {
        if (Tz__Jiminy__isExistParent() || Tz__Jiminy__isExistSeqTbl()) {
            if (pad->rep & 0x1fc) {
                menu_pad_mask_add(0);
                Tz__JmDiagram__LeaveAll(func_00287c10());
            }
            return;
        }
        if (func_00292630()) return;
        jmdiagram_file_free();
        Tz__JmDiagram__LeaveAll(func_00287c10());
        s32 prev = func_00287bc0();
        func_00287c30();
        mode = func_00287bc0();
        Tz__Jiminy__SetParentSeqNum(func_00276358(), 0);
        if (mode == 2) {
            Tz__Jiminy__LoadData(2);  // state_dispatch_0_1_2
            func_002925c0();
            Tz__JmReport__Setup();
        } else if (mode == 13) {
            Tz__Jiminy__LoadData(13);  // state_dispatch_0_1_2
            func_002925c0();
            Tz__JmCollection__Setup();
        } else if (mode == 16) {
            Tz__JmNewInfo__SetCharaFlg(D_0035f5d4_0cb8.p->ent[D_0035f5d4_0cb8.p->idx].a);
            Tz__JmDic__SetupDiagramCharaInfo(D_0035f5d4_0cb8.p, prev);
        }
        return;
    }
    if (D_0035f5d4_0cb8.p->x == -999) {
        union { s32 v; s16 h; } x, y;
        func_00138cb8(D_0035f5d8_0cb8.p, &x.v, &y.v);
        D_0035f5d4_0cb8.p->x = x.v;
        D_0035f5d4_0cb8.p->y = y.v;
        D_0035f5d4_0cb8.p->w = func_0023aa18_0cb8((u8*)&((JmDiagramLayout*)D_0035f5d8_0cb8.p)->sprite_0.seq);
        D_0035f5d4_0cb8.p->h = func_0023aa38_0cb8((u8*)&((JmDiagramLayout*)D_0035f5d8_0cb8.p)->sprite_0.seq);
    }
    if (pad->rep & 0x1fc) {
        if (!state_is_150()) {  // state_is_150
            Tz__Jiminy__SetParentSeqNum(0, 2);
            Tz__Jiminy__SetLoopMainFrame();
        }
    }
    if (st == 0 && state_is_150()) {  // state_is_150
        func_00287c90(1);
    } else {
        if (!func_00139d78_0cb8((u8*)&((JmDiagramLayout*)D_0035f5d8_0cb8.p)->cursor)) Tz__JmDiagram__CreateCursor();
        s8 idx = D_0035f5d4_0cb8.p->idx;
        Tz__JmDiagram__CalcSelIdx();
        Tz__JmDiagram__SetCharaName();
        if (idx < 0 && D_0035f5d4_0cb8.p->idx != 0) Tz__JmDiagram__CreateActive();
        if (pad->trig & 0xf0) {
            Tz__JmDiagram__MoveCursor(pad);
        } else if (pad->rep & 0x100) {
            func_00242618_0cb8(5, 1);
            func_002a1398();
            func_00287da0();
        } else if (pad->rep & 8) {
            func_00242618_0cb8(3, 1);
            Tz__SelHist__FadeOut(0);  // record884_refresh_by_index
            func_002a0780();
            Tz__Jiminy__FadeOutHelp();
            func_002a1398();
            Tz__Jiminy__SetParentSeqNum(1, 1);
            func_00287c00(mode == 40 ? 13 : 2);
            func_00287cc0(2);
        } else if (pad->rep & 4) {
            if (func_00242848(func_00242618_0cb8(D_0035f5d4_0cb8.p->idx < 0 ? 4 : 2, 1))) return;
            func_002a1398();
            Tz__Jiminy__FadeOutHelp();
            func_002a0780();
            Tz__Jiminy__SetParentSeqNum(0, 1);
            func_00287c00(16);
            func_00287cc0(2);
        }
    }
    if (func_00288040()) global_zero_4dwords();
}
}  // namespace n002a0cb8
#undef QCOPY

// 002a10e0 (was src/anon/batch_w92.cpp)
namespace n002a10e0 {
struct T2a1 { u8 f0; s8 slot; u8 pad[66]; s16 x; s16 y; s16 x0, x1, y0, y1; };
union I2a1 { s32 i; s16 h; };
union PT2a1 { T2a1* p; u16 h; };
union PU2a1 { u8* p; u32 w; };
struct Sub2a1 { u8 pad[184]; u32 flags; };
u8* func_002766d0(void) asm("func_002766d0");
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00138cd0(u8*, I2a1*, I2a1*) asm("func_00138cd0");
void func_00138c68(u8*, s32, s32) asm("func_00138c68");
void Tz__JmDiagram__CalcSelIdx(void) asm("Tz__JmDiagram__CalcSelIdx");
void Tz__JmDiagram__CreateActive(void) asm("Tz__JmDiagram__CreateActive");
extern PU2a1 jm_diagram_layout asm("jm_diagram_layout");
extern PT2a1 jm_diagram_work asm("jm_diagram_work");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
static inline Sub2a1* sub2a1(u8* p) { return (Sub2a1*)&((JmDiagramLayout*)p)->cursor.seq; }
// Journal character diagram: creates the cursor sprite and places it at the selected
// slot (or the centre of the area), then works out the selected item and creates the
// active mark.
/*TARGET 002a10e0*/
void Tz__JmDiagram__CreateCursor(void) asm("Tz__JmDiagram__CreateCursor");
void Tz__JmDiagram__CreateCursor(void) {
    u8* r = func_002766d0();
    func_0028d8c0((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->cursor, 30065, jiminy_item_seq, jiminy_item_image, jiminy_layout, 34, -1, 0);
    func_0028dcc0((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->cursor, r);
    I2a1 x, y;
    T2a1* t = jm_diagram_work.p;
    if (t->slot < 0) {
        x.i = t->x0 + (t->x1 - t->x0) / 2;
        y.i = t->y0 + (t->y1 - t->y0) / 2;
    } else {
        func_00138cd0(r + t->slot * 408 + 4248, &x, &y);
    }
    sub2a1(jm_diagram_layout.p)->flags |= 8;
    func_00138c68((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->cursor, x.i, y.i);
    jm_diagram_work.p->x = x.i;
    jm_diagram_work.p->y = y.i;
    Tz__JmDiagram__CalcSelIdx();
    Tz__JmDiagram__CreateActive();
}
}  // namespace n002a10e0

// 002a1220 (was src/anon/batch_wcx2.cpp)
namespace n002a1220 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct Sub96 { u8 pad[184]; u32 fl; };
union UA96 { u8* p; u32 u; };
union UB96 { s8* p; u32 u; };
extern UA96 jm_diagram_layout asm("jm_diagram_layout");
extern UB96 jm_diagram_work asm("jm_diagram_work");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern u32 jiminy_item_seq asm("jiminy_item_seq");
extern u32 jiminy_item_image asm("jiminy_item_image");
extern u32 jiminy_layout asm("jiminy_layout");
extern u32 D_00374b3c asm("D_00374b3c");
extern u32 D_00374b40 asm("D_00374b40");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510_113723(void*) asm("func_00139510");
u8* func_002766d0(void) asm("func_002766d0");
s32 func_00287bc0(void) asm("func_00287bc0");
void func_0028d8c0_113723(u8*, s32, u32, u32, u32, u32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0_113723(u8*, u8*) asm("func_0028dcc0");
static inline void Flag96(u8* e) { Sub96* sb = (Sub96*)(e + 24); sb->fl |= 8; }
// Creates the active marks of the Journal character diagram page.
/*TARGET 002a1220*/
void Tz__JmDiagram__CreateActive(void) asm("Tz__JmDiagram__CreateActive");
void Tz__JmDiagram__CreateActive(void)
{
    s32 a = dk_obj2d_is_registered((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->cursor);
    s32 b = dk_obj2d_is_registered((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active);
    u8* w = func_002766d0();
    if (!a) {
        if (b) func_00139510_113723((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active);
        return;
    }
    if (!b) {
        if (jm_diagram_work.p[1] < 0) return;
        s32 id = tz_menu_priority + 4;
        u32 x = func_00287bc0() == 6 ? D_00374b3c : D_00374b40;
        func_0028d8c0_113723((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, x, -1, 0);
        Flag96((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active);
        func_0028dcc0_113723((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active, w + jm_diagram_work.p[1] * 408 + 17304);
    } else {
        s32 k = jm_diagram_work.p[1];
        if (k < 0) {
            func_00139510_113723((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active);
            return;
        }
        func_0028dcc0_113723((u8*)&((JmDiagramLayout*)jm_diagram_layout.p)->active, w + k * 408 + 17304);
        return;
    }
}
}  // namespace n002a1220
#undef QCOPY

// 002a1398 (was src/tozawa/jm_diagram.cpp)
namespace Tz { // method 002a1398
extern u32 jm_diagram_layout asm("jm_diagram_layout");
u32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
void func_00139510(u32) asm("func_00139510");
// Removes the Journal diagram's active sequence sprite when it is registered.
/*TARGET 002a1398*/
void JmDiagram_LeaveSeq(void) asm("_ZN2Tz9JmDiagram8LeaveSeqEv");
void JmDiagram_LeaveSeq(void) {
    u32 p = (u32)&((JmDiagramLayout*)jm_diagram_layout)->active;
    if (dk_obj2d_is_registered(p) == 0u) {
        return;
    }
    func_00139510((u32)&((JmDiagramLayout*)jm_diagram_layout)->active);
}
}  // Tz

// 002a13e0 (was src/anon/batch_w1610.cpp)
namespace n002a13e0 {
struct W1610Cur { u8 pad[0x44]; s16 x, y, xmin, xmax, ymin, ymax; };
struct W1610Pad { u64 btn; u8 pad[0x28]; f32 lx; f32 ly; u8 pad2[4]; f32 mag; };
union W1610CU { W1610Cur* p; s16 h; };
extern W1610CU jm_diagram_work asm("jm_diagram_work");
extern u8* jm_diagram_layout asm("jm_diagram_layout");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00138c68(void*, s32, s32) asm("func_00138c68");
void Tz__JmDiagram__CalcSelIdx(void) asm("Tz__JmDiagram__CalcSelIdx");
void Tz__JmDiagram__SetCharaName(void) asm("Tz__JmDiagram__SetCharaName");
void Tz__JmDiagram__CreateActive(void) asm("Tz__JmDiagram__CreateActive");
// Moves the cursor in the Journal character diagram from the pad input `p`: works out
// the new selection, sets the character name and the active mark.
/*TARGET 002a13e0*/
void Tz__JmDiagram__MoveCursor(W1610Pad* p) asm("Tz__JmDiagram__MoveCursor");
void Tz__JmDiagram__MoveCursor(W1610Pad* p) {
    if (!dk_obj2d_is_registered((u8*)&((JmDiagramLayout*)jm_diagram_layout)->cursor)) return;
    u64 b = p->btn;
    s32 x = jm_diagram_work.p->x;
    s32 y = jm_diagram_work.p->y;
    if (b & 0x40) {
        if (p->mag != 0.0f && p->lx < 0.0f) {
            x += (s32)(p->lx * 6.0f - 0.5f);
        } else {
            if (jm_diagram_work.p->xmin < x) x -= 3;
        }
        if (x < jm_diagram_work.p->xmin) x = jm_diagram_work.p->xmin;
    } else if (b & 0x80) {
        if (p->mag != 0.0f && 0.0f < p->lx) {
            x += (s32)(p->lx * 6.0f + 0.5f);
        } else {
            if (x < jm_diagram_work.p->xmax) x += 3;
        }
        if (jm_diagram_work.p->xmax < x) x = jm_diagram_work.p->xmax;
    }
    if (b & 0x10) {
        if (p->mag != 0.0f && p->ly < 0.0f) {
            y += (s32)(p->ly * 6.0f - 0.5f);
        } else {
            if (jm_diagram_work.p->ymin < y) y -= 3;
        }
        if (y < jm_diagram_work.p->ymin) y = jm_diagram_work.p->ymin;
    } else if (b & 0x20) {
        if (p->mag != 0.0f && 0.0f < p->ly) {
            y += (s32)(p->ly * 6.0f + 0.5f);
        } else {
            if (y < jm_diagram_work.p->ymax) y += 3;
        }
        if (jm_diagram_work.p->ymax < y) y = jm_diagram_work.p->ymax;
    }
    if (x != jm_diagram_work.p->x || y != jm_diagram_work.p->y) {
        func_00138c68((u8*)&((JmDiagramLayout*)jm_diagram_layout)->cursor, x, y);
        jm_diagram_work.p->x = x;
        jm_diagram_work.p->y = y;
    }
    Tz__JmDiagram__CalcSelIdx();
    Tz__JmDiagram__SetCharaName();
    Tz__JmDiagram__CreateActive();
}
}  // namespace n002a13e0

// 002a16b8 (was src/anon/batch_w95.cpp)
namespace n002a16b8 {
struct PickCur { s8 n; s8 sel; u8 pad2[66]; s16 x; s16 y; };
// 0x002968d8: definition moved into src/anon/unit_00295d28.cpp

extern PickCur* jm_diagram_work asm("jm_diagram_work");
u8* func_002766d0(void) asm("func_002766d0");
s32 func_0023aa98(u8*) asm("func_0023aa98");
void dk__Sprite__getPosAddOffset(u8*, s32*, s32*) asm("dk__Sprite__getPosAddOffset");
/*TARGET 002a16b8*/
// sum_fields_to_out
// Pick the icon under the cursor.
void Tz__JmDiagram__CalcSelIdx(void) asm("Tz__JmDiagram__CalcSelIdx");
// sum_fields_to_out
// Pick the icon under the cursor.
void Tz__JmDiagram__CalcSelIdx(void) {
    u8* w = func_002766d0();
    s16 x = jm_diagram_work->x;
    s16 y = jm_diagram_work->y;
    s32 r = func_0023aa98(w + 4272) / 2;
    s32 i;
    for (i = 0; i < jm_diagram_work->n; i++) {
        s32 py, px;
        dk__Sprite__getPosAddOffset(w + 4248 + i * 408, &px, &py);  // sum_fields_to_out
        if (x < px - r || px + r < x) continue;
        if (y < py - r || py + r < y) continue;
        jm_diagram_work->sel = i;
        break;
    }
    if (i >= jm_diagram_work->n) jm_diagram_work->sel = -1;
}
}  // namespace n002a16b8

// 002a17e8 (was src/anon/batch_w91.cpp)
namespace n002a17e8 {
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
// 0x0029ad40: definition moved into src/anon/unit_00299920.cpp

// --- 002a17e8
// Shows the help text for the highlighted entry (or clears it when nothing is selected).
extern u8* jm_diagram_layout asm("jm_diagram_layout");
extern u8* jm_diagram_work asm("jm_diagram_work");
u8* jmdiagram_info3_entry(u16) asm("jmdiagram_info3_entry");
u32 Tz__JmWorldSel__GetId2WorldName(s32, s32) asm("Tz__JmWorldSel__GetId2WorldName");
void message_format(u32, u8*, s32, u32) asm("message_format");
void func_002595e8(u8*, u32) asm("func_002595e8");
// Journal character diagram: sets the name text of the selected character (with the
// world name filled in for some characters), or clears it when none is selected.
/*TARGET 002a17e8*/
void Tz__JmDiagram__SetCharaName(void) asm("Tz__JmDiagram__SetCharaName");
void Tz__JmDiagram__SetCharaName(void) {
    dk_obj2d_is_registered(&((JmDiagramLayout*)jm_diagram_layout)->name_sprite);
    s8 k = ((s8*)jm_diagram_work)[1];
    if (k < 0) {
        ((JmDiagramLayout*)jm_diagram_layout)->name_sprite.field_198 = 0;
        return;
    }
    JmInfo3Entry* it = (JmInfo3Entry*)jmdiagram_info3_entry(((JmDiagramWork*)jm_diagram_work)->it[k].id);
    if (it->flags & 0x400) {
        u32 m = YS__MESSAGE__Get(it->name_msg);
        u32 m2 = YS__MESSAGE__Get(Tz__JmWorldSel__GetId2WorldName(((s8*)jm_diagram_work)[2], 1));
        message_format(m, (u8*)((JmDiagramWork*)jm_diagram_work)->name, 64, m2);
    } else {
        func_002595e8((u8*)((JmDiagramWork*)jm_diagram_work)->name, YS__MESSAGE__Get(it->name_msg));
    }
    ((JmDiagramLayout*)jm_diagram_layout)->name_sprite.field_198 = (u32)((JmDiagramWork*)jm_diagram_work)->name;
}
}  // namespace n002a17e8

// 002a18d0 (was src/anon/batch_w2501_nsa.cpp)
namespace n002a18d0 {
struct Item { u8 a[6]; s8 on; u8 b; };
struct Grp { u16 id; u16 x; s8 sel; s8 cnt; s8 flag; u8 pad; s32 off; };
struct Tab { u8 pad[8]; s32 n; u8 pad2[4]; Grp g[1]; };
struct Dst { s8 count; u8 p1; s8 sel; u8 pad[77]; Item items[1]; };
s8* func_00276568(void) asm("func_00276568");
Tab* func_00294000(s32) asm("func_00294000");
s32 Tz__JmInfo__isEnableDiagram(Grp*) asm("Tz__JmInfo__isEnableDiagram");
extern Dst* jm_diagram_work asm("jm_diagram_work");
// Fills the Journal character diagram list for character `sel` (16 when `all` is set, the current
// one when `sel` < 0): copies the active items of the last enabled unflagged diagram group of that
// character, then those of its enabled flagged groups, and stores the item count.
/*TARGET 002a18d0*/
void Tz__JmDiagram__GetCharaIdx(s32 all, s32 sel) asm("Tz__JmDiagram__GetCharaIdx");
void Tz__JmDiagram__GetCharaIdx(s32 all, s32 sel) {
    if (!all) {
        if (sel < 0) sel = *func_00276568();
    } else sel = 16;
    jm_diagram_work->sel = sel;
    s32 found = 0;
    s32 idx = -1;
    s32 i = 0;
    s32 j;
    s32 n;
    Item* it;
    Tab* t = func_00294000(5);
    Grp* g = t->g;
    for (; i < t->n; i++) {
        if (g[i].sel != sel) {
            if (found) break;
            continue;
        }
        if (!found) found = 1;
        if (g[i].flag) continue;
        if (!Tz__JmInfo__isEnableDiagram(&g[i])) break;
        idx = i;
    }
    n = 0;
    Grp* q = (Grp*)(idx * 12 + (u32)g);
    it = (Item*)((u8*)t + q->off);
    for (j = 0; j < g[idx].cnt; j++) {
        if (it[j].on) jm_diagram_work->items[n++] = it[j];
    }
    found = 0;
    for (i = 0; i < t->n; i++) {
        if (g[i].sel != sel) {
            if (found) break;
            continue;
        }
        if (!found) found = 1;
        if (!g[i].flag) continue;
        if (!Tz__JmInfo__isEnableDiagram(&g[i])) continue;
        it = (Item*)((u8*)t + g[i].off);
        for (j = 0; j < g[i].cnt; j++) {
            if (it[j].on) jm_diagram_work->items[n++] = it[j];
        }
    }
    jm_diagram_work->count = n;
}
}  // namespace n002a18d0

// 002a1b18 (was src/anon/batch_w1592.cpp)
namespace n002a1b18 {
// 0x0028b258: definition moved into src/anon/unit_00288b00.cpp

struct E1592b { u16 id; u16 p[3]; };
struct T1592b { s8 n; u8 pad[0x4f]; E1592b e[1]; };
extern T1592b* jm_diagram_work asm("jm_diagram_work");
void Tz__JmDiagram__GetCharaIdx(void) asm("Tz__JmDiagram__GetCharaIdx");
s32 Tz__JmNewInfo__isCharaNew(u16) asm("Tz__JmNewInfo__isCharaNew");
s32 Tz__JmNewInfo__isCharaHist(u16) asm("Tz__JmNewInfo__isCharaHist");
// Returns 1 if a diagram character has new info, 2 if all new ones were already seen
// before (history), 0 if none.
/*TARGET 002a1b18*/
s32 Tz__JmDiagram__GetNewInfo(void) asm("Tz__JmDiagram__GetNewInfo");
s32 Tz__JmDiagram__GetNewInfo(void) {
    s32 i = 0; s32 r = 0;
    Tz__JmDiagram__GetCharaIdx();
    for (; i < jm_diagram_work->n; i++) {
        u16 id = jm_diagram_work->e[i].id;
        if (Tz__JmNewInfo__isCharaNew(id)) {
            r = 1;
            if (!Tz__JmNewInfo__isCharaHist(id)) break;
            r = 2;
        }
    }
    return r;
}
}  // namespace n002a1b18

// 002a1bc0 (was src/anon/tiny_auto80_solver.cpp)
namespace n002a1bc0 {
u32 func_00294000(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00294000jjjjjjjj");
// Returns the diagram entry for index `a0` from Journal data table 3.
/*TARGET 002a1bc0*/
u32 jmdiagram_info3_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21jmdiagram_info3_entryjjjjjjjj");
u32 jmdiagram_info3_entry(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r16 = r4;
    r4 = (u32)((s32)0u + (3));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00294000)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)((s32)0u + (36));
    r16 = (u32)(r16 * r15);
    r2 = (u32)((s32)r2 + (16));
    r2 = (u32)(r2 + r16);
    return r2;
}
}  // namespace n002a1bc0

// 002a1bf8 (was src/tozawa/jm_diagram.cpp)
namespace Tz { // method 002a1bf8
extern u32 jm_diagram_layfile asm("jm_diagram_layfile");
extern u8* jm_diagram_work asm("jm_diagram_work");
extern u8 jm_diagram_file_requested asm("jm_diagram_file_requested");
u32 func_0023f900(u32) asm("func_0023f900");
u32 func_00292630() asm("func_00292630");
u32 func_00293de8(u32) asm("func_00293de8");
u32 func_00293db8(u32, u32) asm("func_00293db8");
void func_0023fa08(u32, u32) asm("func_0023fa08");
// Requests the Journal diagram layout file for the current diagram, unless a load is
// already running.
/*TARGET 002a1bf8*/
void JmDiagram_FileAlloc(void) asm("_ZN2Tz9JmDiagram9FileAllocEv");
void JmDiagram_FileAlloc(void) {
    u32* s0 = &jm_diagram_layfile;
    func_0023f900(*s0);
    if (func_00292630() != 0) {
        return;
    }

    u8* t6 = jm_diagram_work;
    u32 r = func_00293de8((s8)t6[2]);
    u32 r2 = func_00293db8(4, r);
    func_0023fa08(*s0, r2);
    jm_diagram_file_requested = 1;
}
}  // Tz

// 002a1c68 (was src/anon/batch_w44.cpp)
namespace n002a1c68 {
s32 LoadDataIsFlushing_at(void) asm("func_00292630");
s32 func_0023f900(void*) asm("func_0023f900");
void layfile_free_data(void*) asm("layfile_free_data");
void func_00293d80(s32) asm("func_00293d80");
// 0x00293668: definition moved into src/anon/unit_00292e60.cpp

extern u8 jm_diagram_file_requested asm("jm_diagram_file_requested");
extern u8 D_0035f5e1 asm("D_0035f5e1");
extern void* jm_diagram_layfile asm("jm_diagram_layfile");
// Frees the Journal diagram files when no load is flushing and stops its sound.
/*TARGET 002a1c68*/
void jmdiagram_file_free(void) asm("jmdiagram_file_free");
void jmdiagram_file_free(void) {
    if (LoadDataIsFlushing_at()) return;
    if (jm_diagram_file_requested && func_0023f900(jm_diagram_layfile)) layfile_free_data(jm_diagram_layfile);
    func_00293d80(5101);
    jm_diagram_file_requested = 0;
    D_0035f5e1 = 0;
}
}  // namespace n002a1c68

// 002a1cd8 (was src/tozawa/layfile.cpp)
namespace Tz { // method 002a1cd8
u32 func_00292630() asm("func_00292630");
void jmdiagram_file_free() asm("jmdiagram_file_free");
extern u8* jm_diagram_work asm("jm_diagram_work");
u32 func_00293de8(u32) asm("func_00293de8");
void func_00293bd0(u32, u32, u32) asm("func_00293bd0");
void func_002925c0() asm("func_002925c0");
extern u8 D_0035f5e1 asm("D_0035f5e1");
// Journal diagram page: frees its files and requests the image of the current diagram.
/*TARGET 002a1cd8*/
void LayFile_free(void) asm("_ZN2Tz7LayFile4freeEv");
void LayFile_free(void) {
    if (func_00292630() != 0) {
        return;
    }

    jmdiagram_file_free();
    u32 r = func_00293de8((s8)jm_diagram_work[2]);
    func_00293bd0(4, r, 0);
    func_002925c0();
    D_0035f5e1 = 1;
}
}  // Tz

