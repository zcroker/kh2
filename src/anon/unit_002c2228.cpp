/*
 * System overview: world map helpers and the world map landing menu (dk::WM_LANDING).
 * What it does in the game: on the world map (Gummi map) screen, shows and hides background groups
 *   and objects, counts opened routes from the world map keys, and builds the "landing" menu that
 *   lists the places Sora can land in a world; also opens the Journal (Jiminy) from the map.
 * Main functions: worldmap__BG__show/hideGroup and show/hideObj, worldmap__Key__getOpenNum,
 *   menu_alloc_and_init / Menu_exit (the 1 MB menu heap), Menu_toJiminy, landing_entry_count and the
 *   landing_nth_entry_* lookups, the dk::WM_LANDING constructors and destructor.
 * Globals: worldmap_key_table and the vtables of dk::WM_LANDING, dk::OBJ2D, Tz::Layout and
 *   dk::Sprite.
 * Connections: dk::BgObj for the map backdrop, the Journal story messages, and the shared 2D menu
 *   object and layout classes.
 */
// Linked unit 0x2c2228-0x2c3638: first part of the worldmap landing file (dk::WM_LANDING,
// vtable 0x361c20, kept as retail data): menu helpers, the C2/C1 constructor pair, the
// D2/D1/D0 destructors (gap code, written here) and the state setters. It stops before the
// whole-asm update function 0x2c3638 (src/anon/batch_w3953.s), which stays a separate function.
// Bodies come from the old split files named above each function; callees and globals are
// bound by asm label, one namespace per old file. Globals stay extern (symbols.ld).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../worldmap/menu.hpp"
#include "../worldmap/wm_landing_info.hpp"
#include "unit_002c2228_structs.hpp"
#include "unit_001391c8_structs.hpp"

namespace Tz { class Select { public: u32 isCursorMove(); u32 isSelectTopMove(); }; }

// ---- 002c2228 from src/anon/tiny_auto80_queue.cpp
namespace n002c2228 {
void func_0015ee90(...) asm("func_0015ee90");
// Shows a world map background group.
void worldmap__BG__showGroup(u32 a0) asm("_Z23worldmap__BG__showGroupj");
void worldmap__BG__showGroup(u32 a0) {
    if (a0 != 0) {
        func_0015ee90(a0);
    }
}
}  // namespace n002c2228

// ---- 002c2248 from src/anon/tiny_auto80_queue.cpp
namespace n002c2248 {
void func_0015ee10(...) asm("func_0015ee10");
// Hides a world map background group.
void worldmap__BG__hideGroup(u32 a0) asm("_Z23worldmap__BG__hideGroupj");
void worldmap__BG__hideGroup(u32 a0) {
    if (a0 != 0) {
        func_0015ee10(a0);
    }
}
}  // namespace n002c2248

// ---- 002c2268 from src/anon/tiny_auto80_queue.cpp
namespace n002c2268 {
void dk__BgObj__showNth(...) asm("dk__BgObj__showNth");
// Shows a world map background object.
void worldmap__BG__showObj(u32 a0) asm("_Z21worldmap__BG__showObjj");
void worldmap__BG__showObj(u32 a0) {
    if (a0 != 0) {
        dk__BgObj__showNth(a0);
    }
}
}  // namespace n002c2268

// ---- 002c2288 from src/anon/tiny_auto80_queue.cpp
namespace n002c2288 {
void dk__BgObj__hideNth(...) asm("dk__BgObj__hideNth");
// Hides a world map background object.
void worldmap__BG__hideObj(u32 a0) asm("_Z21worldmap__BG__hideObjj");
void worldmap__BG__hideObj(u32 a0) {
    if (a0 != 0) {
        dk__BgObj__hideNth(a0);
    }
}
}  // namespace n002c2288

