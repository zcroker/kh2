/*
 * System overview: particle programs (pppPart.c), part 2: random values and colours.
 * What it does in the game: particle program steps that add random variation to a particle's
 * float vectors, integer vectors and colours, so each particle of an effect looks a little
 * different. Each comes in plain, "up" (only up), "down" (only down) and seeded (S) forms.
 * Main functions: pppRandFV/pppRandUpFV/pppRandDownFV, pppRandIV/pppRandUpIV/pppRandDownIV,
 * pppRandCV/pppRandUpCV/pppRandDownCV, pppRandHCV/pppRandUpHCV/pppRandDownHCV, the pppSRand*
 * versions, vu0Rand.
 * Connections: run by the particle manager (unit_001e0cb8.cpp); part 1 of the programs is
 * unit_001e8ac8.cpp.
 */
// Linked unit 0x001ec098-0x001ef780 (pppPart.c: random and colour programs; one namespace per old matched source,
// gap functions written for the unit). Built as C++ with -G0 -g.
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "./unit_001e8ac8_ppp.h"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 001ec098 (gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct PMng;
struct M;
struct W1573_RandArg;
struct W1573_T1;
struct W1572_C8;
struct W1572_Arg8;
struct W1572_C16;
struct W1572_Arg16;
struct W1835V3;
struct W1835Src;
struct W264In8;
struct W264In16;
struct PMng { u8 pad[0xa8]; u64 f0 : 8; u64 f1 : 8; u64 f2 : 16; u64 f4 : 8; u64 f5 : 24; };
struct M { s32 id; s32 k; f32 s; u8 flag; };
struct W1573_RandArg { s32 id; s32 off; f32 a; f32 b; f32 c; u8 two; };
struct W1573_T1 { u8 pad[12]; s32* p; };
struct W1572_C8 { u8 r, g, b, a; };
struct W1572_Arg8 { s32 id; s32 idx; W1572_C8 add; u8 flag; };
struct W1572_C16 { u16 r, g, b, a; };
struct W1572_Arg16 { s32 id; s32 idx; W1572_C16 add; u8 flag; };
struct W1835V3 { f32 x, y, z; };
struct W1835Src { s32 id; s32 off; W1835V3 v; u8 k; };
struct W264In8 { u32 id; union { s32 o; f32 fo; }; s8 c[4]; u8 k; };
struct W264In16 { u32 id; union { s32 o; f32 fo; }; s16 c[4]; u8 k; };

namespace n001ec098 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
// Particle program: adds a random float in [-s, s) to a float in the particle work area.
// On the first run (object id 0) it rolls and stores a random factor; later runs reuse
// it if the message id matches. Skipped while particles are paused.
void func_001ec098(PppPObj* o, M* m, PppCmd* d) asm("func_001ec098");
void func_001ec098(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r += rnd(); else r += r;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        f32* t;
        if (m->k != -1) t = (f32*)(o->work + m->k);
        else t = (f32*)ke_lns_default_head;
        *t += m->s * *v - m->s;
    }
}
}  // namespace n001ec098

// 001ec1d8 (gap, written for the unit)
namespace n001ec1d8 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
// Particle program: adds a random float in [0, s) to a float in the particle work area.
// On the first run (object id 0) it rolls and stores a random factor; later runs reuse
// it if the message id matches. Skipped while particles are paused.
void func_001ec1d8(PppPObj* o, M* m, PppCmd* d) asm("func_001ec1d8");
void func_001ec1d8(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r = (r + rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        f32* t;
        if (m->k != -1) t = (f32*)(o->work + m->k);
        else t = (f32*)ke_lns_default_head;
        *t += m->s * *v;
    }
}
}  // namespace n001ec1d8

// 001ec328 (gap, written for the unit)
namespace n001ec328 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
// Particle program: adds a random float in (-s, 0] to a float in the particle work area.
// On the first run (object id 0) it rolls and stores a random factor; later runs reuse
// it if the message id matches. Skipped while particles are paused.
void func_001ec328(PppPObj* o, M* m, PppCmd* d) asm("func_001ec328");
void func_001ec328(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd(); r = -r;
            if (m->flag) r = (r - rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        f32* t;
        if (m->k != -1) t = (f32*)(o->work + m->k);
        else t = (f32*)ke_lns_default_head;
        *t += m->s * *v;
    }
}
}  // namespace n001ec328

// 001ec478 (gap, written for the unit)
namespace n001ec478 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u8 s; u8 flag; };
// Particle program: adds a random value in [-s, s) to a byte in the particle work area.
// On the first run (object id 0) it rolls and stores a random factor; later runs reuse
// it if the message id matches. Skipped while particles are paused.
void func_001ec478(PppPObj* o, M* m, PppCmd* d) asm("func_001ec478");
void func_001ec478(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r += rnd(); else r += r;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        u8* t;
        if (m->k != -1) t = (u8*)(o->work + m->k);
        else t = (u8*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v - (f32)m->s);
    }
}
}  // namespace n001ec478

// 001ec5c8 (gap, written for the unit)
namespace n001ec5c8 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u8 s; u8 flag; };
// Particle program: adds a random value in [0, s) to a byte in the particle work area.
// On the first run (object id 0) it rolls and stores a random factor; later runs reuse
// it if the message id matches. Skipped while particles are paused.
void func_001ec5c8(PppPObj* o, M* m, PppCmd* d) asm("func_001ec5c8");
void func_001ec5c8(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r = (r + rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        u8* t;
        if (m->k != -1) t = (u8*)(o->work + m->k);
        else t = (u8*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v);
    }
}
}  // namespace n001ec5c8

// 001ec728 (gap, written for the unit)
namespace n001ec728 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u8 s; u8 flag; };
// Particle program: adds a random value in (-s, 0] to a byte in the particle work area.
// On the first run (object id 0) it rolls and stores a random factor; later runs reuse
// it if the message id matches. Skipped while particles are paused.
void func_001ec728(PppPObj* o, M* m, PppCmd* d) asm("func_001ec728");
void func_001ec728(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd(); r = -r;
            if (m->flag) r = (r - rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        u8* t;
        if (m->k != -1) t = (u8*)(o->work + m->k);
        else t = (u8*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v);
    }
}
}  // namespace n001ec728

// 001ec888 (gap, written for the unit)
namespace n001ec888 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u16 s; u8 flag; };
// Particle program: adds a random value in [-s, s) to a 16-bit value in the particle
// work area. On the first run (object id 0) it rolls and stores a random factor; later
// runs reuse it if the message id matches. Skipped while particles are paused.
void func_001ec888(PppPObj* o, M* m, PppCmd* d) asm("func_001ec888");
void func_001ec888(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r += rnd(); else r += r;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        u16* t;
        if (m->k != -1) t = (u16*)(o->work + m->k);
        else t = (u16*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v - (f32)m->s);
    }
}
}  // namespace n001ec888

// 001ec9d8 (gap, written for the unit)
namespace n001ec9d8 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u16 s; u8 flag; };
// Particle program: adds a random value in [0, s) to a 16-bit value in the particle work
// area. On the first run (object id 0) it rolls and stores a random factor; later runs
// reuse it if the message id matches. Skipped while particles are paused.
void func_001ec9d8(PppPObj* o, M* m, PppCmd* d) asm("func_001ec9d8");
void func_001ec9d8(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r = (r + rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        u16* t;
        if (m->k != -1) t = (u16*)(o->work + m->k);
        else t = (u16*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v);
    }
}
}  // namespace n001ec9d8

// 001ecb38 (gap, written for the unit)
namespace n001ecb38 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u16 s; u8 flag; };
// Particle program: adds a random value in (-s, 0] to a 16-bit value in the particle
// work area. On the first run (object id 0) it rolls and stores a random factor; later
// runs reuse it if the message id matches. Skipped while particles are paused.
void func_001ecb38(PppPObj* o, M* m, PppCmd* d) asm("func_001ecb38");
void func_001ecb38(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd(); r = -r;
            if (m->flag) r = (r - rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        u16* t;
        if (m->k != -1) t = (u16*)(o->work + m->k);
        else t = (u16*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v);
    }
}
}  // namespace n001ecb38

