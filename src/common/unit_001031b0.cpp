#include "types.h"

// Menu mode (0x1031b0-0x103f68): set-up and per-frame step of the menu (camp / pause) mode, its
// allocators, the pending map id and warp location, the menu hooks and the static initialiser of
// the menu mode object (0x32b9e8). All globals (0x32b9e8-0x32ba64) are reached as data.
// The set-up hook 0x103100 (before the task manager constructor) is its own unit, unit_00103100.cpp.

struct TASK;

u32 func_00102508__b0(u32, u32, u32, u32) asm("func_00102508");
extern u8 D_0039ea50__b0 asm("D_0039ea50");
#define func_00102508 func_00102508__b0
#define D_0039ea50 D_0039ea50__b0
// 0x1031b0: MENU::CreateTaskManager().
u32 func_001031b0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN4MENU17CreateTaskManagerEv");
u32 func_001031b0(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00102508((u32)&D_0039ea50, 0x00008000u, a2, a3);
}
#undef func_00102508
#undef D_0039ea50

extern "C" {
extern s32 D_003a6a50__b1 asm("menu_current_id");
extern u8 D_0032ba30__b1 asm("D_0032ba30");
extern u8 D_0032ba28__b1 asm("menu_pause_task_running");
extern s32 D_0032b984__b1 asm("D_0032b984");
extern s32 D_0032ba20__b1 asm("menu_next_id");
extern u8 D_0032ba1c__b1 asm("D_0032ba1c");
extern s32 D_0032ba64__b1 asm("D_0032ba64");
void func_00103a40__b1(void) asm("func_00103a40");
s32 menu_lookup_table_id__b1(s32) asm("menu_lookup_table_id");
void func_002530f0__b1(s32) asm("Tz__CampMenu__Exit");
void func_00242fc8__b1(s32) asm("func_00242fc8");
void func_00103748__b1(void) asm("func_00103748");
s32 MENU__IsMapJump__b1(void) asm("MENU__IsMapJump");
void MENU__ExecMapJump__b1(void) asm("MENU__ExecMapJump");
void func_00253180__b1(s32, s32) asm("Tz__CampMenu__Start");
void submenu_request_menu_by_id__b1(s32) asm("submenu_request_menu_by_id");
void func_0014c9f0__b1(s32) asm("func_0014c9f0");
void pad_unlock_all__b1(void) asm("pad_unlock_all");
void func_001384a0__b1(s32) asm("func_001384a0");
void GUMIBATTLE__ChangeGameModeFromPause__b1(void) asm("GUMIBATTLE__ChangeGameModeFromPause");
#define menu_current_id D_003a6a50__b1
#define D_0032ba30 D_0032ba30__b1
#define menu_pause_task_running D_0032ba28__b1
#define D_0032b984 D_0032b984__b1
#define menu_next_id D_0032ba20__b1
#define D_0032ba1c D_0032ba1c__b1
#define D_0032ba64 D_0032ba64__b1
#define func_00103a40 func_00103a40__b1
#define menu_lookup_table_id menu_lookup_table_id__b1
#define Tz__CampMenu__Exit func_002530f0__b1
#define func_00242fc8 func_00242fc8__b1
#define func_00103748 func_00103748__b1
#define MENU__IsMapJump MENU__IsMapJump__b1
#define MENU__ExecMapJump MENU__ExecMapJump__b1
#define Tz__CampMenu__Start func_00253180__b1
#define submenu_request_menu_by_id submenu_request_menu_by_id__b1
#define func_0014c9f0 func_0014c9f0__b1
#define pad_unlock_all pad_unlock_all__b1
#define func_001384a0 func_001384a0__b1
#define GUMIBATTLE__ChangeGameModeFromPause GUMIBATTLE__ChangeGameModeFromPause__b1
// 0x1031d0: menu per-frame step: dispatches the pending map/scene id and runs post-frame hooks.
void MENU__exec(void)
{
    s32 cur;
    s32 next;
    s32 flag;
    s32 mode;

    func_00103a40();
    cur = menu_current_id;
    if ((u32)(cur - 100) >= 800) {
        Tz__CampMenu__Exit(menu_lookup_table_id(cur));
    } else {
        func_00242fc8(menu_lookup_table_id(cur));
    }
    if (D_0032ba30 == 0) {
        func_00103748();
    }
    flag = 0;
    menu_pause_task_running = 0;
    if (MENU__IsMapJump()) {  // get_hook_ptr
        MENU__ExecMapJump();
        flag = 1;
    }
    mode = D_0032b984;
    if (mode != 0 && (mode ^ 2) != 0) {
        next = menu_next_id;
        if (next != -1) {
            s32 v;
            menu_next_id = -1;
            menu_current_id = -1;
            v = menu_lookup_table_id(next);
            if ((u32)(next - 100) >= 800) {
                Tz__CampMenu__Start(v, -999);
            } else {
                submenu_request_menu_by_id(v);
            }
            return;
        }
        menu_current_id = next;
        func_0014c9f0(1);
        if (flag) return;
        pad_unlock_all();
        if (D_0032ba1c == 0) {
            func_001384a0(0);
        }
    } else {
        if (D_0032ba64 != 0) {
            menu_current_id = -1;
            func_0014c9f0(1);
            pad_unlock_all();
            if (D_0032ba1c == 0) {
                func_001384a0(0);
            }
            GUMIBATTLE__ChangeGameModeFromPause();
            return;
        }
        menu_current_id = -1;
        func_0014c9f0(1);
        pad_unlock_all();
        if (D_0032ba1c == 0) {
            func_001384a0(0);
        }
    }
}
}
#undef menu_current_id
#undef D_0032ba30
#undef menu_pause_task_running
#undef D_0032b984
#undef menu_next_id
#undef D_0032ba1c
#undef D_0032ba64
#undef func_00103a40
#undef menu_lookup_table_id
#undef Tz__CampMenu__Exit
#undef func_00242fc8
#undef func_00103748
#undef MENU__IsMapJump
#undef MENU__ExecMapJump
#undef Tz__CampMenu__Start
#undef submenu_request_menu_by_id
#undef func_0014c9f0
#undef pad_unlock_all
#undef func_001384a0
#undef GUMIBATTLE__ChangeGameModeFromPause

