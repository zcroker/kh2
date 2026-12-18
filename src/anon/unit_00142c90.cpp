/*
 * System overview: the map octree (dk::Octree).
 * What it does in the game: the room geometry is stored in an octree; this code builds it from the
 * map file, answers polygon, plane, vertex and attribute queries, intersects lines (camera, map
 * kinds, foot prints), culls objects with the occlusion frustum, hides or shows the sky and
 * enables or disables map groups.
 * Main class: dk::Octree (create, static_init, getPolygon/getPlane/getVertex/getAttr,
 * getOnPolygonInfo, intersectLine/intersectLineCamera/intersectLineMapKind/intersectFootPrint,
 * collisionToMap, buildOcclusionFrustum, isCulled, insertDrawObject/findDrawObject,
 * enable/disableGroup, show/hide/forceHideSky, setColor/getColorInfo, getDanglePoint).
 * Globals: dk_octree_coll_file and dk_octree_draw_file (near 0x348808-0x348818).
 * Connections: dk::MapFile (map model, texture, occlusion, light addresses), dk::MapColor,
 * dk::ObjOcc and dk::OctCollFile collision, LIGHTSET.
 */
// Linked unit 0x142c90-0x144450 (dk::Octree side: globals at 0x348800, array 0x348830 with its static
// init 0x1443c0 and I/D stubs). Flags: -G0 -fno-strict-aliasing.
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../harata/libdk/octfile.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/octfile_obj.h"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// ---- 00142c90 from src/anon/batch_w1677_nsa.cpp
struct W1677ResVtbl { void* fn[10]; };
struct W1677Res { W1677ResVtbl* vt; };
struct W1677Model {
    s32 handle;                                             
    W1677Res* res;              
    u8 pad08[8];
    u8 work[0x40];                                       
    union {
        u8 sub50[0x24];         // 0x50
        struct {
            u8 pad_0x50[4];
            u8 color[3];        // 0x54 r, g, b (dk__Octree__setColor)
        };
    };
    void* tex;                  
    u8 pad78[0x10];
    s32 heap;                   
    u8 flag;                    // 0x8c
};
typedef char check_W1677Model_color[(offsetof(W1677Model, color) == 0x54) ? 1 : -1];
typedef char check_W1677Model_flag[(offsetof(W1677Model, flag) == 0x8c) ? 1 : -1];

namespace n00142c90 {
extern void* dk_octree_draw_file asm("dk_octree_draw_file");
extern void* dk_octree_coll_file asm("dk_octree_coll_file");
extern void* dk_octree_och_file asm("dk_octree_och_file");
extern void* dk_octree_ocl_file asm("dk_octree_ocl_file");
extern void* dk_octree_owa_file asm("dk_octree_owa_file");
extern void* dk_octree_mon_file asm("dk_octree_mon_file");
extern W1677Model* dk_octree_model asm("dk_octree_model");
extern u8 D_0034881c asm("D_0034881c");
extern u8 dk_octree_force_hide_sky asm("dk_octree_force_hide_sky");
void* func_001063c0(s32 size, s32 heap) asm("func_001063c0");
void kn__DrawParam__DrawParam(void*) asm("kn__DrawParam__DrawParam");
void fmatrix_set_identity(void*) asm("fmatrix_set_identity");
void kn__ModelObj__setChunkList(s32, void*) asm("kn__ModelObj__setChunkList");
void kn__ModelObj__startAnimation(s32, s32, s32, s32) asm("kn__ModelObj__startAnimation");
void kn__ModelObj__setDefaultTexanm(s32, s32) asm("kn__ModelObj__setDefaultTexanm");
void dk__OctCollFile__setup(void*, s32, u64) asm("dk__OctCollFile__setup");
void dk__OctCollFile__createPolygonSe(void*) asm("dk__OctCollFile__createPolygonSe");
void dk__Octree__resetSkipAll(void) asm("dk__Octree__resetSkipAll");
void dk__Octree__wallClipOn(void) asm("dk__Octree__wallClipOn");
void dk__OctDrawFile__OctDrawFile(void*, s32, u8, u64) asm("dk__OctDrawFile__OctDrawFile");
W1677Res* dk__MapFile__getMapModelAddress(void*) asm("dk__MapFile__getMapModelAddress");
void* dk__MapFile__getMapTexAddress(void*) asm("dk__MapFile__getMapTexAddress");
s32 dk__MapFile__getOcdAddress(void*) asm("dk__MapFile__getOcdAddress");
s32 dk__MapFile__getOccAddress(void*) asm("dk__MapFile__getOccAddress");
s32 dk__MapFile__getOchAddress(void*) asm("dk__MapFile__getOchAddress");
s32 dk__MapFile__getOclAddress(void*) asm("dk__MapFile__getOclAddress");
s32 dk__MapFile__getOwaAddress(void*) asm("dk__MapFile__getOwaAddress");
s32 dk__MapFile__getMonAddress(void*) asm("dk__MapFile__getMonAddress");
s32 dk__MapFile__getPointLightAddress(void*) asm("dk__MapFile__getPointLightAddress");
s32 dk__MapFile__getPlxAddress(void*) asm("dk__MapFile__getPlxAddress");
void dk__POLYGONSE__init(void) asm("dk__POLYGONSE__init");
void pointlight_init(s32, u64, s32) asm("pointlight_init");
void dk__MapColor__init(void) asm("dk__MapColor__init");
void dk__MapColor__setup(s32) asm("dk__MapColor__setup");
// Creates the room octree: sets up wall clipping, then reads the octree, map model and
// texture blocks from the map file and builds the draw file and model object for them in
// heap `heap`.
void dk__Octree__create(void* setup, s32 heap, u8 flag, u64 mask) asm("dk__Octree__create");
void dk__Octree__create(void* setup, s32 heap, u8 flag, u64 mask) {
    D_0034881c = flag;
    dk_octree_force_hide_sky = 0;
    dk__Octree__wallClipOn();
    dk__Octree__resetSkipAll();

    void* p = func_001063c0(0x5380, heap);
    dk__OctDrawFile__OctDrawFile(p, dk__MapFile__getOcdAddress(setup), flag, mask);
    dk_octree_draw_file = p;

    W1677Model* m = (W1677Model*)func_001063c0(0x90, heap);
    W1677Res* res = dk__MapFile__getMapModelAddress(setup);
    u8* work = m->work;
    void* tex = dk__MapFile__getMapTexAddress(setup);
    m->res = res;
    kn__DrawParam__DrawParam(m->sub50);
    m->heap = heap;
    m->handle = ((s32 (*)(W1677Res*, s32))m->res->vt->fn[9])(m->res, heap);
    if (tex) {
        m->tex = tex;
        kn__ModelObj__setChunkList(m->handle, tex);
    }
    fmatrix_set_identity(work);
    kn__ModelObj__setDefaultTexanm(m->handle, 0);
    kn__ModelObj__startAnimation(m->handle, 2, 0, 0);
    m->flag = 0;
    dk_octree_model = m;

    void* q;
    dk__POLYGONSE__init();
    if (dk__MapFile__getOccAddress(setup)) {
        q = func_001063c0(0xe0, heap);
        dk__OctCollFile__setup(q, dk__MapFile__getOccAddress(setup), mask);
        dk_octree_coll_file = q;
        dk__OctCollFile__createPolygonSe(q);
    }
    if (dk__MapFile__getOchAddress(setup)) {
        q = func_001063c0(0xe0, heap);
        dk__OctCollFile__setup(q, dk__MapFile__getOchAddress(setup), mask);
        dk_octree_och_file = q;
    }
    if (dk__MapFile__getOclAddress(setup)) {
        q = func_001063c0(0xe0, heap);
        dk__OctCollFile__setup(q, dk__MapFile__getOclAddress(setup), mask);
        dk_octree_ocl_file = q;
    }
    if (dk__MapFile__getOwaAddress(setup)) {
        q = func_001063c0(0xe0, heap);
        dk__OctCollFile__setup(q, dk__MapFile__getOwaAddress(setup), mask);
        dk_octree_owa_file = q;
    }
    if (dk__MapFile__getMonAddress(setup)) {
        q = func_001063c0(0xe0, heap);
        dk__OctCollFile__setup(q, dk__MapFile__getMonAddress(setup), mask);
        dk_octree_mon_file = q;
    }
    dk__MapColor__init();
    if (dk__MapFile__getPlxAddress(setup)) dk__MapColor__setup(dk__MapFile__getPlxAddress(setup));
    pointlight_init(dk__MapFile__getPointLightAddress(setup), mask, heap);
}
}  // namespace n00142c90

