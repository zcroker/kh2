/*
 * System overview: minigame unit sequence files and path-following script calls for trap objects
 *   (Ti::MGUnitSeq and the trap_* script built-ins).
 * What it does in the game: finds sections of a minigame sequence file by their codes, and gives
 *   scripts calls that set, move along, reset and clear an object's active path (direction at its
 *   position, next point, target point, path from a unit group).
 * Main functions: find_2e32c0, Ti__MGUnitSeq__find_pair_value, trap_set_path_way,
 *   trap_forward_path_current_pointer, trap_reset_path_current_pointer, trap_reset_active_path,
 *   trap_set_path_target_point, trap_clear_active_path, trap_set_path_by_group.
 * Globals: ti_mini_game_current, ys_player, dk_vsync_func_frame_time.
 * Connections: the script VM syscalls (unit_0016c770.cpp) and the path buffers (unit_001b1d20.cpp).
 */
#include "../common/types.h"
#include "unit_002e2f08_structs.hpp"

// Ti path follow actions (vtables at 0x362ef0/0x362f20 stay retail data) and the Ti path traps
// (0x2e2ed0-0x2e3f38, starting with an action method at 0x2e2ed0). Linked unit; trap table .data at 0x362f48, return buffers .bss at 0x1e2be20.



// ---- 2e2ed0 (gap: action method, sets special command 11 and flag 0x40)
void set_special_command_2ed0(u8*, s32) asm("_ZN2YS6STDOBJ19set_special_commandEi");
extern "C" void func_002e2ed0(void* self, u8* o) {
    set_special_command_2ed0(o, 11);
    ((StdObj*)o)->flags_abc |= 0x40;
}

// ---- 2e2f08 (src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct Vec4;
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));