// 001ecc98 (gap, written for the unit)
namespace n001ecc98 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u32 s; u8 flag; };
// Particle program: adds a random value in [-s, s) to a 32-bit value in the particle
// work area. On the first run (object id 0) it rolls and stores a random factor; later
// runs reuse it if the message id matches. Skipped while particles are paused.
void func_001ecc98(PppPObj* o, M* m, PppCmd* d) asm("func_001ecc98");
void func_001ecc98(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r += rnd(); else r += r;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        s32* t;
        if (m->k != -1) t = (s32*)(o->work + m->k);
        else t = (s32*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v - (f32)m->s);
    }
}
}  // namespace n001ecc98

// 001ece30 (gap, written for the unit)
namespace n001ece30 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u32 s; u8 flag; };
// Particle program: adds a random value in [0, s) to a 32-bit value in the particle work
// area. On the first run (object id 0) it rolls and stores a random factor; later runs
// reuse it if the message id matches. Skipped while particles are paused.
void func_001ece30(PppPObj* o, M* m, PppCmd* d) asm("func_001ece30");
void func_001ece30(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd();
            if (m->flag) r = (r + rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        s32* t;
        if (m->k != -1) t = (s32*)(o->work + m->k);
        else t = (s32*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v);
    }
}
}  // namespace n001ece30

// 001ecfb0 (gap, written for the unit)
namespace n001ecfb0 {
extern "C" s32 ppp_stop;
extern "C" PMng* ppp_part_mng;
extern "C" u8 ke_lns_default_head[];
/* VU0 random number in [0,1) (hand-written VU0 macro code) */
static inline f32 rnd(void)
{
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
struct M { s32 id; s32 k; u32 s; u8 flag; };
// Particle program: adds a random value in (-s, 0] to a 32-bit value in the particle
// work area. On the first run (object id 0) it rolls and stores a random factor; later
// runs reuse it if the message id matches. Skipped while particles are paused.
void func_001ecfb0(PppPObj* o, M* m, PppCmd* d) asm("func_001ecfb0");
void func_001ecfb0(PppPObj* o, M* m, PppCmd* d)
{
    if (ppp_stop == 0 && ppp_part_mng->f1 == 0 && ppp_part_mng->f4 == 0) {
        f32* v;
        if (o->id == 0) {
            f32 r;
            r = rnd(); r = -r;
            if (m->flag) r = (r - rnd()) * 0.5f;
            v = (f32*)(o->work + d->offs[0]);
            *v = r;
        } else {
            if (m->id != o->id) return;
            v = (f32*)(o->work + d->offs[0]);
        }
        s32* t;
        if (m->k != -1) t = (s32*)(o->work + m->k);
        else t = (s32*)ke_lns_default_head;
        *t += (s32)((f32)m->s * *v);
    }
}
}  // namespace n001ecfb0

// 001ed130 (was src/anon/tiny_more2.cpp)
namespace n001ed130 {
/*TARGET 001ed130*/
// 0x001e7088: definition moved into src/anon/unit_001e0cb8.cpp

f32 ppp_rand_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) asm("_Z17ppp_rand_fv_scaleffjj");
// 0x001e7088: definition moved into src/anon/unit_001e0cb8.cpp

f32 ppp_rand_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; f32 v=a0*a1; return v-a0; }
}  // namespace n001ed130

// 001ed140 (was src/anon/batch_w1570.cpp)
namespace n001ed140 {
// VU0 random float in [0,1) (the game's inline vrnext sequence).
static inline f32 vu0Rand_1ed140(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
struct A1ed140 { s32 id; s32 idx; f32 a, b, c; u8 flag; };
struct B1ed140 { u8 pad[12]; s32* off; };
f32 ppp_rand_fv_scale(f32, f32) asm("ppp_rand_fv_scale");
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern f32 ke_lns_default_head[] asm("ke_lns_default_head");
// Particle step: adds a random offset to three floats of the part (or the default
// target). The random value is made once per part (sum of two rolls, or one doubled) and
// scaled per axis.
/*TARGET 001ed140*/
void pppRandFV(PppPObj* p, A1ed140* __restrict a, B1ed140* b) asm("pppRandFV");
void pppRandFV(PppPObj* p, A1ed140* __restrict a, B1ed140* b) {
    f32* base;
    f32* d;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (p->id == 0) {
        f32 r = vu0Rand_1ed140();
        if (a->flag != 0) r = r + vu0Rand_1ed140();
        else r = r + r;
        base = (f32*)(p->work + *b->off);
        *base = r;
    } else {
        if (a->id != p->id) return;
        base = (f32*)(p->work + *b->off);
    }
    if (a->idx != -1) d = (f32*)(p->work + a->idx);
    else d = ke_lns_default_head;
    f32 t;
    t = *base; d[0] += ppp_rand_fv_scale(a->a, t);
    d[1] += ppp_rand_fv_scale(a->b, *base);
    d[2] += ppp_rand_fv_scale(a->c, *base);
}
}  // namespace n001ed140

// 001ed2d8 (was src/anon/tiny_more.cpp)
namespace n001ed2d8 {
/*TARGET 001ed2d8*/
// 0x001e2778: definition moved into src/anon/unit_001e0cb8.cpp

f32 ppp_rand_up_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) asm("_Z20ppp_rand_up_fv_scaleffjj");
// 0x001e2778: definition moved into src/anon/unit_001e0cb8.cpp

f32 ppp_rand_up_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; return a0 * a1; }
}  // namespace n001ed2d8

// 001ed2e0 (was src/anon/batch_w1573.cpp)
namespace n001ed2e0 {
static inline f32 W1573_VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
union W1573_FU { f32 f; s32 i; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern f32 ke_lns_default_head[] asm("ke_lns_default_head");
f32 ppp_rand_up_fv_scale(f32, f32) asm("ppp_rand_up_fv_scale");
/*TARGET 001ed2e0*/
// 0x001bcf80: definition moved into src/anon/unit_001bc568.cpp

void pppRandUpFV(PppPObj* o, W1573_RandArg* __restrict__ s, W1573_T1* t) asm("pppRandUpFV");
// 0x001bcf80: definition moved into src/anon/unit_001bc568.cpp

void pppRandUpFV(PppPObj* o, W1573_RandArg* __restrict__ s, W1573_T1* t)
{
    W1573_FU* pr;
    f32* d;
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (o->id == 0) {
        f32 r = W1573_VRand();
        if (s->two) r = (r + W1573_VRand()) * 0.5f;
        pr = (W1573_FU*)(o->work + *t->p);
        pr->f = r;
    } else {
        if (s->id != o->id) return;
        pr = (W1573_FU*)(o->work + *t->p);
    }
    if (s->off != -1) d = (f32*)(o->work + s->off);
    else d = ke_lns_default_head;
    f32 v = pr->f;
    d[0] += ppp_rand_up_fv_scale(s->a, v);
    d[1] += ppp_rand_up_fv_scale(s->b, pr->f);
    d[2] += ppp_rand_up_fv_scale(s->c, pr->f);
}
}  // namespace n001ed2e0

// 001ed488 (was src/anon/tiny_more.cpp)
namespace n001ed488 {
/*TARGET 001ed488*/
f32 ppp_rand_down_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) asm("_Z22ppp_rand_down_fv_scaleffjj");
f32 ppp_rand_down_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; return a0 * a1; }
}  // namespace n001ed488

