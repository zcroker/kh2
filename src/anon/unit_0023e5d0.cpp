/*
 * System overview: menu 3D objects (Tz::MenuObj) and layout playback (Tz::Layout).
 * What it does in the game: places and animates 3D models inside menus (rotation, scale,
 * colour, hidden parts, sync with a sprite or layout message, bone matrices) and steps menu
 * layouts to their next sequence number.
 * Main functions: Tz::MenuObj (SetAction, SetRotX/Y, GetRot, SetScale, SetColor, SetHidePart/
 * SetHidePartAll, SetSyncPos/SetSyncSprite/SetSyncLayMsg, SwapObj, isActive), Tz::Layout
 * (update, End, setNextNum, isChgNext), Tz::DrawObj::GetBoneMatrix.
 * Connections: YI::LAYOUT draws the layouts; old sources tozawa/menu_obj.cpp and layout.cpp.
 */
// Linked unit 0x0023e5d0-0x0023f5b8: Tz::MenuObj, Tz::Layout, Tz::LayMsg update/draw (gap functions written here).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../ishi/sequence.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_obj.hpp"
#include "../tozawa/layout.hpp"
#include "../tozawa/laymsg.hpp"
#include "../tozawa/layfile.hpp"
#include "../tozawa/file_address_layout.hpp"
#include "../tozawa/mcard.hpp"
#include "unit_0023e5d0_structs.hpp"
#include "unit_0028c878_structs.hpp"  // SprInfo878 (func_0023f1b0 layout)

// 0023e5d0 (was src/anon/auto80_199_queue.cpp)
namespace n0023e5d0 {
// 0x0011ea98: definition moved into src/anon/unit_0011c128.cpp

void kn__ModelObj__setDefaultTexanm(u32 a0, u32 a1) asm("_Z30kn__ModelObj__setDefaultTexanmjj");
// Sets up a menu model slot: random idle frame time and its default texture animation.
/*TARGET 0023e5d0*/
void func_0023e5d0(void* a0, u32 a1, void* a2) asm("_Z13func_0023e5d0PvjS_");
void func_0023e5d0(void* a0, u32 a1, void* a2) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)a0;
    Tz::MenuObjSlot* s0 = &o->slots[o->slot_idx[a1]];

    s0->field_74 = (u32)a2;
    {
        f32 (*vf)(void*);
        vf = *(f32 (**)(void*))(*(u32*)a2 + 0x1c);
        s0->field_12c = vf(a2);
    }
    {
        void* obj;
        f32 (*vf)(void*);
        obj = (void*)s0->field_74;
        vf = *(f32 (**)(void*))(*(u32*)obj + 0x1c);
        s0->field_130 = vf(obj);
    }

    s0->field_134 = rand_frames_10_to_29_sec(o);
    s0->active = 1;
    s0->field_128 = 0;

    return kn__ModelObj__setDefaultTexanm(s0->model, 10);
}
}  // namespace n0023e5d0

// 0023e660 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023e660 {
u32 kn__ModelObj__setDefaultTexanm(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z30kn__ModelObj__setDefaultTexanmjjjjjjjj");
// Menu 3D object: sets the default texture animation of the model in the first slot.
/*TARGET 0023e660*/
u32 func_0023e660(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_0023e660jjjjjjjj");
u32 func_0023e660(u32 model, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    a1 += model;
    u32 stride = sizeof(Tz::MenuObjSlot);
    u32 idx = ((Tz::MenuObjLayout*)a1)->slot_idx[0];
    idx *= stride;
    a1 = a2;
    model += idx;
    model = ((Tz::MenuObjLayout*)model)->slots[0].model;
    return kn__ModelObj__setDefaultTexanm(model, a1, a2, a3, a4, a5, a6, a7);
}
}  // namespace n0023e660

// 0023e690 (was src/tozawa/menu_obj.cpp)
namespace Tz { // method 0023e690
u32 YS__OBJDATA__get_kna(...) asm("YS__OBJDATA__get_kna");
// Menu 3D object: sets the motion (and next motion) of a slot.
/*TARGET 0023e690*/
void MenuObj::SetAction(s32 a1, s32 a2, s32 a3) {
    MenuObjLayout* o = (MenuObjLayout*)this;
    MenuObjSlot* s1 = &o->slots[o->slot_idx[a1]];

    s1->mot = YS__OBJDATA__get_kna(s1->objdata, (u32)a2, s1->kna_variant);
    if (a3 >= 0) {
        s1->next_mot = YS__OBJDATA__get_kna(s1->objdata, (u32)a3, s1->kna_variant);
    }
}
}  // Tz

// 0023e700 (was src/anon/batch_w204.cpp)
namespace n0023e700 {
// 0x0014f030: definition moved into src/anon/unit_0014ecb8.cpp
extern int kn__vrand(int) asm("kn__vrand");
/*TARGET 0023e700*/
// int_to_float_scaled
float rand_frames_10_to_29_sec(void) asm("rand_frames_10_to_29_sec");
// int_to_float_scaled
float rand_frames_10_to_29_sec(void) {
    return (float)(kn__vrand(20) + 10) * 60.0f;
}
}  // namespace n0023e700

// 0023e738 (was src/anon/batch_w8.cpp)
namespace n0023e738 {
// 0x002345c0: definition moved into src/anon/unit_002335e8.cpp

struct P23 { s16 a; s16 pad[3]; s16 b; };
// Sets the X and Y position adjust of a menu model slot.
/*TARGET 0023e738*/
void Tz__MenuObj__SetAdjustPos(u8* p, u32 i, s16 a, s16 b) asm("Tz__MenuObj__SetAdjustPos");
void Tz__MenuObj__SetAdjustPos(u8* p, u32 i, s16 a, s16 b) {  // store_2halfwords_2928
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)p;
    o->adjust_x[i] = a;
    o->adjust_y[i] = b;
}
}  // namespace n0023e738

