/*
 * System overview: the "MegaBirth" model particle emitter of the ryj particle programs.
 * What it does in the game: an effect part that spawns model particles: each frame it moves them
 *   (acceleration, velocity, position, scale), sets their matrices from rotation and scale, fades
 *   them by distance and draws them; user control parts draw extra shapes.
 * Main functions: the emitter set-up, megabirth_model_filter_update, set_matrix,
 *   pppRyjDrawMegaBirthModelFilter, pppRyjMegaBirthModelFilterDes, pppRyjDrawMegaBirthUserCtrl (1 to
 *   3).
 * Globals: ppp_part_mng, ppp_stop, ppp_cur_pobj, ppp_camera_pos, ppp_camera_matrix,
 *   ppp_proj_matrix.
 * Connections: the rest of the ppp effect runtime.
 * Struct layouts: src/anon/unit_0020c580_structs.hpp.
 */
// Linked unit 0x0020c580-0x0020d178 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "unit_0020c580_structs.hpp"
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

// 0020c580 (was src/anon/batch_w1673.cpp)
namespace n0020c580 {
struct I20c580 { u8 pad[0x20]; u16 busy; u8 pad2[0xa0 - 0x22]; };
struct M20c580 { I20c580* items; u8* buf; s32 n; s32 pad; u16 tick; };
struct C20c580 { s32 pad; s32 x4; u8 pad2[4]; u16 max; u16 period; };
struct G20c580 { u8 pad[0xa8]; u64 flags; };
extern G20c580* ppp_part_mng asm("ppp_part_mng");
extern s32 ppp_stop asm("ppp_stop");
void megabirth_model_filter_emit(void*, void*, void*, u8*) asm("megabirth_model_filter_emit");
void megabirth_model_filter_calc(M20c580*, C20c580*, I20c580*, s32, u8*) asm("megabirth_model_filter_calc");
// Particle emitter that spawns models: each frame (unless effects are paused) updates
// busy items and emits new ones when the period has passed, up to the per-frame max.
/*TARGET 0020c580*/
void megabirth_model_filter_update(M20c580* m, C20c580* c, s32 a2) asm("megabirth_model_filter_update");
void megabirth_model_filter_update(M20c580* m, C20c580* c, s32 a2) {
    s32 cnt = 0;
    I20c580* it = m->items;
    u8* buf = m->buf;
    s32 n = m->n;
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (c->x4 == 0xffff) return;
    m->tick++;
    for (s32 i = 0; i < n; i++) {
        if (it->busy) {
            megabirth_model_filter_calc(m, c, it, a2, buf);
        } else if (c->period <= m->tick) {
            if (cnt < c->max) {
                megabirth_model_filter_emit(m, c, it, buf);
                cnt++;
            }
        }
        it++;
        if (buf) buf += 32;
    }
    if (cnt > 0) m->tick = 0;
}
}  // namespace n0020c580

// 0020c6c0 (was gap, written for the unit)
// shared by the functions below (was copied into each namespace)
struct VG;
struct EmG;
struct VG { f32 x, y, z, w; } __attribute__((aligned(16)));
struct EmG { u8* parts; u8* work; s32 count; f32 f12; u16 timer; u8 on; };