namespace n2e2f08 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")
struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32 fabsf(f32) asm("fabsf");
static inline void vu_Scale11(Vec4* s, Vec4* d, f32 f)
{
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
                 : : "r"(s), "r"(d), "f"(f) : "$8", "memory");
}
static inline void vu_Interp11(Vec4* a, Vec4* b, Vec4* d, f32 t)
{
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\t"
                 "vaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\t"
                 "vmulax.xyzw ACC, $vf2, $vf3x\n\tvmaddx.xyzw $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(a), "r"(b), "r"(d), "f"(t) : "$8", "memory");
}
static inline void vu_Copy11(Vec4* d, Vec4* s)
{
    if (d != s) QCOPYN(d, s);
}
struct Obj11 { u8 pad[16]; Vec4 dir; Vec4 pos; };
u32 kn__MotionPrototype0__calcLimitValue(u32 out, u32 a1, f32 t, f32 s) asm("_Z36kn__MotionPrototype0__calcLimitValuejjff");
u32 kn__MotionPrototype0__calcLimitValue(u32 out, u32 a1, f32 t, f32 s) asm("kn__MotionPrototype0__calcLimitValue");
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
f32 fabsf(f32) asm("fabsf");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
f32 fabsf(f32 x) asm("fabsf");
f32 fabsf(f32 x) asm("fabsf");
f32 fabsf(f32 x) asm("fabsf");
extern u8* ti_mini_game_current asm("ti_mini_game_current");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
struct V2e2f08 {
    f32 x, y, z, w;
    V2e2f08() {}
    V2e2f08(const V2e2f08& o) { if (this != &o) QCOPY(this, &o); }
    V2e2f08& operator=(const V2e2f08& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline V2e2f08 Mul2e2f08(const f32* m, const V2e2f08& v)
{
    V2e2f08 r;
    asm volatile("lqc2 $vf5,0(%2)\n\tlqc2 $vf1,0(%1)\n\tlqc2 $vf2,16(%1)\n\tlqc2 $vf3,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
                 "vmulax.wxyz ACC,$vf1,$vf5x\n\tvmadday.wxyz ACC,$vf2,$vf5y\n\tvmaddaz.wxyz ACC,$vf3,$vf5z\n\t"
                 "vmaddw.wxyz $vf5,$vf4,$vf5w\n\tsqc2 $vf5,0(%0)"
                 : : "r"(&r), "r"(m), "r"(&v) : "memory");
    return r;
}
V2e2f08 func_00184540__2e2f08(u32, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
f32* Ti__MG_EHSidecar__camera_matrix__2e2f08(u32) asm("Ti__MG_EHSidecar__camera_matrix");
extern u32 D_00361f60__2e2f08 asm("ti_mini_game_current");
extern "C" V2e2f08 Ti__ACTION_EH_SIDECAR__calc_movement(u32 self, u32 a)
{
    V2e2f08 v = func_00184540__2e2f08(a, 0.8f, 0.8f);
    f32* m = Ti__MG_EHSidecar__camera_matrix__2e2f08(D_00361f60__2e2f08);
    v.w = 0.0f;
    v = Mul2e2f08(m, v);
    return v;
}
}

// ---- 2e2f90
// ---- 2e2f90 (src/anon/batch_w1618_g.cpp)
namespace n2e2f90 {
struct W1618V4 {
    f32 x, y, z, w;
    W1618V4() {}
    W1618V4(const W1618V4& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    W1618V4& operator=(const W1618V4& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W1618M4 {
    W1618V4 r[4];
    W1618M4() {}
    W1618M4(const W1618M4& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    // In-place inverse of a rigid (rotation + translation) matrix.
    void invOrtho() {
        asm volatile("lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\tvsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)" : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    W1618V4 operator*(const W1618V4& v) const {
        W1618V4 o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct W1618MG;
struct W1618Ob;
extern W1618MG* ti_mini_game_current asm("ti_mini_game_current");
extern f32 D_00362e78 asm("D_00362e78");
s32 W1618_IsExec(void) asm("_ZN2YS5EVENT6IsExecEv");
s32 W1618_be_ready(void) asm("_ZN2Ti8MiniGame8be_readyEv");
W1618M4* Ti__MG_EHSidecar__camera_matrix(W1618MG*) asm("Ti__MG_EHSidecar__camera_matrix");
W1618M4* Ti__MG_EHSidecar__pre_camera_matrix(W1618MG*) asm("Ti__MG_EHSidecar__pre_camera_matrix");
W1618V4* YS__OBJ__get_pos(W1618Ob*) asm("YS__OBJ__get_pos");
void W1618_set_pos(W1618Ob*, const W1618V4&) asm("_ZN2YS3OBJ7set_posERKN2kn7FVectorE");
void W1618_set_dir(W1618Ob*, const W1618V4&) asm("_ZN2YS3OBJ7set_dirERKN2kn7FVectorE");
extern "C" void Ti__ACTION_EH_SIDECAR__control(u32 self, W1618Ob* o) {
    if (W1618_IsExec()) return;
    W1618MG* mg = ti_mini_game_current;
    if (!W1618_be_ready()) return;
    W1618M4 a(*Ti__MG_EHSidecar__camera_matrix(mg));
    W1618M4 b(*Ti__MG_EHSidecar__pre_camera_matrix(mg));
    b.invOrtho();
    W1618V4 p = b * *YS__OBJ__get_pos(o);
    p.z = D_00362e78;
    W1618V4 q = a * p;
    W1618M4 c(a);
    c.invOrtho();
    W1618V4 r = c * q;
    q = a * r;
    W1618_set_pos(o, q);
    W1618_set_dir(o, a.r[2]);
}
}


// ---- 2e31f0 (src/anon/batch_w47.cpp)
namespace n2e31f0 {
Vec4* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
s32 func_002ceb28(u32, u8*) asm("func_002ceb28");
extern void* ys_player asm("ys_player");
void func_0016ace0(u8*, Vec4*) asm("func_0016ace0");
void func_0016aeb8(u8*, f32) asm("func_0016aeb8");
extern "C" void Ti__ACTION_EH_SIDECAR_MACHINE__control(u32 a, u8* b) {
    if (!func_002ceb28(a, b)) return;
    func_0016ace0(b, YS__OBJ__get_pos(ys_player));
    func_0016aeb8(b, 3.1415927f);
}
}

// ---- 2e3250
struct ZV2e3250 { f32 x, y, z, w; } __attribute__((aligned(16)));
ZV2e3250 act_2e3250(void* self) {
    ZV2e3250 r;
    asm volatile("vsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(&r) : "memory");
    return r;
}

// ---- 2e3260 (src/anon/batch_w43.cpp)
namespace n2e3260 {
struct Ent32 { u32 key; u16 id; u8 pad[26]; };
extern "C" Ent32* lookup_entry_by_half(u8* p, u32 key, u32 id) {
    s32 n = ((TiSeqFileHdr*)p)->count;
    Ent32* e = (Ent32*)(p + 16);
    for (s32 i = 0; i < n; i++, e++) {
        if (!key || !e->key || ((e->key & 0xffff0000) == (key & 0xffff0000) && e->id == id)) return e;
    }
    return 0;
}
}

// ---- 2e32c0
struct Hd2e32c0 { u8 c0; u8 c1; u16 n; u32 it[1]; };
// Finds the header with the given two codes in a sequence file, or 0.
Hd2e32c0* find_2e32c0(u8* p, u32 c0, u32 c1) {
    s32 n = ((TiSeqFileHdr*)p)->count;
    if (!n) return 0;
    Hd2e32c0* h = (Hd2e32c0*)(p + 16);
    for (s32 i = 0; i < n; i++) {
        if (h->c0 == c0 && h->c1 == c1) return h;
        h = (Hd2e32c0*)((u8*)h + h->n * 8 + 4);
    }
    return 0;
}

// ---- 2e3318 (src/anon/batch_w91.cpp)
namespace n2e3318 {
struct It8 { u16 key; u16 pad; u32 val; };
struct Hd8 { u8 c0; u8 c1; u16 n:16; It8 it[1]; };
extern "C" s32 Ti__MGUnitSeq__find_unit(u8* p, u32* out, s32 max, u32 key, u32 c0, u32 c1) {
    s32 n = 0;
    if (((TiSeqFileHdr*)p)->count == 0) return 0;
    Hd8* h = (Hd8*)(p + 16);
    for (s32 i = 0; i < ((TiSeqFileHdr*)p)->count; i++) {
        if (h->c0 == c0 && h->c1 == c1) {
            for (s32 j = 0; j < h->n; j++) {
                It8* it = &h->it[j];
                if (it->key == key && n < max) out[n++] = it->val;
            }
        }
        h = (Hd8*)((u8*)h + h->n * 8 + 4);
    }
    return n;
}
}

// ---- 2e33d8
s32 Ti__MGUnitSeq__find_pair_value(u8*, u32, u32, u32) asm("_Z30Ti__MGUnitSeq__find_pair_valuejjjj");
extern "C" s32 Ti__MGUnitSeq__find_loop_end(u8* p, u32 a, u32 b) {
    return Ti__MGUnitSeq__find_pair_value(p, a, 1, b);
}
extern "C" s32 Ti__MGUnitSeq__find_return_end(u8* p, u32 a, u32 b) {
    return Ti__MGUnitSeq__find_pair_value(p, a, 2, b);
}

// ---- 2e3418 (src/anon/batch_w55.cpp)
namespace n2e3418 {
struct PairW55 { u16 a; u16 x; u16 b; u16 v; };
struct SecW55 { u8 k; u8 type; u16 cnt; PairW55 p[1]; };
// Searches a minigame unit sequence file for the section of type `d` and returns the
// value of its pair (`b`, `c`), or -1.
s32 Ti__MGUnitSeq__find_pair_value(u32, u32, u32, u32) asm("_Z30Ti__MGUnitSeq__find_pair_valuejjjj");
s32 Ti__MGUnitSeq__find_pair_value(u32 a, u32 b, u32 c, u32 d) {
    u8* h = (u8*)a;
    s32 n = ((TiSeqFileHdr*)h)->count;
    if (!n) return -1;
    SecW55* e = (SecW55*)(h + 16);
    s32 i;
    for (i = 0; i < n; i++) {
        if (e->type == d) {
            s32 j;
            for (j = 0; j < e->cnt; j++) {
                PairW55* pr = &e->p[j];
                if (pr->a == b && pr->b == c) return pr->v;
            }
        }
        e = (SecW55*)&e->p[e->cnt];
    }
    return -1;
}
}

// ---- 2e34b0
struct Ref2e34b0 {
    u32 v;
    Ref2e34b0();
    void set(s32 x);
};
Ref2e34b0::Ref2e34b0() { v = 0; }
void Ref2e34b0::set(s32 x) { v = x; }
extern "C" u32 Ti__MapPathOpt__get_course_count(u8** p) {
    return (u32)((TiSeqFileHdr*)*p)->count;
}

// ---- 2e34d8 (src/anon/batch_w14.cpp)
namespace n2e34d8 {
extern "C" u8* Ti__MapPathOpt__get_course_info(u8** p, s32 n) {  // list_walk_stride12
    u8* q = *p;
    q += 16;
    if (n > 0) do {
        q += q[10] * 12 + 64;
    } while (--n);
    return q;
}
}

// ---- 2e3510
// ---- Ti path traps (0x2e3510-0x2e3ef0); the table is .data at 0x362f48.

struct FV2e3 {
    f32 x, y, z, w;
    FV2e3() {}
    ~FV2e3() {}
    FV2e3& operator=(const FV2e3& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct V3_2e3 { u32 a, b, c; };

extern "C" {
s32 YS__NPC__get_start_rtn_action(void*);
FV2e3 YS__OBJ__get_dir(void*);
FV2e3* YS__OBJ__get_pos(void*);
FV2e3 ys_obj_get_aim_pos(void*);
s32 YS__OBJ__set_path(void*, s32, void*);
s32 YS__OBJ__set_path_by_id(void*, s32);
void YS__OBJ__create_active_path(void*, void*);
s32 func_0018ac80(void*, s32);
void YS__NPC__set_option_flag(void*, s32);
void YS__NPC__set_time_param(void*, s32);
s32 func_0018b1b8(void*);
void YS__NPC__end_rtn_action(void*);
V3_2e3* YS__NPC__get_rtn_action(void*);
FV2e3 YS__NPC__get_rtn_action_dir(void*);
void* YS__UNIT_GROUP__Search(s32);
void func_002cb7a0(void*, s32, FV2e3*);
void func_002cb7c0(void*, void*, s32);
FV2e3 copy_vec4_result(void*, s32);
s32 Ti__Path__reverse_way(void*, FV2e3*);
FV2e3* func_002cb8b8(void*);
FV2e3* func_002cb8e0(void*);
FV2e3 Ti__Path__get_dir(void*, FV2e3*, const FV2e3&, f32, f32);
void func_002cbd08(void*, f32);
void func_002cbec0(void*, FV2e3*);
FV2e3 func_002cbed8(void*);
FV2e3 Ti__Path__get_current_dir(void*);
void Ti__Path__reset_leave_way(void*, void*, void*);
void Ti__Path__clear_active_path(void*);
void Ti__Path__reset_active_path(void*, void*, s32);
void Ti__MG_EHSidecar__current_move_to_prev_point(void);
void Ti__MG_EHSidecar__PlayPath(s32, s32);
s32 Ti__MG_EHSidecar__IsPointMoving(void);
}
s32 NPC_is_rtn_change_dir(void*) asm("_ZN2YS3NPC17is_rtn_change_dirEv");
extern "C" void Ti__MG_EHSidecar__current_move_to_next_point(void);
s32 MG_GetCurrentPoint(void) asm("_ZN2Ti12MG_EHSidecar15GetCurrentPointEv");

static FV2e3 s_vec;      // 0x1e2be20
static V3_2e3 s_v3;      // 0x1e2be30

#define TOBJ(bd) YS_BD_OBJ((bd)[0])
#define PATH(o) (*(u8**)&((U169Obj*)(o))->path)

namespace Ti {

void trap_get_start_rtn_action(BD_VALUE* bd) {
    bd[0].i = YS__NPC__get_start_rtn_action(TOBJ(bd));
}

// Path follow action: when the object has a path, stores the path direction at its position as the action result.
static void trap_2e3540(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (PATH(o)) {
        FV2e3* pos = YS__OBJ__get_pos(o);
        s_vec = Ti__Path__get_dir(PATH(o), pos, YS__OBJ__get_dir(o), bd[1].f, 1.0f);
        bd[0].p = &s_vec;
    }
}

}  // namespace Ti

extern "C" void Ti__trap_get_path_dir_r(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (PATH(o)) {
        FV2e3* pos = YS__OBJ__get_pos(o);
        s_vec = Ti__Path__get_dir(PATH(o), pos, YS__OBJ__get_dir(o), bd[1].f, bd[2].f);
        bd[0].p = &s_vec;
    }
}

namespace Ti {

// Script built-in: sets the path of a trap object toward its position.
void trap_set_path_way(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (PATH(o)) {
        FV2e3* pos = YS__OBJ__get_pos(o);
        u8* o1 = TOBJ(bd);
        u32 flag = bd[1].u;
        void* path = PATH(o1);
        func_002cb7a0(path, flag != 0, pos);
    }
}

// Script call: reverses the direction the object walks along its path, starting from its
// current position; 0 if it has no path.
void trap_reverse_path_way(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (PATH(o)) {
        FV2e3* pos = YS__OBJ__get_pos(o);
        bd[0].i = Ti__Path__reverse_way(PATH(TOBJ(bd)), pos);
    } else {
        bd[0].i = 0;
    }
}

static void trap_2e3750(BD_VALUE* bd) {
    YS__NPC__end_rtn_action(TOBJ(bd));
}

// Path action: returns the NPC's return action vector.
static void trap_2e3770(BD_VALUE* bd) {
    V3_2e3* r = YS__NPC__get_rtn_action(TOBJ(bd));
    s_v3 = *r;
    bd[0].p = &s_v3;
}

}  // namespace Ti

extern "C" void Ti__trap_get_rtn_action_dir(BD_VALUE* bd) {
    s_vec = YS__NPC__get_rtn_action_dir(TOBJ(bd));
    bd[0].p = &s_vec;
}

namespace Ti {

void trap_is_rtn_change_dir(BD_VALUE* bd) {
    bd[0].i = NPC_is_rtn_change_dir(TOBJ(bd));
}

}  // namespace Ti

extern "C" void Ti__trap_get_obj_head_pos(BD_VALUE* bd) {
    s_vec = ys_obj_get_aim_pos(TOBJ(bd));
    bd[0].p = &s_vec;
}

namespace Ti {

void trap_create_active_path(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    YS__OBJ__create_active_path(o, (void*)YS_BD_OBJ(bd[1]));
}

// Script call: if the object follows a path, returns the path direction at the target
// object's position into a shared vector.
static void trap_2e38b8(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o) && PATH(o)[135]) {
        u8* tgt = YS_BD_OBJ(bd[1]);
        FV2e3* pos = YS__OBJ__get_pos(tgt);
        s_vec = Ti__Path__get_dir(PATH(o), pos, YS__OBJ__get_dir(tgt), bd[2].f, 1.0f);
        bd[0].p = &s_vec;
    }
}

// Path action: moves the object's path current point forward by a distance.
void trap_forward_path_current_pointer(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o))
        func_002cbd08(PATH(o), bd[1].f);
}

// Path action: moves the object's path current point to the nearest point to its position.
void trap_reset_path_current_pointer(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o))
        func_002cbec0(PATH(o), YS__OBJ__get_pos(o));
}

}  // namespace Ti

extern "C" void Ti__trap_get_path_current_pos(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o)) {
        s_vec = func_002cbed8(PATH(o));
        bd[0].p = &s_vec;
    }
}

extern "C" void Ti__trap_get_path_current_dir(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o)) {
        s_vec = Ti__Path__get_current_dir(PATH(o));
        bd[0].p = &s_vec;
    }
}

namespace Ti {

void trap_is_end_rtn_action(BD_VALUE* bd) {
    bd[0].i = func_0018b1b8(TOBJ(bd));
}

// Path action: resets the object's active path when it has one.
void trap_reset_active_path(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o) && PATH(o)[135])
        Ti__Path__reset_active_path(PATH(o), o, 0);
}

// Path action: sets the object's path target point.
void trap_set_path_target_point(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o))
        func_002cb7c0(PATH(o), o, bd[1].i);
}

}  // namespace Ti

