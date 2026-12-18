/*
 * System overview: the last part of the background object system (dk::BgObj); the first part is
 *   src/harata/libdk/bgobj.cpp.
 * What it does in the game: relights all background objects (VU0 light set-up as in the
 *   constructor), lights the floor-lit ones from the colour of the polygon under them, applies a
 *   colour, show flag or animation speed to every object, and dk::BgObj::init keeps the allocator
 *   and map file and starts the object tasks for the mode; the static init sets up the lists.
 * Connections: the map file loader and the map polygon colour lookup.
 */
// dk::BgObj, last part (0x1610c0-0x1614a8; bgobj.cpp has the first part up to 0x1610c0): the re-light
// loop over all objects (VU0 light set-up as in the ctor), colour, show flag, animation speed for every object, dk::BgObj::init (allocator, map file, the tasks), and
// the object lists with the file's static init.
#include "../common/types.h"

// ---- the object lists (the static init clears them)
struct BgList { void* head; void* tail; BgList() { tail = 0; head = 0; } };

static s32 dk_bgobj_task_manager asm("dk_bgobj_task_manager");     // the draw task group
static BgList dk_bgobj_list asm("dk_bgobj_list");  // all objects (link at +128)
static BgList dk_bgobj_draw_list asm("dk_bgobj_draw_list");  // the draw list (link at +132)
static BgList dk_bgobj_destroy_list asm("dk_bgobj_destroy_list");  // objects to destroy (link at +128)
extern u8 bgobj_global_flag asm("bgobj_global_flag");

// ---- 001610c0 gap: re-light every object flagged 2 (light colour at its position, alpha 128)
namespace g001610c0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Light {
    QWord dir;
    QWord neg;
    u8 rgb[4];
    u32 mask;
    u32 a, b, c;
    u8 d;
    Light() { mask = 0xffff; a = 0; b = 0; c = 0; d = 0; }
};
#define LIGHT_INIT(l) do { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(&(l).dir) : "memory"); \
    asm volatile("lqc2 $vf4, 0(%1)\n\tvsub.xyz $vf5, $vf0, $vf4\n\tsqc2 $vf5, 0(%0)" : : "r"(&(l).neg), "r"(&(l).dir) : "memory"); } while (0)
struct Col { u8 r, g, b, a; };
struct Obj {
    u8 pad0[80];
    QWord pos;      // 80
    u8 pad96[32];
    Obj* next;      // 128
    u8 pad132[288];
    Col color;      // 420
    u32 f424, f428; // 424
    u8 pad432[248];
    u8 lit[4];      // 680
};
extern Obj* dk_bgobj_list asm("dk_bgobj_list");
void dk__Octree__getOnPolygonInfo_2(QWord*, Light*) asm("dk__Octree__getOnPolygonInfo_2");
static inline Obj* next_obj(Obj* n) {
    if (!n) return dk_bgobj_list;
    return n->next;
}
static inline void SetColor(Col* c, u8 r, u8 g, u8 b, u8 a) { c->r = r; c->g = g; c->b = b; c->a = a; }
// Lights the background objects that use floor lighting: reads the color of the polygon
// under each and stores it.
void func_001610c0(void) asm("func_001610c0");
void func_001610c0(void) {
    Obj* o = 0;
    while ((o = next_obj(o))) {
        if (!(o->f428 & 2)) continue;
        Light l; LIGHT_INIT(l);
        dk__Octree__getOnPolygonInfo_2(&o->pos, &l);
        SetColor(&o->color, l.rgb[0], l.rgb[1], l.rgb[2], 128);
        o->lit[0] = o->color.r;
        o->lit[1] = o->color.g;
        o->lit[2] = o->color.b;
    }
}
#undef QCOPY
#undef LIGHT_INIT
}  // namespace g001610c0

namespace w64 {
extern u8* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__setColor(u8*, u8, u8, u8) asm("dk__BgObj__setColor");
static inline u8* next_611a8(u8* n) {
    if (!n) return dk_bgobj_list;
    return *(u8**)(n + 128);
}
// Applies dk__BgObj__setColor to every node of the list.
void dk__BgObj__setColorAll(u8 a, u8 b, u8 c) asm("dk__BgObj__setColorAll");
void dk__BgObj__setColorAll(u8 a, u8 b, u8 c) {
    u8* n = 0;
    while ((n = next_611a8(n))) dk__BgObj__setColor(n, a, b, c);
}
}