namespace n0020c6c0 {
struct CtxG { u8 pad0[12]; s32* off; };
extern u8* ppp_data_header asm("ppp_data_header");
extern VG ppp_camera_pos asm("ppp_camera_pos");
extern VG ppp_part_pos asm("ppp_part_pos");
u8* pppAlloc(u8*, s32) asm("pppAlloc");
void memset(u8*, s32, s32) asm("_Z6memsetjjjj");
void sceVu0SubVector(VG*, VG*, VG*) asm("sceVu0SubVector");
s32 megabirth_filter_can_emit(EmG*, u8*) asm("_Z31megabirth_model_filter_can_emitPhS_");
void megabirth_model_filter_update(EmG*, u8*, u8*) asm("megabirth_model_filter_update");
// Particle program: sets up a "mega birth" emitter that spawns model particles,
// allocating its work and deciding if it can emit (range and distance check against the
// camera).
void func_0020c6c0(u8* base, u8* d, CtxG* c) asm("func_0020c6c0");
void func_0020c6c0(u8* base, u8* d, CtxG* c) {
    u8* b = base + c->off[2];
    u8* w = base + c->off[1] + 160;
    EmG* e = (EmG*)(b + 160);
    if (e->parts == 0) {
        e->count = ((PppMbFilterDef*)d)->count;
        if ((e->parts = pppAlloc(ppp_data_header, e->count * 160)) != 0)
            memset(e->parts, 0, e->count * 160);
        if (((PppMbFilterDef*)d)->use_work) {
            if ((e->work = pppAlloc(ppp_data_header, e->count << 5)) != 0)
                memset(e->work, 0, e->count << 5);
        }
    }
    if (!megabirth_filter_can_emit(e, d)) return;
    if (((PppMbFilterDef*)d)->dist_check) {
        VG v;
        f32 len;
        sceVu0SubVector(&v, &ppp_camera_pos, &ppp_part_pos);
        asm volatile(
            "lqc2 $vf10,0(%1)\n"
            "vmul.xyz $vf10,$vf10,$vf10\n"
            "vaddx.y $vf10,$vf10,$vf10x\n"
            "vaddy.z $vf10,$vf10,$vf10y\n"
            "vsqrt Q,$vf10z\n"
            "vwaitq\n"
            "vaddq.x $vf10,$vf0,Q\n"
            "qmfc2 %0,$vf10\n" : "=r"(len) : "r"(&v));
        if (((PppMbFilterDef*)d)->range < len) {
            e->on = 0;
        } else {
            e->on = 1;
            if (((PppMbFilterDef*)d)->range - len < ((PppMbFilterDef*)d)->fade) e->f12 = (((PppMbFilterDef*)d)->range - len) / ((PppMbFilterDef*)d)->fade;
            else e->f12 = 1.0f;
        }
    }
    if (e->on) megabirth_model_filter_update(e, d, w);
}
}  // namespace n0020c6c0

// 0020c858 (was src/anon/misc_2.cpp)
namespace n0020c858 {
/*TARGET 0020c858*/
void megabirth_model_filter_nop(void* self) asm("_Z26megabirth_model_filter_nopPv");
void megabirth_model_filter_nop(void* self) {}
}  // namespace n0020c858

// 0020c860 (was src/anon/batch_wcx2.cpp)
namespace n0020c860 {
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
// 0x0024f528: definition moved into src/anon/unit_0024e7e8.cpp

// --------------------
// Build an object's world matrix: rotation (fixed-point angles), per-axis scale, translation, then the height offset.
struct Src20c860 { f32 pos[4]; u8 pad16[24]; union { u64 xy; s32 r[2]; } rot; s32 rz; u8 pad52[32]; f32 scl[3]; };
struct Par20c860 { u8 pad[224]; f32 hs; f32 ho; };
extern u8 D_01d9ea40[] asm("D_01d9ea40");
extern u8 ppp_camera_matrix[] asm("ppp_camera_matrix");
extern u8 ppp_proj_matrix[] asm("ppp_proj_matrix");
void func_002f4000_x15402(f32* m) asm("sceVu0UnitMatrix");
void sceVu0RotMatrix(f32* o, void* a, f32* v) asm("sceVu0RotMatrix");
void func_002f3d08_x15404(f32* o, void* a, void* b) asm("sceVu0MulMatrix");
void sceVu0ScaleVector(f32* o, f32* a, f32 s) asm("sceVu0ScaleVector");
void func_002f3f88_x15406(f32* o, Src20c860* a) asm("sceVu0CopyVector");
void func_002f3cd8_x15407(f32* o, void* a, f32* b) asm("sceVu0ApplyMatrix");
// Sets the matrix of a particle model filter from its rotation and scale. Returns a
// scale value (probably).
/*TARGET 0020c860*/
f32 megabirth_model_filter_set_matrix(void* self, f32* m, Par20c860* par, void* a3, Src20c860* src) asm("megabirth_model_filter_set_matrix");
f32 megabirth_model_filter_set_matrix(void* self, f32* m, Par20c860* par, void* a3, Src20c860* src)
{
    f32 rm[16];
    f32 ang[4];
    s32 i;
    f32* row;
    f32 z;
    func_002f4000_x15402(m);
    if (src->rot.xy || src->rz) {
        for (i = 0; i < 3; i++)
            ang[i] = (f32)src->rot.r[i] * 3.1415927f * 3.0517578125e-05f;
        sceVu0RotMatrix(rm, D_01d9ea40, ang);
        func_002f3d08_x15404(m, m, rm);
    }
    for (i = 0; i < 3; i++)
        sceVu0ScaleVector(m + i * 4, m + i * 4, src->scl[i]);
    func_002f3f88_x15406(m + 12, src);
    func_002f3cd8_x15407(m + 12, ppp_camera_matrix, m + 12);
    m[13] *= par->hs;
    z = m[14];
    m[13] += par->ho;
    func_002f3d08_x15404(m, ppp_proj_matrix, m);
    return z;
}
}  // namespace n0020c860