// ---- 00142f50 from src/anon/batch_wcx2.cpp
// shared by the functions below (was copied into each namespace)
struct VecD;
struct NoTail;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct NoTail { ~NoTail() {} };

namespace n00142f50 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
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
struct VB30 {
    f32 x, y, z, w;
    VB30& operator=(const VB30& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB30 operator-(const VB30& b) const
    {
        VB30 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct VObj5 { void** vt; };
struct Snd5 { u32 a; VObj5* dev; u8 pad[128]; u32 h; };
extern void* dk_octree_mon_file asm("dk_octree_mon_file");
extern void* dk_octree_owa_file asm("dk_octree_owa_file");
extern void* dk_octree_ocl_file asm("dk_octree_ocl_file");
extern void* dk_octree_och_file asm("dk_octree_och_file");
extern Snd5* dk_octree_model asm("dk_octree_model");
extern void* dk_octree_coll_file asm("dk_octree_coll_file");
extern u8* dk_octree_draw_file asm("dk_octree_draw_file");
void dk__POLYGONSE__destroy(void) asm("dk__POLYGONSE__destroy");
void pointlight_exit(void) asm("pointlight_exit");
void func_00106420(void*) asm("func_00106420");
void dk__OctDrawFile__dtor(u8*) asm("dk__OctDrawFile__dtor");
// Frees the map octree data: polygon sounds, point lights, the map files, the model and
// the collision and draw files.
void dk__Octree__destroy(void) asm("dk__Octree__destroy");
void dk__Octree__destroy(void)
{
    dk__POLYGONSE__destroy();
    pointlight_exit();
    if (dk_octree_mon_file) { func_00106420(dk_octree_mon_file); dk_octree_mon_file = 0; }
    if (dk_octree_owa_file) { func_00106420(dk_octree_owa_file); dk_octree_owa_file = 0; }
    if (dk_octree_ocl_file) { func_00106420(dk_octree_ocl_file); dk_octree_ocl_file = 0; }
    if (dk_octree_och_file) { func_00106420(dk_octree_och_file); dk_octree_och_file = 0; }
    if (dk_octree_model) {
        Snd5* s = dk_octree_model;
        ((void (*)(VObj5*, u32, u32))s->dev->vt[10])(s->dev, s->h, s->a);
        func_00106420(s);
        dk_octree_model = 0;
    }
    if (dk_octree_coll_file) { func_00106420(dk_octree_coll_file); dk_octree_coll_file = 0; }
    u8* o = dk_octree_draw_file;
    if (o) {
        dk__OctDrawFile__dtor(o);
        func_00106420(o);
        dk_octree_draw_file = 0;
    }
}
}  // namespace n00142f50

// ---- 00143060 from src/anon/auto80_199_queue.cpp
namespace n00143060 {
// Turns off map group `a0` in the map draw data and in every loaded map file (collision,
// sound and other parts).
void dk__Octree__disableGroup(u32 a0) asm("_Z24dk__Octree__disableGroupj");
void dk__Octree__disableGroup(u32 a0) {
    u32 groupId = a0 & 0xFF;

    dk__OctDrawFile__deactivateId(dk_octree_draw_file, groupId);

    if (dk_octree_mon_file != 0) {
        clear_records_by_index(dk_octree_mon_file, groupId);                           
    }
    if (dk_octree_coll_file != 0) {
        clear_records_by_index(dk_octree_coll_file, groupId);                           
    }
    if (dk_octree_owa_file != 0) {
        clear_records_by_index(dk_octree_owa_file, groupId);                           
    }
    if (dk_octree_ocl_file != 0) {
        clear_records_by_index(dk_octree_ocl_file, groupId);                           
    }
    if (dk_octree_och_file != 0) {
        clear_records_by_index(dk_octree_och_file, groupId);                           
    }
}
}  // namespace n00143060

// ---- 00143110 from src/anon/auto80_199_queue.cpp
namespace n00143110 {
// Turns on map group `a0` in the map draw data and in every loaded map file (collision,
// sound and other parts).
void dk__Octree__enableGroup(u32 a0) asm("_Z23dk__Octree__enableGroupj");
void dk__Octree__enableGroup(u32 a0) {
    u32 groupId = a0 & 0xFF;

    array_find_byte(dk_octree_draw_file, groupId);

    if (dk_octree_mon_file != 0) {
        mark_records_by_index(dk_octree_mon_file, groupId);                          
    }
    if (dk_octree_coll_file != 0) {
        mark_records_by_index(dk_octree_coll_file, groupId);                          
    }
    if (dk_octree_owa_file != 0) {
        mark_records_by_index(dk_octree_owa_file, groupId);                          
    }
    if (dk_octree_ocl_file != 0) {
        mark_records_by_index(dk_octree_ocl_file, groupId);                          
    }
    if (dk_octree_och_file != 0) {
        mark_records_by_index(dk_octree_och_file, groupId);                          
    }
}
}  // namespace n00143110

// ---- 001431c0 from src/anon/tiny.cpp
namespace n001431c0 {
extern u32 dk_octree_model asm("dk_octree_model");
void dk__Octree__clearFlag140(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24dk__Octree__clearFlag140jjjj");
void dk__Octree__clearFlag140(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    *(u8*)((u32)dk_octree_model + (140)) = 0;
}
}  // namespace n001431c0

// ---- 001431d0 from src/anon/batch_w1666.cpp
namespace n001431d0 {
extern u8* dk_octree_model asm("dk_octree_model");
void dk__Octree__setFlag140(void) asm("dk__Octree__setFlag140");
void dk__Octree__setFlag140(void) { dk_octree_model[140] = 1; }
}  // namespace n001431d0

// ---- 001431e8 from src/anon/tiny_wrappers_imp.cpp
namespace n001431e8 {
extern u32 dk_octree_draw_file asm("dk_octree_draw_file");
u32 dk__Octree__showSky(u32, u32, u32, u32) asm("_Z19dk__Octree__showSkyjjjj");
u32 dk__OctDrawFile__showSky(u32, u32, u32, u32) asm("_Z24dk__OctDrawFile__showSkyjjjj");
u32 dk__Octree__showSky(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__Octree__showSkyjjjj");
u32 dk__Octree__showSky(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r4 = dk_octree_draw_file;
    return dk__OctDrawFile__showSky(r4, r5, r6, r7);
}
}  // namespace n001431e8

// ---- 00143208 from src/anon/tiny_wrappers_imp.cpp
namespace n00143208 {
extern u32 dk_octree_draw_file asm("dk_octree_draw_file");
u32 dk__Octree__hideSky(u32, u32, u32, u32) asm("_Z19dk__Octree__hideSkyjjjj");
u32 dk__OctDrawFile__hideSky(u32, u32, u32, u32) asm("_Z24dk__OctDrawFile__hideSkyjjjj");
u32 dk__Octree__hideSky(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__Octree__hideSkyjjjj");
u32 dk__Octree__hideSky(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r4 = dk_octree_draw_file;
    return dk__OctDrawFile__hideSky(r4, r5, r6, r7);
}
}  // namespace n00143208

// ---- 00143228 from src/anon/tiny_wrappers_imp.cpp
namespace n00143228 {
extern u8 dk_octree_force_hide_sky[] asm("dk_octree_force_hide_sky");
u32 dk__Octree__hideSky(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__Octree__hideSkyjjjj");
// Forces the sky to stay hidden (sets the force flag) and then hides the sky.
u32 dk__Octree__forceHideSky(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24dk__Octree__forceHideSkyjjjj");
u32 dk__Octree__forceHideSky(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r14 = (u32)((s32)0u + (1));
    dk_octree_force_hide_sky[0] = (u8)r14;
    return dk__Octree__hideSky(r4, r5, r6, r7);
}
}  // namespace n00143228

// ---- 00143248 from src/anon/tiny_wrappers_imp.cpp
namespace n00143248 {
extern u8 dk_octree_force_hide_sky[] asm("dk_octree_force_hide_sky");
u32 dk__Octree__showSky(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__Octree__showSkyjjjj");
// Lets the sky show again and shows it.
u32 dk__Octree__releaseHideSky(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26dk__Octree__releaseHideSkyjjjj");
u32 dk__Octree__releaseHideSky(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    dk_octree_force_hide_sky[0] = (u8)0u;
    return dk__Octree__showSky(r4, r5, r6, r7);
}
}  // namespace n00143248

// ---- 00143268 from src/anon/tiny.cpp
namespace n00143268 {
extern u32 dk_octree_skip_all asm("dk_octree_skip_all");
void dk__Octree__setSkipAll(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__Octree__setSkipAlljjjj");
void dk__Octree__setSkipAll(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&dk_octree_skip_all = (u8)v;
}
}  // namespace n00143268

// ---- 00143278 from src/anon/tiny.cpp
namespace n00143278 {
extern u8 dk_octree_force_hide_sky[] asm("dk_octree_force_hide_sky");
void dk__Octree__resetSkipAll(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24dk__Octree__resetSkipAlljjjj");
void dk__Octree__resetSkipAll(u32 a0, u32 a1, u32 a2, u32 a3) {
    dk_octree_force_hide_sky[1] = (u8)0;
}
}  // namespace n00143278

// ---- 00143288: unwritten gap getter (byte flag at 0x34881f)
namespace n00143288 {
extern u8 dk_octree_wall_clip[] asm("dk_octree_wall_clip");
u32 func_00143288(void) asm("func_00143288");
u32 func_00143288(void) {
    return dk_octree_wall_clip[0];
}
}  // namespace n00143288

// ---- 00143298 from src/anon/tiny.cpp
namespace n00143298 {
extern u32 dk_octree_wall_clip asm("dk_octree_wall_clip");
void dk__Octree__wallClipOn(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__Octree__wallClipOnjjjj");
void dk__Octree__wallClipOn(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&dk_octree_wall_clip = (u8)v;
}
}  // namespace n00143298

// ---- 001432a8 from src/anon/tiny.cpp
namespace n001432a8 {
extern u8 dk_octree_wall_clip[] asm("dk_octree_wall_clip");
void dk__Octree__wallClipOff(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23dk__Octree__wallClipOffjjjj");
void dk__Octree__wallClipOff(u32 a0, u32 a1, u32 a2, u32 a3) {
    dk_octree_wall_clip[0] = (u8)0;
}
}  // namespace n001432a8

// ---- 001432b8: unwritten gap setters/getter of the byte at +1913 of the object at 0x348800
namespace n001432b8 {
extern u8* dk_octree_draw_file asm("dk_octree_draw_file");
void func_001432b8(void) asm("func_001432b8");
void func_001432b8(void) { dk_octree_draw_file[1913] = 1; }
void func_001432d0(void) asm("func_001432d0");
void func_001432d0(void) { dk_octree_draw_file[1913] = 0; }
u8 func_001432e0(void) asm("func_001432e0");
u8 func_001432e0(void) { return dk_octree_draw_file[1913]; }
}  // namespace n001432b8

// ---- 001432f0 from src/anon/tiny_auto80_solver.cpp
namespace n001432f0 {
extern u32 dk_octree_model asm("dk_octree_model");
void dk__Octree__setColor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z20dk__Octree__setColorjjjjjjjj");
void dk__Octree__setColor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    W1677Model* p = (W1677Model*)dk_octree_model;
    a0 &= 0xff;
    a1 &= 0xff;
    a2 &= 0xff;
    p->color[0] = a0;
    p->color[1] = a1;
    p->color[2] = a2;
}
}  // namespace n001432f0

// ---- 00143318 from src/anon/tiny_more.cpp
namespace n00143318 {
extern u32 dk_octree_model asm("dk_octree_model");
u32 dk_octree_get_model_obj(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z23dk_octree_get_model_objjjjj");
u32 dk_octree_get_model_obj(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; u32 p = dk_octree_model; return *(u32*)((u32)p + (0)); }
}  // namespace n00143318

// ---- 00143328 from src/anon/tiny_wrappers_imp.cpp
namespace n00143328 {
extern u32 dk_octree_draw_file asm("dk_octree_draw_file");
u32 dk_octdrawfile_request_draw_object(u32, u32, u32, u32) asm("_Z34dk_octdrawfile_request_draw_objectjjjj");
// Requests a draw object from the room octree.
u32 dk_octree_request_draw_object(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29dk_octree_request_draw_objectjjjj");
u32 dk_octree_request_draw_object(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = r4;
    r4 = dk_octree_draw_file;
    return dk_octdrawfile_request_draw_object(r4, r5, r6, r7);
}
}  // namespace n00143328

// ---- 00143348 from src/anon/batch_w30.cpp
namespace n00143348 {
s16 dk__OctDrawFile__findDrawObject(u32, u32, void*, u32, void*) asm("dk__OctDrawFile__findDrawObject");
extern u32 dk_octree_draw_file asm("dk_octree_draw_file");
// Finds where the draw object is in the room octree.
void dk__Octree__findDrawObject(DkOctDrawObj* p) asm("dk__Octree__findDrawObject");
void dk__Octree__findDrawObject(DkOctDrawObj* p) {
    s16 t[2];
    *(s32*)t = 0;
    p->slot = dk__OctDrawFile__findDrawObject(dk_octree_draw_file, 0, p, 0, t);
    p->field_11a = t[0];
}
}  // namespace n00143348

// ---- 00143398 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n00143398 {
u32 dk__OctDrawFile__insertDrawObject(u32, u32, u32, u32) asm("_Z33dk__OctDrawFile__insertDrawObjectjjjj");
extern u32 dk_octree_draw_file_w asm("dk_octree_draw_file");  // 0x348800
extern u32 dk_octree_coll_file_w asm("dk_octree_coll_file");  // 0x348804
u32 dk__Octree__insertDrawObject(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28dk__Octree__insertDrawObjectjjjj");
u32 dk__Octree__insertDrawObject(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__OctDrawFile__insertDrawObject(((u32)(*(u32*)&dk_octree_draw_file_w)), a0, 0x00000001u, a3);
}
}  // namespace n00143398

// ---- 001433c0 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n001433c0 {
u32 dk_octdrawfile_set_sky_object(u32, u32, u32, u32) asm("_Z29dk_octdrawfile_set_sky_objectjjjj");
extern u32 dk_octree_draw_file_w asm("dk_octree_draw_file");  // 0x348800
extern u32 dk_octree_coll_file_w asm("dk_octree_coll_file");  // 0x348804
u32 state_set_slot(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z14state_set_slotjjjj");
u32 state_set_slot(u32 a0, u32 a1, u32 a2, u32 a3) {                   
    return dk_octdrawfile_set_sky_object(((u32)(*(u32*)&dk_octree_draw_file_w)), a0, a1, a3);
}
}  // namespace n001433c0

// ---- 001433e8 from src/anon/auto80_199_queue.cpp
namespace n001433e8 {
// Room model update: clears the room's draw list, updates its model and plays its
// animation by the frame time unless paused.
void func_001433e8(void) asm("_Z13func_001433e8v");
void func_001433e8(void) {
    dk__OctDrawFile__clearObjDrawList(dk_octree_draw_file);
    W1677Model* model = (W1677Model*)dk_octree_model;
    kn__ModelObj__calc(model->handle);

    if (model->flag != 0) {
        return;
    }

    kn__ModelObj__playAnimation(model->handle, dk_vsync_func_frame_time);
}
}  // namespace n001433e8

// ---- 00143448 from src/anon/batch_w2.cpp
namespace n00143448 {
extern void* dk_octree_coll_file asm("dk_octree_coll_file");
u8 dk__OctCollFile__isExistPolygon(void*, u16) asm("dk__OctCollFile__isExistPolygon");
u8 dk__Octree__isExistPolygon(u16 id) asm("dk__Octree__isExistPolygon");
u8 dk__Octree__isExistPolygon(u16 id) {
    return dk__OctCollFile__isExistPolygon(dk_octree_coll_file, id);
}
}  // namespace n00143448

// ---- 00143470 from src/anon/batch_w35.cpp
namespace n00143470 {
extern u32 dk_octree_coll_file asm("dk_octree_coll_file");
u8 dk__OctCollFile__getDanglePoint(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__OctCollFile__getDanglePoint");
u32 dk__Octree__getDanglePoint(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) asm("dk__Octree__getDanglePoint");
u32 dk__Octree__getDanglePoint(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    return dk__OctCollFile__getDanglePoint(dk_octree_coll_file, a, b, c, d, e, f, g);
}
}  // namespace n00143470

// ---- 001434d0 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n001434d0 {
u32 dk__OctCollFile__getBoundingBox(u32, u32, u32, u32) asm("_Z31dk__OctCollFile__getBoundingBoxjjjj");
extern u32 dk_octree_draw_file_w asm("dk_octree_draw_file");  // 0x348800
extern u32 dk_octree_coll_file_w asm("dk_octree_coll_file");  // 0x348804
u32 dk_octree_get_bounding_box(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26dk_octree_get_bounding_boxjjjj");
u32 dk_octree_get_bounding_box(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__OctCollFile__getBoundingBox(((u32)(*(u32*)&dk_octree_coll_file_w)), 0x00000000u, a0, a3);
}
}  // namespace n001434d0

// ---- 001434f8: unwritten gap wrapper (like 0x1434d0, with the object at 0x348808)
namespace n001434f8 {
u32 dk__OctCollFile__getBoundingBox(u32, u32, u32, u32) asm("_Z31dk__OctCollFile__getBoundingBoxjjjj");
extern u32 dk_octree_och_file asm("dk_octree_och_file");
u32 func_001434f8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001434f8");
u32 func_001434f8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__OctCollFile__getBoundingBox(dk_octree_och_file, 0, a0, a3);
}
}  // namespace n001434f8

// ---- 00143520 from src/anon/batch_wcx2.cpp
namespace n00143520 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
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
struct S_00143520 { u8 pad[48]; Vec4 pos; u8 pad2[32]; s16 h96, h98, h100; u8 pad3[6]; f32 f108; u8 pad4[8]; u32 w120; u8 pad5[20]; };
void obj_reset_state_vectors(S_00143520*) asm("obj_reset_state_vectors");
void dk__Octree__getOnPolygonInfo(S_00143520*, u32) asm("dk__Octree__getOnPolygonInfo");
// Reads the map polygon info under a point with default search settings.
void dk__Octree__getOnPolygonInfo_2(Vec4* v, u32 a1) asm("dk__Octree__getOnPolygonInfo_2");
void dk__Octree__getOnPolygonInfo_2(Vec4* v, u32 a1) {
    S_00143520 s;
    obj_reset_state_vectors(&s);
    if (&s.pos != v) QCOPY(&s.pos, v);
    s.w120 = 0;
    s.h96 = -1;
    s.f108 = 100.0f;
    s.h100 = -1;
    s.h98 = -1;
    dk__Octree__getOnPolygonInfo(&s, a1);
}
}  // namespace n00143520

// ---- 00143598: unwritten empty gap function (no caller, no address taken)
namespace n00143598 {
void func_00143598(void) asm("func_00143598");
void func_00143598(void) {}
}  // namespace n00143598

// ---- 001435a0 from src/anon/batch_w66.cpp
namespace n001435a0 {
struct E143 { u8 pad[14]; u16 h14; };
struct T143 { u8 pad[12]; E143* f12; u8 pad2[4]; u32* f20; };
extern T143* dk_octree_mon_file asm("dk_octree_mon_file");
void func_00141980(T143*, u8*) asm("func_00141980");
u32 dk__OctCollFile__selectDownAllPolygon(T143*, u32) asm("dk__OctCollFile__selectDownAllPolygon");
u32 dk__OctCollFile__getOnPolygon(T143*, u32*, u32, u32) asm("dk__OctCollFile__getOnPolygon");
// Returns the skeleton type (2 bits of the polygon attribute) of the floor polygon under
// point `a`, or 0 when there is no floor or no collision file.
u32 dk__Octree__getSkeltonType(u32 a) asm("dk__Octree__getSkeltonType");
u32 dk__Octree__getSkeltonType(u32 a) {
    u8 buf[2048];
    u32 x;
    u32 r = 0;
    if (!dk_octree_mon_file) return r;
    func_00141980(dk_octree_mon_file, buf);
    u32 v = dk__OctCollFile__selectDownAllPolygon(dk_octree_mon_file, a);
    x = 0;
    u32 i = dk__OctCollFile__getOnPolygon(dk_octree_mon_file, &x, v, a);
    r = 0;
    if (i == 0xffff) return r;
    u32 o = i * 16;
    T143* t = dk_octree_mon_file;
    u32 o2 = ((E143*)((u8*)t->f12 + o))->h14 * 4;
    return (*(u32*)((u8*)t->f20 + o2) >> 14) & 3;
}
}  // namespace n001435a0

// ---- 00143648 from src/anon/batch_w2400_nsa.cpp
namespace n00143648 {
struct V4q {
    f32 x, y, z, w;
    V4q() {}
    V4q(const V4q& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V4q& operator=(const V4q& o) {
        if (this == &o) return *this;
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct EntQ { u8 b0; u8 b1; u8 pad[14]; };
struct MgrQ { u8 pad[12]; EntQ* tbl; };
struct InfQ { s16 h0; s16 h2; };
struct ObjQ { u8 pad[48]; V4q pos; u8 pad2[32]; u16 h96; u8 pad3[10]; f32 f108; u8 pad4[8]; MgrQ** p120; };
struct OutQ { V4q v0; V4q v16; u8 sub[4]; u32 f36; u32 f40; u32 f44; u32 f48; u8 b52; };
extern MgrQ* dk_octree_ocl_file asm("dk_octree_ocl_file");
extern MgrQ* dk_octree_coll_file asm("dk_octree_coll_file");
void func_0015cb78(u8*, s32) asm("func_0015cb78");
void func_00141980(MgrQ*, u8*) asm("func_00141980");
s32 dk__OctCollFile__selectDownAllPolygon(MgrQ*, ObjQ*) asm("dk__OctCollFile__selectDownAllPolygon");
u16 dk__OctCollFile__getOnPolygon(MgrQ*, u32*, s32, ObjQ*) asm("dk__OctCollFile__getOnPolygon");
void pointlight_calc_color(u8*, V4q*) asm("pointlight_calc_color");
u32 dk__Octree__getSkeltonType(ObjQ*) asm("dk__Octree__getSkeltonType");
V4q func_00143e50(u16, s32) asm("func_00143e50");
V4q dk__OctCollFile__getNormal(MgrQ*, u16) asm("dk__OctCollFile__getNormal");
InfQ* func_00142398(MgrQ*, u16) asm("func_00142398");
InfQ* dk__Octree__getAttr(u16, s32) asm("dk__Octree__getAttr");
void dk__OctCollFile__createPolygon(MgrQ*, EntQ*, V4q*) asm("dk__OctCollFile__createPolygon");
static inline void negq(V4q* d, const V4q* s) {
    asm volatile("lqc2 $vf4, 0(%1)\n\tvsub.xyz $vf5, $vf0, $vf4\n\tsqc2 $vf5, 0(%0)" : : "r"(d), "r"(s) : "memory");
}
// Gets the polygon an object stands on: selects the floor polygons below it in the
// octree collision file and fills `out` with the ground height, normal, attribute and
// light colour.
void dk__Octree__getOnPolygonInfo(ObjQ* o, OutQ* out) asm("dk__Octree__getOnPolygonInfo");
void dk__Octree__getOnPolygonInfo(ObjQ* o, OutQ* out) {
    out->f40 = 0;
    out->b52 = 0;
    out->f44 = 0;
    out->f48 = 0;
    func_0015cb78(out->sub, 0);
    if (dk_octree_ocl_file) {
        u8 buf[2048];
        func_00141980(dk_octree_ocl_file, buf);
        s32 n = dk__OctCollFile__selectDownAllPolygon(dk_octree_ocl_file, o);
        u32 r = 0;
        u16 h = dk__OctCollFile__getOnPolygon(dk_octree_ocl_file, &r, n, o);
        if (h != 0xffff) {
            EntQ* e = &dk_octree_ocl_file->tbl[h];
            u8 b0 = e->b0;
            out->f44 = e->b1;
            func_0015cb78(out->sub, b0);
        }
    }
    V4q p = o->pos;
    p.y -= o->f108;
    pointlight_calc_color(out->sub, &p);
    out->f48 = dk__Octree__getSkeltonType(o);
    out->f36 = o->h96;
    if (o->h96 == 0xffff) {
        out->v0.x = 0.0f;
        out->v0.y = -1.0f;
        out->v0.z = 0.0f;
        out->v0.w = 1.0f;
        out->v16.x = 0.0f;
        out->v16.y = 1.0f;
        out->v16.z = 0.0f;
        out->v16.w = 1.0f;
        return;
    }
    MgrQ* m;
    InfQ* inf;
    MgrQ** pp = o->p120;
    if (!pp) {
        m = dk_octree_coll_file;
        out->v0 = func_00143e50(o->h96, 0);
        inf = dk__Octree__getAttr(o->h96, 0);
        { s32 fl = inf->h2; out->b52 = fl & 1; }
    } else {
        m = o->p120[1];
        out->v0 = dk__OctCollFile__getNormal(m, o->h96);
        inf = func_00142398(o->p120[1], o->h96);
        { s32 fl = inf->h2; out->b52 = fl & 1; }
    }
    EntQ* e = &m->tbl[o->h96];
    V4q hit;
    dk__OctCollFile__createPolygon(m, e, &hit);
    out->f40 = e->b0;
    negq(&out->v16, &out->v0);
}
}  // namespace n00143648

// ---- 00143860 from src/anon/batch_w78.cpp
namespace n00143860 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
void func_0015cb78(void*, u32) asm("func_0015cb78");
void func_00141c18(void*, u32, u32, u32, u32) asm("func_00141c18");
s32 dk__OctCollFile__intersectLine(void*, void*, void*, void*, s32) asm("dk__OctCollFile__intersectLine");
struct W78VecC { f32 x,y,z,w; W78VecC(const W78VecC& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); } } __attribute__((aligned(16)));
void pointlight_calc_color(void*, W78VecC) asm("pointlight_calc_color");
extern u8* dk_octree_ocl_file asm("dk_octree_ocl_file");
struct W78Hit { u8 pad[12]; u8* tbl; };
// Computes the light color at a point: starts from the color index of the collision polygon below
// it (line cast into the octree, 0 when none), then adds the point lights.
void* dk__Octree__getColorInfo(void* self, W78VecC* v) asm("dk__Octree__getColorInfo");
void* dk__Octree__getColorInfo(void* self, W78VecC* v) {
    W78Vec a;
    s16 idx = -1;
    func_0015cb78(self, 0);
    if (dk_octree_ocl_file) {
        func_00141c18(dk_octree_ocl_file, 0, 0, 0, 0);
        if (dk__OctCollFile__intersectLine(dk_octree_ocl_file, v, &a, &idx, 15) && (u16)idx != 0xffff)
            func_0015cb78(self, *(u8*)(((W78Hit*)dk_octree_ocl_file)->tbl + ((u16)idx << 4)));
    }
    pointlight_calc_color(self, *v);
    return self;
}
}  // namespace n00143860

// ---- 00143928 from src/anon/batch_w1828_nsa.cpp
namespace n00143928 {
struct V143 {
    f32 x, y, z, w;
    V143() {}
    V143& operator=(const V143& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V143 v143_sub(const V143& a, const V143& b) {
    V143 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
        : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
struct O143 {
    V143 v0;
    V143 v10;
    V143 v20;
    V143 v30;
    u8 pad40[0x22];
    s16 h62;
    s16 h64;
    s16 pad66;
    f32 f68;
    s32 pad6c;
    u64 flags;
    s32 i78;
};
extern s32 dk_octree_coll_file asm("dk_octree_coll_file");
s32 dk__ObjOcc__collisionSphere() asm("dk__ObjOcc__collisionSphere");
s32 dk__OctCollFile__collisionSphere_2(s32, O143*) asm("dk__OctCollFile__collisionSphere_2");
s32 dk__ObjOcc__collisionDown(O143*, f32*) asm("dk__ObjOcc__collisionDown");
s32 dk__OctCollFile__probeFloor(s32, O143*) asm("dk__OctCollFile__probeFloor");
// Moves a collision object against the map: resets its hit polygon ids, tests spheres
// against objects and the map, then tests downward for a floor. Stores the floor height
// when one was found. Returns the hit flags.
s32 dk__Octree__collisionToMap(O143* o) asm("dk__Octree__collisionToMap");
s32 dk__Octree__collisionToMap(O143* o) {
    o->h64 = -1;
    o->flags &= ~(1ULL << 34);
    f32 t = 10000000.0f;
    o->h62 = -1;
    s32 r = dk__ObjOcc__collisionSphere() | dk__OctCollFile__collisionSphere_2(dk_octree_coll_file, o);
    o->i78 = 0;
    if (dk__ObjOcc__collisionDown(o, &t) == 0) {
        if (dk__OctCollFile__probeFloor(dk_octree_coll_file, o)) o->i78 = 0;
    } else {
        o->v10 = v143_sub(o->v30, o->v0);
        r |= dk__OctCollFile__collisionSphere_2(dk_octree_coll_file, o);
    }
    if (t != 10000000.0f) {
        o->f68 = t;
        o->flags &= ~(1ULL << 33);
    }
    return r;
}
}  // namespace n00143928

// ---- 00143a48 from src/anon/batch_w46.cpp
namespace n00143a48 {
extern u32 dk_octree_coll_file asm("dk_octree_coll_file");
void func_00141c18(u32, u32, u32, u32, u32) asm("func_00141c18");
void dk__OctCollFile__intersectLine(u32, u32, u32, void*, u32) asm("dk__OctCollFile__intersectLine");
// Tests the ground under a point (footprint line test).
void dk__Octree__intersectFootPrint(u32 a, u32 b, u32 c) asm("dk__Octree__intersectFootPrint");
void dk__Octree__intersectFootPrint(u32 a, u32 b, u32 c) {
    u8 buf[16];
    func_00141c18(dk_octree_coll_file, 15, 4, 1, 1);
    dk__OctCollFile__intersectLine(dk_octree_coll_file, a, b, buf, c);
}
}  // namespace n00143a48

// ---- 00143ac0 from src/anon/tiny_auto80_queue.cpp
namespace n00143ac0 {
u32 dk__Octree__intersectLineMap_2(...) asm("dk__Octree__intersectLineMap_2");
u32 func_00143ac0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_00143ac0jjjjjjjj");
u32 func_00143ac0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u64 scratch[2];
    return dk__Octree__intersectLineMap_2(a0, a1, (u32)&scratch, a2, a4, a5, a6, a7);
}
}  // namespace n00143ac0

// ---- 00143ae0 from src/anon/batch_w56.cpp
namespace n00143ae0 {
extern void* dk_octree_coll_file asm("dk_octree_coll_file");
void func_00141c18(void*, u32, u32, u32, u32) asm("func_00141c18");
void dk__OctCollFile__intersectLine(void*, u32, u32, u32, u32) asm("dk__OctCollFile__intersectLine");
// Casts a line against the map octree collision.
void dk__Octree__intersectLineMap_2(u32 a, u32 b, u32 c, u32 d) asm("dk__Octree__intersectLineMap_2");
void dk__Octree__intersectLineMap_2(u32 a, u32 b, u32 c, u32 d)
{
    NoTail g;
    func_00141c18(dk_octree_coll_file, 0, 0, 0, 0);
    dk__OctCollFile__intersectLine(dk_octree_coll_file, a, b, c, d);
}
}  // namespace n00143ae0

// ---- 00143b60 from src/anon/batch_w1.cpp
namespace n00143b60 {
void dk__Octree__intersectLine(u32, u32, u32*, u32*, u32) asm("dk__Octree__intersectLine");
// Tests a line against the map, ignoring the hit details.
void dk__Octree__intersectLine_2(u32 a0, u32 a1, u32 a2) asm("dk__Octree__intersectLine_2");
void dk__Octree__intersectLine_2(u32 a0, u32 a1, u32 a2) {
    u32 x;
    u32 y = 0;
    dk__Octree__intersectLine(a0, a1, &x, &y, a2);
}
}  // namespace n00143b60

// ---- 00143b88 from src/anon/batch_w90.cpp
namespace n00143b88 {
union Word { void* p; u32 w; u16 h; };
extern Word dk_octree_coll_file asm("dk_octree_coll_file");
s32 dk__ObjOcc__intersectLine(u32, u32, u16*, u32, u32, u32, u32*, u32, u32) asm("dk__ObjOcc__intersectLine");
void func_00141c18(void*, u32, u32, u32, u32) asm("func_00141c18");
s32 dk__OctCollFile__intersectLine(void*, u32, u32, u16*, u32) asm("dk__OctCollFile__intersectLine");
// Casts a line through the room octree and returns the hit polygon id and its flags.
s32 dk__Octree__intersectLine(u32 a0, u32 a1, u16* out, Word* flag, u32 a4) asm("dk__Octree__intersectLine");
s32 dk__Octree__intersectLine(u32 a0, u32 a1, u16* out, Word* flag, u32 a4)
{
    u16 id[2];
    flag->w = 0;
    s32 r = dk__ObjOcc__intersectLine(a0, a1, &id[0], 0, 0, 0, &flag->w, a4, 0);
    *out = id[0];
    func_00141c18(dk_octree_coll_file.p, 0, 0, 0, 0);
    if (dk__OctCollFile__intersectLine(dk_octree_coll_file.p, a0, a1, &id[1], a4)) { flag->w = 0; r = 1; *out = id[1]; }
    return r;
}
}  // namespace n00143b88

// ---- 00143c68 from src/anon/batch_w67.cpp
namespace n00143c68 {
s32 dk__ObjOcc__intersectLine(s32, s32, s32*, s32, s32, s32, s32*, s32, s32) asm("dk__ObjOcc__intersectLine");
void func_00141c18(u32, s32, s32, s32, s32) asm("func_00141c18");
s32 dk__OctCollFile__intersectLine(u32, s32, s32, s32*, s32) asm("dk__OctCollFile__intersectLine");
extern u32 dk_octree_coll_file asm("dk_octree_coll_file");
// Returns 1 if a line hits map or object geometry (used for IK checks).
s32 dk__Octree__intersectLineIk(s32 a, s32 b) asm("dk__Octree__intersectLineIk");
s32 dk__Octree__intersectLineIk(s32 a, s32 b)
{
    s32 x, y;
    y = 0;
    s32 r = dk__ObjOcc__intersectLine(a, b, &x, 512, 512, 0, &y, 15, 0);
    func_00141c18(dk_octree_coll_file, 512, 512, 0, 0);
    r |= dk__OctCollFile__intersectLine(dk_octree_coll_file, a, b, &x, 15);
    return r != 0;
}
}  // namespace n00143c68

// ---- 00143d10 from src/anon/batch_w1792_nsa.cpp
namespace n00143d10 {
extern s32 dk_octree_och_file asm("dk_octree_och_file");
void func_00141c18(s32, s32, s32, s32, s32) asm("func_00141c18");
s32 dk__OctCollFile__intersectLine(s32, s32, s32, void*, s32) asm("dk__OctCollFile__intersectLine");
// Casts a line from `a` to `b` against the camera collision; on a hit writes the polygon
// id to `out` and returns 1.
s32 dk__Octree__intersectLineCamera(s32 a, s32 b, u16* out, s32* flag) asm("dk__Octree__intersectLineCamera");
s32 dk__Octree__intersectLineCamera(s32 a, s32 b, u16* out, s32* flag) {
    s32 ret = 0;
    *flag = 0;
    if (dk_octree_och_file != 0) {
        u16 buf[8];
        func_00141c18(dk_octree_och_file, 0, 0, 0, 0);
        if (dk__OctCollFile__intersectLine(dk_octree_och_file, a, b, buf, 15) != 0) {
            *flag = 0;
            *out = buf[0];
            ret = 1;
        }
        return ret;
    }
    return 0;
}
}  // namespace n00143d10

// ---- 00143dd0 from src/anon/batch_w57.cpp
namespace n00143dd0 {
extern u32 dk_octree_coll_file asm("dk_octree_coll_file");
void func_00141c18(u32, u32, u32, u32, u32) asm("func_00141c18");
u32 dk__OctCollFile__intersectLine(u32, u32, u32, u32, u32) asm("dk__OctCollFile__intersectLine");
// Tests a line against map polygons of one kind.
void dk__Octree__intersectLineMapKind(u32 a, u32 b, u32 c, u32 d, u32 e) asm("dk__Octree__intersectLineMapKind");
void dk__Octree__intersectLineMapKind(u32 a, u32 b, u32 c, u32 d, u32 e) {
    NoTail g;
    func_00141c18(dk_octree_coll_file, 15, d, 0, 0);
    dk__OctCollFile__intersectLine(dk_octree_coll_file, a, b, c, e);
}
}  // namespace n00143dd0

// ---- 00143e50 from src/anon/auto80_199_queue.cpp
namespace n00143e50 {
// Returns in `resultArg` the normal of collision polygon `a1`, taken from the alternate
// collision file when `a2` is set and one is loaded, else from the main map collision.
u32 func_00143e50(u32 resultArg, u32 a1, u32 a2) asm("_Z13func_00143e50jjj");
u32 func_00143e50(u32 resultArg, u32 a1, u32 a2) {
    u32 index = a1 & 0xFFFF;
    u32 useAltFile = a2 & 0xFF;
    u32 a2v = index;
    u32 result = resultArg;

    if (useAltFile != 0) {
        u32 altFile = dk_octree_och_file;
        if (altFile != 0) {
            dk__OctCollFile__getNormal(result, altFile, a2v);                           
            return result;
        }
    }

    dk__OctCollFile__getNormal(result, dk_octree_coll_file, a2v);                           
    return result;
}
}  // namespace n00143e50

// ---- 00143ea8 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n00143ea8 {
u32 dk__OctCollFile__getPolygon(u32, u32, u32, u32) asm("_Z27dk__OctCollFile__getPolygonjjjj");
extern u32 dk_octree_draw_file_w asm("dk_octree_draw_file");  // 0x348800
extern u32 dk_octree_coll_file_w asm("dk_octree_coll_file");  // 0x348804
u32 dk__Octree__getPolygon(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z22dk__Octree__getPolygonjjjj");
u32 dk__Octree__getPolygon(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__OctCollFile__getPolygon(((u32)(*(u32*)&dk_octree_coll_file_w)), ((u32)(a0) & 0xffffu), a2, a3);
}
}  // namespace n00143ea8

// ---- 00143ec8 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n00143ec8 {
u32 dk__OctCollFile__getPlane(u32, u32, u32, u32) asm("_Z25dk__OctCollFile__getPlanejjjj");
extern u32 dk_octree_draw_file_w asm("dk_octree_draw_file");  // 0x348800
extern u32 dk_octree_coll_file_w asm("dk_octree_coll_file");  // 0x348804
u32 dk__Octree__getPlane(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20dk__Octree__getPlanejjjj");
u32 dk__Octree__getPlane(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__OctCollFile__getPlane(((u32)(*(u32*)&dk_octree_coll_file_w)), ((u32)(a0) & 0xffffu), a2, a3);
}
}  // namespace n00143ec8

// ---- 00143ee8 from src/anon/tiny_auto80_queue.cpp
namespace n00143ee8 {
extern u32 dk_octree_coll_file asm("dk_octree_coll_file");
extern u32 dk_octree_och_file asm("dk_octree_och_file");
u32* func_00142398(u32, u32) asm("_Z13func_00142398jj");
// Reads the attribute of collision polygon `a0` from the extra collision file or the
// main one.
void dk__Octree__getAttr(u32 a0, u32 a1) asm("_Z19dk__Octree__getAttrjj");
void dk__Octree__getAttr(u32 a0, u32 a1) {
    u32 t5 = a0 & 0xFFFFu;
    if ((a1 & 0xFFu) != 0) {
        u32 p = dk_octree_och_file;
        if (p != 0) {
            func_00142398(p, t5);
            return;
        }
    }
    func_00142398(dk_octree_coll_file, t5);
}
}  // namespace n00143ee8

// ---- 00143f28 from src/anon/tiny_jal_wrappers.cpp
namespace n00143f28 {
u32 dk__Octree__getAttr(u32, u32, u32, u32) asm("_Z19dk__Octree__getAttrjjjj");
// Returns the low 4 bits of an octree polygon attribute (probably the floor type).
u32 func_00143f28(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00143f28jjjj");
u32 func_00143f28(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r4 = (u32)(r4 & 0xffffu);
    r5 = (u32)(r5 & 0x00ffu);
    r2 = dk__Octree__getAttr(r4, r5, r6, r7);
    r2 = *(u32*)((u32)r2 + (s32)(0));
    r2 = (u32)(r2 & 0x000fu);
    return r2;
}
}  // namespace n00143f28

// ---- 00143f50 from src/anon/tiny_wrappers_more80_reloc.cpp
namespace n00143f50 {
u32 dk__OctCollFile__getVertex(u32, u32, u32, u32) asm("_Z26dk__OctCollFile__getVertexjjjj");
extern u32 dk_octree_draw_file_w asm("dk_octree_draw_file");  // 0x348800
extern u32 dk_octree_coll_file_w asm("dk_octree_coll_file");  // 0x348804
u32 dk__Octree__getVertex(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21dk__Octree__getVertexjjjj");
u32 dk__Octree__getVertex(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__OctCollFile__getVertex(((u32)(*(u32*)&dk_octree_coll_file_w)), ((u32)(a0) & 0xffffu), a1, a3);
}
}  // namespace n00143f50

// ---- 00143f78 from src/anon/tiny_auto80_queue.cpp
namespace n00143f78 {
extern u32 dk_octree_owa_file asm("dk_octree_owa_file");
extern u8  dk_octree_wall_clip asm("dk_octree_wall_clip");
extern u32 dk_octree_occlusion_count asm("dk_octree_occlusion_count");
extern u32 dk_octree_occlusion_frustums asm("dk_octree_occlusion_frustums");
void dk__OctCollFile__selectOcclusionFrustum(...) asm("dk__OctCollFile__selectOcclusionFrustum");
// Selects the occlusion data for the camera frustum, when the map has an occlusion file
// and occlusion is on.
void func_00143f78(u32 a0, u32 a1) asm("_Z13func_00143f78jj");
void func_00143f78(u32 a0, u32 a1) {
    dk_octree_occlusion_count = 0;
    u32 p = dk_octree_owa_file;
    if (p == 0) {
        return;
    }
    if (dk_octree_wall_clip == 0) {
        return;
    }
    dk__OctCollFile__selectOcclusionFrustum(p, a1, (u32)&dk_octree_occlusion_frustums, (u32)&dk_octree_occlusion_count, a0);
}
}  // namespace n00143f78

// ---- 00143fc8 from src/anon/batch_w60.cpp
namespace n00143fc8 {
extern s32 dk_octree_occlusion_count asm("dk_octree_occlusion_count");
extern u8 dk_octree_occlusion_frustums[][80] asm("dk_octree_occlusion_frustums");
s32 mat4_transform_vecs(void*) asm("mat4_transform_vecs");
s32 occlusion_frustum_contains_points(void*, void*) asm("occlusion_frustum_contains_points");
// Returns whether an octree node is culled (outside the view or hidden by an occluder).
s32 dk__Octree__isCulled(void* a, void* b) asm("dk__Octree__isCulled");
s32 dk__Octree__isCulled(void* a, void* b) {
    s32 i;
    if (!mat4_transform_vecs(a)) return 1;
    for (i = 0; i < dk_octree_occlusion_count; i++) {
        if (occlusion_frustum_contains_points(dk_octree_occlusion_frustums[i], b)) return 1;
    }
    return 0;
}
}  // namespace n00143fc8

// ---- 00144060 from src/anon/batch_w48.cpp
namespace n00144060 {
u8* kn__getCamera(s32) asm("kn__getCamera");
void kn__Camera__getPosition(void*, void*) asm("kn__Camera__getPosition");
void dk__OctCollFile__selectOcclusionFrustum(void*, void*, void*, void*, void*) asm("dk__OctCollFile__selectOcclusionFrustum");
extern u8* dk_octree_draw_file asm("dk_octree_draw_file");
extern u32 dk_octree_owa_file asm("dk_octree_owa_file");
extern u8 dk_octree_wall_clip asm("dk_octree_wall_clip");
// Room: builds the occlusion frustum from the camera position when occlusion data
// exists.
void dk__Octree__buildOcclusionFrustum(void) asm("dk__Octree__buildOcclusionFrustum");
void dk__Octree__buildOcclusionFrustum(void) {
    u8 buf[16];
    ((DkOctDrawFile*)dk_octree_draw_file)->n_occl = 0;
    if (dk_octree_owa_file != 0 && dk_octree_wall_clip != 0) {
        kn__Camera__getPosition(kn__getCamera(1), buf);                          
        u8* q = dk_octree_draw_file;
        dk__OctCollFile__selectOcclusionFrustum((void*)dk_octree_owa_file, buf, q + 624, q + 1904, q + 496);
    }
}
}  // namespace n00144060

// ---- 001440e0 from src/anon/batch_w2389_nsa.cpp
namespace n001440e0 {
struct W2389Vec { f32 x, y, z, w; W2389Vec() {} W2389Vec(const W2389Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); } } __attribute__((aligned(16)));
struct W2389Mtx {
    W2389Vec r[4];
    W2389Vec operator*(const W2389Vec& v) const {
        W2389Vec o;
        asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct W2389Cam {
    u8 pad0[0x130];
    W2389Mtx m;
    u8 pad170[0x40];
    u8 m1b0[0x5c4];
    f32 f774;
    u8 pad778[0x4cc];
    s32 c44, c48, c4c;
};
extern u8 D_0034881c asm("D_0034881c");
extern W2389Cam* dk_octree_draw_file asm("dk_octree_draw_file");
void* func_0016b0d0(void) asm("func_0016b0d0");
W2389Vec* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void mat4_transform_perspective(void* d, void* m, void* v, u32 f) asm("mat4_transform_perspective");
// Works out the spot light size on screen from the player's position: projects the
// position and a point 200 units lower, then stores the spot size and position in the
// map draw data.
void dk__Octree__calcSpotSize(void) asm("dk__Octree__calcSpotSize");
void dk__Octree__calcSpotSize(void) {
    if (D_0034881c != 0) {
        void* o = func_0016b0d0();
        if (o != 0) {
            W2389Vec v(*YS__OBJ__get_pos(o));
            W2389Vec r = dk_octree_draw_file->m * v;
            s32 a[4], b[4];
            dk_octree_draw_file->f774 = r.z;
            mat4_transform_perspective(a, dk_octree_draw_file->m1b0, &v, 0);
            v.y -= 200.0f;
            mat4_transform_perspective(b, dk_octree_draw_file->m1b0, &v, 0);
            s32 t = (a[1] - b[1]) >> 4;
            dk_octree_draw_file->c4c = (s32)((f32)t * 1.6f);
            t = dk_octree_draw_file->c4c / 2;
            dk_octree_draw_file->c44 = (a[0] >> 4) - t - 0x700;
            dk_octree_draw_file->c48 = (b[0] >> 4) - t / 2 - 0x730;
        } else {
            dk_octree_draw_file->f774 = 0;
        }
    }
}
}  // namespace n001440e0

// ---- 00144250: unwritten gap function (per-frame update of the object at 0x348800; the
// VU0 matrix multiply is the same asm statement as in the matched batch_w67.cpp copy)
namespace n00144250 {
extern u8* dk_octree_draw_file asm("dk_octree_draw_file");
extern u8* dk_octree_model asm("dk_octree_model");
extern u8 dk_octree_force_hide_sky asm("dk_octree_force_hide_sky");
extern u8 dk_octree_skip_all asm("dk_octree_skip_all");
void dk__OctDrawFile__calcViewFrustumMatrix(u8*) asm("dk__OctDrawFile__calcViewFrustumMatrix");
void dk__OctDrawFile__clearDrawListFlags(u8*) asm("dk__OctDrawFile__clearDrawListFlags");
void dk__Octree__buildOcclusionFrustum(void) asm("dk__Octree__buildOcclusionFrustum");
void dk__Octree__calcSpotSize(void) asm("dk__Octree__calcSpotSize");
void dk_octdrawfile_set_idx_list(u8*, s16*) asm("dk_octdrawfile_set_idx_list");
void dk__OctDrawFile__setDrawMapModel(u8*, u32) asm("dk__OctDrawFile__setDrawMapModel");
void dk__OctDrawFile__drawTree(u8*, u32, s32*) asm("dk__OctDrawFile__drawTree");
u8* kn__getCamera(s32) asm("kn__getCamera");
u8* kn__getProjection(s32) asm("kn__getProjection");
void kn__ModelObj__drawWithDisplayFlag(u32, u8*, u8*, u8*, s16*, u32) asm("kn__ModelObj__drawWithDisplayFlag");
void dk__OctDrawFile__drawObjectAll(u8*) asm("dk__OctDrawFile__drawObjectAll");
// Prepares map drawing for this frame: builds the view frustum and occlusion data,
// clears the draw list flags and works out which octree parts are visible.
void func_00144250(void) asm("func_00144250");
void func_00144250(void) {
    s16 list[2048];
    u8 m[64] __attribute__((aligned(16)));
    s32 n;
    if (dk_octree_skip_all == 1) return;
    dk__OctDrawFile__calcViewFrustumMatrix(dk_octree_draw_file);
    dk__OctDrawFile__clearDrawListFlags(dk_octree_draw_file);
    dk__Octree__buildOcclusionFrustum();
    dk__Octree__calcSpotSize();
    list[0] = -1;
    n = 0;
    dk_octdrawfile_set_idx_list(dk_octree_draw_file, list);
    dk__OctDrawFile__setDrawMapModel(dk_octree_draw_file, *(u32*)dk_octree_model);
    dk__OctDrawFile__drawTree(dk_octree_draw_file, 0, &n);
    list[n] = -1;
    if (dk_octree_force_hide_sky == 0) {
        u8* o = dk_octree_model;
        u8* c = kn__getCamera(1);
        u8* s = kn__getProjection(1);
        u8* d = c + 16;
        asm volatile(".set noreorder\n\t"
            "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
            "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
            "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
            "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
            "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
            "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
            "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
            : : "r"(m), "r"(s), "r"(d) : "memory");
        kn__ModelObj__drawWithDisplayFlag(*(u32*)o, m, o + 16, o + 80, list, 0);
    }
    dk__OctDrawFile__drawObjectAll(dk_octree_draw_file);
}
}  // namespace n00144250

// ---- 001443c0 from src/anon/batch_w2363.cpp
namespace n001443c0 {
struct Slot2363 { u8 b[16]; ~Slot2363() {} } __attribute__((aligned(16)));
struct Entry50_2363 { Slot2363 s[5]; };
struct Table2363 { Entry50_2363 e[16]; };
extern Table2363 dk_octree_occlusion_frustums asm("dk_octree_occlusion_frustums");
void dk__Octree__static_init_and_destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z35dk__Octree__static_init_and_destroyjjjj");
void dk__Octree__static_init_and_destroy(u32 a0, u32 a1, u32 a2, u32 a3)
{
    if (a1 == 0xffff && a0 == 0) dk_octree_occlusion_frustums.~Table2363();
}
}  // namespace n001443c0

// ---- 00144410 from src/anon/tiny_wrappers_more.cpp
namespace n00144410 {
u32 dk__Octree__static_init_and_destroy(u32, u32, u32, u32) asm("_Z35dk__Octree__static_init_and_destroyjjjj");
u32 dk__Octree__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23dk__Octree__static_initjjjj");
u32 dk__Octree__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__Octree__static_init_and_destroy(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n00144410

// ---- 00144430: unwritten _GLOBAL__D_ stub of the static init at 0x1443c0
namespace n00144430 {
u32 dk__Octree__static_init_and_destroy(u32, u32, u32, u32) asm("_Z35dk__Octree__static_init_and_destroyjjjj");
u32 func_00144430(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00144430");
u32 func_00144430(u32 a0, u32 a1, u32 a2, u32 a3) {
    return dk__Octree__static_init_and_destroy(0x00000000u, 0x0000ffffu, a2, a3);
}
}  // namespace n00144430

