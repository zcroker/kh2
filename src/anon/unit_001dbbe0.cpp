/*
 * System overview: crowd effect members (YS::CROWDEFFECT).
 * What it does in the game: the member constructor sets its run callback, position and source crowd
 *   data; appear_obj makes one crowd member appear at the effect position (with a height offset)
 *   facing a direction and links it to the effect; is_culling says whether a point is outside the
 *   view (box test); PreExec and run_callback run each member.
 * Globals: ys_player, rand_state, dk_vsync_func_frame_time.
 */
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));

namespace kn {
// 128-bit vector copy through $8, as the VU0 library's inline copy does.
static inline void CopyVector(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}

struct FVector {
    f32 x, y, z, w;
    FVector() {}
    FVector(f32 ax, f32 ay, f32 az, f32 aw) { x = ax; y = ay; z = az; w = aw; }
    ~FVector() {}
    FVector& operator=(const FVector& o) {
        if (this != &o) CopyVector(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
}  // namespace kn

static inline kn::FVector operator+(const kn::FVector& a, const kn::FVector& b) {
    kn::FVector r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}

namespace dk {
struct Aabbox {
    kn::FVector lo, hi;
    Aabbox(const kn::FVector& a, const kn::FVector& b);
};
}  // namespace dk

extern "C" {
void obj_init_from_src(void*, u32, const kn::FVector*, s32 (*)(void*));
u32 YS__OBJ__is_exist(u32);
kn::FVector* YS__OBJ__get_pos(u32);  // obj_get_attach_or_alt
void YS__BG__IsCulling(dk::Aabbox*);
f32 func_002f8ad0(f32, f32);
u8* YS__OBJENTRY__Appear(u32, kn::FVector*, f32);
void func_0016c018(u8*, s32, u32);
}
extern u32 ys_player;
extern f32 dk_vsync_func_frame_time;  // frame time
extern u32 rand_state;  // random seed

static kn::FVector ys_crowdeffect_player_pos;
f32 D_00352ad0 = 0.0f;

struct Owner1dbc58 {
    u8 f0;
    u8 pad1[4];
};

struct Obj1dbc58 {
    u8 base[20];
    u8 f20;          // 20
    u8 f21;
    s8 f22;          // 22
    u8 pad23[25];
    kn::FVector pos; // 48
    u8 pad64[16];
    u8 f80, f81;     // 80
    u8 pad82[2];
    void (*f84)(Obj1dbc58*);  // 84
    u32 f88;         // 88
    u8* f92;         // 92
    Obj1dbc58(u32 a1, const kn::FVector& p, u8* d);
};

extern "C" s32 YS__CROWDEFFECT__run_callback(Obj1dbc58*);

// Crowd effect member constructor: sets its run callback, position and the crowd data it
// came from.
Obj1dbc58::Obj1dbc58(u32 a1, const kn::FVector& p, u8* d) {
    obj_init_from_src(this, a1, &p, (s32 (*)(void*))YS__CROWDEFFECT__run_callback);
    kn::CopyVector(&pos, &p);
    f80 = 0;
    f92 = d;
    f22 = -1;
    f81 = 0;
    f84 = 0;
    f88 = 0;
    f20 = *d;
}

extern "C" {

void YS__CROWDEFFECT__PreExec(void) {
    if (YS__OBJ__is_exist(ys_player)) ys_crowdeffect_player_pos = *YS__OBJ__get_pos(ys_player);
    D_00352ad0 -= dk_vsync_func_frame_time;
}

s32 YS__CROWDEFFECT__run_callback(Obj1dbc58* o) {
    if (o->f84) o->f84(o);
    return 1;
}

// Returns whether a crowd effect point is outside the view (tests a box around it).
void YS__CROWDEFFECT__is_culling(const kn::FVector& p) {
    static const kn::FVector lo(-256.0f, -512.0f, -256.0f, 0.0f);
    static const kn::FVector hi(256.0f, 0.0f, 256.0f, 0.0f);
    dk::Aabbox box(p + lo, p + hi);
    YS__BG__IsCulling(&box);
}

static inline u32 Rand() { rand_state *= 0x10dcd; return rand_state; }
static inline f32 Rand1() { return (f32)Rand() * 2.3283064365386963e-10f; }
static inline f32 RandR(f32 lo, f32 w) { return lo + Rand1() * w; }

struct CrowdEntryV { u32 f_0; u32 obj_entry; f32 y_ofs; };
// Crowd effect: makes one crowd member appear at the effect position (with height
// offset) facing `dir` and links it to the effect.
u8* YS__CROWDEFFECT__appear_obj(Obj1dbc58* o, kn::FVector* dir) {
    kn::FVector t;
    t = *(kn::FVector*)o;
    t.y += ((CrowdEntryV*)o->f92)->y_ofs;
    f32 h = func_002f8ad0(dir->x, dir->z);
    u8* r = YS__OBJENTRY__Appear(((CrowdEntryV*)o->f92)->obj_entry, &t, h);
    if (r) {
        func_0016c018(r, 1, o->f88);
        D_00352ad0 = RandR(8.0f, 22.0f);
    }
    return r;
}

}
