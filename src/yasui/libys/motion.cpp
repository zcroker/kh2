/*
 * System overview: animation playback for game objects (first part of the file).
 * What it does in the game: plays, blends and queues the animations (motions) of characters and
 * objects, fires the effects and sounds attached to animation frames, and keeps the object's
 * bounding box and root movement in step with the animation.
 * Main class: YS::MOTION (one per animated object), with YS::MOTIONSET (the loaded motion set) and
 * YS::ANMATR (animation trigger data, "anmatr").
 * Key functions: start/start_by_id/start_num/start_blend/change (start a motion), push_queue/
 * clear_queue (request queue), exec/calc/add_time (per-frame update), set_hook/hook/clear_hook
 * (callbacks), sync/unsync (follow another object's motion), Capture (motion capture), IK adjust.
 * Globals: .data at 0x34ec60 and small .rodata tables (0x36c5b0, 0x36c5e0).
 * Connections: drives kn::ModelObj/kn::Motion (naka engine models) and kn::IKAdjust; used by
 * YS::PLAYER, YS::PARTY, YS::NPC and most other OBJ types; YS::LOOKAT turns heads toward targets.
 * The rest of the file is src/anon/unit_00180408.cpp.
 */
#include "../../common/types.h"
#include "motion_obj.h"
#include "party_obj.h"

// YS::MOTION, first part (0x17eb68-0x180378): motion playback of an object (the motion set, the
// request queue, anmatr triggers). The file begins with the MOTION constructor pair at 0x17e858 (C2,
// inlines the member ctor) / 0x17e9d0 (C1, calls the linkonce 0x31cc28), which stays outside. The
// capture helper 0x180378 matches only with strict aliasing (this part needs -fno-strict-aliasing),
// so it stays a separate function and the file goes on in src/anon/unit_00180408.cpp.
// Each function keeps the declarations of the source it was matched in (namespace gN); every symbol
// is bound by asm label.

// ---- .data (0x34ec60)
extern "C" {
s32 D_0034ec60 = -1;
}

// 0017eb68 (src/anon/batch_w7.cpp)
namespace g1 {
void motion_release(u32) asm("motion_release");
u8 YS__MOTION__dtor(u32) asm("YS__MOTION__dtor");

u32 YS__MOTION__release_dtor(u32 motion) {
    motion_release(motion);
    return YS__MOTION__dtor(motion);
}
}  // namespace g1

// 0017eb98 (src/anon/batch_w8.cpp)
namespace g2 {
typedef void (*VFn)(void*);
typedef void (*VF3)(void*, u32, u32);
typedef u32 (*VR3)(void*, u32, u32);
void motion_release(void*) asm("motion_release");
u8 YS__MOTION__dtor(void*) asm("YS__MOTION__dtor");

u32 YS__MOTION__release_dtor2(void* p) {
    motion_release(p);
    return YS__MOTION__dtor(p);
}
}  // namespace g2

// 0017ebc8 (src/anon/tiny_auto80_fptr4.cpp)
namespace g3 {
u32 get_flag_bit0(u32, u32, u32, u32) asm("get_flag_bit0");

// Returns whether a motion set holds raw (baked per-frame) motions.
u32 YS__MOTIONSET__is_raw(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    r4 = *(u32*)((u32)r4 + (s32)(0));
    u32 (*fp_call4_001a9780)(u32, u32, u32, u32) = get_flag_bit0;
    r2 = fp_call4_001a9780(r4, r5, r6, r7);
    return r2;
}
}  // namespace g3

// 0017ebe8 (src/anon/misc_1.cpp)
namespace g4 {

void YS__MOTION__set_mset(void* self, s32 v) { *(s32*)self = v; }
}  // namespace g4

// 0017ebf0 (src/anon/tiny_auto80_queue.cpp)
namespace g5 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 func_00170950(...) asm("func_00170950");

// Motion: frees the motion set if it has one.
void YS__MOTION__free_mset(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15, r16;
    r16 = r4;
    r15 = (u32)YS_MOTION(r4)->mset;
    r4 = r15;
    if (r15 != 0u) {
        ((void(*)(u32,u32,u32,u32,u32,u32,u32,u32))func_00170950)(r4, r5, r6, r7, r8, r9, r10, r11);
        YS_MOTION(r16)->mset = 0;
    }
}
}  // namespace g5

// 0017ec28 (src/anon/batch_w1664.cpp)
namespace g6 {

void YS__MOTION__set_hook(u32, u32, u32, u32) asm("_Z20YS__MOTION__set_hookjjjj");
void YS__MOTION__set_hook(u32 a0, u32 a1, u32, u32) { YS_MOTION(a0)->hook = (u8*)a1; }
}  // namespace g6

// 0017ec30 (src/anon/tiny_auto80_queue.cpp)
namespace g7 {
typedef void (*Fn_002cec50)(u32, u32);
typedef void (*Fn_002cf170)(u32, u32, u32, u32);
typedef u32  (*Fn_002cf1b8)(u32, u32);
typedef void (*Fn_002ead20)(u32, u32, u32);
typedef void (*Fn_002ebc38)(u32, u32, f32);
typedef void (*Fn_002ecdb0)(u32);
typedef void (*Fn_002ecdf8)(u32, u32);
typedef void (*Fn_002ece48)(u32, u32);
typedef void (*Fn_002ed478)(u32);
typedef void (*Fn_002f0798)(u32);
typedef void (*Fn_002f07c8)(u32);
extern "C" u32 bar_find_nth(...) asm("bar_find_nth");  // entry_array_find_nth
extern "C" u32 YS__MOTION__id_to_num(...) asm("YS__MOTION__id_to_num");
extern "C" u32 YS__MOTION__set_hook(...) asm("YS__MOTION__set_hook");
extern "C" u32 func_001a97b8(...) asm("func_001a97b8");

// Motion: sets up the hook (attach point) data for the current animation if the motion
// set has one.
void YS__MOTION__hook(u32 motion) {
    u32 motion_copy = motion;
    u32 anim = YS__MOTION__id_to_num(motion);
    anim = func_001a97b8((u32)YS_MOTION(motion_copy)->mset, anim);
    motion = motion_copy;
    if (anim != 0u) {
        YS__MOTION__set_hook(motion, anim);
        return;
    }
}
}  // namespace g7

// 0017ec80 (src/anon/tiny_wrappers_more.cpp)
namespace g8 {
u32 YS__MOTION__set_hook(u32, u32, u32, u32) asm("YS__MOTION__set_hook");

u32 YS__MOTION__clear_hook(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__MOTION__set_hook(a0, 0x00000000u, a2, a3);
}
}  // namespace g8

