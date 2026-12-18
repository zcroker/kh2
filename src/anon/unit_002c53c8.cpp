/*
 * System overview: world map objects, exits and the Gummi Ship player on the world map (dk::WM_OBJ,
 *   dk::WM_EXIT, worldmap::Player).
 * What it does in the game: the world map objects are built from the standard object with a world
 *   map vtable; exits start the task that saves the screen and sets the Gummi stage; the player
 *   object is the Gummi Ship that flies over the map, turns toward and lands on a world, gets pushed
 *   back by barriers and starts the dark corridor effects.
 * Main functions: the WM_OBJ and WM_EXIT constructors, dk__WM_OBJ___OVR_pre_exec, the exit task,
 *   worldmap__Player__landingWorld/landingGumi/checkDark, _OVR_get_lockon_pos, _OVR_touch_barrier,
 *   and the player and event creators.
 * Globals: field_task_manager, dk_wm_exit_vtable, dk_wm_obj_vtable, worldmap_player_vtable.
 * Connections: the world map manager and libretto (unit_002be020.cpp) and the landing menu
 *   (unit_002c2228.cpp).
 */
// Linked unit 0x2c53c8-0x2c6120: the worldmap object file that holds the task starter
// 0x2c5418, two world-object classes (vtables 0x361c40 / 0x361ca0, kept as retail data),
// their factory 0x2c5710 and worldmap::Player (vtable 0x361d00). The file ends with the
// empty __tcf_0 (0x2c6118) of the local static vector in 0x2c5dc0.
// Bodies come from the old split files named above each function. Every callee and global
// is bound by asm label, one namespace per old file, so prototypes from different old files
// do not clash.
#include "../common/types.h"
#include "unit_002c53c8_obj.h"

// 002c53c8 (gap, never written): task callback started by 0x2c5418.
namespace n002c53c8 {
struct VT53c8 { void (*f0)(void*); };
struct M53c8 { VT53c8* vt; };
void clearDrawFrameDisable() asm("_ZN2dk21clearDrawFrameDisableEv");
void storeImage() asm("_ZN2dk10storeImageEv");
void setGumiBattleStageNo(u32) asm("setGumiBattleStageNo");
M53c8* getGumiMenuMode() asm("_Z15getGumiMenuModev");
void TASK__kill(u8*) asm("TASK__kill");
// World map exit task: saves the screen, sets the Gummi stage and kills itself.
void func_002c53c8(u8* t) asm("func_002c53c8");
void func_002c53c8(u8* t) {
    clearDrawFrameDisable();
    storeImage();
    setGumiBattleStageNo(((WmExitTask*)t)->stage_no);
    M53c8* m = getGumiMenuMode();
    m->vt->f0(m);
    TASK__kill(t);
}
}  // namespace n002c53c8

// 002c5418 (from src/anon/batch_w60.cpp)
namespace n002c5418 {
extern u32 field_task_manager asm("field_task_manager");
u8* func_00102788(u32, s32, u32, void (*)()) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
void func_002c53c8() asm("func_002c53c8");
void dk__WM_EXIT__jumpGumiMenu(u32 x) asm("dk__WM_EXIT__jumpGumiMenu");
void dk__WM_EXIT__jumpGumiMenu(u32 x) {
    ((WmExitTask*)func_00102788(field_task_manager, 0, 0x493e0, func_002c53c8))->stage_no = x;
}
}  // namespace n002c5418

// 002c5460 (from src/anon/batch_w4.cpp)
namespace n002c5460 {
void AREA__MapJump(u32, u32, u32, u32, u32) asm("AREA__MapJump");
void dk__WM_EXIT__jumpField(u32 a) asm("dk__WM_EXIT__jumpField");
void dk__WM_EXIT__jumpField(u32 a) {
    AREA__MapJump(a, 1, 0, 0, 0);
}
}  // namespace n002c5460