// 0020c9d0 (was src/anon/batch_w2425_nsa.cpp)
namespace n0020c9d0 {
/* ---- 0020c9d0 ---- */
struct Ent20c9d0 { u8 pad[0x1c]; u16* data; s32 f20; };
struct Tbl20c9d0 { u8 pad[0x10]; Ent20c9d0* ents; };
struct Ctx20c9d0 { u8 pad[0x90]; s32 f90; s32 f94; };
struct Param20c9d0 {
    u32 flags;      /* 00 */
    void* p04;      /* 04 */
    u16 h08;        /* 08 */
    u8 b0a;         /* 0a */
    u8 pad0b;
    s32 f0c;        /* 0c */
    union { s64 xy; struct { s32 x, y; } s; } pos; /* 10 */
    u8 c[4];        /* 18 */
    s32 f1c;        /* 1c */
    void* p20;      /* 20 */
    void* p24;      /* 24 */
    void* p28;      /* 28 */
    void* p2c;      /* 2c */
    void* p30;      /* 30 */
    s32 prev;       /* 34 */
    s32 f38;        /* 38 */
    s32 f3c;        /* 3c */
    s32 f40;        /* 40 */
    s32 f44;        /* 44 */
    u8 pad48[5];
    u8 b4d;         /* 4d */
    u8 pad4e[0x12];
};
struct Elem20c9d0 {
    u8 pad0[0x20];
    u16 on;         /* 20 */
    s8 c[4];        /* 22 */
    u8 pad26[0x7c - 0x26];
    f32 x;          /* 7c */
    f32 y;          /* 80 */
    u8 pad84[0x94 - 0x84];
    f32 fade;       /* 94 */
    u64 flags;      /* 98 */
};
struct Col20c9d0 { f32 r, g, b, a; u8 pad[16]; };
struct Grp20c9d0 {
    Elem20c9d0* elems;
    Col20c9d0* cols;
    s32 n;
    f32 alpha;
    u8 pad10[2];
    u8 f12;
};
struct Base20c9d0 { u8 pad[8]; u8 r, g, b, a; };
struct Hdr20c9d0 { u8 pad[4]; s32 off4; s32 off8; };
struct Arg20c9d0 { u8 pad[12]; Hdr20c9d0* h; };
struct Par20c9d0 { u8 pad[4]; s32 idx; u8 f8; u8 pad9[0xd0 - 9]; f32 dist; f32 range; };
struct Obj20c9d0 { u8 pad[64]; };
extern Tbl20c9d0* ppp_data_header asm("ppp_data_header");
extern Ctx20c9d0* ppp_cur_pobj asm("ppp_cur_pobj");
extern s32 ppp_model_packet_last asm("ppp_model_packet_last");
extern u8 D_01d9eac0[] asm("D_01d9eac0");
s32 megabirth_model_filter_can_emit(Grp20c9d0*, Par20c9d0*) asm("megabirth_model_filter_can_emit");
void megabirth_model_filter_nop(Obj20c9d0*, Par20c9d0*, Grp20c9d0*) asm("megabirth_model_filter_nop");
f32 megabirth_model_filter_set_matrix(Obj20c9d0*, f32*, Par20c9d0*, Grp20c9d0*, Elem20c9d0*) asm("megabirth_model_filter_set_matrix");
s32 ppp_model_make_packet(u16*, Param20c9d0*, s32) asm("ppp_model_make_packet");
// Draws the model particles of an emitter: for each live entry sets its matrix,
// colour and fade by distance, and builds the model packet.
/*TARGET 0020c9d0*/
void pppRyjDrawMegaBirthModelFilter(u8* base, Par20c9d0* par, Arg20c9d0* arg) asm("pppRyjDrawMegaBirthModelFilter");
void pppRyjDrawMegaBirthModelFilter(u8* base, Par20c9d0* par, Arg20c9d0* arg)
{
    Grp20c9d0* g = (Grp20c9d0*)(base + arg->h->off8 + 160);
    Elem20c9d0* e = g->elems;
    Col20c9d0* col = g->cols;
    Base20c9d0* bc = (Base20c9d0*)(base + arg->h->off4 + 160);
    s32 n = g->n;
    if (!megabirth_model_filter_can_emit(g, par)) return;
    if (!g->f12) return;
    s32 idx = par->idx;
    if (idx == 0xffff) return;
    Obj20c9d0 o;
    f32 m[16];
    Param20c9d0 p;
    megabirth_model_filter_nop(&o, par, g);
    Ent20c9d0* ent = &ppp_data_header->ents[idx];
    u16* d = ent->data;
    p.f44 = 0;
    p.p2c = 0;
    p.p28 = 0;
    p.p24 = 0;
    p.b0a = 0;
    p.f1c = 0;
    p.f38 = ppp_cur_pobj->f90;
    p.f3c = ppp_cur_pobj->f94;
    p.p04 = D_01d9eac0;
    p.flags = 4;
    p.f0c = 0;
    p.pos.xy = 0;
    p.f40 = 0;
    p.p20 = m;
    if (par->f8) p.flags = 0x204;
    s32 ba;
    u8 br, bg, bb;
    p.b4d = 1;
    br = bc->r;
    bg = bc->g;
    p.h08 = d[0x16 / 2];
    bb = bc->b;
    ba = bc->a;
    if (n > 0) {
        s32 i = n;
        do {
            if (e->on && !(e->flags & 0x100)) {
                f32 z = megabirth_model_filter_set_matrix(&o, m, par, g, e);
                if (z < par->dist - par->range) {
                    e->fade = 0.0f;
                } else if (z < par->dist) {
                    e->fade *= 1.0f - (par->dist - z) / par->range;
                }
                s32 r = br + e->c[0];
                s32 gg = bg + e->c[1];
                s32 b = bb + e->c[2];
                s32 a = ba + e->c[3];
                if (col) {
                    r += (s32)col->r;
                    gg += (s32)col->g;
                    b += (s32)col->b;
                    a += (s32)col->a;
                }
                if (r < 0) {
                    r = 0;
                } else if (r >= 256) {
                    r = 255;
                }
                if (gg < 0) {
                    gg = 0;
                } else if (gg >= 256) {
                    gg = 255;
                }
                if (b < 0) {
                    b = 0;
                } else if (b >= 256) {
                    b = 255;
                }
                if (a < 0) {
                    a = 0;
                } else if (a >= 128) {
                    a = 127;
                }
                p.c[3] = a;
                p.c[0] = r;
                p.c[1] = gg;
                p.c[2] = b;
                p.c[3] = (s32)(p.c[3] * e->fade * g->alpha);
                p.pos.s.x = (s32)(e->x * 65536.0f);
                p.pos.s.y = (s32)(e->y * 65536.0f);
                if (p.c[3]) {
                    p.prev = ppp_model_packet_last;
                    ppp_model_packet_last = ppp_model_make_packet(d, &p, ent->f20);
                }
            }
            e++;
            if (col) col++;
        } while (--i);
    }
}
}  // namespace n0020c9d0