// 0017ec98 (src/anon/perm_0017ec98.cpp)
namespace g9 {
struct Chr
{
  u8 pad[0x588];
  u32 flags;
};
struct Obj
{
  void *a;
  void *b;
  Chr *c;
};
extern u8 D_0036c5e0[][4] asm("D_0036c5e0");
s32 YS__MOTIONSET__is_raw(Obj *) asm("YS__MOTIONSET__is_raw");
s32 YS__OBJ__is_battle_mode(Chr *) asm("YS__OBJ__is_battle_mode");
s32 YS__PARTY__have_weapon(Chr *) asm("YS__PARTY__have_weapon");
s32 func_001a97b8(void *, s32) asm("_ZNK2YS9MOTIONSET9is_playerEv");
// Translates a logical motion id to the motion number in the object's motion
// set, adjusting for battle mode and whether the party member holds a weapon.
s32 YS__MOTION__id_to_num(Obj *o, s32 id) asm("YS__MOTION__id_to_num");
s32 YS__MOTION__id_to_num(Obj *o, s32 id)
{
  u8 new_var3;
  int new_var;
  char new_var2;
  if (!o->a)
  {
    return -1;
  }
  if (YS__MOTIONSET__is_raw(o))
  {
    id *= 4;
    s32 k = 1;
    if (!YS__OBJ__is_battle_mode(o->c))
    {
      new_var = 2;
      k = new_var;
    }
    Chr *c = o->c;
    new_var2 = 4;
    if (c->flags & new_var2)
    {
      if (YS__PARTY__have_weapon(c))
      {
        k ^= 1;
      }
    }
    s32 i;
    for (i = 0; i < new_var2; i++)
    {
      s32 v;
      new_var3 = D_0036c5e0[k][i];
      if (o->b && func_001a97b8(o->b, id + new_var3))
      {
        return id + new_var3;
      }
      if (func_001a97b8(o->a, id + new_var3))
      {
        return id + new_var3;
      }
    }

    return i = -1;
  }
  return id;
}
}  // namespace g9

// 0017eda8 (src/anon/tiny_auto80_queue.cpp)
namespace g10 {
typedef u32  (*Fn_002cf1b8)(u32, u32);
extern "C" u32 YS__MOTIONSET__is_raw(...) asm("YS__MOTIONSET__is_raw");

// For raw motion sets, returns the sub-index of motion `id` within its group of
// four (id mod 4); otherwise returns -1.
u32 func_0017eda8(u32 motion, u32 id) {
    u32 id_copy = id;
    u32 is_raw = YS__MOTIONSET__is_raw(motion, id);
    u32 result = 0u;
    if ((s32)id_copy < 0) {
        result = 1u;
    }
    u32 base = (u32)((s32)id_copy + 3);
    if (result == 0u) {
        base = id_copy;
    }
    result = (u32)-1;
    if (is_raw != 0u) {
        base = (u32)((s32)base >> 2);
        base = (u32)(base << 2);
        result = (u32)((s32)id_copy - (s32)base);
    }
    return result;
}
}  // namespace g10

// 0017edf0 (src/anon/batch_w45.cpp)
namespace g11 {
u32 func_001a97b8(u32, s32) asm("func_001a97b8");

// Finds a motion by id, first in the override motion set, then in the base set.
u32 YS__MOTION__start_id(u32* motion_sets, s32 id) {
    if (id < 0 || motion_sets[0] == 0) return 0;
    if (motion_sets[1]) {
        u32 anim = func_001a97b8(motion_sets[1], id);
        if (anim) return anim;
    }
    return func_001a97b8(motion_sets[0], id);
}
}  // namespace g11

// 0017ee68 (src/anon/batch_w57.cpp)
namespace g12 {
extern void (**crt_dtors_ptr)();
void* func_001050c8(void) asm("func_001050c8");
void kn__Motion__destroyMotionContext(u32, void*, u32) asm("kn__Motion__destroyMotionContext");

// Motion destructor: destroys its two motion contexts.
void YS__MOTION__dtor(u8* t) {
    YsMotion* m = YS_MOTION(t);
    u32 s = YS_PARTY(m->obj)->model;
    if (m->context_d0) {
        kn__Motion__destroyMotionContext(s, func_001050c8(), m->context_d0);
        m->context_d0 = 0;
    }
    if (m->context_d4) {
        kn__Motion__destroyMotionContext(s, func_001050c8(), m->context_d4);
        m->context_d4 = 0;
    }
}
}  // namespace g12

// 0017eee8 (src/anon/batch_w1791_nsa.cpp)
namespace g13 {
struct Bx;
struct BxVt { void* f[5]; void (*get)(Bx*, f32*, f32*); };
struct Bx { BxVt* vt; };
struct Ob {
    u8 pad0[0xc];
    Bx* box;
    u8 pad10[0x20];
    f32 f30;
    f32 f34;
    f32 f38;
    u8 pad3c[0xd8 - 0x3c];
    f32 mn[3];
    f32 mx[3];
};

// Starts blending motions: sets the blend times and grows the motion's bounding box to
// cover the new pose.
void YS__MOTION__start_blend(Ob* o, f32 a, f32 b) {
    f32 lo[4];
    f32 hi[4];
    f32* ph = hi;
    s32 i;
    o->f34 = a;
    o->f38 = b;
    o->f30 = 2.0f;
    o->box->vt->get(o->box, lo, ph);
    f32* mn = o->mn; f32* mx = o->mx;
    for (i = 0; i < 3; i++) { s32 k = i * 4; if (*(f32*)((u8*)mn + k) > *(f32*)((u8*)lo + k)) *(f32*)((u8*)mn + k) = *(f32*)((u8*)lo + k);
      if (*(f32*)((u8*)ph + k) > *(f32*)((u8*)mx + k)) *(f32*)((u8*)mx + k) = *(f32*)((u8*)ph + k); }
}
}  // namespace g13

// 0017efa0 (src/anon/batch_w1964_nsa.cpp)
namespace g14 {
struct VtM { u8 p[8]; s32 (*get)(void*); };
struct M6 { VtM* vt; };
struct R6 { u8 p[8]; M6* m; };
struct Q6 { u8 p[8]; s32 v; };
struct C6 { u8 p[0x10c]; u32 f10c; };
struct O6 {
    u8 p0[8];
    C6* p8;       // 8
    M6* fc;       // c
    s32 f10;      // 10
    s32 f14, f18; // 14, 18
    u8 p1c[4];
    u32 f20;      // 20
    u32 f24;      // 24
    u8 p28[4];
    f32 f2c;      // 2c
    f32 f30;      // 30
    s32 f34;      // 34
    u8 p38[0x104 - 0x38];
    u32 f104;     // 104
    u8 p108[0x148 - 0x108];
    s32* ref;     // 148
    u8 p14c[0x194 - 0x14c];
    s32 f194;     // 194
};
s32 YS__OBJ__is_stop(C6*) asm("YS__OBJ__is_stop");
void YS__STOP__end_all(void*) asm("YS__STOP__end_all");
void motion_release(O6*) asm("motion_release");
void YS__ANMATR__Reset(O6*) asm("YS__ANMATR__Reset");
R6* bar_find_nth(void*, s32, s32) asm("bar_find_nth");
void func_00180800(O6*, s32) asm("func_00180800");
void func_001807d0(O6*, f32) asm("func_001807d0");
void YS__MOTION__start_blend(O6*, f32, f32) asm("YS__MOTION__start_blend");
void YS__MOTION__exec(O6*) asm("YS__MOTION__exec");
void func_001807a0(O6*, f32, f32) asm("func_001807a0");

// Starts motion `r` on an object: ends stop states, releases the old motion and resets animation
// attributes, then blends over `a` when `a` > 2 and blending is allowed, else starts at frame `b`.
// Runs one exec step if the old motion had flag 0x80. Returns 0 when `r` is null, else 1.
s32 YS__MOTION__start_motion(O6* o, void* r, f32 a, f32 b) {
    if (YS__OBJ__is_stop(o->p8)) YS__STOP__end_all(YS_PARTY(o->p8)->stop);
    if (o->ref) {
        (*o->ref)--;
        o->ref = 0;
    }
    motion_release(o);
    YS__ANMATR__Reset(o);
    if (!r) {
        o->fc = 0;
        return 0;
    }
    R6* s = bar_find_nth(r, 9, 0);
    o->f14 = -1;
    o->f18 = -1;
    func_00180800(o, -1);
    o->p8->f10c &= ~1;
    o->fc = s->m;
    o->f2c = (f32)o->fc->vt->get(o->fc);
    s = bar_find_nth(r, 16, 0);
    o->f10 = ((Q6*)s)->v;
    u32 m = o->f20 & 0x80;
    s32 had = m != 0;
    o->f20 = 1;
    o->f194 = 0;
    u32 f = o->f24;
    o->f24 = 0;
    if (f & 4) o->f20 = 0x4001;
    func_001807d0(o, b);
    if (2.0f < a && (o->f104 & 1) == 1) {
        YS__MOTION__start_blend(o, a, b);
    } else {
        o->f30 = b;
        o->f34 = 0;
        func_001807a0(o, b, -1.0f);
    }
    o->f20 |= 0x2000;
    if (had) YS__MOTION__exec(o);
    return 1;
}
}  // namespace g14