void menu_lookup_table_id__b2(BD_VALUE*) asm("menu_lookup_table_id");
#define menu_lookup_table_id menu_lookup_table_id__b2
// 0x103398: Tz::MenuBasic::GetMenuNameId(unsigned int).
void func_00103398(BD_VALUE* bd) asm("_ZN2Tz9MenuBasic13GetMenuNameIdEj");
void func_00103398(BD_VALUE* bd) { menu_lookup_table_id(bd); }
#undef menu_lookup_table_id


// 0x1033b0: Tz::MenuBase::Reset(): id range 0..99 / 100..899 / 900+.
u32 func_001033b0(s32 value) asm("_ZN2Tz8MenuBase5ResetEv");
u32 func_001033b0(s32 value) {
    u32 digits_class = 0;
    if (value >= 100) {
        digits_class = 1;
        if (value >= 900) {
            digits_class = 2;
        }
    }
    return digits_class;
}

extern "C" {
struct KeyVal { s16 key; s16 val; };
extern KeyVal D_00369da8__b4[] asm("D_00369da8");
#define D_00369da8 D_00369da8__b4
// 0x1033d8: map id -> menu name id.
s32 lookup_001033d8(void* key) asm("_Z20menu_lookup_table_idPv");
s32 lookup_001033d8(void* key) {
    s32 val = -1;
    for (s32 i = 0; D_00369da8[i].key >= 0; i++)
        if (D_00369da8[i].key == (s32)key) val = D_00369da8[i].val;
    return val;
}
}
#undef D_00369da8

extern "C" {
extern s16 D_00369d98__b5[] asm("menu_pause_menu_ids");
#define menu_pause_menu_ids D_00369d98__b5
// 0x103428: is `id` in the -1-terminated id table?
s32 MENU__isPauseMenu(s32 id) {
    s32 i;
    s32 is_pause = 0;
    for (i = 0; menu_pause_menu_ids[i] >= 0; i++) {
        if (id == menu_pause_menu_ids[i]) {
            is_pause = 1;
            break;
        }
    }
    return is_pause;
}
}
#undef menu_pause_menu_ids

extern "C" {
void MENU__SetPauseExitCallBack__b6(s32) asm("MENU__SetPauseExitCallBack");
void menu_set_request_id__b6(s32) asm("menu_set_request_id");
void MENU__ClearMapJump__b6(void) asm("MENU__ClearMapJump");
void menu_clear_ba38__b6(void) asm("menu_clear_ba38");
void set_global_byte1__b6(void) asm("set_global_byte1");
u8 dk__Pause__isDisable__b6(void) asm("dk__Pause__isDisable");
void MENU__exec__b6(void) asm("MENU__exec");
void func_00103100__b6(void) asm("func_00103100");
struct S32b9e8 { u8 pad[0x20]; void* f20; void* f24; };
extern S32b9e8 D_0032b9e8__b6 asm("menu_mode");
extern u8 D_0032ba28__b6 asm("menu_pause_task_running");
extern s32 D_0032ba20__b6 asm("menu_next_id");
extern u8 D_0032ba1c__b6 asm("D_0032ba1c");
#define MENU__SetPauseExitCallBack MENU__SetPauseExitCallBack__b6
#define menu_set_request_id menu_set_request_id__b6
#define MENU__ClearMapJump MENU__ClearMapJump__b6
#define menu_clear_ba38 menu_clear_ba38__b6
#define set_global_byte1 set_global_byte1__b6
#define dk__Pause__isDisable dk__Pause__isDisable__b6
#define MENU__exec MENU__exec__b6
#define func_00103100 func_00103100__b6
#define menu_mode D_0032b9e8__b6
#define menu_pause_task_running D_0032ba28__b6
#define menu_next_id D_0032ba20__b6
#define D_0032ba1c D_0032ba1c__b6
// 0x103480: menu mode init: installs the set-up and step hooks.
void MENU__initialize(void) {
    menu_pause_task_running = 0;
    MENU__SetPauseExitCallBack(0);  // set_hook_ptr
    menu_mode.f20 = (void*)func_00103100;
    menu_mode.f24 = (void*)MENU__exec;
    menu_set_request_id(-1);
    MENU__ClearMapJump();  // clear_hook_ptr
    menu_clear_ba38();
    set_global_byte1();  // set_global_byte1
    menu_next_id = -1;
    D_0032ba1c = dk__Pause__isDisable();  // get_global_347e08
}
}
#undef MENU__SetPauseExitCallBack
#undef menu_set_request_id
#undef MENU__ClearMapJump
#undef menu_clear_ba38
#undef set_global_byte1
#undef dk__Pause__isDisable
#undef MENU__exec
#undef func_00103100
#undef menu_mode
#undef menu_pause_task_running
#undef menu_next_id
#undef D_0032ba1c