// 001ed490 (was src/anon/batch_w1573.cpp)
namespace n001ed490 {
static inline f32 W1573_VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
union W1573_FU { f32 f; s32 i; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern f32 ke_lns_default_head[] asm("ke_lns_default_head");
f32 ppp_rand_down_fv_scale(f32, f32) asm("ppp_rand_down_fv_scale");
// Particle step: adds a random downward offset to three floats of the part (or the
// default target). The random value is made once per part (averaged with a second roll
// when set) and scaled per axis.
/*TARGET 001ed490*/
void pppRandDownFV(PppPObj* o, W1573_RandArg* __restrict__ s, W1573_T1* t) asm("pppRandDownFV");
void pppRandDownFV(PppPObj* o, W1573_RandArg* __restrict__ s, W1573_T1* t)
{
    W1573_FU* pr;
    f32* d;
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (o->id == 0) {
        f32 r = W1573_VRand();
        r = -r;
        if (s->two) r = (r - W1573_VRand()) * 0.5f;
        pr = (W1573_FU*)(o->work + *t->p);
        pr->f = r;
    } else {
        if (s->id != o->id) return;
        pr = (W1573_FU*)(o->work + *t->p);
    }
    if (s->off != -1) d = (f32*)(o->work + s->off);
    else d = ke_lns_default_head;
    f32 v = pr->f;
    d[0] += ppp_rand_down_fv_scale(s->a, v);
    d[1] += ppp_rand_down_fv_scale(s->b, pr->f);
    d[2] += ppp_rand_down_fv_scale(s->c, pr->f);
}
}  // namespace n001ed490

// 001ed638 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ed638 {
// Particle random step: scales an integer value and returns the change.
/*TARGET 001ed638*/
s32 ppp_rand_iv_scale(s32 a0, f32 a1) asm("_Z17ppp_rand_iv_scaleif");
s32 ppp_rand_iv_scale(s32 a0, f32 a1) {  // int_float_mul_sub
    f32 f0 = (f32)a0;
    f32 result = (f32)(f0 * a1);
    result = (f32)(result - f0);
    return (s32)result;
}
}  // namespace n001ed638

// 001ed658 (was src/anon/batch_w278.cpp)
namespace n001ed658 {
#define VRAND278(out) asm volatile( \
    "addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t" \
    "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t" \
    "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t" \
    "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t" \
    "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t" \
    "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t" \
    "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" \
    : "=r"(out) : : "$8")
union JF278 { f32 f; s32 i; u8 c; };
struct JEnt278 { s32 id; s32 off; void* a; void* b; void* c; u8 flag; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern s32 ke_lns_default_head[] asm("ke_lns_default_head");
s32 ppp_rand_iv_scale(f32, void*) asm("ppp_rand_iv_scale");
/*TARGET 001ed658*/
// int_float_mul_sub
void pppRandIV(PppPObj* o, JEnt278* e, PppCmd* r) asm("pppRandIV");
// int_float_mul_sub
void pppRandIV(PppPObj* o, JEnt278* e, PppCmd* r) {
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (e->id != o->id) return;
    f32 f, g;
    VRAND278(f);
    if (e->flag) {
        VRAND278(g);
        f += g;
    } else {
        f += f;
    }
    JF278* pf = (JF278*)(o->work + *r->offs);
    pf->f = f;
    s32* d;
    if (e->off != -1) d = (s32*)(o->work + e->off);
    else d = ke_lns_default_head;
    d[0] += ppp_rand_iv_scale(pf->f, e->a);  // int_float_mul_sub
    d[1] += ppp_rand_iv_scale(pf->f, e->b);  // int_float_mul_sub
    d[2] += ppp_rand_iv_scale(pf->f, e->c);  // int_float_mul_sub
}
}  // namespace n001ed658

// 001ed7d8 (was src/anon/tiny_more2.cpp)
namespace n001ed7d8 {
/*TARGET 001ed7d8*/
u32 ppp_rand_up_iv_scale(u32 a0,f32 a1,u32 a2,u32 a3) asm("_Z20ppp_rand_up_iv_scalejfjj");
u32 ppp_rand_up_iv_scale(u32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; f32 fv=(f32)(s32)a0; fv=fv*a1; return (u32)(s32)fv; }
}  // namespace n001ed7d8

