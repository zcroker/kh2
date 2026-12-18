/*
 * System overview: particle ("ppp") programs that spawn particles.
 * What it does in the game: one step creates child particles in random directions around a point;
 *   pppKeBornRnd6 spawns a number of particles every few frames at points of a point group (random
 *   when asked) through KeBornRnd2; KeBornPtCmlp spawns points along the line from the last emit
 *   position to the current one so fast emitters leave an even trail; another step spawns particles
 *   at points unless particles are stopped.
 * Notes: gcc's soft-float double helpers (dpdiv, dptoli) are bound to the retail libgcc copies.
 * Connections: the spawn programs in unit_001f6298.cpp.
 */
// Linked unit 0x001f69c0-0x001f6eb8 (ppp programs; one namespace per old matched source, gap functions written for the unit).
#include "../common/types.h"
#include "unit_001fb350_obj.h"
// gcc 3.2 soft-float double helpers in this toolchain: bind them to the retail libgcc copies.

// 001f69c0 (gap, written for the unit): s16 direction -> transformed point -> two atan2 angles in 0x8000 units.
namespace n001f69c0 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct El { u8 p[16]; };
struct Mgr { u8 p[0x80]; El* arr; };
struct Obj { u8 p[4]; s32 owner; };
struct X { u8 p[0xc]; s32 idx; s32 o16; u8 q[4]; s32 o24; };
extern Mgr* ppp_part_mng asm("ppp_part_mng");
Obj* pppCreatePObject(Mgr*, El*) asm("pppCreatePObject");
void KeVu0CopyVecXYZ(void*, V4*) asm("KeVu0CopyVecXYZ");
s32 ke_born_rnd_vec2_angle(V4*, f32*) asm("ke_born_rnd_vec2_angle");
f32 vu_sqrt_f12(f32) asm("vu_sqrt_f12");
// Particle step: creates child particles at random directions around a point.
void func_001f69c0(s32 a, X* x, s16* v) asm("func_001f69c0");
void func_001f69c0(s32 a, X* x, s16* v) {
    Mgr* m = ppp_part_mng;
    Obj* o = 0;
    El* el = &m->arr[x->idx];
    if (el) { o = pppCreatePObject(m, el); o->owner = a; }
    V4 p;
    f32 ang;
    u8* d = (u8*)o + x->o16 + 160;
    p.x = v[0];
    p.y = v[1];
    p.z = v[2];
    p.w = 1.0f;
    KeVu0CopyVecXYZ(d, &p);
    f32 y = p.y;
    f32 px = p.x;
    s32* r = (s32*)((u8*)o + x->o24 + 160);
    p.y = px;
    p.x = -y;
    if (ke_born_rnd_vec2_angle(&p, &ang)) r[2] = (s32)((double)(ang * 32768.0f) / 3.141592654);
    y = y * y + px * px;
    p.x = vu_sqrt_f12(y);
    p.y = -p.z;
    if (ke_born_rnd_vec2_angle(&p, &ang)) r[0] = (s32)((double)(ang * 32768.0f) / 3.141592654);
    r[1] = 0;
}
}  // namespace n001f69c0

// 001f6b68 (was src/anon/batch_w76.cpp)
namespace n001f6b68 {
// 0x001eadf8: definition moved into src/anon/unit_001e8ac8.cpp

extern u32 ppp_stop asm("ppp_stop");
extern u32 D_01d9eab4 asm("D_01d9eab4");
extern PppMng* ppp_part_mng asm("ppp_part_mng");
void func_001f69c0(void) asm("func_001f69c0");
void KeBornRnd2(u8*, u8*, void*, u8*, s16, u8, u8) asm("KeBornRnd2");
// pppKeBornRnd6 program input record.
struct KeBornRnd6In {
    u8 pad_0x0[4];
    s16 field_4;       // 0x04 KeBornRnd2 arg 5
    u8 field_6;        // 0x06 KeBornRnd2 arg 7
    u8 period;         // 0x07 reload value of the work countdown
    u8 field_8;        // 0x08 KeBornRnd2 arg 6
    u8 pad_0x9[3];
    s32 field_c;       // 0x0c -1 = disabled
    u8 pad_0x10[4];
    s32 field_14;      // 0x14 -1 = disabled
};
PPP1FB_CHECK(KeBornRnd6In, field_4, 0x4);
PPP1FB_CHECK(KeBornRnd6In, field_8, 0x8);
PPP1FB_CHECK(KeBornRnd6In, field_c, 0xc);
PPP1FB_CHECK(KeBornRnd6In, field_14, 0x14);
// Effect program: every in[7] frames (countdown in work byte 2) spawns in[6] particles at points
// of point group field_4 (random when in[8] is set) through KeBornRnd2; does nothing while effects
// are stopped.
/*TARGET 001f6b68*/
void pppKeBornRnd6(u8* base, u8* in, u8* desc) asm("pppKeBornRnd6");
void pppKeBornRnd6(u8* base, u8* in, u8* desc)
{
    if (D_01d9eab4) return;
    if (ppp_stop) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in[7] == 0) return;
    u8* q = base + **(u32**)(desc + 12) + 160;
    if (q[2] == 0) {
        q[2] = in[7];
        if (((KeBornRnd6In*)in)->field_c == -1) return;
        if (((KeBornRnd6In*)in)->field_14 == -1) return;
        KeBornRnd2(base, in, (void*)func_001f69c0, q, ((KeBornRnd6In*)in)->field_4, in[8], in[6]);
    }
    q[2]--;
}
}  // namespace n001f6b68

