/*
 * System overview: the cursor and text of the Journal puzzle page (Tz::JmPuzzle), second part.
 * What it does in the game: creates, shows, hides and moves the puzzle piece cursor over the grid,
 *   sets the piece numbers, draws the page text clipped to a rectangle and checks whether a puzzle is
 *   complete.
 * Main functions: Tz::JmPuzzle::CreateCursor, ShowCursor, HideCursor, UpdateCursor, DrawMess,
 *   CheckComplete, jmpuzzle_set_piece_flg_current.
 * Globals: jm_puzzle_cursor, jm_puzzle_work, jiminy_layout.
 * Connections: the first part is unit_002b1db8.cpp; uses YS::MESSAGEDRAW and Tz::JmNewInfo.
 */
// Linked unit (see linked_units.tsv).
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 002b2a18 (was src/anon/batch_w3798_mam.cpp)
namespace n002b2a18 {
struct St2b2a18 { u32 pad:27; u32 bit:1; u32 pad2:4; };
extern u8* jm_puzzle_cursor asm("jm_puzzle_cursor");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s32 jiminy_item_seq asm("jiminy_item_seq");
extern s32 jiminy_item_image asm("jiminy_item_image");
extern s32 jiminy_layout asm("jiminy_layout");
extern s16 D_00374cc8[] asm("D_00374cc8");
u8* func_002766d0(void) asm("func_002766d0");
St2b2a18* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
void dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
s32 func_0023f1b0(s32) asm("func_0023f1b0");
s32 func_0023c4b8(s32, s32) asm("func_0023c4b8");
void dk__Sprite__create(u8*, s32, s32, u8*, s32, s32) asm("dk__Sprite__create");
void func_0028d8c0(u8*, s32, s32, s32, s32, s32, s32, s32) asm("func_0028d8c0");
void func_00139620(u8*) asm("func_00139620");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void func_00139570(u8*) asm("func_00139570");
// Creates the cursor of the Journal puzzle page: reads the piece image info and creates
// the cursor sprite at the selected piece.
/*TARGET 002b2a18*/
void Tz__JmPuzzle__CreateCursor(void) asm("Tz__JmPuzzle__CreateCursor");
void Tz__JmPuzzle__CreateCursor(void) {
    u8* i = 0;
    s32 off = 0;
    u8* g = func_002766d0();
    St2b2a18* st = Tz__JmPuzzle__GetImageInfo(-1);
    u8* base = jm_puzzle_cursor;
    s32 id;
    u8* p;
    u8* b;
    u8* q;
    s32 w;
    dk_obj2d_is_registered(base);
    s32 t = tz_menu_priority;
    u32 h; asm("lui %0,%%hi(D_00374cd8)" : "=r"(h) : "r"(t));
    id = t + 3;
    s16* tbl; asm("addiu %0,%1,%%lo(D_00374cd8)" : "=r"(tbl) : "r"(h));
    register u8 one asm("$23") = 1;
    do {
        if (i != 0) {
            b = jm_puzzle_cursor;
            id++;
            p = b + 20808;
            b += 20832;
            s32 r = func_0023c4b8(func_0023f1b0(jiminy_layout), 6);
            w = D_00374cc8[st->bit];
            dk__Sprite__create(p, id, r, g + 0xdca0, w, 0);
            ((YiSequence*)b)->flags.w |= 8;
            func_00139620(p);
            p[405] = 1;
            func_0028dcc0(p, base);
            ((YiSequence*)b)->flags.w = (((YiSequence*)b)->flags.w & ~0x2000) | 0x2000;
            func_00139570(p);
        }
        b = jm_puzzle_cursor;
        b += off;
        p = b + 19992;
        b += 20016;
        w = tbl[st->bit * 3 + (s32)i];
        func_0028d8c0(p, id, jiminy_item_seq, jiminy_item_image, jiminy_layout, w, -1, 0);
        i++;
        off += 408;
        func_00139620(p);
        ((YiSequence*)b)->flags.w |= 8;
        p[405] = one;
        func_0028dcc0(p, base);
        func_00139570(p);
    } while ((s32)i < 2);
    b = jm_puzzle_cursor;
    p = b + 19584;
    func_0028d8c0(p, 30058, jiminy_item_seq, jiminy_item_image, jiminy_layout, 115, -1, 0);
    q = b + 19608;
    func_00139620(p);
    ((YiSequence*)q)->flags.w |= 8;
    p[405] = 1;
    func_0028dcc0(p, jm_puzzle_cursor + 19992);
    func_00139570(p);
}
}  // namespace n002b2a18