// 002c5488 (gap, C2 copy of 002c54c8) and 002c54c8 (from src/anon/tiny_auto80_solver.cpp)
namespace n002c54c8 {
extern u8 dk_wm_exit_vtable asm("dk_wm_exit_vtable");
u32 dk__WM_OBJ__WM_OBJ_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("dk__WM_OBJ__WM_OBJ_base");
// World map object constructor (second copy): builds the base world map object with its
// exit settings.
u32 func_002c5488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_002c5488");
u32 func_002c5488(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (5));
    r8 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__WM_OBJ__WM_OBJ_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_wm_exit_vtable;
    ((WmObj*)r16)->vt = r15;
    return r2;
}
// World map exit object constructor: builds the base world map object with its exit
// settings.
u32 dk__WM_EXIT__WM_EXIT(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("dk__WM_EXIT__WM_EXIT");
u32 dk__WM_EXIT__WM_EXIT(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15, r16;
    r7 = r6;
    r6 = (u32)((s32)0u + (5));
    r8 = (u32)((s32)0u + (3));
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))dk__WM_OBJ__WM_OBJ_base)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = (u32)&dk_wm_exit_vtable;
    ((WmObj*)r16)->vt = r15;
    return r2;
}
}  // namespace n002c54c8

// 002c5508 / 002c5558 (C2/C1, from src/anon/tiny_auto80_solver.cpp)
namespace n002c5508 {
extern u8 dk_wm_obj_vtable asm("dk_wm_obj_vtable");
u32 YS__STDOBJ__STDOBJ_base(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__STDOBJ__STDOBJ_base");
// World map object base constructor: standard object setup, world map vtable and flags,
// no effect.
u32 dk__WM_OBJ__WM_OBJ_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("dk__WM_OBJ__WM_OBJ_base");
u32 dk__WM_OBJ__WM_OBJ_base(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    WmObj* wmObj = (WmObj*)a0;
    u32 s1 = a4;
    u32 ret = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ__STDOBJ_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 flags = wmObj->flags_10c;
    u32 vt = (u32)&dk_wm_obj_vtable;
    wmObj->field_9f4 = s1;
    flags |= 0x200;
    wmObj->vt = vt;
    wmObj->flags_10c = flags;
    wmObj->effect = 0;
    return ret;
}
// World map object constructor: standard object setup, world map vtable and flags, no
// effect.
u32 dk__WM_OBJ__WM_OBJ(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("dk__WM_OBJ__WM_OBJ");
u32 dk__WM_OBJ__WM_OBJ(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    WmObj* wmObj = (WmObj*)a0;
    u32 s1 = a4;
    u32 ret = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__STDOBJ__STDOBJ_base)(a0, a1, a2, a3, a4, a5, a6, a7);
    u32 flags = wmObj->flags_10c;
    u32 vt = (u32)&dk_wm_obj_vtable;
    wmObj->field_9f4 = s1;
    flags |= 0x200;
    wmObj->vt = vt;
    wmObj->flags_10c = flags;
    wmObj->effect = 0;
    return ret;
}
}  // namespace n002c5508

// 002c55a8 (gap): getter of the word at +2548.
namespace n002c55a8 {
u32 func_002c55a8(WmObj* p) asm("func_002c55a8");
u32 func_002c55a8(WmObj* p) {
    return p->field_9f4;
}
}  // namespace n002c55a8

// 002c55b0 (from src/anon/tiny_auto80_queue.cpp)
namespace n002c55b0 {
u32 func_001dc9e0(...) asm("_ZN3ryj6EFFECT9is_activeEv");
u32 YS__OBJ___OVR_pre_exec(...) asm("YS__OBJ___OVR_pre_exec");
// World map object pre-update: drops its effect when it has finished, then runs the base
// pre-update.
void dk__WM_OBJ___OVR_pre_exec(u32 wmObj) asm("dk__WM_OBJ___OVR_pre_exec");
void dk__WM_OBJ___OVR_pre_exec(u32 wmObj) {
    u32 v = ((WmObj*)wmObj)->effect;
    if (v != 0) {
        if (func_001dc9e0(v) == 0) {
            ((WmObj*)wmObj)->effect = 0;
        }
    }
    YS__OBJ___OVR_pre_exec(wmObj);
}
}  // namespace n002c55b0

// 002c55f0 (from src/anon/tiny_wrappers_more.cpp)
namespace n002c55f0 {
u32 YS__STDOBJ___OVR_post_exec(u32, u32, u32, u32) asm("_Z26YS__STDOBJ___OVR_post_execjjjj");
u32 dk__WM_OBJ___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__WM_OBJ___OVR_post_exec");
u32 dk__WM_OBJ___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__STDOBJ___OVR_post_exec(a0, a1, a2, a3);
}
}  // namespace n002c55f0