// 001ed7f0 (was src/anon/batch_w280.cpp)
namespace n001ed7f0 {
static inline f32 VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
struct S1 { s32 id; s32 off; void* a; void* b; void* c; u8 two; };
struct T1 { u8 pad[12]; s32* p; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern s32 ke_lns_default_head[] asm("ke_lns_default_head");
union FU { f32 f; s32 i; };
s32 ppp_rand_up_iv_scale(void*, f32) asm("ppp_rand_up_iv_scale");
/*TARGET 001ed7f0*/
// int_float_mul_m1_b
void pppRandUpIV(PppPObj* o, S1* s, T1* t) asm("pppRandUpIV");
// int_float_mul_m1_b
void pppRandUpIV(PppPObj* o, S1* s, T1* t)
{
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (s->id != o->id) return;
    f32 r = VRand();
    if (s->two) r = (r + VRand()) * 0.5f;
    FU* pr = (FU*)(o->work + *t->p);
    pr->f = r;
    s32* d;
    if (s->off != -1) d = (s32*)(o->work + s->off);
    else d = ke_lns_default_head;
    f32 v = pr->f;
    d[0] += ppp_rand_up_iv_scale(s->a, v);  // int_float_mul_m1_b
    d[1] += ppp_rand_up_iv_scale(s->b, pr->f);  // int_float_mul_m1_b
    d[2] += ppp_rand_up_iv_scale(s->c, pr->f);  // int_float_mul_m1_b
}
}  // namespace n001ed7f0

// 001ed978 (was src/anon/tiny_more2.cpp)
namespace n001ed978 {
/*TARGET 001ed978*/
u32 ppp_rand_down_iv_scale(u32 a0,f32 a1,u32 a2,u32 a3) asm("_Z22ppp_rand_down_iv_scalejfjj");
u32 ppp_rand_down_iv_scale(u32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; f32 fv=(f32)(s32)a0; fv=fv*a1; return (u32)(s32)fv; }
}  // namespace n001ed978

// 001ed990 (was src/anon/batch_w1568.cpp)
namespace n001ed990 {
static inline f32 VRand_w1568(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
/* 001ed990 */
s32 ppp_rand_down_iv_scale(f32, s32) asm("ppp_rand_down_iv_scale");
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern s32 ke_lns_default_head[] asm("ke_lns_default_head");
enum E_w1568_ed990 { E_w1568_0 = 0, E_w1568_BIG = 0x7fffffff };
struct P1_w1568_ed990 { s32 id; s32 off; E_w1568_ed990 a; E_w1568_ed990 b; E_w1568_ed990 c; u8 two; };
struct P2_w1568_ed990 { u8 pad[0xc]; s32* off; };
union U_w1568_ed990 { f32 f; s32 v[3]; };
// Effect program: on the start frame picks a random negative factor (averaged with a
// second one if set) and lowers three values (colour or similar) by it.
/*TARGET 001ed990*/
void pppRandDownIV(PppPObj* obj, P1_w1568_ed990* p, P2_w1568_ed990* q) asm("pppRandDownIV");
void pppRandDownIV(PppPObj* obj, P1_w1568_ed990* p, P2_w1568_ed990* q)
{
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (p->id != obj->id) return;
    f32 r = VRand_w1568();
    r = -r;
    if (p->two) r = (r - VRand_w1568()) * 0.5f;
    U_w1568_ed990* fp = (U_w1568_ed990*)(obj->work + *q->off);
    fp->f = r;
    s32* d;
    d = (p->off == -1) ? ke_lns_default_head : ((U_w1568_ed990*)(obj->work + p->off))->v;
    d[0] += ppp_rand_down_iv_scale(fp->f, p->a);
    d[1] += ppp_rand_down_iv_scale(fp->f, p->b);
    d[2] += ppp_rand_down_iv_scale(fp->f, p->c);
}
}  // namespace n001ed990

// 001edb18 (was src/anon/tiny_auto80_queue.cpp)
namespace n001edb18 {
// Particle random step: scales a signed byte value and returns the change.
/*TARGET 001edb18*/
s8 ppp_rand_cv_scale(s8 a0, f32 a1) asm("_Z17ppp_rand_cv_scaleaf");
s8 ppp_rand_cv_scale(s8 a0, f32 a1) {  // fix8_mul_e
    f32 f0 = (f32)a0;
    f32 f12 = (f32)(f0 * a1);
    f12 = (f32)(f12 - f0);
    s32 result = (s32)f12;
    return (s8)result;
}
}  // namespace n001edb18

// 001edb48 (was src/anon/batch_w283.cpp)
namespace n001edb48 {
// VU0 random float in [0,1) (the game's inline vrnext sequence).
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
struct W283_C8 { u8 r, g, b, a; };
struct W283_Arg8 { s32 id; s32 idx; W283_C8 add; u8 flag; };
union W283_FU { f32 f; u8 c; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
u8 ppp_rand_cv_scale(s32, f32) asm("ppp_rand_cv_scale");
/*TARGET 001edb48*/
// fix16_mul_e
void pppRandCV(PppPObj* a0, W283_Arg8* a1, PppCmd* a2) asm("pppRandCV");
// fix16_mul_e
void pppRandCV(PppPObj* a0, W283_Arg8* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    f32 f = vu0Rand();
    if (a1->flag != 0) f = f + vu0Rand(); else f = f + f;
    u8* p = a0->work + *a2->offs;
    ((W283_FU*)(p))->f = f;
    f32* s2 = (f32*)(p);
    s32 idx = a1->idx;
    W283_C8* s1;
    if (idx != -1) s1 = (W283_C8*)(a0->work + idx); else s1 = (W283_C8*)ke_lns_default_head;

    { f32 ff = *s2; s1->r += ppp_rand_cv_scale((s8)a1->add.r, ff); }
    s1->g += ppp_rand_cv_scale((s8)a1->add.g, *s2);  // fix8_mul_e
    s1->b += ppp_rand_cv_scale((s8)a1->add.b, *s2);  // fix8_mul_e
    s1->a += ppp_rand_cv_scale((s8)a1->add.a, *s2);  // fix8_mul_e
}
}  // namespace n001edb48

// 001edce0 (was src/anon/tiny_auto80_queue.cpp)
namespace n001edce0 {
/*TARGET 001edce0*/
s32 ppp_rand_up_cv_scale(s32 a0, f32 a1) asm("_Z20ppp_rand_up_cv_scaleif");
s32 ppp_rand_up_cv_scale(s32 a0, f32 a1) {  // fix8_mul_d
    return (s8)((s32)((f32)(s8)a0 * a1));
}
}  // namespace n001edce0

// 001edd08 (was src/anon/batch_w1572.cpp)
namespace n001edd08 {
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
union W1572_FU { f32 f; u8 c; };
// 0x001d4940: definition moved into src/anon/unit_001d3c08.cpp
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
u8 ppp_rand_up_cv_scale(s32, f32) asm("ppp_rand_up_cv_scale");
// Particle program: rolls a random factor (0..1, or the average of two) and adds that
// share of the per-channel amounts to a byte RGBA colour in the work area.
/*TARGET 001edd08*/
void pppRandUpCV(PppPObj* a0, W1572_Arg8* a1, PppCmd* a2) asm("pppRandUpCV");
void pppRandUpCV(PppPObj* a0, W1572_Arg8* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    f32 f = vu0Rand();
    if (a1->flag != 0) f = (f + vu0Rand()) * 0.5f;
    u8* p = a0->work + *a2->offs;
    ((W1572_FU*)(p))->f = f;
    f32* s2 = (f32*)(p);
    s32 idx = a1->idx;
    W1572_C8* s1;
    if (idx != -1) s1 = (W1572_C8*)(a0->work + idx); else s1 = (W1572_C8*)ke_lns_default_head;

    { f32 ff = *s2; s1->r += ppp_rand_up_cv_scale((s8)a1->add.r, ff); }
    s1->g += ppp_rand_up_cv_scale((s8)a1->add.g, *s2);
    s1->b += ppp_rand_up_cv_scale((s8)a1->add.b, *s2);
    s1->a += ppp_rand_up_cv_scale((s8)a1->add.a, *s2);
}
}  // namespace n001edd08

// 001edea8 (was src/anon/tiny_auto80_queue.cpp)
namespace n001edea8 {
/*TARGET 001edea8*/
s32 ppp_rand_down_cv_scale(s32 a0, f32 a1) asm("_Z22ppp_rand_down_cv_scaleif");
s32 ppp_rand_down_cv_scale(s32 a0, f32 a1) {  // fix8_mul_c
    return (s8)((s32)((f32)(s8)a0 * a1));
}
}  // namespace n001edea8

// 001eded0 (was src/anon/batch_w1572.cpp)
namespace n001eded0 {
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
union W1572_FU { f32 f; u8 c; };
// 0x001d4940: definition moved into src/anon/unit_001d3c08.cpp
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
u8 ppp_rand_down_cv_scale(s32, f32) asm("ppp_rand_down_cv_scale");
// Particle program: rolls a negative random factor (0..-1, or the average of two) and
// adds that share of the per-channel amounts to a byte RGBA colour in the work area.
/*TARGET 001eded0*/
void pppRandDownCV(PppPObj* a0, W1572_Arg8* a1, PppCmd* a2) asm("pppRandDownCV");
void pppRandDownCV(PppPObj* a0, W1572_Arg8* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    f32 f = vu0Rand();
    f = -f;
    if (a1->flag != 0) { f32 g = vu0Rand(); f = (f - g) * 0.5f; }
    u8* p = a0->work + *a2->offs;
    ((W1572_FU*)(p))->f = f;
    f32* s2 = (f32*)(p);
    s32 idx = a1->idx;
    W1572_C8* s1;
    if (idx != -1) s1 = (W1572_C8*)(a0->work + idx); else s1 = (W1572_C8*)ke_lns_default_head;

    { f32 ff = *s2; s1->r += ppp_rand_down_cv_scale((s8)a1->add.r, ff); }
    s1->g += ppp_rand_down_cv_scale((s8)a1->add.g, *s2);
    s1->b += ppp_rand_down_cv_scale((s8)a1->add.b, *s2);
    s1->a += ppp_rand_down_cv_scale((s8)a1->add.a, *s2);
}
}  // namespace n001eded0

// 001ee070 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ee070 {
/*TARGET 001ee070*/
s32 ppp_rand_hcv_scale(s32 a0, f32 a1) asm("_Z18ppp_rand_hcv_scaleif");
s32 ppp_rand_hcv_scale(s32 a0, f32 a1) {  // fix16_mul_e
    f32 v = (f32)(s16)a0;
    return (s16)((s32)(v * a1 - v));
}
}  // namespace n001ee070

// 001ee0a0 (was src/anon/batch_w283.cpp)
namespace n001ee0a0 {
// VU0 random float in [0,1) (the game's inline vrnext sequence).
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
struct W283_C16 { u16 r, g, b, a; };
struct W283_Arg16 { s32 id; s32 idx; W283_C16 add; u8 flag; };
union W283_FU { f32 f; u8 c; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
// fix8_mul_e
u16 ppp_rand_hcv_scale(s32, f32) asm("ppp_rand_hcv_scale");
// Particle program: rolls a random factor (0..2) and adds that share of the per-channel
// amounts to a 16-bit RGBA colour in the work area.
/*TARGET 001ee0a0*/
void pppRandHCV(PppPObj* a0, W283_Arg16* a1, PppCmd* a2) asm("pppRandHCV");
void pppRandHCV(PppPObj* a0, W283_Arg16* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    f32 f = vu0Rand();
    if (a1->flag != 0) f = f + vu0Rand(); else f = f + f;
    u8* p = a0->work + *a2->offs;
    ((W283_FU*)(p))->f = f;
    W283_FU* s2 = (W283_FU*)(p);
    s32 idx = a1->idx;
    W283_C16* s1;
    if (idx != -1) s1 = (W283_C16*)(a0->work + idx); else s1 = (W283_C16*)ke_lns_default_head;

    { f32 ff = s2->f; s1->r += ppp_rand_hcv_scale((s16)a1->add.r, ff); }
    s1->g += ppp_rand_hcv_scale((s16)a1->add.g, s2->f);  // fix16_mul_e
    s1->b += ppp_rand_hcv_scale((s16)a1->add.b, s2->f);  // fix16_mul_e
    s1->a += ppp_rand_hcv_scale((s16)a1->add.a, s2->f);  // fix16_mul_e
}
}  // namespace n001ee0a0

// 001ee238 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ee238 {
/*TARGET 001ee238*/
s32 ppp_rand_up_hcv_scale(s32 a0, f32 a1) asm("_Z21ppp_rand_up_hcv_scaleif");
s32 ppp_rand_up_hcv_scale(s32 a0, f32 a1) {  // fix16_mul_d
    return (s16)((s32)((f32)(s16)a0 * a1));
}
}  // namespace n001ee238

// 001ee260 (was src/anon/batch_w1572.cpp)
namespace n001ee260 {
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
union W1572_FU { f32 f; u8 c; };
// 0x001d4940: definition moved into src/anon/unit_001d3c08.cpp
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
u16 ppp_rand_up_hcv_scale(s32, f32) asm("ppp_rand_up_hcv_scale");
// Particle program: rolls a random factor (0..1, or the average of two) and adds that
// share of the per-channel amounts to a 16-bit RGBA colour in the work area.
/*TARGET 001ee260*/
void pppRandUpHCV(PppPObj* a0, W1572_Arg16* a1, PppCmd* a2) asm("pppRandUpHCV");
void pppRandUpHCV(PppPObj* a0, W1572_Arg16* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    f32 f = vu0Rand();
    if (a1->flag != 0) f = (f + vu0Rand()) * 0.5f;
    u8* p = a0->work + *a2->offs;
    ((W1572_FU*)(p))->f = f;
    W1572_FU* s2 = (W1572_FU*)(p);
    s32 idx = a1->idx;
    W1572_C16* s1;
    if (idx != -1) s1 = (W1572_C16*)(a0->work + idx); else s1 = (W1572_C16*)ke_lns_default_head;

    { f32 ff = s2->f; s1->r += ppp_rand_up_hcv_scale((s16)a1->add.r, ff); }
    s1->g += ppp_rand_up_hcv_scale((s16)a1->add.g, s2->f);
    s1->b += ppp_rand_up_hcv_scale((s16)a1->add.b, s2->f);
    s1->a += ppp_rand_up_hcv_scale((s16)a1->add.a, s2->f);
}
}  // namespace n001ee260

// 001ee400 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ee400 {
/*TARGET 001ee400*/
s32 ppp_rand_down_hcv_scale(s32 a0, f32 a1) asm("_Z23ppp_rand_down_hcv_scaleif");
s32 ppp_rand_down_hcv_scale(s32 a0, f32 a1) {  // fix16_mul_c
    return (s16)((s32)((f32)(s16)a0 * a1));
}
}  // namespace n001ee400

// 001ee428 (was src/anon/batch_w1572.cpp)
namespace n001ee428 {
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
union W1572_FU { f32 f; u8 c; };
// 0x001d4940: definition moved into src/anon/unit_001d3c08.cpp
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
u16 ppp_rand_down_hcv_scale(s32, f32) asm("ppp_rand_down_hcv_scale");
// Particle program: rolls a negative random factor (0..-1, or the average of two) and
// adds that share of the per-channel amounts to a 16-bit RGBA colour in the work area.
/*TARGET 001ee428*/
void pppRandDownHCV(PppPObj* a0, W1572_Arg16* a1, PppCmd* a2) asm("pppRandDownHCV");
void pppRandDownHCV(PppPObj* a0, W1572_Arg16* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    f32 f = vu0Rand();
    f = -f;
    if (a1->flag != 0) { f32 g = vu0Rand(); f = (f - g) * 0.5f; }
    u8* p = a0->work + *a2->offs;
    ((W1572_FU*)(p))->f = f;
    W1572_FU* s2 = (W1572_FU*)(p);
    s32 idx = a1->idx;
    W1572_C16* s1;
    if (idx != -1) s1 = (W1572_C16*)(a0->work + idx); else s1 = (W1572_C16*)ke_lns_default_head;

    { f32 ff = s2->f; s1->r += ppp_rand_down_hcv_scale((s16)a1->add.r, ff); }
    s1->g += ppp_rand_down_hcv_scale((s16)a1->add.g, s2->f);
    s1->b += ppp_rand_down_hcv_scale((s16)a1->add.b, s2->f);
    s1->a += ppp_rand_down_hcv_scale((s16)a1->add.a, s2->f);
}
}  // namespace n001ee428

// 001ee5c8 (was src/anon/tiny_more2.cpp)
namespace n001ee5c8 {
/*TARGET 001ee5c8*/
f32 ppp_srand_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) asm("_Z18ppp_srand_fv_scaleffjj");
f32 ppp_srand_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; f32 v=a0*a1; return v-a0; }
}  // namespace n001ee5c8