// 0023e760 (was gap)
namespace n0023e760 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// Model viewer: copies the position of the model in one slot.
u8* func_0023e760(u8* d, Tz::MenuObjLayout* p, s32 i) asm("func_0023e760");
u8* func_0023e760(u8* d, Tz::MenuObjLayout* p, s32 i) {
    Tz::MenuObjLayout* o = p;
    u8* s = (u8*)o->slots[o->slot_idx[i]].trans;
    QCOPY(d, s);
    return d;
}
}  // namespace n0023e760

// 0023e788 (was src/anon/batch_w9.cpp)
namespace n0023e788 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
/*TARGET 0023e788*/
// 0x00234670: definition moved into src/anon/unit_002335e8.cpp

u8* Tz__MenuObj__GetRot(u8* d, u8* p, s32 i) asm("Tz__MenuObj__GetRot");
// 0x00234670: definition moved into src/anon/unit_002335e8.cpp

u8* Tz__MenuObj__GetRot(u8* d, u8* p, s32 i) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)p;
    u8* s = (u8*)o->slots[o->slot_idx[i]].rot;
    QCOPY(d, s);
    return d;
}
}  // namespace n0023e788

// 0023e7b0 (was gap)
namespace n0023e7b0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// Model viewer: copies the scale of the model in one slot.
u8* func_0023e7b0(u8* d, Tz::MenuObjLayout* p, s32 i) asm("func_0023e7b0");
u8* func_0023e7b0(u8* d, Tz::MenuObjLayout* p, s32 i) {
    Tz::MenuObjLayout* o = p;
    u8* s = (u8*)o->slots[o->slot_idx[i]].scale;
    QCOPY(d, s);
    return d;
}
struct __attribute__((aligned(16))) FV { f32 x, y, z; u32 w;
    inline FV& operator=(const FV& rhs) {
        if (this == &rhs) return *this;
        asm("lq $8, 0(%1);" "sq $8, 0(%0);" : : "r"(this), "r"(&rhs) : "t0");
        return *this;
    }
};
// Sets the position of a model slot in a menu 3D layout.
void func_0023e7d8(Tz::MenuObjLayout* p, s32 i, f32 x, f32 y, f32 z) asm("func_0023e7d8");
void func_0023e7d8(Tz::MenuObjLayout* p, s32 i, f32 x, f32 y, f32 z) {
    Tz::MenuObjLayout* o = p;
    FV* d = (FV*)o->slots[o->slot_idx[i]].trans;
    FV v;
    v.x = x; v.y = y; v.z = z; v.w = 0;
    *d = v;
}
// Sets the X position of a menu model slot.
void func_0023e818(u8* p, s32 a1, f32 a2) asm("func_0023e818");
void func_0023e818(u8* p, s32 a1, f32 a2) {
    Tz::MenuObjLayout* a0 = (Tz::MenuObjLayout*)p;
    Tz::MenuObjLayout* o = a0;
    o->slots[o->slot_idx[a1]].trans[0] = a2;
}
// Sets the Y position of a menu model slot.
void func_0023e838(u8* p, s32 a1, f32 a2) asm("func_0023e838");
void func_0023e838(u8* p, s32 a1, f32 a2) {
    Tz::MenuObjLayout* a0 = (Tz::MenuObjLayout*)p;
    Tz::MenuObjLayout* o = a0;
    o->slots[o->slot_idx[a1]].trans[1] = a2;
}
}  // namespace n0023e7b0

// 0023e858 (was src/tozawa/menu_obj.cpp)
namespace Tz { // method 0023e858
// Sets the Z position of a menu model slot.
/*TARGET 0023e858*/
void MenuObj::SetTransZ(s32 a1, f32 a2) {
    Tz::MenuObjLayout* a0 = (Tz::MenuObjLayout*)this;
    Tz::MenuObjLayout* o = a0;
    o->slots[o->slot_idx[a1]].trans[2] = a2;
}
}  // Tz

// 0023e878 (was gap)
namespace n0023e878 {
struct __attribute__((aligned(16))) FV { f32 x, y, z; u32 w;
    inline FV& operator=(const FV& rhs) {
        if (this == &rhs) return *this;
        asm("lq $8, 0(%1);" "sq $8, 0(%0);" : : "r"(this), "r"(&rhs) : "t0");
        return *this;
    }
};
// Sets the rotation of a model slot in a menu 3D layout.
void func_0023e878(Tz::MenuObjLayout* p, s32 i, f32 x, f32 y, f32 z) asm("func_0023e878");
void func_0023e878(Tz::MenuObjLayout* p, s32 i, f32 x, f32 y, f32 z) {
    Tz::MenuObjLayout* o = p;
    FV* d = (FV*)o->slots[o->slot_idx[i]].rot;
    FV v;
    v.x = x; v.y = y; v.z = z; v.w = 0;
    *d = v;
}
}  // namespace n0023e878

// 0023e8b8 (was src/tozawa/menu_obj.cpp)
namespace Tz { // method 0023e8b8
// Sets the X rotation of a menu model slot.
/*TARGET 0023e8b8*/
void MenuObj::SetRotX(s32 a1, f32 a2) {
    Tz::MenuObjLayout* a0 = (Tz::MenuObjLayout*)this;
    Tz::MenuObjLayout* o = a0;
    o->slots[o->slot_idx[a1]].rot[0] = a2;
}
}  // Tz