extern "C" {
s32 func_00103b38__b7(s32) asm("func_00103b38");
extern s32 D_0032ba20__b7 asm("menu_next_id");
extern s32 D_003a6a50__b7 asm("menu_current_id");
#define func_00103b38 func_00103b38__b7
#define menu_next_id D_0032ba20__b7
#define menu_current_id D_003a6a50__b7
// 0x103500: selects the current id; falls back to a saved slot when the id is unknown.
void menu_set_request_id(s32 id) {
    if (func_00103b38(id)) {
        if (menu_next_id != id) menu_next_id = id;
    } else {
        menu_current_id = id;
        menu_next_id = -1;
    }
}
}
#undef func_00103b38
#undef menu_next_id
#undef menu_current_id


// Globals reached by address (shiftable build).
extern u32 SR_0032ba14 asm("menu_allocator");
extern u32 SR_0032ba18 asm("D_0032ba18");
extern u32 SR_0032ba20 asm("menu_next_id");
extern u8 SR_0032ba28 asm("menu_pause_task_running");
extern u32 SR_0032ba2c asm("D_0032ba2c");
extern u32 SR_0032ba34 asm("menu_pause_exit_callback");

// 0x103550: MENU::getType().
namespace MENU {
extern u8 menu_current_id asm("menu_current_id");
u32 getType() {
    return (u32)(*(u32*)((u32)&menu_current_id));
}
}  // namespace MENU

u32 MENU__getReserveType(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)SR_0032ba20;
}

// 0x103570: Tz::LoadDataGetSystem().
u32 func_00103570(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2Tz17LoadDataGetSystemEv");
u32 func_00103570(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)SR_0032ba14;
}

// 0x103580: MENU::GetObjAllocator().
u32 func_00103580(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN4MENU15GetObjAllocatorEv");
u32 func_00103580(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)SR_0032ba18;
}

extern "C" {
void func_001036d0__b9(void*, u32) asm("MENU__CreateAllocator_2");
void* func_00106178__b9(void*, u32) asm("func_00106178");
void* gumibattle_get_allocator__b9(void) asm("gumibattle_get_allocator");
u8* YS__CACHE_BUFF__FixAlloc__b9(u32) asm("YS__CACHE_BUFF__FixAlloc");
extern void* D_0032ba14__b9 asm("menu_allocator");
extern void* D_0032ba18__b9 asm("D_0032ba18");
extern s32 D_0032ba24__b9 asm("menu_game_mode");
extern u8 D_0032ba30__b9 asm("D_0032ba30");
extern s32 D_003a6a50__b9 asm("menu_current_id");
extern u8 D_01f18014__b9[] asm("D_01f18014");
extern u8 D_01f4a014__b9[] asm("D_01f4a014");
#define MENU__CreateAllocator_2 func_001036d0__b9
#define func_00106178 func_00106178__b9
#define gumibattle_get_allocator gumibattle_get_allocator__b9
#define YS__CACHE_BUFF__FixAlloc YS__CACHE_BUFF__FixAlloc__b9
#define menu_allocator D_0032ba14__b9
#define D_0032ba18 D_0032ba18__b9
#define menu_game_mode D_0032ba24__b9
#define D_0032ba30 D_0032ba30__b9
#define menu_current_id D_003a6a50__b9
#define D_01f18014 D_01f18014__b9
#define D_01f4a014 D_01f4a014__b9
// 0x103590: sets up the menu allocators: the given buffer, or one picked by the menu mode.
void MENU__CreateAllocator(s32 lock, void* buf) {
    if (buf) {
        menu_allocator = buf;
        D_0032ba30 = 1;
        return;
    }
    s32 m = menu_game_mode;
    u8* p;
    if ((m == 1 && menu_current_id != 6) || m == 6) {
        p = D_01f18014;
        MENU__CreateAllocator_2(p, 0xa0000);
    } else if (menu_current_id == 6) {
        p = D_01f4a014;
        menu_allocator = func_00106178(p, 0x40000);
        D_0032ba18 = func_00106178(p + 0x40000, 0x2e000);
    } else if (m == 2) {
        menu_allocator = gumibattle_get_allocator();
        D_0032ba18 = 0;
    } else {
        p = YS__CACHE_BUFF__FixAlloc(0xa0000);  // alloc_align128
        menu_allocator = func_00106178(p, 0x38000);
        D_0032ba18 = func_00106178(p + 0x38000, 0x68000);
    }
    D_0032ba30 = lock != 0;
}
}
#undef MENU__CreateAllocator_2
#undef func_00106178
#undef gumibattle_get_allocator
#undef YS__CACHE_BUFF__FixAlloc
#undef menu_allocator
#undef D_0032ba18
#undef menu_game_mode
#undef D_0032ba30
#undef menu_current_id
#undef D_01f18014
#undef D_01f4a014