// ---- 002c22a8 from src/anon/tiny.cpp
namespace n002c22a8 {
extern u32 worldmap_key_table asm("worldmap_key_table");
void worldmap__Key__setTable(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23worldmap__Key__setTablejjjj");
void worldmap__Key__setTable(u32 a0, u32 a1, u32 a2, u32 a3) {
    worldmap_key_table = (u32)a0;
}
}  // namespace n002c22a8

// ---- 002c22b8 from src/anon/batch_w16.cpp
namespace n002c22b8 {
u8 bsearch(u32, void*, u32, u32, void*) asm("bsearch");
extern u32* worldmap_key_table asm("worldmap_key_table");
extern u8 D_00324bb0 asm("D_00324bb0");
u8 worldmap__Key__get(u32 a) asm("worldmap__Key__get");
u8 worldmap__Key__get(u32 a) {
    WmKeyTable* p = (WmKeyTable*)worldmap_key_table;
    return bsearch(a, p->entries, p->count, 16, &D_00324bb0);
}
}  // namespace n002c22b8

// ---- 002c22f0 from src/anon/batch_w45.cpp
namespace n002c22f0 {
s32 func_00181500(u32) asm("func_00181500");
// World map key: counts how many of its three story flags are set (opened routes).
s32 worldmap__Key__getOpenNum(u8* wmKey) asm("worldmap__Key__getOpenNum");
s32 worldmap__Key__getOpenNum(u8* wmKey) {
    s32 n = 0;
    u16* p = (u16*)((WmKey*)wmKey)->pair;
    for (s32 i = 2; i >= 0; i--) {
        u16 h = *p;
        p += 2;
        if (h && func_00181500(h)) n++;
    }
    return n;
}
}  // namespace n002c22f0

// ---- 002c2358 from src/anon/auto80_199_queue.cpp
namespace n002c2358 {
// Counts the world map keys whose two flags are both set. Returns the count.
u32 worldmap__Key__countBothFlagsSet(u8* a0) asm("_Z32worldmap__Key__countBothFlagsSetPh");
u32 worldmap__Key__countBothFlagsSet(u8* a0) {
    u8* s0 = a0;
    s32 s1 = 2;
    u32 result = 0;
loop:
    u16 t7 = ((WmKey*)s0)->pair[0].a;
    if (t7 != 0) {
        u32 v0 = func_00181500(t7);
        if (v0 != 0) {
            t7 = ((WmKey*)s0)->pair[0].b;
            if (t7 != 0) {
                v0 = func_00181500(t7);
                u32 t6 = result + 1;
                if (v0 != 0) {
                    result = t6;
                }
            }
        }
    }
    s1 = s1 - 1;
    if (s1 >= 0) {
        s0 = s0 + 4;
        goto loop;
    }
    return result;
}
}  // namespace n002c2358

// ---- 002c23d8 from src/anon/tiny_wrappers_more.cpp
namespace n002c23d8 {
extern "C" u32 Tz_Jiminy_WMRead(u32, u32, u32, u32) asm("_ZN2Tz6Jiminy6WMReadEv");
u32 func_002c23d8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002c23d8jjjj");
u32 func_002c23d8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return Tz_Jiminy_WMRead(a0, a1, a2, a3);
}
}  // namespace n002c23d8

// ---- 002c23f0 from src/anon/auto80_199_queue.cpp
namespace n002c23f0 {
extern "C" void func_00274ee8(u32) asm("_ZN2Tz6Jiminy6WMInitEP9ALLOCATOR");
void func_00288b18(u32 a0) asm("_Z13func_00288b18j");
// Creates the 1 MB menu heap and sets up the menu item, cursor and helper systems.
void menu_alloc_and_init() asm("_Z19menu_alloc_and_initv");
void menu_alloc_and_init() {
    u32 v0 = YS__CACHE_BUFF__FixAlloc(0x00100000u);
    menu_allocator_buffer = v0;
    MENU__CreateAllocator_2(v0, 0x00100000u);
    u32 s0 = func_00103570();
    func_00288b18(s0);
    Tz__MenuItem__init(s0);
    Tz__MenuCursor__Init(s0, 2);
    func_00274ee8(s0);
}
}  // namespace n002c23f0

// ---- 002c2458 from src/worldmap/menu.cpp
namespace n002c2458 {
void DestoryAllocator() asm("_ZN4MENU16DestoryAllocatorEv");
void WMExit() asm("_ZN2Tz6Jiminy6WMExitEv");
void Exit() asm("_ZN2Tz10MenuCursor4ExitEv");
void update() asm("_ZN2Tz8MenuItem6updateEv");
void End() asm("_ZN2Tz6Select3EndEv");
void FixFree(void*) asm("_ZN2YS10CACHE_BUFF7FixFreeEPv");
// World map landing menu exit: shuts down its parts, frees its allocator and the fixed
// memory block.
void Menu_exit() asm("_ZN8worldmap4Menu4exitEv");
void Menu_exit() {
    WMExit();
    Exit();
    update();
    End();
    DestoryAllocator();
    u32* global = reinterpret_cast<u32*>(0x360000);
    u32 ptr = global[7176 / 4];
    FixFree(reinterpret_cast<void*>(ptr));
    global[7176 / 4] = 0;
}
}  // namespace n002c2458

// ---- 002c24a8 from src/worldmap/menu.cpp
namespace n002c24a8 {
u32 StartJiminy(s32, s32) asm("_ZN2Tz8CampMenu11StartJiminyEii");
u32 Tz__Jiminy__AreaWorld2JmWorld(u32) asm("Tz__Jiminy__AreaWorld2JmWorld");
// Opens the Journal from the world map, on the page of the given world when one is given.
void Menu_toJiminy(s32 index) asm("_ZN8worldmap4Menu8toJiminyEi");
void Menu_toJiminy(s32 index) {
    if (index == -1) {
        StartJiminy(0, -1);
    } else {
        StartJiminy(0, (s32)Tz__Jiminy__AreaWorld2JmWorld((u32)index));
    }
}
}  // namespace n002c24a8