// 002b2c80 (was src/anon/batch_w80.cpp)
namespace n002b2c80 {
struct U19_VObj;
struct U19_VObjVt { void* f[5]; void (*f20)(U19_VObj*); };
struct U19_VObj { U19_VObjVt* vt; };
extern u8* jm_puzzle_cursor asm("jm_puzzle_cursor");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00139510(void*) asm("func_00139510");
/*TARGET 002b2c80*/
// 0x002adbd0: definition moved into src/anon/unit_002a99c8.cpp


void func_002b2c80(void) asm("func_002b2c80");
// 0x002adbd0: definition moved into src/anon/unit_002a99c8.cpp


void func_002b2c80(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        u32 off = i * 408;
        if (dk_obj2d_is_registered(jm_puzzle_cursor + off + 19992)) {
            U19_VObj* o = (U19_VObj*)(off + (u32)jm_puzzle_cursor + 19992);
            o->vt->f20(o);
        }
    }
    if (dk_obj2d_is_registered(jm_puzzle_cursor + 19584)) func_00139510(jm_puzzle_cursor + 19584);
    if (dk_obj2d_is_registered(jm_puzzle_cursor + 20808)) func_00139510(jm_puzzle_cursor + 20808);
}
}  // namespace n002b2c80

// 002b2d48 (was src/anon/batch_w37.cpp)
namespace n002b2d48 {
extern u8* jm_puzzle_cursor asm("jm_puzzle_cursor");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
// Returns 1 when any Journal puzzle sprite is still registered.
/*TARGET 002b2d48*/
s32 jmpuzzle_any_obj_exists(void) asm("jmpuzzle_any_obj_exists");
s32 jmpuzzle_any_obj_exists(void) {
    s32 r = 0;
    if (dk_obj2d_is_registered(jm_puzzle_cursor + 19992) || dk_obj2d_is_registered(jm_puzzle_cursor + 20400)) r = 1;
    return r;
}
}  // namespace n002b2d48

