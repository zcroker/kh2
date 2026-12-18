/*
 * System overview: particle program commands for lens flares and particle forces (the "ppp" effect
 *   scripts, Ke* family).
 * What it does in the game: the effect system runs small per-part programs; this file holds the
 *   lens flare parts (loop, around, column, corona/corner, flash), each with an update, a Draw that
 *   scales its colour by the effect manager's colour scale, and a Con(structor) that sets it up, plus
 *   particle forces: homing (pppKeHmgEff), gravity point (pppKeGrvEff), hit checks against a ball or
 *   line (pppKeHitChkPxB, pppKeHitBorn) and matrix commands (pppKeMatSN, pppKeParMatR).
 * Main functions: pppKeLns*T / *TDraw / *TCon, ke_lns_*_draw_work (draw with the projection
 *   matrix).
 * Globals: ppp_cur_pobj (the current effect object), ppp_proj_matrix, ppp_part_mng, ppp_part_scale,
 *   ppp_stop, ke_lns_default_head.
 * Connections: the KeLns*_Init/_Draw base parts and sceVu0 vector maths; the matching layouts are
 *   in unit_001fb350_obj.h.
 */
// Linked unit 0x001fb350-0x001fc720 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "unit_001fb350_obj.h"

// 001fb350 (was gap)
namespace n001fb350 {
void pppKeLnsLp(u8*, u8*, u8*) asm("pppKeLnsLp");
void func_001fb350(u8* a0, u8* a1, u8* a2) asm("func_001fb350");
struct LpIn { u32 id; u8 pad_0x4[0xa]; u8 field_e; u8 field_f; u8 field_10; };
// Particle program (lens loop): runs the loop update and copies the values passed in for
// this part.
void func_001fb350(u8* pppPObj, u8* a1, u8* pppCmd) {
    pppKeLnsLp(pppPObj, a1, pppCmd);
    KeLnsLpWork* q = (KeLnsLpWork*)(pppPObj + *((PppCmd*)pppCmd)->offs + 160);
    LpIn* in = (LpIn*)a1;
    if (in->id == (u32)((PppPObj*)pppPObj)->id) {
        q->field_c0 = in->field_e << 3;
        q->field_c1 = in->field_f << 2;
        q->field_8d = in->field_10;
    }
}
}  // namespace n001fb350

// 001fb3c8 (was src/anon/batch_w1786_nsa.cpp)
namespace n001fb3c8 {
struct W1786Vn { f32 x, y, z, w; } __attribute__((aligned(16)));
struct W1786A1fb { u8 pad[0xc]; s32* p; };
// 0x001adc48: definition moved into src/anon/unit_001ada38.cpp

void pppKeLnsLpDraw(u8*, s32, void*) asm("pppKeLnsLpDraw");
void W1786_wtarget(W1786Vn*, void*, W1786Vn*) asm("_Z17sceVu0ApplyMatrixjjjj");
void sceVu0ScaleVector(void*, W1786Vn*, f32) asm("sceVu0ScaleVector");
void fullscreen_sprite_effect_draw(void*, s32, s32) asm("fullscreen_sprite_effect_draw");
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
// Draws the looping lens flare effect part, then places its glow at the part's projected
// screen position.
/*TARGET 001fb3c8*/
void pppKeLnsLpTDraw(u8* a0, s32 a1, W1786A1fb* a2) asm("pppKeLnsLpTDraw");
void pppKeLnsLpTDraw(u8* a0, s32 a1, W1786A1fb* a2) {
    pppKeLnsLpDraw(a0, a1, a2);
    u8* base = a0 + *a2->p;
    u8* pb = base + 0x150;
    u8* pa = base + 0xa0;
    W1786Vn v;
    f32 one = 1.0f;
    v.x = 0; v.y = 0; v.z = 0; v.w = one;
    W1786_wtarget(&v, ppp_cur_pobj + 0x50, &v);
    sceVu0ScaleVector(pb, &v, one / v.w);
    fullscreen_sprite_effect_draw(pa, 0, 0);
}
}  // namespace n001fb3c8

// 001fb478 (was src/anon/batch_w1761_nsa.cpp)
namespace n001fb478 {
// Built with -fno-strict-aliasing (_nsa): 001fb478 and 002e9850 reload a global after stores of other types.

struct W1761S1 { u8 pad[0x8c]; u8 b8c; u8 b8d; u8 p2[0x9c - 0x8e]; s32 w9c; u8 p3[8]; s32 wa8; u8 p4[0xc0 - 0xac]; u8 bc0; u8 bc1; };
void KeLnsLp_Init(void*) asm("KeLnsLp_Init");
extern u8 D_003590b0 asm("D_003590b0");
// Sets up the looping lens flare part and gives it the next flare id.
/*TARGET 001fb478*/
void pppKeLnsLpTCon(char* a0, s32** a1) asm("pppKeLnsLpTCon");
void pppKeLnsLpTCon(char* a0, s32** a1) {
    W1761S1* p = (W1761S1*)(a0 + *a1[3] + 0xa0);
    KeLnsLp_Init(p);
    p->w9c = 0;
    p->wa8 = 0;
    p->b8c = D_003590b0;
    p->b8d = 2;
    p->bc0 = 0;
    p->bc1 = 0;
    D_003590b0++;
}
}  // namespace n001fb478

// 001fb4e0 (was gap)
namespace n001fb4e0 {
// Particle program setup: clears two fields.
void func_001fb4e0(u8* a0, PppCmd* t) asm("func_001fb4e0");
void func_001fb4e0(u8* a0, PppCmd* t) {
    KeLnsLpWork* q = (KeLnsLpWork*)(a0 + *t->offs + 160);
    q->field_9c = 0;
    q->field_a8 = 0;
}
}  // namespace n001fb4e0