// 001f6c40 (gap, written for the unit)
namespace n001f6c40 {
struct S { s16 a; u8 b; };
void func_001f6c40(u8* self, u8* t) asm("func_001f6c40");
void func_001f6c40(u8* self, u8* t) {
    S* s = (S*)(self + **(s32**)(t + 12) + 0xa0);
    s->a = 0;
    s->b = 0;
}
}  // namespace n001f6c40

// 001f6c58 (was src/anon/batch_w1970.cpp)
namespace n001f6c58 {
struct V4_w1970 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct El_w1970 { u8 p[16]; };
struct Mgr_w1970 { u8 p[0x80]; El_w1970* arr; };
extern "C" Mgr_w1970* ppp_part_mng;
extern Mgr_w1970* D_01d9e6e0_b asm("ppp_part_mng");
struct Obj_w1970 { u8 p[4]; s32 owner; };
struct X_w1970 { u8 p[4]; u8 n; u8 q[3]; s32 idx; s32 off; };
struct Cf_w1970 { s32 o0; s32 o4; };
struct Y_w1970 { u8 p[0xc]; Cf_w1970* c; };
struct Sl_w1970 { void* p; u8 q[4]; f32 f; };
Obj_w1970* pppCreatePObject(Mgr_w1970*, El_w1970*) asm("pppCreatePObject");
void KeVu0CopyVecXYZ(void*, void*) asm("KeVu0CopyVecXYZ");
void vec3_dst_add(void*, V4_w1970*, V4_w1970*) asm("vec3_dst_add");
void sceVu0SubVector(V4_w1970*, void*, V4_w1970*) asm("sceVu0SubVector");
void sceVu0ScaleVector(f32, V4_w1970*, V4_w1970*) asm("sceVu0ScaleVector");
void sceVu0CopyVector(V4_w1970*, void*) asm("sceVu0CopyVector");
static inline u8* getp_w1970(Mgr_w1970* m, s32 a, X_w1970* x) {
    Obj_w1970* v = 0;
    El_w1970* el = &m->arr[x->idx];
    if (el) { v = pppCreatePObject(m, el); v->owner = a; }
    return (u8*)v + x->off + 0xa0;
}
// Particle emitter: spawns points along the line from the last emit position to the
// current one so fast-moving emitters leave an even trail, then remembers the current
// position.
/*TARGET 001f6c58*/
void KeBornPtCmlp(s32 a, X_w1970* x, Y_w1970* y) asm("KeBornPtCmlp");
void KeBornPtCmlp(s32 a, X_w1970* x, Y_w1970* y) {
    u8* s3 = getp_w1970(ppp_part_mng, a, x);
    KeVu0CopyVecXYZ(s3, (u8*)a + y->c->o4 + 0xa0);
    Sl_w1970* s = (Sl_w1970*)((u8*)a + y->c->o0 + 0xa0);
    if (s->p == 0) {
        s->f = 1.0f / (f32)(x->n + 1);
    } else {
        V4_w1970 m; V4_w1970 b; V4_w1970 c;
        sceVu0CopyVector(&m, s->p);
        sceVu0SubVector(&b, s3, &m);
        f32 t = (f32)x->n;
        f32 f = s->f;
        while (0.0f < t) {
            u8* p = getp_w1970(D_01d9e6e0_b, a, x);
            sceVu0ScaleVector(f * t, &c, &b);
            t -= 1.0f;
            vec3_dst_add(p, &m, &c);
        }
    }
    s->p = s3;
}
}  // namespace n001f6c58

// 001f6e38 (gap, written for the unit)
namespace n001f6e38 {
struct Mgr { u8 pad[0xa8]; u64 flags; };
struct In { u8 pad[8]; s32 a; u8 p2[4]; s32 b; };
extern s32 ppp_stop asm("ppp_stop");
extern Mgr* ppp_part_mng asm("ppp_part_mng");
void KeBornPtCmlp(u8*, In*, u8*) asm("KeBornPtCmlp");
// Particle step: spawns particles at points, unless particles are stopped or the inputs are unset.
void func_001f6e38(u8* o, In* in, u8* c) asm("func_001f6e38");
void func_001f6e38(u8* o, In* in, u8* c) {
    if (ppp_stop != 0) return;
    if (ppp_part_mng->flags & 0xff0000ff00ULL) return;
    if (in->a == -1) return;
    if (in->b == -1) return;
    KeBornPtCmlp(o, in, c);
}
}  // namespace n001f6e38

// 001f6ea0 (gap, written for the unit)
namespace n001f6ea0 {
void func_001f6ea0(PppPObj* self, PppCmd* t) asm("func_001f6ea0");
void func_001f6ea0(PppPObj* self, PppCmd* t) {
    *(u32*)(self->work + t->offs[0]) = 0;
}
}  // namespace n001f6ea0