// ---- 002c24e0 from src/anon/tiny_auto80_queue.cpp
namespace n002c24e0 {
u32 Tz__Jiminy__AreaWorld2JmWorld(...) asm("Tz__Jiminy__AreaWorld2JmWorld");
void jminfo_get_story_msg_ids(...) asm("jminfo_get_story_msg_ids");
u32 YS__MESSAGE__Get(...) asm("YS__MESSAGE__Get");
// Looks up the Journal story message ids for a world and gets the first message.
void wm_story_msg_lookup_first(u32 a0) asm("_Z25wm_story_msg_lookup_firstj");
void wm_story_msg_lookup_first(u32 a0) {
    u32 out0;
    u32 out1;
    u32 v0 = Tz__Jiminy__AreaWorld2JmWorld(a0);
    jminfo_get_story_msg_ids(v0, (u32)&out0, (u32)&out1);
    YS__MESSAGE__Get(out0);
}
}  // namespace n002c24e0

// ---- 002c2518 from src/anon/tiny_auto80_queue.cpp
namespace n002c2518 {
u32 Tz__Jiminy__AreaWorld2JmWorld(...) asm("Tz__Jiminy__AreaWorld2JmWorld");
void jminfo_get_story_msg_ids(...) asm("jminfo_get_story_msg_ids");
u32 YS__MESSAGE__Get(...) asm("YS__MESSAGE__Get");
// Looks up the Journal story message ids for a world and gets the second message.
void wm_story_msg_lookup_second(u32 a0) asm("_Z26wm_story_msg_lookup_secondj");
void wm_story_msg_lookup_second(u32 a0) {
    u32 out0;
    u32 out1;
    u32 v0 = Tz__Jiminy__AreaWorld2JmWorld(a0);
    jminfo_get_story_msg_ids(v0, (u32)&out0, (u32)&out1);
    YS__MESSAGE__Get(out1);
}
}  // namespace n002c2518

// ---- 002c2550 from src/anon/tiny_auto80_queue.cpp
namespace n002c2550 {
u32 landing_find_entry_by_kind(...) asm("landing_find_entry_by_kind");
// World map landing: counts the landing entries of the given kind.
u32 landing_entry_count(u32 a0) asm("_Z19landing_entry_countj");
u32 landing_entry_count(u32 a0) {
    u32 count = 0;
    u32 cur = 0;

    while ((cur = landing_find_entry_by_kind(a0, cur)) != 0) {
        ++count;
    }

    return count;
}
}  // namespace n002c2550

// ---- 002c2598 from src/anon/batch_w36.cpp
namespace n002c2598 {
u32 YS__MESSAGE__Get(u32) asm("YS__MESSAGE__Get");
u8* landing_find_entry_by_kind(u32, u8*) asm("landing_find_entry_by_kind");
// World map landing: returns the name of the n-th landing entry of a kind.
u32 landing_nth_entry_name(u32 a, s32 n) asm("landing_nth_entry_name");
u32 landing_nth_entry_name(u32 a, s32 n) {
    s32 i = 0;
    u8* v = 0;
    while ((v = landing_find_entry_by_kind(a, v)) != 0) {
        if (i == n) return YS__MESSAGE__Get(((WmLandingEntryRec*)v)->msg_id);
        i++;
    }
    return 0;
}
}  // namespace n002c2598

// ---- 002c2610 from src/anon/batch_w3724.cpp
namespace n002c2610 {
void* landing_find_entry_by_kind(s32, void*) asm("landing_find_entry_by_kind");
s32 u_tail4(u32) asm("_Z16YS__MESSAGE__Getjjjj");
// World map landing: returns the episode content of the n-th entry of a kind.
s32 dk__get_episode_content(s32 a0, s32 n) asm("dk__get_episode_content");
s32 dk__get_episode_content(s32 a0, s32 n) {
    s32 i = 0;
    void* p = 0;
    while ((p = landing_find_entry_by_kind(a0, p)) != 0) {
        if (i == n) return u_tail4(((WmLandingEntryRec*)p)->episode_id);
        i++;
    }
    return 0;
}
}  // namespace n002c2610

// ---- 002c2688 from src/anon/batch_w45.cpp
namespace n002c2688 {
u32 landing_find_entry_by_kind(u32, u32) asm("landing_find_entry_by_kind");
u8 test_bit_by_halfword(u32) asm("test_bit_by_halfword");
// World map landing: returns the flag of the n-th landing entry of a kind.
u8 landing_nth_entry_flag(u32 a0, s32 a1) asm("landing_nth_entry_flag");
u8 landing_nth_entry_flag(u32 a0, s32 a1) {
    u32 v = 0;
    s32 i = 0;
    while ((v = landing_find_entry_by_kind(a0, v)) != 0) {
        if (i == a1) return test_bit_by_halfword(v);
        i++;
    }
    return 0;
}
}  // namespace n002c2688