// 001fb500 (was gap)
namespace n001fb500 {
void func_001fb500(void) asm("func_001fb500");
void func_001fb500(void) {}
}  // namespace n001fb500

// 001fb508 (was src/anon/batch_w1746_nsa.cpp)
namespace n001fb508 {
struct W1746CallArg { void* obj; u32 v4; void* tbl; f32 f; void* sub; };
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void KeLnsArnd_Draw(W1746CallArg*, s32) asm("KeLnsArnd_Draw");
// Particle program (lens around): draws its work.
/*TARGET 001fb508*/
void ke_lns_arnd_draw_work(u8* o) asm("ke_lns_arnd_draw_work");
void ke_lns_arnd_draw_work(u8* o) {
    W1746CallArg a;
    a.obj = o;
    a.v4 = ((KeLnsWork*)o)->field_24;
    a.tbl = ppp_proj_matrix;
    a.f = ((KeLnsWork*)o)->field_20;
    a.sub = ((KeLnsWork*)o)->sub;
    KeLnsArnd_Draw(&a, 0);
}
}  // namespace n001fb508

// 001fb558 (was src/anon/auto80_199_queue.cpp)
namespace n001fb558 {
void ke_lns_arnd_update_shape(u32 a0, u32 a1, u32 a2) asm("_Z24ke_lns_arnd_update_shapejjj");
/*TARGET 001fb558*/
// 0x001facf8: definition moved into src/anon/unit_001fa1b8.cpp

void pppKeLnsArndT(u32 a0, u32 a1, u32 a2) asm("_Z13pppKeLnsArndTjjj");
// 0x001facf8: definition moved into src/anon/unit_001fa1b8.cpp

void pppKeLnsArndT(u32 a0, u32 pppInArg, u32 pppCmd) {
    u32 pppPObj = a0;
    u32 pppIn = pppInArg;
    u32 offs = (u32)((PppCmd*)pppCmd)->offs;
    u32 t7 = *(u32*)offs;
    u32 t7p = a0 + t7;
    KeLnsWork* keLnsWork = (KeLnsWork*)(t7p + 160);
    ke_lns_arnd_update_shape(pppPObj, pppIn, pppCmd);

    u32 t6b = ((PppPObj*)pppPObj)->id;
    u32 t7b = ((PppIn*)pppIn)->id;
    if (t7b != t6b) {
        return;
    }
    f32 f0 = ((PppIn*)pppIn)->field_c;
    keLnsWork->field_20 = f0;
}
}  // namespace n001fb558

// 001fb5b8 (was src/anon/batch_w90.cpp)
namespace n001fb5b8 {
// 0x001e2130: definition moved into src/anon/unit_001e0cb8.cpp

// 001fb5b8: scale an RGBA byte colour by the global colour multipliers.
extern u8* ppp_part_mng asm("ppp_part_mng");
void sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
// memcpy16
void ke_lns_arnd_draw_work(void*, s32, s32) asm("ke_lns_arnd_draw_work");
extern u8 ppp_part_scale[] asm("ppp_part_scale");
// Draws the "around" lens flare effect part with its color scaled by the effect
// manager's color scale.
/*TARGET 001fb5b8*/
void pppKeLnsArndTDraw(u8* base, u8* c, u8* pppCmd) asm("pppKeLnsArndTDraw");
void pppKeLnsArndTDraw(u8* base, u8* c, u8* pppCmd)
{
    base += *((PppCmd*)pppCmd)->offs;
    KeLnsWork* p = (KeLnsWork*)(base + 160);
    PppIn* in = (PppIn*)c;
    p->rgba[0] = (s32)(in->rgba[0] * ((PppMng*)ppp_part_mng)->col_scale[0]);
    p->rgba[1] = (s32)(in->rgba[1] * ((PppMng*)ppp_part_mng)->col_scale[1]);
    p->rgba[2] = (s32)(in->rgba[2] * ((PppMng*)ppp_part_mng)->col_scale[2]);
    p->rgba[3] = (s32)(in->rgba[3] * ((PppMng*)ppp_part_mng)->col_scale[3]);
    sceVu0CopyVector(p->sub, ppp_part_scale);  // memcpy16
    ke_lns_arnd_draw_work(p, 0, 0);
}
}  // namespace n001fb5b8

// 001fb698 (was src/anon/batch_w2.cpp)
namespace n001fb698 {
struct OffsetHolder { u32 pad[3]; u32* offsets; };
void KeLnsArnd_Init(u32) asm("KeLnsArnd_Init");
/*TARGET 001fb698*/
// 0x001d2648: definition moved into src/anon/unit_001d14e0.cpp

void pppKeLnsArndTCon(u32 base, OffsetHolder* h) asm("pppKeLnsArndTCon");
// 0x001d2648: definition moved into src/anon/unit_001d14e0.cpp

void pppKeLnsArndTCon(u32 base, OffsetHolder* h) {
    KeLnsArnd_Init(base + *h->offsets + 160);
}
}  // namespace n001fb698

// 001fb6c0 (was gap)
namespace n001fb6c0 {
void func_001fb6c0(void) asm("func_001fb6c0");
void func_001fb6c0(void) {}
}  // namespace n001fb6c0

// 001fb6c8 (was src/anon/batch_w1753_nsa.cpp)
namespace n001fb6c8 {
struct W1753Obj { u8 pad[48]; u8 m30[16]; f32 f40; f32 f44; u32 w48; };
struct W1753Rec { u32 p; u32 v; void* fn; f32 b; f32 a; void* q; };
void KeLnsClm_Draw(W1753Rec*, u32) asm("KeLnsClm_Draw");
extern u8 ppp_proj_matrix asm("ppp_proj_matrix");
/*TARGET 001fb6c8*/
// Needs -fno-strict-aliasing for the original store order.
void ke_lns_clm_draw_work(W1753Obj* o) asm("ke_lns_clm_draw_work");
// Needs -fno-strict-aliasing for the original store order.
void ke_lns_clm_draw_work(W1753Obj* o) {
    W1753Rec r;
    r.a = o->f40;
    r.p = (u32)o;
    r.v = o->w48;
    r.b = o->f44;
    r.fn = &ppp_proj_matrix;
    r.q = o->m30;
    KeLnsClm_Draw(&r, 0);
}
}  // namespace n001fb6c8