// 0020cd50 (was gap, written for the unit)
namespace n0020cd50 {
extern VG ppp_camera_pos asm("ppp_camera_pos");
extern VG ppp_camera_ref asm("ppp_camera_ref");
extern VG D_01da8ba0 asm("D_01da8ba0");
void sceVu0SubVector(VG*, VG*, VG*) asm("sceVu0SubVector");
void sceVu0Normalize(VG*, VG*) asm("sceVu0Normalize");
// Particle: computes the camera view direction.
void func_0020cd50(void) asm("func_0020cd50");
void func_0020cd50(void) {
    sceVu0SubVector(&D_01da8ba0, &ppp_camera_ref, &ppp_camera_pos);
    sceVu0Normalize(&D_01da8ba0, &D_01da8ba0);
    D_01da8ba0.w = 1.0f;
}
}  // namespace n0020cd50

// 0020cda8 (was gap, written for the unit)
namespace n0020cda8 {
extern u8* ppp_part_mng asm("ppp_part_mng");
// Model particle filter: sets up an emitter work as on with counters cleared.
void func_0020cda8(u8* base, u8* c) asm("func_0020cda8");
void func_0020cda8(u8* base, u8* c) {
    EmG* e = (EmG*)(base + (*(s32**)(c + 12))[2] + 160);
    e->on = 1;
    e->work = 0;
    e->count = 0;
    e->timer = 0;
    e->f12 = 1.0f;
    e->parts = 0;
    ppp_part_mng[171] = 1;
}
}  // namespace n0020cda8