extern "C" {
extern u8 D_01f18014__b10[] asm("D_01f18014");
extern u32 D_0032ba14__b10 asm("menu_allocator");
extern u32 D_0032ba18__b10 asm("D_0032ba18");
extern u8 D_0032ba30__b10 asm("D_0032ba30");
u32 func_00106178__b10(void *, int) asm("func_00106178");
#define D_01f18014 D_01f18014__b10
#define menu_allocator D_0032ba14__b10
#define D_0032ba18 D_0032ba18__b10
#define D_0032ba30 D_0032ba30__b10
#define func_00106178 func_00106178__b10
// 0x1036d0: splits a buffer into the two menu allocators.
void MENU__CreateAllocator_2(u8 *base, int size)
{
  u8 *new_var;
  u8 *p;
  int n;
  u8 *new_var2;
  if (!base)
  {
    new_var2 = D_01f18014;
    base = new_var2;
  }
  new_var2 = base;
  p = new_var2;
  n = size - 0x68000;
  new_var = new_var2;
  menu_allocator = func_00106178(new_var, n);
  p += n;
  D_0032ba18 = func_00106178(p, 0x68000);
  D_0032ba30 = 1;
}
}
#undef D_01f18014
#undef menu_allocator
#undef D_0032ba18
#undef D_0032ba30
#undef func_00106178

extern "C" {
void func_00170c00__b11(void*) asm("func_00170c00");
extern u8 D_0032ba30__b11 asm("D_0032ba30");
extern s32 D_0032ba24__b11 asm("menu_game_mode");
extern void* D_0032ba14__b11 asm("menu_allocator");
extern u32 D_0032ba18__b11 asm("D_0032ba18");
#define func_00170c00 func_00170c00__b11
#define D_0032ba30 D_0032ba30__b11
#define menu_game_mode D_0032ba24__b11
#define menu_allocator D_0032ba14__b11
#define D_0032ba18 D_0032ba18__b11
// 0x103748: MENU::DestoryAllocator(): frees the menu allocator unless locked or the mode is 1, 2 or 6.
void MENU_DestoryAllocator(void) asm("_ZN4MENU16DestoryAllocatorEv");
void MENU_DestoryAllocator(void) {
    if (!D_0032ba30) {
        s32 m = menu_game_mode;
        if (m == 1) goto done;
        if (m == 2) goto done;
        if (m == 6) goto done;
        func_00170c00(menu_allocator);
    }
done:
    menu_allocator = 0;
    D_0032ba18 = 0;
    D_0032ba30 = 0;
}
}
#undef func_00170c00
#undef D_0032ba30
#undef menu_game_mode
#undef menu_allocator
#undef D_0032ba18

extern "C" {
extern u32 D_0032b91c__b12 asm("D_0032b91c");
extern u8 D_0032ba28__b12 asm("menu_pause_task_running");
void func_00102788__b12(u32, u32, u32, void*) asm("func_00102788");
void func_001037f8__b12(void) asm("MENU__pauseExecTask");
#define D_0032b91c D_0032b91c__b12
#define menu_pause_task_running D_0032ba28__b12
#define func_00102788 func_00102788__b12
#define MENU__pauseExecTask func_001037f8__b12
// 0x1037b8: starts the menu exit task.
void MENU__startPauseTask(void) {
    func_00102788(D_0032b91c, 0, 0x50910, (void*)MENU__pauseExecTask);
    menu_pause_task_running = 1;
}
}
#undef D_0032b91c
#undef menu_pause_task_running
#undef func_00102788
#undef MENU__pauseExecTask