// 0017f178 (src/anon/batch_w77.cpp)
namespace g15 {
struct VObj;
typedef s32 (*CountFn)(VObj*);
struct VObj { void** vt; };
typedef void (*VFn)(void*);
typedef void (*RelFn)(VObj*, u32);
struct Nd { u32 h; u32 f4; u32 f8; u8 p12[12]; u32 f24; u8 p28[120]; Nd* child; u8 p152[4]; Nd* next; u8 p160[80]; u32 f240; u8 p244[8]; u32 f252; u32 f256; };
s32 textbar_header_has_flag2(u32) asm("textbar_header_has_flag2");
u32 YS__MOTION__start_id(Nd*, u32) asm("YS__MOTION__start_id");
s32 YS__MOTION__start_motion(Nd*, u32, f32, f32) asm("YS__MOTION__start_motion");
u32 func_0017eda8(Nd*, u32) asm("func_0017eda8");
void func_00180800(Nd*, u32) asm("func_00180800");
s32 motion_start_by_id(Nd* p, u32 a, f32 x, f32 y) asm("motion_start_by_id");
static inline Nd* Next(Nd* p, Nd* c)
{
    if (!c) return p->child;
    return c->next;
}

// Starts motion `a` on a motion node and all its child nodes; returns 0 if it could not
// start.
s32 motion_start_by_id(Nd* p, u32 a, f32 x, f32 y)
{
    if (textbar_header_has_flag2(p->h)) x = 0.0f;
    p->f252 = 0;
    p->f256 = 0;
    p->f240 = p->f8 + 128;
    if (!YS__MOTION__start_motion(p, YS__MOTION__start_id(p, a), x, y)) return 0;
    p->f24 = a;
    func_00180800(p, func_0017eda8(p, a));
    Nd* c = 0;
    while ((c = Next(p, c))) motion_start_by_id(c, a, x, y);
    return 1;
}
}  // namespace g15

// 0017f268 (src/anon/batch_w256.cpp)
namespace g16 {
struct M256 { u8 pad[20]; s32 i20; s32 i24; u32 i28; };
s32 YS__MOTION__id_to_num(M256*, s32) asm("YS__MOTION__id_to_num");
s32 YS__MOTIONSET__is_raw(M256*) asm("YS__MOTIONSET__is_raw");
s32 motion_start_by_id(M256*, s32, f32, f32) asm("motion_start_by_id");
u32 mo_start_num_w256(M256*, s32) asm("_ZN2YS6MOTION9start_numEiff");
s32 mo_is_exist_w256(M256*, s32) asm("_ZN2YS6MOTION8is_existEi");
s32 mo_push_w256(M256*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");

// Starts the motion with logical id `a1` (converted to the motion set number),
// with blend values `x`/`y`. Returns a status.
s32 YS__MOTION__start_by_id(M256* m, s32 a1, f32 x, f32 y) {
  s32 k = YS__MOTION__id_to_num(m, a1);
  if (YS__MOTIONSET__is_raw(m) && !a1) {
    u32 v = mo_start_num_w256(m, k);
    u32 t = m->i28;
    if ((t < 2 && v - 2 < 2) || (t - 2 < 2 && v < 2)) {
      if (mo_is_exist_w256(m, 6)) {
        YS__MOTION__start_by_id(m, 6, 0.0f, 0.0f);
        mo_push_w256(m, 0, 0.0f, 0.0f, 0);
        goto one;
      }
    }
  }
  if (!motion_start_by_id(m, k, x, y)) return 0;
  m->i20 = a1;
one:
  return 1;
}
}  // namespace g16

// 0017f380 (src/anon/batch_w33.cpp)
namespace g17 {
struct Node17f { u8 pad[60]; s32 a; s32 b; u8 pad2[148 - 68]; Node17f* child; u8 pad3[4]; Node17f* next; };

// Clear two fields on a node and, recursively, on all its children.
void YS__MOTION__clear_queue(Node17f* n) {  // obj_walk_children
    n->a = 0;
    n->b = 0;
    Node17f* c = 0;
    while ((c = !c ? n->child : c->next) != 0) YS__MOTION__clear_queue(c);  // obj_walk_children
}
}  // namespace g17

// 0017f3d8 (src/anon/batch_w1752_nsa.cpp)
namespace g18 {
struct W1752Ent { u32 a; f32 x; f32 y; s32 z; u32 w; };
struct W1752Ring { s32 idx; u32 pad; W1752Ent e[4]; };
struct W1752Q { u8 pad[0x3c]; W1752Ring r; };

// Motion queue: adds an entry to the four-slot ring buffer and returns it.
W1752Ent* w1752_wt_0017f3d8(W1752Q* q, u32 a, f32 x, f32 y, s32 z) asm("_Z22YS__MOTION__push_queuejjjj");
W1752Ent* w1752_wt_0017f3d8(W1752Q* q, u32 a, f32 x, f32 y, s32 z) {
    W1752Ring* r = &q->r;
    s32 n = r->idx;
    r->idx = (n + 1) % 4;
    W1752Ent* e = &r->e[n];
    e->x = x; e->y = y; e->z = z;
    r->e[n].a = a;
    r->e[n].w = 0;
    return e;
}
}  // namespace g18

// 0017f430 (src/anon/auto80_199_queue.cpp)
// shared by the functions below (was copied into each namespace)
struct VObj;
struct Obj;
struct Arg;
struct W1638Vq;
struct W1638AnimVt;
struct W1638Anim;
struct W1638Req;
struct W1638Queue;
struct W1638Motion;
struct VObj {
    u32* vtbl;

};
struct Obj {
    u32* vtbl;

};
struct Arg {
    u8 pad[40];

u32 flags;

};
struct W1638Vq {
    f32 x, y, z, w;
    W1638Vq& operator=(const W1638Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    void zero() { asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "memory"); }
    void add(const W1638Vq& b) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "r"(&b) : "memory");
    }
};
struct W1638AnimVt { void* pad[7]; f32 (*length)(W1638Anim*); };
struct W1638Anim { W1638AnimVt* vt; };
struct W1638Req {
    s32 id;
    f32 blend;
    f32 start;
    void (*fn)(u8*);
    s32 flags;
};
struct W1638Queue {
    s32 tail;
    union { s32 head; u8 head_c; };
    W1638Req e[4];
    bool empty() { return head == tail; }
    s32 pop() { s32 h = head; head = (h + 1) % 4; return h; }
};
struct W1638Motion {
    u8 pad0[8];
    u8* obj;               // 0x08
    W1638Anim* anim;       // 0x0c
    u32 anmatr;            // 0x10
    s32 cur;               // 0x14
    u32 pad18;
    u32 f1c;               // 0x1c
    union {
        u32 flags;         // 0x20
        struct {
            u32 fstop : 1;
            u32 floop : 1;
            u32 fb2 : 5;
            u32 fb7 : 1;
            u32 fb8 : 1;
            u32 fb9 : 3;
            u32 fb12 : 1;
            u32 fb13 : 1;
            u32 fb14 : 18;
        };
    };
    u32 pad24[2];
    f32 end;               // 0x2c
    f32 time;              // 0x30
    f32 hold;              // 0x34
    f32 loop_start;        // 0x38
    W1638Queue q;          // 0x3c
    u8 pad94[0xa0 - 0x94];
    W1638Vq pos;           // 0xa0
    W1638Vq rot;           // 0xb0
    W1638Vq prev;          // 0xc0
    u32 fd0;               // 0xd0
    u32 fd4;
    u8 padd8[0xf0 - 0xd8];
    u32 ff0;               // 0xf0
    f32 speed;             // 0xf4
    u8 bf8;
    u8 bf9;                // 0xf9
    u8 padfa[2];
    u32 ffc;               // 0xfc
    u32 f100;              // 0x100
    u32 f104;              // 0x104
    bool has_hold() { return hold > 0.0f; }
};

