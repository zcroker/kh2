/*
 * System overview: movement paths (splines objects follow).
 * What it does in the game: curved routes that objects follow, such as moving enemies, rides and
 * minigame objects: stepping along the route, curve position and direction, nearest point,
 * reversing, and slopes.
 * Main class: Ti::Path (path objects in a global list).
 * Key functions: Create/CreateActivePath, ctor/dtor/delete_all, check_data, hermite_pos/
 * calc_curve_pos/calc_curve_speed (spline evaluation), get_next_pos/get_next_movement/get_dir,
 * find_nearest_on_curve/search_near_point, reverse_way, reset_current/reset_active_path.
 * Globals: the path list (static_init at the end of the file).
 * Connections: path data comes from YS::UNIT_DATA_PATH (area unit data); moves YS::OBJ objects;
 * used by the Ti minigames (minigame_base.cpp) and by several other object units.
 */
// Ti::Path (0x2cb538-0x2ce958): path objects in a global list, their ctor pair, point access,
// spline evaluation, slope set-up and the static init of the list.
#include "../common/types.h"
#include "../anon/auto80_199_queue_decls.hpp"
#include "../anon/auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "../anon/tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "path.hpp"

// ---- 002cb538 gap: C2 copy of the 0x2cb5d8 ctor
// shared by the functions below (was copied into each namespace)
struct W1779Node;
struct W1779List;
struct W1779Node {
    u8 m0; u8 p1[3];
    s32 m4, m8, mc;
    u8 m10; u8 p11[3];
    f32 m14;
    s32 m18;
    f32 m1c, m20, m24;
    u8 p28[0x80 - 0x28];
    s32 m80;
    u8 m84, m85, m86, m87;
    s32 m88, m8c, m90;
    W1779Node* next;
};
struct W1779List { W1779Node* head; W1779Node* tail; };

namespace n002cb538 {
extern W1779List ti_path_list asm("ti_path_list");
// Path constructor: sets default speed and tension values, the given value `f`, clears
// the state and adds the path to the end of the global path list.
void func_002cb538(W1779Node* p, f32 f) asm("func_002cb538");
void func_002cb538(W1779Node* p, f32 f) {
    p->m0 = 0; p->m4 = 0; p->m8 = 0; p->mc = 0; p->m10 = 0;
    p->m14 = f; p->m18 = 0;
    p->m1c = -2.0f; p->m20 = 0.5f; p->m24 = 20.0f;
    p->m80 = 0; p->m84 = 1; p->m85 = 0; p->m87 = 0;
    p->m88 = 0; p->m8c = -1; p->m90 = 0;
    if (ti_path_list.tail == 0) {
        ti_path_list.tail = p;
        ti_path_list.head = p;
        p->next = 0;
    } else {
        ti_path_list.tail->next = p;
        p->next = 0;
        ti_path_list.tail = p;
    }
}
}  // namespace n002cb538

// ---- 002cb5d8 from src/anon/batch_w1779_nsa.cpp
namespace n002cb5d8 {
extern W1779List ti_path_list asm("ti_path_list");
// Path constructor: sets default speed and tension values, the given value `f`, clears
// the state and adds the path to the end of the global path list.
void Ti__Path__ctor(W1779Node* p, f32 f) asm("Ti__Path__ctor");
void Ti__Path__ctor(W1779Node* p, f32 f) {
    p->m0 = 0; p->m4 = 0; p->m8 = 0; p->mc = 0; p->m10 = 0;
    p->m14 = f; p->m18 = 0;
    p->m1c = -2.0f; p->m20 = 0.5f; p->m24 = 20.0f;
    p->m80 = 0; p->m84 = 1; p->m85 = 0; p->m87 = 0;
    p->m88 = 0; p->m8c = -1; p->m90 = 0;
    if (ti_path_list.tail == 0) {
        ti_path_list.tail = p;
        ti_path_list.head = p;
        p->next = 0;
    } else {
        ti_path_list.tail->next = p;
        p->next = 0;
        ti_path_list.tail = p;
    }
}
}  // namespace n002cb5d8

// ---- 002cb678 from src/anon/batch_w1551.cpp
namespace n002cb678 {
void func_00105110(void*) asm("func_00105110");
struct N2cb678 { u8 pad[0x80]; void* buf; u8 pad2[0x10]; N2cb678* next; };
struct L2cb678 { N2cb678* head; N2cb678* tail; };
extern L2cb678 ti_path_list asm("ti_path_list");
// Path destructor: frees its buffer and unlinks it from the global path list.
void Ti__Path__dtor(N2cb678* n) asm("Ti__Path__dtor");
void Ti__Path__dtor(N2cb678* n) {
    func_00105110(n->buf);
    N2cb678* prev;
    if (n == ti_path_list.head) {
        ti_path_list.head = n->next;
        prev = 0;
    } else {
        prev = ti_path_list.head;
        while (prev->next != n) prev = prev->next;
        prev->next = n->next;
    }
    if (n == ti_path_list.tail) ti_path_list.tail = prev;
    n->next = 0;
}
}  // namespace n002cb678

// ---- 002cb708 from src/anon/batch_w12.cpp
namespace n002cb708 {
void func_00105110(void*) asm("func_00105110");
u8 list_remove_by_ptr(void*, void*) asm("list_remove_by_ptr");
extern u8 ti_path_list asm("ti_path_list");
s32 Ti__Path__dtor_delete(u8* p) asm("Ti__Path__dtor_delete");
s32 Ti__Path__dtor_delete(u8* p) {
    func_00105110(((Ti::Path*)p)->points);
    return list_remove_by_ptr(&ti_path_list, p);
}
}  // namespace n002cb708

// ---- 002cb740 gap: empty function
namespace n002cb740 {
void func_002cb740(void) asm("func_002cb740");
void func_002cb740(void) {
}
}  // namespace n002cb740

// ---- 002cb748 from src/anon/auto80_199_queue.cpp
namespace n002cb748 {
// Deletes every path object in the global path list.
void Ti__Path__delete_all() asm("_Z20Ti__Path__delete_allv");
void Ti__Path__delete_all() {
    u32 path = ti_path_list;
    if (path == 0) {
        return;
    }

    while (1) {
        u32 next = (u32)((Ti::Path*)path)->next;
        if (path != 0) {
            Ti__Path__dtor_delete(path);
            func_00105110(path);
        }
        if (next == 0) {
            break;
        }
        path = next;
    }
}
}  // namespace n002cb748

// ---- 002cb7a0 from src/anon/tiny_auto80_queue.cpp
namespace n002cb7a0 {
// Sets the direction to walk a path unless the direction is locked.
void func_002cb7a0(Ti::Path* path, u32 way) asm("_Z13func_002cb7a0jj");
void func_002cb7a0(Ti::Path* path, u32 way) {
    if (path->way_locked == 0) {
        u8 way_u8 = (u8)way;
        if (path->way != way_u8) {
            path->way = way_u8;
        }
    }
}
}  // namespace n002cb7a0

// ---- 002cb7c0 gap: setter of the word at +140 (third argument)
namespace n002cb7c0 {
void func_002cb7c0(u8* p, u32, s32 v) asm("func_002cb7c0");
void func_002cb7c0(u8* p, u32, s32 v) {
    ((Ti::Path*)p)->field_8c = v;
}
}  // namespace n002cb7c0

// ---- 002cb7c8 from src/anon/batch_w13.cpp
namespace n002cb7c8 {
struct Q128 { u32 w[4]; };
Q128* Ti__Path__calc_curve_pos(void*, void*) asm("Ti__Path__calc_curve_pos");
// Copies the curve position for a point into a vector.
Q128* copy_vec4_result(Q128* out, void* a, void* b) asm("copy_vec4_result");
Q128* copy_vec4_result(Q128* out, void* a, void* b) {                     
    Q128* s = Ti__Path__calc_curve_pos(a, b);                    
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(out), "r"(s) : "$8", "memory");
    return out;
}
}  // namespace n002cb7c8

// ---- 002cb800 from src/anon/tiny_auto80_queue.cpp
namespace n002cb800 {
// Path: reverses the direction of travel unless it is locked.
u32 Ti__Path__reverse_way(Ti::Path* path) asm("_Z21Ti__Path__reverse_wayj");
u32 Ti__Path__reverse_way(Ti::Path* path) {
    if (path->way_locked != 0) {
        return path->way;
    }

    u8 way = (u8)(path->way ^ 1);
    path->way = way;
    return way;
}
}  // namespace n002cb800

