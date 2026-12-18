/*
 * System overview: collision of moving map objects (dk::ObjOcc) and ledge finding.
 * What it does in the game: map objects such as moving platforms get their own octree collision
 *   from a pool of 64; they can be moved by matrix, have walls turned off, be tested against spheres
 *   (with a push direction) and cast down to find the floor below an object; getDanglePoint finds a
 *   ledge an object can hang from.
 * Main functions: dk::ObjOcc::init, exit, create, setup, destroy, setMatrix, disableWall,
 *   collisionSphere, collisionDown; dk::OctCollFile::getDanglePoint.
 * Globals: dk_obj_occ_list.
 * Connections: dk::OctCollFile (map collision, unit_00164578.cpp).
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"

// 001652c8 (ray/box triangle query; whole asm -> C 2026-11-19)
namespace n001652c8 {
struct V4n {
    f32 x, y, z, w;
    V4n() {}
    ~V4n() {}
    V4n(const V4n& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4n& operator=(const V4n& o) {
        if (this == &o) return *this;
        asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V4n operator-(const V4n& o) const {
        V4n r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct M4n {
    V4n r[4];
    V4n operator*(const V4n& v) const {
        V4n o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
};
// VU0: xyz length
static inline f32 len3(const V4n* v) {
    f32 l;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
        : "=f"(l) : "r"(v) : "$8", "memory");
    return l;
}
struct SegN { V4n a, b; };
struct AabbN { f32 v[6]; };
struct TriN { V4n a, b; };
struct ObjN { u8 p0[12]; u8* f12; u8 p16[44]; u16* f60; u8 p64[16]; M4n m80; M4n m144; };
void dk__Aabbox__mulMatrix(AabbN*, M4n*) asm("dk__Aabbox__mulMatrix");
void zero_6_halfwords(V4n*) asm("zero_6_halfwords");
u32 vtable_get12(ObjN*) asm("vtable_get12");
void aabbox_quantize(V4n*, AabbN*, u32) asm("aabbox_quantize");
void func_00141980(ObjN*, u8*) asm("func_00141980");
void func_00141c18(ObjN*, s32, s32, s32, s32) asm("func_00141c18");
void dk__OctCollFile__selectPolygon(ObjN*, s32, V4n*, u16*, s32) asm("dk__OctCollFile__selectPolygon");
void dk__OctCollFile__createPolygon(ObjN*, u8*, TriN*) asm("dk__OctCollFile__createPolygon");
s32 poly_closest_edge_point(ObjN*, TriN*, V4n*, V4n*, V4n*, V4n*) asm("poly_closest_edge_point");
f32 func_00164c70(ObjN*, const V4n&, const V4n&, const V4n&) asm("func_00164c70");

// Finds a ledge (dangle) point for an object: selects the collision polygons inside
// `box` around `pos`, takes the closest edge point and writes the two edge ends, the
// hang point, direction and polygon id. Returns nonzero if one was found.
s32 dk__OctCollFile__getDanglePoint(ObjN* o, V4n& pos, AabbN* box, V4n* outA, V4n* outB, V4n& outC, V4n& dir, u16* outId) asm("dk__OctCollFile__getDanglePoint");
s32 dk__OctCollFile__getDanglePoint(ObjN* o, V4n& pos, AabbN* box, V4n* outA, V4n* outB, V4n& outC, V4n& dir, u16* outId)
{
    AabbN s = *box;
    dk__Aabbox__mulMatrix(&s, &o->m144);
    V4n b;
    zero_6_halfwords(&b);
    aabbox_quantize(&b, &s, vtable_get12(o));
    u16 r = 0;
    u8 buf[2048];
    func_00141980(o, buf);
    func_00141c18(o, 1024, 1024, 0, 0);
    dk__OctCollFile__selectPolygon(o, 0, &b, &r, 15);
    if (r == 0) return 0;
    f32 best = 99999991988224.0f;
    s32 found = 0;
    TriN t;
    V4n q;
    V4n v[2];
    V4n p = pos;
    p = o->m144 * p;
    for (s32 i = 0; i < r; i++) {
        u16 id = o->f60[i];
        dk__OctCollFile__createPolygon(o, o->f12 + id * 16, &t);
        if (poly_closest_edge_point(o, &t, &p, &q, &v[0], &v[1])) {
            SegN s2;
            s2.a = p;
            s2.b = q;
            SegN ray;
            ray.a = s2.a;
            ray.b = s2.b - s2.a;
            ray.b.w = 1.0f;
            ray.a.w = 1.0f;
            f32 d = len3(&ray.b);
            d += func_00164c70(o, pos, dir, q);
            if (d <= best) {
                best = d;
                *outA = q;
                *outB = v[0];
                outC = v[1];
                *outId = id;
                found = 1;
            }
        }
    }
    if (found == 1) {
        *outA = o->m80 * *outA;
        *outB = o->m80 * *outB;
        outC = o->m80 * outC;
    }
    return found;
}
} // n001652c8

// 001656b8 (gap: __tcf_0 of the local static in 0x164d60, empty)
namespace n001656b8 {
void func_001656b8(void) asm("func_001656b8");
void func_001656b8(void) {}
} // n001656b8

// 001656c0 (from src/anon/tiny_more2.cpp)
namespace n001656c0 {
void clear_3words(u32 a0,u32 a1,u32 a2,u32 a3) asm("clear_3words");
void clear_3words(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; *(u32*)((u32)a0 + (0)) = 0; *(u32*)((u32)a0 + (4)) = 0; *(u32*)((u32)a0 + (8)) = 0; }
} // n001656c0

// 001656d0 (from src/anon/batch_w58.cpp)
namespace n001656d0 {
struct Nd12 { u32 f0; void* f4; u32 f8; Nd12* next; };
struct L12 { Nd12* head; Nd12* tail; };
extern L12 dk_obj_occ_list asm("dk_obj_occ_list");
extern union { u32 v; u8 c; } dk_obj_occ_allocator asm("dk_obj_occ_allocator");
void clear_3words(Nd12*) asm("clear_3words");
void* func_001063c0(u32, u32) asm("func_001063c0");
void dk__OctCollFile__setup(void*, u32, s32) asm("dk__OctCollFile__setup");
// Object occlusion setup: creates an octree collision file for the node and adds it to
// the list.
void dk__ObjOcc__setup(Nd12* n, u32 a1, u32 a2) asm("dk__ObjOcc__setup");
void dk__ObjOcc__setup(Nd12* n, u32 a1, u32 a2) {
    clear_3words(n);
    n->f0 = a2;
    void* o = func_001063c0(224, dk_obj_occ_allocator.v);
    dk__OctCollFile__setup(o, a1, -1);
    n->f4 = o;

    if (!dk_obj_occ_list.tail) { dk_obj_occ_list.tail = n; dk_obj_occ_list.head = n; n->next = 0; }
    else { dk_obj_occ_list.tail->next = n; n->next = 0; dk_obj_occ_list.tail = n; }
}
} // n001656d0

// 00165768 (from src/anon/batch_w80.cpp)
namespace n00165768 {
struct U0_Link { u32 f0; void* buf; u32 f8; U0_Link* next; };
struct U0_LinkList { U0_Link* head; U0_Link* tail; };
struct U0_LinkPool { U0_Link e[64]; s32 freeIdx[64]; s32 nfree; };
extern U0_LinkList dk_obj_occ_list asm("dk_obj_occ_list");
extern U0_LinkPool* dk_objocc_pool asm("dk_objocc_pool");
void func_00106420(void*) asm("func_00106420");
// Destroys an object collision (ObjOcc) entry: unlinks it from the list, frees its
// buffer and returns its index to the pool's free list.
void dk__ObjOcc__destroy(U0_Link* n) asm("dk__ObjOcc__destroy");
void dk__ObjOcc__destroy(U0_Link* n) {
    U0_Link* prev;
    U0_LinkPool* pool;
    s32 k;
    if (n == dk_obj_occ_list.head) {
        dk_obj_occ_list.head = n->next;
        prev = 0;
    } else {
        for (prev = dk_obj_occ_list.head; prev->next != n; prev = prev->next) ;
        prev->next = n->next;
    }
    if (n == dk_obj_occ_list.tail) dk_obj_occ_list.tail = prev;
    n->next = 0;
    if (n->buf) func_00106420(n->buf);
    n->buf = 0;

    pool = dk_objocc_pool;
    pool->freeIdx[pool->nfree++] = n - pool->e;
}
} // n00165768

// 00165830 (from src/anon/batch_w16.cpp)
namespace n00165830 {
struct ObjOccV { u32 f_0; u32 f_4; };
void dk__OctCollFile__setMatrix(u32, void*) asm("dk__OctCollFile__setMatrix");
// Sets the matrix of an occlusion object.
void dk__ObjOcc__setMatrix(u8* p, void* m) asm("dk__ObjOcc__setMatrix");
void dk__ObjOcc__setMatrix(u8* p, void* m) {
    u32 tmp[16] __attribute__((aligned(16)));
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                 "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                 : : "r"(tmp), "r"(m) : "$8", "$9", "$10", "$11", "memory");
    dk__OctCollFile__setMatrix(((ObjOccV*)p)->f_4, tmp);
}
} // n00165830

// 00165870 (from src/anon/tiny.cpp)
namespace n00165870 {
void dk__ObjOcc__disableWall(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__ObjOcc__disableWall");
void dk__ObjOcc__disableWall(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 t = *(u32*)((u32)a0 + (8));
    t |= 0x0001u;
    *(u32*)((u32)a0 + (8)) = t;
}
} // n00165870

// 00165880 (gap: clears the bit that 0x165870 sets)
namespace n00165880 {
void func_00165880(u32 a0) asm("func_00165880");
void func_00165880(u32 a0) {
    u32 t = *(u32*)((u32)a0 + (8));
    t &= ~0x0001u;
    *(u32*)((u32)a0 + (8)) = t;
}
} // n00165880

// 00165898 (from src/anon/batch_w1798_nsa.cpp)
namespace n00165898 {
struct Node_165898 { s32 a, b; u8 c[8]; };
struct Pool_165898 { Node_165898 n[64]; s32 idx[64]; s32 cnt; };
struct Pair_165898 { s32 a, b; };
void* tz_alloc_165898(u32, u32) asm("_ZN2Tz13LoadDataAllocEjj");
void lst_165898(void*) asm("_Z13zero_one_wordPv");
extern Pair_165898 dk_obj_occ_list asm("dk_obj_occ_list");
extern s32 dk_obj_occ_allocator asm("dk_obj_occ_allocator");
extern Pool_165898* dk_objocc_pool asm("dk_objocc_pool");
// Sets up the occlusion object pool: allocates 64 nodes, clears them and fills the free
// index list.
void dk__ObjOcc__init(u32 arg) asm("dk__ObjOcc__init");
void dk__ObjOcc__init(u32 arg) {
    dk_obj_occ_list.b = 0;
    dk_obj_occ_allocator = arg;
    dk_obj_occ_list.a = 0;
    Pool_165898* p = (Pool_165898*)tz_alloc_165898(sizeof(Pool_165898), arg);
    Node_165898* n = p->n;
    for (s32 i = 63; i != -1; i--) {
        n->a = 0; n->b = 0;
        lst_165898(n->c);
        lst_165898(n->c);
        n++;
    }
    for (s32 i = 0; i < 64; i++) p->idx[i] = i;
    p->cnt = 64;
    dk_objocc_pool = p;
}
} // n00165898

// 00165968 (from src/anon/batch_w1746.cpp)
namespace n00165968 {
struct W1746Elem { u32 w[4]; ~W1746Elem() {} } __attribute__((aligned(16)));
struct W1746ElemArray { W1746Elem e[64]; };
extern W1746ElemArray* dk_objocc_pool asm("dk_objocc_pool");
void LoadDataFree(...) asm("_ZdlPv");
// Frees the occlusion object data.
void dk__ObjOcc__exit(void) asm("dk__ObjOcc__exit");
void dk__ObjOcc__exit(void) {
    W1746ElemArray* p = dk_objocc_pool;
    if (p) {
        p->~W1746ElemArray();
        LoadDataFree(p);
        dk_objocc_pool = 0;
    }
}
} // n00165968

// 001659b8 (from src/anon/batch_w65.cpp)
namespace n001659b8 {
struct Pool16 { u8 e[64][16]; s32 idx[64]; s32 n; };
extern u8* dk_objocc_pool asm("dk_objocc_pool");
void dk__ObjOcc__setup(void*, u32, u32) asm("dk__ObjOcc__setup");
// Takes an occlusion object from the pool and sets it up.
void* dk__ObjOcc__create(u32 a, u32 b) asm("dk__ObjOcc__create");
void* dk__ObjOcc__create(u32 a, u32 b) {
    Pool16* s = (Pool16*)dk_objocc_pool;
    void* r = s->e[s->idx[--s->n]];
    dk__ObjOcc__setup(r, a, b);
    return r;
}
} // n001659b8

// 00165a10 (from src/anon/batch_w81.cpp)
namespace n00165a10 {
struct Vn81 {
    f32 x, y, z, w;
    Vn81& operator=(const Vn81& o) {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vn81 vsub81n(const Vn81& a, const Vn81& b) {
    Vn81 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct Ent165 { u32 id; u32 obj; u32 flags; };
struct Me165 { Vn81 pos; Vn81 dir; u8 pad[16]; Vn81 tgt; u8 pad2[60]; u32 id; };
Ent165* dk__ObjOcc__each(Ent165*) asm("dk__ObjOcc__each");
s32 dk__OctCollFile__isSmallMatrix(u32) asm("dk__OctCollFile__isSmallMatrix");
s32 dk__OctCollFile__collisionSphere_2(u32, Me165*) asm("dk__OctCollFile__collisionSphere_2");
// Tests a sphere against every other active collision object; on a hit returns 1 and
// sets the push direction from the hit point to the sphere center.
s32 dk__ObjOcc__collisionSphere(Me165* m) asm("dk__ObjOcc__collisionSphere");
s32 dk__ObjOcc__collisionSphere(Me165* m) {
    Ent165* e = 0;
    s32 found = 0;
    while ((e = dk__ObjOcc__each(e)) != 0) {
        if (e->id == m->id) continue;
        u32 f = e->flags & 1;
        if (f) continue;
        if (dk__OctCollFile__isSmallMatrix(e->obj)) continue;
        if (!dk__OctCollFile__collisionSphere_2(e->obj, m)) continue;
        found = 1;
        m->dir = vsub81n(m->tgt, m->pos);
    }
    return found;
}
} // n00165a10

// 00165ad8 (from src/anon/batch_w2414_nsa.cpp)
namespace n00165ad8 {
struct V165ad8 {
    f32 x, y, z, w;
    V165ad8& operator=(const V165ad8& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Ent165ad8 { s32 id; void* body; };
struct Hit165ad8 {
    V165ad8 v0, v1, v2, v3, v4, v5;
    u16 s0, s1, s2, s3;
    f32 dist;
    f32 f108;
    struct { u32 b0 : 1; u32 b1 : 2; u32 b3 : 4; u32 rest : 25; } a;
    struct { u32 c0 : 1; u32 c1 : 1; u32 c2 : 1; u32 rest : 29; } fl;
    Ent165ad8* ent;
    s32 owner;
    f32 f128;
};
void obj_reset_state_vectors(Hit165ad8*) asm("obj_reset_state_vectors");
Ent165ad8* dk__ObjOcc__each(Ent165ad8*) asm("dk__ObjOcc__each");
s32 dk__OctCollFile__isSmallMatrix(void*) asm("dk__OctCollFile__isSmallMatrix");
s32 dk__OctCollFile__probeFloor(void*, Hit165ad8*) asm("dk__OctCollFile__probeFloor");
// Casts down from a collision body to find the floor below an object (object occlusion):
// writes the closest distance to `minDist`. Returns nonzero if a floor was found.
s32 dk__ObjOcc__collisionDown(Hit165ad8* h, f32* minDist) asm("dk__ObjOcc__collisionDown");
s32 dk__ObjOcc__collisionDown(Hit165ad8* h, f32* minDist)
{
    Ent165ad8* e = 0;
    s32 found = 0;
    f32 bestD = 10000000.0f;
    *minDist = bestD;
    Hit165ad8 best;
    obj_reset_state_vectors(&best);
    f32 saved = h->v3.y;
    u64 mask = (u64)1 << 32;
    while ((e = dk__ObjOcc__each(e)) != 0) {
        if (e->id == h->owner) continue;
        if (dk__OctCollFile__isSmallMatrix(e->body)) continue;
        if (!dk__OctCollFile__probeFloor(e->body, h)) continue;
        h->ent = e;
        if (!(*(u64*)&h->a & mask)) {
            if (h->v3.y < bestD) {
                bestD = h->v3.y;
                best = *h;
                found = 1;
            }
        } else if (*minDist > h->dist) *minDist = h->dist;
        h->v3.y = saved;
    }
    if (found == 1) *h = best;
    return found;
}
} // n00165ad8