// 002c26f8 (gap, never written): C2 copy of the constructor 002c29d8, same body.
// shared by the functions below (was copied into each namespace)
struct Id3b2c29d8;
struct Id3h2c29d8;
struct VecD;
struct Id3b2c29d8 { u8 a, b, c; void Fill(s32 v) { a = v; b = v; c = v; } };
struct Id3h2c29d8 { u16 a, b, c; void Fill(s32 v) { a = v; b = v; c = v; } };
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n002c26f8 {
extern u8 dk_wm_landing_vtable[] asm("dk_wm_landing_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 tz_lay_seq_vtable[] asm("tz_lay_seq_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8* dk_wm_landing_instance asm("dk_wm_landing_instance");
void func_0031a838(void*) asm("func_0031a838");
void zero_one_word(void*) asm("zero_one_word");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
void func_0028d140(void*) asm("func_0028d140");
void func_00239700(void*) asm("func_00239700");
void func_002361a0(void*) asm("func_002361a0");
void Tz__ScrollBar__ctor(void*) asm("Tz__ScrollBar__ctor");
void func_00190128(void*) asm("func_00190128");
void pad_set_button_map(s32) asm("pad_set_button_map");
void func_002c5f48(void) asm("func_002c5f48");
// Second copy of the landing menu constructor (probably the other constructor
// variant); same setup as dk__WM_LANDING__WM_LANDING.
void func_002c26f8(WmLanding* t) asm("func_002c26f8");
void func_002c26f8(WmLanding* t)
{
    *(u32*)&t->layout.vt = (u32)dk_obj2d_vtable;
    *(u32*)&t->vtable = (u32)dk_wm_landing_vtable;
    *(u32*)&t->field_c = 0;
    *(u32*)&t->flags = 0;
    func_0031a838(&t->layout.flags);
    *(u32*)&t->layout.vt = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(t->layout.image_freeze);
    YI__LAYOUT__LAYOUT(t->layout.layout);
    u32* s1 = (u32*)t->lyt;
    for (s32 i = 8; i != -1; i--) {
        ((WmLandingLytView*)s1)->field_c = 0;
        s1[0] = (u32)D_0035ebb8;
        s1 = (u32*)((u8*)s1 + sizeof(WmLandingLytView));
    }
    t->select = 0;
    func_0028d140(&t->light_cur);
    u8* e = (u8*)&t->ent_a[0];
    for (s32 i = 7; i != -1; i--) {
        *(u32*)e = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)e)->flags);
        *(u32*)e = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)e)->seq);
        *(u32*)e = (u32)tz_lay_seq_vtable;
        e += 432;
    }
    u8* e2 = (u8*)&t->ent_b[0];
    for (s32 i = 7; i != -1; i--) {
        *(u32*)e2 = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)e2)->flags);
        *(u32*)e2 = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)e2)->seq);
        *(u32*)e2 = (u32)tz_lay_seq_vtable;
        e2 += 432;
    }
    t->res_data = 0; t->story_kind = 0; t->exit_kind = 0; t->state = 0;
    t->max_slot = 0; t->num_ent_a = 0; t->num_ent_b = 0; t->pending_action = 0;
    u8* e3 = t->img[0].b;
    for (s32 i = 7; i != -1; i--) {
        ((WmLandingImgView*)e3)->field_0 = 0; ((WmLandingImgView*)e3)->field_4 = 0; ((WmLandingImgView*)e3)->field_8 = 0;
        func_002361a0(((WmLandingImgView*)e3)->image);
        zero_one_word(&((WmLandingImgView*)e3)->field_1b0);
        ((Id3b2c29d8*)((WmLandingImgView*)e3)->rgb_1b4)->Fill(0xffff);
        ((Id3h2c29d8*)((WmLandingImgView*)e3)->rgb16_1b8)->Fill(0xffff);
        zero_one_word(&((WmLandingImgView*)e3)->field_1b0);
        e3 += 448;
    }
    u8* m1 = t->obj_2e60;
    *(u32*)m1 = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)m1)->flags);
    *(u32*)m1 = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)m1)->seq);
    ((DkSpriteMessage*)m1)->text = 0; *(void**)m1 = dk_sprite_message_vtable;
    Tz__ScrollBar__ctor(t->scroll_bar);
    t->select2 = 0;
    u32* s2 = (u32*)t->seq;
    for (s32 i = 2; i != -1; i--) {
        ((DkSprite*)s2)->flags = 0;
        s2[0] = (u32)dk_sprite_vtable;
        func_00239700(((DkSprite*)s2)->seq);
        s2 = (u32*)((u8*)s2 + sizeof(DkSprite));
    }
    ((Id3b2c29d8*)t->exit_obj)->Fill(0xffff);
    ((Id3h2c29d8*)t->rgb16_352c)->Fill(0xffff);
    func_00190128(t->obj_3534);
    u8* m2 = t->obj_3550;
    *(u32*)m2 = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)m2)->flags);
    *(u32*)m2 = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)m2)->seq);
    ((DkSpriteMessage*)m2)->text = 0; dk_wm_landing_instance = (u8*)t; *(void**)m2 = dk_sprite_message_vtable;
    pad_set_button_map(3);
    func_002c5f48();
}
}  // namespace n002c26f8