// ---- 002cb828 from src/anon/batch_w38.cpp
namespace n002cb828 {
struct Q128 { u32 w[4]; } __attribute__((aligned(16)));
static inline void qcopy(void* d, const void* s) {
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct Ent2cb828 { Q128 v; u8 pad[16]; };
struct Ring2cb828 { u32 f0; s32 head; s32 cnt; s32 cap; u8 pad[112]; Ent2cb828* buf; };
// Path: adds a point to the speed ring buffer, dropping the oldest when full.
Ent2cb828* Ti__Path__calc_curve_speed(Ring2cb828* r, Q128* src) asm("Ti__Path__calc_curve_speed");
Ent2cb828* Ti__Path__calc_curve_speed(Ring2cb828* r, Q128* src) {                       
    s32 cnt = r->cnt;
    s32 head = r->head;
    s32 idx = (head + cnt) % r->cap;
    if (cnt < r->cap) r->cnt = cnt + 1;
    else r->head = head + 1;
    qcopy(&r->buf[idx].v, src);
    return &r->buf[idx];
}
}  // namespace n002cb828

// ---- 002cb890 from src/anon/tiny_auto80_queue.cpp
namespace n002cb890 {
// Returns the curve point for an index (wrapped around the point buffer).
u32 Ti__Path__calc_curve_pos(Ti::Path* path, s32 index) asm("_Z24Ti__Path__calc_curve_posji");
u32 Ti__Path__calc_curve_pos(Ti::Path* path, s32 index) {
    s32 capacity = path->capacity;
    s32 slot = index % capacity;
    return (u32)path->points + ((u32)slot << 5);
}
}  // namespace n002cb890

// ---- 002cb8b8 from src/anon/tiny_auto80_queue.cpp
namespace n002cb8b8 {
// Returns the address of the first point in a path's ring buffer of points.
u32 func_002cb8b8(Ti::Path* path) asm("_Z13func_002cb8b8j");
u32 func_002cb8b8(Ti::Path* path) {
    s32 d = path->capacity;
    s32 n = path->head;
    s32 slot = n % d;
    return (u32)path->points + ((u32)slot << 5);
}
}  // namespace n002cb8b8

// ---- 002cb8e0 from src/anon/tiny_auto80_queue.cpp
namespace n002cb8e0 {
// Returns the address of the last point in a path's ring buffer of points.
u32 func_002cb8e0(Ti::Path* path) asm("_Z13func_002cb8e0j");
u32 func_002cb8e0(Ti::Path* path) {
    s32 extra = path->count;
    s32 n = path->head;
    s32 d = path->capacity;
    s32 slot = (n + extra - 1) % d;
    return (u32)path->points + ((u32)slot << 5);
}
}  // namespace n002cb8e0

// ---- 002cb918 from src/anon/misc_2.cpp
namespace n002cb918 {
s32 Ti__Path__get_head(void* self) asm("_Z18Ti__Path__get_headPv");
s32 Ti__Path__get_head(void* self) { return ((Ti::Path*)self)->head; }
}  // namespace n002cb918

// ---- 002cb920 from src/anon/tiny_more.cpp
namespace n002cb920 {
u32 get_sum_fields_minus1(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z21get_sum_fields_minus1jjjj");
u32 get_sum_fields_minus1(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 v = *(u32*)((u32)a0 + (4)) + *(u32*)((u32)a0 + (8)); return (u32)((s32)v + (-1)); }
}  // namespace n002cb920

// ---- 002cb938 from src/anon/batch_w1825_nsa.cpp
namespace n002cb938 {
struct W1825QV {
    f32 x, y, z, w;
    W1825QV operator*(f32 s) const {
        W1825QV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "f"(s) : "$8", "memory");
        return r;
    }
    W1825QV operator+(const W1825QV& b) const {
        W1825QV r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
            : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W1825Hermite { u8 pad[48]; W1825QV p0; W1825QV m0; W1825QV p1; W1825QV m1; };
static inline W1825QV w1825_hermite(const W1825QV& p0, const W1825QV& m0, const W1825QV& p1, const W1825QV& m1, f32 s)
{
    f32 s2 = s * s;
    f32 s3 = s2 * s;
    f32 h00 = 2.0f * s3 - 3.0f * s2 + 1.0f;
    f32 h01 = -2.0f * s3 + 3.0f * s2;
    f32 h10 = s3 - 2.0f * s2 + s;
    f32 h11 = s3 - s2;
    return p0 * h00 + p1 * h01 + m0 * h10 + m1 * h11;
}
// Returns the point on a Hermite curve segment at time t.
W1825QV Ti__Path__hermite_pos(f32 t, W1825Hermite* c) asm("Ti__Path__hermite_pos");
W1825QV Ti__Path__hermite_pos(f32 t, W1825Hermite* c)
{
    W1825QV r = w1825_hermite(c->p0, c->m0, c->p1, c->m1, t - c->m0.w);
    r.w = 1.0f;
    return r;
}
}  // namespace n002cb938

// ---- 002cba50 from src/anon/batch_w2028.cpp
namespace n002cba50 {
struct S5 { u8 pad[36]; f32 f; };
void Ti__Path__get_dir(void*, S5*, void*, void*, f32, f32) asm("Ti__Path__get_dir");
void* Ti__Path__get_dir_default(void* a0, S5* a1, void* a2, void* a3) asm("Ti__Path__get_dir_default");
void* Ti__Path__get_dir_default(void* a0, S5* a1, void* a2, void* a3) {
    Ti__Path__get_dir(a0, a1, a2, a3, a1->f, 1.0f);
    return a0;
}
}  // namespace n002cba50

// ---- 002cba88 from src/anon/batch_w2023_nsa.cpp
namespace n002cba88 {
struct W2023Q {
    f32 x, y, z, w;
    W2023Q() {}
    W2023Q(const W2023Q& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W2023Q& operator=(const W2023Q& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    W2023Q operator-(const W2023Q& b) const
    {
        W2023Q r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W2023Q operator+(const W2023Q& b) const
    {
        W2023Q r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    W2023Q operator*(f32 k) const
    {
        W2023Q r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    f32 normalize()
    {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                     : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
s32 Ti__Path__get_next_pos(void* a, W2023Q* out, W2023Q* p, f32 t) asm("Ti__Path__get_next_pos");
// Returns the normalised direction along the path from `from`, using the point
// a short distance ahead (step `t`, scale `k`).
W2023Q Ti__Path__get_dir(void* a, const W2023Q& from, const W2023Q& other, f32 t, f32 k) asm("Ti__Path__get_dir");
W2023Q Ti__Path__get_dir(void* a, const W2023Q& from, const W2023Q& other, f32 t, f32 k)
{
    W2023Q o;
    W2023Q p = from;
    if (t > 50.0f) t = 50.0f;
    if (!Ti__Path__get_next_pos(a, &o, &p, t)) {
        W2023Q r = other;
        r.w = 0.0f;
        return r;
    }
    W2023Q d1 = o - from;
    W2023Q d2 = o - p;
    f32 l1 = d1.normalize();
    d2.normalize();
    if (t * 10.0f < l1) {
        d1.w = 1.0f;
        return d1;
    }
    W2023Q m = d1 * (1.0f - k) + d2 * k;
    m.normalize();
    m.w = 1.0f;
    return m;
}
}  // namespace n002cba88

// ---- 002cbca0 from src/anon/batch_w50.cpp
namespace n002cbca0 {
f32* Ti__Path__get_dir(f32*, u8*, f32, f32) asm("Ti__Path__get_dir");
// Returns the next movement along a path with its speed.
f32* Ti__Path__get_next_movement(f32* out, Ti::Path* p) asm("Ti__Path__get_next_movement");
f32* Ti__Path__get_next_movement(f32* out, Ti::Path* p) {
    Ti__Path__get_dir(out, (u8*)p, p->tension, 1.0f);
    out[3] = p->speed;
    return out;
}
}  // namespace n002cbca0

// ---- 002cbcf0 from src/anon/tiny_wrappers_more.cpp
namespace n002cbcf0 {
u32 Ti__Path__forward_pointer(u32, u32, u32, u32) asm("_Z25Ti__Path__forward_pointerjjjj");
u32 Ti__Path__forward_pointer_1c(u32 path, u32 a1, u32 a2, u32 a3) asm("_Z28Ti__Path__forward_pointer_1cjjjj");
u32 Ti__Path__forward_pointer_1c(u32 path, u32 a1, u32 a2, u32 a3) {
    return Ti__Path__forward_pointer(path, (u32)&((Ti::Path*)path)->field_1c, a2, a3);
}
}  // namespace n002cbcf0

// ---- 002cbd08 from src/anon/tiny_wrappers_more.cpp
namespace n002cbd08 {
u32 Ti__Path__forward_pointer(u32, u32, u32, u32) asm("_Z25Ti__Path__forward_pointerjjjj");
u32 func_002cbd08(u32 path, u32 a1, u32 a2, u32 a3) asm("_Z13func_002cbd08jjjj");
u32 func_002cbd08(u32 path, u32 a1, u32 a2, u32 a3) {
    return Ti__Path__forward_pointer(path, (u32)&((Ti::Path*)path)->curve_pos, a2, a3);
}
}  // namespace n002cbd08

// ---- 002cbd20 from src/anon/batch_w284.cpp
namespace n002cbd20 {
struct QV284 {
    f32 v[4];
    QV284() {}
    QV284& operator=(const QV284& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
} __attribute__((aligned(16)));
static inline void vsub284(QV284* d, const QV284* a, const QV284* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 vlen284(const QV284* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
void split_float_call(QV284*, u8*, f32) asm("split_float_call");
f32 fabsf(f32) asm("fabsf");
s32 get_sum_fields_minus1(u8*) asm("get_sum_fields_minus1");
// Moves the path parameter `t` forward in small steps (wrapping at the end of the path) until the
// curve length walked reaches `dist`, keeping the closer of the last two steps. Always returns 1.
s32 Ti__Path__forward_pointer(u8*, f32*, f32) asm("_Z25Ti__Path__forward_pointerjjjj");
s32 Ti__Path__forward_pointer(u8* obj, f32* t, f32 dist) {
    QV284 a;
    f32 acc = 0.0f;
    f32 t0 = *t;
    s32 i = 0;
    split_float_call(&a, obj, t0);                     
    while (acc < dist) {
        QV284 b, d;
        split_float_call(&b, obj, *t);                     
        vsub284(&d, &b, &a);
        f32 prev = acc;
        acc += vlen284(&d);
        if (dist <= acc) {
            if (fabsf(prev - dist) < fabsf(acc - dist)) *t = t0;
            break;
        }
        a = b;
        t0 = *t;
        *t = t0 + 5e-05f;
        if ((f32)(get_sum_fields_minus1(obj) + 1) <= *t) *t = *t - (f32)(get_sum_fields_minus1(obj) + 1);                          
        i++;
        if (i >= 1024) break;
    }
    return 1;
}
}  // namespace n002cbd20

// ---- 002cbec0 from src/anon/tiny_wrappers_more.cpp
namespace n002cbec0 {
u32 Ti__Path__calc_current_condition(u32, u32, u32, u32) asm("_Z32Ti__Path__calc_current_conditionjjjj");
u32 func_002cbec0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002cbec0jjjj");
u32 func_002cbec0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__Path__calc_current_condition(a0, a1, a2, a3);
}
}  // namespace n002cbec0

// ---- 002cbed8 from src/anon/tiny_auto80_queue.cpp
namespace n002cbed8 {
void split_float_call(f32) asm("_Z16split_float_callf");
u32 func_002cbed8(...) asm("_Z13func_002cbed8jj");
u32 func_002cbed8(u32 out, u32 path) asm("_Z13func_002cbed8jj");
u32 func_002cbed8(u32 out, u32 path) {
    split_float_call(((Ti::Path*)path)->curve_pos);                     
    return out;
}
}  // namespace n002cbed8

// ---- 002cbf08 from src/anon/batch_w1517.cpp
namespace n002cbf08 {
struct QW_w1517 { f32 v[4]; } __attribute__((aligned(16)));
static inline f32 Normalize_w1517(QW_w1517* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
void Ti__Path__calc_curve_pos_at(QW_w1517*, f32) asm("Ti__Path__calc_curve_pos_at");
// Returns the direction the path is going at its current point.
QW_w1517* Ti__Path__get_current_dir(QW_w1517* out, u32 path) asm("Ti__Path__get_current_dir");
QW_w1517* Ti__Path__get_current_dir(QW_w1517* out, u32 path) {
    Ti__Path__calc_curve_pos_at(out, ((Ti::Path*)path)->curve_pos);
    Normalize_w1517(out);
    return out;
}
}  // namespace n002cbf08

// ---- 002cbf70 from src/anon/batch_w3731_nsa.cpp (const parameters replace the $6 pin and empty asm)
namespace n002cbf70 {
struct V2cbf70 {
    f32 x, y, z, w;
    V2cbf70() {}
    V2cbf70(const V2cbf70& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V2cbf70& operator=(const V2cbf70& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V2cbf70 operator-(const V2cbf70& b) const
    {
        V2cbf70 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                     : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    f32 length() const
    {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder"
                     : "=f"(r) : "r"(this) : "$8");
        return r;
    }
} __attribute__((aligned(16)));
struct Path2cbf70 {
    u8 pad0[4];
    s32 first;
    s32 n;
    u8 pad12[4];
    u8 loop;
    u8 pad17[7];
    f32 t0;
    f32 t;
    u8 pad32[8];
    f32 segLen;
    u8 pad44[4];
    V2cbf70 a0, a1, b0, b1, last;
    u8 pad128[4];
    u8 fwd, stop, fixed, mode;
    u8 pad136[4];
    s32 mark;
};
s32 Ti__Path__get_head(Path2cbf70*) asm("Ti__Path__get_head");
s32 get_sum_fields_minus1(Path2cbf70*) asm("get_sum_fields_minus1");
V2cbf70* Ti__Path__calc_curve_pos(Path2cbf70*, s32) asm("Ti__Path__calc_curve_pos");
V2cbf70 Ti__Path__hermite_pos(Path2cbf70*, f32) asm("Ti__Path__hermite_pos");
V2cbf70 split_float_call(Path2cbf70*, f32) asm("split_float_call");
f32 Ti__Path__calc_current_condition(Path2cbf70*, V2cbf70*) asm("Ti__Path__calc_current_condition");
void Ti__Path__reverse_way(Path2cbf70*, V2cbf70*) asm("Ti__Path__reverse_way");
void Ti__Path__reset_current(Path2cbf70*, V2cbf70*, f32) asm("Ti__Path__reset_current");
f32 fabsf(f32) asm("fabsf");
// Steps along the hermite path from `pos` until the curve point is more than `dist` away
// (horizontally), writes it to `out` and returns 1. Looping paths wrap and paths with the stop
// flag reverse direction; returns 0 when the path end is reached or the path has fewer than 2
// points.
s32 Ti__Path__get_next_pos(Path2cbf70* p, V2cbf70* out, V2cbf70* pos0, f32 dist) asm("Ti__Path__get_next_pos");
s32 Ti__Path__get_next_pos(Path2cbf70* const p, V2cbf70* const out, V2cbf70* const pos, const f32 dist)
{
    __typeof__(p->mode) m = p->mode;
    if (m) {
        if (p->n < 2) return 0;
        if ((f32)get_sum_fields_minus1(p) - 1.0f < p->t) return 0;
    } else {
        f32 t0 = p->t0;
        V2cbf70 a = split_float_call(p, t0);
        V2cbf70 b = *pos;
        Ti__Path__reset_current(p, pos, dist * 10.0f);
        V2cbf70 d1 = a - b;
        V2cbf70 d2 = *pos - b;
        f32 l1 = d1.length();
        f32 l2 = d2.length();
        if (fabsf(l2 - l1) < (l1 + l2) * 0.0001f) {
            p->t0 = t0;
            *pos = a;
        }
        p->t = p->t0;
        if (p->mark >= 0) {
            s32 it = (s32)p->t;
            if (!p->fixed) {
                if (it < p->mark) p->fwd = 1;
                else p->fwd = 0;
            }
        }
    }
    if (p->t < -1.0f) {
        Ti__Path__calc_current_condition(p, pos);
        p->t = p->t0;
    }
    if (p->mode) {
        s32 i = (s32)(p->t + 1.0f);
        if (i >= Ti__Path__get_head(p)) {
            V2cbf70* v = Ti__Path__calc_curve_pos(p, i);
            p->b0 = v[0];
            p->b1 = v[1];
            p->segLen = (p->b0 - p->a0).length();
        }
    }
    p->last = *pos;
    s32 pass = 0;
    s32 done;
    do {
        done = 1;
        for (s32 k = 0; k < 20; k++) {
            V2cbf70 e = Ti__Path__hermite_pos(p, p->t);
            {
                V2cbf70 d = e - *pos;
                d.y = 0.0f;
                if (dist < d.length()) {
                    *out = e;
                    return 1;
                }
            }
            f32 step = dist / p->segLen * 0.5f;
            s32 i;
            if (p->fwd) {
                p->t += step;
                if (!(p->a1.w + 1.0f <= p->t)) continue;
                i = (s32)(p->t + 1.0f);
                if (p->mode) {
                    if (i >= get_sum_fields_minus1(p)) {
                        p->t = p->b1.w;
                        p->a0 = p->b0;
                        p->a1 = p->b1;
                        return 0;
                    }
                    if (i < Ti__Path__get_head(p)) {
                        Ti__Path__calc_current_condition(p, pos);
                        done = 0;
                        p->t = p->t0;
                        break;
                    }
                } else if (get_sum_fields_minus1(p) < i) {
                    if (p->loop) {
                        i = i - get_sum_fields_minus1(p) - 1;
                        i += Ti__Path__get_head(p);
                    } else if (p->stop) {
                        Ti__Path__reverse_way(p, pos);
                        done = 0;
                        break;
                    } else {
                        return 0;
                    }
                }
                p->t = p->b1.w;
                p->a0 = p->b0;
                p->a1 = p->b1;
                V2cbf70* v = Ti__Path__calc_curve_pos(p, i);
                p->b0 = v[0];
                p->b1 = v[1];
                p->segLen = (p->b0 - p->a0).length();
            } else {
                p->t -= step;
                if (!(p->t <= p->a1.w)) continue;
                i = (s32)(p->a1.w + 0.5f) - 1;
                if (i < Ti__Path__get_head(p)) {
                    i -= Ti__Path__get_head(p);
                    i = i + get_sum_fields_minus1(p) + 1;
                }
                if (p->mode) {
                    if (p->t < (f32)Ti__Path__get_head(p)) return 0;
                } else if (p->t <= (f32)Ti__Path__get_head(p)) {
                    if (p->loop) {
                        p->t = (f32)(get_sum_fields_minus1(p) + 1);
                    } else if (p->stop) {
                        Ti__Path__reverse_way(p, pos);
                        done = 0;
                        break;
                    } else {
                        return 0;
                    }
                } else {
                    p->t = p->a1.w;
                }
                p->b0 = p->a0;
                p->b1 = p->a1;
                V2cbf70* v = Ti__Path__calc_curve_pos(p, i);
                p->a0 = v[0];
                p->a1 = v[1];
                p->segLen = (p->b0 - p->a0).length();
            }
        }
        pass++;
    } while (pass < 2 && !done);
    *out = *pos;
    return 1;
}
}  // namespace n002cbf70

// ---- 002cc620 from src/anon/batch_w286.cpp
namespace n002cc620 {
#define QCOPY_bfa0(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV_bfa0 {
    f32 x, y, z, w;
    QV_bfa0() {}
    QV_bfa0(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV_bfa0(const QV_bfa0& o) { QCOPY_bfa0(this, &o); }
    QV_bfa0& operator=(const QV_bfa0& o) { if (this != &o) QCOPY_bfa0(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline f32 normalize_bfa0(QV_bfa0* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline QV_bfa0 operator-(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV_bfa0 operator+(const QV_bfa0& a, const QV_bfa0& b) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV_bfa0 operator*(const QV_bfa0& a, f32 k) {
    QV_bfa0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline f32 dot_c620(const QV_bfa0& a, const QV_bfa0& b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a), "r"(&b) : "$8", "memory");
    return r;
}
struct Ob_c620 { u8 pad[0x84]; u8 x84; u8 x85; u8 x86; };
#define QCOPY_b0a8(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV_b0a8 {
    f32 x, y, z, w;
    QV_b0a8() {}
    QV_b0a8(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    QV_b0a8(const QV_b0a8& o) { QCOPY_b0a8(this, &o); }
} __attribute__((aligned(16)));
QV_bfa0* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void Ti__Path__search_near_point(Ob_c620*, s32*, f32*, QV_bfa0*) asm("Ti__Path__search_near_point");
QV_bfa0 Ti__Path__calc_curve_pos_2(Ob_c620*, s32, f32) asm("Ti__Path__calc_curve_pos_2");
// Decides which way along a path an object should move to get away from another object
// (stores the forward/backward choice).
void Ti__Path__reset_leave_way(Ob_c620* o, void* a, void* b) asm("Ti__Path__reset_leave_way");
void Ti__Path__reset_leave_way(Ob_c620* o, void* a, void* b) {
  if (o->x86) return;
  QV_bfa0 d = *YS__OBJ__get_pos(a) - *YS__OBJ__get_pos(b);                          

  if (normalize_bfa0(&d) < 0.01f) return;
  s32 i; f32 f;
  Ti__Path__search_near_point(o, &i, &f, YS__OBJ__get_pos(a));
  QV_bfa0 v = Ti__Path__calc_curve_pos_2(o, i, f);
  if (normalize_bfa0(&v) < 0.01f) return;
  QV_bfa0 w = v * -1.0f;
  f32 dv = dot_c620(d, v);
  f32 dw = dot_c620(d, w);
  o->x84 = dw <= dv;
}
}  // namespace n002cc620

// ---- 002cc7d0 from src/anon/batch_w3865_gnsa.cpp
namespace n002cc7d0 {
struct V2cc7d0 {
    f32 x, y, z, w;
    V2cc7d0() {}
    V2cc7d0& operator=(const V2cc7d0& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V2cc7d0 operator-(const V2cc7d0& b) const
    {
        V2cc7d0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2cc7d0 operator+(const V2cc7d0& b) const
    {
        V2cc7d0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V2cc7d0 operator*(f32 k) const
    {
        V2cc7d0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    V2cc7d0 operator/(f32 k) const
    {
        V2cc7d0 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.wxyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    V2cc7d0& operator*=(f32 k)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "f"(k) : "$8", "memory");
        return *this;
    }
    f32 Length() const
    {
        f32 l;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(l) : "r"(this) : "$8");
        return l;
    }
} __attribute__((aligned(16)));
struct Pt2cc7d0 { V2cc7d0 pos; V2cc7d0 tan; };
struct Path2cc7d0 { u8 pad0[8]; s32 count; u8 pad1[4]; u8 loop; u8 pad2[15]; f32 tension; u8 pad3[128 - 36]; Pt2cc7d0* pts; };
// Computes the tangent at every control point of a path from its neighbours
// (looping paths wrap around), scaled by the path tension; used by the hermite
// curve evaluation.
void ti_path_calc_tangents(Path2cc7d0* p) asm("ti_path_calc_tangents");
void ti_path_calc_tangents(Path2cc7d0* p)
{
    s32 i;
    if (p->count < 3) {
        p->pts[0].tan = p->pts[1].pos - p->pts[0].pos;
        p->pts[1].tan = p->pts[0].tan;
        p->loop = 0;
        return;
    }
    for (i = 0; i < p->count; i++) {
        if (!p->loop && i == 0) {
            Pt2cc7d0* q = p->pts;
            f32 l0, l1, s, u;
            V2cc7d0* c = &q[2].pos;
            V2cc7d0* a = &q[0].pos;
            V2cc7d0* b = &q[1].pos;
            V2cc7d0 m;
            V2cc7d0 d;
            d = *b - *a;
            l0 = d.Length();
            d = *c - *b;
            s = d.Length();
            s = l0 / (l0 + s);
            u = 1.0f - s;
            m = (*b - *a * u * u - *c * s * s) / ((s + s) * u);
            d = (m - *a) * 2.0f;
            V2cc7d0 v = *a * (u * -2.0f) + m * (2.0f - s * 4.0f) + *c * 2.0f * s;
            l1 = v.Length();
            d *= ((*c - *a) * p->tension).Length() / l1;
            p->pts[i].tan = d;
        } else if (!p->loop && i == p->count - 1) {
            Pt2cc7d0* q = &p->pts[i];
            f32 l0, l1, s, u;
            V2cc7d0* c = &q[0].pos;
            V2cc7d0* a = &q[-2].pos;
            V2cc7d0* b = &q[-1].pos;
            V2cc7d0 m;
            V2cc7d0 d;
            d = *b - *a;
            l0 = d.Length();
            d = *c - *b;
            s = d.Length();
            s = l0 / (l0 + s);
            u = 1.0f - s;
            m = (*b - *a * u * u - *c * s * s) / ((s + s) * u);
            d = (*c - m) * 2.0f;
            V2cc7d0 v = *a * (u * -2.0f) + m * (2.0f - s * 4.0f) + *c * 2.0f * s;
            l1 = v.Length();
            d *= ((*c - *a) * p->tension).Length() / l1;
            p->pts[i].tan = d;
        } else {
            s32 prev = i - 1;
            s32 next = i + 1;
            if (prev < 0) prev += p->count;
            if (next >= p->count) next -= p->count;
            p->pts[i].tan = (p->pts[next].pos - p->pts[prev].pos) * p->tension;
        }
        p->pts[i].tan.w = (f32)i;
    }
}
}  // namespace n002cc7d0

// ---- 002ccf80 gap: flag setters
namespace n002ccf80 {
void func_002ccf80(u8* p) asm("func_002ccf80");
void func_002ccf80(u8* p) {
    *p = 1;
}
void func_002ccf90(u8* p) asm("func_002ccf90");
void func_002ccf90(u8* p) {
    *p = 0;
}
}  // namespace n002ccf80

// ---- 002ccf98 from src/anon/auto80_199_queue.cpp
namespace n002ccf98 {
// Path update: when a path is active, adds the target's position if the target still
// exists; otherwise clears the active path.
void func_002ccf98(u32 path) asm("_Z13func_002ccf98j");
void func_002ccf98(u32 path) {
    u32 path_copy = path;

    if (((Ti::Path*)path)->active_path == 0) {
        return;
    }

    u32 target = ((Ti::Path*)path)->target;
    if (target != 0) {
        if (YS__OBJ__is_exist(target) != 0) {
            ti_path_add_obj_pos(path_copy, ((Ti::Path*)path_copy)->target);
            return;
        }
    }

    Ti__Path__clear_active_path(path_copy);
}
}  // namespace n002ccf98

// ---- 002cd008 from src/taito/path.cpp
namespace Ti {
// Returns 1 if the path uses the given path data.
u32 Path::check_data(const YS::UNIT_DATA_PATH* data) {
    u32 v = (u32)this->data;
    v ^= (u32)data;
    return (v < (u32)1);
}
}  // namespace Ti

// ---- 002cd018 from src/anon/batch_w290.cpp
namespace n002cd018 {
struct W290V {
    f32 x, y, z, w;
    W290V() {}
    W290V(const W290V& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W290V& operator=(const W290V& o) { if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); return *this; }
    f32 Length() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 Normalize() {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 LengthSq() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct W290M { W290V r[4]; };
static inline W290V operator*(const W290M& m, const W290V& v) {
    W290V r;
    asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&m), "r"(&v) : "memory");
    return r;
}
static inline W290V operator-(const W290V& a, const W290V& b) {
    W290V r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W290V operator+(const W290V& a, const W290V& b) {
    W290V r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
void* func_001050d8(u32) asm("func_001050d8");
void Ti__Path__ctor(void*, f32) asm("Ti__Path__ctor");
s32 func_0018ac80(void*, s32) asm("func_0018ac80");
void Ti__Path__calc_curve_speed(void*, f32*) asm("Ti__Path__calc_curve_speed");
void ti_path_calc_tangents(void*) asm("ti_path_calc_tangents");
void func_002ce870(void*, void*) asm("func_002ce870");
void Ti__Path__calc_current_condition(void*, void*) asm("Ti__Path__calc_current_condition");
struct W290Ent { f32 a; f32 b; f32 c; };
struct W290Dat { u16 h0; u16 n; u8 b4; u8 p5[3]; W290Ent e[1]; };
struct W290Cd {  u8 p0[12]; u32 n; u8 b16; u8 p17[15]; f32 f32_; u8 p36[92]; u32 buf; u8 p132; u8 b133; u8 b134; u8 p135[9]; W290Dat* dat; };
struct W290Act { u8 pad_0x0[0x588]; u32 field_588; };
typedef char check_w290act_588[((u32)&((W290Act*)0)->field_588 == 0x588) ? 1 : -1];
// Creates a path object from path data `d`: allocates and constructs it, loads
// the points, computes curve speed and tangents and the starting condition, then
// probably randomises the start position.
W290Cd* Ti__Path__Create(W290Act* act, W290Dat* d, void* a2, f32 f) asm("Ti__Path__Create");
W290Cd* Ti__Path__Create(W290Act* act, W290Dat* d, void* a2, f32 f) {
    s32 has_flag3 = 0;
    W290Cd* p = (W290Cd*)func_001050d8(160);
    Ti__Path__ctor(p, f);
    u16 n = d->n;
    p->n = n;
    p->buf = (u32)func_001050d8(n << 5);
    if (act->field_588 & 8) has_flag3 = func_0018ac80(act, 3) != 0;
    for (s32 i = 0; i < d->n; i++) {
        f32 t[4];
        t[0] = d->e[i].a;
        t[1] = d->e[i].b;
        if (has_flag3) t[1] = d->e[0].b;
        t[2] = d->e[i].c;
        t[3] = 1.0f;
        Ti__Path__calc_curve_speed(p, t);                       
    }
    p->b16 = d->b4 & 1;
    f32 z = 0.0f;
    if (!(d->b4 & 2)) z = 0.5f;
    p->f32_ = z;
    ti_path_calc_tangents(p);
    if (act->field_588 & 8) {
        p->b134 = func_0018ac80(act, 2);
        if (func_0018ac80(act, 1)) Ti__Path__calc_current_condition(p, a2);
        else func_002ce870(p, act);
    } else {
        p->b134 = 0;
        Ti__Path__calc_current_condition(p, a2);
    }
    p->dat = d;
    p->b133 = p->b134 == 0;
    return p;
}
}  // namespace n002cd018

// ---- 002cd1d8 from src/anon/batch_w64.cpp
namespace n002cd1d8 {
u8* func_001050d8(u32) asm("func_001050d8");
void Ti__Path__ctor(u8*, f32) asm("Ti__Path__ctor");
void Ti__Path__reset_active_path(u8*, u32, u32) asm("Ti__Path__reset_active_path");
// Creates a path object with a 32-point buffer that is built on the fly, and starts it
// between `a` and `b`.
u8* Ti__Path__CreateActivePath(u32 a, u32 b) asm("Ti__Path__CreateActivePath");
u8* Ti__Path__CreateActivePath(u32 a, u32 b) {
    Ti::Path* o = (Ti::Path*)func_001050d8(160);
    Ti__Path__ctor((u8*)o, 8.0f);
    o->way_locked = 0;
    o->capacity = 32;
    o->points = func_001050d8(1024);
    o->active_path = 1;
    Ti__Path__reset_active_path((u8*)o, a, b);
    return (u8*)o;
}
}  // namespace n002cd1d8

// ---- 002cd260 from src/anon/batch_wcx2.cpp
namespace n002cd260 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14;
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
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
// Path follower: stops following the current path and resets its progress.
void Ti__Path__clear_active_path(u8* p) asm("Ti__Path__clear_active_path");
void Ti__Path__clear_active_path(u8* p) {
    Ti::Path* q = (Ti::Path*)p;
    if (q->active_path) {
        q->target = 0;
        q->head = 0;
        q->field_1c = -2.0f;
        q->count = 0;
        q->curve_pos = 0.0f;
    }
}
}  // namespace n002cd260

// ---- 002cd290 from src/anon/batch_w98.cpp
namespace n002cd290 {
struct M200 { f32 m[4][4]; } __attribute__((aligned(16)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) QW2cd;
static inline void VSub2cd(QW2cd* d, const QW2cd* a, const QW2cd* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 VLen2cd(const QW2cd* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline void VScale2cd(QW2cd* d, const QW2cd* s, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void VAdd2cd(QW2cd* d, const QW2cd* a, const QW2cd* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
struct O2cd { u8 pad[4]; u32 f4; u32 f8; u8 pad2[12]; u32 f24; f32 f28; u8 pad3[4]; f32 range; u8 pad4[95]; u8 on; u8* target; };
QW2cd* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void ti_path_add_obj_pos(O2cd*, u8*) asm("ti_path_add_obj_pos");
void ti_path_add_point(O2cd*, QW2cd*) asm("ti_path_add_point");
// Rebuilds an active path between objects `from` and `to`: adds their positions
// (and an offset point within range) as path points.
void Ti__Path__reset_active_path(O2cd* o, u8* from, u8* to) asm("Ti__Path__reset_active_path");
void Ti__Path__reset_active_path(O2cd* o, u8* from, u8* to) {
    if (!o->on) return;
    if (o->target == to) return;
    if (!to) {
        to = o->target;
        if (!to) return;
    }
    o->target = to;
    o->f4 = 0;
    o->f8 = 0;
    o->f28 = -2.0f;
    o->f24 = 0;
    QW2cd* a = YS__OBJ__get_pos(from);                          
    QW2cd* b = YS__OBJ__get_pos(to);                          
    QW2cd d, p, e;
    VSub2cd(&d, b, a);
    f32 len = VLen2cd(&d);
    if (o->range + o->range < len) {
        VScale2cd(&e, &d, (len - 110.0f) / len);
        VAdd2cd(&p, &e, a);
        ti_path_add_obj_pos(o, from);
        ti_path_add_point(o, &p);
        ti_path_add_obj_pos(o, to);
    }
}
}  // namespace n002cd290

// ---- 002cd3e0 from src/anon/batch_w209.cpp
namespace n002cd3e0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V209 {
    f32 x, y, z, w;
    V209() {}
    V209(const V209& o) { QCOPY(this, &o); }
    V209& operator=(const V209& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
V209* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
void ti_path_add_point(u32, V209*) asm("ti_path_add_point");
void ti_path_add_obj_pos(u32 a, u32 b) asm("ti_path_add_obj_pos");
void ti_path_add_obj_pos(u32 a, u32 b) {
    V209 t(*YS__OBJ__get_pos(b));                          
    ti_path_add_point(a, &t);
}
}  // namespace n002cd3e0

// ---- 002cd428 from src/anon/batch_w86.cpp
namespace n002cd428 {
struct Obj;
struct Obj;
struct Obj;
struct Obj;
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    f32 v[4];
    QWord() {}
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Length(const QWord& v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
struct Pt { QWord pos; QWord dir; };
struct Obj { u8 p0[8]; s32 f8; };
QWord* Ti__Path__calc_curve_speed(Obj*, QWord*) asm("Ti__Path__calc_curve_speed");
Pt* func_002cb8e0(Obj*) asm("func_002cb8e0");
s32 get_sum_fields_minus1(Obj*) asm("get_sum_fields_minus1");
// Adds a point to a path being recorded if it is at least 100 units from the last point.
void ti_path_add_point(Obj* o, QWord* p) asm("ti_path_add_point");
void ti_path_add_point(Obj* o, QWord* p)
{
    if (!o->f8) {
        Ti__Path__calc_curve_speed(o, p);                       
        return;
    }
    QWord d = Sub(func_002cb8e0(o)->pos, *p);
    if (Length(d) < 100.0f) return;
    Pt* t = func_002cb8e0(o);
    QWord* q = Ti__Path__calc_curve_speed(o, p);                       
    t->dir = Sub(*q, t->pos);
    t->dir.v[3] = get_sum_fields_minus1(o) - 1;
}
}  // namespace n002cd428

// ---- 002cd518 from src/anon/batch_w323.cpp
namespace n002cd518 {
#define QCOPY323(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV323 {
    f32 x, y, z, w;
    QV323() {}
    QV323(const QV323& o) { QCOPY323(this, &o); }
    QV323& operator=(const QV323& o) { if (this != &o) QCOPY323(this, &o); return *this; }
    QV323 operator-(const QV323& o) const {
        QV323 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
    QV323 operator*(f32 k) const {
        QV323 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    f32 dot(const QV323& o) const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this), "r"(&o) : "$8", "memory");
        return r;
    }
    f32 lensq() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    f32 length() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8", "memory");
        return r;
    }
    void normalize0() {
        asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)" : : "r"(this) : "$8", "$f0", "memory");
    }
    f32 normalize() {
        f32 len;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
#define QCOPY4_323(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct QM323 {
    QV323 r[4];
    QM323() {}
    QM323(const QM323& o) { QCOPY4_323(this, &o); }
    QM323& operator=(const QM323& o) { if ((u32)this != (u32)&o) QCOPY4_323(this, &o); return *this; }
    QV323 operator*(const QV323& v) const {
        QV323 o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
    QM323 operator*(const QM323& b) const {
        QM323 o;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
            "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
            "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&b) : "memory");
        return o;
    }
    void invOrtho() {
        asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
} __attribute__((aligned(16)));
extern u8 kn_camera_vtable asm("kn_camera_vtable");
void func_001070e8(void*) asm("func_001070e8");
struct Cam323 {
    u32 vt;
    QM323 m;
    QV323 a, b, c;
    f32 d;
    Cam323(const Cam323& o) : m(o.m), a((vt = (u32)&kn_camera_vtable, o.a)), b(o.b), c(o.c), d(o.d) {}
    ~Cam323() { func_001070e8(this); }
} __attribute__((aligned(16)));
// Projects point `a` onto the segment `b`-`c`: writes the distance from `a` to the nearest point
// of the segment to `out` and returns that point's parameter (0 at `b`, 1 at `c`).
f32 ti_path_point_segment_dist(u32, f32* out, const QV323* a, const QV323* b, const QV323* c) asm("ti_path_point_segment_dist");
f32 ti_path_point_segment_dist(u32, f32* out, const QV323* a, const QV323* b, const QV323* c) {
    QV323 d1 = *c - *b;
    QV323 d2 = *a - *b;
    if (d1.dot(d2) < 0.0f) {
        *out = d2.length();
        return 0.0f;
    }
    f32 len = d1.normalize();
    QM323 m;
    m.r[0] = d1 * d1.x;
    m.r[1] = d1 * d1.y;
    m.r[2] = d1 * d1.z;
    d2.w = 0.0f;
    QV323 p = m * d2;
    f32 pl = p.length();
    if (len < pl) {
        *out = (*a - *c).length();
        return 1.0f;
    }
    f32 h = d2.lensq() - p.lensq();
    if (h <= 0.0f) *out = 0.0f;
    else *out = __builtin_sqrtf(h);
    return pl / len;
}
}  // namespace n002cd518

// ---- 002cd770 from src/anon/batch_w99.cpp
namespace n002cd770 {
struct V10ce {
    f32 x, y, z, w;
    V10ce& operator=(const V10ce& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V10ce operator-(const V10ce& a, const V10ce& b)
{
    V10ce r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct V13f6 {
    f32 x, y, z, w;
    V13f6() {}
    V13f6(const V13f6& o) { QCOPY(this, &o); }
    V13f6& operator=(const V13f6& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
    V13f6& operator*=(f32 s)
    {
        asm("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
    V13f6& operator+=(const V13f6& o)
    {
        asm("lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
            : : "r"(this), "r"(&o) : "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V13f6 operator-(const V13f6& a, const V13f6& b)
{
    V13f6 r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V13f6 operator*(const V13f6& v, f32 s)
{
    V13f6 r;
    asm(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
struct V1791 {
    f32 x, y, z, w;
    V1791& operator=(const V1791& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline V1791 operator*(const V1791& v, f32 s)
{
    V1791 r;
    asm("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec2cd { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline Vec2cd operator*(const Vec2cd& v, f32 s)
{
    Vec2cd r;
    asm("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
    return r;
}
static inline Vec2cd operator+(const Vec2cd& a, const Vec2cd& b)
{
    Vec2cd r;
    asm("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// Cubic Hermite interpolation between two path points (each a position followed by a
// tangent) at `t`.
Vec2cd hermite_interp(void*, Vec2cd* p, Vec2cd* q, f32 t) asm("hermite_interp");
Vec2cd hermite_interp(void*, Vec2cd* p, Vec2cd* q, f32 t)
{
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    f32 h00 = t3 + t3 - 3.0f * t2 + 1.0f;
    f32 h01 = -2.0f * t3 + 3.0f * t2;
    f32 h10 = t3 - (t2 + t2) + t;
    f32 h11 = t3 - t2;
    Vec2cd r = p[0] * h00 + q[0] * h01 + p[1] * h10 + q[1] * h11;
    r.w = 1.0f;
    return r;
}
}  // namespace n002cd770

// ---- 002cd878 from src/anon/auto80_199_queue.cpp
namespace n002cd878 {
// Interpolates between path points `a2` and the next one at parameter `a3` with a
// Hermite curve, writing the result to `a0`.
u32 ti_path_curve_lerp(u32 a0, u32 a1, s32 a2, f32 a3) asm("ti_path_curve_lerp");
u32 ti_path_curve_lerp(u32 a0, u32 a1, s32 a2, f32 a3) {
    u32 s3 = a0;
    u32 s1 = a1;
    s32 s0 = a2;
    f32 f20 = a3;

    u32 s2 = Ti__Path__calc_curve_pos(s1, (u32)s0);                    

    s0 = s0 + 1;
    s32 t7 = ((Ti::Path*)s1)->count;
    s32 rem = s0 % t7;
    u32 v0 = Ti__Path__calc_curve_pos(s1, (u32)rem);                    

    hermite_interp(f20, s3, s1, s2, v0);
    return s3;
}
}  // namespace n002cd878

// ---- 002cd910 from src/anon/batch_w13.cpp
namespace n002cd910 {
void ti_path_curve_lerp(void*, u32, s32, f32) asm("ti_path_curve_lerp");
// Returns a point on a path curve for a fractional position.
void* func_002cd910_f(void*, u32, f32) asm("_Z16split_float_callf");
void* func_002cd910_f(void* r, u32 a1, f32 f) {
    s32 i = (s32)f;
    ti_path_curve_lerp(r, a1, i, f - (f32)i);
    return r;
}
}  // namespace n002cd910

// ---- 002cd950 from src/anon/batch_w257.cpp
namespace n002cd950 {
#define QCOPY257(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV257 {
    f32 x, y, z, w;
    QV257() {}
    QV257(const QV257& o) { QCOPY257(this, &o); }
} __attribute__((aligned(16)));
static inline QV257 operator*(const QV257& a, f32 k) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline QV257 operator+(const QV257& a, const QV257& b) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV257 operator-(const QV257& a, const QV257& b) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
// Returns the slope of a Hermite curve at time t.
QV257 hermite_derivative(void* self, f32 t, const QV257* p, const QV257* q) asm("hermite_derivative");
QV257 hermite_derivative(void* self, f32 t, const QV257* p, const QV257* q) {
    f32 t2 = t * t;
    f32 h00 = t2 * 6.0f - t * 6.0f;
    f32 h01 = t2 * -6.0f + t * 6.0f;
    f32 h10 = t2 * 3.0f - t * 4.0f + 1.0f;
    f32 h11 = t2 * 3.0f - (t + t);
    return p[0] * h00 + q[0] * h01 + p[1] * h10 + q[1] * h11;
}
}  // namespace n002cd950

// ---- 002cda68 from src/anon/auto80_199_queue.cpp
namespace n002cda68 {
// Gives the tangent of the path curve between point `a2` and the next one at parameter
// `a3`, writing the result to `a0`.
u32 Ti__Path__calc_curve_pos_2(u32 a0, u32 a1, s32 a2, f32 a3) asm("_Z26Ti__Path__calc_curve_pos_2jjif");
u32 Ti__Path__calc_curve_pos_2(u32 a0, u32 a1, s32 a2, f32 a3) {
    u32 s3 = a0;
    u32 s1 = a1;
    s32 s0 = a2;
    f32 f20 = a3;

    u32 s2 = Ti__Path__calc_curve_pos(s1, (u32)s0);                    

    s0 = s0 + 1;
    s32 t7 = ((Ti::Path*)s1)->count;
    s32 rem = s0 % t7;
    u32 v0 = Ti__Path__calc_curve_pos(s1, (u32)rem);                    

    hermite_derivative(f20, s3, s1, s2, v0);
    return s3;
}
}  // namespace n002cda68

// ---- 002cdb00 from src/anon/auto80_199_queue.cpp
namespace n002cdb00 {
u32 Ti__Path__calc_curve_pos_2(u32 a0, u32 a1, s32 a2, f32 a3) asm("_Z26Ti__Path__calc_curve_pos_2jjif");
// Returns a point on a path curve at position `t`: the integer part picks the segment
// and the fraction is the position inside it.
u32 Ti__Path__calc_curve_pos_at(u32 a0, u32 a1, f32 a2) asm("_Z27Ti__Path__calc_curve_pos_atjjf");
u32 Ti__Path__calc_curve_pos_at(u32 a0, u32 a1, f32 a2) {
    f32 f20 = a2;
    u32 s0 = a1;
    u32 s1 = a0;

    f32 f0 = floorf(a0);
    f20 = f20 - f0;
    s32 t6 = (s32)f0;

    Ti__Path__calc_curve_pos_2(s1, s0, t6, f20);
    return s1;
}
}  // namespace n002cdb00

// ---- 002cdb60 from src/anon/batch_w277.cpp
namespace n002cdb60 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
QWord hermite_interp(void* p, const QWord* lo, const QWord* hi, f32 t) asm("hermite_interp");
void ti_path_point_segment_dist(void* p, f32* d, void* q, QWord* a, QWord* b) asm("ti_path_point_segment_dist");
// Bisects a path curve segment (33 steps) to find the point closest to `q`; writes the
// curve parameter to `out` and returns the distance.
f32 ti_path_bisect_nearest_t(void* p, f32* out, void* q, const QWord* lo, const QWord* hi, f32 t0, f32 t1) asm("ti_path_bisect_nearest_t");
f32 ti_path_bisect_nearest_t(void* p, f32* out, void* q, const QWord* lo, const QWord* hi, f32 t0, f32 t1) {
    QWord a = *lo;
    QWord b = *hi;
    f32 d0, d1, mid, r;
    s32 i;
    for (i = 0; i < 33; i++) {
        mid = (t0 + t1) * 0.5f;
        QWord c = hermite_interp(p, lo, hi, mid);
        ti_path_point_segment_dist(p, &d0, q, &a, &c);
        ti_path_point_segment_dist(p, &d1, q, &c, &b);
        if (d0 < d1) { t1 = mid; b = c; r = d1; }
        else { t0 = mid; a = c; r = d0; }
    }
    *out = (t0 + t1) * 0.5f;
    return r;
}
}  // namespace n002cdb60

// ---- 002cdcd8 from src/anon/batch_w2414_nsa.cpp
namespace n002cdcd8 {
typedef struct V2cdcd8 { f32 x, y, z, w; } __attribute__((aligned(16))) V2cdcd8;
typedef struct Path2cdcd8 { u8 pad0[8]; s32 count; u8 pad1[12]; f32 pos; u8 pad2[132 - 28]; u8 forward; } Path2cdcd8;
V2cdcd8* Ti__Path__calc_curve_pos(Path2cdcd8*, s32) asm("Ti__Path__calc_curve_pos");
f32 ti_path_bisect_nearest_t(Path2cdcd8*, f32*, V2cdcd8*, V2cdcd8*, V2cdcd8*, f32, f32) asm("ti_path_bisect_nearest_t");
static inline f32 vdist(V2cdcd8* a, V2cdcd8* b)
{
    V2cdcd8 r;
    f32 d;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(a), "r"(b) : "memory");
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(d) : "r"(&r) : "$8");
    return d;
}
struct V165ad8 {
    f32 x, y, z, w;
    V165ad8& operator=(const V165ad8& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
// Finds the point on the path curve nearest to `pos`, searching from the current segment. Writes
// the segment index and curve parameter to `idx`/`t` and returns the distance, or -1 when the best
// match is not within `maxDist`.
f32 Ti__Path__find_nearest_on_curve(Path2cdcd8* p, s32* idx, f32* t, V2cdcd8* pos, f32 maxDist) asm("Ti__Path__find_nearest_on_curve");
f32 Ti__Path__find_nearest_on_curve(Path2cdcd8* p, s32* idx, f32* t, V2cdcd8* pos, f32 maxDist)
{
    V2cdcd8* v;
    s32 last;
    *idx = (s32)p->pos;
    *t = p->pos - (f32)*idx;
    if (p->forward && 0.9999f < *t) {
        (*idx)++;
        *t = 0.0f;
    } else if (!p->forward && *t < 0.0001f) {
        (*idx)--;
        *t = 1.0f;
    }
    last = p->count - 1;
    if (*idx >= last) {
        *idx = last;
        v = Ti__Path__calc_curve_pos(p, last);
    } else if (*idx < 0) {
        *idx = 0;
        *t = 0.0f;
        v = Ti__Path__calc_curve_pos(p, *idx);
    } else {
        f32 lo, hi, bestT, best;
        s32 bestIdx, n;
        if (p->forward) {
            lo = *t;
            hi = 1.0f;
        } else {
            hi = *t;
            lo = 0.0f;
        }
        bestT = *t;
        best = -1.0f;
        bestIdx = *idx;
        for (n = 0; n < 2; n++) {
            V2cdcd8* a = Ti__Path__calc_curve_pos(p, *idx);
            V2cdcd8* b = Ti__Path__calc_curve_pos(p, (*idx + 1) % p->count);
            f32 d = ti_path_bisect_nearest_t(p, t, pos, a, b, lo, hi);
            if (best < 0.0f || d < best) {
                best = d;
                bestIdx = *idx;
                bestT = *t;
            }
            if (p->forward) *idx = *idx + 1; else *idx = *idx - 1;
            if (*idx < 0 || *idx >= p->count - 1) break;
            *t = 0.0f;
            hi = 1.0f;
            lo = *t;
        }
        *idx = bestIdx;
        *t = bestT;
        if (best < maxDist) return best;
        return -1.0f;
    }
    return vdist(pos, v);
}
}  // namespace n002cdcd8

// ---- 002cdfb0 from src/anon/batch_w3865_nsa.cpp
namespace n002cdfb0 {
typedef struct V2cdfb0 { f32 x, y, z, w; } __attribute__((aligned(16))) V2cdfb0;
typedef struct Path2cdfb0 { u8 pad0[8]; s32 count; u8 pad1[4]; u8 loop; u8 pad1b[7]; f32 pos; u8 pad2[132 - 28]; u8 forward; } Path2cdfb0;
V2cdfb0* Ti__Path__calc_curve_pos(Path2cdfb0*, s32) asm("Ti__Path__calc_curve_pos");
f32 ti_path_bisect_nearest_t(Path2cdfb0*, f32*, V2cdfb0*, V2cdfb0*, V2cdfb0*, f32, f32) asm("ti_path_bisect_nearest_t");
f32 Ti__Path__find_nearest_on_curve(Path2cdfb0*, s32*, f32*, V2cdfb0*, f32) asm("Ti__Path__find_nearest_on_curve");
// Like Ti__Path__search_near_point, but starts from the previous result in `idx`/`t` and checks
// the neighbouring segments. Returns the distance, or -1 when the best match is not within
// `maxDist`.
f32 Ti__Path__search_near_point_from_pre_point(Path2cdfb0* p, s32* idx, f32* t, V2cdfb0* pos, f32 maxDist) asm("Ti__Path__search_near_point_from_pre_point");
f32 Ti__Path__search_near_point_from_pre_point(Path2cdfb0* p, s32* idx, f32* t, V2cdfb0* pos, f32 maxDist)
{
    f32 lo, hi, best;
    s32 firstIdx, nextIdx;
    f32 nextT, lo2, hi2;
    V2cdfb0* a;
    V2cdfb0* b;
    V2cdfb0* c;
    V2cdfb0* e;
    if (!p->loop) return Ti__Path__find_nearest_on_curve(p, idx, t, pos, maxDist);
    *idx = (s32)p->pos;
    *t = p->pos - (f32)*idx;
    if (p->forward && 0.9999f < *t) {
        *idx = (*idx + 1) % p->count;
        *t = 0.0f;
    } else if (!p->forward && *t < 0.0001f) {
        *idx = (*idx + p->count - 1) % p->count;
        *t = 1.0f;
    }
    if (p->forward) {
        lo = *t;
        hi = 1.0f;
    } else {
        hi = *t;
        lo = 0.0f;
    }
    a = Ti__Path__calc_curve_pos(p, *idx);
    b = Ti__Path__calc_curve_pos(p, (*idx + 1) % p->count);
    lo = ti_path_bisect_nearest_t(p, t, pos, a, b, lo, hi);                                              
    firstIdx = *idx;
    hi = *t;
    *t = 0.0f;
    lo2 = 0.0f;
    hi2 = 1.0f;
    if (p->forward) *idx = (*idx + 1) % p->count;
    else *idx = (*idx + p->count - 1) % p->count;
    c = Ti__Path__calc_curve_pos(p, *idx);
    e = Ti__Path__calc_curve_pos(p, (*idx + 1) % p->count);
    best = ti_path_bisect_nearest_t(p, t, pos, c, e, lo2, hi2);
    nextIdx = *idx;
    nextT = *t;
    if (lo < best) {
        best = lo;
        *idx = firstIdx;
        *t = hi;
    } else {
        *idx = nextIdx;
        *t = nextT;
    }
    if (best < maxDist) return best;
    return -1.0f;
}
}  // namespace n002cdfb0

// ---- 002ce2a0 (was whole asm in batch_w3877.s; const parameters fix the outIdx spill order)
namespace n002ce2a0 {
struct V2ce2a0 {
    f32 x, y, z, w;
    V2ce2a0() {}
    V2ce2a0(const V2ce2a0& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V2ce2a0& operator=(const V2ce2a0& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Path2ce2a0 { u8 pad0[8]; s32 count; u8 pad1[4]; u8 loop; };
V2ce2a0* Ti__Path__calc_curve_pos(Path2ce2a0*, s32) asm("Ti__Path__calc_curve_pos");
f32 ti_path_point_segment_dist(Path2ce2a0*, f32*, V2ce2a0*, V2ce2a0*, V2ce2a0*) asm("ti_path_point_segment_dist");
void hermite_interp(V2ce2a0*, Path2ce2a0*, V2ce2a0*, V2ce2a0*, f32) asm("hermite_interp");
// Searches the whole path for the point nearest to `pos` (coarse sampling then
// refinement on hermite segments). Writes segment index and parameter, returns
// the distance.
f32 Ti__Path__search_near_point(Path2ce2a0* p, s32* outIdx, f32* outT, V2ce2a0* pos) asm("Ti__Path__search_near_point");
f32 Ti__Path__search_near_point(Path2ce2a0* const p, s32* const outIdx, f32* const outT, V2ce2a0* const pos)
{
    f32 best = 0.0f;
    f32 bestT = 0.0f;
    s32 bestIdx = 0;
    if (p->count == 2) {
        V2ce2a0* a = Ti__Path__calc_curve_pos(p, 0);
        *outT = ti_path_point_segment_dist(p, &best, pos, a, Ti__Path__calc_curve_pos(p, 1));
        *outIdx = 0;
        return best;
    }
    s32 n = p->count - !p->loop;
    for (s32 i = 0; i < n; ) {
        s32 next = i + 1;
        s32 j = next % p->count;
        f32 dist;
        V2ce2a0* a = Ti__Path__calc_curve_pos(p, i);
        V2ce2a0* b = Ti__Path__calc_curve_pos(p, j);
        f32 t = ti_path_point_segment_dist(p, &dist, pos, a, b);
        if (i == 0 || (0.0f <= dist && dist < best)) {
            bestT = t;
            bestIdx = i;
            best = dist;
        }
        i = next;
    }
    *outIdx = bestIdx;
    if (bestT <= 0.0001f || 0.9999f <= bestT) {
        *outT = bestT;
        return best;
    }
    f32 lo = 0.0f, hi = 1.0f;
    V2ce2a0* a = Ti__Path__calc_curve_pos(p, bestIdx);
    V2ce2a0* b = Ti__Path__calc_curve_pos(p, (bestIdx + 1) % p->count);
    V2ce2a0 A(*a), B(*b), M;
    for (s32 k = 0; k < 33; k++) {
        f32 mid = (lo + hi) * 0.5f;
        f32 d1, d2;
        hermite_interp(&M, p, a, b, mid);
        ti_path_point_segment_dist(p, &d1, pos, &A, &M);
        ti_path_point_segment_dist(p, &d2, pos, &M, &B);
        if (d1 < d2) {
            hi = mid;
            B = M;
        } else {
            lo = mid;
            A = M;
        }
    }
    *outT = (lo + hi) * 0.5f;
    return best;
}
}  // namespace n002ce2a0

// ---- 002ce598 from src/anon/batch_w258.cpp
namespace n002ce598 {
struct V4w258 {
    f32 x, y, z, w;
    V4w258() {}
    V4w258(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    V4w258& operator=(const V4w258& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V4w258 operator-(const V4w258& b) const {
        V4w258 d;
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(this), "r"(&b) : "memory");
        return d;
    }
    V4w258 operator*(f32 k) const {
        V4w258 d;
        asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&d), "r"(this), "f"(k) : "$8", "memory");
        return d;
    }
    f32 len() const {
        f32 r;
        asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(this) : "$8");
        return r;
    }
} __attribute__((aligned(16)));
struct Seg258 { V4w258 a, b; };
struct Rail258 { u8 p0[8]; s32 n; u8 p1[12]; f32 f18; u8 p2[12]; f32 f28; u8 p3[4]; V4w258 a0, b0, a1, b1; };
f32 Ti__Path__search_near_point(Rail258*, s32*, f32*, u32) asm("Ti__Path__search_near_point");
Seg258* Ti__Path__calc_curve_pos(Rail258*, s32) asm("Ti__Path__calc_curve_pos");
// Finds the path point nearest the object, caches the curve points of that segment and
// the next one, stores the position along the path and the segment length. Returns the
// distance found by the search.
f32 Ti__Path__calc_current_condition(Rail258* p, u32 a1) asm("_Z32Ti__Path__calc_current_conditionjjjj");
f32 Ti__Path__calc_current_condition(Rail258* p, u32 a1) {
    s32 i;
    f32 fr;
    V4w258* pa = &p->a0;
    f32 r = Ti__Path__search_near_point(p, &i, &fr, a1);
    Seg258* s = Ti__Path__calc_curve_pos(p, i);                    
    *pa = s->a;
    p->b0 = s->b;
    V4w258* pb = &p->a1;
    s = Ti__Path__calc_curve_pos(p, (i + 1) % p->n);                    
    *pb = s->a;
    p->b1 = s->b;
    p->f18 = (f32)i + fr;
    p->f28 = (*pb - *pa).len();
    return r;
}
}  // namespace n002ce598

// ---- 002ce6b8 from src/anon/batch_w1952_nsa.cpp
namespace n002ce6b8 {
struct W1952V { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline __attribute__((always_inline)) void W1952Set(W1952V* d, const W1952V* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct W1952Vec { W1952V v; W1952Vec& operator=(const W1952Vec& o) { W1952Set(&v, &o.v); return *this; } };
struct W1952Seg { W1952Vec a, b; };
static inline __attribute__((always_inline)) W1952Vec operator-(const W1952Vec& a, const W1952Vec& b)
{ W1952Vec r; asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory"); return r; }
static inline __attribute__((always_inline)) f32 W1952Len(const W1952Vec& a)
{ f32 r; asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(&a) : "$8", "memory"); return r; }
struct W1952Path {
    u8 pad[8];
    s32 n;                
    u8 pad2[12];
    f32 t;                 
    u8 pad3[12];
    f32 len;               
    u8 pad4[4];
    W1952Seg s0;           
    W1952Seg s1;           
};
f32 Ti__Path__search_near_point_from_pre_point(W1952Path*, s32*, f32*, W1952Vec*) asm("Ti__Path__search_near_point_from_pre_point");
f32 Ti__Path__search_near_point(W1952Path*, s32*, f32*, W1952Vec*) asm("Ti__Path__search_near_point");
W1952Seg* Ti__Path__calc_curve_pos(W1952Path*, s32) asm("Ti__Path__calc_curve_pos");
W1952Vec hermite_interp(W1952Path*, W1952Seg*, W1952Seg*, f32) asm("hermite_interp");
// Resets where the object is on the path: searches near the previous point (or the whole
// path), caches the segment and its length and returns the distance.
f32 Ti__Path__reset_current(W1952Path* p, W1952Vec* out, f32 lim) asm("Ti__Path__reset_current");
f32 Ti__Path__reset_current(W1952Path* p, W1952Vec* out, f32 lim) {
    s32 i;
    f32 f;
    f32 r = -1.0f;
    if (p->n >= 3) r = Ti__Path__search_near_point_from_pre_point(p, &i, &f, out);
    if (r < 0.0f || r >= lim) r = Ti__Path__search_near_point(p, &i, &f, out);
    p->s0 = *Ti__Path__calc_curve_pos(p, i);
    p->s1 = *Ti__Path__calc_curve_pos(p, (i + 1) % p->n);
    p->t = (f32)i + f;
    W1952Vec d = p->s1.a - p->s0.a;
    p->len = W1952Len(d);
    W1952Vec q = hermite_interp(p, &p->s0, &p->s1, f);
    *out = q;
    return r;
}
}  // namespace n002ce6b8

// ---- 002ce870 from src/anon/auto80_199_queue.cpp
namespace n002ce870 {
void ti_path_curve_lerp(void*, u32, s32, f32) asm("_Z18ti_path_curve_lerpPvjif");
// Places a path follower at a random position/direction on the path (random
// segment and parameter, probably random way), interpolating the curve point.
void func_002ce870(Ti::Path* a0, u32 a1) asm("_Z13func_002ce870Phj");
void func_002ce870(Ti::Path* a0, u32 a1) {
    Ti::Path* s0 = a0;
    u32 s1 = a1;

    f32 f12;
    if (a0->loop != 0) {
        f12 = (f32)(a0->count);
    } else {
        s32 t7 = a0->count;
        t7 = t7 - 1;
        f12 = (f32)t7;
    }

    f32 f20 = kn__vrandf(f12);
    u32 v0 = kn__vrand(2);                        

    s32 t6 = (s32)f20;
    s0->way = (v0 != 0);

    f32 ftmp = (f32)t6;
    f32 frac = f20 - ftmp;

    u8 tmp[16];
    ti_path_curve_lerp(tmp, (u32)s0, t6, frac);
    func_0016ace0(s1, tmp);

    s0->curve_pos = f20;
}
}  // namespace n002ce870

// ---- 002ce910 from src/anon/batch_w1669.cpp
namespace n002ce910 {
struct W1669Pair { u32 a, b; };
extern W1669Pair ti_path_list asm("ti_path_list");
void Ti__Path__static_init_body(u32 a0, u32 a1, u32, u32) asm("_Z26Ti__Path__static_init_bodyjjjj");
void Ti__Path__static_init_body(u32 a0, u32 a1, u32, u32) {
    if (a1 == 0xffff && a0 == 1) { ti_path_list.b = 0; ti_path_list.a = 0; }
}
}  // namespace n002ce910

// ---- 002ce938 from src/anon/tiny_wrappers_more.cpp
namespace n002ce938 {
u32 Ti__Path__static_init_body(u32, u32, u32, u32) asm("_Z26Ti__Path__static_init_bodyjjjj");
u32 Ti__Path__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21Ti__Path__static_initjjjj");
u32 Ti__Path__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Ti__Path__static_init_body(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n002ce938