// 0023e8d8 (was src/tozawa/menu_obj.cpp)
namespace Tz { // method 0023e8d8
// Sets the Y rotation of a menu model slot.
/*TARGET 0023e8d8*/
void MenuObj::SetRotY(s32 a1, f32 a2) {
    Tz::MenuObjLayout* a0 = (Tz::MenuObjLayout*)this;
    Tz::MenuObjLayout* o = a0;
    o->slots[o->slot_idx[a1]].rot[1] = a2;
}
}  // Tz

// 0023e8f8 (was gap)
namespace n0023e8f8 {
// Sets the Z rotation of a menu model slot.
void func_0023e8f8(u8* p, s32 a1, f32 a2) asm("func_0023e8f8");
void func_0023e8f8(u8* p, s32 a1, f32 a2) {
    Tz::MenuObjLayout* a0 = (Tz::MenuObjLayout*)p;
    Tz::MenuObjLayout* o = a0;
    o->slots[o->slot_idx[a1]].rot[2] = a2;
}
}  // namespace n0023e8f8

// 0023e918 (was src/anon/batch_w17.cpp)
namespace n0023e918 {
/*TARGET 0023e918*/
// 0x00225690: definition moved into src/anon/unit_00224780.cpp

// Store the vector (x, y, z, 0) into slot p[2916 + i] of the 320-byte table at p + 1664.
void Tz__MenuObj__SetScale(u8* p, s32 i, f32 x, f32 y, f32 z) asm("Tz__MenuObj__SetScale");
// 0x00225690: definition moved into src/anon/unit_00224780.cpp

// Store the vector (x, y, z, 0) into slot p[2916 + i] of the 320-byte table at p + 1664.
void Tz__MenuObj__SetScale(u8* p, s32 i, f32 x, f32 y, f32 z) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)p;
    u8* d = (u8*)o->slots[o->slot_idx[i]].scale;
    struct { f32 f[3]; u32 w; } __attribute__((aligned(16))) v;
    v.f[0] = x; v.f[1] = y; v.f[2] = z; v.w = 0;
    if (d != (u8*)&v) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(&v) : "$8", "memory");
}
}  // namespace n0023e918

// 0023e958 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023e958 {
// Menu 3D object: sets the RGB colour of a slot, and the alpha when it is not negative.
/*TARGET 0023e958*/
void Tz__MenuObj__SetColor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21Tz__MenuObj__SetColorjjjjjjjj");
void Tz__MenuObj__SetColor(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)a0;
    Tz::MenuObjSlot* s = &o->slots[o->slot_idx[a1]];
    s->color[0] = a2;
    s->color[1] = a3;
    s->color[2] = a4;
    if ((s32)a5 >= 0) {
        s->color[3] = a5;
    }
}
}  // namespace n0023e958

// 0023e990 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023e990 {
// Menu 3D object: sets the alpha of the object's slot.
/*TARGET 0023e990*/
void menuobj_set_slot_alpha(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22menuobj_set_slot_alphajjjjjjjj");
void menuobj_set_slot_alpha(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    a1 += a0;
    u32 stride = sizeof(Tz::MenuObjSlot);
    u32 idx = ((Tz::MenuObjLayout*)a1)->slot_idx[0];
    idx *= stride;
    idx += a0;
    idx += offsetof(Tz::MenuObjLayout, slots);
    ((Tz::MenuObjSlot*)idx)->color[3] = a2;
}
}  // namespace n0023e990

// 0023e9b0 (was src/tozawa/menu_obj.cpp)
namespace Tz { // method 0023e9b0
// Links a menu model slot to a layout message.
/*TARGET 0023e9b0*/
void MenuObj::SetSyncLayMsg(s32 a1, LayMsg* a2) {
    MenuObjLayout* o = (MenuObjLayout*)this;
    o->sync_laymsg[a1] = (u32)a2;
    o->sync_sprite[a1] = 0u;
}
}  // Tz

// 0023e9c8 (was src/tozawa/menu_obj.cpp)
namespace Tz { // method 0023e9c8
// Links a menu model slot to a sprite.
/*TARGET 0023e9c8*/
void MenuObj::SetSyncSprite(s32 a1, dk::Sprite* a2) {
    MenuObjLayout* o = (MenuObjLayout*)this;
    o->sync_sprite[a1] = (u32)a2;
    o->sync_laymsg[a1] = 0u;
}
}  // Tz