namespace g19 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
void YS__MOTION__clear_queue(u32) asm("YS__MOTION__clear_queue");
void YS__MOTION__start_motion(u32, u32, f32, f32) asm("YS__MOTION__start_motion");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Motion: clears the queue and starts an animation.
void func_0017f430(u32 motion, u32 anim, f32 blend_time, f32 start_frame) {
    f32 blend_copy = blend_time;
    f32 frame_copy = start_frame;
    u32 motion_copy = motion;
    u32 anim_copy = anim;

    YS__MOTION__clear_queue(motion_copy);  // obj_walk_children
    YS__MOTION__start_motion(motion_copy, anim_copy, blend_copy, frame_copy);
}
}  // namespace g19

// 0017f488 (src/anon/batch_w34.cpp)
namespace g20 {
void dk__Vsync__init(void) asm("_Z15dk__Vsync__initv");
void f17f488(s32, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void MISSION_Activate2d(void*) asm("_ZN2YS7MISSION10Activate2dEv");
void EFFECT_kill(void*) asm("_ZN3ryj6EFFECT4killEv");
u32 YI__MCARD__queue_mkdir(u32, u32, u32, u32) asm("_Z22YI__MCARD__queue_mkdirjjjj");
void Layout_setNum(void*, s32, s32) asm("_ZN2Tz6Layout6setNumEii");
void Ti__MG_EHSidecar__PlayPath(u32, u32, u32, u32) asm("_Z26Ti__MG_EHSidecar__PlayPathjjjj");
void vsync_init_defaults(void) asm("vsync_init_defaults");
void dk__Timer__init(void) asm("dk__Timer__init");
void sceGsSyncVCallback(void*) asm("sceGsSyncVCallback");
void worker_system_init(void) asm("worker_system_init");
void dk__Vsync__vSyncCallback(void) asm("dk__Vsync__vSyncCallback");
void dk__Vsync__vsync_task(void) asm("dk__Vsync__vsync_task");
void func_00102788(u32, u32, u32, void*) asm("func_00102788");
void YS__MOTION__clear_queue(s32) asm("YS__MOTION__clear_queue");  // obj_walk_children
void YS__MOTION__start_by_id(s32, s32, f32, f32) asm("YS__MOTION__start_by_id");
extern u32 D_0032b91c asm("D_0032b91c");
typedef void (*VFn)(void*);

void f17f488(s32 a, s32 b, f32 x, f32 y) {
    YS__MOTION__clear_queue(a);  // obj_walk_children
    YS__MOTION__start_by_id(a, b, x, y);
}
}  // namespace g20

// 0017f4e0 (src/anon/batch_w37.cpp)
namespace g21 {
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
typedef s32 (*VFn)(void*);
typedef void (*VFn0)(void*);
void* YS__MOTION__id_to_num(void*) asm("YS__MOTION__id_to_num");
void* YS__MOTION__start_id(void*, void*) asm("YS__MOTION__start_id");
u8* bar_find_nth(void*, u32, u32) asm("bar_find_nth");  // entry_array_find_nth

// Probably returns whether the motion's current animation differs from the type-9 archive entry
// for its current motion id.
s32 YS__MOTION__is_change(u8* motion) {
    void* anim = YS__MOTION__start_id(motion, YS__MOTION__id_to_num(motion));
    if (anim) {
        BarEntry* entry = (BarEntry*)bar_find_nth(anim, 9, 0);  // entry_array_find_nth
        if ((u32)YS_MOTION(motion)->anim != entry->data) return 1;
    }
    return 0;
}
}  // namespace g21

// 0017f540 (src/anon/auto80_199_queue.cpp)
namespace g22 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 YS__MOTION__start_2(...) asm("YS__MOTION__start_2");
void YS__MOTION__clear_queue(u32) asm("YS__MOTION__clear_queue");
u32 YS__MOTION__is_change(u32, u32) asm("YS__MOTION__is_change");
f32 YS__MOTION__walk_to_run(u32, u32, f32, f32) asm("YS__MOTION__walk_to_run");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Changes the motion to `anim` with blending, clearing the queue first; uses the
// walk/run blend when switching between those.
void func_0017f540(u32 motion, u32 anim, f32 blend_time, f32 start_frame) {
    f32 blend_copy = blend_time;
    f32 frame_copy = start_frame;
    u32 motion_copy = motion;
    u32 anim_copy = anim;

    YS__MOTION__clear_queue(motion_copy);  // obj_walk_children
    u32 changed = YS__MOTION__is_change(motion_copy, anim_copy);

    if (changed != 0) {
        f32 run_frame = YS__MOTION__walk_to_run(motion_copy, anim_copy, blend_copy, frame_copy);
        ((u32(*)(u32, u32, f32, f32))YS__MOTION__start_2)(motion_copy, anim_copy, blend_copy, run_frame);
    }
}
}  // namespace g22

// 0017f5e0 (src/anon/tiny_wrappers_more.cpp)
namespace g23 {
u32 YS__MOTION__push_queue(u32, u32, u32, u32) asm("YS__MOTION__push_queue");

u32 func_0017f5e0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__MOTION__push_queue(a0, a1, a2, a3);
}
}  // namespace g23

