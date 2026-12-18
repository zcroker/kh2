/*
 * System overview: the camp menu (the pause menu in the field).
 * What it does in the game: starting and leaving the pause menu and its pages (the top menu,
 * party, Jiminy's Journal), the world map type, help graphics, and background loading of the
 * menu data files.
 * Main classes: Tz::CampMenu (menu entry points), Tz::CMData (menu data loading), Tz::CmTop
 * (top page), Tz::CmSLBase (selector base).
 * Key functions: CampMenu::Start/StartBasic/StartParty/StartJiminy/StartSelector/
 * RestartSelector/StartHelpGra/Exit/InitPriority, Get/SetWorldMapType, Get/SetJmStartMenu;
 * CMData::Init/Exit/BackRead/isBackRead/ReadCallback/FreeDataIdx.
 * Connections: opened from YS::PLAYER (savemenu, menu_in) and blocked by YS::MISSION,
 * YS::STATUS (IsDisableCampMenu) and YS::PROGRESS (CanOpenCampMenu); files through YS::FILE;
 * Tz::MenuCursor/Tz::MenuSound/Tz::MenuBase for the shared menu parts.
 */
// Linked unit 0x002530c8-0x00253ba8 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include <stdarg.h>
#include "../tozawa/smenu_cana.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "./tiny_auto80_queue_objs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/campmenu.hpp"
#include "../tozawa/cmenu_data.hpp"
#include "../tozawa/menu_sound.hpp"
#include "tiny_auto80_solver_structs.hpp"