// 0023e9e0 (was src/anon/tiny_leaf.cpp)
namespace n0023e9e0 {
/*TARGET 0023e9e0*/
void Tz__MenuObj__SetDelaySprite(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z27Tz__MenuObj__SetDelaySpritejjjj");
void Tz__MenuObj__SetDelaySprite(u32 a0, u32 a1, u32 a2, u32 a3) {
    ((Tz::MenuObjLayout*)a0)->delay_sprite[a1] = a2;
}
}  // namespace n0023e9e0

// 0023e9f0 (was src/anon/batch_w86.cpp)
namespace n0023e9f0 {
struct Obj { u8 p0[2924]; s32 n; u8 p2928[2368]; u8* a[4]; u8* b[4]; u8* c[4]; };
u32 func_0023f6f8(u8*) asm("func_0023f6f8");
s32 dk_obj2d_is_registered(u8*) asm("dk_obj2d_is_registered");
u32 func_0023a918(u8*) asm("func_0023a918");
void menuobj_set_slot_alpha(Obj*, s32, u32) asm("menuobj_set_slot_alpha");
// Copies the alpha of each menu model's linked layout or sprite onto the model slot.
/*TARGET 0023e9f0*/
void Tz__MenuObj__SyncAlpha(Obj* o) asm("Tz__MenuObj__SyncAlpha");
void Tz__MenuObj__SyncAlpha(Obj* o)
{
    for (s32 i = 0; i < o->n; i++) {
        u32 v;
        if (!o->a[i]) {
            if (!o->b[i]) continue;
            if (o->c[i] && dk_obj2d_is_registered(o->c[i])) v = func_0023a918(o->c[i] + 24) >> 24;
            else if (dk_obj2d_is_registered(o->b[i])) v = func_0023a918(o->b[i] + 24) >> 24;
            else v = 0;
        } else v = func_0023f6f8(o->a[i]);
        menuobj_set_slot_alpha(o, i, v);
    }
}
}  // namespace n0023e9f0

// 0023eac0 (was src/anon/tiny_more2.cpp)
namespace n0023eac0 {
/*TARGET 0023eac0*/
void store_byte_2912(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z15store_byte_2912jjjj");
void store_byte_2912(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a2; (void)a3; ((Tz::MenuObjLayout*)a0)->field_b60[a1]=(u8)a2; }
}  // namespace n0023eac0

// 0023ead0 (was gap)
namespace n0023ead0 {
u8 func_0023ead0(u8* p, s32 i) asm("func_0023ead0");
u8 func_0023ead0(u8* p, s32 i) { return ((Tz::MenuObjLayout*)p)->field_b60[i]; }
}  // namespace n0023ead0

// 0023eae0 (was src/anon/auto80_199_queue.cpp)
namespace n0023eae0 {
// Hides parts `a2` to `a3`-1 of a menu 3D model.
/*TARGET 0023eae0*/
void Tz__MenuObj__SetHidePartAll(void* a0, u32 a1, s32 a2, s32 a3) asm("_Z27Tz__MenuObj__SetHidePartAllPvjii");
void Tz__MenuObj__SetHidePartAll(void* a0, u32 a1, s32 a2, s32 a3) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)a0;
    Tz::MenuObjSlot* s1 = &o->slots[o->slot_idx[a1]];
    s32 s0 = a2;
    s32 s2 = a3;

    if (a2 < a3) {
        do {
            kn__ModelObj__hidePart(s1->model, s0);
            s0 += 1;
        } while (s0 < s2);
    }
}
}  // namespace n0023eae0

// 0023eb50 (was src/anon/auto80_199_queue.cpp)
namespace n0023eb50 {
// Hides the menu 3D model parts whose bits are set in mask `a2` for model slot `a1`.
/*TARGET 0023eb50*/
void Tz__MenuObj__SetHidePart(void* a0, u32 a1, s32 a2) asm("_Z24Tz__MenuObj__SetHidePartPvji");
void Tz__MenuObj__SetHidePart(void* a0, u32 a1, s32 a2) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)a0;
    Tz::MenuObjSlot* s2 = &o->slots[o->slot_idx[a1]];
    s32 s0;
    s32 s1 = a2;
    u32 t7;

    if (a2 != 0) {
        s0 = 0;
        do {
            t7 = (u32)(s1 >> s0);
            t7 &= 1u;
            if ((u8)t7 != 0) {
                kn__ModelObj__hidePart(s2->model, s0);
            }
            s0 += 1;
        } while (s0 < 32);
    }
}
}  // namespace n0023eb50