// 002c5608 (from src/anon/tiny_leaf.cpp)
namespace n002c5608 {
// World map object: hides it.
void dk__WM_OBJ__hide_obj(u32 a0, u32 a1, u32 a2, u32 a3) asm("dk__WM_OBJ__hide_obj");
void dk__WM_OBJ__hide_obj(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r14 = 0u, r15 = 0u;
    r15 = ((WmObj*)r4)->flags_108;
    r14 = ((WmObj*)r4)->flags_10c;
    r15 = (u32)(r15 | 0x0042u);
    r14 = (u32)(r14 | 0x0100u);
    ((WmObj*)r4)->flags_108 = r15;
    ((WmObj*)r4)->flags_10c = r14;
}
}  // namespace n002c5608

// 002c5628 (from src/anon/auto200_999.cpp)
namespace n002c5628 {
// World map object: makes it visible.
void dk__WM_OBJ__show_obj(u32 wmObj) asm("dk__WM_OBJ__show_obj");
void dk__WM_OBJ__show_obj(u32 wmObj) {
    u32 v1 = ((WmObj*)wmObj)->flags_108;
    u32 v2 = ((WmObj*)wmObj)->flags_10c;
    v1 &= 0xfffffffdu;
    v1 &= 0xffffffbfu;
    v2 &= 0xfffffeffu;
    ((WmObj*)wmObj)->flags_108 = v1;
    ((WmObj*)wmObj)->flags_10c = v2;
}
}  // namespace n002c5628

// 002c5658 (from src/anon/batch_w38.cpp)
namespace n002c5658 {
void func_001dc978(void*, f32) asm("_ZN3ryj6EFFECT12fadeout_killEf");
void* ryj__PAX__start(u32, u32, s32, s32, s32, void*) asm("ryj__PAX__start");
// Starts an effect on a world map object, stopping its old effect first.
void wm_obj_start_effect(u8* p, u32 a, u32 b) asm("wm_obj_start_effect");
void wm_obj_start_effect(u8* p, u32 a, u32 b) {
    WmObj* o = (WmObj*)p;
    if (o->effect) func_001dc978((void*)o->effect, 10.0f);
    o->effect = (u32)ryj__PAX__start(a, b, 0, 1, 0x9c41, p);
}
}  // namespace n002c5658

// 002c56d0 (from src/anon/tiny_auto80_queue.cpp)
namespace n002c56d0 {
u32 YS__STDOBJ___OVR__destroy(...) asm("YS__STDOBJ___OVR__destroy");
u32 func_001dc920(...) asm("_ZN3ryj6EFFECT4killEv");
// World map object destroy: frees its effect, then runs the base destroy.
u32 dk__WM_OBJ___OVR__destroy(u32 a0) asm("dk__WM_OBJ___OVR__destroy");
u32 dk__WM_OBJ___OVR__destroy(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r15 = ((WmObj*)r4)->effect;
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32))func_001dc920)(r4);
        ((WmObj*)r16)->effect = 0u;
    }
    r4 = r16;
    return ((u32(*)(u32))YS__STDOBJ___OVR__destroy)(r4);
}
}  // namespace n002c56d0

// 002c5710 (gap): factory for the two object classes, by the entry's type byte.
// The classes are real here only for the new-expressions: their C1 constructors are
// 0x2cb3f8 and 0x2c54c8 (equated below), operator new is AREA::Alloc.
namespace n002c5710 {
u8* AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
struct WObj3 {
    WObj3(u8*, u32, f32);
    static void* operator new(unsigned int s) { return AREA_Alloc(s); }
    u8 pad[2560];
};
struct WObj1 {
    WObj1(u8*, u32, f32);
    static void* operator new(unsigned int s) { return AREA_Alloc(s); }
    u8 pad[2560];
};
asm("_ZN9n002c57105WObj3C1EPhjf = dk__WM_EXIT__WM_EXIT");
asm("_ZN9n002c57105WObj1C1EPhjf = dk__WM_GUMI__WM_GUMI");
// World map: creates the world map object of the kind in the entry (kinds 1 and 3 only).
u8* func_002c5710(u8* e, u32 a, f32 f) asm("func_002c5710");
u8* func_002c5710(u8* e, u32 a, f32 f) {
    u8* r = 0;
    switch (e[5]) {
    case 0: break;
    case 1: r = (u8*)new WObj1(e, a, f); break;
    case 2: break;
    case 3: r = (u8*)new WObj3(e, a, f); break;
    }
    return r;
}
}  // namespace n002c5710