// 001ee5d8 (was src/anon/batch_w54.cpp)
namespace n001ee5d8 {
/*TARGET 001ee5d8*/
// VU0 random float in [0,1) (R register); one or two samples
f32 ppp_srand_fv_vrand2(u8 two) asm("ppp_srand_fv_vrand2");
// VU0 random float in [0,1) (R register); one or two samples
f32 ppp_srand_fv_vrand2(u8 two) {
    f32 r, r2;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    if (two) {
        asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
                     "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                     "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                     "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                     "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                     "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                     "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                     : "=r"(r2) : : "$8");
        return r + r2;
    }
    return r + r;
}
}  // namespace n001ee5d8

// 001ee670 (was src/anon/batch_w1835.cpp)
namespace n001ee670 {
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern W1835V3 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_fv_vrand2(u8) asm("ppp_srand_fv_vrand2");
f32 ppp_srand_fv_scale(f32, f32) asm("ppp_srand_fv_scale");
// Particle step: adds a random signed offset per axis to three floats of the part (or
// the default target). Three random values are made once per part and scaled per axis.
/*TARGET 001ee670*/
void pppSRandFV(PppPObj* self, W1835Src* p, PppCmd* q) asm("pppSRandFV");
void pppSRandFV(PppPObj* self, W1835Src* p, PppCmd* q) {
    f32* t;
    W1835V3* d;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (self->id == 0) {
        t = (f32*)(self->work + *q->offs);
        t[0] = ppp_srand_fv_vrand2(p->k);
        t[1] = ppp_srand_fv_vrand2(p->k);
        t[2] = ppp_srand_fv_vrand2(p->k);
    } else {
        if (p->id != self->id) return;
        t = (f32*)(self->work + *q->offs);
    }
    if (p->off != -1) d = (W1835V3*)(self->work + p->off);
    else d = &ke_lns_default_head;
    f32 b0 = t[0];
    d->x += ppp_srand_fv_scale(p->v.x, b0);
    d->y += ppp_srand_fv_scale(p->v.y, t[1]);
    d->z += ppp_srand_fv_scale(p->v.z, t[2]);
}
}  // namespace n001ee670

// 001ee7a0 (was src/anon/tiny_more.cpp)
namespace n001ee7a0 {
/*TARGET 001ee7a0*/
f32 ppp_srand_up_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) asm("_Z21ppp_srand_up_fv_scaleffjj");
f32 ppp_srand_up_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; return a0 * a1; }
}  // namespace n001ee7a0

