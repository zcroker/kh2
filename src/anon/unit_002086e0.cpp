/*
 * System overview: particle ("ppp") model emitter programs (MegaBirth).
 * What it does in the game: megabirth_model_update allocates the part arrays on first use (176
 *   bytes per part plus optional extras), stores the normalised direction and updates the emitter;
 *   the spawn slot update ticks live slots and spawns free ones after a delay (up to a max per
 *   call); megabirth_model_reset_matrix resets a model's matrix, multiplying in the view matrix for
 *   billboards.
 * Globals: ppp_view_matrix. Connections: unit_002090c0.cpp (draw and cleanup of the same emitter).
 */
// Linked unit 0x002086e0-0x00208a30 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "unit_001e8ac8_ppp.h"
typedef f32 FMTX65b[4][4] __attribute__((aligned(16)));
typedef f32 FMTX206[4][4] __attribute__((aligned(16)));
typedef f32 FMTX208[4][4] __attribute__((aligned(16)));

// 002086e0 (was src/anon/batch_w98.cpp)
namespace n002086e0 {
// 00228ab0: moved to src/anon/unit_00228618.cpp (linked unit)

struct O208 { u8 pad[16]; u8* items; u8* b; u8* c; s32 n; u16 f32; };
struct A208 { u8 pad[30]; u16 max; u16 delay; };
// One 176-byte particle slot of O208::items.
struct MbPart { u8 pad_0x0[0x40]; u16 alive; u8 pad_0x42[0xb0 - 0x42]; };
typedef char check_MbPart_alive[(offsetof(MbPart, alive) == 0x40) ? 1 : -1];
typedef char check_MbPart_size[(sizeof(MbPart) == 0xb0) ? 1 : -1];
extern u32 ppp_stop asm("ppp_stop");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
void megabirth_model_calc(O208*, A208*, MbPart*, u32, u8*) asm("megabirth_model_calc");
void megabirth_model_birth(O208*, A208*, u32, MbPart*, u8*, u8*) asm("megabirth_model_birth");
/*TARGET 002086e0*/
// Updates spawn slots: live ones tick, free ones spawn after the delay (up to max per call).
void megabirth_model_update(O208* o, A208* a, u32 arg) asm("megabirth_model_update");
// Updates spawn slots: live ones tick, free ones spawn after the delay (up to max per call).
void megabirth_model_update(O208* o, A208* a, u32 arg) {
    s32 cnt = 0;
    MbPart* it = (MbPart*)o->items;
    u8* b = o->b;
    u8* c = o->c;
    s32 n = o->n;
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    o->f32++;
    for (s32 i = 0; i < n; i++) {
        if (it->alive) {
            megabirth_model_calc(o, a, it, arg, c);
        } else if (a->delay <= o->f32 && cnt < a->max) {
            megabirth_model_birth(o, a, arg, it, b, c);
            cnt++;
        }
        if (b) b += 64;
        if (c) c += 32;
        it++;
    }
    if (cnt > 0) o->f32 = 0;
}
}  // namespace n002086e0

