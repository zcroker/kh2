/*
 * System overview: look-at (characters turning their head and eyes toward something).
 * What it does in the game: makes a character's head/eyes aim at a target object, a position or a
 * direction, within yaw/pitch limits, and tests whether a target is inside the facing cone (so
 * a character only looks at things it could plausibly see).
 * Main entry points: YS__LOOKAT__start/start_2/start_dir (begin looking), set_bone (which bone
 * turns), make_to_face (build a "face this" request), set_pos_limit_can_look, is_exec, Replace
 * (move a look-at from one object to another), YS__OBJ__can_look/can_look_2 (cone tests).
 * Globals: ys_lookat_face_req_set/ys_lookat_face_req (the shared "face this" request built by make_to_face).
 * Connections: YS::OBJ (positions, aim position, direction, collision search), YS::MATH
 * (VectorAngle), VU0 vector code. Probably used by NPC talk (npc.cpp) and party objects.
 */
#include "../../common/types.h"
#include "lookat.h"
#include "party_obj.h"

// YS::LOOKAT (0x1b0448-0x1b13d8): head/eye look-at control (aim with yaw/pitch limits, facing
// cone test). Assembled from the matched per-function sources; each source's declarations stay
// in their own namespace (srcN) and every external symbol is bound by asm label. The VU0 and
// lq/sq code is hand-written inline asm, as in the original.

// ==== from src/anon/batch_w213.cpp
namespace src0 {


struct S1b0 { u32 a; u32 pad[2]; u32 b; };

struct R16 { u8 pad[6]; u16 h; };
extern R16* YS__OBJ__search_collision(u32, u32, s32) asm("YS__OBJ__search_collision");

}

// 1b0448
namespace src0 {
void YS__LOOKAT__set_bone(S1b0* look, u32 obj) asm("YS__LOOKAT__set_bone");
void YS__LOOKAT__set_bone(S1b0* look, u32 obj) {
    R16* collision = YS__OBJ__search_collision(obj, 12, -1);
    if (collision) { look->a = obj;  look->b = collision->h; }
}
}

// ==== from src/anon/batch_w19.cpp
namespace src1 {


struct Ref0498 { u8* o; u32 x; bool f; };

}

// 1b0498
namespace src1 {
// Returns true when the look-at has an object and either its field f is 0 or the object's flag
// 0x4000000 is set.
bool YS__LOOKAT__is_exec(Ref0498* p) asm("YS__LOOKAT__is_exec");
bool YS__LOOKAT__is_exec(Ref0498* p) {  // obj_check_ready_flags
    u8* o = p->o;
    if (!o) return false;
    return (u8)(!p->f & 1) || (YS_PARTY(o)->flags_160 & 0x4000000) != 0;
}
}

// ==== from src/anon/auto80_199_queue.cpp
namespace src2 {
u32 YS__OBJ__is_exist(...) asm("YS__OBJ__is_exist");
u32 YS__FADE__exec(...) asm("YS__FADE__exec");
u32 YS__LOOKAT__is_exec(u32 a0) asm("YS__LOOKAT__is_exec");
void ys_obj_get_aim_pos(void* a0, u32 a1) asm("ys_obj_get_aim_pos");
void YS__LOOKAT__set_pos_limit_can_look(u32 a0, void* a1) asm("YS__LOOKAT__set_pos_limit_can_look");

}

// 1b04d8
namespace src2 {
// Updates the look-at controller: fades the look weight and, when the target
// object exists, aims at its aim position within the allowed head range.
void func_001b04d8(u32 look_arg) asm("func_001b04d8");
void func_001b04d8(u32 look_arg) {
    u32 look = look_arg;

    if (YS__LOOKAT__is_exec(look) == 0) {  // obj_check_ready_flags
        const f32 z = 0.0f;
        u32 fade_active = 1;
        if (((YsLookAt*)look)->fade_10[1] == z) {
            fade_active = 0;
        }
        u32 fade_flag = fade_active & 0xff;
        if (fade_flag != 0) {
            ((YsLookAt*)look)->fade_10[0] = z;
        }
        return;
    }

    YS__FADE__exec(look + 16);  // float_accumulate_clamped

    if (((YsLookAt*)look)->fade_10[0] == 0.0f) {
        ((YsLookAt*)look)->mode = 0;
    }

    if ((u32)((YsLookAt*)look)->mode != 2) {
        return;
    }

    u32 target_exists = YS__OBJ__is_exist(((YsLookAt*)look)->target_30);
    if (target_exists != 0) {
        u8 tmp[16];
        ys_obj_get_aim_pos(tmp, ((YsLookAt*)look)->target_30);
        YS__LOOKAT__set_pos_limit_can_look(look, tmp);
    } else {
        ((YsLookAt*)look)->mode = 0;
    }
}
}