extern "C" {
void MENU__SetPauseExitCallBack__b13(s32) asm("MENU__SetPauseExitCallBack");
void func_0014c9d8__b13(s32) asm("func_0014c9d8");
void func_0014df88__b13(void) asm("func_0014df88");
void func_0014e0d8__b13(void) asm("func_0014e0d8");
void set_global_byte1__b13(void) asm("set_global_byte1");
s32 func_001050c8__b13(void) asm("func_001050c8");
s32 gumibattle_get_allocator__b13(void) asm("gumibattle_get_allocator");
s32 gumimenu_get_allocator__b13(void) asm("gumimenu_get_allocator");
s32 TITLE__GetAllocator__b13(void) asm("TITLE__GetAllocator");
void save_stack_open__b13(s32) asm("save_stack_open");
void MENU__ClearMapJump__b13(void) asm("MENU__ClearMapJump");
void menu_clear_ba38__b13(void) asm("menu_clear_ba38");
void PROC__start__b13(void*) asm("PROC__start");
void pad_lock_all__b13(void) asm("pad_lock_all");
void TASK__kill__b13(void*) asm("TASK__kill");
extern s32 D_0032ba24__b13 asm("menu_game_mode");
extern s32 D_0032b984__b13 asm("D_0032b984");
extern s32 D_0032b9bc__b13 asm("D_0032b9bc");
extern s32 D_0032ba64__b13 asm("D_0032ba64");
extern s32 D_003a6a50__b13 asm("menu_current_id");
struct St32 { u8 pad[28]; s32 f28; };
extern St32 D_0032b968__b13 asm("field_mode");
extern St32 D_0032ba48__b13 asm("gumi_battle_mode");
extern u8 D_0032b9e8__b13[] asm("menu_mode");
#define MENU__SetPauseExitCallBack MENU__SetPauseExitCallBack__b13
#define func_0014c9d8 func_0014c9d8__b13
#define func_0014df88 func_0014df88__b13
#define func_0014e0d8 func_0014e0d8__b13
#define set_global_byte1 set_global_byte1__b13
#define func_001050c8 func_001050c8__b13
#define gumibattle_get_allocator gumibattle_get_allocator__b13
#define gumimenu_get_allocator gumimenu_get_allocator__b13
#define TITLE__GetAllocator TITLE__GetAllocator__b13
#define save_stack_open save_stack_open__b13
#define MENU__ClearMapJump MENU__ClearMapJump__b13
#define menu_clear_ba38 menu_clear_ba38__b13
#define PROC__start PROC__start__b13
#define pad_lock_all pad_lock_all__b13
#define TASK__kill TASK__kill__b13
#define menu_game_mode D_0032ba24__b13
#define D_0032b984 D_0032b984__b13
#define D_0032b9bc D_0032b9bc__b13
#define D_0032ba64 D_0032ba64__b13
#define menu_current_id D_003a6a50__b13
#define field_mode D_0032b968__b13
#define gumi_battle_mode D_0032ba48__b13
#define menu_mode D_0032b9e8__b13
#define IsMode156(m) ((m) == 1 || (m) == 5 || (m) == 6)
static inline bool Is984Two() { return D_0032b984 == 2; }
static inline bool Is9bcTwo() { return D_0032b9bc == 2; }
static inline bool Isa64Two() { return D_0032ba64 == 2; }
// 0x1037f8: the menu exit task: mode-dependent clean-up, then back to the previous mode.
void MENU__pauseExecTask(void* task)
{
    s32 skip = 0;
    MENU__SetPauseExitCallBack(0);  // set_hook_ptr
    if (IsMode156(menu_game_mode) && Is984Two()) skip = 1;
    else if (menu_game_mode == 4 && Is9bcTwo()) skip = 1;
    else if (menu_game_mode == 2) skip = Isa64Two();
    if (!skip) {
        s32 allocator;
        func_0014c9d8(1);
        if (IsMode156(menu_game_mode)) {
            if (menu_current_id != 10) { func_0014df88(); func_0014e0d8(); }
            if (field_mode.f28) field_mode.f28 = 2;
        } else if (menu_game_mode == 2) {
            func_0014df88(); func_0014e0d8();
            if (gumi_battle_mode.f28) gumi_battle_mode.f28 = 2;
        }
        set_global_byte1();  // set_global_byte1
        if (IsMode156(menu_game_mode)) allocator = func_001050c8();
        else if (menu_game_mode == 2) allocator = gumibattle_get_allocator();
        else if (menu_game_mode == 3) allocator = gumimenu_get_allocator();
        else allocator = TITLE__GetAllocator();
        save_stack_open(allocator);
        MENU__ClearMapJump();  // clear_hook_ptr
        menu_clear_ba38();
    }
    PROC__start(menu_mode);
    pad_lock_all();
    TASK__kill(task);
}
#undef IsMode156
}
#undef MENU__SetPauseExitCallBack
#undef func_0014c9d8
#undef func_0014df88
#undef func_0014e0d8
#undef set_global_byte1
#undef func_001050c8
#undef gumibattle_get_allocator
#undef gumimenu_get_allocator
#undef TITLE__GetAllocator
#undef save_stack_open
#undef MENU__ClearMapJump
#undef menu_clear_ba38
#undef PROC__start
#undef pad_lock_all
#undef TASK__kill
#undef menu_game_mode
#undef D_0032b984
#undef D_0032b9bc
#undef D_0032ba64
#undef menu_current_id
#undef field_mode
#undef gumi_battle_mode
#undef menu_mode

