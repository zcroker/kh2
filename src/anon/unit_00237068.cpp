/*
 * System overview: menu sprites with groups, rotation and fades (YI::SPRITE).
 * What it does in the game: a YI sprite shows a 2D picture from sprite data with a group (frame
 *   range), position, rotation (Euler angles turned into a matrix) and a fade that moves in or out
 *   over time.
 * Main functions: the YI::SPRITE constructors (YI__SPRITE__Init), yi_sprite_attach_data,
 *   yi_sprite_select_group and YI__SPRITE__SetGroup, YI__SPRITE__SetRotate and yi_sprite_set_rot_y,
 *   YI__SPRITE__Control (fade step), and the entry move helper.
 * Globals: yi_sprite_vtable, dk_vsync_frame_time.
 * Connections: the YI images (unit_00236180.cpp) that hold the textures.
 * Struct layouts: src/anon/unit_00237068_structs.hpp.
 */
// Linked unit 0x00237068-0x00237d38: YI::SPRITE (gap functions written here).
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "unit_00237068_structs.hpp"

// 00237068 (was src/anon/batch_w247.cpp)
// shared by the functions below (was copied into each namespace)
struct Sub6_247;
struct Obj237;
struct E237;
struct Sub6_247 { u32 a, b, c, d, e, f; };
struct Obj237 {
    u32 vt; u32 f4, f8, f12;
    u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, b6:1;
    u32 f20, f24, f28, f32, f36, f40, f44, f48, f52, f56, f60, f64, f68, f72, f76;
    Sub6_247 s;
    u32 g[14];
};
// --- 00237508
struct E237 { s32 a, b, c, d, e; };

namespace n00237068 {
extern u8 yi_sprite_vtable asm("yi_sprite_vtable");
/*TARGET 00237068*/
// Constructor: vtable, clear every field and seven flag bits.
void YI__SPRITE__Init(Obj237* o) asm("YI__SPRITE__Init");
// Constructor: vtable, clear every field and seven flag bits.
void YI__SPRITE__Init(Obj237* o)
{
    o->s.a = 0;
    o->vt = (u32)&yi_sprite_vtable;
    Sub6_247* s = &o->s;
    s->b = 0; s->c = 0; s->d = 0; s->e = 0; s->f = 0;
    o->f4 = 0; o->f8 = 0; o->f12 = 0;
    o->b0 = 0; o->b1 = 0; o->b2 = 0; o->b3 = 0; o->b4 = 0; o->b5 = 0; o->b6 = 0;
    o->f20 = 0; o->f24 = 0; o->f28 = 0; o->f32 = 0; o->f36 = 0; o->f40 = 0; o->f44 = 0;
    o->f52 = 0; o->f56 = 0; o->f60 = 0; o->f64 = 0; o->f68 = 0; o->f72 = 0; o->f76 = 0;
    o->g[0] = 0; o->g[1] = 0; o->g[2] = 0; o->g[3] = 0; o->g[4] = 0; o->g[5] = 0; o->g[6] = 0; o->g[7] = 0;
    o->g[8] = 0; o->g[9] = 0; o->g[10] = 0; o->g[11] = 0; o->g[12] = 0; o->g[13] = 0;
}
}  // namespace n00237068

// 00237150 (was gap)
namespace n00237150 {
extern u8 yi_sprite_vtable asm("yi_sprite_vtable");
// C1 copy of the constructor at 0x237068.
void func_00237150(Obj237* o) asm("func_00237150");
void func_00237150(Obj237* o)
{
    o->s.a = 0;
    o->vt = (u32)&yi_sprite_vtable;
    Sub6_247* s = &o->s;
    s->b = 0; s->c = 0; s->d = 0; s->e = 0; s->f = 0;
    o->f4 = 0; o->f8 = 0; o->f12 = 0;
    o->b0 = 0; o->b1 = 0; o->b2 = 0; o->b3 = 0; o->b4 = 0; o->b5 = 0; o->b6 = 0;
    o->f20 = 0; o->f24 = 0; o->f28 = 0; o->f32 = 0; o->f36 = 0; o->f40 = 0; o->f44 = 0;
    o->f52 = 0; o->f56 = 0; o->f60 = 0; o->f64 = 0; o->f68 = 0; o->f72 = 0; o->f76 = 0;
    o->g[0] = 0; o->g[1] = 0; o->g[2] = 0; o->g[3] = 0; o->g[4] = 0; o->g[5] = 0; o->g[6] = 0; o->g[7] = 0;
    o->g[8] = 0; o->g[9] = 0; o->g[10] = 0; o->g[11] = 0; o->g[12] = 0; o->g[13] = 0;
}
}  // namespace n00237150