// 001ee7a8 (was src/anon/batch_wcx.cpp)
namespace n001ee7a8 {
static inline f32 VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
// Particle random step: returns a random value, averaged with a second one if asked.
/*TARGET 001ee7a8*/
f32 ppp_srand_up_fv_vrand2(u8 two) asm("ppp_srand_up_fv_vrand2");
f32 ppp_srand_up_fv_vrand2(u8 two)
{
    f32 r = VRand();
    if (two) r = (r + VRand()) * 0.5f;
    return r;
}
}  // namespace n001ee7a8

// 001ee850 (was src/anon/batch_w1835.cpp)
namespace n001ee850 {
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern W1835V3 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_up_fv_vrand2(u8) asm("ppp_srand_up_fv_vrand2");
f32 ppp_srand_up_fv_scale(f32, f32) asm("ppp_srand_up_fv_scale");
// Particle step: adds a random upward offset per axis to three floats of the part (or
// the default target). Three random values are made once per part and scaled per axis.
/*TARGET 001ee850*/
void pppSRandUpFV(PppPObj* self, W1835Src* p, PppCmd* q) asm("pppSRandUpFV");
void pppSRandUpFV(PppPObj* self, W1835Src* p, PppCmd* q) {
    f32* t;
    W1835V3* d;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (self->id == 0) {
        t = (f32*)(self->work + *q->offs);
        t[0] = ppp_srand_up_fv_vrand2(p->k);
        t[1] = ppp_srand_up_fv_vrand2(p->k);
        t[2] = ppp_srand_up_fv_vrand2(p->k);
    } else {
        if (p->id != self->id) return;
        t = (f32*)(self->work + *q->offs);
    }
    if (p->off != -1) d = (W1835V3*)(self->work + p->off);
    else d = &ke_lns_default_head;
    f32 b0 = t[0];
    d->x += ppp_srand_up_fv_scale(p->v.x, b0);
    d->y += ppp_srand_up_fv_scale(p->v.y, t[1]);
    d->z += ppp_srand_up_fv_scale(p->v.z, t[2]);
}
}  // namespace n001ee850

// 001ee980 (was src/anon/tiny_more.cpp)
namespace n001ee980 {
/*TARGET 001ee980*/
f32 ppp_srand_down_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) asm("_Z23ppp_srand_down_fv_scaleffjj");
f32 ppp_srand_down_fv_scale(f32 a0,f32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; return a0 * a1; }
}  // namespace n001ee980

// 001ee988 (was src/anon/batch_wcx.cpp)
namespace n001ee988 {
static inline f32 VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
// Particle random step: returns a negative random value, averaged with a second one if asked.
/*TARGET 001ee988*/
f32 ppp_srand_down_fv_vrand2(u8 two) asm("ppp_srand_down_fv_vrand2");
f32 ppp_srand_down_fv_vrand2(u8 two)
{
    f32 r = VRand();
    r = -r;
    if (two) r = (r - VRand()) * 0.5f;
    return r;
}
}  // namespace n001ee988

// 001eea30 (was src/anon/batch_w1835.cpp)
namespace n001eea30 {
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern W1835V3 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_down_fv_vrand2(u8) asm("ppp_srand_down_fv_vrand2");
f32 ppp_srand_down_fv_scale(f32, f32) asm("ppp_srand_down_fv_scale");
// Particle step: adds a random downward offset per axis to three floats of the part (or
// the default target). Three random values are made once per part and scaled per axis.
/*TARGET 001eea30*/
void pppSRandDownFV(PppPObj* self, W1835Src* p, PppCmd* q) asm("pppSRandDownFV");
void pppSRandDownFV(PppPObj* self, W1835Src* p, PppCmd* q) {
    f32* t;
    W1835V3* d;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (self->id == 0) {
        t = (f32*)(self->work + *q->offs);
        t[0] = ppp_srand_down_fv_vrand2(p->k);
        t[1] = ppp_srand_down_fv_vrand2(p->k);
        t[2] = ppp_srand_down_fv_vrand2(p->k);
    } else {
        if (p->id != self->id) return;
        t = (f32*)(self->work + *q->offs);
    }
    if (p->off != -1) d = (W1835V3*)(self->work + p->off);
    else d = &ke_lns_default_head;
    f32 b0 = t[0];
    d->x += ppp_srand_down_fv_scale(p->v.x, b0);
    d->y += ppp_srand_down_fv_scale(p->v.y, t[1]);
    d->z += ppp_srand_down_fv_scale(p->v.z, t[2]);
}
}  // namespace n001eea30

// 001eeb60 (was src/anon/tiny_auto80_queue.cpp)
namespace n001eeb60 {
/*TARGET 001eeb60*/
s32 ppp_srand_cv_scale(s32 a0, f32 a1) asm("_Z18ppp_srand_cv_scaleif");
s32 ppp_srand_cv_scale(s32 a0, f32 a1) {  // fix8_mul_sub
    f32 v = (f32)(s8)a0;
    return (s8)((s32)(v * a1 - v));
}
}  // namespace n001eeb60

// 001eeb90 (was src/anon/batch_w55.cpp)
namespace n001eeb90 {
// Random float in [0,1) from the VU0 R register.
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
/*TARGET 001eeb90*/
// Sum of two VU0 randoms, or twice one.
f32 ppp_srand_cv_vrand2(u8 a) asm("ppp_srand_cv_vrand2");
// Sum of two VU0 randoms, or twice one.
f32 ppp_srand_cv_vrand2(u8 a) {
    f32 r = vu0Rand();
    if (a) return r + vu0Rand();
    return r + r;
}
}  // namespace n001eeb90

// 001eec28 (was src/anon/batch_w264.cpp)
namespace n001eec28 {
extern u32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_cv_vrand2(u8) asm("ppp_srand_cv_vrand2");
s8 ppp_srand_cv_scale(s8, f32) asm("ppp_srand_cv_scale");
/*TARGET 001eec28*/
// fix8_mul_sub
void pppSRandCV(PppPObj* base, const W264In8* in, PppCmd* desc) asm("pppSRandCV");
// fix8_mul_sub
void pppSRandCV(PppPObj* base, const W264In8* in, PppCmd* desc)
{
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in->id != (u32)base->id) return;
    u32 off = (u32)*desc->offs;
    f32 t = ppp_srand_cv_vrand2(in->k);
    u8* p = (u8*)base + off;
    f32* q = (f32*)((PppPObj*)p)->work;
    q[0] = t;
    q[1] = ppp_srand_cv_vrand2(in->k);
    q[2] = ppp_srand_cv_vrand2(in->k);
    q[3] = ppp_srand_cv_vrand2(in->k);
    if (in->o != -1) p = base->work + in->o;
    else p = (u8*)&ke_lns_default_head;
    f32 v = q[0];
    s8 r = ppp_srand_cv_scale(in->c[0], v);  // fix8_mul_sub
    s8 c = in->c[1];
    p[0] = r + p[0];
    r = ppp_srand_cv_scale(c, q[1]);  // fix8_mul_sub
    c = in->c[2];
    p[1] = r + p[1];
    r = ppp_srand_cv_scale(c, q[2]);  // fix8_mul_sub
    c = in->c[3];
    p[2] = r + p[2];
    p[3] = ppp_srand_cv_scale(c, q[3]) + p[3];
}
}  // namespace n001eec28

// 001eed60 (was src/anon/tiny_auto80_queue.cpp)
namespace n001eed60 {
/*TARGET 001eed60*/
s32 ppp_srand_up_cv_scale(s32 a0, f32 a1) asm("_Z21ppp_srand_up_cv_scaleif");
s32 ppp_srand_up_cv_scale(s32 a0, f32 a1) {  // fix8_mul_b
    return (s8)((s32)((f32)(s8)a0 * a1));
}
}  // namespace n001eed60