// 002530c8 (was src/anon/tiny_wrappers_imp.cpp)
namespace n002530c8 {
extern u32 tz_menu_priority asm("tz_menu_priority");
u32 Tz__MenuCursor__SetPri(u32, u32, u32, u32) asm("_Z22Tz__MenuCursor__SetPrijjjj");
// Sets the default menu draw priority (30012) and resets the cursor priority.
/*TARGET 002530c8*/
u32 Tz__CampMenu__InitPriority(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26Tz__CampMenu__InitPriorityjjjj");
u32 Tz__CampMenu__InitPriority(u32 a0, u32 a1, u32 a2, u32 a3) {  // set_state_30012
    u32 cursorId = a0, cursorPri = a1, callArg2 = a2, callArg3 = a3, priority = 0u, r15 = 0u;
    priority = (u32)((s32)0u + (30012));
    tz_menu_priority = priority;
    cursorId = (u32)((s32)0u + (30026));
    cursorPri = (u32)((s32)0u + (-1));
    return Tz__MenuCursor__SetPri(cursorId, cursorPri, callArg2, callArg3);
}
}  // namespace n002530c8

// 002530f0 (was src/anon/batch_w56.cpp)
namespace n002530f0 {
// 0x00226dc8: definition moved into src/anon/unit_00224780.cpp

// 002530f0
struct Fn253 { u8 pad[8]; void (*fn)(void); };
Fn253* campmenu_find_entry(s32) asm("campmenu_find_entry");
extern s32 D_0035eeb4 asm("D_0035eeb4");
extern s32 tz_menu_priority asm("tz_menu_priority");
extern s16 campmenu_saved_priority[] asm("campmenu_saved_priority");
void Tz__CmComm__ResetMunnyAndTime(void) asm("Tz__CmComm__ResetMunnyAndTime");
void func_0028ca78(void) asm("func_0028ca78");
void Tz__MenuBase__Exit(void) asm("Tz__MenuBase__Exit");
void Tz__MenuCursor__SetPri(s32, s32) asm("Tz__MenuCursor__SetPri");
void func_00242790(void) asm("func_00242790");
void func_0023d368(void) asm("func_0023d368");
// Closes camp menu `a`: runs its exit handler, resets munny/time display, exits
// the menu base and restores the saved menu and cursor priorities.
/*TARGET 002530f0*/
void Tz__CampMenu__Exit(s32 a) asm("Tz__CampMenu__Exit");
void Tz__CampMenu__Exit(s32 a)
{
    campmenu_find_entry(a)->fn();
    D_0035eeb4 = -1;
    Tz__CmComm__ResetMunnyAndTime();
    func_0028ca78();
    Tz__MenuBase__Exit();
    tz_menu_priority = campmenu_saved_priority[0];
    s32 cursorId = campmenu_saved_priority[1];
    if (cursorId >= 0) Tz__MenuCursor__SetPri(cursorId, -1);
    if (a != 9) func_00242790();
    func_0023d368();
}
}  // namespace n002530f0

// 00253180 (was src/anon/batch_w287.cpp)
namespace n00253180 {
struct Ent253 { s16 a; s16 id; s32 pad[2]; s32* val; };
extern u8 shop_start_pending asm("shop_start_pending");
void func_00197c90(void) asm("func_00197c90");
Ent253* campmenu_find_entry(u32) asm("campmenu_find_entry");
s32 func_00103550(void) asm("func_00103550");
s32 func_00103b38(void) asm("func_00103b38");
u8 MENU__isPauseMenu(s32) asm("MENU__isPauseMenu");
s32 MENU__getReserveType(void) asm("MENU__getReserveType");
void menu_set_request_id(s32) asm("menu_set_request_id");
s32 campmenu_id_in_table(u32) asm("campmenu_id_in_table");
void func_00253538(s32) asm("func_00253538");
void MENU__startPauseTask(void) asm("MENU__startPauseTask");
void Tz__CampMenu__Start(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19Tz__CampMenu__Startjjjj");
// Opens the camp (pause) menu `menuId`: finds the menu entry, records the
// request id and cursor, and starts the pause menu task according to the
// reserved menu type.
/*TARGET 00253180*/
void Tz__CampMenu__Start(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19Tz__CampMenu__Startjjjj");
void Tz__CampMenu__Start(u32 menuId, u32 cursorArg, u32 a2, u32 a3) {
    s32 cursorPos = cursorArg;
    s32 flag = 0;
    if (shop_start_pending) return;
    if (menuId == 5) func_00197c90();
    Ent253* e = campmenu_find_entry(menuId);
    s32 cur = func_00103550();
    if (func_00103b38() || cur != -1) {
        if (MENU__isPauseMenu(cur) && !MENU__isPauseMenu(e->id)) {
            menu_set_request_id(e->id);
        } else if (!MENU__isPauseMenu(e->id)) {
            if (MENU__getReserveType() == -1) menu_set_request_id(e->id);
        } else if (MENU__isPauseMenu(cur)) {
            u32 pauseFlag = MENU__isPauseMenu(e->id);
            if (e->id == 50 && (u8)(pauseFlag & 1)) menu_set_request_id(e->id);
        }
        flag = 1;
    }
    s32* p = e->val;
    if (p && cursorPos != -999) {
        if (menuId == 0) {
            if (cursorPos < 0) cursorPos = 1;
            *p = cursorPos;
        } else *p = cursorPos;
    }
    if (flag) return;
    if (!campmenu_id_in_table(menuId)) {
        menu_set_request_id(e->id);
        MENU__startPauseTask();
        return;
    }
    func_00253538(e->id);
}
}  // namespace n00253180

// 00253330 (was src/anon/batch_w64.cpp)
namespace n00253330 {
// ---------------------------------------------------------------------------
struct Ent253330 { s16 id; u8 pad[14]; };
extern Ent253330 campmenu_entry_table[] asm("campmenu_entry_table");
/*TARGET 00253330*/
// Returns the last table entry with the given id (table ends at a negative id).
Ent253330* campmenu_find_entry(s32 key) asm("campmenu_find_entry");
// Returns the last table entry with the given id (table ends at a negative id).
Ent253330* campmenu_find_entry(s32 key) {
    Ent253330* found = 0;
    for (s32 i = 0; campmenu_entry_table[i].id >= 0; i++)
        if (campmenu_entry_table[i].id == key) found = &campmenu_entry_table[i];
    return found;
}
}  // namespace n00253330

// 00253380 (was src/anon/batch_w27.cpp)
namespace n00253380 {
extern s16 campmenu_id_list[] asm("campmenu_id_list");
// Returns 1 if menu id `x` is in the campmenu_id_list list, else 0.
/*TARGET 00253380*/
s32 campmenu_id_in_table(s32 x) asm("campmenu_id_in_table");
s32 campmenu_id_in_table(s32 x) {
    s32 found = 0;
    for (s32 i = 0; campmenu_id_list[i] >= 0; i++) {
        if (campmenu_id_list[i] == x) { found = 1; break; }
    }
    return found;
}
}  // namespace n00253380

// 002533d8 (was unwritten gap: empty function)
namespace n002533d8 {
void func_002533d8(void) asm("func_002533d8");
void func_002533d8(void) {}
}  // namespace n002533d8

// 002533e0 (was src/anon/batch_w8.cpp)
namespace n002533e0 {
void func_0026d808(const void*) asm("func_0026d808");
void Tz__CampMenu__Start(u32, s32) asm("Tz__CampMenu__Start");
void camp_start_party(s32 a, const void* b) asm("_ZN2Tz8CampMenu10StartPartyEiPKv");
/*TARGET 002533e0*/
void camp_start_party(s32 a, const void* b) asm("_ZN2Tz8CampMenu10StartPartyEiPKv");
void camp_start_party(s32 a, const void* b) {
    func_0026d808(b);
    Tz__CampMenu__Start(6, a);
}
}  // namespace n002533e0

// 00253410 (was src/anon/batch_w48.cpp)
namespace n00253410 {
struct Obj253410 { u8 pad[37]; u8 active : 1; };
u8* func_0014aba8(void) asm("func_0014aba8");
void func_00258b00(void*, s32) asm("func_00258b00");
void* campmenu_get_pause_sound_mode(s32) asm("campmenu_get_pause_sound_mode");
void Tz__MenuSound__SetPause(void*) asm("Tz__MenuSound__SetPause");
void Tz__CampMenu__Start(s32, s32) asm("Tz__CampMenu__Start");
static inline u8 isOff253410(Obj253410* o) { return !o->active; }
// Opens the selector menu (camp menu 8, e.g. retry/continue choices) for `o`
// with option `a1`, setting the pause sound mode.
/*TARGET 00253410*/
void Tz__CampMenu__StartSelector(Obj253410* o, s32 a1) asm("Tz__CampMenu__StartSelector");
void Tz__CampMenu__StartSelector(Obj253410* o, s32 a1) {
    if (!isOff253410(o)) ((Obj_0014aba8*)func_0014aba8())->v252 = 0;
    func_00258b00(o, a1);
    Tz__MenuSound__SetPause(campmenu_get_pause_sound_mode(8));
    Tz__CampMenu__Start(8, -1);
}
}  // namespace n00253410

// 00253480 (was src/anon/batch_w4.cpp)
namespace n00253480 {
extern "C" void func_00258b00(void) asm("func_00258b00");
void func_00258af0(s32) asm("func_00258af0");
/*TARGET 00253480*/
void CampMenu_RestartSelector(void*, const void*, const void*) asm("_ZN2Tz8CampMenu15RestartSelectorEPKN2YS8SELECTOREPKNS2_4ARGSE");
void CampMenu_RestartSelector(void*, const void*, const void*) {
    func_00258b00();
    func_00258af0(9);
}
}  // namespace n00253480

// 002534a0 (was src/tozawa/campmenu.cpp)
namespace Tz { // method 002534a0
u32 Tz__CampMenu__Start(...) asm("Tz__CampMenu__Start");
u32 func_00274f98(...) asm("func_00274f98");
// Opens the Journal from the camp menu: for pages other than 1 first calls func_00274f98 with the
// sub page, then starts camp menu mode 4 on `page`.
/*TARGET 002534a0*/
u32 CampMenu::StartJiminy(s32 page, s32 subPage) {
    u32 callArg0 = (u32)page, callArg1 = (u32)subPage, ret, one, savedPage;
    one = (u32)((s32)0u + (1));
    savedPage = callArg0;
    callArg0 = callArg1;
    if (savedPage != one) {
        ret = ((u32(*)(u32,u32))func_00274f98)(callArg0, callArg1);
    }
    callArg1 = savedPage;
    callArg0 = (u32)((s32)0u + (4));
    return ((u32(*)(u32,u32))Tz__CampMenu__Start)(callArg0, callArg1);
}
}  // Tz

// 002534e0 (was src/anon/batch_w1580_g.cpp)
namespace n002534e0 {
s32 func_00103550(void) asm("func_00103550");
s32 func_00103b38(void) asm("func_00103b38");
void Tz__CampMenu__Start(s32, s32) asm("Tz__CampMenu__Start");
void set_pair_globals(void) asm("set_pair_globals");
// Opens the help/tutorial graphics menu (camp menu 14) unless the current game
// state forbids it.
/*TARGET 002534e0*/
void Tz__CampMenu__StartHelpGra(void) asm("Tz__CampMenu__StartHelpGra");
void Tz__CampMenu__StartHelpGra(void) {
    s32 s;
    set_pair_globals();
    s = func_00103550();
    if (func_00103b38() == 0 || s != 50) {
        Tz__CampMenu__Start(14, -1);
    }
}
}  // namespace n002534e0

// 00253538 (was src/anon/batch_w10.cpp)
namespace n00253538 {
void menubasic_set_menu_id(void) asm("menubasic_set_menu_id");
s16* campmenu_find_entry(s32) asm("campmenu_find_entry");
void menu_set_request_id(s32) asm("menu_set_request_id");
void MENU__startPauseTask(void) asm("MENU__startPauseTask");
void CampMenu_StartBasic(s32) asm("_ZN2Tz8CampMenu10StartBasicEi");
// Opens the basic pause menu: sets the menu id and request and starts the pause task.
/*TARGET 00253538*/
void CampMenu_StartBasic(s32) asm("_ZN2Tz8CampMenu10StartBasicEi");
void CampMenu_StartBasic(s32) {
    menubasic_set_menu_id();
    menu_set_request_id(campmenu_find_entry(10)[1]);
    MENU__startPauseTask();
}
}  // namespace n00253538

// 00253568 (was src/anon/batch_w1665.cpp)
namespace n00253568 {
extern u32 camp_menu_world_map_type asm("camp_menu_world_map_type");
/*TARGET 00253568*/
// 0x0018c240: definition moved into src/yasui/libys/npc.cpp
void Tz__CampMenu__SetWorldMapType(u32 a) asm("Tz__CampMenu__SetWorldMapType");
// 0x0018c240: definition moved into src/yasui/libys/npc.cpp
void Tz__CampMenu__SetWorldMapType(u32 a) { camp_menu_world_map_type = a; }
}  // namespace n00253568

// 00253578 (was src/anon/tiny.cpp)
namespace n00253578 {
extern u32 camp_menu_world_map_type asm("camp_menu_world_map_type");
/*TARGET 00253578*/
// 0x002431c0: definition moved into src/anon/unit_00242478.cpp

u32 Tz__CampMenu__GetWorldMapType(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z29Tz__CampMenu__GetWorldMapTypejjjj");
// 0x002431c0: definition moved into src/anon/unit_00242478.cpp

u32 Tz__CampMenu__GetWorldMapType(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_global_36ee90
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return camp_menu_world_map_type;
}
}  // namespace n00253578

// 00253588 (was unwritten gap: getter)
namespace n00253588 {
extern s32 D_0035eeb4 asm("D_0035eeb4");
s32 func_00253588(void) asm("func_00253588");
s32 func_00253588(void) { return D_0035eeb4; }
}  // namespace n00253588

// 00253598 (was src/anon/tiny_more2.cpp)
namespace n00253598 {
extern u32 D_0035eeb8 asm("D_0035eeb8");
/*TARGET 00253598*/
u32 func_00253598(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z13func_00253598jjjj");
u32 func_00253598(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; u32 v=D_0035eeb8; v ^= 0x1u; return (v < 1u); }
}  // namespace n00253598

// 002535b0 (was src/tozawa/campmenu.cpp)
namespace Tz { // method 002535b0
extern u32 camp_menu_jm_start_menu asm("camp_menu_jm_start_menu");
/*TARGET 002535b0*/
void CampMenu::SetJmStartMenu(s32 menu) {
    camp_menu_jm_start_menu = (u32)menu;
}
}  // Tz

// 002535c0 (was src/anon/batch_w1666.cpp)
namespace n002535c0 {
extern s32 camp_menu_jm_start_menu asm("camp_menu_jm_start_menu");
/*TARGET 002535c0*/
s32 Tz__CampMenu__GetJmStartMenu(void) asm("Tz__CampMenu__GetJmStartMenu");
s32 Tz__CampMenu__GetJmStartMenu(void) { return camp_menu_jm_start_menu; }
}  // namespace n002535c0

// 002535d0 (was src/anon/batch_w46.cpp)
namespace n002535d0 {
// ---- 002535d0
extern s8 camp_menu_pause_sound_list[] asm("camp_menu_pause_sound_list");
s32 title_has_b9dc(void) asm("title_has_b9dc");
// Returns the pause sound mode for camp menu `a`: 2 if the menu is in the
// camp_menu_pause_sound_list list or a title flag is set, else -1.
/*TARGET 002535d0*/
s32 campmenu_get_pause_sound_mode(s32 a) asm("campmenu_get_pause_sound_mode");
s32 campmenu_get_pause_sound_mode(s32 a) {
    s32 result = -1;
    for (s32 i = 0; camp_menu_pause_sound_list[i] >= 0; i++) {
        if (a == camp_menu_pause_sound_list[i]) { result = 2; break; }
    }
    if (title_has_b9dc()) result = 2;
    return result;
}
}  // namespace n002535d0

// 00253638 (was src/anon/batch_w3739.cpp)
namespace n00253638 {
struct Ent { s32 idx; s32 one; s32 v; u8* p; };
extern Ent cmdata_entries[7] asm("cmdata_entries");
extern s32 cmdata_used_size asm("cmdata_used_size");
extern s32 cmdata_next_id asm("cmdata_next_id");
extern u8 cm_data_back_read asm("cm_data_back_read");
extern u8 cmdata_buffer[] asm("cmdata_buffer");
extern char* menu_2ld_file_names[] asm("menu_2ld_file_names");
void memset(void*, s32, s32) asm("memset");
s32 strlen(const char*) asm("strlen");
char* func_00253b30(char*, const char*) asm("func_00253b30");
s32 func_00168328(char*, u8*) asm("func_00168328");
s32 round_up_64(s32) asm("round_up_64");
s32 func_001688b8(void) asm("func_001688b8");
/*TARGET 00253638*/
// Loads up to two entries (handles from menu_2ld_file_names) into the cmdata_buffer buffer and records them.
void Tz__CMData__Init(void) asm("Tz__CMData__Init");
// Loads up to two entries (handles from menu_2ld_file_names) into the cmdata_buffer buffer and records them.
void Tz__CMData__Init(void) {
    char buf[128];
    s32 total = 0;
    memset(cmdata_entries, 0, 0x70);
    cmdata_used_size = 0;
    cmdata_next_id = 0;
    u8* dst = cmdata_buffer;
    s32 i;
    for (i = 0; i < 2; i++) {
        char* h = menu_2ld_file_names[i];
        if (h != 0 && strlen(h) != 0) {
            Ent* e = &cmdata_entries[i];
            s32 size = func_00168328(func_00253b30(buf, h), dst);
            e->p = dst;
            e->idx = i;
            e->one = 1;
            e->v = size;
            s32 n = round_up_64(size);
            total += n;
            dst += n;
        }
    }
    cmdata_used_size = total;
    cmdata_next_id = 2;
    if (cm_data_back_read != 0 && func_001688b8() == 0) {
        cm_data_back_read = 0;
    }
}
}  // namespace n00253638

// 00253768 (was src/tozawa/cmenu_data.cpp)
namespace Tz { // method 00253768
extern u8 cm_data_back_read asm("cm_data_back_read");
extern u8 cmdata_entries asm("cmdata_entries");
extern u32 cmdata_used_size asm("cmdata_used_size");
extern u32 cmdata_next_id asm("cmdata_next_id");
u32 func_001688b8(...) asm("func_001688b8");
void memset(...) asm("memset");
// Clears the menu data table and stops the background file read when it has finished.
/*TARGET 00253768*/
void CMData::Exit() {
    memset((void*)&cmdata_entries, 0, 112);
    cmdata_used_size = 0;
    cmdata_next_id = 0;
    if (cm_data_back_read != 0) {
        if (func_001688b8() == 0) {
            cm_data_back_read = 0;
        }
    }
}
}  // Tz

// 002537c8 (was src/anon/tiny_more3.cpp)
namespace n002537c8 {
extern u32 cmdata_entries asm("cmdata_entries");
/*TARGET 002537c8*/
// 0x0011ee98: definition moved into src/anon/unit_0011c128.cpp

// 00136b90: moved to src/harata/libdk/bgm.cpp

u32 func_002537c8(u32 a0,u32 a1,u32 a2,u32 a3) asm("_Z13func_002537c8jjjj");
// 0x0011ee98: definition moved into src/anon/unit_0011c128.cpp

// 00136b90: moved to src/harata/libdk/bgm.cpp

u32 func_002537c8(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; u32 p=(u32)&cmdata_entries + ((u32)a0 << 4); return ((Ta80Ent16*)p)->field_c; }
}  // namespace n002537c8

// 002537e0 (was src/anon/tiny_auto80_queue.cpp)
namespace n002537e0 {
void cmdata_release_from_index(...) asm("cmdata_release_from_index");
extern u8 cmdata_entries asm("cmdata_entries");
// Releases camp menu data slot `slot` (and the slots after it) if it holds data.
/*TARGET 002537e0*/
void cmdata_release_slot(u32 a0) asm("_Z19cmdata_release_slotj");
void cmdata_release_slot(u32 slot) {
    slot <<= 4;
    Ta80Ent16* ent = (Ta80Ent16*)(slot + (u32)&cmdata_entries);
    u32 data = ent->field_c;
    if (data != 0) {
        cmdata_release_from_index(ent->field_0);
    }
}
}  // namespace n002537e0

// 00253818 (was src/anon/auto80_199_queue.cpp)
namespace n00253818 {
// Frees all camp menu data slots except `keepIdx`.
/*TARGET 00253818*/
void Tz__CMData__FreeDataIdx(s32 a0) asm("_Z23Tz__CMData__FreeDataIdxi");
void Tz__CMData__FreeDataIdx(s32 keepIdx) {  // entry16_find_free
    s32 idx = 1;
    u8* base = &cmdata_entries;
    Entry00253818* ent = (Entry00253818*)(base + 16);
    s32 keep = keepIdx;

    while (1) {
        if (idx != keep) {
            if (ent->a3 != 0) {
                cmdata_release_from_index(ent->a0);
            }
        }

        idx = idx + 1;
        if (idx < 7) {
            ent = ent + 1;
            continue;
        }
        break;
    }
}
}  // namespace n00253818

// 00253888 (was src/anon/batch_w48.cpp)
namespace n00253888 {
struct E2538 { s32 a; s32 b; s32 c; u8* d; };
extern E2538 cmdata_entries[7] asm("cmdata_entries");
extern u8 cmdata_buffer[] asm("cmdata_buffer");
extern s32 cmdata_used_size asm("cmdata_used_size");
extern s32 cmdata_next_id asm("cmdata_next_id");
// Releases camp menu data slots from index `a` to the end of the table.
/*TARGET 00253888*/
void cmdata_release_from_index(s32 a) asm("cmdata_release_from_index");
void cmdata_release_from_index(s32 a) {
    u8* base = cmdata_buffer;
    E2538* e = cmdata_entries;
    s32 offset = 0;
    for (s32 i = 6; i >= 0; i--, e++) {
        if (e->d) {
            if (!(e->a < a)) {
                if (e->a == a) offset = e->d - base;
                e->a = 0;
                e->b = 0;
                e->d = 0;
                e->c = 0;
            }
        }
    }
    cmdata_used_size = offset;
    cmdata_next_id = a;
}
}  // namespace n00253888

// 002538f8 (was src/anon/auto200_999.cpp)
namespace n002538f8 {
extern u8 cmdata_entries asm("cmdata_entries");
/*TARGET 002538f8*/
// 0x00232718: definition moved into src/anon/unit_00231500.cpp

u32 entry16_get_flag_bit(u32 a0) asm("_Z20entry16_get_flag_bitj");
// 0x00232718: definition moved into src/anon/unit_00231500.cpp

u32 entry16_get_flag_bit(u32 slot) {
    u32 base = (u32)&cmdata_entries;
    slot <<= 4;
    slot += base;
    u32 flags = ((Ta80Ent16*)slot)->flags;
    return (flags & 1) != 0;
}
}  // namespace n002538f8

// 00253918 (was src/tozawa/cmenu_data.cpp)
namespace Tz { // method 00253918
extern u8 cm_data_back_read asm("cm_data_back_read");
/*TARGET 00253918*/
u32 CMData::isBackRead() {
    return (u32)cm_data_back_read;
}
}  // Tz

// 00253928 (was src/anon/tiny_auto80_solver.cpp)
namespace n00253928 {
extern u8 cmdata_entries asm("cmdata_entries");
// Camp menu data: returns bit 1 of entry `slot`.
/*TARGET 00253928*/
u32 entry16_get_bit1(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z16entry16_get_bit1jjjjjjjj");
u32 entry16_get_bit1(u32 slot, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // entry16_get_bit1
    u32 ent = slot, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, bit, base;
    base = (u32)&cmdata_entries;
    ent = (u32)(ent << 4);    ent = (u32)(ent + base);
    bit = *(u32*)((u32)ent + (s32)(4));
    bit = (u32)((s32)bit >> 1);
    bit = (u32)(bit & 0x0001u);
    return bit;
}
}  // namespace n00253928

// 00253948 (was src/anon/batch_w23.cpp)
namespace n00253948 {
/*TARGET 00253948*/
// Round up to a multiple of 64
s32 round_up_64(s32 x) asm("round_up_64");
// Round up to a multiple of 64
s32 round_up_64(s32 x) {
    if (x & 63) x = x / 64 * 64 + 64;
    return x;
}
}  // namespace n00253948

// 00253978 (was src/anon/auto80_199_queue.cpp)
namespace n00253978 {
// Completion callback for a camp menu background read: stores the loaded size
// `value` in entry `ent`, marks it loaded, adds the 64-byte-rounded size to the
// used total and clears the read-in-progress flag.
/*TARGET 00253978*/
void Tz__CMData__ReadCallback(u32 a0, u32 a1, Entry00253978* a2) asm("_Z24Tz__CMData__ReadCallbackjjP13Entry00253978");
void Tz__CMData__ReadCallback(u32 a0, u32 value, Entry00253978* ent) {
    (void)a0;

    if (ent != 0) {
        if (ent->v12 != 0) {
            ent->v8 = value;
            ent->v4 = 1;
            u32* s0 = &cmdata_used_size;
            u32 v0 = round_up_64(value);
            *s0 = *s0 + v0;
        }
    }

    cm_data_back_read = 0;
}
}  // namespace n00253978

// 002539d0 (was src/anon/tiny.cpp)
namespace n002539d0 {
void Tz__CMData__ReadCallback(void*) asm("_Z24Tz__CMData__ReadCallbackPv");
/*TARGET 002539d0*/
void cmdata_bd_read_callback(BD_VALUE* bd) asm("_Z23cmdata_bd_read_callbackP8BD_VALUE");
void cmdata_bd_read_callback(BD_VALUE* bd) { Tz__CMData__ReadCallback(bd); }
}  // namespace n002539d0

// 002539e8 (was src/anon/batch_w3769.cpp)
namespace n002539e8 {
struct Slot { s32 id; s32 st; s32 c; s32 d; };
extern u8 cm_data_back_read asm("cm_data_back_read");
extern u32 menu_2ld_file_names[] asm("menu_2ld_file_names");
extern Slot cmdata_entries[] asm("cmdata_entries");
extern s32 cmdata_next_id asm("cmdata_next_id");
u8* func_00253b30(u8*, u32) asm("func_00253b30");
void strcpy(u8*, u32) asm("strcpy");
s32 get_global_ptr_1dae6c0() asm("get_global_ptr_1dae6c0");
void Tz__CMData__ReadCallback(void*) asm("Tz__CMData__ReadCallback");
void cmdata_bd_read_callback(void*) asm("cmdata_bd_read_callback");
void YS__FILE__ReadBarBack(u8*, s32, void (*)(void*), Slot*) asm("YS__FILE__ReadBarBack");
void YS__FILE__ReadBack(u8*, s32, void (*)(void*), Slot*) asm("YS__FILE__ReadBack");
/*TARGET 002539e8*/
// Starts a background read for camp-menu data slot `idx` from `key0` or the slot's default file
// name (slot 6 reads a plain file, the others go through a BAR archive) and marks the slot as
// loading. Returns -1 if a read is already running, else 0.
s32 Tz__CMData__BackRead(s32 idx0, u32 key0) asm("Tz__CMData__BackRead");
s32 Tz__CMData__BackRead(s32 idx, u32 key0)
{
    u8 buf[128];
    if (cm_data_back_read) return -1;
    u32 key;
    if (key0) key = key0; else key = menu_2ld_file_names[idx];
    if (idx != 6) {
        key = (u32)func_00253b30(buf, key);
    } else {
        strcpy(buf, key0);
        key = (u32)buf;
    }
    Slot* s = &cmdata_entries[idx];
    s->id = cmdata_next_id++;
    s->st = 2;
    s->d = get_global_ptr_1dae6c0();
    s->c = 0;
    if (idx != 6) {
        YS__FILE__ReadBarBack((u8*)key, s->d, Tz__CMData__ReadCallback, s);
    } else {
        Slot* q = &cmdata_entries[6]; YS__FILE__ReadBack((u8*)key, q->d, cmdata_bd_read_callback, q);
    }
    cm_data_back_read = 1;
    return 0;
}
}  // namespace n002539e8

// 00253b00 (was src/anon/tiny_auto80_solver.cpp)
namespace n00253b00 {
extern u32 cmdata_used_size asm("cmdata_used_size");
extern u8 cmdata_buffer asm("cmdata_buffer");
/*TARGET 00253b00*/
u32 get_global_ptr_1dae6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z22get_global_ptr_1dae6c0jjjjjjjj");
u32 get_global_ptr_1dae6c0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // get_global_ptr_1dae6c0
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, ptr, base, r15;
    base = (u32)&cmdata_buffer;
    ptr = cmdata_used_size;    ptr = (u32)(ptr + base);
    return ptr;
}
}  // namespace n00253b00

// 00253b18 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00253b18 {
extern u32 cmdata_used_size asm("cmdata_used_size");
// Returns the free space left in the camp menu data buffer (0x73800 bytes minus
// the used size).
/*TARGET 00253b18*/
u32 Tz__CMData__GetFreeSize(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23Tz__CMData__GetFreeSizejjjj");
u32 Tz__CMData__GetFreeSize(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, room, used, r15;
    room = (u32)(0x0007u << 16);
    used = cmdata_used_size;
    room = (u32)(room | 0x3800u);
    room = (u32)(room - used);
    return room;
}
}  // namespace n00253b18

// 00253b30 (was src/anon/auto80_199_queue.cpp)
namespace n00253b30 {
// Builds the camp menu data file name for `fileArg` into `buf`, using a
// language/region folder. Returns `buf`.
/*TARGET 00253b30*/
u32 func_00253b30(u32 a0, u32 a1) asm("_Z13func_00253b30jj");
u32 func_00253b30(u32 buf, u32 fileArg) {
    u32 savedBuf = buf;
    u32 fileId = fileArg;

    if (strcmp(D_0035eed4) == 0) {  // strcmp
        sprintf(savedBuf, &str_file_s_s, region_data_language, fileId);
        return savedBuf;
    }

    sprintf(savedBuf, &str_menu_path_fmt, region_language, fileId);
    return savedBuf;
}
}  // namespace n00253b30