extern "C" {
extern void (*D_0032ba34__b14)(void) asm("menu_pause_exit_callback");
extern s32 D_0032ba04__b14 asm("D_0032ba04");
void MENU__SetPauseExitCallBack__b14(s32) asm("MENU__SetPauseExitCallBack");
#define menu_pause_exit_callback D_0032ba34__b14
#define D_0032ba04 D_0032ba04__b14
#define MENU__SetPauseExitCallBack MENU__SetPauseExitCallBack__b14
// 0x1039f8: runs the registered hook if any, otherwise sets the state to 3.
void MENU__pauseExit(void) {
    if (menu_pause_exit_callback) {
        menu_pause_exit_callback();
        MENU__SetPauseExitCallBack(0);  // set_hook_ptr
        return;
    }
    D_0032ba04 = 3;
}
}
#undef menu_pause_exit_callback
#undef D_0032ba04
#undef MENU__SetPauseExitCallBack

u32 func_00105300__b15(void) asm("func_00105300");
u32 MENU__IsMapJump__b15(void) asm("MENU__IsMapJump");
void zero_global_byte__b15(void) asm("zero_global_byte");
void save_stack_close__b15(void) asm("save_stack_close");
u8 dk__Pause__isDisable__b15(void) asm("dk__Pause__isDisable");
void ryj__EFFECT__clear_all_flag_4000000__b15(void) asm("ryj__EFFECT__clear_all_flag_4000000");
void global_object_pop__b15(void) asm("global_object_pop");
void MENU__ExecMapJump__b15(void) asm("MENU__ExecMapJump");
void pad_lock_all__b15(void) asm("pad_lock_all");
void func_0023d368__b15(void) asm("func_0023d368");
extern u32 D_0032ba24__b15 asm("menu_game_mode");
extern u32 D_003a6a50__b15 asm("menu_current_id");
extern u8 D_0032ba1c__b15 asm("D_0032ba1c");
extern u32 D_0032b968__b15 asm("field_mode");
extern u32 D_0032ba48__b15 asm("gumi_battle_mode");
#define func_00105300 func_00105300__b15
#define MENU__IsMapJump MENU__IsMapJump__b15
#define zero_global_byte zero_global_byte__b15
#define save_stack_close save_stack_close__b15
#define dk__Pause__isDisable dk__Pause__isDisable__b15
#define ryj__EFFECT__clear_all_flag_4000000 ryj__EFFECT__clear_all_flag_4000000__b15
#define global_object_pop global_object_pop__b15
#define MENU__ExecMapJump MENU__ExecMapJump__b15
#define pad_lock_all pad_lock_all__b15
#define func_0023d368 func_0023d368__b15
#define menu_game_mode D_0032ba24__b15
#define menu_current_id D_003a6a50__b15
#define D_0032ba1c D_0032ba1c__b15
#define field_mode D_0032b968__b15
#define gumi_battle_mode D_0032ba48__b15
// 0x103a40: MENU::finalize().
void func_00103a40(void) asm("_ZN4MENU8finalizeEv");
void func_00103a40(void) {
    St32* mode;

    if (func_00105300() == 0) {
        if (MENU__IsMapJump() == 0) {  // get_hook_ptr
            u32 t = menu_game_mode;
            if (t == 1 || t == 5 || t == 6) {
                if (menu_current_id != 10) {
                    zero_global_byte();  // zero_global_byte
                }
            }
        }
    }

    save_stack_close();
    D_0032ba1c = dk__Pause__isDisable();  // get_global_347e08
    ryj__EFFECT__clear_all_flag_4000000();
    global_object_pop();

    if (MENU__IsMapJump() != 0) {  // get_hook_ptr
        MENU__ExecMapJump();
        pad_lock_all();
    }

    mode = (St32*)&field_mode;
    if (mode->f28 == 0) {
        mode = (St32*)&gumi_battle_mode;
        if (mode->f28 == 0) {
            return;
        }
    }

    func_0023d368();
    pad_lock_all();
    mode->f28 = 1;
}
#undef func_00105300
#undef MENU__IsMapJump
#undef zero_global_byte
#undef save_stack_close
#undef dk__Pause__isDisable
#undef ryj__EFFECT__clear_all_flag_4000000
#undef global_object_pop
#undef MENU__ExecMapJump
#undef pad_lock_all
#undef func_0023d368
#undef menu_game_mode
#undef menu_current_id
#undef D_0032ba1c
#undef field_mode
#undef gumi_battle_mode

u32 func_00102788__b16(u32, u32, u32, u32) asm("func_00102788");
extern u8 D_0032b9ec__b16 asm("menu_task_manager");
#define func_00102788 func_00102788__b16
// 0x103b38: MENU::isRunning().
u32 func_00103b38(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN4MENU9isRunningEv");
u32 func_00103b38(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)SR_0032ba28;
}

// 0x103b48: creates a task on the menu's manager.
u32 MENU__CreateTask(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00102788(((u32)(*(u32*)((u32)((u32)&D_0032b9ec__b16)))), a0, a1, a2);
}
#undef func_00102788

extern "C" {
extern void* D_0032b9ec__b17 asm("menu_task_manager");
u32 func_00102818__b17(void*, u32, u32, u32, u32) asm("TASK_MANAGER__create_thread");
#define menu_task_manager D_0032b9ec__b17
#define TASK_MANAGER__create_thread func_00102818__b17
// 0x103b78: creates a coroutine task on the menu's manager.
u32 MENU__CreateThread(u32 a, u32 b, u32 c, u32 d) {
    return TASK_MANAGER__create_thread(menu_task_manager, a, b, c, d);
}
}
#undef menu_task_manager
#undef TASK_MANAGER__create_thread