// 001eed88 (was src/anon/batch_w66.cpp)
namespace n001eed88 {
// 0x001cbc50: definition moved into src/anon/unit_001ca8e0.cpp
// ---- 001eed88
static inline f32 rnd01(void) {
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
// Returns a random number from 0 to 1, or the average of two if asked.
/*TARGET 001eed88*/
f32 ppp_srand_up_cv_vrand2(u8 a) asm("ppp_srand_up_cv_vrand2");
f32 ppp_srand_up_cv_vrand2(u8 a) {
    f32 r = rnd01();
    if (a) r = (r + rnd01()) * 0.5f;
    return r;
}
}  // namespace n001eed88

// 001eee30 (was src/anon/batch_w264.cpp)
namespace n001eee30 {
extern u32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_up_cv_vrand2(u8) asm("ppp_srand_up_cv_vrand2");
s8 ppp_srand_up_cv_scale(s8, f32) asm("ppp_srand_up_cv_scale");
/*TARGET 001eee30*/
// fix8_mul_b
void pppSRandUpCV(PppPObj* base, const W264In8* in, PppCmd* desc) asm("pppSRandUpCV");
// fix8_mul_b
void pppSRandUpCV(PppPObj* base, const W264In8* in, PppCmd* desc)
{
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in->id != (u32)base->id) return;
    u32 off = (u32)*desc->offs;
    f32 t = ppp_srand_up_cv_vrand2(in->k);
    u8* p = (u8*)base + off;
    f32* q = (f32*)((PppPObj*)p)->work;
    q[0] = t;
    q[1] = ppp_srand_up_cv_vrand2(in->k);
    q[2] = ppp_srand_up_cv_vrand2(in->k);
    q[3] = ppp_srand_up_cv_vrand2(in->k);
    if (in->o != -1) p = base->work + in->o;
    else p = (u8*)&ke_lns_default_head;
    f32 v = q[0];
    s8 r = ppp_srand_up_cv_scale(in->c[0], v);  // fix8_mul_b
    s8 c = in->c[1];
    p[0] = r + p[0];
    r = ppp_srand_up_cv_scale(c, q[1]);  // fix8_mul_b
    c = in->c[2];
    p[1] = r + p[1];
    r = ppp_srand_up_cv_scale(c, q[2]);  // fix8_mul_b
    c = in->c[3];
    p[2] = r + p[2];
    p[3] = ppp_srand_up_cv_scale(c, q[3]) + p[3];
}
}  // namespace n001eee30

// 001eef68 (was src/anon/tiny_auto80_queue.cpp)
namespace n001eef68 {
/*TARGET 001eef68*/
s32 ppp_srand_down_cv_scale(s32 a0, f32 a1) asm("_Z23ppp_srand_down_cv_scaleif");
s32 ppp_srand_down_cv_scale(s32 a0, f32 a1) {  // fix8_mul
    return (s8)((s32)((f32)(s8)a0 * a1));
}
}  // namespace n001eef68

// 001eef90 (was src/anon/batch_w66.cpp)
namespace n001eef90 {
// 0x001cbc50: definition moved into src/anon/unit_001ca8e0.cpp
// ---- 001eed88
static inline f32 rnd01(void) {
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
// Particle random step: returns a negative random value, averaged with a second one if asked.
/*TARGET 001eef90*/
f32 ppp_srand_down_cv_vrand2(u8 a) asm("ppp_srand_down_cv_vrand2");
f32 ppp_srand_down_cv_vrand2(u8 a) {
    f32 r = rnd01();
    r = -r;
    if (a) r = (r - rnd01()) * 0.5f;
    return r;
}
}  // namespace n001eef90

// 001ef038 (was src/anon/batch_w1840_nsa.cpp)
namespace n001ef038 {
// 001ef038: per-channel random colour offset (u8 channels)
struct W1840C8 { u8 r, g, b, a; };
struct W1840Arg8 { s32 id; s32 idx; W1840C8 add; u8 flag; };
union W1840FU { f32 f; u8 c; };
extern s32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head[] asm("ke_lns_default_head");
f32 ppp_srand_down_cv_vrand2(u8) asm("ppp_srand_down_cv_vrand2");
s8 ppp_srand_down_cv_scale(s32, f32) asm("ppp_srand_down_cv_scale");
// Particle program: rolls a separate negative random factor for each of R, G, B and A
// and adds that share of the per-channel amounts to a byte RGBA colour in the work area.
/*TARGET 001ef038*/
void pppSRandDownCV(PppPObj* a0, W1840Arg8* a1, PppCmd* a2) asm("pppSRandDownCV");
void pppSRandDownCV(PppPObj* a0, W1840Arg8* a1, PppCmd* a2) {
    if (ppp_stop != 0) return;
    if ((ppp_part_mng->flags & 0xff0000ff00ULL) != 0) return;
    if (a1->id != a0->id) return;
    u8* p = a0->work + *a2->offs;
    ((W1840FU*)(p))->f = ppp_srand_down_cv_vrand2(a1->flag);
    f32* s3 = (f32*)(p);
    s3[1] = ppp_srand_down_cv_vrand2(a1->flag);
    s3[2] = ppp_srand_down_cv_vrand2(a1->flag);
    ((W1840FU*)&s3[3])->f = ppp_srand_down_cv_vrand2(a1->flag);
    s32 idx = a1->idx;
    W1840C8* s0;
    if (idx != -1) s0 = (W1840C8*)(a0->work + idx); else s0 = (W1840C8*)ke_lns_default_head;
    { f32 ff = s3[0]; s0->r += ppp_srand_down_cv_scale((s8)a1->add.r, ff); }
    s0->g += ppp_srand_down_cv_scale((s8)a1->add.g, s3[1]);
    s0->b += ppp_srand_down_cv_scale((s8)a1->add.b, s3[2]);
    s0->a += ppp_srand_down_cv_scale((s8)a1->add.a, s3[3]);
}
}  // namespace n001ef038

// 001ef170 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ef170 {
/*TARGET 001ef170*/
s32 ppp_srand_hcv_scale(s32 a0, f32 a1) asm("_Z19ppp_srand_hcv_scaleif");
s32 ppp_srand_hcv_scale(s32 a0, f32 a1) {  // fix16_mul_sub
    f32 v = (f32)(s16)a0;
    return (s16)((s32)(v * a1 - v));
}
}  // namespace n001ef170

// 001ef1a0 (was src/anon/batch_w56.cpp)
namespace n001ef1a0 {
// 0x001d77a0: definition moved into src/anon/unit_001d7458.cpp

// 001ef1a0: VU0 random number(s)
static inline f32 vu0_rand(void)
{
    f32 x;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(x) : : "$8");
    return x;
}
// Particle random step: returns a random value doubled, or the sum of two random values.
/*TARGET 001ef1a0*/
f32 ppp_srand_hcv_vrand2(u8 a) asm("ppp_srand_hcv_vrand2");
f32 ppp_srand_hcv_vrand2(u8 a)
{
    f32 x = vu0_rand();
    if (a) return x + vu0_rand();
    return x + x;
}
}  // namespace n001ef1a0