// 0017f5f8 (src/anon/tiny_jal_wrappers.cpp)
namespace g24 {
u32 YS__MOTION__push_queue(u32, u32, u32, u32) asm("YS__MOTION__push_queue");

// Queues a motion that continues from the current one.
u32 YS__MOTION__cont_push(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, req = 0u, flags = 0u;
    req = YS__MOTION__push_queue(r4, r5, r6, r7);
    flags = ((YsMotionReq*)req)->flags;
    flags = (u32)(flags | 0x0001u);
    ((YsMotionReq*)req)->flags = flags;
    return req;
}
}  // namespace g24

// 0017f620 (src/anon/batch_w1638.cpp)
namespace g25 {
struct W1638Mtx {
    f32 m[4][4];
    W1638Mtx& operator=(const W1638Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
};
s32 W1638_is_no_motion(W1638Motion*) asm("_ZN2YS6MOTION12is_no_motionEv");
void W1638_exec_trigger(W1638Motion*, f32, f32) asm("_ZNK2YS6ANMATR12exec_triggerEPNS_6MOTIONEff");
void W1638_check_range(W1638Motion*, f32) asm("_ZNK2YS6ANMATR11check_rangeEPNS_6MOTIONEf");
u32 W1638_is_player(u32, s32) asm("_ZNK2YS9MOTIONSET9is_playerEv");
void motion_apply_root_delta(W1638Motion*, f32) asm("motion_apply_root_delta");
void YS__ANMATR__Reset(W1638Motion*) asm("YS__ANMATR__Reset");
void YS__OBJ__check_battle_to_relax(u8*) asm("YS__OBJ__check_battle_to_relax");
void YS__MOTION___Capture(u32, u32, u32, u8*, u32, f32) asm("YS__MOTION___Capture");
void YS__MOTION__start_by_id(W1638Motion*, s32, f32, f32) asm("YS__MOTION__start_by_id");
void W1638_identity(W1638Mtx*) asm("_Z20fmatrix_set_identityPv");
W1638Mtx& W1638_rotateY(W1638Mtx*, f32) asm("_ZN2kn7FMatrix7rotateYEf");
u32 W1638_get_allocator(void) asm("_ZN4AREA12GetAllocatorEv");
u32 W1638_copy_pose(u32, u32) asm("_Z34kn__Motion__duplicateMotionContextPv");
void W1638_matrix_swap(u32) asm("_ZN2kn8ModelObj10matrixSwapEv");

// ---- 0017f620: advance the motion by dt: hold/loop handling, end of clip, next queued request, triggers.
void YS__MOTION__add_time(W1638Motion* m, f32 dt) {
    m->bf9 = 0;
    if (W1638_is_no_motion(m)) return;
    W1638Vq* rot = &m->rot;
    rot->zero();
    if (m->fstop) return;
    m->floop = 0;
    m->fb8 = 0;
    f32 old = m->time;
    m->time += dt * m->speed;
    if (m->has_hold()) {
        if (m->hold <= m->time) {
            m->time = (m->time - m->hold) + m->loop_start;
            m->hold = 0.0f;
            m->fstop = 1;
            W1638_exec_trigger(m, m->loop_start, -1.0f);
            W1638_exec_trigger(m, m->loop_start, m->time);
        }
    } else if (m->end <= m->time) {
        W1638Vq tmp;
        W1638_exec_trigger(m, old, m->end);
        motion_apply_root_delta(m, m->end);
        tmp = *rot;
        m->time -= m->end;
        W1638Queue* q = &m->q;
        if (q->empty()) {
            motion_apply_root_delta(m, m->anim->vt->length(m->anim));
            m->time += m->anim->vt->length(m->anim);
            if (m->end < m->time) {
                m->time = m->end;
            } else {
                W1638_exec_trigger(m, m->anim->vt->length(m->anim), m->time);
            }
            rot->zero();
            motion_apply_root_delta(m, m->time);
            rot->add(tmp);
            YS__OBJ__check_battle_to_relax(m->obj);
        } else {
            if (m->f1c) YS__OBJ__check_battle_to_relax(m->obj);
            s32 h = q->pop();
            W1638Req* e = &q->e[h];
            if (e->fn) e->fn(m->obj);
            if (q->e[h].flags % 2) {
                m->cur = e->id;
                u32 sv = m->f100;
                YS__MOTION___Capture(m->ffc, W1638_is_player(sv, e->id), m->ff0, m->obj, 0, e->blend);
                m->f100 = sv;
            } else {
                YS__MOTION__start_by_id(m, e->id, e->blend, e->start);
            }
        }
        m->floop = 1;
    } else {
        W1638_exec_trigger(m, old, m->time);
    }
    YS__ANMATR__Reset(m);
    W1638_check_range(m, m->has_hold() ? m->loop_start : m->time);
}
}  // namespace g25

// 0017f938 (src/anon/batch_w1899_nsa.cpp)
namespace g26 {
struct W1638Mtx {
    W1638Vq a, b, c, t;
    W1638Mtx& operator=(const W1638Mtx& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
};
extern "C" void kn__IKAdjust__ctor(void*) asm("kn__IKAdjust__ctor");
struct W1638Node {
    u8 pad[32];
    W1638Node() { kn__IKAdjust__ctor(this); }
    ~W1638Node() {}
};
s32 W1638_is_no_motion(W1638Motion*) asm("_ZN2YS6MOTION12is_no_motionEv");
void W1638_exec_trigger(W1638Motion*, f32, f32) asm("_ZNK2YS6ANMATR12exec_triggerEPNS_6MOTIONEff");
void W1638_check_range(W1638Motion*, f32) asm("_ZNK2YS6ANMATR11check_rangeEPNS_6MOTIONEf");
u32 W1638_is_player(u32, s32) asm("_ZNK2YS9MOTIONSET9is_playerEv");
void motion_apply_root_delta(W1638Motion*, f32) asm("motion_apply_root_delta");
void W1638_identity(W1638Mtx*) asm("_Z20fmatrix_set_identityPv");
W1638Mtx& W1638_rotateY(W1638Mtx*, f32) asm("_ZN2kn7FMatrix7rotateYEf");
u32 W1638_get_allocator(void) asm("_ZN4AREA12GetAllocatorEv");
u32 W1638_copy_pose(u32, u32) asm("_Z34kn__Motion__duplicateMotionContextPv");
void W1638_matrix_swap(u32) asm("_ZN2kn8ModelObj10matrixSwapEv");
void YS__MOTION__dtor(W1638Motion*) asm("YS__MOTION__dtor");
void YS__MOTION__update_aabb(W1638Motion*) asm("YS__MOTION__update_aabb");
void clear_vec_at160(W1638Motion*) asm("clear_vec_at160");
void YS__MOTION__make_ik_adjust(W1638Motion*, W1638Node*) asm("YS__MOTION__make_ik_adjust");
void skeleton_matrices_mul(u32, W1638Mtx*) asm("skeleton_matrices_mul");
u32 YS__LOOKAT__make_to_face(u8*) asm("YS__LOOKAT__make_to_face");
void kn__ModelObj__calcWithMatrix(u32, u8*, W1638Anim*, u32, W1638Node*, u32, f32) asm("kn__ModelObj__calcWithMatrix");
void motion_update_se(W1638Motion*) asm("motion_update_se");
void YS__MOTION__exec_effect(W1638Motion*) asm("YS__MOTION__exec_effect");

// Per-frame motion update: advances the animation, builds skeleton matrices with
// IK and look-at adjustments, updates the bounding box, applies root movement
// and fires motion sound and effect triggers.
void YS__MOTION__exec(W1638Motion* m) {
    u32 model = YS_PARTY(m->obj)->model;
    if (m->fstop) {
        YS__MOTION__dtor(m);
        if (m->has_hold()) {
            W1638Mtx mtx;
            W1638Node nodes[16];
            if (m->f104 & 2) {
                m->fd0 = W1638_copy_pose(model, W1638_get_allocator());
                W1638_identity(&mtx);
                mtx.t.x = -m->prev.x;
                mtx.t.y = m->prev.y;
                mtx.t.z = m->prev.z;
                mtx = W1638_rotateY(&mtx, m->prev.w);
                skeleton_matrices_mul(m->fd0, &mtx);
            }
            YS__MOTION__make_ik_adjust(m, nodes);
            kn__ModelObj__calcWithMatrix(model, (u8*)YS_PARTY(m->obj)->field_40, m->anim, YS__LOOKAT__make_to_face(YS_PARTY(m->obj)->lookat), nodes, 0, m->loop_start);
            m->fd4 = W1638_copy_pose(model, W1638_get_allocator());
            if (!(m->f104 & 2)) m->fd0 = W1638_copy_pose(model, W1638_get_allocator());
            W1638_matrix_swap(model);
        } else {
            YS__MOTION__update_aabb(m);
        }
        clear_vec_at160(m);
        m->fstop = 0;
    }
    motion_apply_root_delta(m, m->time);
    m->prev = m->pos;
    m->fb7 = 1;
    motion_update_se(m);
    YS__MOTION__exec_effect(m);
    if (m->fb13) {
        m->fb13 = 0;
        m->fb12 = 1;
    } else {
        m->fb12 = 0;
    }
}
}  // namespace g26

// 0017fba0 (src/anon/batch_w1941_nsa.cpp)
namespace g27 {
extern "C" void kn__IKAdjust__ctor(void*) asm("kn__IKAdjust__ctor");
struct E1941 { u8 d[32]; E1941() { kn__IKAdjust__ctor(this); } ~E1941() {} };
struct Sub1941 { u8 pad[1184]; u8 m[464]; void* p1648; };
struct Obj1941 {
    u8 pad0[8]; Sub1941* sub; s32 v12; u8 pad1[16]; u32 flags32; u8 pad2[12];
    f32 f48; f32 f52; u8 pad3[152]; s32 v208; s32 v212; u8 pad4[44]; u32 flags260;
};
static inline bool gt0_1941(f32 x) { return 0.0f < x; }
s32 func_00180cd0(Obj1941*) asm("func_00180cd0");
void kn__ModelObj__calc(void*) asm("kn__ModelObj__calc");
void YS__MOTION__make_ik_adjust(Obj1941*, E1941*) asm("YS__MOTION__make_ik_adjust");
void YS__MOTION__check_ik(Obj1941*, E1941*) asm("YS__MOTION__check_ik");
s32 YS__LOOKAT__make_to_face(void*) asm("YS__LOOKAT__make_to_face");
void kn__ModelObj__calcMotion(f32, void*, s32, s32, s32, s32, E1941*, s32) asm("kn__ModelObj__calcMotion");
void kn__ModelObj__calcWithMatrix(f32, void*, s32, s32, s32, E1941*, s32) asm("kn__ModelObj__calcWithMatrix");

// Computes the model's pose for the current motion frame: applies IK and
// look-at adjustments, then calculates bone matrices (with or without a parent
// matrix).
void YS__MOTION__calc(Obj1941* self, s32 a) {
    void* h = self->sub->p1648;
    self->flags32 &= ~0x80;
    self->flags260 = (self->flags260 | 1) & ~2;
    if (h != 0) {
        if (func_00180cd0(self) == 0) {
            E1941 arr[16];
            YS__MOTION__make_ik_adjust(self, arr);
            s32 r = YS__LOOKAT__make_to_face(self->sub->m);
            f32 d = self->f52;
            bool pos = gt0_1941(d);
            if (pos) {
                kn__ModelObj__calcMotion(self->f48 / d, h, a, self->v208, self->v212, r, arr, 0);
            } else {
                s32 v = self->v12;
                kn__ModelObj__calcWithMatrix(self->f48, h, a, v, r, arr, 0);
            }
            YS__MOTION__check_ik(self, arr);
            self->flags260 |= 2;
        } else {
            kn__ModelObj__calc(h);
        }
    }
}
}  // namespace g27

// 0017fd20 (src/anon/tiny_more.cpp)
namespace g28 {

u32 YS__MOTION__is_magic_exec(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v = (u32)(YS_MOTION(a0)->cur + (-56)); return (v < (u32)18); }
}  // namespace g28

// 0017fd30 YS::MOTION::sync (src/yasui/libys/motion.cpp)
namespace YS {
class MOTION {
public:
    u32 is_no_motion() asm("_ZN2YS6MOTION12is_no_motionEv");
    void sync(MOTION*) asm("_ZN2YS6MOTION4syncEPS0_");
};

// Adds another motion to this motion's sync list so they play together.
void MOTION::sync(MOTION* other) {
    YsMotionList* l = &YS_MOTION(this)->sync;
    if (l->tail == 0) {
        l->tail = YS_MOTION(other);
        YS_MOTION(this)->sync.head = YS_MOTION(other);
        YS_MOTION(other)->sync_next = 0;
        return;
    }
    l->tail->sync_next = YS_MOTION(other);
    YS_MOTION(other)->sync_next = 0;
    l->tail = YS_MOTION(other);
}
}  // namespace YS

// 0017fd60 (src/anon/auto80_199_queue.cpp)
namespace g30 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Removes motion `motion` from the sync list of `other` (motions that play in
// lockstep), fixing the list head/tail.
void YS__MOTION__unsync(u32 motion, u32 other) {
    YsMotion* target = YS_MOTION(other);
    YsMotion* node = YS_MOTION(motion)->sync.head;
    YsMotionList* list = &YS_MOTION(motion)->sync;

    YsMotion* prev;
    if (target == node) {
        node = target->sync_next;
        prev = 0;
        YS_MOTION(motion)->sync.head = node;
    } else {
        YsMotion* cur = node->sync_next;
        prev = node;
        if (cur != target) {
            do {
                node = cur->sync_next;
                prev = cur;
                cur = node;
            } while (node != target);
        }
        node = target->sync_next;
        prev->sync_next = node;
    }

    node = list->tail;
    if (target == node) {
        list->tail = prev;
    }

    target->sync_next = 0;
}
}  // namespace g30

// 0017fdc0 (src/anon/batch_w2027_nsa.cpp)
namespace g31 {
struct W2027Node { u8 pad[0x9c]; W2027Node* next; };
struct W2027List {
    W2027Node* head;
    W2027Node* nx(W2027Node* n) { return !n ? head : n->next; }
};

// Returns 1 when node `wanted` is in a motion's sync list.
u8 YS__MOTION__sync_contains(u8* motion, W2027Node* wanted) {
    W2027List* l = (W2027List*)&YS_MOTION(motion)->sync;
    W2027Node* n = 0;
    s32 found;
    while ((n = l->nx(n)) != 0) {
        if (n == wanted) { found = 1; goto out; }
    }
    found = 0;
out:
    return found;
}
}  // namespace g31

// 0017fdf8 (src/anon/batch_w3.cpp)
namespace g32 {
void func_00102c18(s32, s32, void (*)(void*)) asm("func_00102c18");

// Zero the 16-byte vector at +0xa0 (VU0).
void clear_vec_at160(u8* p) {  // clear_vec_at160
    asm volatile(".set noreorder\n\tvsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(YS_MOTION(p)->field_a0) : "memory");
}
}  // namespace g32

// 0017fe10 (src/anon/batch_w79.cpp)
namespace g33 {
typedef s32 (*VF4)(void*, u8, s32, s32);
typedef void (*VF0)(void*);
typedef s32 (*VF24)(void*, f32*, f32);
typedef void (*DtorFn)(void*);
typedef void (*FreeFn)(void*, void*);
void YS__PLAYER__move_stop(void*, void*) asm("YS__PLAYER__move_stop");  // clear_vecs_three
void func_00178cf8_1(void*) asm("YS__PLAYER__move_stop");
s32 func_00180cd0(void*) asm("func_00180cd0");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");
void func_00102788(u32, s32, s32, void (*)(void)) asm("func_00102788");
static inline bool is_up(u8* o) { return YS_MOTION(o)->hold > 0.0f; }

// Gets the root bone movement of a motion at time `t` (current time when negative): x,
// y, z (y and z flipped) and the turn angle. Zero if the motion is off.
f32* motion_get_root_trans(f32* out, u8* o, f32 t) {
    f32 m[16];
    u8* c;
    if (t < 0.0f) t = YS_MOTION(o)->time;
    if (func_00180cd0(o) != 0 || is_up(o) ||
        (c = YS_MOTION(o)->anim, (*(VF24*)(*(u8**)c + 24))(c, m, t) != 0)) {
        asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(out) : "memory");
        return out;
    }
    out[1] = -m[13];
    out[0] = m[12];
    out[2] = -m[14];
    out[3] = -func_002f8ad0(m[8], m[10]);
    return out;
}
}  // namespace g33

// 0017fef0 (src/anon/batch_w46.cpp)
namespace g34 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq vsub46(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void vaddto46(Vq& a, const Vq& b) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&a), "r"(&b) : "memory");
}
void operator delete[](void*) asm("func_00106450");
void kn__ModelObj__setStealth(u8* o, u32 a1, u32, u32) asm("_Z24kn__ModelObj__setStealthjjjj");
void dk__BgObj__hideGroup(u32 id, u32, u32, u32) asm("_Z20dk__BgObj__hideGroupjjjj");
u8* YS__AREAINFO__Get(s32 a, s32 b, u32, u32) asm("_Z17YS__AREAINFO__Getjjjj");
void shake_static_init_destruct(u32 a, u32 b, u32, u32) asm("_Z26shake_static_init_destructjjjj");
void Tz__MultiSeq__DeleteSeqArray(u8* p, u32, u32, u32) asm("_Z28Tz__MultiSeq__DeleteSeqArrayjjjj");
void func_001397d8_i(s32 id) asm("_Z21dk__Obj2D__leaveGroupi");
f32 FixRadian46(f32 x) asm("_ZN2YS4MATH9FixRadianEf");
void Activate46(char*) asm("_ZN2YS4UNIT8ActivateEPc");
struct VObj11c { void (**vt)(VObj11c*, u32, u32); };
s32 kn__Model__isAnyStealth(VObj11c*, u32) asm("kn__Model__isAnyStealth");
struct Node139 { void (**vt)(Node139*); Node139* next; u32 pad[2]; s32 id; };
struct Head139 { u32 pad; Node139* first; };
extern Head139* dk_obj2d_heap asm("dk_obj2d_heap");
static inline Node139* Next139(Node139* n) {
    Head139* h = dk_obj2d_heap;
    if (!n) return h->first;
    return n->next;
}
struct Node160 { u8 pad[128]; Node160* next; u8 pad2[292]; u32 id; };
extern Node160* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__hide(Node160*) asm("dk__BgObj__hide");
static inline Node160* Next160(Node160* n) {
    if (!n) return dk_bgobj_list;
    return n->next;
}
f32 to_2f9a38(f32, f32) asm("to_2f9a38");  // to_2f9a38
struct Obj17f { u8 pad[160]; Vq pos; Vq rot; };
Vq motion_get_root_trans(Obj17f*) asm("motion_get_root_trans");