// 0020cdf0 (was src/anon/auto80_199_queue.cpp)
namespace n0020cdf0 {
extern u8 ppp_data_header asm("ppp_data_header");
// Destroys a MegaBirth model filter particle: frees its model work and emitter work
// buffers.
/*TARGET 0020cdf0*/
void pppRyjMegaBirthModelFilterDes(u32 a0, PppCmd* pppCmd) asm("_Z29pppRyjMegaBirthModelFilterDesjj");
void pppRyjMegaBirthModelFilterDes(u32 a0, PppCmd* pppCmd) {
    u32 t7 = (u32)pppCmd->offs;
    u32 t6 = ((u32*)t7)[2];
    u32 pppPObj = a0 + t6;
    PppMbEmit* pppMbEmit = (PppMbEmit*)(pppPObj + 160);

    u32 work = *(u32*)((PppPObj*)pppPObj)->work;
    if (work != 0) {
        pppFree(*(u32*)&ppp_data_header, work);
        *(u32*)((PppPObj*)pppPObj)->work = 0;
    }

    u32 p1 = (u32)pppMbEmit->work;
    if (p1 != 0) {
        pppFree(*(u32*)&ppp_data_header, p1);
        pppMbEmit->work = 0;
    }
}
}  // namespace n0020cdf0

// 0020ce60 (was src/anon/tiny_auto80_queue.cpp)
namespace n0020ce60 {
extern u8 D_00354680 asm("D_00354680");
extern u8 D_00354684 asm("D_00354684");
// vec3_length
extern "C" void megabirth_user_ctrl_draw_shapes(...) asm("megabirth_user_ctrl_draw_shapes");
// Particle user control: draws its shapes when enabled.
/*TARGET 0020ce60*/
void pppRyjDrawMegaBirthUserCtrl(u32 a0, u8* pppMbUserCtrlIn) asm("_Z27pppRyjDrawMegaBirthUserCtrljPh");
void pppRyjDrawMegaBirthUserCtrl(u32 a0, u8* pppMbUserCtrlIn) {
    (void)a0;
    if (*(s32*)&D_00354680 != 0) {
        PppMbUserCtrlIn* t5 = (PppMbUserCtrlIn*)pppMbUserCtrlIn;
        if (*(s32*)&D_00354684 > 0) {
            megabirth_user_ctrl_draw_shapes(t5->shape_idx, (u32)((PppMbUserCtrlIn*)pppMbUserCtrlIn)->rgba, ((PppMbUserCtrlIn*)pppMbUserCtrlIn)->mode, t5->field_11);
        }
    }
}
}  // namespace n0020ce60

// 0020ceb0 (was gap, written for the unit)
namespace n0020ceb0 {
extern u8* ppp_part_mng asm("ppp_part_mng");
void func_0020ceb0(void) asm("func_0020ceb0");
void func_0020ceb0(void) {
    ppp_part_mng[171] = 1;
    ppp_part_mng[168] = 3;
}
}  // namespace n0020ceb0

// 0020ced0 (was src/anon/auto80_199_queue.cpp)
namespace n0020ced0 {
extern u8 D_00354688 asm("D_00354688");
extern u8 D_0035468c asm("D_0035468c");
// Particle birth user control: draws the user models and then the shapes of the effect, only when
// D_00354688 is set and D_0035468c > 0.
/*TARGET 0020ced0*/
void pppRyjDrawMegaBirthUserCtrl2(u32 a0, u32 pppMbUserCtrl2InArg) asm("_Z28pppRyjDrawMegaBirthUserCtrl2jj");
void pppRyjDrawMegaBirthUserCtrl2(u32 a0, u32 pppMbUserCtrl2InArg) {
    (void)a0;
    PppMbUserCtrl2In* pppMbUserCtrl2In = (PppMbUserCtrl2In*)pppMbUserCtrl2InArg;
    if (*(s32*)&D_00354688 != 0) {
        if (*(s32*)&D_0035468c > 0) {
            u32 a2 = pppMbUserCtrl2In->mode;
            u32 a3 = pppMbUserCtrl2In->field_19;
            megabirth_user_ctrl2_draw_models(pppMbUserCtrl2In->model_idx, (u32)pppMbUserCtrl2In->model_rgba, a2, a3);

            a2 = pppMbUserCtrl2In->mode;
            a3 = pppMbUserCtrl2In->field_19;
            megabirth_user_ctrl2_draw_shapes(pppMbUserCtrl2In->shape_idx, (u32)pppMbUserCtrl2In->shape_rgba, a2, a3);
        }
    }
}
}  // namespace n0020ced0