// ==== from src/anon/batch_w278.cpp
namespace src3 {

struct Vq278 {
    f32 x, y, z, w;
    Vq278& operator=(const Vq278& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct Res278 { Vq278 v; u64 id:16; u64 flag:1; u64 rest:47; };

struct Src278 { u8 pad[4]; s32 type; u8 pad2[4]; u16 id; u8 pad3[2]; f32 t; u8 pad4[12]; Vq278 v; };
extern s8 ys_lookat_face_req_set asm("ys_lookat_face_req_set");
extern Res278 ys_lookat_face_req asm("ys_lookat_face_req");
void func_001b13d0() asm("func_001b13d0");
void func_002fd188(void (*)()) asm("func_002fd188");
s32 YS__LOOKAT__is_exec(Src278*) asm("YS__LOOKAT__is_exec");
f32 cosf(f32) asm("cosf");

}

// 1b0580
namespace src3 {
// Builds the look-at rotation applied to the face/head bone from the look-at
// state in `s`; returns the result entry (probably null when not active).
Res278* YS__LOOKAT__make_to_face(Src278* s) asm("YS__LOOKAT__make_to_face");
Res278* YS__LOOKAT__make_to_face(Src278* s) {
    if (!ys_lookat_face_req_set) {
        ys_lookat_face_req_set = 1;
        func_002fd188(func_001b13d0); /* static local dtor registration */
    }
    if (!YS__LOOKAT__is_exec(s)) return 0;
    switch (s->type) {
    case 0:
        return 0;
    case 1:
    case 2:
        ys_lookat_face_req.v = s->v;
        ys_lookat_face_req.v.w = (1.0f - cosf(s->t * 3.1415927f)) * 0.5f;

        ys_lookat_face_req.id = s->id;
        ys_lookat_face_req.flag = 0;
        break;
    case 3:
        ys_lookat_face_req.v = s->v;
        ys_lookat_face_req.v.w = (1.0f - cosf(s->t * 3.1415927f)) * 0.5f;

        ys_lookat_face_req.id = s->id;
        ys_lookat_face_req.flag = 1;
        break;
    }
    return &ys_lookat_face_req;
}
}

// ==== from src/anon/tiny_auto80_queue.cpp
namespace src4 {
void YS__FADE__start(u32, f32, f32, f32) asm("YS__FADE__start");
void YS__FADE__start(u32, f32, f32, f32) asm("YS__FADE__start");
void YS__FADE__start(u32, f32, f32, f32) asm("YS__FADE__start");

}

// 1b0700
namespace src4 {
void func_001b0700(u8* look, f32 duration) asm("func_001b0700");
void func_001b0700(u8* look, f32 duration) {
    YS__FADE__start((u32)(look + 16), ((YsLookAt*)look)->fade_10[0], 0.0f, duration);
}
}

// ==== from src/anon/batch_w44.cpp
// shared by the functions below (was copied into each namespace)
struct Q16;
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));

namespace src5 {


void YS__FADE__start(void*, f32, f32, f32) asm("YS__FADE__start");

}

// 1b0728
namespace src5 {
// Look-at: starts looking at a point, fading in over time `f`.
void YS__LOOKAT__start(u8* o, Q16* q, u32 c, f32 f) asm("YS__LOOKAT__start");
void YS__LOOKAT__start(u8* o, Q16* q, u32 c, f32 f) {
    if (((YsLookAt*)o)->field_c >= 0) {
        ((YsLookAt*)o)->mode = 1;
        Q16* d = (Q16*)(o + 32);
        if (d != q) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(q) : "$8", "memory");
        YS__FADE__start(o + 16, 0.0f, 1.0f, f);
        ((YsLookAt*)o)->field_8 = c;
    }
}
}