// Sets the object's position to the motion's root translation and adds the change to its rot
// vector (w wrapped as an angle).
void motion_apply_root_delta(Obj17f* p) {
    Vq t = motion_get_root_trans(p);
    Vq* rot = &p->rot;
    Vq d = vsub46(t, p->pos);
    vaddto46(*rot, d);
    p->rot.w = FixRadian46(p->rot.w);
    p->pos = t;
}
}  // namespace g34

// 0017ff68 (src/anon/batch_w62.cpp)
namespace g35 {
struct u128 { u32 w[4]; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vr {
    union { u128 q; f32 f[4]; };
    Vr() {}
    Vr(const Vr& o) {
        asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder"
                     : : "r"(this), "r"(&o) : "$8", "memory");
    }
    void operator=(const Vr& o) { if (this != &o) QCOPY(this, &o); }
};
void abort(void) asm("abort") __attribute__((noreturn));
struct VObj1246 { u32 (**vt)(...); };
typedef u32 (*Fn1246)(VObj1246*, u32, u32, u32, u32, u8, u32);
void dk__FPSCamera__static_init_and_destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z38dk__FPSCamera__static_init_and_destroyjjjj");
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
static inline bool isPos(f32 x) { return 0.0f < x; }
struct S17f { u8 pad[48]; f32 f30; f32 f34; u8 pad2[104]; Vr v; };

// Returns v scaled by f30/f34 (w cleared), or v unchanged if f34 <= 0.
Vr YS__MOTION__get_trans(S17f* s) {
    bool pos = isPos(s->f34);
    if (pos) {
        Vr r;
        Vr t;
        f32 k = s->f30 / s->f34;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(&t), "r"(&s->v), "f"(k) : "$8", "memory");
        r = t;
        r.f[3] = 0.0f;
        return r;
    }
    return s->v;
}
}  // namespace g35