extern u32 D_0032ba24__b18 asm("menu_game_mode");
u32 func_00102c80__b18(void) asm("func_00102c80");
u32 func_00103070__b18(void) asm("func_00103070");
u32 func_00104190__b18(void) asm("func_00104190");
u32 func_001045f0__b18(void) asm("func_001045f0");
void GAME_MODE__getExecMode__b18(void*) asm("GAME_MODE__getExecMode");
#define menu_game_mode D_0032ba24__b18
#define func_00102c80 func_00102c80__b18
#define func_00103070 func_00103070__b18
#define func_00104190 func_00104190__b18
#define func_001045f0 func_001045f0__b18
#define GAME_MODE__getExecMode GAME_MODE__getExecMode__b18
// 0x103bb0: MENU::SetGameMode(int): an explicit mode, or the one of the current game mode object.
void func_00103bb0(s32 mode) asm("_ZN4MENU11SetGameModeEi");
void func_00103bb0(s32 mode) {
    u32 v20 = func_00102c80();
    u32 v19 = func_00103070();
    u32 v18 = func_00104190();
    u32 v17 = func_001045f0();

    u32 out;
    GAME_MODE__getExecMode((void*)&out);

    if (mode != -1) {
        menu_game_mode = (u32)mode;
        return;
    }

    u32 v = out;
    if (v == v20) {
        menu_game_mode = 1;
        return;
    }
    if (v == v19) {
        menu_game_mode = 4;
        return;
    }
    if (v == v18) {
        menu_game_mode = 2;
        return;
    }
    if (v == v17) {
        menu_game_mode = 3;
        return;
    }
}

// 0x103c60 (not in the layout): the menu's game mode.
u32 func_00103c60(void) {
    return menu_game_mode;
}
#undef menu_game_mode
#undef func_00102c80
#undef func_00103070
#undef func_00104190
#undef func_001045f0
#undef GAME_MODE__getExecMode

extern u32 D_0032ba2c__b19 asm("D_0032ba2c");
#define D_0032ba2c D_0032ba2c__b19
void MENU__ClearMapJump(u32 a0, u32 a1, u32 a2, u32 a3) {  // clear_hook_ptr
    SR_0032ba2c = (u32)0;
}

// 0x103c80: MENU::SetMapJump(int).
void func_00103c80(u32 hook, u32 a1, u32 a2, u32 a3) asm("_ZN4MENU10SetMapJumpEi");
void func_00103c80(u32 hook, u32 a1, u32 a2, u32 a3) {
    SR_0032ba2c = (u32)hook;
}

u32 MENU__IsMapJump(u32 a0, u32 a1, u32 a2, u32 a3) {  // get_hook_ptr
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (D_0032ba2c != 0);
}
#undef D_0032ba2c