// 001fb720 (was src/anon/batch_wcx2.cpp)
namespace n001fb720 {
// 0x00123c20: definition moved into src/anon/unit_00123990.cpp

// ---- 001fb720
void pppKeLnsClm(u8*, u8*, u8*) asm("pppKeLnsClm");
union UH_001fb720 { u16 h; f32 f; };
// Effect part: runs the lens column effect and its timed part.
/*TARGET 001fb720*/
void pppKeLnsClmT(u8* pppPObj, u8* pppIn, u8* pppCmd) asm("pppKeLnsClmT");
void pppKeLnsClmT(u8* pppPObj, u8* pppIn, u8* pppCmd) {
    KeLnsClmWork* q = (KeLnsClmWork*)(pppPObj + *((PppCmd*)pppCmd)->offs + 160);
    pppKeLnsClm(pppPObj, pppIn, pppCmd);
    if (((PppIn*)pppIn)->id == ((PppPObj*)pppPObj)->id) {
        q->field_44 = ((PppIn*)pppIn)->field_c;
        q->field_40 = ((UH_001fb720*)(pppIn + 20))->h;
    }
}
}  // namespace n001fb720

// 001fb790 (was src/anon/batch_w91.cpp)
namespace n001fb790 {
extern u8* ppp_part_mng asm("ppp_part_mng");
// 0x001f6778: definition moved into src/anon/unit_001f6298.cpp

// --- 001fb790
// Sets the RGBA bytes of a node from 0..255 inputs scaled by the global colour.
extern f32 ppp_part_scale[] asm("ppp_part_scale");
void sceVu0CopyVector(u8*, f32*) asm("sceVu0CopyVector");
// memcpy16
void ke_lns_clm_draw_work(u8*, u32, u32) asm("ke_lns_clm_draw_work");
// Particle program (lens column draw): sets its colour from the input scaled by the
// global colour scale.
/*TARGET 001fb790*/
void pppKeLnsClmTDraw(u8* base, PppIn* c, PppCmd* pppCmd) asm("pppKeLnsClmTDraw");
void pppKeLnsClmTDraw(u8* base, PppIn* c, PppCmd* pppCmd) {
    KeLnsClmWork* s = (KeLnsClmWork*)(base + *pppCmd->offs + 160);
    PppIn* in = c;
    s->rgba[0] = (s32)(in->rgba[0] * ((PppMng*)ppp_part_mng)->col_scale[0]);
    s->rgba[1] = (s32)(in->rgba[1] * ((PppMng*)ppp_part_mng)->col_scale[1]);
    s->rgba[2] = (s32)(in->rgba[2] * ((PppMng*)ppp_part_mng)->col_scale[2]);
    s->rgba[3] = (s32)(in->rgba[3] * ((PppMng*)ppp_part_mng)->col_scale[3]);
    sceVu0CopyVector(s->vec, ppp_part_scale);  // memcpy16
    ke_lns_clm_draw_work((u8*)s, 0, 0);
}
}  // namespace n001fb790

// 001fb870 (was src/anon/batch_w20.cpp)
namespace n001fb870 {
void KeLnsClm_Init(u8*) asm("KeLnsClm_Init");
/*TARGET 001fb870*/
// 0x001ddc48: definition moved into src/anon/unit_001dd920.cpp

void pppKeLnsClmTCon(u8* a, PppCmd* b) asm("pppKeLnsClmTCon");
// 0x001ddc48: definition moved into src/anon/unit_001dd920.cpp

void pppKeLnsClmTCon(u8* a, PppCmd* b) {
    KeLnsClmWork* s = (KeLnsClmWork*)(a + *b->offs + 160);
    KeLnsClm_Init((u8*)s);
    s->field_8 = 4;
}
}  // namespace n001fb870

// 001fb8b0 (was gap)
namespace n001fb8b0 {
void func_001fb8b0(void) asm("func_001fb8b0");
void func_001fb8b0(void) {}
}  // namespace n001fb8b0

// 001fb8b8 (was src/anon/batch_w1764_nsa.cpp)
namespace n001fb8b8 {
struct W1764Arg { void* a; u32 b; void* c; f32 d; s16 x, y; void* e; };
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void KeLnsCrn_Draw(W1764Arg*, s32) asm("KeLnsCrn_Draw");
/*TARGET 001fb8b8*/
// 001ad158: moved to src/anon/unit_001abb28.cpp

void ke_lns_crn_draw_work(u8* o) asm("ke_lns_crn_draw_work");
// 001ad158: moved to src/anon/unit_001abb28.cpp

void ke_lns_crn_draw_work(u8* o) {
    W1764Arg s;
    s.a = o;
    KeLnsWork* w = (KeLnsWork*)o;
    s.b = w->field_24;
    s.c = ppp_proj_matrix;
    s.d = w->field_20;
    s.x = (s16)w->field_28;
    s.y = (s16)w->field_2c;
    s.e = w->sub;
    KeLnsCrn_Draw(&s, 0);
}
}  // namespace n001fb8b8