// ==== from src/anon/batch_w79.cpp
namespace src6 {

typedef unsigned int u128 __attribute__((mode(TI)));


struct Q16 {
    u128 v;
    Q16() {}
    Q16(const Q16& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};


struct OBv { u32 f0; s32 f4; s32 f8; s32 f12; u8 pad16[32]; s32 f48; u8 pad52[12]; Q16 v64; s32 f80; };


struct VB { u16 a, b, c, d; };
void YS__OBJ__get_dir(Q16*, void*) asm("YS__OBJ__get_dir");
void* YS__OBJ__search_collision(u32, s32, s32) asm("YS__OBJ__search_collision");
void YS__FADE__start(void*, f32, f32, f32) asm("YS__FADE__start");

}

// 1b0798
namespace src6 {
// Starts looking toward a direction (`a`, `b`) over time `t`: sets the look
// state and starts the weight fade.
void YS__LOOKAT__start_2(OBv* o, s32 a, s32 b, f32 t) asm("YS__LOOKAT__start_2");
void YS__LOOKAT__start_2(OBv* o, s32 a, s32 b, f32 t) {
    VB* v;
    Q16 tmp;
    if (o->f12 < 0) return;
    v = (VB*)YS__OBJ__search_collision(o->f0, 20, -1);
    if (v == 0) return;
    {
    Q16* d = &o->v64;
    o->f12 = v->d;
    o->f4 = 2;
    o->f48 = a;
    YS__OBJ__get_dir(&tmp, (void*)a);
    *d = tmp;
    }
    *(f32*)&o->f80 = 0.0f;
    YS__FADE__start(&o->f8 + 2, *(f32*)&o->f80, 1.0f, t);
    o->f8 = b;
}
}

// ==== from src/anon/batch_w45.cpp
namespace src7 {
void lookat_set_dir(u8*, u32) asm("lookat_set_dir");
void YS__FADE__start(u8*, f32, f32, f32) asm("YS__FADE__start");

}

// 1b0858
namespace src7 {
// Turns the head look-at toward a direction over a time.
void YS__LOOKAT__start_dir(u8* look, f32 duration, u32 dir, u32 field8_value) asm("YS__LOOKAT__start_dir");
void YS__LOOKAT__start_dir(u8* look, f32 duration, u32 dir, u32 field8_value) {
    if (((YsLookAt*)look)->field_c >= 0) {
        ((YsLookAt*)look)->mode = 3;
        lookat_set_dir(look, dir);
        YS__FADE__start(look + 16, 0.0f, 1.0f, duration);
        ((YsLookAt*)look)->field_8 = field8_value;
    }
}
}

// ==== from src/anon/batch_w54.cpp
namespace src8 {

typedef unsigned int u128 __attribute__((mode(TI)));


// 128-bit value with a self-checking lq/sq copy
struct Q16 {
    u128 v;
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};

// same, but the original leaves the jr ra delay slot empty
static inline f32 vu0_normalize_nr(Q16& v) {
    f32 len;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\t"
                 "vaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\t"
                 "vaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t"
                 "vmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
                 : "=f"(len) : "r"(&v) : "$8", "memory");
    return len;
}
}

// 1b08c8
namespace lookat {
void func_001b08c8(u8* p, const Q16* v) asm("func_001b08c8");
void func_001b08c8(u8* p, const Q16* v) {
    Q16* d = (Q16*)(p + 32);
    if (d != v) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(v) : "$8", "memory");
}
}

// 1b08e8
namespace src8 {
// Sets the look-at direction (normalized).
void lookat_set_dir(u8* p, const Q16* v) asm("lookat_set_dir");
void lookat_set_dir(u8* p, const Q16* v) {
    Q16* d = (Q16*)(p + 32);
    *d = *v;
    vu0_normalize_nr(*d);
}
}