// ---- 002c29d8 from src/anon/batch_w2415.cpp
namespace n002c29d8 {
extern u8 dk_wm_landing_vtable[] asm("dk_wm_landing_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8 D_0035ebb8[] asm("D_0035ebb8");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 tz_lay_seq_vtable[] asm("tz_lay_seq_vtable");
extern u8 dk_sprite_message_vtable[] asm("dk_sprite_message_vtable");
extern u8* dk_wm_landing_instance asm("dk_wm_landing_instance");
void func_0031a838(void*) asm("func_0031a838");
void zero_one_word(void*) asm("zero_one_word");
void YI__IMAGE_FREEZE__IMAGE_FREEZE(void*) asm("YI__IMAGE_FREEZE__IMAGE_FREEZE");
void YI__LAYOUT__LAYOUT(void*) asm("YI__LAYOUT__LAYOUT");
void func_0028d140(void*) asm("func_0028d140");
void func_00239700(void*) asm("func_00239700");
void func_002361a0(void*) asm("func_002361a0");
void Tz__ScrollBar__ctor(void*) asm("Tz__ScrollBar__ctor");
void func_00190128(void*) asm("func_00190128");
void pad_set_button_map(s32) asm("pad_set_button_map");
void func_002c5f48(void) asm("func_002c5f48");
// Constructor of the world map landing menu: sets up its layout, image freeze,
// list entries, scroll bar and the pad button map.
void dk__WM_LANDING__WM_LANDING(WmLanding* t) asm("dk__WM_LANDING__WM_LANDING");
void dk__WM_LANDING__WM_LANDING(WmLanding* t)
{
    *(u32*)&t->layout.vt = (u32)dk_obj2d_vtable;
    *(u32*)&t->vtable = (u32)dk_wm_landing_vtable;
    *(u32*)&t->field_c = 0;
    *(u32*)&t->flags = 0;
    func_0031a838(&t->layout.flags);
    *(u32*)&t->layout.vt = (u32)tz_layout_vtable;
    YI__IMAGE_FREEZE__IMAGE_FREEZE(t->layout.image_freeze);
    YI__LAYOUT__LAYOUT(t->layout.layout);
    u32* s1 = (u32*)t->lyt;
    for (s32 i = 8; i != -1; i--) {
        ((WmLandingLytView*)s1)->field_c = 0;
        s1[0] = (u32)D_0035ebb8;
        s1 = (u32*)((u8*)s1 + sizeof(WmLandingLytView));
    }
    t->select = 0;
    func_0028d140(&t->light_cur);
    u8* e = (u8*)&t->ent_a[0];
    for (s32 i = 7; i != -1; i--) {
        *(u32*)e = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)e)->flags);
        *(u32*)e = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)e)->seq);
        *(u32*)e = (u32)tz_lay_seq_vtable;
        e += 432;
    }
    u8* e2 = (u8*)&t->ent_b[0];
    for (s32 i = 7; i != -1; i--) {
        *(u32*)e2 = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)e2)->flags);
        *(u32*)e2 = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)e2)->seq);
        *(u32*)e2 = (u32)tz_lay_seq_vtable;
        e2 += 432;
    }
    t->res_data = 0; t->story_kind = 0; t->exit_kind = 0; t->state = 0;
    t->max_slot = 0; t->num_ent_a = 0; t->num_ent_b = 0; t->pending_action = 0;
    u8* e3 = t->img[0].b;
    for (s32 i = 7; i != -1; i--) {
        ((WmLandingImgView*)e3)->field_0 = 0; ((WmLandingImgView*)e3)->field_4 = 0; ((WmLandingImgView*)e3)->field_8 = 0;
        func_002361a0(((WmLandingImgView*)e3)->image);
        zero_one_word(&((WmLandingImgView*)e3)->field_1b0);
        ((Id3b2c29d8*)((WmLandingImgView*)e3)->rgb_1b4)->Fill(0xffff);
        ((Id3h2c29d8*)((WmLandingImgView*)e3)->rgb16_1b8)->Fill(0xffff);
        zero_one_word(&((WmLandingImgView*)e3)->field_1b0);
        e3 += 448;
    }
    u8* m1 = t->obj_2e60;
    *(u32*)m1 = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)m1)->flags);
    *(u32*)m1 = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)m1)->seq);
    ((DkSpriteMessage*)m1)->text = 0; *(void**)m1 = dk_sprite_message_vtable;
    Tz__ScrollBar__ctor(t->scroll_bar);
    t->select2 = 0;
    u32* s2 = (u32*)t->seq;
    for (s32 i = 2; i != -1; i--) {
        ((DkSprite*)s2)->flags = 0;
        s2[0] = (u32)dk_sprite_vtable;
        func_00239700(((DkSprite*)s2)->seq);
        s2 = (u32*)((u8*)s2 + sizeof(DkSprite));
    }
    ((Id3b2c29d8*)t->exit_obj)->Fill(0xffff);
    ((Id3h2c29d8*)t->rgb16_352c)->Fill(0xffff);
    func_00190128(t->obj_3534);
    u8* m2 = t->obj_3550;
    *(u32*)m2 = (u32)dk_obj2d_vtable; func_0031a838(&((DkSprite*)m2)->flags);
    *(u32*)m2 = (u32)dk_sprite_vtable; func_00239700(((DkSprite*)m2)->seq);
    ((DkSpriteMessage*)m2)->text = 0; dk_wm_landing_instance = (u8*)t; *(void**)m2 = dk_sprite_message_vtable;
    pad_set_button_map(3);
    func_002c5f48();
}
}  // namespace n002c29d8