// 001fb928 (was src/anon/batch_w64.cpp)
namespace n001fb928 {
// 0x001ddb78: definition moved into src/anon/unit_001dd920.cpp

// ---------------------------------------------------------------------------
union Word1fb928 { f32 f; u16 h[2]; u32 w; };
void ke_lns_crn_update_shape(u8*, u32*, u8*) asm("ke_lns_crn_update_shape");
// Particle program (lens corona): updates its shape and copies the values passed in for
// this part.
/*TARGET 001fb928*/
void pppKeLnsCrnT(u8* p, u32* q, u8* r) asm("pppKeLnsCrnT");
void pppKeLnsCrnT(u8* p, u32* q, u8* r) {
    Word1fb928* d = (Word1fb928*)(p + *((PppCmd*)r)->offs + 160);
    ke_lns_crn_update_shape(p, q, r);
    Word1fb928* s = (Word1fb928*)q;
    if (s[0].w == (u32)((PppPObj*)p)->id) {
        d[8].f = s[3].f;
        d[10].f = s[4].h[0];
        d[11].f = s[4].h[1];
    }
}
}  // namespace n001fb928

// 001fb9a8 (was src/anon/batch_w76.cpp)
namespace n001fb9a8 {
extern u8* ppp_part_mng asm("ppp_part_mng");
// 0x001f6b68: definition moved into src/anon/unit_001f6b68.cpp

extern u8 ppp_part_scale[] asm("ppp_part_scale");
void sceVu0CopyVector(u8*, void*) asm("sceVu0CopyVector");
// memcpy16
void ke_lns_crn_draw_work(u8*, s32, s32) asm("ke_lns_crn_draw_work");
// Draws the corner lens flare effect part with its color scaled by the effect manager's
// color scale.
/*TARGET 001fb9a8*/
void pppKeLnsCrnTDraw(u8* base, u8* in, u8* desc) asm("pppKeLnsCrnTDraw");
void pppKeLnsCrnTDraw(u8* base, u8* in, u8* desc)
{
    u8* p = base + *((PppCmd*)desc)->offs;
    KeLnsWork* q = (KeLnsWork*)(p + 160);
    PppIn* c = (PppIn*)in;
    q->rgba[0] = (s32)(c->rgba[0] * ((PppMng*)ppp_part_mng)->col_scale[0]);
    q->rgba[1] = (s32)(c->rgba[1] * ((PppMng*)ppp_part_mng)->col_scale[1]);
    q->rgba[2] = (s32)(c->rgba[2] * ((PppMng*)ppp_part_mng)->col_scale[2]);
    q->rgba[3] = (s32)(c->rgba[3] * ((PppMng*)ppp_part_mng)->col_scale[3]);
    sceVu0CopyVector(q->sub, ppp_part_scale);  // memcpy16
    ke_lns_crn_draw_work((u8*)q, 0, 0);
}
}  // namespace n001fb9a8

// 001fba88 (was src/anon/batch_w3.cpp)
namespace n001fba88 {
// 0x001da3d8: definition moved into src/anon/unit_001d9d00.cpp

void KeLnsCrn_Init(u32) asm("KeLnsCrn_Init");
/*TARGET 001fba88*/
void pppKeLnsCrnTCon(u32 base, const u32* info) asm("pppKeLnsCrnTCon");
void pppKeLnsCrnTCon(u32 base, const u32* info) { KeLnsCrn_Init(base + *((const PppCmd*)info)->offs + 160); }
}  // namespace n001fba88

// 001fbab0 (was gap)
namespace n001fbab0 {
void func_001fbab0(void) asm("func_001fbab0");
void func_001fbab0(void) {}
}  // namespace n001fbab0

// 001fbab8 (was src/anon/sweep_001fbab8_nsa.cpp)
namespace n001fbab8 {
struct Arg2 { void* a; s32 b; void* c; f32 d; s16 e; u16 f; void* g; };
extern u8 ppp_proj_matrix asm("ppp_proj_matrix");
void KeLnsFls_Draw(Arg2*, s32) asm("KeLnsFls_Draw");
struct T2 { u8 pad[0x20]; f32 f20; s32 w24; f32 f28; u16 h2c; };
// Draws the lens flare work with the projection matrix.
/*TARGET 001fbab8*/
void ke_lns_fls_draw_work(T2* a0) asm("ke_lns_fls_draw_work");
void ke_lns_fls_draw_work(T2* a0) {
    Arg2 s;
    s.b = a0->w24;
    s.d = a0->f20;
    s.e = (s32)a0->f28;
    s.f = a0->h2c;
    s.c = &ppp_proj_matrix;
    s.g = (char*)a0 + 16;
    s.a = a0;
    KeLnsFls_Draw(&s, 0);
}
}  // namespace n001fbab8

// 001fbb20 (was src/anon/batch_w38.cpp)
namespace n001fbb20 {
// Bitfield members carry the struct's alias set, so these loads stay after
// the float stores as in the original.
struct Out1fbb20 { u8 pad[32]; f32 f32_; u32 f36; f32 f40; u16 f44; };
struct In1fbb20 { u32 id; u8 pad[8]; f32 f12; u16 f16 : 16; u16 f18 : 16; };
void ke_lns_fls_update_shape(u8*, In1fbb20*, u8*) asm("ke_lns_fls_update_shape");
// Particle program (lens flash): updates its shape and copies the values passed in for
// this part.
/*TARGET 001fbb20*/
void pppKeLnsFlsT(u8* p, In1fbb20* q, u8* r) asm("pppKeLnsFlsT");
void pppKeLnsFlsT(u8* p, In1fbb20* q, u8* r) {
    Out1fbb20* d = (Out1fbb20*)(p + *((PppCmd*)r)->offs + 160);
    ke_lns_fls_update_shape(p, q, r);
    if (q->id == (u32)((PppPObj*)p)->id) {
        d->f32_ = q->f12;
        d->f40 = q->f16;
        d->f44 = q->f18;
    }
}
}  // namespace n001fbb20