// 002c57d8 (gap, C2 copy of 002c5850) and 002c5850 (from src/anon/batch_w43.cpp)
namespace n002c5850 {
void YS__PLAYER__ctor_b(void*, u32, s32, u32, u32) asm("YS__PLAYER__ctor_b");
extern void* worldmap_player_vtable[] asm("worldmap_player_vtable");
void YS__FIELD_COMMAND__set_minigame(u32, s32, s32) asm("YS__FIELD_COMMAND__set_minigame");
// World map player constructor (second copy): builds the Gummi ship player and clears
// its dash and dark effects.
void func_002c57d8(u8* p, u32 a, u32 b, u32 c) asm("func_002c57d8");
void func_002c57d8(u8* p, u32 a, u32 b, u32 c) {
    YS__PLAYER__ctor_b(p, a, 11, b, c);
    WmPlayer* q = (WmPlayer*)p;
    q->vtbl = worldmap_player_vtable;
    q->flags_588 |= 0x20000000;
    q->field_bc4 = 0;
    q->dash_effect = 0;
    q->dark_effect[0] = 0;
    q->dark_effect[1] = 0;
    YS__FIELD_COMMAND__set_minigame((u32)q->field_cmd, 0, 0);
    q->flags_abc |= 0x10;
}
// World map player constructor: builds Sora as a world map Gummi ship player, clears his
// dash and dark effects and disables the field minigame commands.
void worldmap__Player__ctor(u8* p, u32 a, u32 b, u32 c) asm("worldmap__Player__ctor");
void worldmap__Player__ctor(u8* p, u32 a, u32 b, u32 c) {
    YS__PLAYER__ctor_b(p, a, 11, b, c);
    WmPlayer* q = (WmPlayer*)p;
    q->vtbl = worldmap_player_vtable;
    q->flags_588 |= 0x20000000;
    q->field_bc4 = 0;
    q->dash_effect = 0;
    q->dark_effect[0] = 0;
    q->dark_effect[1] = 0;
    YS__FIELD_COMMAND__set_minigame((u32)q->field_cmd, 0, 0);
    q->flags_abc |= 0x10;
}
}  // namespace n002c5850

