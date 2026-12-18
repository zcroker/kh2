/*
 * System overview: world map objects, story scenes ("libretto") and the world map manager.
 * What it does in the game: on the world map screen, places the world symbols, Gummi Ship and
 *   exits, applies their states, plays the small story scene widgets (libretto) with their motions,
 *   and starts and closes the whole world map (camera, root window, lock-on, data pack loading).
 * Main functions: worldmap__Libretto__start/leaveObj/startMotion/pushMotion
 *   (Libretto::leaveAllObj), worldmap__Obj__appear/next/applyStateAll,
 *   worldmap__Manager__readPack/read/initialize/exit.
 * Globals: worldmap_libretto_current, str_libretto_wm_bar_fmt, region_data_language, ys_player.
 * Connections: the world map landing menu and background helpers (unit_002c2228.cpp), the camera
 *   manager and the darkness (fade) effect.
 * Struct layouts: src/anon/unit_002be020_structs.hpp.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../worldmap/libretto.hpp"
#include "../worldmap/rootwindow.hpp"
#include "../worldmap/messagewidget.hpp"
#include "../ohori/sebank.hpp"
#include "unit_002be020_structs.hpp"

// ---- 002be020 from src/anon/auto80_199_queue.cpp
namespace n002be020 {
// Creates a world map object widget: leaves the old script object, hides the map and
// builds the widget.
u32 func_002be020(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z13func_002be020jjjjjjjj");
u32 func_002be020(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s17 = a0;
    u32 s19 = a1;
    u32 s18 = a2;

    worldmap__Libretto__leaveObj(s17);

    if (func_002be5b8(s17) == 0) {
        dk__Map__noDrawAll();
    }

    u32 s16 = func_001050d8(560);
    worldmap__ObjWidget__ObjWidget(s16, s18 | 0x40000000);

    u32 off = s19 << 2;
    off = off + s17;
    ((worldmap::Libretto*)off)->widgets[0] = s16;

    return func_002edfa8(s17 + 8, s16);
}
}  // namespace n002be020

// ---- 002be0b0 from src/anon/batch_w51.cpp
namespace n002be0b0 {
typedef void (*VFn)(void*);
void menu__Widget__unlink(void*, void*) asm("menu__Widget__unlink");
s32 func_002be5b8(void*) asm("func_002be5b8");
void dk__Map__drawAll(void) asm("dk__Map__drawAll");
void YS__DARKNESS__Init(void) asm("YS__DARKNESS__Init");
void worldmap__Obj__applyStateAll(void) asm("worldmap__Obj__applyStateAll");
// Removes story scene object `i` from the world map; when none are left, redraws the map
// and refreshes the world states.
void worldmap__Libretto__leaveObj(u8* p, s32 i) asm("worldmap__Libretto__leaveObj");
void worldmap__Libretto__leaveObj(u8* p, s32 i) {
    u8** slot = (u8**)((u8*)(i * 4) + (u32)p + 44);
    if (*slot) {
        menu__Widget__unlink(p + 8, *slot);
        if (*slot) (((worldmap::LibrettoChild*)*slot)->vt[1])(*slot);
        *slot = 0;
    }
    if (!func_002be5b8(p)) {
        dk__Map__drawAll();
        YS__DARKNESS__Init();
        worldmap__Obj__applyStateAll();
    }
}
}  // namespace n002be0b0

// ---- 002be148 from src/worldmap/libretto.cpp
void worldmap__Libretto__leaveObj(...) asm("worldmap__Libretto__leaveObj");
namespace worldmap {
// Removes all four libretto objects from the world map.
void Libretto::leaveAllObj() {
    s32 i = 0;
    do {
        worldmap__Libretto__leaveObj(this, (u32)i);
        i += 1;
    } while (i < 4);
}
}  // namespace worldmap

// ---- 002be190 from src/anon/batch_w81.cpp
namespace n002be190 {
u8* bar_find_nth(u32, s32, u32) asm("bar_find_nth");
void menu__ObjWidget__startMotion(u32, u32, f32) asm("menu__ObjWidget__startMotion");
void menu__ObjWidget__pushMotion(u32, u32, f32) asm("menu__ObjWidget__pushMotion");
// Starts a motion on one of the libretto widgets.
void worldmap__Libretto__startMotion(u8* o, s32 idx, u32* list, s32 n) asm("worldmap__Libretto__startMotion");
void worldmap__Libretto__startMotion(u8* o, s32 idx, u32* list, s32 n) {
    u32 t = ((worldmap::Libretto*)o)->widgets[idx];
    menu__ObjWidget__startMotion(t, ((U2BE020_BarEntry*)bar_find_nth(((worldmap::Libretto*)o)->file_buf, -1, list[0]))->motion_id, 0.0f);
    s32 i;
    for (i = 1; i < n; i++) {
        menu__ObjWidget__pushMotion(t, ((U2BE020_BarEntry*)bar_find_nth(((worldmap::Libretto*)o)->file_buf, -1, list[i]))->motion_id, 0.0f);
    }
}
}  // namespace n002be190

// ---- 002be258 from src/anon/auto80_199_queue.cpp
namespace n002be258 {
// Pushes a motion onto a world map libretto widget, from the motion file in the archive.
void worldmap__Libretto__pushMotion(u32 a0, u32 a1, u32 a2, s32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z30worldmap__Libretto__pushMotionjjjijjjj");
void worldmap__Libretto__pushMotion(u32 a0, u32 a1, u32 a2, s32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 off = a1 << 2;
    off = off + a0;

    worldmap::Libretto* s19 = (worldmap::Libretto*)a0;
    u32 s18 = ((worldmap::Libretto*)off)->widgets[0];

    if (a3 <= 0) {
        return;
    }

    u32 s17 = a2;
    s32 s16 = a3;
    u32 a2v = *(u32*)s17;

L290:
    U2BE020_BarEntry* h = (U2BE020_BarEntry*)(bar_find_nth(((worldmap::Libretto*)s19)->file_buf, -1, a2v));
    s16 = s16 - 1;
    s17 = s17 + 4;
    menu__ObjWidget__pushMotion(s18, h->motion_id, 0.0f);
    if (s16 != 0) {
        a2v = *(u32*)s17;
        goto L290;
    }
}
}  // namespace n002be258

// ---- 002be2d8 from src/anon/batch_w205.cpp
namespace n002be2d8 {
struct V205 { f32 x, y, z, w; };
struct O205 { char pad[544]; V205 v; };
// Sets the position of entry n of an object.
void entry_set_vec3(char* a0, s32 a1, V205* a2) asm("entry_set_vec3");
void entry_set_vec3(char* a0, s32 a1, V205* a2) {
    O205* o = *(O205**)(a0 + a1 * 4 + 44);
    o->v.x = a2->x;
    V205* q = &o->v;
    q->y = a2->y;
    q->z = a2->z;
    q->w = 1.0f;
}
}  // namespace n002be2d8

// ---- 002be318 from src/anon/tiny_auto80_queue.cpp
namespace n002be318 {
// Stores a vector into the first widget of a libretto entry.
void entry_set_vec4(u32 a0, u32 a1, kn::FVector* a2) asm("_Z14entry_set_vec4jjPN2kn7FVectorE");
void entry_set_vec4(u32 a0, u32 a1, kn::FVector* a2) {
    worldmap::Libretto* p = (worldmap::Libretto*)((a1 << 2) + a0);
    kn::FVector* dst = (kn::FVector*)((U2BE020_ObjWidget*)p->widgets[0])->vec;
    *dst = *a2;
}
}  // namespace n002be318

// ---- 002be340 from src/anon/batch_w43.cpp
namespace n002be340 {
void* func_001050d8(u32) asm("func_001050d8");
void worldmap__Libretto__ctor(void*, u32) asm("worldmap__Libretto__ctor");
u8* FIELD__CreateThread(s32, s32, void*, s32) asm("FIELD__CreateThread");
void worldmap__Libretto__execThread(void) asm("worldmap__Libretto__execThread");
void task_end_002be3c8(void*) asm("_ZN8worldmap8Libretto14finalizeThreadEP4TASK");
void worldmap__Libretto__widgetTask(void) asm("worldmap__Libretto__widgetTask");
void func_00102c18(s32, s32, void*) asm("func_00102c18");
// Starts the world map libretto: builds it and creates its run thread and its end task.
void worldmap__Libretto__start(u32 a) asm("worldmap__Libretto__start");
void worldmap__Libretto__start(u32 a) {
    void* o = func_001050d8(108);
    worldmap__Libretto__ctor(o, a);
    u8* r = FIELD__CreateThread(1, 15000, (void*)worldmap__Libretto__execThread, 8192);
    *(void**)(r + 48) = (void*)task_end_002be3c8;
    func_00102c18(1, 61000, (void*)worldmap__Libretto__widgetTask);
}
}  // namespace n002be340

// ---- 002be3a8 from src/anon/tiny_wrappers_imp.cpp
namespace n002be3a8 {
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
u32 worldmap__Libretto__exec(u32, u32, u32, u32) asm("_Z24worldmap__Libretto__execjjjj");
u32 worldmap__Libretto__execThread(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z30worldmap__Libretto__execThreadjjjj");
u32 worldmap__Libretto__execThread(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = r4;
    r4 = worldmap_libretto_current;
    return worldmap__Libretto__exec(r4, r5, r6, r7);
}
}  // namespace n002be3a8

// ---- 002be3c8 from src/anon/tiny_auto80_queue.cpp
namespace n002be3c8 {
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
u32 func_00105110(...) asm("func_00105110");
u32 worldmap__Libretto__dtor(...) asm("worldmap__Libretto__dtor");
// Destroys the world map libretto instance if one exists.
void func_002be3c8(u32 a0) asm("_Z13func_002be3c8j");
void func_002be3c8(u32 a0) {
    u32 r4 = a0, r15, r16;
    r16 = worldmap_libretto_current;
    r4 = r16;
    if (r16 != 0u) {
    u32 (*fp_call4_002bdac8)(u32) = (u32(*)(u32))worldmap__Libretto__dtor;
        ((void(*)(u32))fp_call4_002bdac8)(r4);
        r4 = r16;
    u32 (*fp_call4_00105110)(u32) = (u32(*)(u32))func_00105110;
        ((void(*)(u32))fp_call4_00105110)(r4);
    }
}
}  // namespace n002be3c8

// ---- 002be408 from src/anon/tiny_wrappers_imp.cpp
namespace n002be408 {
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
u32 worldmap__Libretto__parse(u32, u32, u32, u32) asm("_Z25worldmap__Libretto__parsejjjj");
u32 func_002be408(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002be408jjjj");
u32 func_002be408(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    r5 = r4;
    r4 = worldmap_libretto_current;
    return worldmap__Libretto__parse(r4, r5, r6, r7);
}
}  // namespace n002be408

// ---- 002be428 from src/anon/batch_w1521.cpp
namespace n002be428 {
u32 TASK__kill(...) asm("TASK__kill");
struct W1521Pos { s32 x, y; W1521Pos(s32 a, s32 b) : x(a), y(b) {} };
struct W1521Col { u8 r, g, b, a; W1521Col(s32 a0, s32 a1, s32 a2, s32 a3) : r(a0), g(a1), b(a2), a(a3) {} };
struct W1521Holder { s32 a, b; u8 sub[4]; };
void menu__Widget__updateAll(void*) asm("menu__Widget__updateAll");
void menu__Widget__drawAll(void*, W1521Pos, W1521Col) asm("menu__Widget__drawAll");
extern W1521Holder* worldmap_libretto_current asm("worldmap_libretto_current");
// World map libretto task: updates and draws its widgets, or ends when closed.
void worldmap__Libretto__widgetTask(void* a0) asm("worldmap__Libretto__widgetTask");
void worldmap__Libretto__widgetTask(void* a0) {
    if (worldmap_libretto_current == 0) {
        TASK__kill(a0);
        return;
    }
    menu__Widget__updateAll(worldmap_libretto_current->sub);
    menu__Widget__drawAll(worldmap_libretto_current->sub, W1521Pos(0, 0), W1521Col(128, 128, 128, 128));
}
}  // namespace n002be428

// ---- 002be4a0 from src/worldmap/libretto.cpp
namespace worldmap {
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
bool Libretto::isExec() { return worldmap_libretto_current != 0; }
}  // namespace worldmap

extern "C" const char str_libretto_wm_bar_fmt[] = "libretto/%s/wm%d.bar";
extern "C" const char str_libretto_us[] = "us";

// ---- 002be4b0 from src/anon/batch_w40.cpp
namespace n002be4b0 {
s32 func_00105c30(void) asm("func_00105c30");
void sprintf(u32*, const char*, const char*, u32) asm("sprintf");
void func_00170518(u32*, s32, u32) asm("func_00170518");
void func_00170888(u32) asm("func_00170888");
extern char str_libretto_us[] asm("str_libretto_us");
extern char str_libretto_wm_bar_fmt[] asm("str_libretto_wm_bar_fmt");
extern const char* region_data_language asm("region_data_language");
// Loads the world map libretto bar file for the current language and waits for it.
void worldmap__Libretto__flush(u32* p) asm("worldmap__Libretto__flush");
void worldmap__Libretto__flush(u32* p) {
    const char* s = func_00105c30() == 8 ? str_libretto_us : region_data_language;
    sprintf(p + 16, str_libretto_wm_bar_fmt, s, p[0]);
    func_00170518(p + 16, -200, 0);
    func_00170888(0);
}
}  // namespace n002be4b0

// ---- 002be520 from src/worldmap/libretto.cpp
void YS__CACHE_BUFF__WaitFlush(...) asm("YS__CACHE_BUFF__WaitFlush");
extern void* YS_CACHE_BUFF_Alloc(char const*, s32) asm("_ZN2YS10CACHE_BUFF5AllocEPKci");
namespace worldmap {
// World map script data (libretto): waits for its cache load, then loads its named file
// if it has one.
void Libretto::waitFlush() {
    Libretto* libretto = (Libretto*)((u8*)this);
    U2BE020_LibrettoSlot* t7 = (U2BE020_LibrettoSlot*)(((Libretto*)libretto)->slot);
    YS__CACHE_BUFF__WaitFlush(t7->cache_buf);
    s8 t = *(s8*)&libretto->file_name;
    if (t != 0) {
        u32 v = (u32)YS_CACHE_BUFF_Alloc((char const*)&libretto->file_name, -1);
        libretto->file_buf = v;
    }
}
}  // namespace worldmap

// ---- 002be568 from src/anon/batch_w24.cpp
namespace n002be568 {
void func_002baa60(u8*) asm("func_002baa60");
u32* bar_find_nth(u32, s32, u32) asm("bar_find_nth");
void SOUND__voicePlay(u32, u32, s32, s32) asm("SOUND__voicePlay");
// Plays a libretto voice: stops the current voice and plays entry x of the libretto file.
void worldmap__Libretto__playVoice(u8* p, u32 x) asm("worldmap__Libretto__playVoice");
void worldmap__Libretto__playVoice(u8* p, u32 x) {
    func_002baa60(p);
    u32* r = bar_find_nth(((worldmap::Libretto*)p)->file_buf, -1, x);
    SOUND__voicePlay(r[2], r[3], 16383, 64);
}
}  // namespace n002be568

// ---- 002be5b8 from src/worldmap/libretto.cpp
namespace worldmap {
// Returns 1 if the current libretto has any of its 4 objects, otherwise 0.
u32 Libretto::isExistObj() {
    s32 i = 0;
    u32* p = (u32*)(worldmap_libretto_current + 44);
    while (true) {
        if (*p != 0) {
            return 1;
        }
        p += 1;
        i += 1;
        if (i < 4) {
            continue;
        }
        return 0;
    }
}
}  // namespace worldmap

// ---- 002be5f8 from src/anon/tiny_auto80_queue.cpp
namespace n002be5f8 {
extern u32 worldmap_libretto_current asm("worldmap_libretto_current");
u32 func_002be5b8() asm("_Z13func_002be5b8v");
// Returns true if a world map script is running and its check passes.
u32 func_002be5f8() asm("_Z13func_002be5f8v");
u32 func_002be5f8() {
    u32 t6 = worldmap_libretto_current;
    u32 result = 0;
    if (t6 != 0) {
        result = ((u32(*)(u32))func_002be5b8)(t6);
        result = (result != 0);
    }
    return result;
}
}  // namespace n002be5f8

// ---- 002be630 from src/anon/batch_w1790_gnsa.cpp
namespace n002be630 {
struct W1790V4 { f32 x, y, z, w; };
void YS__MOTION__start_2(int, int, float, float) asm("_Z19YS__MOTION__start_2iiff");
s32 YS__OBJ__SearchByEntry(s32) asm("YS__OBJ__SearchByEntry");
void YS__OBJ__attach(u32, u32, u32, u32) asm("_Z15YS__OBJ__attachjjjj");
void YS__OBJ__set_xyzrot(u32, W1790V4*) asm("_Z19YS__OBJ__set_xyzrotjjjj");
void func_002fd188(void (*)()) asm("func_002fd188");
void D_002be6e8() asm("D_002be6e8");
extern s8 worldmap_libretto_gotohb_pos_guard asm("worldmap_libretto_gotohb_pos_guard");
extern W1790V4 worldmap_libretto_gotohb_pos asm("worldmap_libretto_gotohb_pos");
extern s32 ys_player asm("ys_player");
// World map story scene: attaches Sora to the Hollow Bastion object, turns him around
// once and plays his motion.
void worldmap__Libretto__gotoHb(void) asm("worldmap__Libretto__gotoHb");
void worldmap__Libretto__gotoHb(void) {
    s32 v = YS__OBJ__SearchByEntry(931);
    s32 o = ys_player;
    YS__OBJ__attach(o, v, 0x4002, 0);

    if (!worldmap_libretto_gotohb_pos_guard) {
        worldmap_libretto_gotohb_pos_guard = 1;
        worldmap_libretto_gotohb_pos.x = worldmap_libretto_gotohb_pos.z = worldmap_libretto_gotohb_pos.w = 0.0f;
        worldmap_libretto_gotohb_pos.y = 3.14159274f;
        func_002fd188(D_002be6e8);
    }
    YS__OBJ__set_xyzrot(o, &worldmap_libretto_gotohb_pos);
    YS__MOTION__start_2(o + 320, 156, 0.0f, 0.0f);
}
}  // namespace n002be630

// ---- 002be6e8 gap
namespace n002be6e8 {
void func_002be6e8(void) asm("func_002be6e8");
void func_002be6e8(void) {
}
}  // namespace n002be6e8

// ---- 002be6f0 from src/anon/tiny_auto80_fptr0.cpp
namespace n002be6f0 {
extern u8 dk_wm_common_world_map asm("dk_wm_common_world_map");
u32 func_002ba390() asm("_Z13func_002ba390v");
u32 YS__LANDING__Init() asm("_Z17YS__LANDING__Initv");
u32 menu_alloc_and_init() asm("_Z19menu_alloc_and_initv");
// World map start: sets the world map flag, runs the world map and landing init, and
// creates the menu heap.
u32 func_002be6f0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002be6f0jjjj");
u32 func_002be6f0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r14 = (u32)((s32)0u + (1));
    dk_wm_common_world_map = (u8)r14;
    u32 (*fp_call0_002ba390)() = func_002ba390;
    r2 = fp_call0_002ba390();
    u32 (*fp_call0_002f1808)() = YS__LANDING__Init;
    r2 = fp_call0_002f1808();
    return menu_alloc_and_init();
}
}  // namespace n002be6f0

// ---- 002be720 from src/anon/tiny_auto80_fptr0.cpp
namespace n002be720 {
extern u8 dk_wm_common_world_map asm("dk_wm_common_world_map");
u32 func_002c2458() asm("_Z13func_002c2458v");
u32 func_002f1850() asm("_Z13func_002f1850v");
// World map exit: ends the landing and the world map systems and clears the world map
// flag.
u32 dk__WM_COMMON__exit(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19dk__WM_COMMON__exitjjjj");
u32 dk__WM_COMMON__exit(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    u32 (*fp_call0_002f1850)() = func_002f1850;
    r2 = fp_call0_002f1850();
    u32 (*fp_call0_002c2458)() = func_002c2458;
    r2 = fp_call0_002c2458();
    dk_wm_common_world_map = (u8)0u;
    return r2;
}
}  // namespace n002be720

// ---- 002be750 from src/anon/batch_w1666.cpp
namespace n002be750 {
extern s8 dk_wm_common_world_map asm("dk_wm_common_world_map");
u32 dk__WM_COMMON__isWorldMap(void) asm("dk__WM_COMMON__isWorldMap");
u32 dk__WM_COMMON__isWorldMap(void) { return dk_wm_common_world_map != 0; }
}  // namespace n002be750

// ---- 002be760 from src/anon/tiny.cpp
namespace n002be760 {
void func_002be760(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002be760jjjj");
void func_002be760(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    ((U2BE020_Flag1ac*)a0)->field_1ac = (u8)v;
}
}  // namespace n002be760

// ---- 002be770 from src/anon/batch_w27.cpp
namespace n002be770 {
void YS__BTLOBJ__ctor_base(void*, u32, u32, u32) asm("YS__BTLOBJ__ctor_base");
extern u32 worldmap_obj_vtable asm("worldmap_obj_vtable");
// World map object constructor: builds the base battle object, sets its vtable and marks it active.
void worldmap__Obj__ctor_2(u8* p, u32 a, u32 b) asm("worldmap__Obj__ctor_2");
void worldmap__Obj__ctor_2(u8* p, u32 a, u32 b) {
    YS__BTLOBJ__ctor_base(p, a, 4, b);
    *(void**)p = &worldmap_obj_vtable;
    ((U2BE020_Obj*)p)->flags_588 |= 0x40000000;
}
}  // namespace n002be770

// ---- 002be7b8 from src/anon/batch_w28.cpp
namespace n002be7b8 {
void YS__BTLOBJ__ctor_base(void*, u32, u32, u32) asm("YS__BTLOBJ__ctor_base");
extern u8 worldmap_obj_vtable[] asm("worldmap_obj_vtable");
// World map object constructor (second copy): builds the base battle object, sets its vtable and marks it active.
void worldmap__Obj__ctor(u8* p, u32 a, u32 b) asm("worldmap__Obj__ctor");
void worldmap__Obj__ctor(u8* p, u32 a, u32 b) {
    YS__BTLOBJ__ctor_base(p, a, 4, b);
    *(void**)p = worldmap_obj_vtable;
    ((U2BE020_Obj*)p)->flags_588 |= 0x40000000;
}
}  // namespace n002be7b8

// ---- 002be800 from src/anon/batch_w98.cpp
namespace n002be800 {
u8* func_001050d8(u32) asm("func_001050d8");
void worldmap__Symbol__ctor(u8*, u8*, u32, f32) asm("worldmap__Symbol__ctor");
void worldmap__Gumi__ctor(u8*, u8*, u32, f32) asm("worldmap__Gumi__ctor");
void dk__WM_EXIT__WM_EXIT(u8*, u8*, u32, f32) asm("dk__WM_EXIT__WM_EXIT");
u8* func_002c5ed8(u8*, u32, f32) asm("func_002c5ed8");
// Makes a world map object appear from data `d`: builds a symbol, Gummi Ship or exit
// object by type. Returns the object.
u8* worldmap__Obj__appear(u8* d, u32 a, f32 f) asm("worldmap__Obj__appear");
u8* worldmap__Obj__appear(u8* d, u32 a, f32 f) {
    switch (d[5]) {
    case 0:
        {
            u8* p = func_001050d8(2832);
            worldmap__Symbol__ctor(p, d, a, f);
            return p;
        }
    case 1:
        {
            u8* p = func_001050d8(2800);
            worldmap__Gumi__ctor(p, d, a, f);
            return p;
        }
    case 2:
        return func_002c5ed8(d, a, f);
    case 3:
        {
            u8* p = func_001050d8(2560);
            dk__WM_EXIT__WM_EXIT(p, d, a, f);
            return p;
        }
    }
    return 0;
}
}  // namespace n002be800

// ---- 002be908 from src/anon/batch_w1756.cpp
namespace n002be908 {
void* YS__OBJ__Each(void*) asm("_Z13YS__OBJ__Eachjjjj");
// Steps to the next world map object that has the "active" flag (bit 30) set.
void* worldmap__Obj__next(void* p) asm("worldmap__Obj__next");
void* worldmap__Obj__next(void* p)
{
    while ((p = YS__OBJ__Each(p)) != 0) {
        if (((U2BE020_Obj*)p)->flags_588 & 0x40000000) return p;
    }
    return 0;
}
}  // namespace n002be908

// ---- 002be960 from src/anon/batch_w25.cpp
namespace n002be960 {
struct VObj { void (**vt)(...); };
VObj* worldmap__Obj__next(VObj*) asm("worldmap__Obj__next");
void worldmap__Obj__checkStateAll(void) asm("worldmap__Obj__checkStateAll");
void worldmap__Obj__checkStateAll(void) {
    VObj* o = 0;
    while ((o = worldmap__Obj__next(o)) != 0) ((void (*)(VObj*))o->vt[32])(o);
}
}  // namespace n002be960

// ---- 002be9b0 from src/anon/batch_w34.cpp
namespace n002be9b0 {
void* worldmap__Obj__next(void*) asm("worldmap__Obj__next");
void worldmap__Course__applyStateAll(void) asm("worldmap__Course__applyStateAll");
typedef void (*VFn)(void*);
// Applies the state of every active world map object and course.
void worldmap__Obj__applyStateAll(void) asm("worldmap__Obj__applyStateAll");
void worldmap__Obj__applyStateAll(void) {
    void* o = 0;
    while ((o = worldmap__Obj__next(o)) != 0) (((U2BE020_VObj*)o)->vt[31])(o);
    worldmap__Course__applyStateAll();
}
}  // namespace n002be9b0

// ---- 002bea00 from src/anon/tiny.cpp
namespace n002bea00 {
extern u8 worldmap_read_pack_disabled asm("worldmap_read_pack_disabled");
void worldmap__Manager__readPackEnable(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z33worldmap__Manager__readPackEnablejjjj");
void worldmap__Manager__readPackEnable(u32 a0, u32 a1, u32 a2, u32 a3) {
    worldmap_read_pack_disabled = (u8)0;
}
}  // namespace n002bea00

// ---- 002bea10 from src/anon/tiny.cpp
namespace n002bea10 {
extern u32 worldmap_read_pack_disabled asm("worldmap_read_pack_disabled");
void worldmap__Manager__readPackDisable(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z34worldmap__Manager__readPackDisablejjjj");
void worldmap__Manager__readPackDisable(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&worldmap_read_pack_disabled = (u8)v;
}
}  // namespace n002bea10

// model names (the .data table 0x3618a0 points to them)
extern "C" const char str_obj_wm_cursor_mdlx[] = "obj/WM_CURSOR.mdlx";
extern "C" const char str_obj_wm_symbol_tt_mdlx[] = "obj/WM_SYMBOL_TT.mdlx";
extern "C" const char str_obj_wm_symbol_hb_mdlx[] = "obj/WM_SYMBOL_HB.mdlx";
extern "C" const char str_obj_wm_symbol_mu_mdlx[] = "obj/WM_SYMBOL_MU.mdlx";
extern "C" const char str_obj_wm_symbol_bb_mdlx[] = "obj/WM_SYMBOL_BB.mdlx";
extern "C" const char str_obj_wm_symbol_he_mdlx[] = "obj/WM_SYMBOL_HE.mdlx";
extern "C" const char str_obj_wm_symbol_dc_mdlx[] = "obj/WM_SYMBOL_DC.mdlx";
extern "C" const char str_obj_wm_symbol_lm_mdlx[] = "obj/WM_SYMBOL_LM.mdlx";
extern "C" const char str_obj_wm_symbol_ca_mdlx[] = "obj/WM_SYMBOL_CA.mdlx";
extern "C" const char str_obj_wm_symbol_nm_mdlx[] = "obj/WM_SYMBOL_NM.mdlx";
extern "C" const char str_obj_wm_symbol_al_mdlx[] = "obj/WM_SYMBOL_AL.mdlx";
extern "C" const char str_obj_wm_symbol_lk_mdlx[] = "obj/WM_SYMBOL_LK.mdlx";
extern "C" const char str_obj_wm_symbol_eh_mdlx[] = "obj/WM_SYMBOL_EH.mdlx";
extern "C" const char str_obj_wm_gumi_01_mdlx[] = "obj/WM_GUMI_01.mdlx";
extern "C" const char str_obj_wm_cursor_a_fm[] = "obj/WM_CURSOR.a.fm";
extern "C" const char str_obj_wm_symbol_tt_a_fm[] = "obj/WM_SYMBOL_TT.a.fm";
extern "C" const char str_obj_wm_symbol_hb_a_fm[] = "obj/WM_SYMBOL_HB.a.fm";
extern "C" const char str_obj_wm_symbol_mu_a_fm[] = "obj/WM_SYMBOL_MU.a.fm";
extern "C" const char str_obj_wm_symbol_bb_a_fm[] = "obj/WM_SYMBOL_BB.a.fm";
extern "C" const char str_obj_wm_symbol_he_a_fm[] = "obj/WM_SYMBOL_HE.a.fm";
extern "C" const char str_obj_wm_symbol_dc_a_fm[] = "obj/WM_SYMBOL_DC.a.fm";
extern "C" const char str_obj_wm_symbol_lm_a_fm[] = "obj/WM_SYMBOL_LM.a.fm";
extern "C" const char str_obj_wm_symbol_ca_a_fm[] = "obj/WM_SYMBOL_CA.a.fm";
extern "C" const char str_obj_wm_symbol_nm_a_fm[] = "obj/WM_SYMBOL_NM.a.fm";
extern "C" const char str_obj_wm_symbol_al_a_fm[] = "obj/WM_SYMBOL_AL.a.fm";
extern "C" const char str_obj_wm_symbol_lk_a_fm[] = "obj/WM_SYMBOL_LK.a.fm";
extern "C" const char str_obj_wm_symbol_eh_a_fm[] = "obj/WM_SYMBOL_EH.a.fm";
extern "C" const char str_obj_wm_gumi_01_a_fm[] = "obj/WM_GUMI_01.a.fm";
extern "C" const char str_obj_wm_cursor_mset[] = "obj/WM_CURSOR.mset";
extern "C" const char str_obj_wm_symbol_tt_mset[] = "obj/WM_SYMBOL_TT.mset";
extern "C" const char str_obj_wm_symbol_hb_mset[] = "obj/WM_SYMBOL_HB.mset";
extern "C" const char str_obj_wm_symbol_mu_mset[] = "obj/WM_SYMBOL_MU.mset";
extern "C" const char str_obj_wm_symbol_bb_mset[] = "obj/WM_SYMBOL_BB.mset";
extern "C" const char str_obj_wm_symbol_he_mset[] = "obj/WM_SYMBOL_HE.mset";
extern "C" const char str_obj_wm_symbol_dc_mset[] = "obj/WM_SYMBOL_DC.mset";
extern "C" const char str_obj_wm_symbol_lm_mset[] = "obj/WM_SYMBOL_LM.mset";
extern "C" const char str_obj_wm_symbol_ca_mset[] = "obj/WM_SYMBOL_CA.mset";
extern "C" const char str_obj_wm_symbol_nm_mset[] = "obj/WM_SYMBOL_NM.mset";
extern "C" const char str_obj_wm_symbol_al_mset[] = "obj/WM_SYMBOL_AL.mset";
extern "C" const char str_obj_wm_symbol_lk_mset[] = "obj/WM_SYMBOL_LK.mset";
extern "C" const char str_obj_wm_symbol_eh_mset[] = "obj/WM_SYMBOL_EH.mset";
extern "C" const char worldmap_pack_path[] = "npack/worldobj.bar";

// ---- 002bea20 from src/anon/tiny_auto80_queue.cpp
namespace n002bea20 {
extern u8  worldmap_pack_file_names asm("worldmap_pack_file_names");
extern u8  worldmap_pack_path asm("worldmap_pack_path");
extern u8  worldmap_read_pack_disabled asm("worldmap_read_pack_disabled");
void YS__CACHE_BUFF__ReadRequestPack(...) asm("YS__CACHE_BUFF__ReadRequestPack");
// Requests the world map data pack unless pack reading is turned off.
void worldmap__Manager__readPack() asm("_Z27worldmap__Manager__readPackv");
void worldmap__Manager__readPack() {
    if (worldmap_read_pack_disabled != 1) {
        YS__CACHE_BUFF__ReadRequestPack((u32)&worldmap_pack_path, (u32)&worldmap_pack_file_names, 0);
    }
}
}  // namespace n002bea20

// ---- 002bea60 from src/anon/tiny_auto80_solver.cpp
namespace n002bea60 {
u32 set_table_word(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z14set_table_wordjjjjjjjj");
u32 func_002c23d8(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z13func_002c23d8jjjjjjjj");
u32 YS__LANDING__ReadRequest(u32, u32, u32, u32, u32, u32, u32, u32) asm("_Z24YS__LANDING__ReadRequestjjjjjjjj");
// Starts loading the world map files.
u32 worldmap__Manager__read(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z23worldmap__Manager__readjjjjjjjj");
u32 worldmap__Manager__read(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2;
    r4 = (u32)((s32)0u + (6));
    r5 = 0u;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))set_table_word)(r4, r5, r6, r7, r8, r9, r10, r11);
    r2 = ((u32(*)())YS__LANDING__ReadRequest)();
    return ((u32(*)())func_002c23d8)();
}
}  // namespace n002bea60

// ---- 002bea88 from src/anon/batch_w230.cpp
namespace n002bea88 {
extern u8 worldmap_manager_active asm("worldmap_manager_active");
struct W230Z { char p[0x4c]; f32 f; };
extern W230Z* ys_pref_player asm("ys_pref_player");
void func_002be6f0(void) asm("func_002be6f0");
void YS__DARKNESS__Init(void) asm("YS__DARKNESS__Init");
void* func_002c6218(void) asm("func_002c6218");
void worldmap__CameraManager__initialize(void*) asm("worldmap__CameraManager__initialize");
void* func_001050d8(int) asm("func_001050d8");
void worldmap__RootWindow__RootWindow(void*) asm("worldmap__RootWindow__RootWindow");
void YS__STATUS__SetLockOnRatio(f32) asm("YS__STATUS__SetLockOnRatio");
void YS__STATUS__SetLockOutRange(f32) asm("YS__STATUS__SetLockOutRange");
void worldmap__Course__applyStateAll(void) asm("worldmap__Course__applyStateAll");
void dk__WM_TOTAL_INFO__start(void) asm("dk__WM_TOTAL_INFO__start");
void worldmap__Event__create(int) asm("worldmap__Event__create");
// Starts the world map: darkness, camera manager, root window, lock-on settings, routes
// and the world map event.
void worldmap__Manager__initialize(void) asm("worldmap__Manager__initialize");
void worldmap__Manager__initialize(void) {
  worldmap_manager_active = 1;
  f32 k = 4.0f;
  func_002be6f0();
  YS__DARKNESS__Init();
  worldmap__CameraManager__initialize(func_002c6218());
  worldmap__RootWindow__RootWindow(func_001050d8(160));
  YS__STATUS__SetLockOnRatio(k);
  YS__STATUS__SetLockOutRange(ys_pref_player->f * k + 500.0f);
  worldmap__Course__applyStateAll();
  dk__WM_TOTAL_INFO__start();
  worldmap__Event__create(0);
}
}  // namespace n002bea88

// ---- 002beb28 from src/anon/auto80_199_queue.cpp
namespace n002beb28 {
// Closes the world map manager: removes its objects and shuts down the shared world map
// code.
void worldmap__Manager__exit() asm("_Z23worldmap__Manager__exitv");
void worldmap__Manager__exit() {
    u32 v0 = func_002c6218();
    v0 = func_002c61c0(v0);
    v0 = func_002bf2f8();
    if (v0 != 0) {
        void (*fn)(u32) = (void (*)(u32))((U2BE020_VObj*)v0)->vt[1];
        fn(v0);
    }
    dk__WM_COMMON__exit();
    worldmap_manager_active = 0;
}
}  // namespace n002beb28

// ---- 002beb80 gap
namespace n002beb80 {
extern u8 worldmap_manager_active asm("worldmap_manager_active");
u8 func_002beb80(void) asm("func_002beb80");
u8 func_002beb80(void) {
    return worldmap_manager_active;
}
}  // namespace n002beb80

extern "C" const char wm_ws_path_fmt[] = "file/%s/wm_ws.2ld";

// ---- 002beb90 from src/anon/batch_w23.cpp
namespace n002beb90 {
extern u8 wm_ws_path_buf[] asm("wm_ws_path_buf");
extern u8 wm_ws_path_fmt[] asm("wm_ws_path_fmt");
extern u32 region_data_language asm("region_data_language");
void sprintf(void*, void*, u32) asm("sprintf");
void* worldmap__Manager__get2ldFile(void) asm("worldmap__Manager__get2ldFile");
void* worldmap__Manager__get2ldFile(void) {
    sprintf(wm_ws_path_buf, wm_ws_path_fmt, region_data_language);
    return wm_ws_path_buf;
}
}  // namespace n002beb90