// 001fbb98 (was src/anon/batch_w77.cpp)
namespace n001fbb98 {
extern u8* ppp_part_mng asm("ppp_part_mng");
extern u8 ppp_part_scale asm("ppp_part_scale");
void sceVu0CopyVector(u8*, void*) asm("sceVu0CopyVector");
// memcpy16
void ke_lns_fls_draw_work(u8*, s32, s32) asm("ke_lns_fls_draw_work");
// Draws the lens flare effect part with its color scaled by the effect manager's color
// scale.
/*TARGET 001fbb98*/
void pppKeLnsFlsTDraw(u8* a, u8* col, u8* c) asm("pppKeLnsFlsTDraw");
void pppKeLnsFlsTDraw(u8* a, u8* col, u8* c)
{
    u8* d = a + *((PppCmd*)c)->offs;
    KeLnsWork* s = (KeLnsWork*)(d + 160);
    PppIn* in = (PppIn*)col;
    s->rgba[0] = (s32)(in->rgba[0] * ((PppMng*)ppp_part_mng)->col_scale[0]);
    s->rgba[1] = (s32)(in->rgba[1] * ((PppMng*)ppp_part_mng)->col_scale[1]);
    s->rgba[2] = (s32)(in->rgba[2] * ((PppMng*)ppp_part_mng)->col_scale[2]);
    s->rgba[3] = (s32)(in->rgba[3] * ((PppMng*)ppp_part_mng)->col_scale[3]);
    sceVu0CopyVector(s->sub, &ppp_part_scale);  // memcpy16
    ke_lns_fls_draw_work((u8*)s, 0, 0);
}
}  // namespace n001fbb98

// 001fbc78 (was src/anon/batch_w4.cpp)
namespace n001fbc78 {
void KeLnsFls_Init(void*) asm("KeLnsFls_Init");
/*TARGET 001fbc78*/
// 0x001fa928: definition moved into src/anon/unit_001fa1b8.cpp

void pppKeLnsFlsTCon(u8* p, PppCmd* q) asm("pppKeLnsFlsTCon");
// 0x001fa928: definition moved into src/anon/unit_001fa1b8.cpp

void pppKeLnsFlsTCon(u8* p, PppCmd* q) {
    KeLnsFls_Init(p + *q->offs + 160);
}
}  // namespace n001fbc78

// 001fbca0 (was gap)
namespace n001fbca0 {
void func_001fbca0(void) asm("func_001fbca0");
void func_001fbca0(void) {}
}  // namespace n001fbca0

// 001fbca8 (was gap)
// shared by the functions below (was copied into each namespace)
struct In;
struct In { s32 id; f32 a, b; };

namespace n001fbca8 {
struct V { f32 x, y; };
extern u32 ppp_stop asm("ppp_stop");
extern u8* ppp_part_mng asm("ppp_part_mng");
// Effect program: adds offsets to a 2D value on the start frame and adds the value to
// the work.
void func_001fbca8(u8* a0, In* in, u8* t) asm("func_001fbca8");
void func_001fbca8(u8* a0, In* in, u8* t) {
    if (ppp_stop) return;
    if (((PppMng*)ppp_part_mng)->flags & 0xff0000ff00ULL) return;
    s32* off = ((PppCmd*)t)->offs;
    V* pa = (V*)(a0 + off[0] + 160);
    KeLnsLpWork* pb = (KeLnsLpWork*)(a0 + off[1] + 160);
    PppPObj* o = (PppPObj*)a0;
    if (o->id == in->id) {
        pa->x += in->a;
        pa->y += in->b;
        if (o->id == 0 && o->field_9d == 0) return;
    }
    pb->field_9c_f += pa->x;
    pb->field_a8_f += pa->y;
}
}  // namespace n001fbca8

// 001fbd60 (was gap)
namespace n001fbd60 {
void func_001fbd60(u8* a0, u8* t) asm("func_001fbd60");
void func_001fbd60(u8* a0, u8* t) {
    Work_fbd60* q = (Work_fbd60*)(a0 + *((PppCmd*)t)->offs + 160);
    q->field_0 = 0;
    q->field_4 = 0;
}
}  // namespace n001fbd60

// 001fbd78 (was src/anon/batch_w1983_nsa.cpp)
namespace n001fbd78 {
struct V4_w1983 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Sub_w1983 { f32 f0; char* p4; };
struct Tbl_w1983 { s32 o0; s32 o4; s32 o8; };
struct A0_w1983 { char pad[0xc]; s32 id; char pad2[0x9d - 0x10]; u8 b9d; };
struct A1_w1983 { s32 id; f32 f4; s32 idx; s32 off; };
struct A2_w1983 { char pad[0xc]; Tbl_w1983* t; };
struct Ent_w1983 { s32 a; char* p; s32 c, d; };
struct G_w1983 { char pad[0x80]; Ent_w1983* e; char pad2[0xa8 - 0x84]; u64 fl; };
s32 KeVu0RndI(void) asm("KeVu0RndI");
void KeVu0CopyVecXYZ(void*, void*) asm("KeVu0CopyVecXYZ");
f32 vec3_length(void*) asm("vec3_length");
void sceVu0Normalize(void*, void*) asm("sceVu0Normalize");
void sceVu0InterVector(void*, void*, void*, f32) asm("sceVu0InterVector");
void sceVu0AddVector(void*, void*, void*) asm("sceVu0AddVector");
void sceVu0SubVector(void*, void*, void*) asm("sceVu0SubVector");
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
void sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
extern char ke_lns_default_head[] asm("ke_lns_default_head");
extern G_w1983* ppp_part_mng asm("ppp_part_mng");
extern s32 ppp_stop asm("ppp_stop");
// Particle program: homing effect. Each particle steers toward its target position, with
// some random spread, at a speed set by the program parameters.
/*TARGET 001fbd78*/
void pppKeHmgEff(A0_w1983* a0, A1_w1983* a1, A2_w1983* a2) asm("pppKeHmgEff");
void pppKeHmgEff(A0_w1983* a0, A1_w1983* a1, A2_w1983* a2) {
    V4_w1983 v;
    struct { s64 a, b; } r;
    V4_w1983 u;
    Sub_w1983* s = (Sub_w1983*)((char*)a0 + a2->t->o8 + 0xa0);
    if (a0->id == a1->id) {
        s32 idx;
        char* p;
        s->f0 = a1->f4;
        idx = a1->idx;
        if (idx != -1) {
            p = ppp_part_mng->e[idx].p + a1->off + 0xa0;
        } else {
            p = ke_lns_default_head;
        }
        s->p4 = p;
        if (a0->id == 0 && a0->b9d == 0) return;
    }
    if (ppp_stop != 0) return;
    if (ppp_part_mng->fl & 0xFF0000FF00ULL) return;
    if (s->p4 == ke_lns_default_head) return;
    {
        Tbl_w1983* t = a2->t;
        char* p2 = (char*)a0 + t->o4 + 0xa0;
        sceVu0SubVector(&v, s->p4, (char*)a0 + t->o0 + 0xa0);
        sceVu0Normalize(&v, &v);
        sceVu0CopyVector(&u, p2);
        f32 len = vec3_length(&u);
        sceVu0Normalize(&u, &u);
        sceVu0AddVector(&r, &u, &v);
        if (r.a == 0 && r.b == 0) {
            (&v.x)[KeVu0RndI() % 3] += 0.05f;
        }
        sceVu0InterVector(&v, &v, &u, s->f0);
        sceVu0Normalize(&v, &v);
        sceVu0ScaleVector(&v, &v, len);
        KeVu0CopyVecXYZ(p2, &v);
    }
}
}  // namespace n001fbd78