// 002c58c8 (from src/anon/batch_w11.cpp)
namespace n002c58c8 {
void func_001780d8(void*, void*, void*) asm("_ZN2YS6PLAYER15_OVR_initializeEv");
void func_0016bd60(void*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
void worldmap__ObjCamera__create(void*, u32) asm("worldmap__ObjCamera__create");
// World map object camera start: runs the base start, changes to action 47 and creates the camera.
void ObjCamera_start(u8*, void*, void*) asm("_ZN8worldmap9ObjCamera5startEPNS_6PlayerEPN2YS3PADE");
void ObjCamera_start(u8* self, void* pl, void* pad) {
    func_001780d8(self, pl, pad);
    func_0016bd60(self, 47);
    worldmap__ObjCamera__create(self, ((WmPlayer*)self)->field_b38);
}
}  // namespace n002c58c8

// 002c5900 (from src/anon/batch_w55.cpp)
namespace n002c5900 {
void func_001bc778(u8*) asm("_ZN2YS12COMMAND_MENU5clearEv");
s32 func_00190140(u8*) asm("_ZNK2YS6TARGET8is_existEv");
u8* YS__COMMAND_MENU__add(u8*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
void func_00178888(u8*) asm("_ZN2YS6PLAYER12_OVR_controlEv");
// World map player control: sets up its command menu entries and runs the player
// control.
void worldmap__Player___OVR_control(u8* p) asm("worldmap__Player___OVR_control");
void worldmap__Player___OVR_control(u8* p) {
    u8* s = (u8*)&((WmPlayer*)p)->field_cmd->menu[10];
    func_001bc778(s);
    u8* r;
    if (func_00190140(((WmPlayer*)p)->target_src + 4)) r = YS__COMMAND_MENU__add(s, 582, 0, 1);
    else r = YS__COMMAND_MENU__add(s, 583, 0, 1);
    r[6] = 4;
    func_00178888(p);
}
}  // namespace n002c5900

// 002c5980 (gap): vtable slot after 002c5900; picks the target id and calls 002c5a48.
namespace n002c5980 {
void YS__PLAYER___OVR_exec(u8*) asm("YS__PLAYER___OVR_exec");
u8* YS__COMMAND_ELEM__Get(u32) asm("_Z21YS__COMMAND_ELEM__Getjjjj");
void worldmap__Player__update_landing_info(u8*, s32) asm("worldmap__Player__update_landing_info");
struct CmdElemV { u16 field_0; u16 kind; };
// World map player update: runs the player update and refreshes the command for the
// targeted world.
void func_002c5980(u8* p) asm("func_002c5980");
void func_002c5980(u8* p) {
    s32 id = 0;
    YS__PLAYER___OVR_exec(p);
    s32* t = (s32*)((WmPlayer*)p)->target_src;
    if (t[0] == 2) id = t[1];
    WmCmdSlot* s = &((WmPlayer*)p)->field_cmd->slot;
    CmdElemV* r = (CmdElemV*)YS__COMMAND_ELEM__Get(s->elem_id);
    u16 k = r->kind;
    if (k == 159 || k == 518) id = *s->field_2c;
    worldmap__Player__update_landing_info(p, id);
}
}  // namespace n002c5980

// 002c5a08 (gap): vtable slot after 002c5980.
namespace n002c5a08 {
void YS__PLAYER___OVR_post_exec(u8*) asm("_Z26YS__PLAYER___OVR_post_execjjjj");
void ryj_effect_slot_clear_if_dead(u8*) asm("ryj_effect_slot_clear_if_dead");
u32 func_001849b8(u8*) asm("_ZN2YS3OBJ10get_groundEv");
void worldmap__Player__checkDark(u8*, u32) asm("worldmap__Player__checkDark");
// World map player after update: runs the base step, clears a finished dash effect and checks for darkness.
void func_002c5a08(u8* p) asm("func_002c5a08");
void func_002c5a08(u8* p) {
    YS__PLAYER___OVR_post_exec(p);
    ryj_effect_slot_clear_if_dead((u8*)&((WmPlayer*)p)->dash_effect);
    worldmap__Player__checkDark(p, func_001849b8(p));
}
}  // namespace n002c5a08

// 002c5a48 (from src/anon/batch_w1673.cpp)
namespace n002c5a48 {
struct S5a48b { u8 pad[4]; u8 v; };
struct S5a48 { u8 pad[0x588]; s32 a; u32 b; u8 pad2[0xaf8-0x590]; S5a48b* p; };
s32 YS__OBJ__is_exist(S5a48*) asm("YS__OBJ__is_exist");
s32 worldmap__Event__isActive() asm("worldmap__Event__isActive");
s32 func_002c1b48(S5a48*) asm("func_002c1b48");
void dk__WM_LANDING_INFO__start(s32) asm("dk__WM_LANDING_INFO__start");
void func_002c8648() asm("func_002c8648");
void dk__WM_GLANDING_INFO__start(s32) asm("dk__WM_GLANDING_INFO__start");
void func_002ca0a8() asm("func_002ca0a8");
// World map: shows or hides the landing info windows (normal and gummi) for the object
// the player ship is near.
void worldmap__Player__update_landing_info(void* self, S5a48* o) asm("worldmap__Player__update_landing_info");
void worldmap__Player__update_landing_info(void* self, S5a48* o) {
    if (worldmap__Event__isActive() != 0) return;
    s32 s1 = -1;
    s32 s2 = -1;
    if (YS__OBJ__is_exist(o) != 0) {
        if (o->a < 0) {
            s1 = o->p->v;
        } else {
            u32 bb = o->b; if ((u8)(bb & 1)) s2 = func_002c1b48(o);
        }
    }
    if (s1 >= 0) dk__WM_LANDING_INFO__start(s1); else func_002c8648();
    if (s2 >= 0) dk__WM_GLANDING_INFO__start(s2); else func_002ca0a8();
}
}  // namespace n002c5a48

// 002c5b20 (from src/anon/batch_w97.cpp)
namespace n002c5b20 {
struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline Vq vsub(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
typedef YsTargetTail Quad2c5;
typedef YsTarget Rec2c5;
typedef WmTargetSrc Src2c5;
struct Msg2c5 { u16 f0; u16 id; };
void worldmap__Player__landingGumi(u8*, u8*) asm("worldmap__Player__landingGumi");
void worldmap__Player__landingWorld(u8*, u8*) asm("worldmap__Player__landingWorld");
void func_0016bd60(u8*, s32) asm("_ZN2YS3OBJ13change_actionENS_6ACTION2IDE");
s32 func_00190140(Rec2c5*) asm("_ZNK2YS6TARGET8is_existEv");
void func_002f1990(u8*) asm("func_002f1990");
Vq YS__TARGET__get_pos(const void*) asm("YS__TARGET__get_pos");
const Vq* YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
void worldmap__Warp__start(u8*, u8*, Rec2c5*) asm("worldmap__Warp__start");
// Handles a command message for the world map player (Gummi Ship): lands on a world or
// Gummi route, or starts a warp to the target.
void worldmap__Player___OVR_exec_command_player(u8* o, Msg2c5* m) asm("worldmap__Player___OVR_exec_command_player");
void worldmap__Player___OVR_exec_command_player(u8* o, Msg2c5* m) {
    switch (m->id) {
    case 518:
        worldmap__Player__landingGumi(o, (u8*)&((WmPlayer*)o)->field_cmd->field_c);
        break;
    case 159:
        worldmap__Player__landingWorld(o, (u8*)&((WmPlayer*)o)->field_cmd->field_c);
        break;
    case 582: {
        Rec2c5* sr = &((Src2c5*)((WmPlayer*)o)->target_src)->r;
        ((WmPlayer*)o)->target.obj = sr->obj;
        ((WmPlayer*)o)->target.tail = sr->tail;
        Rec2c5* r = &((WmPlayer*)o)->target;
        if (func_00190140(r)) {
            func_002f1990((u8*)&((WmPlayer*)o)->dash_effect);
            Vq d = vsub(YS__TARGET__get_pos(r), *YS__OBJ__get_pos((u32)o));
            worldmap__Warp__start(((WmPlayer*)o)->warp, o, r);
        }
        break;
    }
    case 583:
        func_0016bd60(o, 59);
        break;
    }
}
}  // namespace n002c5b20

// 002c5c50 (from src/anon/batch_w79.cpp)
namespace n002c5c50 {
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
Q16* YS__OBJ__get_pos(void*) asm("YS__OBJ__get_pos");
void func_00178cf8_1(void*) asm("YS__PLAYER__move_stop");
u32 func_0016a020(u32) asm("func_0016a020");
s32 func_002c5d38(void*, u32) asm("func_002c5d38");
void func_002c8648(void) asm("func_002c8648");
void func_002ca0a8(void) asm("func_002ca0a8");
void YS__TARGET__get_pos(Q16*, void*) asm("YS__TARGET__get_pos");
void func_0016aef0(void*, Q16*) asm("func_0016aef0");
void func_002c5190(void*) asm("func_002c5190");
void func_002c17a0(void) asm("func_002c17a0");
// Lands the world map Gummi Ship on world `b`: works out the target point and starts the
// landing menu.
void worldmap__Player__landingWorld(void* a, u32* b) asm("worldmap__Player__landingWorld");
void worldmap__Player__landingWorld(void* a, u32* b) {
    func_00178cf8_1(a);
    if (func_002c5d38(a, func_0016a020(*b)) != 0) {
        func_002c8648();
        func_002ca0a8();
        return;
    }
    {
        Q16 d;
        Q16 t;
        YS__TARGET__get_pos(&t, b);
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(&d), "r"(&t), "r"(YS__OBJ__get_pos(a)) : "memory");
        ((s32*)&d)[1] = 0;
        asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\t"
                     "vaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\t"
                     "vaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t"
                     "vmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                     : : "r"(&d) : "$8", "$f0", "memory");
        func_0016aef0(a, &d);
        func_002c5190(b);
        func_002c17a0();
    }
}
}  // namespace n002c5c50

// 002c5d38 (from src/anon/auto80_199_queue.cpp)
namespace n002c5d38 {
u32 func_001b8958(u32) asm("func_001b8958");
void worldmap__Event__create(u32) asm("worldmap__Event__create");
// Starts a world map event for id `a1`: only ids 930 (creates event 1837) and 1110 do anything,
// and only when their story flags (func_001b8958) allow. Returns 1 if an event was created, else
// 0.
u32 func_002c5d38(u32 a0, u32 a1) asm("func_002c5d38");
u32 func_002c5d38(u32 a0, u32 a1) {
    (void)a0;
    u32 s0 = a1;

    if (a1 == 930) {
        if (func_001b8958(1) != 0) {
            if (func_001b8958(2) == 0) {
                worldmap__Event__create(1837);
                return 1;
            }
        }
    }

    if (s0 != 1110) {
        goto fail;
    }

    if (func_001b8958(53) == 0) {
        goto fail;
    }

    if (func_001b8958(55) != 0) {
        goto fail;
    }

    worldmap__Event__create(1836);
    return 1;

fail:
    return 0;
}
}  // namespace n002c5d38

// 002c5dc0 (from src/anon/batch_w257.cpp)
namespace n002c5dc0 {
#define QCOPY257(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV257 {
    f32 x, y, z, w;
    QV257() {}
    QV257(const QV257& o) { QCOPY257(this, &o); }
} __attribute__((aligned(16)));
static inline QV257 operator-(const QV257& a, const QV257& b) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 normalize257(QV257* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)" : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline __attribute__((always_inline)) void set4_257(QV257* v, f32 x, f32 y, f32 z, f32 w) { v->x = x; v->y = y; v->z = z; v->w = w; }
// The fixed direction is a real local static (guard 0x1e2bd80, object 0x1e2bd90); its empty
// destructor gives the empty __tcf_0 at 0x2c6118, which gcc places at the end of the file.
struct Dir257 : QV257 {
    Dir257(f32 x_, f32 y_, f32 z_, f32 w_) { set4_257(this, x_, y_, z_, w_); }
    ~Dir257() {}
};
void YS__PLAYER__move_stop(u8*) asm("YS__PLAYER__move_stop");
QV257 YS__TARGET__get_pos(u32*) asm("YS__TARGET__get_pos");
QV257* YS__OBJ__get_pos(u8*) asm("YS__OBJ__get_pos");
void func_0016aef0(u8*, QV257*) asm("func_0016aef0");
void func_002cb0e8(u32*, QV257*, f32) asm("func_002cb0e8");
u32 func_002c1b48(u32) asm("func_002c1b48");
void func_002cab98(u32) asm("func_002cab98");
void func_002c17a0(void) asm("func_002c17a0");
// World map player: stops the ship and turns it toward the target world before landing.
void worldmap__Player__landingGumi(u8* a0, u32* a1) asm("worldmap__Player__landingGumi");
void worldmap__Player__landingGumi(u8* a0, u32* a1) {
    YS__PLAYER__move_stop(a0);
    QV257 d = YS__TARGET__get_pos(a1) - *YS__OBJ__get_pos(a0);
    d.y = 0.0f;
    normalize257(&d);
    func_0016aef0(a0, &d);
    static Dir257 dir(0.0f, 0.0f, 1.0f, 0.0f);
    func_002cb0e8(a1, &dir, 0.0f);
    func_002cab98(func_002c1b48(*a1));
    func_002c17a0();
}
#undef QCOPY257
}  // namespace n002c5dc0

// 002c5ed8 (from src/anon/auto80_199_queue.cpp)
namespace n002c5ed8 {
u32 func_001050d8(...) asm("_ZN4AREA5AllocEj");
u32 func_00167f18(...) asm("func_00167f18");
void worldmap__Player__ctor(f32, u32, u32, u32, u32) asm("worldmap__Player__ctor");
// Creates the world map player object.
u32 func_002c5ed8(u32 a0, u32 a1, f32 a2) asm("func_002c5ed8");
u32 func_002c5ed8(u32 a0, u32 a1, f32 a2) {
    u32 s1 = a0;
    u32 s2 = a1;
    f32 f20 = a2;
    u32 result = func_001050d8(3040);
    u32 v0 = func_00167f18(0);
    worldmap__Player__ctor(f20, result, s1, v0, s2);
    return result;
}
}  // namespace n002c5ed8

// 002c5f48 .. 002c5fa0 (from src/anon/tiny_wrappers_more.cpp)
namespace n002c5f48 {
u32 YS_OBJ_ControlOff(u32, u32, u32, u32) asm("_ZN2YS3OBJ10ControlOffEi");
u32 YS_OBJ_ControlOn(u32, u32, u32, u32) asm("_ZN2YS3OBJ9ControlOnEi");
u32 YS__SINGLETON_EFFECT__start_bind(u32, u32, u32, u32) asm("YS__SINGLETON_EFFECT__start_bind");
u32 YS__SINGLETON_EFFECT__loop_end(u32, u32, u32, u32) asm("YS__SINGLETON_EFFECT__loop_end");
u32 func_002c5f48(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002c5f48");
u32 func_002c5f48(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_ControlOff(0x00000000u, a1, a2, a3);
}
u32 func_002c5f60(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002c5f60");
u32 func_002c5f60(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS_OBJ_ControlOn(0x00000000u, a1, a2, a3);
}
u32 func_002c5f78(u32 wmPlayer, u32 a1, u32 a2, u32 a3) asm("func_002c5f78");
u32 func_002c5f78(u32 wmPlayer, u32 a1, u32 a2, u32 a3) {
    ((WmPlayer*)wmPlayer)->dash_effect = (u32)(0x00000000u);
    return YS__SINGLETON_EFFECT__start_bind((u32)&((WmPlayer*)wmPlayer)->dash_effect, 0x00000002u, wmPlayer, a3);
}
u32 worldmap__Player__endDash(u32 wmPlayer, u32 a1, u32 a2, u32 a3) asm("worldmap__Player__endDash");
u32 worldmap__Player__endDash(u32 wmPlayer, u32 a1, u32 a2, u32 a3) {
    return YS__SINGLETON_EFFECT__loop_end((u32)&((WmPlayer*)wmPlayer)->dash_effect, a1, a2, a3);
}
}  // namespace n002c5f48

// 002c5fb8 (from src/anon/batch_w207.cpp)
namespace n002c5fb8 {
void YS__OBJ__get_target_pos(void*) asm("_Z23YS__OBJ__get_target_posjjjj");
// Returns the world map player lock-on point: its target position raised by 3500.
u32 worldmap__Player___OVR_get_lockon_pos(f32* a) asm("worldmap__Player___OVR_get_lockon_pos");
u32 worldmap__Player___OVR_get_lockon_pos(f32* a) {
    YS__OBJ__get_target_pos(a);
    a[2] = a[2] + 3500.0f;
    return (u32)a;
}
}  // namespace n002c5fb8

// 002c5ff8 (from src/anon/batch_w35.cpp)
namespace n002c5ff8 {
void func_00143e50(void*, u16, u32) asm("func_00143e50");
void YS__BTLOBJ__set_hitback(void*, void*, f32) asm("YS__BTLOBJ__set_hitback");
// World map player hits a barrier: zeroes its velocity, gets a push vector from the barrier and
// applies a hit back of strength 1000.
void worldmap__Player___OVR_touch_barrier(u8* p, u32 a) asm("worldmap__Player___OVR_touch_barrier");
void worldmap__Player___OVR_touch_barrier(u8* p, u32 a) {
    f32 tmp[4] __attribute__((aligned(16)));
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(((WmPlayer*)p)->vel) : "memory");
    func_00143e50(tmp, a, 0);
    YS__BTLOBJ__set_hitback(p, tmp, 1000.0f);
}
}  // namespace n002c5ff8

// 002c6050 (from src/anon/batch_wcx.cpp)
namespace n002c6050 {
void YS__SINGLETON_EFFECT__start_bind(u8*, s32, u8*) asm("YS__SINGLETON_EFFECT__start_bind");
void YS__SINGLETON_EFFECT__loop_end_kill(u8*) asm("YS__SINGLETON_EFFECT__loop_end_kill");
// World map player: starts or ends the dark (corridor) effects by `k`.
void worldmap__Player__checkDark(u8* p, s32 k) asm("worldmap__Player__checkDark");
void worldmap__Player__checkDark(u8* p, s32 k)
{
    WmPlayer* q = (WmPlayer*)p;
    switch (k) {
    case 1: YS__SINGLETON_EFFECT__start_bind((u8*)&q->dark_effect[0], 5, p); YS__SINGLETON_EFFECT__loop_end_kill((u8*)&q->dark_effect[1]); break;
    case 2: YS__SINGLETON_EFFECT__loop_end_kill((u8*)&q->dark_effect[0]); YS__SINGLETON_EFFECT__start_bind((u8*)&q->dark_effect[1], 6, p); break;
    default: {
        for (s32 i = 0; i < 2; i++) YS__SINGLETON_EFFECT__loop_end_kill((u8*)&q->dark_effect[i]);
    }
    }
}
}  // namespace n002c6050

// 002c60f8 (from src/anon/tiny_jal_wrappers.cpp)
namespace n002c60f8 {
u32 func_001849b8(u32, u32, u32, u32) asm("_ZN2YS3OBJ10get_groundEv");
u32 worldmap__Player___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3) asm("worldmap__Player___OVR_post_exec");
u32 worldmap__Player___OVR_post_exec(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = func_001849b8(r4, r5, r6, r7);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
}  // namespace n002c60f8