// 00208828 (was gap, written for the unit)
namespace n00208828 {
struct EmH { f32 v[4]; u8* parts; u8* p20; u8* p24; s32 count; };
struct CtxG { u8 pad0[12]; s32* off; };
// MegaBirth model program input record (A208 in n002086e0 is the same record).
struct MbDef {
    u8 pad_0x0[0x1c];
    u16 count;                 // 0x1c number of particle slots to allocate
    u8 pad_0x1e[0xd0 - 0x1e];
    f32 dir[3];                // 0xd0 normalised into EmH::v
    u8 pad_0xdc[0x101 - 0xdc];
    u8 use_p24;                // 0x101 non-zero: allocate EmH::p24 (32 bytes per slot)
    u8 pad_0x102[4];
    u8 use_p20;                // 0x106 non-zero: allocate EmH::p20 (64 bytes per slot)
};
typedef char check_MbDef_count[(offsetof(MbDef, count) == 0x1c) ? 1 : -1];
typedef char check_MbDef_dir[(offsetof(MbDef, dir) == 0xd0) ? 1 : -1];
typedef char check_MbDef_use_p24[(offsetof(MbDef, use_p24) == 0x101) ? 1 : -1];
typedef char check_MbDef_use_p20[(offsetof(MbDef, use_p20) == 0x106) ? 1 : -1];
extern u8* ppp_data_header asm("ppp_data_header");
u8* pppAlloc(u8*, s32) asm("pppAlloc");
void memset(u8*, s32, s32) asm("_Z6memsetjjjj");
void sceVu0Normalize(EmH*, EmH*) asm("sceVu0Normalize");
s32 megabirth_model_can_update(EmH*, MbDef*) asm("megabirth_model_can_update");
void megabirth_model_update(EmH*, MbDef*, u8*) asm("megabirth_model_update");
// Particle emitter of models: on first use allocates the part arrays (176 bytes per part
// plus the optional extra arrays) and stores the normalized direction, then updates the
// emitter when allowed.
void func_00208828(u8* base, MbDef* d, CtxG* c) asm("func_00208828");
void func_00208828(u8* base, MbDef* d, CtxG* c) {
    EmH* e = (EmH*)(base + c->off[2] + 160);
    u8* w = base + c->off[1] + 160;
    if (e->parts == 0) {
        e->count = d->count;
        if ((e->parts = pppAlloc(ppp_data_header, e->count * 176)) != 0)
            memset(e->parts, 0, e->count * 176);
        if (d->use_p20) {
            if ((e->p20 = pppAlloc(ppp_data_header, e->count << 6)) != 0)
                memset(e->p20, 0, e->count << 6);
        }
        if (d->use_p24) {
            if ((e->p24 = pppAlloc(ppp_data_header, e->count << 5)) != 0)
                memset(e->p24, 0, e->count << 5);
        }
        e->v[0] = d->dir[0];
        e->v[1] = d->dir[1];
        e->v[2] = d->dir[2];
        *(s32*)&e->v[3] = 0;
        sceVu0Normalize(e, e);
    }
    if (megabirth_model_can_update(e, d)) { void (*f)(EmH*, MbDef*, u8*) = megabirth_model_update; f(e, d, w); }
}
}  // namespace n00208828

// 00208978 (was src/anon/batch_wcx2.cpp)
namespace n00208978 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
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
// 0x001e2298: definition moved into src/anon/unit_001e0cb8.cpp

// --------------------
// Emitter state (EmH in n00208828); only the word at 0x14 is read here.
struct EmR { f32 v[4]; u8* parts; s32 p20; };
typedef char check_EmR_p20[(offsetof(EmR, p20) == 0x14) ? 1 : -1];
extern u8 ppp_view_matrix[] asm("ppp_view_matrix");
extern u8* ppp_cur_pobj asm("ppp_cur_pobj");
void func_002f4000_x8625(void*, u8*, EmR*) asm("sceVu0UnitMatrix");
void func_002f3d08_x8626(void*, u8*, u8*) asm("sceVu0MulMatrix");
// Resets an effect model's matrix, multiplying in the view matrix for the billboard
// types.
/*TARGET 00208978*/
void megabirth_model_reset_matrix(void* a, u8* b, EmR* c) asm("megabirth_model_reset_matrix");
void megabirth_model_reset_matrix(void* a, u8* b, EmR* c) {
    s32 n = c->p20;
    func_002f4000_x8625(a, b, c);
    switch (b[38]) {
    case 0: case 2: case 4: case 6: case 8:
    default:
        if (n == 0) func_002f3d08_x8626(a, ppp_view_matrix, ppp_cur_pobj + 16);
        break;
    case 1: case 3: case 5: case 7: case 9:
        func_002f3d08_x8626(a, ppp_view_matrix, ppp_cur_pobj + 16);
        break;
    }
}
}  // namespace n00208978