// 001fbf68 (was gap)
namespace n001fbf68 {
void func_001fbf68(void) asm("func_001fbf68");
void func_001fbf68(void) {}
}  // namespace n001fbf68

// 001fbf70 (was gap)
namespace n001fbf70 {
struct V { f32 x, y; u8* p; };
// Particle step: when the id matches, stores the two values and the target in the work data.
void func_001fbf70(u8* a0, In* in, u8* t) asm("func_001fbf70");
void func_001fbf70(u8* a0, In* in, u8* t) {
    if (((PppPObj*)a0)->id != in->id) return;
    Work_fbf70* v = (Work_fbf70*)(a0 + ((PppCmd*)t)->offs[1] + 160);
    v->field_0 = in->a;
    v->field_4 = in->b;
    v->target = a0 + ((PppCmd*)t)->offs[0] + 160;
}
}  // namespace n001fbf70

// 001fbfc0 (was gap)
namespace n001fbfc0 {
void func_001fbfc0(u8* a0, u8* t) asm("func_001fbfc0");
void func_001fbfc0(u8* a0, u8* t) {
    Work_fbf70* q = (Work_fbf70*)(a0 + ((PppCmd*)t)->offs[1] + 160);
    q->field_8 = 0;
}
}  // namespace n001fbfc0

// 001fbfd8 (was src/anon/batch_w276.cpp)
namespace n001fbfd8 {
struct XC { s32 o0; s32 o4; s32 o8; };
struct X { u8 pad[12]; s32 c; };
struct K { s32 id; s32 idx; s32 off; };
struct S { f32 f0; f32 f4; u8* p8; };
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern s32 ppp_stop asm("ppp_stop");
void sceVu0SubVector(void*, void*, void*) asm("sceVu0SubVector");
// vec4_sub
f32 vec3_length(void*) asm("vec3_length");
// vec3_length
void sceVu0Normalize(void*, void*) asm("sceVu0Normalize");
// vec4_normalize
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void vec3_dst_add(void*, void*, void*) asm("vec3_dst_add");
// Particle program "KeGrvEff": pulls particles toward a gravity point by distance.
/*TARGET 001fbfd8*/
void pppKeGrvEff(u8* a, K* k, X* x) asm("pppKeGrvEff");
void pppKeGrvEff(u8* a, K* k, X* x) {
    u8 buf[16];
    S** slot = (S**)(a + ((XC*)x->c)->o8 + 160);
    if (((PppPObj*)a)->id == k->id) {
        s32 i = k->idx;
        S* v;
        if (i != -1) v = (S*)(*(u8**)(ppp_part_mng->tbl + i * 16 + 4) + k->off + 160);
        else v = (S*)ke_lns_default_head;
        *(s32*)slot = (s32)v;
        if (((PppPObj*)a)->id == 0 && ((PppPObj*)a)->field_9d == 0) return;
    }
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    S* s = *slot;
    if (s == (S*)ke_lns_default_head) return;
    XC* c = (XC*)x->c;
    u8* d = a + c->o4 + 160;
    sceVu0SubVector(buf, s->p8, a + c->o0 + 160);  // vec4_sub
    f32 len = vec3_length(buf);  // vec3_length
    sceVu0Normalize(buf, buf);  // vec4_normalize
    if (len < s->f0) {
        sceVu0ScaleVector(buf, buf, (1.0f - len / s->f0) * s->f4);  // vec_scale_by_f12
        vec3_dst_add(d, d, buf);
    }
}
}  // namespace n001fbfd8

// 001fc150 (was gap)
namespace n001fc150 {
void func_001fc150(void) asm("func_001fc150");
void func_001fc150(void) {}
}  // namespace n001fc150

// 001fc158 (was gap)
namespace n001fc158 {
struct In { s32 id; f32 a; };
// Particle step: when the id matches, points the work data at its target and stores the settings.
void func_001fc158(u8* a0, In* in, u8* t) asm("func_001fc158");
void func_001fc158(u8* a0, In* in, u8* t) {
    if (((PppPObj*)a0)->id != in->id) return;
    s32* off = ((PppCmd*)t)->offs;
    Work_fc158* q = (Work_fc158*)(a0 + off[1] + 160);
    q->target = a0 + off[0] + 160;
    q->field_0 = in->a;
}
}  // namespace n001fc158