namespace flag {
void bgobj_global_flag_clear(u32 a0, u32 a1, u32 a2, u32 a3) asm("bgobj_global_flag_clear");
void bgobj_global_flag_clear(u32 a0, u32 a1, u32 a2, u32 a3) { bgobj_global_flag = 0; }
void bgobj_global_flag_set(void) asm("bgobj_global_flag_set");
void bgobj_global_flag_set(void) { bgobj_global_flag = 1; }
}

namespace w49 {
struct Node161248 { u8 pad[128]; Node161248* next; };
extern Node161248* dk_bgobj_list asm("dk_bgobj_list");
void dk__BgObj__setAnimationSpeedRatio(Node161248*, u32, f32) asm("dk__BgObj__setAnimationSpeedRatio");
static inline Node161248* next161248(Node161248* n) {
    if (!n) return dk_bgobj_list;
    return n->next;
}
void dk__BgObj__setAnimationSpeedRatioAll(f32 x, u32 a) asm("dk__BgObj__setAnimationSpeedRatioAll");
void dk__BgObj__setAnimationSpeedRatioAll(f32 x, u32 a) {
    Node161248* n = 0;
    while ((n = next161248(n)) != 0) dk__BgObj__setAnimationSpeedRatio(n, a, x);
}
}

namespace w1578 {
struct W1578Mode { s32 pad; s32 id; };
struct W1578Task { u8 pad[0x30]; s32 fn; };
typedef void (*W1578TaskFn)(W1578Task*);
W1578Mode* W1578_getFieldMode(void) asm("_Z12getFieldModev");
W1578Mode* W1578_getGumiBattleMode(void) asm("_Z17getGumiBattleModev");
void GAME_MODE__getExecMode(W1578Mode**) asm("GAME_MODE__getExecMode");
void bgobj_global_flag_clear(void) asm("bgobj_global_flag_clear");
W1578Task* W1578_FIELD_CreateTask(s32, s32, W1578TaskFn) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
W1578Task* W1578_TM_create_task(s32, s32, s32, W1578TaskFn) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
s32 TASK_MANAGER__allocTask(s32) asm("TASK_MANAGER__allocTask");
void dk__BgObj__drawList(W1578Task*) asm("dk__BgObj__drawList");
void func_00160b88(W1578Task*) asm("func_00160b88");
void func_00160bb8(W1578Task*) asm("func_00160bb8");
void dk__BgObj__reapStopped(W1578Task*) asm("dk__BgObj__reapStopped");
void func_00160cf0(W1578Task*) asm("func_00160cf0");
extern s32 dk_bgobj_allocator asm("dk_bgobj_allocator");
extern s32 dk_bgobj_map_file asm("dk_bgobj_map_file");
extern s32 dk_bgobj_task_manager asm("dk_bgobj_task_manager");
// dk::BgObj::init(ALLOCATOR*, MapFile*): keep both and start the object tasks for this mode.
void dk__BgObj__init(s32 a0, s32 a1) asm("dk__BgObj__init");
void dk__BgObj__init(s32 a0, s32 a1) {
    dk_bgobj_map_file = a1;
    dk_bgobj_allocator = a0;
    bgobj_global_flag_clear();
    W1578Mode* f = W1578_getFieldMode();
    W1578Mode* g = W1578_getGumiBattleMode();
    W1578Mode* cur;
    GAME_MODE__getExecMode(&cur);
    W1578Mode* c = cur;
    if (c == f) {
        *(s32*)&W1578_FIELD_CreateTask(1, 28000, func_00160b88)->fn = (s32)func_00160bb8;
        *(s32*)&W1578_FIELD_CreateTask(1, 0x16378, dk__BgObj__reapStopped)->fn = (s32)func_00160cf0;
        s32 t = TASK_MANAGER__allocTask(dk_bgobj_allocator);
        dk_bgobj_task_manager = t;
        W1578_TM_create_task(t, 0, 28000, dk__BgObj__drawList);
    } else if (c == g) {
        *(s32*)&W1578_TM_create_task(g->id, 0, 0xabe0, func_00160b88)->fn = (s32)func_00160bb8;
        *(s32*)&W1578_TM_create_task(g->id, 0, 0x11558, dk__BgObj__reapStopped)->fn = (s32)func_00160cf0;
        s32 t = TASK_MANAGER__allocTask(dk_bgobj_allocator);
        dk_bgobj_task_manager = t;
        W1578_TM_create_task(t, 0, 0xabe0, dk__BgObj__drawList);
    }
}
}