// 00237238 (was src/anon/tiny.cpp)
namespace n00237238 {
extern u32 yi_sprite_vtable asm("yi_sprite_vtable");
/*TARGET 00237238*/
void func_00237238(u32 sprite, u32 a1, u32 a2, u32 a3) asm("_Z13func_00237238jjjj");
void func_00237238(u32 sprite, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((YiSprite*)sprite)->vt = (u32)&yi_sprite_vtable;
}
}  // namespace n00237238

// 00237248 (was gap)
namespace n00237248 {
extern u32 yi_sprite_vtable asm("yi_sprite_vtable");
void func_00237248(YiSprite* sprite) asm("func_00237248");
void func_00237248(YiSprite* sprite) {
    sprite->vt = (u32)&yi_sprite_vtable;
}
}  // namespace n00237248

// 00237258 (was src/anon/tiny_auto80_harvest8_force0.cpp)
namespace n00237258 {
u32 func_00106420(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_00106420jjjjjjjj");
extern u8 yi_sprite_vtable asm("yi_sprite_vtable");
/*TARGET 00237258*/
u32 YI__SPRITE__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23YI__SPRITE__dtor_deletejjjjjjjj");
u32 YI__SPRITE__dtor_delete(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&yi_sprite_vtable;
    ((YiSprite*)r4)->vt = r15;
    return ((u32(*)())func_00106420)();
}
}  // namespace n00237258

// 00237278 (was src/anon/misc_2.cpp)
namespace n00237278 {
/*TARGET 00237278*/
void yi_sprite_reset(void* self) asm("_Z15yi_sprite_resetPv");
void yi_sprite_reset(void* self) {}
}  // namespace n00237278

// 00237280 (was src/anon/batch_w1822_nsa.cpp)
namespace n00237280 {
// 00237280
struct W22Hdr { s32 f0, f4, n8, oc, n10, o14, n18, o1c; };
struct W22Obj {
    s32 f0; void* p4; void* p8; void* pc;
    u32 b0:1, b1:1, b2:1, b3:1, b4:1, b5:1, rest:26;
    s32 f14, f18; u8 pad1c[0x34 - 0x1c];
    s32 n34, n38, n3c, f40; f32 f44; s32 f48; u8 pad4c[0x68 - 0x4c]; s32 f68;
    u8 pad6c[0x88 - 0x6c]; u32 f88; s32 f8c, f90, f94, f98;
};
// 0x0018ad18: definition moved into src/yasui/libys/npc.cpp

void YI__SPRITE__SetNormalMode(W22Obj*) asm("YI__SPRITE__SetNormalMode");
void yi_sprite_select_group_thunk(W22Obj*, s32) asm("yi_sprite_select_group_thunk");
void YI__SPRITE__SetRotate(W22Obj*, f32, f32, f32) asm("YI__SPRITE__SetRotate");
void YI__SPRITE__SetScale(W22Obj*, f32, f32, f32) asm("YI__SPRITE__SetScale");
void YI__SPRITE__SetDrawZ(W22Obj*, s32) asm("YI__SPRITE__SetDrawZ");
// Attaches sprite data `h` to sprite `o`: sets normal mode, group, rotation, scale and
// draw depth from the header. Returns 0 (probably).
/*TARGET 00237280*/
s32 yi_sprite_attach_data(W22Obj* o, W22Hdr* h, s32 a) asm("yi_sprite_attach_data");
s32 yi_sprite_attach_data(W22Obj* o, W22Hdr* h, s32 a)
{
    f32 one = 1.0f;
    o->p4 = (u8*)h + h->oc;
    o->p8 = (u8*)h + h->o14;
    o->pc = (u8*)h + h->o1c;
    o->n34 = h->n8;
    o->n38 = h->n10;
    o->n3c = h->n18;
    o->f68 = -1;
    o->b0 = 1; o->b1 = 1; o->b2 = 1;
    o->b3 = 0; o->b4 = 0; o->b5 = 0;
    o->f40 = a;
    o->f44 = one;
    o->f48 = 0;
    o->f14 = 0;
    o->f18 = 0;
    YI__SPRITE__SetNormalMode(o);
    yi_sprite_select_group_thunk(o, 0);
    YI__SPRITE__SetRotate(o, 0.0f, 0.0f, 0.0f);
    YI__SPRITE__SetScale(o, one, one, one);
    o->f8c = 0;
    o->f90 = 0;
    o->f88 = 0x80808080;
    o->f94 = 0;
    o->f98 = 0;
    YI__SPRITE__SetDrawZ(o, 0);
    return 1;
}
}  // namespace n00237280

// 00237398 (was gap)
namespace n00237398 {
u32 func_00237398(YiSprite* p) asm("func_00237398");
u32 func_00237398(YiSprite* p) { return (u32)p->fade_state < 2; }
}  // namespace n00237398

// 002373a8 (was src/anon/tiny.cpp)
namespace n002373a8 {
/*TARGET 002373a8*/
// 0x00232100: definition moved into src/anon/unit_00231500.cpp

void YI__SPRITE__SetNormalMode(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z25YI__SPRITE__SetNormalModejjjj");
// 0x00232100: definition moved into src/anon/unit_00231500.cpp

void YI__SPRITE__SetNormalMode(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    ((YiSprite*)a0)->fade_state = 0;
}
}  // namespace n002373a8

// 002373b0 (was gap)
namespace n002373b0 {
u32 func_002373b0(YiSprite* p) asm("func_002373b0");
u32 func_002373b0(YiSprite* p) { return (u32)(p->fade_state - 2) < 2; }
// Starts a sprite fade (state 2) with a length and a wait.
void func_002373c0(YiSprite* p, s32 a, s32 b) asm("func_002373c0");
void func_002373c0(YiSprite* p, s32 a, s32 b) {
    p->fade_state = 2;
    p->fade_dur_init = a;
    p->fade_wait_init = b;
}
u32 func_002373d8(YiSprite* p) asm("func_002373d8");
u32 func_002373d8(YiSprite* p) { return (u32)(p->fade_state - 4) < 2; }
// Starts a sprite fade (state 4) with a length and a wait.
void func_002373e8(YiSprite* p, s32 a, s32 b) asm("func_002373e8");
void func_002373e8(YiSprite* p, s32 a, s32 b) {
    p->fade_state = 4;
    p->fade_dur_init = a;
    p->fade_wait_init = b;
}
u32 func_00237400(YiSprite* p) asm("func_00237400");
u32 func_00237400(YiSprite* p) { return (u32)(p->fade_state - 6) < 2; }
// Starts a sprite fade (state 6) with a length and a wait.
void func_00237410(YiSprite* p, s32 a, s32 b) asm("func_00237410");
void func_00237410(YiSprite* p, s32 a, s32 b) {
    p->fade_state = 6;
    p->fade_dur_init = a;
    p->fade_wait_init = b;
}
struct T237 { u32 pad[2]; E237* ent; u16* idx; };
s32 func_00237428(T237* t, s32 i, s32 j) asm("func_00237428");
s32 func_00237428(T237* t, s32 i, s32 j) {
    return t->ent[t->idx[i * 2] + j].a;
}
}  // namespace n002373b0

// 00237458 (was src/anon/batch_w14.cpp)
namespace n00237458 {
// Moves one part of a sprite group to a new X position.
/*TARGET 00237458*/
void YI__SPRITE__SetGroupX(YiSprite* p, u32 i, s32 j, s32 v) asm("YI__SPRITE__SetGroupX");
void YI__SPRITE__SetGroupX(YiSprite* p, u32 i, s32 j, s32 v) {  // entry20_accumulate
    YiSprGroupEnt* e = &p->ents[p->groups[i].base + j];
    e->x2 = v + e->x2 - e->x;
    e->x = v;
}
}  // namespace n00237458

// 00237498 (was gap)
namespace n00237498 {
struct T237 { u32 pad[2]; E237* ent; u16* idx; };
s32 func_00237498(T237* t, s32 i, s32 j) asm("func_00237498");
s32 func_00237498(T237* t, s32 i, s32 j) {
    return t->ent[t->idx[i * 2] + j].b;
}
}  // namespace n00237498

// 002374c8 (was src/anon/batch_w15.cpp)
namespace n002374c8 {
// 0x002346f0: definition moved into src/anon/unit_002335e8.cpp

struct Ent20 { u32 _0; u32 b; u32 _8; u32 c; u32 _10; };
struct Tbl { u32 _0; u32 _4; Ent20* ents; u32* idx; };
// Moves one part of a sprite group to a new Y position.
/*TARGET 002374c8*/
void YI__SPRITE__SetGroupY(Tbl* t, int i, int j, u32 v) asm("YI__SPRITE__SetGroupY");
void YI__SPRITE__SetGroupY(Tbl* t, int i, int j, u32 v) {  // entry20_accumulate_b
    Ent20* e = &t->ents[*(u16*)&t->idx[i] + j];
    e->c = v + e->c - e->b;
    e->b = v;
}
}  // namespace n002374c8

// 00237508 (was src/anon/batch_w22.cpp)
namespace n00237508 {
// 0022be28: moved to src/sasa/event_countdown.cpp (linked unit)

struct T237 { u32 pad[2]; E237* ent; u16* idx; };
/*TARGET 00237508*/
s32 YI__SPRITE__GetGroupW(T237* t, s32 i, s32 j) asm("YI__SPRITE__GetGroupW");
s32 YI__SPRITE__GetGroupW(T237* t, s32 i, s32 j) {  // entry20_field8_minus0
    E237* e = &t->ent[t->idx[i * 2] + j];
    return e->c - e->a;
}
}  // namespace n00237508

// 00237540 (was src/anon/batch_w23.cpp)
namespace n00237540 {
// 0x00227cd8: definition moved into src/anon/unit_00224780.cpp

struct E20 { s32 a; s32 pad; s32 c; u8 pad2[8]; };
struct I4 { u16 idx; u16 pad; };
struct T237 { u32 pad[2]; E20* e; I4* ix; };
/*TARGET 00237540*/
void YI__SPRITE__SetGroupW(T237* t, s32 i, s32 off, s32 add) asm("YI__SPRITE__SetGroupW");
void YI__SPRITE__SetGroupW(T237* t, s32 i, s32 off, s32 add) {
    E20* e = &t->e[t->ix[i].idx + off];
    e->c = e->a + add;
}
}  // namespace n00237540

// 00237578 (was src/anon/batch_w11.cpp)
namespace n00237578 {
// 0x002314c0: definition moved into src/anon/unit_002302c0.cpp

struct E237 { u32 a; s32 lo; u32 b; s32 hi; u32 c; };
struct P237 { u32 pad[2]; E237* e; u16* idx; };
/*TARGET 00237578*/
s32 YI__SPRITE__GetGroupH(P237* p, s32 i, s32 j) asm("YI__SPRITE__GetGroupH");
s32 YI__SPRITE__GetGroupH(P237* p, s32 i, s32 j) {  // entry20_field12_minus4
    E237* e = &p->e[p->idx[i * 2] + j];
    return e->hi - e->lo;
}
}  // namespace n00237578

// 002375b0 (was src/anon/batch_w12.cpp)
namespace n002375b0 {
/*TARGET 002375b0*/
// 0x00232110: definition moved into src/anon/unit_00231500.cpp

void YI__SPRITE__SetGroupH(YiSprite* o, s32 i, s32 j, s32 d) asm("YI__SPRITE__SetGroupH");
// 0x00232110: definition moved into src/anon/unit_00231500.cpp

void YI__SPRITE__SetGroupH(YiSprite* o, s32 i, s32 j, s32 d) {
    YiSprGroupEnt* e = &o->ents[o->groups[i].base + j];
    e->y2 = e->y + d;
}
}  // namespace n002375b0

// 002375e8 (was gap)
namespace n002375e8 {
struct T237 { u32 pad[2]; E237* ent; u16* idx; };
// Moves a sprite entry to a new position, shifting its other corner by the same amount.
void func_002375e8(T237* t, s32 i, s32 j, s32 x, s32 y) asm("func_002375e8");
void func_002375e8(T237* t, s32 i, s32 j, s32 x, s32 y) {
    E237* e = &t->ent[t->idx[i * 2] + j];
    e->c = x + e->c - e->a;
    e->d = y + e->d - e->b;
    e->a = x;
    e->b = y;
}
}  // namespace n002375e8

// 00237640 (was src/anon/batch_w16.cpp)
namespace n00237640 {
// 0x0022e160: definition moved into src/anon/unit_0022d358.cpp

// Offsets a 20-byte point: out = pos + (dx, dy).
struct Ent20 {
    s32 x, y;
    s32 ox, oy;
    u32 pad;
};
struct IdxEnt {
    u16 base;
    u16 pad;
};
// Sets the width and height of one part of a sprite group.
/*TARGET 00237640*/
void YI__SPRITE__SetGroupWH(YiSprite* p, s32 i, s32 j, s32 dx, s32 dy) asm("YI__SPRITE__SetGroupWH");
void YI__SPRITE__SetGroupWH(YiSprite* p, s32 i, s32 j, s32 dx, s32 dy) {
    YiSprGroupEnt* e = &p->ents[p->groups[i].base + j];
    e->x2 = e->x + dx;
    e->y2 = e->y + dy;
}
}  // namespace n00237640

// 00237680 (was src/anon/batch_w1725.cpp)
namespace n00237680 {
void yi_sprite_select_group(void* p) asm("yi_sprite_select_group");
/*TARGET 00237680*/
void yi_sprite_select_group_thunk(void* p) asm("yi_sprite_select_group_thunk");
void yi_sprite_select_group_thunk(void* p) { yi_sprite_select_group(p); }
}  // namespace n00237680

// 00237698 (was src/anon/batch_w2029_nsa.cpp)
namespace n00237698 {
struct W2029_O68 { u8 p0[8]; u8* f8; u16* fc; u8 p10[4]; u8* f14; u32 f18; u8 p1c[0x4c]; s32 f68; };
// Selects sprite group n and its frame range.
/*TARGET 00237698*/
void yi_sprite_select_group(W2029_O68* o, s32 n) asm("yi_sprite_select_group");
void yi_sprite_select_group(W2029_O68* o, s32 n) {
    if (o->f68 != n) {
        u16* e = o->fc + n * 2;
        o->f68 = n;
        o->f14 = o->f8 + e[0] * 0x14;
        o->f18 = e[1];
    }
}
}  // namespace n00237698

// 002376d8 (was src/anon/batch_w209.cpp)
namespace n002376d8 {
union E209 { struct { u16 a, b; } s; u32 u; u8 c; };
/*TARGET 002376d8*/
// --- 002376d8
void YI__SPRITE__SetGroup(YiSprite* a, s32 b) asm("YI__SPRITE__SetGroup");
// --- 002376d8
void YI__SPRITE__SetGroup(YiSprite* a, s32 b) {
    if (b < a->group_count) {
        YiSprGroupIdx* t = &a->groups[b];
        a->cur_group = b;
        a->cur_ents = &a->ents[t->base];
        a->cur_count = t->count;
    }
}
}  // namespace n002376d8

// 00237720 (was gap)
namespace n00237720 {
void func_00237720(YiSprite* p, f32* x, f32* y, f32* z) asm("func_00237720");
void func_00237720(YiSprite* p, f32* x, f32* y, f32* z) {
    *x = p->rot_x;
    *y = p->rot_y;
    *z = p->rot_z;
}
}  // namespace n00237720

// 00237740 (was src/anon/batch_w85.cpp)
namespace n00237740 {
// 0x0022f5e8: definition moved into src/anon/unit_0022d358.cpp

f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
struct Rot237 { u8 p0[28]; f32 m28, m32, m36, m40; u8 p44[68]; f32 x, y, z; };
/*TARGET 00237740*/
// sets euler angles and rebuilds the matrix rows that depend on them
void YI__SPRITE__SetRotate(Rot237* r, f32 x, f32 y, f32 z) asm("YI__SPRITE__SetRotate");
// sets euler angles and rebuilds the matrix rows that depend on them
void YI__SPRITE__SetRotate(Rot237* r, f32 x, f32 y, f32 z) {
    f32 sx, cx, sy, cy, sz, cz, sxsy;
    r->y = y;
    r->z = z;
    r->x = x;
    sx = sinf(r->x);
    cx = cosf(r->x);
    sy = sinf(r->y);
    cy = cosf(r->y);
    sz = sinf(r->z);
    cz = cosf(r->z);
    sxsy = sx * sy;
    r->m28 = cy * cz;
    r->m36 = sxsy * cz + cx * sz;
    r->m32 = cy * -sz;
    r->m40 = sxsy * -sz + cx * cz;
}
}  // namespace n00237740

// 00237808 (was src/anon/batch_w80.cpp)
namespace n00237808 {
// ---- unit 8 (g.cpp)
struct U8_Rot3 { u8 pad[28]; f32 m00, m01, m02, m03; u8 pad2[112 - 44]; f32 rx, ry, rz; };
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
/*TARGET 00237808*/
// 0x002328c0: definition moved into src/anon/unit_00231500.cpp


void yi_sprite_set_rot_x(U8_Rot3* o, f32 rx) asm("yi_sprite_set_rot_x");
// 0x002328c0: definition moved into src/anon/unit_00231500.cpp


void yi_sprite_set_rot_x(U8_Rot3* o, f32 rx) {
    f32 sx, cx, sy, cy, sz, cz, sxsy;
    o->rx = rx;
    sx = sinf(o->rx);
    cx = cosf(o->rx);
    sy = sinf(o->ry);
    cy = cosf(o->ry);
    sz = sinf(o->rz);
    cz = cosf(o->rz);
    sxsy = sx * sy;
    o->m00 = cy * cz;
    o->m02 = sxsy * cz + cx * sz;
    o->m01 = cy * -sz;
    o->m03 = sxsy * -sz + cx * cz;
}
}  // namespace n00237808

// 002378c8 (was src/anon/batch_w87.cpp)
namespace n002378c8 {
// 0x00222080: definition moved into src/anon/unit_00221e28.cpp

// ---- 0x2378c8: rotation matrix rows from Euler angles at +112 ----
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
// Sets a sprite's Y rotation and rebuilds its rotation matrix from the X, Y and Z
// angles.
/*TARGET 002378c8*/
void yi_sprite_set_rot_y(f32* p, f32 z) asm("yi_sprite_set_rot_y");
void yi_sprite_set_rot_y(f32* p, f32 z) {
    p[29] = z;
    f32 sx = sinf(p[28]);
    f32 cx = cosf(p[28]);
    f32 sy = sinf(p[29]);
    f32 cy = cosf(p[29]);
    f32 sz = sinf(p[30]);
    f32 cz = cosf(p[30]);
    p[7] = cy * cz;
    p[9] = sx * sy * cz + cx * sz;
    p[8] = cy * -sz;
    p[10] = sx * sy * -sz + cx * cz;
}
}  // namespace n002378c8

// 00237988 (was src/anon/batch_w88.cpp)
namespace n00237988 {
f32 sinf(f32) asm("sinf");
f32 cosf(f32) asm("cosf");
/*TARGET 00237988*/
// 0x00233490: definition moved into src/anon/unit_00232f08.cpp

void yi_sprite_set_rot_z(YiSprite* p, f32 z) asm("yi_sprite_set_rot_z");
// 0x00233490: definition moved into src/anon/unit_00232f08.cpp

void yi_sprite_set_rot_z(YiSprite* p, f32 z) {
    p->rot_z = z;
    f32 a = sinf(p->rot_x);
    f32 b = cosf(p->rot_x);
    f32 c = sinf(p->rot_y);
    f32 d = cosf(p->rot_y);
    f32 e = sinf(p->rot_z);
    f32 f = cosf(p->rot_z);
    f32 ac = a * c;
    p->rot_m00 = d * f;
    p->rot_m01 = d * -e;
    p->rot_m10 = ac * f + b * e;
    p->rot_m11 = ac * -e + b * f;
}
}  // namespace n00237988

// 00237a48 (was gap)
namespace n00237a48 {
void func_00237a48(YiSprite* p, f32* x, f32* y, f32* z) asm("func_00237a48");
void func_00237a48(YiSprite* p, f32* x, f32* y, f32* z) {
    *x = p->scale_x;
    *y = p->scale_y;
    *z = p->scale_z;
}
}  // namespace n00237a48

// 00237a68 (was src/anon/tiny_auto80_queue.cpp)
namespace n00237a68 {
// Sprite: sets its x, y and z scale and the cross products used for drawing.
/*TARGET 00237a68*/
void YI__SPRITE__SetScale(YiSprite* a0, f32 a1, f32 scale_y, f32 scale_z) asm("_Z20YI__SPRITE__SetScalePhfff");
void YI__SPRITE__SetScale(YiSprite* a0, f32 a1, f32 scale_y, f32 scale_z) {  // set_float124_128
    f32 scale_xy = a1 * scale_y;
    a0->scale_x = a1;
    a0->scale_y = scale_y;
    a0->scale_z = scale_z;
    a1 = a1 * scale_z;
    a0->scale_xy = scale_xy;
    a0->scale_xz = a1;
}
}  // namespace n00237a68

// 00237a88 (was gap)
namespace n00237a88 {
// Sets the sprite's X scale and its combined scales.
void func_00237a88(YiSprite* p, f32 x) asm("func_00237a88");
void func_00237a88(YiSprite* p, f32 x) {
    p->scale_x = x;
    p->scale_xy = x * p->scale_y;
    p->scale_xz = x * p->scale_z;
}
void func_00237aa8(YiSprite* p, f32 y) asm("func_00237aa8");
void func_00237aa8(YiSprite* p, f32 y) {
    p->scale_y = y;
    p->scale_xy = p->scale_x * y;
}
void func_00237ac0(YiSprite* p, f32 z) asm("func_00237ac0");
void func_00237ac0(YiSprite* p, f32 z) {
    p->scale_z = z;
    p->scale_xz = p->scale_x * z;
}
}  // namespace n00237a88

// 00237ad8 (was src/anon/tiny.cpp)
namespace n00237ad8 {
/*TARGET 00237ad8*/
// 0x002347e8: definition moved into src/anon/unit_002335e8.cpp

void YI__SPRITE__SetDrawZ(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YI__SPRITE__SetDrawZjjjj");
// 0x002347e8: definition moved into src/anon/unit_002335e8.cpp

void YI__SPRITE__SetDrawZ(u32 sprite, u32 draw_z, u32 a2, u32 a3) {
    ((YiSprite*)sprite)->draw_z = (u32)draw_z;
}
}  // namespace n00237ad8

// 00237ae0 (was gap)
namespace n00237ae0 {
void func_00237ae0(void* p) asm("func_00237ae0");
void func_00237ae0(void* p) {}
}  // namespace n00237ae0

// 00237ae8 (was src/anon/batch_wcx2.cpp)
namespace n00237ae8 {
// --------------------
// Fade controller: advance the timer for the current fade state and update the output level.
struct Fade237ae8 {
    u8 pad[68]; f32 speed; f32 time; u8 pad76[4]; s32 state; f32 t; f32 dur; f32 wait;
    s32 dur_init; s32 wait_init; u8 pad104[4]; f32 out;
};
extern f32 dk_vsync_frame_time asm("dk_vsync_frame_time");
f32 sinf(f32 x) asm("sinf");
// Steps a sprite fade each frame: waits, then moves the fade value in or out
// over its duration (with a sine curve).
/*TARGET 00237ae8*/
void YI__SPRITE__Control(Fade237ae8* p) asm("YI__SPRITE__Control");
void YI__SPRITE__Control(Fade237ae8* p)
{
    f32 dt = dk_vsync_frame_time * p->speed;
    p->time += dt;
    switch (p->state) {
    case 0:
        p->state = 1;
        p->out = 1.0f;
        break;
    case 1:
        break;
    case 2:
        p->state = 3;
        if (p->dur_init != -1) {
            p->t = 0.0f;
            p->dur = p->dur_init;
            p->out = 1.0f;
        }
        if (p->wait_init != -1) p->wait = p->wait_init;
    case 3:
        if (0.0f < p->wait) {
            p->wait -= dt;
            break;
        }
        p->t += dt;
        if (p->dur < p->t) {
            p->t = p->dur;
            p->state = 1;
        }
        p->out = (p->dur - p->t) / p->dur;
        break;
    case 4:
        p->state = 5;
        if (p->dur_init != -1) {
            p->t = 0.0f;
            p->dur = p->dur_init;
            p->out = 0.0f;
        }
        if (p->wait_init != -1) p->wait = p->wait_init;
    case 5:
        if (0.0f < p->wait) {
            p->wait -= dt;
            break;
        }
        p->t += dt;
        if (p->dur < p->t) {
            p->t = p->dur;
            p->state = 1;
        }
        p->out = p->t / p->dur;
        break;
    case 6:
        p->state = 7;
        if (p->dur_init != -1) {
            p->t = 0.0f;
            p->dur = p->dur_init;
            p->out = 1.0f;
        }
        if (p->wait_init != -1) p->wait = p->wait_init;
    case 7:
        if (0.0f < p->wait) {
            p->wait -= dt;
            break;
        }
        p->t += dt;
        if (p->dur < p->t) p->t = 0.0f;
        p->out = sinf(p->t / p->dur * 3.14159274f);
        break;
    }
}
}  // namespace n00237ae8