// 0023ebd0 (was src/anon/tiny.cpp)
namespace n0023ebd0 {
/*TARGET 0023ebd0*/
void Tz__MenuObj__SetSyncPos(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23Tz__MenuObj__SetSyncPosjjjj");
void Tz__MenuObj__SetSyncPos(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a2;
    (void)a3;
    u32 v = a1 & 0x00ffu;
    ((Tz::MenuObjLayout*)a0)->sync_pos = (u8)v;
}
}  // namespace n0023ebd0

// 0023ebe0 (was src/anon/tiny_leaf.cpp)
namespace n0023ebe0 {
// Menu 3D object: swaps the slots and extra bytes of two objects.
/*TARGET 0023ebe0*/
void Tz__MenuObj__SwapObj(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20Tz__MenuObj__SwapObjjjjj");
void Tz__MenuObj__SwapObj(u32 a0, u32 a1, u32 a2, u32 a3) {
    Tz::MenuObjLayout* o = (Tz::MenuObjLayout*)a0;
    u8 r12 = o->field_b60[a2];
    u8 r11 = o->slot_idx[a1];
    o->slot_idx[a1] = o->slot_idx[a2];
    o->slot_idx[a2] = r11;
    r11 = o->field_b60[a1];
    o->field_b60[a1] = r12;
    o->field_b60[a2] = r11;
}
}  // namespace n0023ebe0

// 0023ec18 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023ec18 {
// Returns whether a menu model slot is active.
/*TARGET 0023ec18*/
u32 Tz__MenuObj__isActive(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z21Tz__MenuObj__isActivejjjjjjjj");
u32 Tz__MenuObj__isActive(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    a1 = (u32)(a1 + a0);
    u32 stride = sizeof(Tz::MenuObjSlot);
    u32 idx = ((Tz::MenuObjLayout*)a1)->slot_idx[0];
    idx = (u32)(idx * stride);
    a0 = (u32)(a0 + idx);
    return ((Tz::MenuObjLayout*)a0)->slots[0].active;
}
}  // namespace n0023ec18

// 0023ec38 (was src/anon/tiny_leaf.cpp)
namespace n0023ec38 {
/*TARGET 0023ec38*/
void Tz__MenuObj__SetCopyDrawBuff(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28Tz__MenuObj__SetCopyDrawBuffjjjj");
void Tz__MenuObj__SetCopyDrawBuff(u32 a0, u32 a1, u32 a2, u32 a3) {
    ((Tz::MenuObjLayout*)a0)->copy_draw_buff = (a1 != 0);
}
}  // namespace n0023ec38

// 0023ec48 (was src/anon/batch_w68.cpp)
namespace n0023ec48 {
// 0x0022e288: definition moved into src/anon/unit_0022d358.cpp

/* ---- 0023ec48: out = obj->mtx(+128) * m (VU0) ---- */
void kn__ModelObj__getPartMatrix(u32, u32, f32*) asm("kn__ModelObj__getPartMatrix");
// Gets the world matrix of bone `a2` of a menu 3D model (bone matrix times the model's
// matrix).
/*TARGET 0023ec48*/
f32* Tz__DrawObj__GetBoneMatrix(f32* out, u8* obj, u32 a2) asm("Tz__DrawObj__GetBoneMatrix");
f32* Tz__DrawObj__GetBoneMatrix(f32* out, u8* obj, u32 a2) {
    f32 m[16] __attribute__((aligned(16)));
    u8* w = (u8*)((Tz::MenuObjSlot*)obj)->mtx;
    kn__ModelObj__getPartMatrix(((Tz::MenuObjSlot*)obj)->model, a2, m);
    asm volatile(
        "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
        "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
        "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
        "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
        "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
        : : "r"(out), "r"(w), "r"(m) : "memory");
    return out;
}
}  // namespace n0023ec48

// 0023ed00 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023ed00 {
extern u8  menu_pad_map_pushed asm("menu_pad_map_pushed");
extern u8  D_0035eb81 asm("D_0035eb81");
void pad_push_button_map(...) asm("pad_push_button_map");
// Saves the button map and switches to the menu one, if asked.
/*TARGET 0023ed00*/
void Tz__MenuPad__Push() asm("_Z17Tz__MenuPad__Pushv");
void Tz__MenuPad__Push() {
    if (D_0035eb81 != 0) {
        pad_push_button_map();
        menu_pad_map_pushed = 1;
    }
}
}  // namespace n0023ed00

// 0023ed38 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023ed38 {
extern u8  menu_pad_map_pushed asm("menu_pad_map_pushed");
extern u8  D_0035eb81 asm("D_0035eb81");
void pad_pop_button_map(...) asm("pad_pop_button_map");
void set_global_byte1(...) asm("set_global_byte1");
// Restores the menu button map: calls set_global_byte1 first if D_0035eb81 is 0, then pops the
// button map and clears the changed flag.
/*TARGET 0023ed38*/
void menubase_restore_pad_map() asm("_Z24menubase_restore_pad_mapv");
void menubase_restore_pad_map() {
    if (D_0035eb81 == 0) {
        set_global_byte1();  // set_global_byte1
    }
    pad_pop_button_map();
    menu_pad_map_pushed = 0;
}
}  // namespace n0023ed38

// 0023ed78 (was gap)
namespace n0023ed78 {
extern u8 menu_pad_map_pushed asm("menu_pad_map_pushed");
extern u8 D_0035eb81 asm("D_0035eb81");
void func_0023ed78(void) asm("func_0023ed78");
void func_0023ed78(void) { menu_pad_map_pushed = 0; D_0035eb81 = 1; }
}  // namespace n0023ed78

// 0023ed90 (was src/anon/tiny.cpp)
namespace n0023ed90 {
extern u32 D_0035eb81 asm("D_0035eb81");
/*TARGET 0023ed90*/
void set_global_byte1(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z16set_global_byte1jjjj");
void set_global_byte1(u32 a0, u32 a1, u32 a2, u32 a3) {  // set_global_byte1
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&D_0035eb81 = (u8)v;
}
}  // namespace n0023ed90

// 0023eda0 (was gap)
namespace n0023eda0 {
extern u8 D_0035eb81 asm("D_0035eb81");
void func_0023eda0(void) asm("func_0023eda0");
void func_0023eda0(void) { D_0035eb81 = 0; }
}  // namespace n0023eda0

// 0023edb0 (was src/anon/batch_w15.cpp)
namespace n0023edb0 {
// 0x002374c8: definition moved into src/anon/unit_00237068.cpp

extern u32 tz_menu_allocator asm("tz_menu_allocator");
extern u32 tz_layout_saved_allocator asm("tz_layout_saved_allocator");
extern u8 tz_layout_nest_count asm("tz_layout_nest_count");
// Menu: switches the menu allocator, remembering the old one (or counts nested calls
// with the same one).
/*TARGET 0023edb0*/
void menu_set_allocator(u32 x) asm("menu_set_allocator");
void menu_set_allocator(u32 x) {
    u32 cur = tz_menu_allocator;
    if (cur != x) {
        if (cur) tz_layout_saved_allocator = cur;
        tz_menu_allocator = x;
        return;
    }
    tz_layout_nest_count++;
}
}  // namespace n0023edb0

// 0023ede8 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023ede8 {
extern u8  tz_layout_nest_count asm("tz_layout_nest_count");
extern u32 tz_menu_allocator asm("tz_menu_allocator");
extern u32 tz_layout_saved_allocator asm("tz_layout_saved_allocator");
// Ends a layout block: lowers the nesting count, and at the outermost level restores the
// saved menu allocator.
/*TARGET 0023ede8*/
void Tz__Layout__End() asm("_Z15Tz__Layout__Endv");
void Tz__Layout__End() {
    u32 t7 = tz_layout_nest_count;
    u32 t6 = t7 - 1;
    t7 = (u32)((s32)(t7 << 24) >> 24);
    if (t7 != 0) {
        tz_layout_nest_count = (u8)t6;
        return;
    }

    u32 v = tz_layout_saved_allocator;
    if (v != 0) {
        tz_menu_allocator = v;
    } else {
        tz_menu_allocator = 0;
    }
    tz_layout_saved_allocator = 0;
}
}  // namespace n0023ede8

// 0023ee30 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023ee30 {
extern u32 tz_menu_allocator asm("tz_menu_allocator");
// Allocates menu memory through the menu allocator, passing the caller address for
// debugging.
/*TARGET 0023ee30*/
u32 menu_alloc_caller(u32 a0) asm("_Z17menu_alloc_callerj");
u32 menu_alloc_caller(u32 a0) {
    u32 a1 = a0;
    u32 a2 = (u32)__builtin_return_address(0);
    a0 = tz_menu_allocator;
    u32 t7 = *(u32*)a0;
    u32 v0 = *(u32*)t7;
    return ((u32(*)(u32, u32, u32))v0)(a0, a1, a2);
}
}  // namespace n0023ee30