// 001ef238 (was src/anon/batch_w264.cpp)
namespace n001ef238 {
union W264H { u16 h; u8 b; };
extern u32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_hcv_vrand2(u8) asm("ppp_srand_hcv_vrand2");
s16 ppp_srand_hcv_scale(s16, f32) asm("ppp_srand_hcv_scale");
/*TARGET 001ef238*/
// fix16_mul_sub
void pppSRandHCV(PppPObj* base, const W264In16* in, PppCmd* desc) asm("pppSRandHCV");
// fix16_mul_sub
void pppSRandHCV(PppPObj* base, const W264In16* in, PppCmd* desc)
{
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in->id != (u32)base->id) return;
    u32 off = (u32)*desc->offs;
    f32 t = ppp_srand_hcv_vrand2(in->k);
    u8* p = (u8*)base + off;
    f32* q = (f32*)((PppPObj*)p)->work;
    q[0] = t;
    q[1] = ppp_srand_hcv_vrand2(in->k);
    q[2] = ppp_srand_hcv_vrand2(in->k);
    q[3] = ppp_srand_hcv_vrand2(in->k);
    if (in->o != -1) p = base->work + in->o;
    else p = (u8*)&ke_lns_default_head;
    f32 v = q[0];
    s16 r = ppp_srand_hcv_scale(in->c[0], v);  // fix16_mul_sub
    s16 c = in->c[1];
    ((W264H*)p)[0].h = r + ((W264H*)p)[0].h;
    r = ppp_srand_hcv_scale(c, q[1]);  // fix16_mul_sub
    c = in->c[2];
    ((W264H*)p)[1].h = r + ((W264H*)p)[1].h;
    r = ppp_srand_hcv_scale(c, q[2]);  // fix16_mul_sub
    c = in->c[3];
    ((W264H*)p)[2].h = r + ((W264H*)p)[2].h;
    ((W264H*)p)[3].h = ppp_srand_hcv_scale(c, q[3]) + ((W264H*)p)[3].h;
}
}  // namespace n001ef238

// 001ef370 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ef370 {
/*TARGET 001ef370*/
s32 ppp_srand_up_hcv_scale(s32 a0, f32 a1) asm("_Z22ppp_srand_up_hcv_scaleif");
s32 ppp_srand_up_hcv_scale(s32 a0, f32 a1) {  // fix16_mul_b
    return (s8)((s32)((f32)(s16)a0 * a1));
}
}  // namespace n001ef370

// 001ef398 (was src/anon/batch_w67.cpp)
namespace n001ef398 {
// Random float in [0,1) from the VU0 R register.
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
/*TARGET 001ef398*/
// 001ef398: random float, averaged with a second one when asked
f32 ppp_srand_up_hcv_vrand2(u8 a) asm("ppp_srand_up_hcv_vrand2");
// 001ef398: random float, averaged with a second one when asked
f32 ppp_srand_up_hcv_vrand2(u8 a)
{
    f32 x = vu0Rand();
    if (a) x = (x + vu0Rand()) * 0.5f;
    return x;
}
}  // namespace n001ef398

// 001ef440 (was src/anon/batch_w264.cpp)
namespace n001ef440 {
union W264H { u16 h; u8 b; };
extern u32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_up_hcv_vrand2(u8) asm("ppp_srand_up_hcv_vrand2");
s8 ppp_srand_up_hcv_scale(s16, f32) asm("ppp_srand_up_hcv_scale");
/*TARGET 001ef440*/
// fix16_mul_b
void pppSRandUpHCV(PppPObj* base, const W264In16* in, PppCmd* desc) asm("pppSRandUpHCV");
// fix16_mul_b
void pppSRandUpHCV(PppPObj* base, const W264In16* in, PppCmd* desc)
{
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in->id != (u32)base->id) return;
    u32 off = (u32)*desc->offs;
    f32 t = ppp_srand_up_hcv_vrand2(in->k);
    u8* p = (u8*)base + off;
    f32* q = (f32*)((PppPObj*)p)->work;
    q[0] = t;
    q[1] = ppp_srand_up_hcv_vrand2(in->k);
    q[2] = ppp_srand_up_hcv_vrand2(in->k);
    q[3] = ppp_srand_up_hcv_vrand2(in->k);
    if (in->o != -1) p = base->work + in->o;
    else p = (u8*)&ke_lns_default_head;
    f32 v = q[0];
    s8 r = ppp_srand_up_hcv_scale(in->c[0], v);  // fix16_mul_b
    s16 c = in->c[1];
    ((W264H*)p)[0].h = r + ((W264H*)p)[0].h;
    r = ppp_srand_up_hcv_scale(c, q[1]);  // fix16_mul_b
    c = in->c[2];
    ((W264H*)p)[1].h = r + ((W264H*)p)[1].h;
    r = ppp_srand_up_hcv_scale(c, q[2]);  // fix16_mul_b
    c = in->c[3];
    ((W264H*)p)[2].h = r + ((W264H*)p)[2].h;
    ((W264H*)p)[3].h = ppp_srand_up_hcv_scale(c, q[3]) + ((W264H*)p)[3].h;
}
}  // namespace n001ef440

// 001ef578 (was src/anon/tiny_auto80_queue.cpp)
namespace n001ef578 {
/*TARGET 001ef578*/
s32 ppp_srand_down_hcv_scale(s32 a0, f32 a1) asm("_Z24ppp_srand_down_hcv_scaleif");
s32 ppp_srand_down_hcv_scale(s32 a0, f32 a1) {  // fix16_mul
    return (s8)((s32)((f32)(s16)a0 * a1));
}
}  // namespace n001ef578

// 001ef5a0 (was src/anon/batch_w67.cpp)
namespace n001ef5a0 {
// Random float in [0,1) from the VU0 R register.
static inline f32 vu0Rand(void) {
    f32 f;
    asm volatile("addi $8, $0, -1\n\t"
                 "qmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\t"
                 "vadd.x $vf1, $vf1, $vf2\n\t"
                 "qmfc2 %0, $vf1"
                 : "=r"(f) : : "$8");
    return f;
}
/*TARGET 001ef5a0*/
// 001ef5a0: negative random float, averaged with a second one when asked
f32 ppp_srand_down_hcv_vrand2(u8 a) asm("ppp_srand_down_hcv_vrand2");
// 001ef5a0: negative random float, averaged with a second one when asked
f32 ppp_srand_down_hcv_vrand2(u8 a)
{
    f32 x = vu0Rand();
    x = -x;
    if (a) x = (x - vu0Rand()) * 0.5f;
    return x;
}
}  // namespace n001ef5a0

// 001ef648 (was src/anon/batch_w264.cpp)
namespace n001ef648 {
union W264H { u16 h; u8 b; };
extern u32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
extern u8 ke_lns_default_head asm("ke_lns_default_head");
f32 ppp_srand_down_hcv_vrand2(u8) asm("ppp_srand_down_hcv_vrand2");
s8 ppp_srand_down_hcv_scale(s16, f32) asm("ppp_srand_down_hcv_scale");
/*TARGET 001ef648*/
// fix16_mul
void pppSRandDownHCV(PppPObj* base, const W264In16* in, PppCmd* desc) asm("pppSRandDownHCV");
// fix16_mul
void pppSRandDownHCV(PppPObj* base, const W264In16* in, PppCmd* desc)
{
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in->id != (u32)base->id) return;
    u32 off = (u32)*desc->offs;
    f32 t = ppp_srand_down_hcv_vrand2(in->k);
    u8* p = (u8*)base + off;
    f32* q = (f32*)((PppPObj*)p)->work;
    q[0] = t;
    q[1] = ppp_srand_down_hcv_vrand2(in->k);
    q[2] = ppp_srand_down_hcv_vrand2(in->k);
    q[3] = ppp_srand_down_hcv_vrand2(in->k);
    if (in->o != -1) p = base->work + in->o;
    else p = (u8*)&ke_lns_default_head;
    f32 v = q[0];
    s8 r = ppp_srand_down_hcv_scale(in->c[0], v);  // fix16_mul
    s16 c = in->c[1];
    ((W264H*)p)[0].h = r + ((W264H*)p)[0].h;
    r = ppp_srand_down_hcv_scale(c, q[1]);  // fix16_mul
    c = in->c[2];
    ((W264H*)p)[1].h = r + ((W264H*)p)[1].h;
    r = ppp_srand_down_hcv_scale(c, q[2]);  // fix16_mul
    c = in->c[3];
    ((W264H*)p)[2].h = r + ((W264H*)p)[2].h;
    ((W264H*)p)[3].h = ppp_srand_down_hcv_scale(c, q[3]) + ((W264H*)p)[3].h;
}
}  // namespace n001ef648