// 002b2da8 (was src/anon/batch_w278.cpp)
namespace n002b2da8 {
struct CurItem278 { u8 pad[388]; s32 num; u8 pad2[16]; };
struct CurOwn278 { u8 pad[19584]; CurItem278 item[4]; };
struct CurTbl278 { s16 a, b, c; };
struct CurSt278 { u32 pad:27; u32 bit:1; u32 pad2:4; };
extern CurOwn278* jm_puzzle_cursor asm("jm_puzzle_cursor");
extern CurTbl278 D_00374cd8[] asm("D_00374cd8");
CurSt278* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
// list_entry_by_index_checked
void Call4_278(CurItem278*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 IsHide278(CurItem278*) asm("_ZN2dk5Obj2D6isHideEv");
void Show278(CurItem278*) asm("_ZN2dk5Obj2D4showEv");
void SetNum278(CurItem278*, s32) asm("_ZN2dk6Sprite6setNumEi");
void Attach278(CurItem278*, CurItem278*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
// Jiminy's Journal puzzle: shows the cursor parts for piece slot `idx`, sets the piece
// numbers from the puzzle set and attaches the hand cursor to it.
/*TARGET 002b2da8*/
void Tz__JmPuzzle__ShowCursor(s32 idx) asm("Tz__JmPuzzle__ShowCursor");
void Tz__JmPuzzle__ShowCursor(s32 idx) {
    CurSt278* st = Tz__JmPuzzle__GetImageInfo(-1);  // list_entry_by_index_checked
    CurItem278* o = &jm_puzzle_cursor->item[idx + 1];
    Call4_278(o);
    if (IsHide278(o)) Show278(o);
    if (idx != 0) {
        o = &jm_puzzle_cursor->item[idx];
        if (IsHide278(o)) Show278(o);
        SetNum278(o, D_00374cd8[st->bit].c);
        o = &jm_puzzle_cursor->item[3];
        if (IsHide278(o)) Show278(o);
    } else {
        o = &jm_puzzle_cursor->item[1];
        s16 n = D_00374cd8[st->bit].a;
        if (o->num != n) SetNum278(o, n);
    }
    o = &jm_puzzle_cursor->item[0];
    if (IsHide278(o)) Show278(o);
    Attach278(o, &jm_puzzle_cursor->item[idx + 1]);
}
}  // namespace n002b2da8

// 002b2f28 (was src/anon/batch_w95.cpp)
namespace n002b2f28 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& s) {
        if (this != &s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq operator*(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}
struct AnmId3 { s16 a, b, c; };
// 0x002a16b8: definition moved into src/anon/unit_002a0908.cpp

extern u8* jm_puzzle_cursor asm("jm_puzzle_cursor");
extern AnmId3 D_00374cd8[] asm("D_00374cd8");
u32* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
// list_entry_by_index_checked
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
s32 func_001396c0(u8*) asm("func_001396c0");
void func_00139570(u8*) asm("func_00139570");
void func_00138c10(u8*, s16) asm("func_00138c10");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
// Journal puzzle page: hides cursor `idx` and the frame cursor; for cursor 0 also hides
// the other frame, otherwise switches the first cursor's sequence by the image info and
// reattaches it.
/*TARGET 002b2f28*/
void Tz__JmPuzzle__HideCursor(s32 idx) asm("Tz__JmPuzzle__HideCursor");
void Tz__JmPuzzle__HideCursor(s32 idx) {
    u32* st = Tz__JmPuzzle__GetImageInfo(-1);  // list_entry_by_index_checked
    u8* p = jm_puzzle_cursor + idx * 408 + 19992;
    dk_obj2d_is_registered(p);
    if (!func_001396c0(p)) func_00139570(p);
    p = jm_puzzle_cursor + 20808;
    if (!func_001396c0(p)) func_00139570(p);
    if (idx == 0) {
        p = jm_puzzle_cursor + 20400;
        if (!func_001396c0(p)) func_00139570(p);
        func_00139570(jm_puzzle_cursor + 19584);
        return;
    }
    p = jm_puzzle_cursor + 19992;
    func_00138c10(p, D_00374cd8[(st[0] >> 27) & 1].a);
    func_0028dcc0(jm_puzzle_cursor + 19584, p);
}
}  // namespace n002b2f28

// 002b3050 (was src/anon/batch_w3764.cpp)
namespace n002b3050 {
struct GEnt { s8 c0; s8 c1; s8 c2; s8 c3; };
struct GSav { u8 pad[488]; GEnt e[1][48]; };
struct GG {
    u8 pad[28]; s16 x[2]; s16 y[2]; u8 pad2[52 - 36];
    u32 : 10; u32 b10 : 1; u32 b11 : 1; u32 b12 : 2;
};
struct GS3 { u32 : 27; u32 b27 : 1; u32 : 4; };
struct GS3b { u8 b0; u8 b1; u8 b2; };
union GS3U { GS3 w; GS3b b; };
struct UV55 { s16 u[4]; s16 v[4]; };
extern GG* jm_puzzle_work asm("jm_puzzle_work");
extern u8* jm_puzzle_cursor asm("jm_puzzle_cursor");
GSav* func_002a9d68(void) asm("func_002a9d68");
GS3U* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
s32 jmpuzzle_grid_index(s32, s32) asm("jmpuzzle_grid_index");
void func_0028dcc0(u8*, u8*) asm("func_0028dcc0");
void Tz__JmPuzzle__CalcUV(u32 a0, s32 idx, s32 mode, UV55* out) asm("Tz__JmPuzzle__CalcUV");
void YI__SPRITE__SetDirextUV(u8* p, s16* a, s16* b) asm("YI__SPRITE__SetDirextUV");
// Getter wrapper; the call has to go through an inline for the
// register allocation of q to match.
static inline GS3U* GetCur(s32 i) { return Tz__JmPuzzle__GetImageInfo(i); }
// Updates the cursor on the Journal puzzle page: moves it to the current grid cell and
// sets its UV.
/*TARGET 002b3050*/
void Tz__JmPuzzle__UpdateCursor(u8 a0) asm("Tz__JmPuzzle__UpdateCursor");
void Tz__JmPuzzle__UpdateCursor(u8 a0)
{
    if (a0 != 0 || jm_puzzle_work->b10) {
        u8* q = (u8*)GetCur(-1);
        // t is reused for both lookups (keeps the product out of v0).
        s32 t = jmpuzzle_grid_index(jm_puzzle_work->x[jm_puzzle_work->b11], jm_puzzle_work->y[jm_puzzle_work->b11]);
        s32 off = t * 408;
        u8* s3 = jm_puzzle_cursor + off;
        u8* p = jm_puzzle_cursor + jm_puzzle_work->b11 * 408 + 19992;
        func_0028dcc0(p, s3);
        if (jm_puzzle_work->b11) {
            UV55 uv;
            p = (u8*)func_002a9d68();
            t = jmpuzzle_grid_index(jm_puzzle_work->x[0], jm_puzzle_work->y[0]);
            u8* base = jm_puzzle_cursor;
            Tz__JmPuzzle__CalcUV(((GS3U*)q)->w.b27, ((GSav*)p)->e[((GS3U*)q)->b.b2][t].c0, jm_puzzle_work->b12, &uv);
            q = base;
            p = q + 20808;
            q += 20832;
            YI__SPRITE__SetDirextUV(q, uv.u, uv.v);
            func_0028dcc0(p, s3);
        }
        jm_puzzle_work->b10 = 0;
    }
}
}  // namespace n002b3050

// 002b31c0 (was src/anon/batch_w3693.c)
namespace n002b31c0 {
/* the $7 pin puts "move a3,v0" before the jal and "addiu a1" into its delay slot, as the original does */
// 001921d8: moved to src/yasui/libys/message.cpp

/* ---- Tz__JmPuzzle__DrawMess ---- */


u8 *func_002766d0(void) asm("func_002766d0");
s32 func_0028b040(s32) asm("func_0028b040");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern u8 *D_0035f224 asm("D_0035f224");
extern u8 *jm_puzzle_work asm("jm_puzzle_work");
void scis_set_rect(u8 *, s16, s16, u16, u16) asm("scis_set_rect");
void gif_send_2qw(u8 *) asm("gif_send_2qw");
s32 func_0023aa58(u8 *) asm("func_0023aa58");
s32 func_0023aa78(u8 *) asm("func_0023aa78");
// Record returned by func_001aae68 (also Rc2a63a0 / Rc29dba0 in other Jiminy pages).
struct JmMsgRect { u8 pad_0x0[0x14]; s32 field_14; };
typedef char check_JmMsgRect_14[(offsetof(JmMsgRect, field_14) == 0x14) ? 1 : -1];
u8 *func_001aae68(s32) asm("func_001aae68");
s32 YS__MESSAGE__Get(s32) asm("YS__MESSAGE__Get");
void YS__MESSAGEDRAW__MESSAGEDRAW(void *, s32, s32, s32, s32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__set_line_space(void *, s32) asm("YS__MESSAGEDRAW__set_line_space");
void YS__MESSAGEDRAW__draw(void *, s32, s32, s32) asm("YS__MESSAGEDRAW__draw");
// Draws the text of a Journal puzzle page, clipped to a scissor rectangle that starts at (`a0`,
// `a1`) and runs to the right edge of the screen.
/*TARGET 002b31c0*/
void Tz__JmPuzzle__DrawMess(s32 a0, s32 a1, s32 a2) asm("Tz__JmPuzzle__DrawMess");
void Tz__JmPuzzle__DrawMess(s32 a0, s32 a1, s32 a2)
{
  u8 buf[96];
  s32 h = 15;
  u8 *p = func_002766d0() + 24;
  s32 w = func_0028b040(jiminy_list_sel);
  u16 x2 = 512 - a0;
  s32 *new_var;
  s32 n;
  s32 m;
  s32 y;
  u8 *q;
  scis_set_rect(D_0035f224 + 32, a0, a1, x2, (*((s16 *) (jm_puzzle_work + 40))) * 9);
  gif_send_2qw(D_0035f224 + 32);
  n = func_0023aa58(p);
  m = func_0023aa78(p);
  if (n)
  {
    h = n;
  }
  y = m;
  a1 -= w * m;
  q = func_001aae68(3);
  y = (y - h) - ((JmMsgRect*)q)->field_14;
  y = (y < 0) ? 0 : y;
  YS__MESSAGEDRAW__MESSAGEDRAW(buf, 3, YS__MESSAGE__Get(20298), h, 0);
  new_var = &a1;
  YS__MESSAGEDRAW__set_line_space(buf, y);
  YS__MESSAGEDRAW__draw(buf, a0, *new_var, a2);
  gif_send_2qw(D_0035f224);
}
}  // namespace n002b31c0

// 002b3318 (was src/anon/batch_w96.cpp)
namespace n002b3318 {
u8* func_002a9d68(void) asm("func_002a9d68");
u32* Tz__JmPuzzle__GetImageInfo(s32) asm("Tz__JmPuzzle__GetImageInfo");
// list_entry_by_index_checked
s32 func_002b3ac8(u32) asm("func_002b3ac8");
void Tz__JmPuzzle__HideCursor(u32) asm("Tz__JmPuzzle__HideCursor");
union EU_w96 { u32 u; u16 h; };
static inline __attribute__((always_inline)) void setbit_w96(u16* bits, u32 n) { u16* p = &bits[n >> 4]; *p |= 1 << (n & 15); }
/*TARGET 002b3318*/
// 0x002acda8: definition moved into src/anon/unit_002a99c8.cpp

s32 Tz__JmPuzzle__CheckComplete(void) asm("Tz__JmPuzzle__CheckComplete");
// 0x002acda8: definition moved into src/anon/unit_002a99c8.cpp

s32 Tz__JmPuzzle__CheckComplete(void) {
    u8* g = func_002a9d68();
    s32 ok = 1;
    u32* e = Tz__JmPuzzle__GetImageInfo(-1);  // list_entry_by_index_checked
    u8 k;
    s32 n, i;
    if (*e & 0x4000000) return 0;
    k = ((u8*)e)[2];
    n = func_002b3ac8((*e >> 27) & 1);
    for (i = 0; i < n; i++) {
        s8* slot = (s8*)(g + k * 192 + 480 + i * 4);
        if (slot[8] != i || slot[9] != 0) {
            ok = 0;
            break;
        }
    }
    if (!ok) return 0;
    setbit_w96((u16*)(g + 484), k);
    ((EU_w96*)e)->u |= 0x4000000;
    Tz__JmPuzzle__HideCursor(0);
    return 1;
}
}  // namespace n002b3318

// 002b3420 (was src/anon/batch_w3.cpp)
namespace n002b3420 {
// 0x0029e050: definition moved into src/anon/unit_0029d008.cpp

u8* Tz__JmPuzzle__GetImageInfo() asm("Tz__JmPuzzle__GetImageInfo");
// list_entry_by_index_checked
void Tz__JmNewInfo__SetPuzzlePieceFlg(u8) asm("Tz__JmNewInfo__SetPuzzlePieceFlg");
/*TARGET 002b3420*/
void jmpuzzle_set_piece_flg_current() asm("jmpuzzle_set_piece_flg_current");
void jmpuzzle_set_piece_flg_current() { Tz__JmNewInfo__SetPuzzlePieceFlg(Tz__JmPuzzle__GetImageInfo()[2]); }
}  // namespace n002b3420