// 0017fff8 (src/anon/auto80_199_queue.cpp)
namespace g36 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
u32 func_00180cd0(u32) asm("func_00180cd0");
void func_001447e0(u32, u32, u32) asm("func_001447e0");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
u32 fn(...) asm("fn");
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// The motion's anim object: called through vtable slot 0x14 with two output buffers (the AABB).
struct AnimVt { u32 fn_0, fn_4, fn_8, fn_c, fn_10, fn_14; };
struct AnimObj { AnimVt* vt; };
typedef char check_AnimVt_fn_14[((u32)&((AnimVt*)0)->fn_14 == 0x14) ? 1 : -1];

// Updates the motion's bounding box from the animation and transforms it, unless that is
// disabled.
void YS__MOTION__update_aabb(u32 motion) {
    u8 buf[32];

    u32 motion_copy = motion;
    u32 box_max = (u32)(buf + 16);

    if (func_00180cd0(motion_copy) == 0) {
        u32 anim = (u32)YS_MOTION(motion_copy)->anim;
        u32 fn = ((AnimObj*)anim)->vt->fn_14;
        ((void(*)(u32, u32, u32))fn)(anim, (u32)buf, box_max);

        func_001447e0((u32)YS_MOTION(motion_copy)->field_d8, (u32)buf, box_max);
    }
}
}  // namespace g36