// 0023ee68 (was src/anon/tiny_auto80_solver.cpp)
namespace n0023ee68 {
void menu_free_if_set(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z16menu_free_if_setjjjjjjjj");
/*TARGET 0023ee68*/
void menu_free_if_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16menu_free_if_setjjjjjjjj");
extern u32 D_0035eb88_ee68 asm("tz_menu_allocator");
// Frees a menu memory block through the menu allocator, if the pointer is set.
void menu_free_if_set(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    if (a0 != 0) {
        u32 obj = D_0035eb88_ee68;
        void (**vt)() = *(void (***)())obj;
        ((void (*)(u32, u32, u32, u32, u32, u32, u32, u32))vt[1])(obj, a0, a2, a3, a4, a5, a6, a7);
    }
}
}  // namespace n0023ee68

// 0023eea0 (was src/anon/batch_wcx.cpp)
namespace n0023eea0 {
// 0x0022f308: definition moved into src/anon/unit_0022d358.cpp
extern u32 tz_menu_allocator asm("tz_menu_allocator");
void func_001391c8(u8*, u32, u32) asm("func_001391c8");
void func_00236a58(u8*, u32, u32) asm("func_00236a58");
void func_0023c100(u8*, u32, u8*, u32) asm("func_0023c100");
void func_0023f070(u8*, u32, s32) asm("func_0023f070");
void Tz__Layout__update(u8*) asm("Tz__Layout__update");
// Creates a menu layout: sets up its image and layout data, plays animation `d` and
// updates it.
/*TARGET 0023eea0*/
void Tz__Layout__create(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e) asm("Tz__Layout__create");
void Tz__Layout__create(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e)
{
    func_001391c8(p, a, e);
    u8* q = p + 24;
    func_00236a58(q, c, tz_menu_allocator);
    func_0023c100(p + 48, b, q, tz_menu_allocator);
    ((TzLayout*)p)->shown_num = -10;
    ((TzLayout*)p)->field_9c = -10;
    func_0023f070(p, d, -1);
    ((TzLayout*)p)->changed = 0;
    Tz__Layout__update(p);
}
}  // namespace n0023eea0

// 0023ef50 (was src/anon/batch_w1517.cpp)
namespace n0023ef50 {
char* GetImage_w1517(void* t, s32 i) asm("_ZN2YI12IMAGE_FREEZE8GetImageEi");
struct ImgSub_w1517 { u8 pad[0x28]; void* img; char* Get(s32 i) { return GetImage_w1517(img, i); } };
struct T_0023ef50 { u8 pad[0x28]; s32 n; u8 p2[4]; ImgSub_w1517 sub; };
// Turns on the image cache flag of every layout entry.
/*TARGET 0023ef50*/
void Tz__Layout__SetImageCache(T_0023ef50* a0) asm("Tz__Layout__SetImageCache");
void Tz__Layout__SetImageCache(T_0023ef50* a0) {  // list_enable_all
    s32 n = a0->n;
    for (s32 i = 0; i < n; i++) {
        a0->sub.Get(i)[400] = 1;
    }
}
}  // namespace n0023ef50

// 0023efb8 (was src/anon/batch_wcx.cpp)
namespace n0023efb8 {
void Tz__Layout__update(u8*) asm("Tz__Layout__update");
void YI__LAYOUT__Control(u8*) asm("YI__LAYOUT__Control");
s32 YI__LAYOUT__isPlaying(u8*) asm("YI__LAYOUT__isPlaying");
void func_0023f108(u8*) asm("func_0023f108");
typedef void (*VFn)(u8*);
// Layout update: updates and runs the layout; when it stops playing, starts the queued
// next layout if there is one, otherwise calls the layout's end handler.
/*TARGET 0023efb8*/
void layout_full_control(u8* p) asm("layout_full_control");
void layout_full_control(u8* p)
{
    Tz__Layout__update(p);
    u8* q = p + 48;
    YI__LAYOUT__Control(q);
    TzLayout* l = (TzLayout*)p;
    if (l->changed) l->changed = 0;
    if (YI__LAYOUT__isPlaying(q)) return;
    if (l->nextNum != -1) {
        func_0023f108(p);
        Tz__Layout__update(p);
        YI__LAYOUT__Control(q);
        l->changed = 1;
    } else {
        (*(VFn*)(*(u8**)p + 20))(p);
    }
}
}  // namespace n0023efb8

// 0023f058 (was gap)
namespace n0023f058 {
void YI__LAYOUT__Draw(u8* p) asm("YI__LAYOUT__Draw");
void func_0023f058(u8* p) asm("func_0023f058");
void func_0023f058(u8* p) { YI__LAYOUT__Draw(p + 48); }
}  // namespace n0023f058

// 0023f070 (was src/anon/batch_w34.cpp)
namespace n0023f070 {
void Layout_setNum(void*, s32, s32) asm("_ZN2Tz6Layout6setNumEii");
// vu_store_w_splat
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void Tz__Layout__setNextNum(void*, s32) asm("Tz__Layout__setNextNum");
/*TARGET 0023f070*/
// 0x002342f0: definition moved into src/anon/unit_002335e8.cpp

void Layout_setNum(void* l, s32 n, s32 m) asm("_ZN2Tz6Layout6setNumEii");
// 0x002342f0: definition moved into src/anon/unit_002335e8.cpp

void Layout_setNum(void* l, s32 n, s32 m) {
    dk_obj2d_is_registered(l);
    ((TzLayout*)l)->num = n;
    ((TzLayout*)l)->shown_num = n;
    Tz__Layout__setNextNum(l, m);
}
}  // namespace n0023f070

// 0023f0c0 (was src/tozawa/layout.cpp)
namespace Tz { // method 0023f0c0
/*TARGET 0023f0c0*/
s32 Layout::getNum() { return reinterpret_cast<TzLayout*>(this)->num; }
}  // Tz

// 0023f0c8 (was src/anon/batch_w16.cpp)
namespace n0023f0c8 {
u32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
/*TARGET 0023f0c8*/
// 0x00237640: definition moved into src/anon/unit_00237068.cpp

void Tz__Layout__setNextNum(u8* p, u32 v) asm("Tz__Layout__setNextNum");
// 0x00237640: definition moved into src/anon/unit_00237068.cpp

void Tz__Layout__setNextNum(u8* p, u32 v) {
    dk_obj2d_is_registered(p);
    ((TzLayout*)p)->nextNum = v;
}
}  // namespace n0023f0c8

// 0023f100 (was src/tozawa/layout.cpp)
namespace Tz { // method 0023f100
/*TARGET 0023f100*/
s32 Layout::getNextNum() { return reinterpret_cast<TzLayout*>(this)->nextNum; }
}  // Tz

// 0023f108 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0023f108 {
u32 Tz_Layout_setNum(u32, u32, u32, u32) asm("_ZN2Tz6Layout6setNumEii");
// Menu layout: switches the layout to its queued next number and marks it changed.
/*TARGET 0023f108*/
u32 func_0023f108(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023f108jjjj");
u32 func_0023f108(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 layout = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (-1));
    r16 = layout;
    r5 = ((TzLayout*)layout)->nextNum;
    r2 = Tz_Layout_setNum(layout, r5, r6, r7);
    r15 = (u32)((s32)0u + (1));
    ((TzLayout*)r16)->changed = (u8)r15;
    return r2;
}
}  // namespace n0023f108