// 001fc198 (was gap)
namespace n001fc198 {
void func_001fc198(void) asm("func_001fc198");
void func_001fc198(void) {}
}  // namespace n001fc198

// 001fc1a0 (was src/anon/batch_wcx2.cpp)
namespace n001fc1a0 {
// 0x001b7c80: definition moved into src/anon/unit_001b6a50.cpp

struct Gs100 { u8 pad[128]; u8* tab; u8 pad2[36]; u64 st; };
struct Idx100 { s32 f0; s32 f4; s32 f8; };
struct Ctx100 { u8 pad[12]; Idx100* idx; };
struct Req100 { s32 id; s32 snd; s32 off; u8 on; };
extern s32 ppp_stop asm("ppp_stop");
extern Gs100* ppp_part_mng asm("ppp_part_mng");
u8* pppCreatePObject(Gs100*, u8*) asm("pppCreatePObject");
void KeVu0CopyVecXYZ(u8*, u8*) asm("KeVu0CopyVecXYZ");
/*TARGET 001fc1a0*/
// vec3_copy
void pppKeHitBorn(u8* o, Req100* r, Ctx100* c) asm("pppKeHitBorn");
// vec3_copy
void pppKeHitBorn(u8* o, Req100* r, Ctx100* c)
{
    u8* sa = o + c->idx->f8 + 160;
    if (*sa & 2) return;
    if (((PppPObj*)o)->id == r->id) {
        if (r->on) *sa |= 1;
        else *sa &= ~1;
    }
    if (ppp_stop) return;
    if (ppp_part_mng->st & 0xff0000ff00ULL) return;
    u8* sb = o + c->idx->f4 + 160;
    u8 en = sb[16] & 1;
    if (!en) return;
    if (r->snd == -1) return;
    u8* w = 0;
    u8* q = ppp_part_mng->tab + r->snd * 16;
    if (q) {
        w = pppCreatePObject(ppp_part_mng, q);
        ((PppPObj*)w)->owner_p = o;
    }
    u8* sc = o + c->idx->f0 + 160;
    u8* dst = w + r->off + 160;
    u8 hit = *sa & 1;
    if (!hit) {
        *sa |= 2;
        sc = sb;
    }
    KeVu0CopyVecXYZ(dst, sc);  // vec3_copy
}
}  // namespace n001fc1a0

// 001fc308 (was gap)
namespace n001fc308 {
void func_001fc308(u8* a0, PppCmd* t) asm("func_001fc308");
void func_001fc308(u8* a0, PppCmd* t) {
    u8* q = a0 + t->offs[2] + 160;
    q[0] = 0;
}
}  // namespace n001fc308

// 001fc320 (was src/anon/batch_w317.cpp)
namespace n001fc320 {
union W317YM { u8* p; u8 c; };
struct W317OF { s32 o0; s32 o4; s32 o8; };
struct W317Q { u8 pad[12]; W317OF* of; };
struct W317P { s32 a; s32 k; s32 off; u8 flag; };
struct W317Y { f32 f; W317YM m4; };
struct W317X { f32 v[4]; u8 flags; u8 pad[3]; u32 y; };
struct W317E16 { s32 a; s32 b; s32 c; s32 d; };
struct W317L { f32 a[4]; f32 b[4]; f32 t; f32 u; f32 pad[2]; f32 c[4]; };
extern u8* ppp_part_mng asm("ppp_part_mng");
extern s32 ppp_stop asm("ppp_stop");
extern W317Y ke_lns_default_head asm("ke_lns_default_head");
void sceVu0SubVector(void*, void*, void*) asm("sceVu0SubVector");
// vec4_sub
void sceVu0CopyVector(void*, void*) asm("sceVu0CopyVector");
// memcpy16
s32 KeVu0ItrsBallLine(void*) asm("KeVu0ItrsBallLine");
void sceVu0ScaleVector(void*, void*, f32) asm("sceVu0ScaleVector");
// vec_scale_by_f12
void sceVu0AddVector(void*, void*, void*) asm("sceVu0AddVector");
// vec4_add
void KeVu0SubVecXYZ(void*, void*, void*) asm("KeVu0SubVecXYZ");
// Particle program: hit check of a particle against a ball or line shape; when a
// particle hits, it is pushed out along the hit normal and its flags are updated.
/*TARGET 001fc320*/
void pppKeHitChkPxB(u8* self, W317P* p, W317Q* q) asm("pppKeHitChkPxB");
void pppKeHitChkPxB(u8* self, W317P* p, W317Q* q) {
    W317X* x = (W317X*)(self + q->of->o8 + 160);
    W317L l;
    u8 fl = x->flags;
    bool b = fl & 1;
    if (b) return;
    if (((PppPObj*)self)->id == p->a) {
        s32 k = p->k;
        W317Y* y;
        if (k != -1) y = (W317Y*)(((W317E16*)((PppMng*)ppp_part_mng)->tbl)[k].b + p->off + 160);
        else y = &ke_lns_default_head;
        x->y = (u32)y;
        if (p->flag) x->flags = fl | 2;
        if (((PppPObj*)self)->id == 0) { if (((PppPObj*)self)->field_9d == 0) return; }
    }
    if (ppp_stop) return;
    if (((PppMng*)ppp_part_mng)->flags & 0xff0000ff00ULL) return;
    W317Y* y = (W317Y*)x->y;
    if (y == &ke_lns_default_head) return;
    f32 f = y->f;
    u8* s4 = self + q->of->o0 + 160;
    u8* s3 = self + q->of->o4 + 160;
    if (f == 0.0f) return;
    l.t = f;
    sceVu0SubVector(&l, s4, y->m4.p);  // vec4_sub
    sceVu0CopyVector(l.b, s3);  // memcpy16
    if (!KeVu0ItrsBallLine(&l)) return;
    f32 u = l.u;
    if (u < 0.0f) return;
    if (1.0f < u) return;
    x->flags |= 1;
    sceVu0ScaleVector(l.c, l.b, u);  // vec_scale_by_f12
    sceVu0AddVector(l.c, l.c, &l);  // vec4_add
    sceVu0AddVector(x, ((W317Y*)x->y)->m4.p, l.c);  // vec4_add
    if (x->flags & 2) {
        KeVu0SubVecXYZ(s3, x, s4);
        ((PppPObj*)self)->id = 0xffff0000;
    }
}
}  // namespace n001fc320