extern "C" void Ti__trap_get_path_point_pos(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o)) {
        s_vec = copy_vec4_result(PATH(o), bd[1].i);
        bd[0].p = &s_vec;
    }
}

namespace Ti {

// Path action: clears the object's active path when it has one.
void trap_clear_active_path(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o) && PATH(o)[135])
        Ti__Path__clear_active_path(PATH(o));
}

}  // namespace Ti

extern "C" void Ti__trap_reset_leave_way(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    void* t = (void*)YS_BD_OBJ(bd[1]);
    if (o && PATH(o) && t)
        Ti__Path__reset_leave_way(PATH(o), o, t);
}

namespace Ti {

void trap_check_rtn_option_flag(BD_VALUE* bd) {
    bd[0].i = func_0018ac80(TOBJ(bd), bd[1].i);
}

void trap_set_rtn_option_flag(BD_VALUE* bd) {
    YS__NPC__set_option_flag(TOBJ(bd), bd[1].i);
}

void trap_set_rtn_time_param(BD_VALUE* bd) {
    YS__NPC__set_time_param(TOBJ(bd), bd[1].i);
}

}  // namespace Ti

extern "C" void Ti__trap_get_path_first_point_pos(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o)) {
        s_vec = *func_002cb8b8(PATH(o));
        bd[0].p = &s_vec;
    }
}