// 0020cf40 (was gap, written for the unit)
namespace n0020cf40 {
extern u8* ppp_part_mng asm("ppp_part_mng");
void func_0020cf40(void) asm("func_0020cf40");
void func_0020cf40(void) {
    ppp_part_mng[171] = 1;
    ppp_part_mng[168] = 3;
}
}  // namespace n0020cf40

// 0020cf60 (was src/anon/batch_w29.cpp)
namespace n0020cf60 {
void megabirth_user_ctrl3_draw_shapes(u32, u8*, u32, u32, f32, f32, u32) asm("megabirth_user_ctrl3_draw_shapes");
extern u32 D_00354688 asm("D_00354688");
extern s32 D_0035468c asm("D_0035468c");
/*TARGET 0020cf60*/
// 0x001e01e8: definition moved into src/anon/unit_001deb58.cpp

void pppRyjDrawMegaBirthUserCtrl3(u32 a, u8* e) asm("pppRyjDrawMegaBirthUserCtrl3");
// 0x001e01e8: definition moved into src/anon/unit_001deb58.cpp

void pppRyjDrawMegaBirthUserCtrl3(u32 a, u8* e) {
    if (D_00354688 && D_0035468c > 0)
        megabirth_user_ctrl3_draw_shapes(((PppMbUserCtrl3In*)e)->shape_idx, ((PppMbUserCtrl3In*)e)->rgba, ((PppMbUserCtrl3In*)e)->mode, ((PppMbUserCtrl3In*)e)->field_1d, ((PppMbUserCtrl3In*)e)->scale, ((PppMbUserCtrl3In*)e)->len, ((PppMbUserCtrl3In*)e)->count);
}
}  // namespace n0020cf60

// 0020cfb8 (was gap, written for the unit)
namespace n0020cfb8 {
extern u8* ppp_part_mng asm("ppp_part_mng");
void func_0020cfb8(void) asm("func_0020cfb8");
void func_0020cfb8(void) {
    ppp_part_mng[171] = 1;
    ppp_part_mng[168] = 3;
}
}  // namespace n0020cfb8


// 0020cfd8 (was whole asm, src/anon/asm_0020cfd8.s)
// Motion update of one effect element: add the definition's deltas when the ids agree, then integrate
// (velocity += acceleration, position += velocity, scale likewise) and write the scaled position.
namespace n0020cfd8 {
struct Vec3 { f32 x, y, z; };
struct Motion {
    Vec3 out, vel, acc, pos;
    f32 s, sv, sa;
    void AddAcc(f32 x, f32 y, f32 z) { acc.x += x; acc.y += y; acc.z += z; }
    void AddVel(f32 x, f32 y, f32 z) { vel.x += x; vel.y += y; vel.z += z; }
    void AddPos(f32 x, f32 y, f32 z) { pos.x += x; pos.y += y; pos.z += z; }
};
struct MotionDef { s32 id; Vec3 p, v, a; f32 s, sv, sa; };
extern s32 ppp_stop asm("ppp_stop");
extern u8* ppp_part_mng asm("ppp_part_mng");
// Particle step: when the command matches the part, adds its acceleration, velocity,
// position and scale rates; then integrates velocity and position and scale, and outputs
// the scaled position.
void func_0020cfd8(u8* base, MotionDef* d, PppCmd* c) asm("func_0020cfd8");
void func_0020cfd8(u8* base, MotionDef* d, PppCmd* c) {
    if (ppp_stop != 0) return;
    if (((PppMng*)ppp_part_mng)->flags & 0xff0000ff00ULL) return;
    u8* b = base + c->offs[0];
    Motion* m = (Motion*)(b + 160);
    if (d->id == ((PppPObj*)base)->id) {
        m->AddAcc(d->a.x, d->a.y, d->a.z);
        m->AddVel(d->v.x, d->v.y, d->v.z);
        m->AddPos(d->p.x, d->p.y, d->p.z);
        m->s += d->s;
        m->sv += d->sv;
        m->sa += d->sa;
    }
    m->AddVel(m->acc.x, m->acc.y, m->acc.z);
    m->AddPos(m->vel.x, m->vel.y, m->vel.z);
    m->sv += m->sa;
    m->s += m->sv;
    m->out.x = m->pos.x * m->s;
    m->out.y = m->pos.y * m->s;
    m->out.z = m->pos.z * m->s;
}
}  // namespace n0020cfd8