// 00180058 (src/anon/batch_w99.cpp)
namespace g37 {
u8* bar_find_named(u32, s32, s32, s32) asm("bar_find_named");  // find_entry16_by_half_word
void YS__MOTION__start_motion(u8*, u32, f32, f32) asm("YS__MOTION__start_motion");
void func_00180800(u8*, s32) asm("func_00180800");

// Starts a "capture" motion `id` (a motion borrowed from another motion set)
// on the object, storing the set and reference.
void YS__MOTION___capture(u8* p, u32 res, s8* id, u32 a, u32 b, s32* ref, f32 s)
{
    s32 i;
    for (i = 0; i < 4; i++) {
        u8* e = bar_find_named(res, -1, id[0] | (id[1] << 8) | (id[2] << 16) | (id[3] << 24), i);  // find_entry16_by_half_word
        if (e && ((BarEntry*)e)->data) {
            YS_MOTION(p)->capture_a = a;
            YS_MOTION(p)->flags_24 |= 4;
            YS_MOTION(p)->capture_b = b;
            YS_MOTION(p)->capture_mset = 0;
            YS__MOTION__start_motion(p, ((BarEntry*)e)->data, s, 0.0f);
            func_00180800(p, i);
            if (ref) {
                YS_MOTION(p)->ref = ref;
                (*ref)++;
            }
            return;
        }
    }
    YS__MOTION__start_motion(p, 0, 0.0f, 0.0f);
}
}  // namespace g37

extern "C" const char ys_motion_capture_name_fmt[] = "%03d0";

// 001801b0 (src/anon/batch_w100.cpp)
namespace g38 {
extern char ys_motion_capture_name_fmt[] asm("ys_motion_capture_name_fmt");
extern s32 D_0034ec60 asm("D_0034ec60");
u32 func_0016a080(u8*) asm("func_0016a080");
s32 sprintf(char*, const char*, ...) asm("sprintf");
void YS__MOTION___capture(u8*, u32, char*, u32, u32, u32, f32) asm("YS__MOTION___capture");

// Builds the name of a capture motion for party member `o` and starts it via
// YS__MOTION___capture. Returns a status.
s32 YS__MOTION___Capture(u32 a, u32 b, u32 c, u8* o, u32 d, f32 k) {
    char name[16];
    u8** m;
    s32 i;
    sprintf(name, ys_motion_capture_name_fmt, func_0016a080(o));
    YS__MOTION___capture(YS_PARTY(o)->motion, b, name, c, a, d, k);
    if (YS_PARTY(o)->flags_588 & 4) {
        m = YS_PARTY(o)->field_af8;
        for (i = 1; i >= 0; i--) {
            u8* p;
            name[3]++;
            p = *m++;
            if (p) YS__MOTION___capture(YS_PARTY(p)->motion, b, name, c, a, d, k);
        }
    }
    if (--D_0034ec60 >= 0) D_0034ec60 = -1;
    YS_PARTY(o)->field_158 = D_0034ec60;
    return D_0034ec60;
}
}  // namespace g38

// 001802d8 (src/anon/auto80_199_queue.cpp)
namespace g39 {
typedef void (*Fn0)(void);
typedef void (*Fn2)(u32, u32);
typedef u32 (*Fn4)(u32, u32, u32, u32);
typedef u32 (*FnAlloc)(u32, u32, u32);
typedef u32 (*VCall48)(VObj*);
typedef void (*VCall4)(Obj*, u32);
void YS__MOTION__clear_queue(u32) asm("YS__MOTION__clear_queue");
u32 func_001a97b8(u32, u32) asm("func_001a97b8");
void YS__MOTION___Capture(u32, u32, u32, u32, u32, f32) asm("YS__MOTION___Capture");
typedef void (*FnA0)(u32);
typedef void (*VirtCall)(u32 a0, u32 a1, u32 a2);
typedef void (*VirtCall2)(u32 a0, u32 a1);
typedef u32 (*Fn001c9110)(u32);
typedef u32 (*VirtFn)(Obj*, Arg*);
typedef void (*Cb)(u32);
typedef void (*Fn_001d8270)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8310)(u32 a0);
typedef void (*Fn_001d8470)(u32 a0);
typedef void (*Fn_001d8578)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d8bd0)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef void (*Fn_001d9288)(u32 a0, u32 a1, u32 a2, u32 a3);
typedef u32 (*Func_001db610_cb)(u32, u32);
typedef void (*Fn1)(u32);
typedef void (*Fn_0028e080)(u32, u32);
typedef void (*VFn)(u32);
typedef void (*VCall20)(void*);
typedef void (*VCall16)(void*);
typedef u32 (*Method1)(u32);
typedef void (*VFn73d8)(u32 a0, u8 a1, u32 a2);
typedef void (*Fn_0031d8f8)(u32, u32);
typedef void (*Fn_0031d9b8)(u32);
typedef void (*Fn_0031f968)(u32);
typedef void (*Fn_0031f9c0)(u32);
typedef void (*Fn_00321de8)(u32);
typedef void (*Fn_00321e60_dtor)(u32);
typedef void (*Fn_00321e60_mgr)(u32, u32);
typedef void (*Fn_00321ef8)(u32);
typedef void (*Fn_00321f70_dtor)(u32);
typedef void (*Fn_00321f70_mgr)(u32, u32);
typedef void (*Fn_00322008)(u32);
typedef void (*Fn_00322080_dtor)(u32);
typedef void (*Fn_00322080_mgr)(u32, u32);
typedef void (*Fn_00322118_dtor)(u32);
typedef void (*Fn_00322118_mgr)(u32, u32);
typedef void (*Fn_003221b0)(u32);
typedef void (*Fn_00322908)(u32, u32);
typedef void (*Fn_00322a98)(u32);
typedef void (*Fn_00322a10)(u32, u32);
typedef void (*Fn_00322b10_dtor)(u32);
typedef void (*Fn_00322b10_mgr)(u32, u32);
typedef void (*FnMgr)(u32, u32);

// Captures motion `motion_id` from motion set `mset` for party object `party`: clears
// its motion queue, starts the capture and stores the set and id.
void func_001802d8(u32 a0, u32 mset, u32 a2, u32 party, u32 motion_id, u32 a5, f32 a6) {
    f32 f20 = a6;
    u32 s4 = a0;
    u32 mset_copy = mset;
    u32 s1 = a2;
    u32 party_copy = party;
    u32 motion_id_copy = motion_id;
    u32 s5 = a5;

    YS__MOTION__clear_queue((u32)YS_PARTY(party_copy)->motion);  // obj_walk_children
    u32 anim = func_001a97b8(mset_copy, motion_id_copy);

    YS__MOTION___Capture(s4, anim, s1, party_copy, s5, f20);

    YS_PARTY(party_copy)->field_240 = mset_copy;
    YS_PARTY(party_copy)->motion_id = motion_id_copy;
}
}  // namespace g39