extern "C" void Ti__trap_get_path_last_point_pos(BD_VALUE* bd) {
    u8* o = TOBJ(bd);
    if (o && PATH(o)) {
        s_vec = *func_002cb8e0(PATH(o));
        bd[0].p = &s_vec;
    }
}

namespace Ti {

void trap_set_path_by_id(BD_VALUE* bd) {
    bd[0].i = YS__OBJ__set_path_by_id(TOBJ(bd), bd[1].i);
}

// Path action: sets the object's path from a unit group found by id; the result is 0 when not found.
void trap_set_path_by_group(BD_VALUE* bd) {
    void* g = YS__UNIT_GROUP__Search(bd[1].i & 0xfffeffff);
    if (g)
        bd[0].i = YS__OBJ__set_path(TOBJ(bd), -1, g);
    else
        bd[0].i = 0;
}

static void trap_2e3e38(BD_VALUE* bd) {
    *(u32*)&((YsNpc*)TOBJ(bd))->talk_partner = (u32)YS_BD_OBJ(bd[1]);
}

void trap_eh22_path_move_before(BD_VALUE* bd) {
    Ti__MG_EHSidecar__current_move_to_next_point();
}

static void trap_2e3e68(BD_VALUE* bd) {
    Ti__MG_EHSidecar__current_move_to_prev_point();
}

static void trap_2e3e80(BD_VALUE* bd) {
    bd[0].i = Ti__MG_EHSidecar__IsPointMoving();
}

void trap_eh22_path_get_point(BD_VALUE* bd) {
    bd[0].i = MG_GetCurrentPoint();
}

void trap_eh22_path_play(BD_VALUE* bd) {
    Ti__MG_EHSidecar__PlayPath(bd[1].i, bd[2].i != 0);
}

struct TRAP { void (*fn)(BD_VALUE*); u32 flags; };

}  // namespace Ti