// 0023f140 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0023f140 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns whether the menu layout has changed to the next one.
/*TARGET 0023f140*/
u32 Tz__Layout__isChgNext(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21Tz__Layout__isChgNextjjjj");
u32 Tz__Layout__isChgNext(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r2 = ((TzLayout*)r16)->changed;
    return r2;
}
}  // namespace n0023f140

// 0023f168 (was src/anon/tiny_auto80_queue.cpp)
namespace n0023f168 {
u32 YI__LAYOUT__SetNumber(...) asm("YI__LAYOUT__SetNumber");
// Menu layout: shows the queued number once and clears the changed flag.
/*TARGET 0023f168*/
void Tz__Layout__update(u32 a0) asm("_Z18Tz__Layout__updatej");
void Tz__Layout__update(u32 a0) {
    s32 shown_num = -10;
    TzLayout* l = (TzLayout*)a0;
    if (l->shown_num != shown_num) {
        YI__LAYOUT__SetNumber(l->layout, l->num);
        l->shown_num = shown_num;
        l->changed = 0;
    }
}
}  // namespace n0023f168

// 0023f1b0 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n0023f1b0 {
u32 dk_obj2d_is_registered(u32, u32, u32, u32) asm("_Z22dk_obj2d_is_registeredjjjj");
// Returns the address of the part 48 bytes into a menu model object (the registered
// check result is not used).
/*TARGET 0023f1b0*/
u32 func_0023f1b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_0023f1b0jjjj");
u32 func_0023f1b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = dk_obj2d_is_registered(r4, r5, r6, r7);
    r16 = (u32)((s32)r16 + (48));
    r2 = r16;
    return r2;
}
}  // namespace n0023f1b0

// 0023f1e0 (was src/anon/batch_wcx2.cpp)
namespace n0023f1e0 {
u32 func_0023aa78(u8*) asm("func_0023aa78");
// 0x002395b8: definition moved into src/anon/unit_002384f8.cpp

struct Snd23 {
    u8 pad[24];
    u32 bank;
    u32 voice;
    u32 f32_;
    s32 f36;
    u8 pad2[4];
    s16 ids[3];
    s16 sel[3];
    s16 cur;
    u8 pad3[2];
    u32 color;
    s32 len;
    u32 f68;
};
void func_001391c8(Snd23*, u32, u32) asm("func_001391c8");
void Tz__LayMsg__SetLayNum(Snd23*, u32) asm("Tz__LayMsg__SetLayNum");
// copy_3halfwords_44
void Tz__LayMsg__SetSeqNum(Snd23*, u32) asm("Tz__LayMsg__SetSeqNum");
// copy_3halfwords_50
u8* func_0023f1b0(u32) asm("func_0023f1b0");
u32 YI__LAYOUT__SearchSequence(u8*, s16, s32) asm("YI__LAYOUT__SearchSequence");
void Tz__LayMsg__setMsg_2(Snd23*, u32, u32) asm("Tz__LayMsg__setMsg_2");
s32 func_0023aa58(u32) asm("func_0023aa58");
void laybase_set_field48(Snd23*, s32) asm("laybase_set_field48");
void laybase_set_field28(Snd23*, s32) asm("laybase_set_field28");
void entry_set_field68(Snd23*, u32) asm("entry_set_field68");
void func_001395e8(Snd23*) asm("func_001395e8");
void func_00139610(Snd23*) asm("func_00139610");
void func_00139638(Snd23*) asm("func_00139638");
// Creates a layout message: sets its layout and sequence numbers, text, colour and voice
// bank.
/*TARGET 0023f1e0*/
void Tz__LayMsg__create(Snd23* p, u32 a1, u32 bank, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) asm("Tz__LayMsg__create");
void Tz__LayMsg__create(Snd23* p, u32 a1, u32 bank, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3)
{
    func_001391c8(p, a1, t3);
    p->bank = bank;
    Tz__LayMsg__SetLayNum(p, a3);  // copy_3halfwords_44
    Tz__LayMsg__SetSeqNum(p, t0);  // copy_3halfwords_50
    s32 id = ((SprInfo878*)func_0023f1b0(p->bank))->cur_seq;
    p->voice = 0;
    for (s32 i = 0; i < 3; i++) {
        if (id == p->ids[i]) p->voice = YI__LAYOUT__SearchSequence(func_0023f1b0(p->bank), p->sel[i], 0);
    }
    p->cur = id;
    p->f36 = -1;
    p->f32_ = 0;
    Tz__LayMsg__setMsg_2(p, t1, t2);
    p->color = 0x80e5e5e5;
    s32 n = func_0023aa58(p->voice);
    p->len = n > 0 ? n : 15;
    laybase_set_field48(p, 0);
    laybase_set_field28(p, 1);
    p->f68 = 0;
    entry_set_field68(p, func_0023aa78((u8*)p->voice));
    func_001395e8(p);
    func_00139610(p);
    func_00139638(p);
}
}  // namespace n0023f1e0

