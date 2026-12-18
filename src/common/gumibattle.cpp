/*
 * System overview: the Gummi Ship battle mode (loader).
 * What it does in the game: loads the Gummi Ship flight/battle overlay (ovl_gumibattle.x), keeps
 * the stage number, its pause parameters and state flags, and switches back to the world map or
 * to another game mode from the pause menu.
 * Key functions: GUMIBATTLE__Init, GUMIBATTLE__ChangeGameModeFromPause, GetPauseParam,
 * getGumiBattleStageNo/setGumiBattleStageNo, gumibattle_get_allocator, getGumiBattleMode.
 * Globals: the gumi battle mode object (0x32ba48, a TASK).
 * Connections: YS::FILE (LoadGumiIndex, ReadBackReserved), YS::CACHE_BUFF,
 * WORLDMAP__gumiToWorldMap (src/worldmap), the pad button map. See gumimenu.cpp.
 */
#include "./types.h"

// Gumi battle mode (0x103f68-0x104318): loads the ovl_gumibattle.x overlay and keeps its
// pause parameters and state flags.

struct TASK;

// The gumi battle mode object (0x32ba48). Its vtable is TASK's (0x32b930).
extern u32 proc_vtable;
struct GumiBattleMode {
    u32 vt;          // 0
    u32 f4;          // 4
    u8 f8;           // 8
    u8 pad9[11];
    u32 f14, f18, f1c;
    void* setup;     // 32
    void* ensure;    // 36
    u32 f28;         // 40
    GumiBattleMode() {
        f4 = 0; f1c = 0; setup = 0; ensure = 0;
        f28 = 0x4000; f8 = 71; f18 = 0x29810; f14 = 1;
        vt = (u32)&proc_vtable;
    }
};

struct PauseParam {
    s8 a, b, c, d;
    u32 e;
};

GumiBattleMode gumi_battle_mode;
u32 gumi_battle_ovl_allocator = 0;           // overlay memory allocator
PauseParam* pause_param = 0;   // pause parameters
u32 gumi_battle_stage_no = 0;
u32 gumibattle_mode_value = 1;
s32 D_0032ba84 = 1;
u8 D_0032ba88 = 0;

extern "C" {
void pad_set_button_map(s32);
void YS__FILE__ReadBackReserved(const char*, s32, s32);
void func_00170888(TASK*);
void func_003058a0(u32);  // FlushCache
void YS__FILE__LoadGumiIndex(void);
u32 YS__CACHE_BUFF__FixAlloc(u32);
u32 func_00106178(u32, u32);
PauseParam* func_001063c0(u32, u32);
void func_00106420(void*);
void func_00170c00(u32);
void func_00170320(u32);
void func_01f18014(u32, void*);
void WORLDMAP__gumiToWorldMap(void);
u32 func_0014aba8(void);
void func_0014aa58(u32, s32, s32);
}

struct VObj { void** vt; };
typedef void (*VFn)(void*);
extern "C" VObj* func_001045f0(void);

namespace GUMIBATTLE {

// Gummi Ship battle mode set-up task: sets the pad map, loads the ovl_gumibattle.x
// overlay and the Gummi index, creates a 0xce0000 byte allocator, clears the pause
// params and starts the battle mode.
void Setup(TASK* t) {
    pad_set_button_map(2);
    YS__FILE__ReadBackReserved("ovl_gumibattle.x", 0, 0);
    func_00170888(t);
    func_003058a0(2);
    YS__FILE__LoadGumiIndex();
    func_00170888(t);
    gumi_battle_ovl_allocator = func_00106178(YS__CACHE_BUFF__FixAlloc(0xce0000), 0xce0000);
    PauseParam* p = func_001063c0(8, gumi_battle_ovl_allocator);
    p->a = 0;
    p->d = -1;
    p->b = 0;
    p->c = 0;
    p->e = 0;
    pause_param = p;
    func_01f18014(0, &gumi_battle_mode);
}

// Gummi battle exit task: frees the pause data and the overlay allocator.
void Ensure(TASK*) {
    func_003058a0(2);
    func_01f18014(1, &gumi_battle_mode);
    func_00106420(pause_param);
    u32 allocator = gumi_battle_ovl_allocator;
    pause_param = 0;
    func_00170c00(allocator);
    func_00170320(0);
    gumi_battle_ovl_allocator = 0;
}

}  // namespace GUMIBATTLE

extern "C" {

void GUMIBATTLE__Init(void) {
    gumi_battle_mode.setup = (void*)GUMIBATTLE::Setup;
    gumi_battle_mode.ensure = (void*)GUMIBATTLE::Ensure;
}

// Sets the pause parameters for the Gummi Ship mode.
void func_001040a8(s8 a, s8 b, s8 c, u32 e) {
    pause_param->a = a;
    pause_param->b = b;
    pause_param->c = c;
    pause_param->d = -1;
    pause_param->e = e;
}

}

namespace GUMIBATTLE {

PauseParam* GetPauseParam() {
    return pause_param;
}

}  // namespace GUMIBATTLE

extern "C" {

// Dispatch on the pause state (2: virtual call on an object, 3: helper), then notify.
void GUMIBATTLE__ChangeGameModeFromPause(void) {
    switch (GUMIBATTLE::GetPauseParam()->d) {
    case 0:
    case 1:
        return;
    case 2: {
        VObj* o = func_001045f0();
        ((VFn)o->vt[0])(o);
        break;
    }
    case 3:
        WORLDMAP__gumiToWorldMap();
        break;
    default:
        return;
    }
    func_0014aa58(func_0014aba8(), 15, 0);
}

}

GumiBattleMode* getGumiBattleMode() {
    return &gumi_battle_mode;
}

extern "C" {

u32 getGumiBattleStageNo(void) { return gumi_battle_stage_no; }
u32 func_001041b0(void) { return gumibattle_mode_value; }

// One-shot latch: returns the flag, setting it to 1 the first time.
s32 gumibattle_get_mode_latched(void) {
    s32 mode = D_0032ba84;
    if (mode == 0) {
        D_0032ba84 = 1;
        mode = 1;
    }
    return mode;
}

u8 func_001041e0(void) { return D_0032ba88; }
void setGumiBattleStageNo(u32 a) { gumi_battle_stage_no = a; }
void gumibattle_set_mode_value(u32 a) { gumibattle_mode_value = a; }

// Gummi battle: sets the mode (at least 1) and passes the matching value on.
void func_00104210(s32 requested) {
    s32 mode = requested;
    if (mode <= 0) mode = 1;
    D_0032ba84 = mode;
    switch (mode) {
    case 1: gumibattle_set_mode_value(1); break;
    case 2: gumibattle_set_mode_value(2); break;
    case 3: gumibattle_set_mode_value(3); break;
    }
}

void func_00104278(u8 a) { D_0032ba88 = a; }
u32 gumibattle_get_allocator(void) { return gumi_battle_ovl_allocator; }

}