extern "C" {
Ti::TRAP ti_path_trap_table[35] = {
    { Ti::trap_get_start_rtn_action, 0x40000001 },
    { Ti::trap_set_path_way, 2 },
    { Ti::trap_reverse_path_way, 0x40000001 },
    { Ti::trap_2e3540, 0x40000002 },
    { Ti::trap_2e3750, 1 },
    { Ti::trap_2e3770, 0x40000001 },
    { Ti__trap_get_rtn_action_dir, 0x40000001 },
    { Ti::trap_is_rtn_change_dir, 0x40000001 },
    { Ti::trap_create_active_path, 2 },
    { Ti::trap_2e38b8, 0x40000003 },
    { Ti::trap_forward_path_current_pointer, 2 },
    { Ti::trap_is_end_rtn_action, 0x40000001 },
    { Ti::trap_reset_active_path, 1 },
    { Ti::trap_set_path_target_point, 2 },
    { Ti__trap_get_path_point_pos, 0x40000002 },
    { Ti::trap_clear_active_path, 1 },
    { Ti__trap_reset_leave_way, 2 },
    { Ti::trap_check_rtn_option_flag, 0x40000002 },
    { Ti::trap_reset_path_current_pointer, 1 },
    { Ti__trap_get_path_current_pos, 0x40000001 },
    { Ti__trap_get_path_current_dir, 0x40000001 },
    { Ti__trap_get_path_first_point_pos, 0x40000001 },
    { Ti__trap_get_path_last_point_pos, 0x40000001 },
    { Ti::trap_set_path_by_id, 0x40000002 },
    { Ti::trap_set_path_by_group, 0x40000002 },
    { Ti__trap_get_path_dir_r, 0x40000003 },
    { Ti::trap_2e3e38, 2 },
    { Ti::trap_set_rtn_option_flag, 2 },
    { Ti::trap_eh22_path_move_before, 1 },
    { Ti::trap_2e3e68, 1 },
    { Ti::trap_2e3e80, 0x40000001 },
    { Ti::trap_eh22_path_get_point, 0x40000001 },
    { Ti::trap_eh22_path_play, 3 },
    { Ti::trap_set_rtn_time_param, 2 },
    { Ti__trap_get_obj_head_pos, 0x40000001 },
};
}