// 0023f340, 0023f418 (were unwritten gaps: LayMsg update and draw)
namespace n0023f340 {
struct LM {
    void** vt;
    u8 pad4[8];
    u32 flags;      // 12
    u8 pad10[8];
    u32 bank;       // 24
    u32 voice;      // 28
    u32 f32_;       // 32
    s32 f36;        // 36
    u32 f40;        // 40
    s16 ids[3];     // 44
    s16 sel[3];     // 50
    s16 cur;        // 56
    u8 pad3[2];
    u32 color;      // 60
    s32 len;        // 64
    u32 f68;        // 68
    u32 f72;        // 72
};
s32 dk_obj2d_is_registered(u32) asm("dk_obj2d_is_registered");
u8* func_0023f1b0(u32) asm("func_0023f1b0");
u32 YI__LAYOUT__SearchSequence(u8*, s16, s32) asm("YI__LAYOUT__SearchSequence");
u32 func_0023aa78(u32) asm("func_0023aa78");
void entry_set_field68(LM*, u32) asm("entry_set_field68");
// Layout message follow: if the sprite bank's current sequence changed to one of the 3
// watched ids, sets the matching message; closes itself if the bank is gone.
void func_0023f340(LM* p) asm("func_0023f340");
void func_0023f340(LM* p) {
    if (p->f36 < 0 && p->f32_ == 0) return;
    if (dk_obj2d_is_registered(p->bank) == 0) {
        ((void (*)(LM*))p->vt[5])(p);
        p->voice = 0;
        return;
    }
    s32 id = ((SprInfo878*)func_0023f1b0(p->bank))->cur_seq;
    if (id == p->cur) return;
    for (s32 i = 0; i < 3; i++) {
        if (id == p->ids[i]) {
            u32 m = YI__LAYOUT__SearchSequence(func_0023f1b0(p->bank), p->sel[i], 0);
            p->voice = m;
            entry_set_field68(p, func_0023aa78(m));
            return;
        }
    }
}

void func_0023a9c0(u32, s32*, s32*) asm("func_0023a9c0");
s32 func_0023aa18(u32) asm("func_0023aa18");
s32 func_0023aa38(u32) asm("func_0023aa38");
u32 func_0023a918(u32) asm("func_0023a918");
struct SPR { u8 b[96]; };
void YS__MESSAGEDRAW__MESSAGEDRAW(SPR*, u32, u32, s32, u32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__set_line_space(SPR*, u32) asm("YS__MESSAGEDRAW__set_line_space");
void YS__MESSAGEDRAW__draw(SPR*, s32, s32, u32) asm("YS__MESSAGEDRAW__draw");
// Updates a menu layout message object: finds its sequence, sets the text colour and
// message and plays the voice if any.
void func_0023f418(LM* p) asm("func_0023f418");
void func_0023f418(LM* p) {
    u32 m = 0;
    if (p->f36 < 0 && p->f32_ == 0) return;
    if (dk_obj2d_is_registered(p->bank) == 0) return;
    for (s32 i = 0; i < 3; i++) {
        if (((SprInfo878*)func_0023f1b0(p->bank))->cur_seq == p->ids[i]) {
            m = YI__LAYOUT__SearchSequence(func_0023f1b0(p->bank), p->sel[i], 0);
            break;
        }
    }
    if (p->voice != m) {
        p->voice = m;
        entry_set_field68(p, func_0023aa78(m));
    }
    s32 x, y;
    func_0023a9c0(p->voice, &x, &y);
    if (p->flags & 0x10) {
        x += func_0023aa18(p->voice);
        y += func_0023aa38(p->voice);
    }
    u32 color = p->color;
    if (p->flags & 4) {
        u32 v = func_0023a918(p->voice);
        if (p->flags & 8) { v &= 0xff000000; color &= 0xffffff; color |= v; }
        else color = v;
    }
    SPR s;
    YS__MESSAGEDRAW__MESSAGEDRAW(&s, p->f40, p->f32_, p->len, p->f72);
    YS__MESSAGEDRAW__set_line_space(&s, p->f68);
    YS__MESSAGEDRAW__draw(&s, x, y, color);
}
}  // namespace n0023f340