// 002c2cb8 / 002c2e88 / 002c3058 (gap, never written): D2, D1 and D0 destructors of the
// object built by 002c26f8/002c29d8 (vtable 0x361c20). Member arrays with virtual destructors
// (slot 3) are destroyed from the end, as gcc does for arrays.
namespace n002c2cb8 {
extern u8 dk_wm_landing_vtable[] asm("dk_wm_landing_vtable");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 tz_layout_vtable[] asm("tz_layout_vtable");
extern u8* dk_wm_landing_instance asm("dk_wm_landing_instance");
extern u8* dk_obj2d_heap asm("dk_obj2d_heap");
void dk__WM_TOTAL_INFO__start() asm("dk__WM_TOTAL_INFO__start");
void YI_SEQUENCE_D1(u8*) asm("_ZN2YI8SEQUENCED1Ev");
void YI_IMAGE_D1(u8*) asm("_ZN2YI5IMAGED1Ev");
void Tz__ScrollBar__dtor(u8*) asm("Tz__ScrollBar__dtor");
void YI__LAYOUT__dtor(u8*) asm("YI__LAYOUT__dtor");
void YI__IMAGE_FREEZE__dtor(u8*) asm("YI__IMAGE_FREEZE__dtor");
typedef void (*VF)(u8*);
typedef void (*FreeFn)(u8*, u8*);
static inline void vdtor(u8* p) { ((VF)(*(void***)p)[3])(p); }
// Shared body of the landing menu destructor: stops the info window, then
// destroys its sequences, scroll bar, images, layout and image freeze.
static inline void body(WmLanding* t) __attribute__((always_inline));
static inline void body(WmLanding* t)
{
    *(u8**)&t->vtable = dk_wm_landing_vtable;
    if (dk_wm_landing_instance == (u8*)t) dk_wm_landing_instance = 0;
    dk__WM_TOTAL_INFO__start();
    *(u8**)t->obj_3550 = dk_sprite_vtable;
    YI_SEQUENCE_D1((u8*)&((DkSprite*)t->obj_3550)->seq);
    *(u8**)t->obj_3550 = dk_obj2d_vtable;
    {
        if ((u8*)&t->seq[0] != 0) {
            u8* p = (u8*)&t->seq[3];
            u8* b = (u8*)&t->seq[0];
            top1:
            if (b == p) goto done1;
            p -= 408; vdtor(p);
            goto top1;
        done1:;
        }
    }
    Tz__ScrollBar__dtor(t->scroll_bar);
    *(u8**)t->obj_2e60 = dk_sprite_vtable;
    YI_SEQUENCE_D1((u8*)&((DkSprite*)t->obj_2e60)->seq);
    *(u8**)t->obj_2e60 = dk_obj2d_vtable;
    {
        u8* b = t->img[0].b;
        if (b) {
            u8* p = t->img[8].b;
            top2:
            if (b == p) goto done2;
            p -= 448; YI_IMAGE_D1(((WmLandingImgView*)p)->image);
            goto top2;
        done2:;
        }
    }
    {
        if ((u8*)&t->ent_b[0] != 0) {
            u8* p = (u8*)&t->ent_b[8];
            u8* b = (u8*)&t->ent_b[0];
            top3:
            if (b == p) goto done3;
            p -= 432; vdtor(p);
            goto top3;
        done3:;
        }
    }
    {
        if ((u8*)&t->ent_a[0] != 0) {
            u8* p = (u8*)&t->ent_a[8];
            u8* b = (u8*)&t->ent_a[0];
            top4:
            if (b == p) goto done4;
            p -= 432; vdtor(p);
            goto top4;
        done4:;
        }
    }
    *(u8**)&t->light_cur.vt = dk_sprite_vtable;
    YI_SEQUENCE_D1((u8*)&t->light_cur.seq);
    *(u8**)&t->light_cur.vt = dk_obj2d_vtable;
    {
        if (t->lyt[0].b != 0) {
            u8* p = t->lyt[9].b;
            u8* b = t->lyt[0].b;
            top5:
            if (b == p) goto done5;
            p -= 76; vdtor(p);
            goto top5;
        done5:;
        }
    }
    *(u8**)&t->layout.vt = tz_layout_vtable;
    YI__LAYOUT__dtor(t->layout.layout);
    YI__IMAGE_FREEZE__dtor(t->layout.image_freeze);
    *(u8**)&t->layout.vt = dk_obj2d_vtable;
    *(u8**)&t->vtable = dk_obj2d_vtable;
}
void func_002c2cb8(WmLanding* t) asm("func_002c2cb8");
void func_002c2cb8(WmLanding* t) { body(t); }
void func_002c2e88(WmLanding* t) asm("func_002c2e88");
void func_002c2e88(WmLanding* t) { body(t); }
// World map landing deleting destructor: runs the body and gives the memory back to the 2D object heap.
void func_002c3058(WmLanding* t) asm("func_002c3058");
void func_002c3058(WmLanding* t)
{
    body(t);
    u8* a = (u8*)((Obj2DManager*)dk_obj2d_heap)->allocator;
    ((FreeFn)(*(void***)a)[1])(a, (u8*)t);
}
}  // namespace n002c2cb8