struct Ids103ca0 { u16 x, y, z; };
struct Loc103ca0 {
    u8 a, b, c, pad;
    Ids103ca0 ids;
    Loc103ca0() { Fill(0xffff); }
    void Fill(s32 v) { a = v; b = v; c = v; ids.x = v; ids.y = v; ids.z = v; }
};
struct Cur103ca0 { u8 type; u8 a, b, c; Ids103ca0 ids; u8 f10; };
extern "C" {
extern s32 D_0032ba2c__b20 asm("D_0032ba2c");
extern s32 D_0032ba24__b20 asm("menu_game_mode");
extern Cur103ca0 D_0032ba38__b20 asm("D_0032ba38");
void MENU__ClearMapJump__b20(void) asm("MENU__ClearMapJump");
void menu_clear_ba38__b20(void) asm("menu_clear_ba38");
void dk__Field__WorldMapStart__b20(s32, u32) asm("dk__Field__WorldMapStart");
s32 func_0014aba8__b20(void) asm("func_0014aba8");
void func_0014aa58__b20(s32, s32, s32) asm("func_0014aa58");
void func_0014a138__b20(s32) asm("func_0014a138");
Loc103ca0 copy_map_jump_info__b20(void) asm("copy_map_jump_info");
Loc103ca0 area_jump_target_build__b20(u8, s32) asm("area_jump_target_build");
void func_00104f58__b20(Loc103ca0*, s32, s32, s32, s32) asm("AREA__MapJump");
#define D_0032ba2c D_0032ba2c__b20
#define menu_game_mode D_0032ba24__b20
#define D_0032ba38 D_0032ba38__b20
#define MENU__ClearMapJump MENU__ClearMapJump__b20
#define menu_clear_ba38 menu_clear_ba38__b20
#define dk__Field__WorldMapStart dk__Field__WorldMapStart__b20
#define func_0014aba8 func_0014aba8__b20
#define func_0014aa58 func_0014aa58__b20
#define func_0014a138 func_0014a138__b20
#define copy_map_jump_info copy_map_jump_info__b20
#define area_jump_target_build area_jump_target_build__b20
#define AREA__MapJump func_00104f58__b20
// 0x103ca0: the menu hook step: per-mode handling, then the warp to the pending location.
void MENU__ExecMapJump(void)
{
    s32 mode = D_0032ba2c;
    Loc103ca0 l;
    MENU__ClearMapJump();
    switch (mode) {
    case 1:
        dk__Field__WorldMapStart(-1, 0x80000000);
        break;
    case 3:
        func_0014aa58(func_0014aba8(), 1, 0);
        func_0014a138(0);
        break;
    case 2:
        if (menu_game_mode == 1) {
            if (D_0032ba38.type == 0) {
                l = copy_map_jump_info();
                AREA__MapJump(&l, 1, 0, 1, 0);
            } else {
                if (D_0032ba38.type == menu_game_mode) {
                    l.a = D_0032ba38.a;
                    l.b = D_0032ba38.b;
                    l.c = D_0032ba38.c;
                    l.ids = D_0032ba38.ids;
                } else {
                    l = area_jump_target_build(D_0032ba38.f10, -1);
                    l.c = D_0032ba38.c;
                }
                AREA__MapJump(&l, 1, 0, 0, 0);
            }
        }
        break;
    }
    menu_clear_ba38();
}

// 0x103e28 (not in the layout): sets a pending warp to a location.
void func_00103e28(s32 a, s32 b, s32 c, s32 x, s32 y, s32 z) {
    D_0032ba38.type = 1;
    D_0032ba38.a = a;
    D_0032ba38.b = b;
    D_0032ba38.c = c;
    D_0032ba38.ids.x = x;
    D_0032ba38.ids.y = y;
    D_0032ba38.ids.z = z;
}

// 0x103e58 (not in the layout): sets a pending warp by place number.
void func_00103e58(s32 f10, s32 c) {
    D_0032ba38.type = 2;
    D_0032ba38.f10 = f10;
    D_0032ba38.c = c;
}
}
#undef D_0032ba2c
#undef menu_game_mode
#undef D_0032ba38
#undef MENU__ClearMapJump
#undef menu_clear_ba38
#undef dk__Field__WorldMapStart
#undef func_0014aba8
#undef func_0014aa58
#undef func_0014a138
#undef copy_map_jump_info
#undef area_jump_target_build
#undef AREA__MapJump

u32 memset__b21(u32, u32, u32, u32) asm("memset");
extern u8 D_0032ba38__b21 asm("D_0032ba38");
#define memset memset__b21
#define D_0032ba38 D_0032ba38__b21
// 0x103e78: clears the pending warp.
u32 menu_clear_ba38(u32 a0, u32 a1, u32 a2, u32 a3) {
    return memset((u32)&D_0032ba38, 0x00000000u, 0x0000000cu, a3);
}
#undef memset
#undef D_0032ba38

extern u32 D_0032b9e8__b22 asm("menu_mode");
#define menu_mode D_0032b9e8__b22
void MENU__SetPauseExitCallBack(u32 callback, u32 a1, u32 a2, u32 a3) {  // set_hook_ptr
    SR_0032ba34 = (u32)callback;
}

// 0x103eb0: getMenuMode().
u32 func_00103eb0(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z11getMenuModev");
u32 func_00103eb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&menu_mode;
}
#undef menu_mode

struct Ctl0 { void* p; u32 f4; u8 f8; u8 pad[11]; u32 f20; u32 f24; u32 f28; u32 f32; u32 f36; u32 f40; };
struct Ctl1 { u16 a; u16 b; u16 c; };
extern Ctl0 D_0032b9e8__b23 asm("menu_mode");
extern u8 D_0032b930__b23[] asm("proc_vtable");
extern Ctl1 D_0032ba3c__b23 asm("D_0032ba3c");
#define menu_mode D_0032b9e8__b23
#define proc_vtable D_0032b930__b23
#define D_0032ba3c D_0032ba3c__b23
// 0x103ec0: the static initialiser (menu mode object and the pending warp's ids).
void menu_static_init_destruct(u32, u32, u32, u32) asm("_Z25menu_static_init_destructjjjj");
void menu_static_init_destruct(u32 a, u32 b, u32, u32) {
    if (b == 0xffff && a == 1) {
        menu_mode.p = proc_vtable;
        menu_mode.f4 = 0;
        menu_mode.f8 = 77;
        menu_mode.f20 = 2;
        menu_mode.f24 = 0x222e0;
        menu_mode.f28 = 0;
        menu_mode.f32 = 0;
        menu_mode.f36 = 0;
        menu_mode.f40 = 4096;
    }
    if (b == 0xffff && a == 1) {
        D_0032ba3c.a = 0;
        D_0032ba3c.b = 0;
        D_0032ba3c.c = 0;
    }
}
#undef menu_mode
#undef proc_vtable
#undef D_0032ba3c


// 0x103f48: its _GLOBAL__I_ stub.
u32 func_00103ec0_u(u32, u32, u32, u32) asm("_Z25menu_static_init_destructjjjj");
extern "C" u32 MENU__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_00103ec0_u(0x00000001u, 0x0000ffffu, a2, a3);
}