// 001fc530 (was gap)
namespace n001fc530 {
// Particle program setup: clears a field and sets the scale to 1.
void func_001fc530(u8* a0, u8* t) asm("func_001fc530");
void func_001fc530(u8* a0, u8* t) {
    Work_fc530* q = (Work_fc530*)(a0 + ((PppCmd*)t)->offs[2] + 160);
    q->field_10 = 0;
    q->field_c = 1.0f;
}
}  // namespace n001fc530

// 001fc558 (was gap)
namespace n001fc558 {
struct In { s32 id; f32 a, b, c; };
// Particle step: when the id matches, stores the three values in the work data.
void func_001fc558(u8* pppPObj, In* in, PppCmd* t) asm("func_001fc558");
void func_001fc558(u8* pppPObj, In* in, PppCmd* t) {
    if (((PppPObj*)pppPObj)->id != in->id) return;
    f32* v = (f32*)(pppPObj + *t->offs + 160);
    v[0] = in->a;
    v[1] = in->b;
    v[2] = in->c;
}
}  // namespace n001fc558

// 001fc598 (was gap)
namespace n001fc598 {
void func_001fc598(u8* a0, u8* t) asm("func_001fc598");
void func_001fc598(u8* a0, u8* t) {
    Work_fc598* q = (Work_fc598*)(a0 + *((PppCmd*)t)->offs + 160);
    q->field_c = 1.0f;
}
}  // namespace n001fc598

// 001fc5b8 (was src/anon/batch_w2370_nsa.c)
namespace n001fc5b8 {
typedef unsigned int u128_w2370 __attribute__((mode(TI)));
typedef struct { s32 x, y, z; } PVec_w2370;
typedef PVec_w2370 PVec8_w2370 __attribute__((aligned(8)));
typedef struct {
    u8 pad[0x40];
    u8 work[0x30];       /* 0x40 */
    u128_w2370 m70;      /* 0x70 */
    PVec8_w2370 pos;     /* 0x80 */
} PartEnt_w2370;
typedef struct { u8 pad[0xc]; s32* offs; } PartCmd_w2370;
extern PartEnt_w2370* D_01d9ea94 asm("D_01d9ea94");
extern u128_w2370 D_0035da80 asm("D_0035da80");
void pppGetRotMatrixXYZ(void*, PVec_w2370*) asm("pppGetRotMatrixXYZ");
/*TARGET 001fc5b8*/
/* Moves entry 0 to entry 1's position, passing the move delta on. */
void pppKeMatSN(u8* base, s32 a1, PartCmd_w2370* cmd) asm("pppKeMatSN");
/* Moves entry 0 to entry 1's position, passing the move delta on. */
void pppKeMatSN(u8* base, s32 a1, PartCmd_w2370* cmd) {
    s32* o = cmd->offs;
    PartEnt_w2370* e;
    PVec_w2370* to;
    s32 x, y, z;
    PVec8_w2370 d;
    e = (PartEnt_w2370*)(base + o[0] + 0xa0);
    to = (PVec_w2370*)(base + o[1] + 0xa0);
    D_01d9ea94 = e;
    *(u64*)&d = *(u64*)&e->pos; d.z = e->pos.z;
    x = to->x; y = to->y; z = to->z;
    d.x -= x; d.y -= y; d.z -= z;
    e->pos.x = x; e->pos.y = y; e->pos.z = z;
    pppGetRotMatrixXYZ(e->work, (PVec_w2370*)&d);
    e->m70 = D_0035da80;
}
}  // namespace n001fc5b8

// 001fc658 (was gap)
namespace n001fc658 {
void func_001fc658(u8* a0, u8* t) asm("func_001fc658");
void func_001fc658(u8* a0, u8* t) {
    Work_fc658* q = (Work_fc658*)(a0 + *((PppCmd*)t)->offs + 160);
    q->field_80 = 0;
    q->field_84 = 0;
    q->field_88 = 0;
}
}  // namespace n001fc658

// 001fc678 (was src/anon/auto80_199_queue.cpp)
namespace n001fc678 {
// Particle command: normalizes the owner's three axis vectors, transforms its position
// by the current matrix and multiplies the current matrix by the axes (rotates the
// effect to match its owner).
/*TARGET 001fc678*/
void pppKeParMatR(PppPObj* pppPObj) asm("_Z12pppKeParMatRj");
void pppKeParMatR(PppPObj* pppPObj) {
    u32 buf[20];
    u32* gp = (u32*)0x01da0000;
    u32 s0 = (u32)pppPObj->owner_p;
    u32 s2 = s0 + 16;
    u32 s3 = (u32)buf + 64;

    sceVu0Normalize((u32)buf, s2);  // vec4_normalize
    sceVu0Normalize((u32)buf + 16, s0 + 32);  // vec4_normalize
    u32 a0c = (u32)buf + 32;
    u32 a1c = s0 + 48;
    s0 = a1c;
    sceVu0Normalize(a0c, a1c);  // vec4_normalize

    u32 t6 = gp[-1606];
    sceVu0ApplyMatrix(s3, s2, t6 + 64);

    u32 t4 = gp[-1606] + 16;
    sceVu0MulMatrix(t4, (u32)buf, t4);

    u32 t5 = gp[-1606] + 64;
    sceVu0CopyVector(t5, s3);  // memcpy16
}
}  // namespace n001fc678

