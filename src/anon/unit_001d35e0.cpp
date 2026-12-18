/*
 * System overview: Background-hit queries (line test, surface normal and attribute) and the
 *   attractor fields (ATTRACT) that pull objects, kept in a file-wide list. VU0 macro code and
 *   128-bit lq/sq copies are inline asm, as in the original.
 * Classes: ATTRACT (4), YS::BGHIT (3), YS::VACUUM (2).
 * Functions: YS::BGHIT::check_line, YS::BGHIT::get_kind, YS::VACUUM::add_movement,
 *   YS::VACUUM::sum_movement, ATTRACT_delete_all, vacuum_area_init_nop, YS::BGHIT::get_normal,
 *   LIST<ATTRACT>__Remove, ATTRACT::ATTRACT, ATTRACT::~ATTRACT.
 * Uses: YS::OBJ, dk::Octree, YS::MATH, dk::OctCollFile, dk_vsync_func_frame_time.
 * Struct layouts: src/anon/unit_001d35e0.hpp.
 */
#include "unit_001d35e0.hpp"

// 0x1d35e0-0x1d3c08: background-hit queries (line test, surface normal and attribute) and the
// attractor fields (ATTRACT) that pull objects, kept in a file-wide list. VU0 macro code and
// 128-bit lq/sq copies are inline asm, as in the original.

typedef ATTRACT_VEC VEC;

struct LINE { VEC a, b; };
struct BGHIT { u8 pad[16]; s32 hit; s32 id; };  // hit: BGHIT_OBJ* or 0; id read as u16 by the getters

extern "C" {
s32 dk__Octree__intersectLine(LINE*, BGHIT*, u16*, s32*, u32);
s32 dk__Octree__intersectLineMap_2(LINE*, BGHIT*, u16*, u32);
void func_00143e50(void*, u32, u32);
void dk__OctCollFile__getNormal(void*, u32, u32);
u32* func_00142398(u32, u32);
u32 func_00143f28(u32, u32);
s32 YS__OBJ__is_heavy(u8*);
s32 func_0016a040(u8*);
VEC* YS__OBJ__get_pos(u8*);
f32 YS__OBJ__get_weight(u8*);
void YS__MATH__VectorRotY(f32, VEC*, VEC*);
void* func_001050d8(u32);
void func_00105110(void*);
extern f32 dk_vsync_func_frame_time;
}

static LIST<ATTRACT> D_01d5ba20;

extern "C" {

// Line test from a to b (w forced to 1); fills o->hit / o->id. Returns whether something was hit.
s32 YS__BGHIT__check_line(BGHIT* o, const VEC& a, const VEC& b, u32 flags) {
    LINE l; u16 id; VEC* pb = &l.b;
    l.a = a; *pb = b; l.a.w = 1.0f; pb->w = 1.0f;
    o->id = -1;
    s32 r;
    if (flags & 0x10000) {
        r = dk__Octree__intersectLine(&l, o, &id, &o->hit, flags & 0xffff);
    } else {
        o->hit = 0;
        r = dk__Octree__intersectLineMap_2(&l, o, &id, flags);
    }
    if (r) o->id = id;
    return o->id != -1;
}

}

// Returns the surface normal of a background hit (map polygon or collision object
// polygon).
void* BGHIT_get_normal(void* a0, BGHIT* bghit) asm("_ZN2YS5BGHIT10get_normalEv");
void* BGHIT_get_normal(void* a0, BGHIT* bghit) {
    u32 bghitObj = bghit->hit;
    void* result = a0;
    if (bghitObj == 0) {
        u32 a5 = *(u16*)&bghit->id;
        func_00143e50(result, a5, 0);
        return result;
    }
    u32 a6 = *(u16*)&bghit->id;
    u32 a5 = ((BGHIT_OBJ*)bghitObj)->coll;
    dk__OctCollFile__getNormal(result, a5, a6);
    return result;
}

extern "C" u32 YS__BGHIT__get_kind(u8* a0) {
    u32 t7 = ((BGHIT*)a0)->hit;
    if (t7 != 0) {
        u32 a5 = *(u16*)&((BGHIT*)a0)->id;
        u32* v0 = func_00142398(((BGHIT_OBJ*)t7)->coll, a5);
        u32 v = *v0;
        return v & 0xF;
    }
    u32 a4 = *(u16*)&((BGHIT*)a0)->id;
    return func_00143f28(a4, 0);
}

inline void* ATTRACT::operator new(u32 n) { return func_001050d8(n); }
inline void ATTRACT::operator delete(void* p) { func_00105110(p); }

// Creates an attract point (pulls things like prizes toward it) and adds it to the list.
ATTRACT::ATTRACT(const VEC& p, f32 pw) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&pos), "r"(&p) : "$8", "memory");
    mask = 0; range = 0; power = pw; min = pw; max = pw; swirl = 0; center = 100.0f; falloff = 0.01f;
    D_01d5ba20.Append(this);
}

ATTRACT::~ATTRACT() {
    D_01d5ba20.Remove(this);
}

static inline void VSub(VEC* d, const VEC* a, const VEC* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VAdd(VEC* d, const VEC* a, const VEC* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VScale(VEC* d, const VEC* a, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "f"(k) : "$8", "memory");
}
static inline f32 VNormalize(VEC* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}

extern "C" {

// Adds this field's pull on object t to vel.
void YS__VACUUM__add_movement(ATTRACT* f, VEC* vel, u8* t) {
    if (YS__OBJ__is_heavy(t)) return;
    if (f->mask & (1 << func_0016a040(t))) return;
    VEC d, b, a;
    VSub(&d, &f->pos, YS__OBJ__get_pos(t));
    d.y = 0.0f;
    d.w = VNormalize(&d);
    if (f->range != 0.0f && f->range <= d.w) return;
    f32 s = f->power * (YS__OBJ__get_weight(t) / 100.0f);
    s = s < f->min ? f->min : (f->max < s ? f->max : s);
    f32 k = (d.w - f->center) * f->falloff;
    if (k < -1.0f) k = -1.0f;
    else if (1.0f < k) k = 1.0f;
    VScale(&a, &d, s);
    VScale(&b, &a, k);
    VAdd(vel, vel, &b);
    if (f->swirl == 0.0f) return;
    YS__MATH__VectorRotY(1.5707964f, &b, &d);
    d = b;
    VScale(&b, &d, f->swirl);
    VAdd(vel, vel, &b);
}

static inline ATTRACT* NextAttract(ATTRACT* n) { if (!n) return D_01d5ba20.head; return n->next; }

// The sum of every field's pull on object b, per frame.
VEC* YS__VACUUM__sum_movement(VEC* out, u8* b) {
    VEC acc;
    acc.w = acc.z = acc.y = acc.x = 0.0f;
    ATTRACT* n = 0;
    while ((n = NextAttract(n))) YS__VACUUM__add_movement(n, &acc, b);
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(out), "r"(&acc), "f"(dk_vsync_func_frame_time) : "$8", "memory");
    return out;
}

}

void vacuum_area_init_nop(void*) {}

void ATTRACT_delete_all(void) asm("_Z18ATTRACT_delete_allv");
void ATTRACT_delete_all(void) {
    ATTRACT* n = D_01d5ba20.head;
    while (n != 0) {
        ATTRACT* next = n->next;
        delete n;
        n = next;
    }
}