// ---- 002c3240 from src/anon/tiny_auto80_fptr4.cpp
namespace n002c3240 {
extern u8 worldmap_total_info_base_num_table asm("worldmap_total_info_base_num_table");
// World map landing menu: returns a value from its fixed table for the current state and
// column `a1`.
u32 func_002c3240(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002c3240jjjj");
u32 func_002c3240(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r15 = (u32)((WmLanding*)r4)->state;
    r14 = (u32)&worldmap_total_info_base_num_table;
    r15 = (u32)(r15 << 2);
    r15 = (u32)(r15 + r5);
    r15 = (u32)(r15 << 1);
    r15 = (u32)(r15 + r14);
    r2 = (u32)(s32)(*(s16*)((u32)r15 + (s32)(0)));
    return r2;
}
}  // namespace n002c3240

// ---- 002c3268 from src/anon/tiny_auto80_fptr4.cpp
namespace n002c3268 {
extern u8 worldmap_total_info_base_num_table asm("worldmap_total_info_base_num_table");
// Returns the address of the 8-byte world map total info table entry for the landing screen's
// current state.
u32 func_002c3268(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_002c3268jjjj");
u32 func_002c3268(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r2 = (u32)((WmLanding*)r4)->state;
    r15 = (u32)&worldmap_total_info_base_num_table;
    r2 = (u32)(r2 << 3);
    r2 = (u32)(r2 + r15);
    return r2;
}
}  // namespace n002c3268

// ---- 002c3280 from src/anon/batch_w77.cpp
namespace n002c3280 {
struct Obj;
void func_00288b00(void*) asm("func_00288b00");
struct Obj {
    ~Obj() { func_00288b00(this); }
    static void operator delete(void*) asm("Tz__Select__Free");
};
struct Self;
typedef void (*DelFn)(Self*);
struct Self { void** vt; };
void func_00170950(u32) asm("func_00170950");
void func_002c5f60(void) asm("func_002c5f60");
u32 func_002c6218(void) asm("func_002c6218");
void worldmap__CameraManager__remove(u32, s32) asm("worldmap__CameraManager__remove");
void dk__WM_EXIT__jumpField(u8*) asm("dk__WM_EXIT__jumpField");
void pad_set_button_map(s32) asm("pad_set_button_map");
s32 func_002c5120(WmLanding*) asm("func_002c5120");
void func_001384a0(s32) asm("func_001384a0");
void func_0014f2b0(void) asm("func_0014f2b0");
// World map landing destroy: frees the cache, removes the landing camera, does the exit
// (jump to field), restores the pad mapping and deletes its selects and itself.
void dk__WM_LANDING__destroy(WmLanding* p) asm("dk__WM_LANDING__destroy");
void dk__WM_LANDING__destroy(WmLanding* p)
{
    func_00170950(p->res_data);
    func_002c5f60();
    worldmap__CameraManager__remove(func_002c6218(), 2);
    switch (p->exit_kind) {
    case 0: break;
    case 1: dk__WM_EXIT__jumpField(p->exit_obj); break;
    }
    pad_set_button_map(1);
    if (func_002c5120(p) && p->has_select2) delete (Obj*)p->select2;
    delete (Obj*)p->select;
    if (p) ((DelFn)((Self*)p)->vt[4])((Self*)p);
    func_001384a0(0);
    func_0014f2b0();
}
}  // namespace n002c3280

// ---- 002c3368 from src/anon/batch_wcx2.cpp
namespace n002c3368 {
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
struct Vec4x { f32 a,b,c,d; } __attribute__((aligned(16)));
struct Prm54 { u8 b[32]; };
extern u8 D_003755b0[] asm("D_003755b0");
extern u8 D_003755b8[] asm("D_003755b8");
extern Prm54 D_00375638[] asm("D_00375638");
extern u8 D_01e2bd40[] asm("D_01e2bd40");
u32 func_002c3268(WmLanding*) asm("func_002c3268");
void Tz__LaySeq__SetSeqNum(TzLaySeq*, u32) asm("Tz__LaySeq__SetSeqNum");
void Tz__LaySeq__SetLayNum(TzLaySeq*, u8*) asm("Tz__LaySeq__SetLayNum");
void Tz__LayMsg__SetLayNum__84943(WmLandingLyt*, u32) asm("Tz__LayMsg__SetLayNum");
void Tz__LayMsg__SetSeqNum__84943(WmLandingLyt*, Prm54*) asm("Tz__LayMsg__SetSeqNum");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00138c10__84943(u8*, s32) asm("func_00138c10");
void func_002cb0e8(u8*, u8*, f32) asm("func_002cb0e8");
// World map landing screen: switches to mode 2 with the mode 2 sequences and layouts,
// plays animation 94 on the header sprite and moves the camera to its mode 2 target.
void dk__WM_LANDING__set_mode2(WmLanding* o) asm("dk__WM_LANDING__set_mode2");
void dk__WM_LANDING__set_mode2(WmLanding* o)
{
    if (o->state != 2) o->state = 2;
    for (s32 i = 0; i < o->num_ent_a; i++) {
        Tz__LaySeq__SetSeqNum(&o->ent_a[i], func_002c3268(o));
        Tz__LaySeq__SetLayNum(&o->ent_a[i], D_003755b0);
    }
    for (s32 i = 0; i < o->num_ent_b; i++) {
        Tz__LaySeq__SetSeqNum(&o->ent_b[i], func_002c3268(o));
        Tz__LaySeq__SetLayNum(&o->ent_b[i], D_003755b8);
    }
    for (s32 i = 0; i < 9; i++) {
        Tz__LayMsg__SetLayNum__84943(&o->lyt[i], func_002c3268(o));
        Tz__LayMsg__SetSeqNum__84943(&o->lyt[i], &D_00375638[i]);
    }
    u8* t = o->obj_2e60;
    if (dk_obj2d_is_registered(t)) {
        func_00138c10__84943(t, 94);
        ((DkSprite*)t)->sq_num = 95;
    }
    func_002cb0e8(o->obj_3534, D_01e2bd40, 0.0f);
}
}  // namespace n002c3368

// ---- 002c34d0 from src/anon/batch_wcx2.cpp
namespace n002c34d0 {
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
struct V62 {
    f32 x, y, z, w;
    V62() {}
    V62(const V62& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Prm80 { u8 b[32]; };
extern u8 D_003755a0[] asm("D_003755a0");
extern u8 D_003755a8[] asm("D_003755a8");
extern Prm80 D_00375640[] asm("D_00375640");
extern u8 D_01e2bd30[] asm("D_01e2bd30");
u32 func_002c3268__99908(WmLanding*) asm("func_002c3268");
void Tz__LaySeq__SetSeqNum__99908(TzLaySeq*, u32) asm("Tz__LaySeq__SetSeqNum");
void Tz__LaySeq__SetLayNum__99908(TzLaySeq*, u8*) asm("Tz__LaySeq__SetLayNum");
void Tz__LayMsg__SetLayNum__99908(WmLandingLyt*, u32) asm("Tz__LayMsg__SetLayNum");
void Tz__LayMsg__SetSeqNum__99908(WmLandingLyt*, Prm80*) asm("Tz__LayMsg__SetSeqNum");
s32 dk_obj2d_is_registered(void*) asm("dk_obj2d_is_registered");
void func_00138c10__99908(u8*, s32) asm("func_00138c10");
void func_002cb0e8(u8*, u8*, f32) asm("func_002cb0e8");
// World map landing screen: switches to mode 3 by setting the sequence and layout of
// both entry lists and the 9 text layouts to the mode 3 set, plays animation 96 on the
// header sprite and moves the camera to its mode 3 target.
void dk__WM_LANDING__set_mode3(WmLanding* o) asm("dk__WM_LANDING__set_mode3");
void dk__WM_LANDING__set_mode3(WmLanding* o)
{
    if (o->state != 3) o->state = 3;
    for (s32 i = 0; i < o->num_ent_a; i++) {
        Tz__LaySeq__SetSeqNum__99908(&o->ent_a[i], func_002c3268__99908(o));
        Tz__LaySeq__SetLayNum__99908(&o->ent_a[i], D_003755a0);
    }
    for (s32 i = 0; i < o->num_ent_b; i++) {
        Tz__LaySeq__SetSeqNum__99908(&o->ent_b[i], func_002c3268__99908(o));
        Tz__LaySeq__SetLayNum__99908(&o->ent_b[i], D_003755a8);
    }
    for (s32 i = 0; i < 9; i++) {
        Tz__LayMsg__SetLayNum__99908(&o->lyt[i], func_002c3268__99908(o));
        Tz__LayMsg__SetSeqNum__99908(&o->lyt[i], &D_00375640[i]);
    }
    u8* t = o->obj_2e60;
    if (dk_obj2d_is_registered(t)) {
        func_00138c10__99908(t, 96);
        ((DkSprite*)t)->sq_num = 1;
    }
    func_002cb0e8(o->obj_3534, D_01e2bd30, 0.0f);
}
}  // namespace n002c34d0