// ==== from src/anon/batch_w2477_nsa.cpp
namespace src9 {
// 001b0940: aim a direction toward a target with per-frame and absolute yaw/pitch limits (VU0 vector helpers).
struct V09 {
    f32 x, y, z, w;
    V09() {}
    V09(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V09(const V09& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V09& operator=(const V09& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V09 operator-(const V09& b) const
    {
        V09 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V09 operator+(const V09& b) const
    {
        V09 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V09 operator*(f32 k) const
    {
        V09 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    V09 operator^(const V09& b) const
    {
        V09 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));

struct M09 {
    V09 r[4];
    M09() {}
    V09 operator*(const V09& v) const
    {
        V09 o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder"
                     : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));

struct Pair09 { V09 a, b; };

struct Tgt09 { u8 pad[16]; s16 yaw; s16 pitch; };

struct Obj09 { u32 actor; u8 pad[28]; V09 pos; V09 x30; V09 dir; f32 angle; };
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
Tgt09* YS__OBJ__search_collision(u32, s32, s32) asm("YS__OBJ__search_collision");
Pair09 YS__COLLISION__set(u32, Tgt09*) asm("YS__COLLISION__set");
V09 YS__OBJ__get_dir(u32) asm("YS__OBJ__get_dir");
void fmatrix_set_identity(M09*) asm("fmatrix_set_identity");
void func_0011b6d8(M09*, f32) asm("func_0011b6d8");
void func_0011b720(M09*, f32) asm("func_0011b720");
void func_0011b768(M09*, f32) asm("func_0011b768");
f32 YS__MATH__VectorAngle(V09, V09) asm("YS__MATH__VectorAngle");
f32 fabsf(f32) asm("fabsf");
f32 func_002f8ad0(f32, f32) asm("func_002f8ad0");


f32 dotr(const V09&, const V09&) asm("YS__MATH__VectorAngle");
}

// 1b0940
namespace src9 {
// Clamps a look-at target so the actor only turns its head within the allowed
// yaw/pitch range. Reads the actor direction and look collision, measures the
// angle to `target`, and limits the stored yaw and pitch.
void YS__LOOKAT__set_pos_limit_can_look(Obj09* o, V09* target) asm("YS__LOOKAT__set_pos_limit_can_look");
void YS__LOOKAT__set_pos_limit_can_look(Obj09* o, V09* target)
{
    f32 a = 0.017453292f;
    f32 lim = 0.08726646f;
    f32 lim3 = 0.0523598753f;
    f32 f;
    if (!YS__OBJ__is_exist(o->actor)) return;
    Tgt09* t = YS__OBJ__search_collision(o->actor, 20, -1);
    if (!t) return;
    Pair09 p = YS__COLLISION__set(o->actor, t);
    f32 maxYaw = t->yaw * a;
    f32 maxPitch = t->pitch * a;
    V09 d = *target - p.b;
    f32 dist = d.normalize();
    V09 dh(d.x, 0.0f, d.z, 0.0f);
    f32 lh = dh.normalize();
    V09 dv(lh, d.y, 0.0f, 0.0f);
    dv.normalize();
    V09 cur = o->dir;
    V09 ch(cur.x, 0.0f, cur.z, 0.0f);
    f32 lc = ch.normalize();
    V09 cv(lc, cur.y, 0.0f, 0.0f);
    cv.normalize();
    V09 base = YS__OBJ__get_dir(o->actor);
    V09 bh(base.x, 0.0f, base.z, 0.0f);
    f32 lb = bh.normalize();
    V09 bv(lb, base.y, 0.0f, 0.0f);
    bv.normalize();
    {
        M09 m;
        fmatrix_set_identity(&m);
        func_0011b720(&m, o->angle);
        ch = m * bh;
    }
    f = fabsf(YS__MATH__VectorAngle(ch, dh));
    if (lim < f) {
        a = lim;
        V09 c = ch ^ dh;
        if (c.y < 0.0f) a = -0.08726646f;
        M09 m;
        fmatrix_set_identity(&m);
        func_0011b720(&m, a);
        dh = m * ch;
    }
    f = fabsf(YS__MATH__VectorAngle(bh, dh));
    if (maxYaw < f) {
        a = maxYaw;
        V09 c = bh ^ dh;
        if (c.y < 0.0f) a = -maxYaw;
        M09 m;
        fmatrix_set_identity(&m);
        func_0011b720(&m, a);
        dh = m * bh;
    }
    f32 f3 = fabsf(YS__MATH__VectorAngle(cv, dv));
    if (lim3 < f3) {
        a = lim3;
        V09 c = cv ^ dv;
        if (c.z < 0.0f) a = -0.0523598753f;
        M09 m;
        fmatrix_set_identity(&m);
        func_0011b768(&m, a);
        dv = m * cv;
    } else {
        dv = cv;
    }
    f = fabsf(YS__MATH__VectorAngle(bv, dv));
    if (maxPitch < f) {
        a = maxPitch;
        V09 c = bv ^ dv;
        if (c.z < 0.0f) a = -maxPitch;
        M09 m;
        fmatrix_set_identity(&m);
        func_0011b768(&m, a);
        dv = m * bv;
    }
    f32 yaw = func_002f8ad0(dh.x, dh.z);
    f32 pitch = func_002f8ad0(dv.y, dv.x);
    {
        M09 m;
        fmatrix_set_identity(&m);
        func_0011b6d8(&m, -pitch);
        func_0011b720(&m, yaw);
        o->dir = m.r[2];
        { V09 t1(bh); V09 t2(dh); o->angle = dotr(t1, t2); }
        if ((bh ^ dh).y < 0.0f) o->angle = -o->angle;
        o->pos = o->dir * dist + p.b;
        o->pos.w = 1.0f;
    }
}
}

// ==== from src/anon/batch_wcx2_nsa.cpp
namespace src10 {

// Functions that only match with -fno-strict-aliasing (gcc 3.2 combines freed
// stack temporaries only without strict aliasing).

// --------------------
// 001b1100: is the target point inside the facing cone? (flattened direction vs dir,
// cone 15 degrees, or the lock-on target's own range in degrees)
struct V1b1100 {
    f32 x, y, z, w;
    V1b1100() {}
    V1b1100(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    V1b1100(const V1b1100& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V1b1100& operator=(const V1b1100& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V1b1100 operator-(const V1b1100& b) const
    {
        V1b1100 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V1b1100& normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct Pair1b1100 { V1b1100 a, b; };

struct Obj1b1100 { u8 pad[1344]; V1b1100 pos; V1b1100 dir; };

struct Tgt1b1100 { u8 pad[16]; s16 range; };
Tgt1b1100* YS__OBJ__search_collision(Obj1b1100*, s32, s32) asm("YS__OBJ__search_collision");
f32 YS__MATH__VectorAngle(V1b1100, V1b1100) asm("YS__MATH__VectorAngle");
Pair1b1100 YS__COLLISION__set(Obj1b1100*, Tgt1b1100*) asm("YS__COLLISION__set");
f32 fabsf(f32) asm("fabsf");

bool t1b1100(Obj1b1100*, V1b1100*) asm("_Z19YS__OBJ__can_look_2jjjj");
}

// 1b1100
namespace src10 {
// Returns true if `target` is within the object's look range (angle limit
// from its facing and collision range).
bool t1b1100(Obj1b1100* o, V1b1100* target)
{
    V1b1100 d;
    Tgt1b1100* t = YS__OBJ__search_collision(o, 20, -1);
    if (!t) {
        d = *target - o->pos;
        V1b1100 v;
        v.x = d.x; v.z = d.z; v.w = v.y = 0.0f;
        v.normalize();
        return fabsf(YS__MATH__VectorAngle(v, o->dir)) < 0.26179937f;
    } else {
        Pair1b1100 p = YS__COLLISION__set(o, t);
        d = *target - p.b;
        d.normalize();
        V1b1100 v;
        v.x = d.x; v.z = d.z; v.w = v.y = 0.0f;
        v.normalize();
        return fabsf(YS__MATH__VectorAngle(v, o->dir)) <= t->range * 0.017453292f;
    }
}
}

// ==== from src/anon/batch_w12.cpp
namespace src11 {
void ys_obj_get_aim_pos(void*) asm("ys_obj_get_aim_pos");
void YS__OBJ__can_look_2(u32, void*) asm("YS__OBJ__can_look_2");

void YS__OBJ__can_look(u32, u32, u32, u32) asm("_Z17YS__OBJ__can_lookjjjj");
}

// 1b1328
namespace src11 {
// Checks whether an object can look at another object's aim point.
void YS__OBJ__can_look(u32 a, u32 b, u32 c, u32 d) {
    u8 buf[16];
    ys_obj_get_aim_pos(buf);
    YS__OBJ__can_look_2(a, buf);
}
}

// ==== from src/anon/batch_w46.cpp
namespace src12 {
u8* YS__OBJ__Each(u8*) asm("YS__OBJ__Each");

}

// 1b1360
namespace src12 {
// Changes every look-at aiming at one object to aim at another.
void YS__LOOKAT__Replace(s32 from, s32 to) asm("YS__LOOKAT__Replace");
void YS__LOOKAT__Replace(s32 from, s32 to) {
    u8* o = 0;
    while ((o = YS__OBJ__Each(o))) {
        if (((YsLookAt*)YS_PARTY(o)->lookat)->mode == 2 && (s32)((YsLookAt*)YS_PARTY(o)->lookat)->target_30 == from) ((YsLookAt*)YS_PARTY(o)->lookat)->target_30 = to;
    }
}
}


// 1b13d0: the destructor of YS__LOOKAT__make_to_face's static result (empty), registered with atexit there.
namespace lookat {
void func_001b13d0(void) asm("func_001b13d0");
void func_001b13d0(void) {}
}
