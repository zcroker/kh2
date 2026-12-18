/*
 * System overview: Colosseum prizes, the Stop status and the mission display.
 * What it does in the game: drops prizes in Olympus Coliseum cups, starts a Coliseum match,
 * freezes objects under Stop (and the star effect), keeps the enemy base class, and runs the
 * mission 2D display: timers, counters, warnings and their sounds.
 * Main classes: YS::PRIZE_COLOSSEUM (AppearTable), YS::HE_COLOSSEUM::Start; YS::STOP
 * (start/end/end_all/exec/get_kind_data/is_damage_reaction); YS::MISSION_WATCH (init/set_param/
 * activate/deactivate); YS::ENEMYBASE (_OVR_initialize/_OVR__dead); YS::MISSION (activate_2d/
 * deactivate_2d/init_mission2d/start_timer/SetTimerParam/SetCountParam/AddCountForce/
 * WarningCount/SetCountWarningSe).
 * Connections: system tables sys_table_set_stop/sys_table_set_ptya; YS::MISSION's main part is in
 * src/yasui/libys/mission.cpp; dk::INFORMATION draws the timers (unit_0014ecb8.cpp).
 */
#include "../yasui/libys/stop.hpp"
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "./unit_001d7458_mission.hpp"
#include "./unit_001b2780_obj.h"
#include "unit_001c7148_structs.hpp"
#include "unit_0019ba60_obj.h"

// 001d7418 (gap: C2 twin of 001d7458)
namespace n001d7418 {
extern u32 ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("YS__PRIZE__PRIZE");
extern u8 ys_prize_colosseum_vtable asm("ys_prize_colosseum_vtable");
// Coliseum prize manager constructor (second copy): builds the base prize manager and
// registers it as the Coliseum prize instance.
u32 func_001d7418(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d7418");
u32 func_001d7418(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_colosseum_vtable;
    r14 = (u32)&ys_prize_colosseum_instance;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)r14 = r16;
    return r2;
}
} // n001d7418

// 001d7458 (from src/anon/tiny_jal_wrappers_reloc.cpp)
namespace n001d7458 {
extern u32 ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("YS__PRIZE__PRIZE");
extern u8 ys_prize_colosseum_vtable asm("ys_prize_colosseum_vtable");
// Coliseum prize manager constructor: builds the base prize manager and registers itself
// as the Coliseum prize instance.
u32 YS__PRIZE_COLOSSEUM__PRIZE_COLOSSEUM(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE_COLOSSEUM__PRIZE_COLOSSEUM");
u32 YS__PRIZE_COLOSSEUM__PRIZE_COLOSSEUM(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_colosseum_vtable;
    r14 = (u32)&ys_prize_colosseum_instance;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)r14 = r16;
    return r2;
}
} // n001d7458

// 001d7498 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001d7498 {
extern u32 ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
u32 func_001a4e30(u32, u32, u32, u32) asm("func_001a4e30");
extern u8 ys_prize_colosseum_vtable asm("ys_prize_colosseum_vtable");
// Coliseum prize manager destructor (base): clears the instance pointer and runs the
// base destructor.
u32 YS__PRIZE_COLOSSEUM__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE_COLOSSEUM__dtor_base");
u32 YS__PRIZE_COLOSSEUM__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_colosseum_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    r13 = (u32)&ys_prize_colosseum_instance;
    *(u32*)r13 = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
} // n001d7498

// 001d74c8 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001d74c8 {
extern u32 ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
u32 func_001a4e30(u32, u32, u32, u32) asm("func_001a4e30");
extern u8 ys_prize_colosseum_vtable asm("ys_prize_colosseum_vtable");
// Coliseum prize manager destructor: clears the instance pointer and runs the base destructor
// (same body as the _base variant).
u32 YS__PRIZE_COLOSSEUM__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__PRIZE_COLOSSEUM__dtor");
u32 YS__PRIZE_COLOSSEUM__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_colosseum_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    r13 = (u32)&ys_prize_colosseum_instance;
    *(u32*)r13 = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
} // n001d74c8

// 001d74f8 (from src/anon/batch_w21.cpp)
namespace n001d74f8 {
void func_00105110(void*) asm("func_00105110");
void func_001a4e30(void*) asm("func_001a4e30");
extern u32 ys_prize_colosseum_vtable asm("ys_prize_colosseum_vtable");
extern void* ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
// Coliseum prize destructor: clears its global instance and frees the prize.
void YS__PRIZE_COLOSSEUM__dtor_delete(void** p) asm("YS__PRIZE_COLOSSEUM__dtor_delete");
void YS__PRIZE_COLOSSEUM__dtor_delete(void** p) {
    *p = &ys_prize_colosseum_vtable;
    ys_prize_colosseum_instance = 0;
    func_001a4e30(p);
    func_00105110(p);
}
} // n001d74f8

// 001d7538 (from src/anon/batch_w91.cpp)
namespace n001d7538 {
u32* func_001ba158(void) asm("func_001ba158");
extern u32 ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
f32 func_00191b70(void) asm("func_00191b70");
s32 func_001a5bd0(u8*, s32, f32) asm("func_001a5bd0");
void colosseum_prize_appear(u8*, s32) asm("colosseum_prize_appear");
s32 YS__MISSION__GetComboCounter(s32) asm("YS__MISSION__GetComboCounter");
// Olympus Coliseum: drops the prizes of a match (doubled in one mode) plus extra prizes
// for the combo count.
void YS__PRIZE_COLOSSEUM__AppearTable(u8* p, u8* q) asm("YS__PRIZE_COLOSSEUM__AppearTable");
void YS__PRIZE_COLOSSEUM__AppearTable(u8* p, u8* q) {
    if (!ys_prize_colosseum_instance) return;
    f32 x = func_00191b70();
    if ((s32)func_001ba158()[5] > 0) x += x;
    for (s32 k = 0; k < 9; k++)
        for (s32 j = 0; j < func_001a5bd0(q, k, x); j++) colosseum_prize_appear(p, 1);
    s32 n = YS__MISSION__GetComboCounter(0) / 2;
    if (n >= 7) n = 6;
    for (s32 i = 0; i < n; i++) colosseum_prize_appear(p, 0);
}
} // n001d7538

// 001d7638 (from src/anon/batch_w58.cpp)
namespace n001d7638 {
s32 func_001bb4a0(void) asm("func_001bb4a0");
struct E16b { u8 pad[16]; };
extern E16b ys_colosseum_prize_appear_table[] asm("ys_colosseum_prize_appear_table");
extern u32 ys_colosseum_prize_value_table[] asm("ys_colosseum_prize_value_table");
extern u32 ys_prize_colosseum_instance asm("ys_prize_colosseum_instance");
u8* prize_appear_scattered(u32, void*, u32) asm("prize_appear_scattered");
void prize_colosseum_phase_move_step(void) asm("prize_colosseum_phase_move_step");
void YS__MISSION__AddCountForce(u32, s32) asm("YS__MISSION__AddCountForce");
u8* func_001ba158(void) asm("func_001ba158");
// Coliseum: drops a prize and counts it toward the mission count.
void colosseum_prize_appear(u32 a0, s32 i) asm("colosseum_prize_appear");
void colosseum_prize_appear(u32 a0, s32 i) {
    u8* r = prize_appear_scattered(ys_prize_colosseum_instance, &ys_colosseum_prize_appear_table[i], a0);
    if (!r) return;
    u32 v = ys_colosseum_prize_value_table[i];
    *(void**)&((YsPrizeEffect*)r)->phase_fn = (void*)prize_colosseum_phase_move_step;
    if (!func_001bb4a0()) return;
    YS__MISSION__AddCountForce(v, 0);
    ((YsColosseumRecord*)func_001ba158())->prize_count += v;
}
} // n001d7638

// 001d76c8 (from src/anon/tiny_jal_wrappers.cpp)
namespace n001d76c8 {
u32 prize_colosseum_phase_move(u32, u32, u32, u32) asm("prize_colosseum_phase_move");
// Coliseum prize: runs one move step and always returns 1.
u32 prize_colosseum_phase_move_step(u32 a0, u32 a1, u32 a2, u32 a3) asm("prize_colosseum_phase_move_step");
u32 prize_colosseum_phase_move_step(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = prize_colosseum_phase_move(r4, r5, r6, r7);
    r2 = (u32)((s32)0u + (1));
    return r2;
}
} // n001d76c8

// 001d76e8 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d76e8 {
void YS__PRIZEEFFECT__get(...) asm("YS__PRIZEEFFECT__get");
extern u8 ys_player asm("ys_player");
// Coliseum prize: gives it to the player when it is active and moving upward.
void YS__PRIZEOBJ__VTABLE_PRIZE_COLOSSEUM__check_get(u32 a0, u8* a1) asm("YS__PRIZEOBJ__VTABLE_PRIZE_COLOSSEUM__check_get");
void YS__PRIZEOBJ__VTABLE_PRIZE_COLOSSEUM__check_get(u32 a0, u8* prizeEffect) {
    (void)a0;
    if (((YsPrizeEffect*)prizeEffect)->field_44 == 0) {
        return;
    }
    if (!(0.0f < ((YsPrizeEffect*)prizeEffect)->dir[1])) {
        return;
    }
    YS__PRIZEEFFECT__get((u32)prizeEffect, *(u32*)&ys_player, 0);
}
} // n001d76e8

// 001d7730 (from src/anon/batch_w208.cpp)
namespace n001d7730 {
struct VT208 { void* f[22]; void (*fn)(void*, void*); };
struct Obj208 { VT208* vt; };
struct O80_208 { char pad[80]; Obj208* o; };
u8 obj_bounce_on_ground(u32 p, f32 f) asm("obj_bounce_on_ground");
// Coliseum prize move: bounces it on the ground and runs its phase handler.
void prize_colosseum_phase_move(u32, u32, u32, u32) asm("_Z26prize_colosseum_phase_movejjjj");
void prize_colosseum_phase_move(u32 a, u32, u32, u32) {
    O80_208* s = (O80_208*)a;
    obj_bounce_on_ground(a, -0.8f);
    Obj208* o = s->o;
    o->vt->fn(o, s);
}
} // n001d7730

// 001d7778 (from src/anon/tiny_auto80_fptr0.cpp)
namespace n001d7778 {
u32 YS__HE_COLOSSEUM__check_unlock_106() asm("YS__HE_COLOSSEUM__check_unlock_106");
u32 YS__HE_COLOSSEUM__check_unlock_103() asm("YS__HE_COLOSSEUM__check_unlock_103");
u32 YS__HE_COLOSSEUM__check_unlock_104() asm("YS__HE_COLOSSEUM__check_unlock_104");
// Runs the Coliseum unlock checks.
u32 func_001d7778(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d7778");
u32 func_001d7778(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2;
    u32 (*fp_call0_001d77a0)() = YS__HE_COLOSSEUM__check_unlock_106;
    r2 = fp_call0_001d77a0();
    u32 (*fp_call0_001d7828)() = YS__HE_COLOSSEUM__check_unlock_103;
    r2 = fp_call0_001d7828();
    return YS__HE_COLOSSEUM__check_unlock_104();
}
} // n001d7778

// 001d77a0 (from src/anon/batch_w56.cpp)
namespace n001d77a0 {
s32 func_001a6d08(s32) asm("func_001a6d08");
u8* YS__SAVERAM_BATTLE__get_formram(void*, s32) asm("YS__SAVERAM_BATTLE__get_formram");
void YS__MENUFLAG__Set(s32) asm("YS__MENUFLAG__Set");
extern u8 saveram_battle[] asm("saveram_battle");
// Olympus Coliseum: unlocks menu flag 106 once flag 101 is set and four Drive forms
// reach level 5.
void YS__HE_COLOSSEUM__check_unlock_106(void) asm("_Z34YS__HE_COLOSSEUM__check_unlock_106v");
void YS__HE_COLOSSEUM__check_unlock_106(void)
{
    if (func_001a6d08(106)) return;
    if (!func_001a6d08(101)) return;
    for (s32 i = 1; i < 5; i++) {
        if (YS__SAVERAM_BATTLE__get_formram(saveram_battle, i)[2] < 5) return;
    }
    YS__MENUFLAG__Set(106);                       
}
} // n001d77a0

// 001d7828 (from src/anon/auto80_199_queue.cpp)
namespace n001d7828 {
// Unlocks Coliseum menu flag 103 once flag 101 is set and the related counter reaches 5.
void YS__HE_COLOSSEUM__check_unlock_103() asm("YS__HE_COLOSSEUM__check_unlock_103");
void YS__HE_COLOSSEUM__check_unlock_103() {
    if (func_001a6d08(103) != 0) {
        return;
    }

    if (func_001a6d08(101) != 0) {
        if (D_0032f056[0] >= 5) {
            YS__MENUFLAG__Set(103);                       
            return;
        }
    }
}
} // n001d7828

// 001d7880 (from src/anon/batch_w89.cpp)
namespace n001d7880 {
s32 func_001a6d08(u32) asm("func_001a6d08");
void YS__MENUFLAG__Set(u32) asm("YS__MENUFLAG__Set");
s32 func_00181500(u16) asm("func_00181500");
u8* YS__SAVERAM_BATTLE__get_formram(u8*, s32) asm("YS__SAVERAM_BATTLE__get_formram");
extern u16 ys_he_colosseum_unlock104_ids[] asm("ys_he_colosseum_unlock104_ids");
extern u8 saveram_battle asm("saveram_battle");
extern u8 D_0032f056 asm("D_0032f056");
// Olympus Coliseum: unlocks menu flag 104 once all 11 needed story flags are set and all
// five Drive forms and one other value reach level 7.
void YS__HE_COLOSSEUM__check_unlock_104(void) asm("_Z34YS__HE_COLOSSEUM__check_unlock_104v");
void YS__HE_COLOSSEUM__check_unlock_104(void) {
    if (func_001a6d08(104)) return;
    u16* p = ys_he_colosseum_unlock104_ids;
    for (u32 i = 0; i < 11; i++)
        if (!func_00181500(*p++)) return;
    for (s32 j = 1; j < 6; j++)
        if (YS__SAVERAM_BATTLE__get_formram(&saveram_battle, j)[2] < 7) return;
    if (D_0032f056 < 7) return;
    YS__MENUFLAG__Set(104);                       
}
} // n001d7880

// 001d7940 (from src/anon/batch_w10.cpp)
namespace n001d7940 {
u8* func_001ba158(void) asm("func_001ba158");
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
// Starts an Olympus Coliseum match: clears the prize record and restores the party.
void YS__HE_COLOSSEUM__Start(void) asm("YS__HE_COLOSSEUM__Start");
void YS__HE_COLOSSEUM__Start(void) {
    YsColosseumRecord* v = (YsColosseumRecord*)func_001ba158();
    v->prize_count = 0;
    v->field_c = 0;
    v->field_14 = 0;
    v->field_18 = 0;
    YS__RECOV__Exec(12);
}
} // n001d7940

// 001d7970 (from src/anon/tiny.cpp)
namespace n001d7970 {
extern u32 ys_stop_kind_table asm("ys_stop_kind_table");
void sys_table_set_stop(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_stop");
void sys_table_set_stop(u32 a0, u32 a1, u32 a2, u32 a3) {
    ys_stop_kind_table = (u32)a0;
}
} // n001d7970

// 001d7980 (from src/anon/batch_w20.cpp)
namespace n001d7980 {
u8 bsearch(u32, u8*, u32, u32, void*) asm("bsearch");
extern u8* ys_stop_kind_table asm("ys_stop_kind_table");
extern u8 D_003218b8[] asm("D_003218b8");
u8 YS__STOP__get_kind_data(u32 a) asm("YS__STOP__get_kind_data");
u8 YS__STOP__get_kind_data(u32 a) {
    YsStopKindTable* t = (YsStopKindTable*)ys_stop_kind_table;
    return bsearch(a, t->entries, t->count, 4, D_003218b8);
}
} // n001d7980

// 001d79b8 (from src/anon/batch_wcx2.cpp)
namespace n001d79b8 {
struct E_001d79b8 { s32 key; f32 v; };
struct P_001d79b8 { u32 x; E_001d79b8 e[4]; };
void YS__STOP__update_flags(P_001d79b8*) asm("YS__STOP__update_flags");
// Starts a stop (freeze) request with key `key` and value `v` in one of four slots, then
// refreshes the stop flags.
void YS__STOP__start(P_001d79b8* p, s32 key, f32 v) asm("YS__STOP__start");
void YS__STOP__start(P_001d79b8* p, s32 key, f32 v) {
    E_001d79b8* r = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (p->e[i].key == key) { r = &p->e[i]; break; }
        if (p->e[i].key == 0) r = &p->e[i];
    }
    r->key = key;
    r->v = v;
    YS__STOP__update_flags(p);
}
} // n001d79b8

// 001d7a08 (from src/anon/batch_w30.cpp)
namespace n001d7a08 {
void YS__STOP__update_flags(u32, u32) asm("YS__STOP__update_flags");
// Releases a stop request owned by `b` (one of four slots) and refreshes the stop flags.
void YS__STOP__end(u32, u32, u32, u32) asm("_Z13YS__STOP__endjjjj");
void YS__STOP__end(u32 a, u32 b, u32, u32) {
    u32* p = (u32*)a;
    s32 i;
    for (i = 3; i >= 0; i--) {
        if (p[1] == b) {
            p[1] = 0;
            YS__STOP__update_flags(a, b);
            return;
        }
        p += 2;
    }
}
} // n001d7a08

// 001d7a50 (from src/anon/batch_w18.cpp)
namespace n001d7a50 {
struct Ent1d7 { u32 a; u32 b; };
struct Obj1d7 { u32 hdr; Ent1d7 e[4]; };
void YS__STOP__update_flags(u32, u32, u32, u32) asm("YS__STOP__update_flags");
// Ends all four stop effects and updates the stop flags.
void YS__STOP__end_all(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17YS__STOP__end_alljjjj");
void YS__STOP__end_all(u32 a0, u32 a1, u32 a2, u32 a3) {
    Obj1d7* o = (Obj1d7*)a0;
    for (s32 i = 3; i >= 0; i--) o->e[3 - i].a = 0;
    YS__STOP__update_flags(a0, a1, a2, a3);
}
} // n001d7a50

// 001d7a88 (from src/anon/auto80_199_queue.cpp)
namespace n001d7a88 {
// Stop status update: counts down each of the 4 stop entries' timers and clears the
// entry (updating the stop flags) when it runs out.
void YS__STOP__exec(u32 a0) asm("YS__STOP__exec");
void YS__STOP__exec(u32 a0) {
    u32 s16 = a0;
    s32 s17 = 3;
    u32 s18 = a0;

    do {
        if (((YsStopEntry*)(s16 + 4))->kind != 0) {
            f32 time = ((YsStopEntry*)(s16 + 4))->time;
            if (0.0f < time) {
                f32 f0 = time - dk_vsync_func_frame_time;
                ((YsStopEntry*)(s16 + 4))->time = f0;
                if (f0 <= 0.0f) {
                    ((YsStopEntry*)(s16 + 4))->kind = 0;
                    YS__STOP__update_flags(s18);
                }
            }
        }
        s17 = s17 - 1;
        s16 = s16 + 8;
    } while (s17 >= 0);
}
} // n001d7a88

// 001d7b10 (from src/anon/batch_w40.cpp)
namespace n001d7b10 {
u8* YS__STOP__get_kind_data(u32) asm("YS__STOP__get_kind_data");
// Rebuilds the stop flags as the union of the flags of every active stop kind (up to 4).
void YS__STOP__update_flags(u16* p) asm("YS__STOP__update_flags");
void YS__STOP__update_flags(u16* p) {
    *p = 0;
    u32* e = (u32*)(p + 2);
    for (s32 i = 3; i >= 0; i--, e += 2) {
        if (*e) *p |= ((YsStopKind*)YS__STOP__get_kind_data(*e))->flags;
    }
}
} // n001d7b10

// 001d7b80 (from src/yasui/libys/stop.cpp)
namespace YS {
u32 STOP::is_stop() {
    u32 v = ((YsStopData*)this)->flags;
    return v & 0x1u;
}
}  // namespace YS

// 001d7b90 (from src/anon/tiny_leaf.cpp)
namespace n001d7b90 {
// Returns whether a stop (freeze) still allows damage reactions.
u32 YS__STOP__is_damage_reaction(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__STOP__is_damage_reaction");
u32 YS__STOP__is_damage_reaction(u32 stopDataArg, u32 a1, u32 a2, u32 a3) {
    u32 stopData = stopDataArg, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = (u32)(((YsStopData*)stopData)->flags);
    r2 = (u32)(r2 >> 1);
    r2 = (u32)(r2 ^ 0x0001u);
    r2 = (u32)(r2 & 0x0001u);
    return r2;
}
} // n001d7b90

// 001d7ba8 (from src/yasui/libys/stop.cpp)
namespace YS {
u32 STOP::is_star() {
    u32 v = ((YsStopData*)this)->flags;
    v >>= 2;
    return v & 0x1u;
}
}  // namespace YS

// 001d7bb8 (never written before)
namespace n001d7bb8 {
// Returns 1 if bit 3 of the value is clear.
u32 func_001d7bb8(u16* p) asm("func_001d7bb8");
u32 func_001d7bb8(u16* p) {
    u32 v = *p;
    v >>= 3;
    return (v ^ 1) & 0x1u;
}
} // n001d7bb8

// 001d7bd0 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d7bd0 {
void YS__MISSION2D__init(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__MISSION2D__init");
// Mission watch display init.
u32 YS__MISSION_WATCH__init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__MISSION_WATCH__init");
u32 YS__MISSION_WATCH__init(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r16;
    r16 = r4;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))YS__MISSION2D__init)(r4, r5, r6, r7, r8, r9, r10, r11);
    ((YsMissionWatch*)r16)->hi_timer = 0u;
    ((YsMissionWatch*)r16)->param = 0u;
    return r2;
}
} // n001d7bd0

// 001d7c00 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n001d7c00 {
u32 YS__MISSION2D__set_param(u32, u32, u32, u32) asm("YS__MISSION2D__set_param");
// Sets the parameters of a mission watch display.
u32 YS__MISSION_WATCH__set_param(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MISSION_WATCH__set_param");
u32 YS__MISSION_WATCH__set_param(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u, r17 = 0u;
    r16 = r5;
    r17 = r4;
    r2 = YS__MISSION2D__set_param(r4, r5, r6, r7);
    ((YsMissionWatch*)r17)->param = r16;
    return r2;
}
} // n001d7c00

// 001d7c38 (from src/anon/auto80_199_queue.cpp)
namespace n001d7c38 {
u32 dk__INFORMATION__openHiTimer(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("dk__INFORMATION__openHiTimer");
// Activates a mission watch and, if its timer flag is set, opens the on-screen timer
// with its settings.
void YS__MISSION_WATCH__activate(u32 a0) asm("YS__MISSION_WATCH__activate");
void YS__MISSION_WATCH__activate(u32 missionWatchArg) {
    u32 missionWatch = missionWatchArg;
    func_001d16f8(missionWatch);

    U32U8_001d7c38 t7;
    t7.u = ((YsMissionWatch*)missionWatch)->flags.word;
    t7.u = t7.u & 1u;
    if (t7.b == 0) {
        return;
    }

    u32 hi_timer = dk__INFORMATION__openHiTimer(
        ((YsMissionWatch*)missionWatch)->field_4,
        ((YsMissionWatch*)missionWatch)->field_8,
        ((YsMissionWatch*)missionWatch)->field_20,
        ((YsMissionWatch*)missionWatch)->field_24,
        ((YsMissionWatch*)missionWatch)->param);
    ((YsMissionWatch*)missionWatch)->hi_timer = hi_timer;
}
} // n001d7c38

// 001d7c90 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d7c90 {
u32 dk__INFORMATION__closeHiTimer(...) asm("dk__INFORMATION__closeHiTimer");
u32 YS__MISSION2D__clear_flag4(...) asm("YS__MISSION2D__clear_flag4");
// Mission watch stop: closes the timer display, then clears the mission 2D display.
u32 YS__MISSION_WATCH__deactivate(u32 a0) asm("YS__MISSION_WATCH__deactivate");
u32 YS__MISSION_WATCH__deactivate(u32 a0) {
    u32 r4 = a0, r2, r15, r16;
    r16 = r4;
    r15 = ((YsMissionWatch*)r4)->hi_timer;
    r4 = r15;
    if (r15 != 0u) {
        r2 = ((u32(*)(u32))dk__INFORMATION__closeHiTimer)(r4);
        ((YsMissionWatch*)r16)->hi_timer = 0u;
    }
    r4 = r16;
    return ((u32(*)(u32))YS__MISSION2D__clear_flag4)(r4);
}
} // n001d7c90

// 001d7cd0 (from src/anon/batch_w65.cpp)
// shared by the functions below (copies differed only in field names)
struct Bits1536;
struct Bits1536 { u32 lo : 3; u32 kind : 4; u32 hi : 25; };

namespace n001d7cd0 {
extern u8 ys_enemybase_vtable[] asm("ys_enemybase_vtable");
void func_001b3b70(void*, void*, s32, u32) asm("func_001b3b70");
s32 YS__OBJ__is_kinoko(void*) asm("YS__OBJ__is_kinoko");
// Enemy base constructor: builds the battle object, sets the enemy vtable and flags, and default settings unless
// it is a mushroom enemy.
void YS__ENEMYBASE__ENEMYBASE_base(u8* p, u8* q, u32 c) asm("YS__ENEMYBASE__ENEMYBASE_base");
void YS__ENEMYBASE__ENEMYBASE_base(u8* p, u8* q, u32 c) {
    func_001b3b70(p, q, 3, c);
    ((YsU1bObj*)p)->vt = (u32)ys_enemybase_vtable;
    ((YsU1bObj*)p)->flags_588 |= 0x20000;
    if (!YS__OBJ__is_kinoko(p)) ((YsU1bObj*)p)->field_3b0_u = 2;
    ((Bits1536*)&((YsU1bObj*)p)->flags_600)->kind = (((YsObjEntry*)q)->flags16 >> 3 & 1) ? 2 : 1;
}
} // n001d7cd0

// 001d7d68 (from src/anon/batch_w50.cpp)
namespace n001d7d68 {
void func_001b3b70(void*, void*, s32, u32) asm("func_001b3b70");
s32 YS__OBJ__is_kinoko(void*) asm("YS__OBJ__is_kinoko");
extern u8 ys_enemybase_vtable[] asm("ys_enemybase_vtable");
// Enemy base constructor: builds the battle object, sets the enemy vtable and flags, and default settings unless
// it is a mushroom enemy.
void YS__ENEMYBASE__ENEMYBASE(u8* o, u8* a, u32 b) asm("YS__ENEMYBASE__ENEMYBASE");
void YS__ENEMYBASE__ENEMYBASE(u8* o, u8* a, u32 b) {
    func_001b3b70(o, a, 3, b);
    ((YsU1bObj*)o)->vt = (u32)ys_enemybase_vtable;
    ((YsU1bObj*)o)->flags_588 |= 0x20000;
    if (!YS__OBJ__is_kinoko(o)) ((YsU1bObj*)o)->field_3b0_u = 2;
    ((Bits1536*)&((YsU1bObj*)o)->flags_600)->kind = (((YsObjEntry*)a)->flags16 >> 3 & 1) ? 2 : 1;
}
} // n001d7d68

// 001d7e00 (from src/anon/batch_w21.cpp)
namespace n001d7e00 {
void YS__TARGET__search_by_kind(void*, s32, void*) asm("YS__TARGET__search_by_kind");
void YS__STDOBJ___OVR_initialize(void*) asm("YS__STDOBJ___OVR_initialize");
void YS__ENEMYBASE___OVR_initialize(u8* p) asm("YS__ENEMYBASE___OVR_initialize");
void YS__ENEMYBASE___OVR_initialize(u8* p) {
    YS__TARGET__search_by_kind(((YsU1bObj*)p)->target, 2, p);
    YS__STDOBJ___OVR_initialize(p);
}
} // n001d7e00

// 001d7e38 (never written before)
namespace n001d7e38 {
void YS__UNIT_GROUP__leave_enemy(u32, u8*) asm("YS__UNIT_GROUP__leave_enemy");
void YS__OBJ___OVR_leave(u8*) asm("YS__OBJ___OVR_leave");
// Enemy leaves: tells its group, then runs the base leave.
void func_001d7e38(u8* p) asm("func_001d7e38");
void func_001d7e38(u8* p) {
    u32 o = ((YsEnemyBaseGroup*)p)->unit_group;
    if (o) YS__UNIT_GROUP__leave_enemy(o, p);
    YS__OBJ___OVR_leave(p);
}
} // n001d7e38

// 001d7e78 (from src/anon/batch_w22.cpp)
namespace n001d7e78 {
void YS__UNIT_GROUP__dead_enemy(u32, void*) asm("YS__UNIT_GROUP__dead_enemy");
void YS__PIERROT___OVR__dead(void*) asm("YS__PIERROT___OVR__dead");
// Enemy death: tells its group the enemy is dead, then runs the base death.
void YS__ENEMYBASE___OVR__dead(u8* p) asm("YS__ENEMYBASE___OVR__dead");
void YS__ENEMYBASE___OVR__dead(u8* p) {
    u32 o = ((YsEnemyBaseGroup*)p)->unit_group;
    if (o) YS__UNIT_GROUP__dead_enemy(o, p);
    YS__PIERROT___OVR__dead(p);
}
} // n001d7e78

// 001d7eb8 (from src/anon/tiny.cpp)
namespace n001d7eb8 {
void sys_table_set_ptya(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_ptya");
extern u32 sys_ptya asm("sys_ptya");
void sys_table_set_ptya(u32 a0, u32 a1, u32 a2, u32 a3) {
    sys_ptya = a0;
}
} // n001d7eb8

// 001d7ec8 (from src/anon/batch_w26.cpp)
namespace n001d7ec8 {
s32 offset_table_has_entry(s32) asm("offset_table_has_entry");
extern u8* sys_ptya asm("sys_ptya");
// Returns an entry from the party offset table, or null if it has none.
u8* offset_table_get_entry(s32 i) asm("offset_table_get_entry");
u8* offset_table_get_entry(s32 i) {
    if (!offset_table_has_entry(i)) return 0;
    u8* b = sys_ptya;
    return b + ((u32*)b)[i + 2];
}
} // n001d7ec8

// 001d7f10 (from src/anon/auto200_999.cpp)
namespace n001d7f10 {
u32 offset_table_has_entry(u32 a0) asm("offset_table_has_entry");
extern u32 sys_ptya asm("sys_ptya");
// Table at sys_ptya: a word count at 4, then one word per entry (nonzero = present).
struct SysPtyaTable {
    u32 field_0;     // 0x0
    u32 count;       // 0x4 number of entries
    u32 entry[1];    // 0x8 one word per entry
};
typedef char check_SysPtyaTable_count[(offsetof(SysPtyaTable, count) == 4) ? 1 : -1];
typedef char check_SysPtyaTable_entry[(offsetof(SysPtyaTable, entry) == 8) ? 1 : -1];
// Returns whether the party table has an entry at the index.
u32 offset_table_has_entry(u32 a0) {
    SysPtyaTable* t = (SysPtyaTable*)sys_ptya;
    u32 ret = 0;
    if ((s32)a0 < (s32)t->count) ret = t->entry[a0] != 0;
    return ret;
}
} // n001d7f10

// 001d7f40 (from src/anon/batch_w23.cpp)
namespace n001d7f40 {
struct E68 { u8 id; u8 pad[67]; };
struct T1d7 { s32 n; E68 e[1]; };
// Returns the slot index whose id byte matches, or -1.
s32 find_slot_by_byte(T1d7* t, u32 id) asm("find_slot_by_byte");
s32 find_slot_by_byte(T1d7* t, u32 id) {                      
    s32 i;
    for (i = 0; i < t->n; i++) {
        if (t->e[i].id == id) return i;
    }
    return -1;
}
} // n001d7f40

// 001d7f80 (from src/anon/batch_w63.cpp)
namespace n001d7f80 {
typedef void (*VFn)(void*);
// Mission display: turns on every mission 2D part that is not hidden and marks the parts as active.
void YS__MISSION__activate_2d(u8* p) asm("YS__MISSION__activate_2d");
void YS__MISSION__activate_2d(u8* p) {
    for (s32 i = 0; i < ((YsMissionParts*)p)->part2d_count; i++) {
        u8* o = (u8*)((YsMissionParts*)p)->part2d[i];
        if (!(((YsMission2D*)o)->flags.word & 0x10)) (*(VFn**)o)[1](o);
    }
    ((YsMissionParts*)p)->flags |= 1;
}
} // n001d7f80

// 001d8010 (from src/anon/auto80_199_queue.cpp)
namespace n001d8010 {
// Rebuilds the mission 2D display: if the mission has parts, deactivates them when
// active and activates them again.
void YS__MISSION__Reactivate2d(u32 a0) asm("YS__MISSION__Reactivate2d");
void YS__MISSION__Reactivate2d(u32 a0) {
    u32 parts = func_001bb4a0(a0);
    if (parts == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 flags = ((YsMissionParts*)parts)->flags;
    flags = flags & 1u;
    if (flags != 0) {
        parts = func_001bbcb0();
        YS__MISSION__deactivate_2d(parts);
    }

    parts = func_001bbcb0();
    YS__MISSION__activate_2d(parts);
}
} // n001d8010

// 001d8070 (from src/anon/batch_w57.cpp)
namespace n001d8070 {
// Mission display: turns off every mission 2D part and marks the parts as inactive.
void YS__MISSION__deactivate_2d(u8* t) asm("YS__MISSION__deactivate_2d");
void YS__MISSION__deactivate_2d(u8* t) {
    for (s32 i = 0; i < ((YsMissionParts*)t)->part2d_count; i++) {
        void** o = (void**)((YsMissionParts*)t)->part2d[i];
        (*(void (**)(void*))(*(u8**)o + 8))(o);
    }
    ((YsMissionParts*)t)->flags &= ~1u;
}
} // n001d8070

// 001d80f0 (from src/anon/auto80_199_queue.cpp)
namespace n001d80f0 {
// Hides the mission 2D display: deactivates its parts if active, otherwise flags them
// (bit 0x2) to stay hidden.
void YS__MISSION__Deactivate2d(u32 a0) asm("YS__MISSION__Deactivate2d");
void YS__MISSION__Deactivate2d(u32 a0) {
    u32 parts = func_001bb4a0(a0);
    if (parts == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 flags = ((YsMissionParts*)parts)->flags;
    flags = flags & 1u;
    if (flags != 0) {
        parts = func_001bbcb0();
        YS__MISSION__deactivate_2d(parts);
        return;
    }

    parts = func_001bbcb0();
    flags = ((YsMissionParts*)parts)->flags;
    flags = flags | 2u;
    ((YsMissionParts*)parts)->flags = flags;
}
} // n001d80f0

// 001d8158 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d8158 {
u32 func_001bb4a0(...) asm("func_001bb4a0");
u32 func_001bbcb0(...) asm("func_001bbcb0");
// Returns nonzero when the mission 2D display is active.
u32 YS__MISSION__is_2d_active(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__MISSION__is_2d_active");
u32 YS__MISSION__is_2d_active(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())func_001bb4a0)();
    r15 = 0u;
    if (r2 != 0u) {
        r2 = ((u32(*)())func_001bbcb0)();
        r15 = ((YsMissionParts*)r2)->flags;
        r15 = (u32)(r15 & 0x0001u);
    }
    r2 = r15;
    return r2;
}
} // n001d8158

// 001d8190 (from src/anon/batch_wcx.cpp)
namespace n001d8190 {
void YS__MISSION__init_mission2d(u32, u32, u32, u32) asm("_Z27YS__MISSION__init_mission2djjjj");
typedef void (*VF0)(u8*, u8);
typedef void (*VF5)(u8*, u32, u32, u32);
void func_001d5370b(u8*, u32, s32) asm("YS__IMAGE_DATA__set_by_bar");
void func_001d16e8(u8*, u8, s32) asm("func_001d16e8");
// Sets up a mission display part from its parameters: slot, position, picture and
// layout, and adds it to the part list.
void YS__MISSION__init_mission2d(u32, u32, u32, u32) asm("_Z27YS__MISSION__init_mission2djjjj");
void YS__MISSION__init_mission2d(u32 a, u32 b, u32 c, u32)
{
    YsMissionParts* p = (YsMissionParts*)a; YsMissionPartParam* d = (YsMissionPartParam*)b; u8* o = (u8*)c;
    (**(VF0**)o)(o, d->slot);
    (*(VF5**)o)[5](o, d->init_gauge, d->field_8, d->field_c);
    if (p->bar) {
        u16 k = d->image;
        if (k) {
            func_001d5370b(o + 4, p->bar, k - 1);
            func_001d16e8(o, d->field_12, p->part2d_count + 3);
        }
    }
    p->part2d[p->part2d_count++] = (YsMission2D*)o;
}
} // n001d8190

// 001d8248 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d8248 {
u32 YS__MISSION__init_mission2d(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__MISSION__init_mission2d");
u32 YS__MISSION__start_timer(u32 a0, u32 a1) asm("YS__MISSION__start_timer");
u32 YS__MISSION__start_timer(u32 a0, u32 missionPartParam) {
    u32 a2 = a0 + ((YsMissionPartParam*)missionPartParam)->slot * 44 + 188;
    return ((u32(*)(u32, u32, u32))YS__MISSION__init_mission2d)(a0, missionPartParam, a2);
}
} // n001d8248

// 001d8270 (from src/anon/auto80_199_queue.cpp)
namespace n001d8270 {
// Sets the timer parameters of the running mission.
void YS__MISSION__SetTimerParam(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MISSION__SetTimerParam");
void YS__MISSION__SetTimerParam(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 slot = a3;
    u32 s17 = a0;
    u32 s18 = a1;
    u32 s19 = a2;

    if (YS__MISSION__is_exec_flag4_clear(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    slot = slot * 44;
    parts = parts + slot;

    U32U8_001d8270 flags;
    flags.u = ((YsMissionTimer*)(parts + 188))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + slot;
    u32 a5 = s17;
    u32 t6 = ((YsMissionTimer*)(slotBase + 188))->vtbl;
    u32 a6 = s18;
    u32 a7 = s19;
    u32 fn = ((u32*)t6)[5];
    ((Fn_001d8270)fn)(slotBase + 188, a5, a6, a7);
}
} // n001d8270

// 001d8310 (from src/anon/auto80_199_queue.cpp)
namespace n001d8310 {
// Starts a mission timer when the mission is running: sets the time `a1` for mission
// `a0`.
void func_001d8310(s32 a0, u32 a1) asm("func_001d8310");
void func_001d8310(s32 a0, u32 a1) {
    u32 slot = a1;
    s32 s17 = a0;

    if (YS__MISSION__is_exec_flag4_clear((u32)s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    slot = slot * 44;
    parts = parts + slot;

    U32U8_001d8310 flags;
    flags.u = ((YsMissionTimer*)(parts + 188))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    parts = parts + slot;

    u32 t5 = ((YsMissionTimer*)(parts + 188))->flags.word;
    slot = parts + 188;
    t5 = t5 & 4u;
    if (t5 == 0) {
        u32 vt = ((YsMissionTimer*)(parts + 188))->vtbl;
        u32 fn = ((u32*)vt)[1];
        ((Fn_001d8310)fn)(slot);
    }

    u32 p5;
    if (s17 >= 0) {
        p5 = (u32)s17;
    } else {
        p5 = ((YsMissionTimer*)slot)->default_start;
    }

    YS__MISSION_TIMER__start(slot, p5);
}
} // n001d8310

// 001d83c0 (from src/anon/auto80_199_queue.cpp)
namespace n001d83c0 {
// Returns the time left on timer slot `a0` of the mission, or 0 if the slot is not set
// or not active.
u32 func_001d83c0(u32 a0) asm("func_001d83c0");
u32 func_001d83c0(u32 a0) {
    u32 slot = a0;

    if (func_001bb4a0(slot) == 0) {
        return 0;
    }

    u32 parts = func_001bbcb0();
    slot = slot * 44;
    parts = parts + slot;

    U32U8_001d83c0 flags;
    flags.u = ((YsMissionTimer*)(parts + 188))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return 0;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + slot;
    return YS__MISSION_TIMER__get(slotBase + 188);
}
} // n001d83c0

// 001d8438 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d8438 {
u32 func_001d83c0(...) asm("func_001d83c0");
u32 func_001d8438() asm("func_001d8438");
u32 func_001d8438() {
    u32 v0 = func_001d83c0();
    return (v0 + 59) / 60;
}
} // n001d8438

// 001d8470 (from src/anon/auto80_199_queue.cpp)
namespace n001d8470 {
// Mission timer slot `a0`: if the slot exists and its timer is flagged active, calls the
// timer's virtual stop/update routine (vtable slot 3).
void func_001d8470(u32 a0) asm("func_001d8470");
void func_001d8470(u32 a0) {
    u32 slot = a0;

    if (func_001bb4a0(slot) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    slot = slot * 44;
    parts = parts + slot;

    U32U8_001d8470 flags;
    flags.u = ((YsMissionTimer*)(parts + 188))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + slot;
    u32 vt = ((YsMissionTimer*)(slotBase + 188))->vtbl;
    u32 fn = ((u32*)vt)[3];
    ((Fn_001d8470)fn)(slotBase + 188);
}
} // n001d8470

// 001d84e0 (from src/anon/auto80_199_queue.cpp)
namespace n001d84e0 {
// Disables the timer display of mission slot `a0`, if it is active.
void func_001d84e0(u32 a0) asm("func_001d84e0");
void func_001d84e0(u32 a0) {
    u32 slot = a0;

    if (func_001bb4a0(slot) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    slot = slot * 44;
    parts = parts + slot;

    U32U8_001d84e0 flags;
    flags.u = ((YsMissionTimer*)(parts + 188))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + slot;
    YS__MISSION2D__disable(slotBase + 188);
}
} // n001d84e0

// 001d8550 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d8550 {
u32 YS__MISSION__init_mission2d(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__MISSION__init_mission2d");
u32 mission_init_count_part(u32 a0, u32 a1) asm("mission_init_count_part");
u32 mission_init_count_part(u32 a0, u32 missionPartParam) {
    u32 a2 = a0 + ((YsMissionPartParam*)missionPartParam)->slot * 56 + 232;
    return ((u32(*)(u32, u32, u32))YS__MISSION__init_mission2d)(a0, missionPartParam, a2);
}
} // n001d8550

// 001d8578 (from src/anon/auto80_199_queue.cpp)
namespace n001d8578 {
// Sets the counter parameters of the running mission.
void YS__MISSION__SetCountParam(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MISSION__SetCountParam");
void YS__MISSION__SetCountParam(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s16 = a3;
    u32 s17 = a0;
    u32 s18 = a1;
    u32 s19 = a2;

    if (YS__MISSION__is_exec_flag4_clear(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 56;
    parts = parts + s16;

    U32U8_001d8578 flags;
    flags.u = ((YsMissionCount*)(parts + 232))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    u32 a5 = s17;
    u32 t6 = ((YsMissionCount*)(slotBase + 232))->vtbl;
    u32 a6 = s18;
    u32 a7 = s19;
    u32 fn = ((u32*)t6)[5];
    ((Fn_001d8578)fn)(slotBase + 232, a5, a6, a7);
}
} // n001d8578

// 001d8618 (from src/anon/auto80_199_queue.cpp)
namespace n001d8618 {
void func_001d17b0(u32 a0) asm("func_001d17b0");
void YS__MISSION_COUNT__set(u32 a0, s32 a1) asm("YS__MISSION_COUNT__set");
// Sets counter slot `a1` of mission `a0` to the mission's value through the counter set
// routine, if the mission is running and the counter is active.
void func_001d8618(u32 a0, u32 a1) asm("func_001d8618");
void func_001d8618(u32 a0, u32 a1) {
    u32 s16 = a1;
    u32 s17 = a0;

    if (YS__MISSION__is_exec_flag4_clear(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 56;
    parts = parts + s16;

    U32U8_001d8618 flags;
    flags.u = ((YsMissionCount*)(parts + 232))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    YS__MISSION_COUNT__set(slotBase + 232, s17);
}
} // n001d8618

// 001d86a0 (from src/anon/batch_w40.cpp)
namespace n001d86a0 {
s32 YS__MISSION__is_exec_flag4_clear(void) asm("YS__MISSION__is_exec_flag4_clear");
u8* func_001bbcb0(void) asm("func_001bbcb0");
void YS__MISSION__AddCountForce(s32, s32) asm("YS__MISSION__AddCountForce");
static inline bool mission_entry_on(s32 i) {
    u8* b = func_001bbcb0();
    u32 off = i * 56;
    return ((YsMissionCount*)(b + off + 232))->flags.bits.on;
}
void mission_add_count(s32 a, s32 i) asm("_ZN2YS7MISSION8AddCountEii");
void mission_add_count(s32 a, s32 i) {
    if (YS__MISSION__is_exec_flag4_clear() && mission_entry_on(i))
        YS__MISSION__AddCountForce(a, i);
}
} // n001d86a0

// 001d8718 (from src/anon/batch_wcx.cpp)
namespace n001d8718 {
s32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
void YS__MISSION_COUNT__set(u8*, s32) asm("YS__MISSION_COUNT__set");
// Mission: adds `base` to count display `i` (only when a mission is active and that display is
// on).
void YS__MISSION__AddCountForce(s32 base, s32 i) asm("YS__MISSION__AddCountForce");
void YS__MISSION__AddCountForce(s32 base, s32 i)
{
    if (!func_001bb4a0()) return;
    u8* t = func_001bbcb0();
    t += i * 56;
    if (!(u8)((YsMissionCount*)(t + 232))->flags.bits.on) return;
    u8* e = func_001bbcb0() + i * 56;
    YS__MISSION_COUNT__set(e + 232, ((YsMissionCount*)(i * 56 + func_001bbcb0() + 232))->count + base);
}
} // n001d8718

// 001d87b8 (from src/anon/batch_w40.cpp)
namespace n001d87b8 {
s32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
static inline bool mission_entry_on(s32 i) {
    u8* b = func_001bbcb0();
    u32 off = i * 56;
    return ((YsMissionCount*)(b + off + 232))->flags.bits.on;
}
// Returns the stored count for one mission entry if a mission is running and the entry is on, else 0.
s32 mission_get_count(s32 i) asm("_ZN2YS7MISSION8GetCountEi");
s32 mission_get_count(s32 i) {
    if (func_001bb4a0()) {
        if (mission_entry_on(i)) return ((YsMissionCount*)(i * 56 + func_001bbcb0() + 232))->count;
    }
    return 0;
}
} // n001d87b8

// 001d8820 (from src/anon/auto80_199_queue.cpp)
namespace n001d8820 {
void func_001d17b0(u32 a0) asm("func_001d17b0");
void YS__MISSION_COUNT__set(u32 a0, s32 a1) asm("YS__MISSION_COUNT__set");
// Refreshes the counter display of mission `a0`: if the mission is running and its
// counter is active, re-applies the current count.
void func_001d8820(u32 a0) asm("func_001d8820");
void func_001d8820(u32 a0) {
    u32 s16 = a0;

    if (YS__MISSION__is_exec_flag4_clear(s16) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 56;
    parts = parts + s16;

    U32U8_001d8820 flags;
    flags.u = ((YsMissionCount*)(parts + 232))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    slotBase = slotBase + 232;
    YS__MISSION_COUNT__set(slotBase, ((YsMissionCount*)slotBase)->field_14);
}
} // n001d8820

// 001d8898 (from src/anon/batch_w1519.cpp)
namespace n001d8898 {
u32 func_001bb4a0() asm("func_001bb4a0");
u32 func_001bbcb0() asm("func_001bbcb0");
// Returns whether a mission counter is in its warning range.
u32 YS__MISSION__IsCountWarning(s32 i) asm("YS__MISSION__IsCountWarning");
u32 YS__MISSION__IsCountWarning(s32 i) {
    if (func_001bb4a0()) {
        u32 b = func_001bbcb0();
        u32 o = i * 0x38;
        if ((u8)((YsMissionCount*)(b + o + 0xe8))->flags.bits.on) { u32 m = ((YsMissionCount*)(func_001bbcb0() + o + 0xe8))->flags.word & 8; return m != 0; }
    }
    return 0;
}
} // n001d8898

// 001d8908 (from src/anon/auto80_199_queue.cpp)
namespace n001d8908 {
// Disables the counter display of mission `a0`, if it is active.
void YS__MISSION__DisableCount(u32 a0) asm("YS__MISSION__DisableCount");
void YS__MISSION__DisableCount(u32 a0) {
    u32 s16 = a0;

    if (func_001bb4a0(s16) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 56;
    parts = parts + s16;

    U32U8_001d8908 flags;
    flags.u = ((YsMissionCount*)(parts + 232))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    YS__MISSION2D__disable(slotBase + 232);
}
} // n001d8908

// 001d8978 (from src/anon/auto80_199_queue.cpp)
namespace n001d8978 {
// Sets the warning sound of counter slot `a1` of the running mission to `a0`, if that
// counter is active.
void YS__MISSION__SetCountWarningSe(u32 a0, u32 a1) asm("YS__MISSION__SetCountWarningSe");
void YS__MISSION__SetCountWarningSe(u32 a0, u32 a1) {
    u32 s16 = a1;
    u32 s17 = a0;

    if (func_001bb4a0(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 56;
    parts = parts + s16;

    U32U8_001d8978 flags;
    flags.u = ((YsMissionCount*)(parts + 232))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    parts = parts + s16;
    ((YsMissionCount*)(parts + 232))->field_28 = s17;
}
} // n001d8978

// 001d89e8 (from src/anon/batch_w85.cpp)
namespace n001d89e8 {
s32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
void YS__MISSION_COUNT__set(void*, s32) asm("YS__MISSION_COUNT__set");
static inline u32 dig1d8_on(YsMissionCount* e) { return e->flags.word & 1; }
// Sets the value `val` on digit `digit` of mission counter `idx`.
void YS__MISSION__SetCountFigureNum(s32 digit, s32 val, s32 idx) asm("YS__MISSION__SetCountFigureNum");
void YS__MISSION__SetCountFigureNum(s32 digit, s32 val, s32 idx) {
    YsMissionCount* e;
    s32 m, n, cur;
    if (!func_001bb4a0()) return;
    if (!(u8)dig1d8_on((YsMissionCount*)(func_001bbcb0() + idx * 56 + 232))) return;
    e = (YsMissionCount*)(func_001bbcb0() + idx * 56 + 232);
    m = 1;
    cur = e->count;
    if (digit > 0) { n = digit; do { m *= 10; } while (--n); }
    YS__MISSION_COUNT__set(e, cur + (val - cur / m % 10) * m);
}
} // n001d89e8

// 001d8ad8 (from src/anon/batch_w59.cpp)
namespace n001d8ad8 {
u8* func_001bbcb0(void) asm("func_001bbcb0");
u32 func_001bb4a0(void) asm("func_001bb4a0");
// Shows or hides the warning of mission counter `idx`: when the counter is active,
// starts the warning if `flag` is set, or stops it if not.
void YS__MISSION__WarningCount(s32 idx, u8 flag) asm("YS__MISSION__WarningCount");
void YS__MISSION__WarningCount(s32 idx, u8 flag) {
    u8* b = func_001bbcb0() + idx * 56;
    if (func_001bb4a0()) {
        u8* o = b + 232;
        u32 f = ((YsMissionCount*)(b + 232))->flags.word;
        u8 on = f & 1;
        if (on) {
            typedef void (*Fn)(u8*);
            if (flag) {
                if (!(f & 8)) (*(Fn**)o)[3](o);
            } else {
                if (f & 8) (*(Fn**)o)[4](o);
            }
        }
    }
}
} // n001d8ad8

// 001d8b68 (from src/anon/auto80_199_queue.cpp)
namespace n001d8b68 {
// Sets up one mission gauge part: inits its 2D object in slot `slot` (52-byte slots from
// offset 400) and sets the gauge to the param's start value.
void func_001d8b68(u32 a0, u32 a1) asm("func_001d8b68");
void func_001d8b68(u32 a0, u32 missionPartParamArg) {
    u32 s16 = a0;
    u32 missionPartParam = missionPartParamArg;
    u32 s18 = 52;

    u32 a2 = ((YsMissionPartParam*)missionPartParam)->slot;
    a2 = a2 * s18;
    a2 = add_left_u32(s16, a2);
    YS__MISSION__init_mission2d(s16, missionPartParam, a2 + 400);

    u32 slot = ((YsMissionPartParam*)missionPartParam)->slot;
    f32 f12 = (f32)(s32)((YsMissionPartParam*)missionPartParam)->init_gauge;
    slot = slot * s18;
    s16 = s16 + slot;
    s16 = s16 + 400;
    YS__MISSION_GAUGE__set(s16, f12);
}
} // n001d8b68

// 001d8bd0 (from src/anon/auto80_199_queue.cpp)
namespace n001d8bd0 {
// Sets the gauge parameters of the running mission.
void YS__MISSION__SetGaugeParam(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MISSION__SetGaugeParam");
void YS__MISSION__SetGaugeParam(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s16 = a3;
    u32 s17 = a0;
    u32 s18 = a1;
    u32 s19 = a2;

    if (YS__MISSION__is_exec_flag4_clear(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 52;
    parts = parts + s16;

    U32U8_001d8bd0 flags;
    flags.u = ((YsMissionGauge*)(parts + 400))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    u32 a5 = s17;
    u32 t6 = ((YsMissionGauge*)(slotBase + 400))->vtbl;
    u32 a6 = s18;
    u32 a7 = s19;
    u32 fn = ((u32*)t6)[5];
    ((Fn_001d8bd0)fn)(slotBase + 400, a5, a6, a7);
}
} // n001d8bd0

// 001d8c70 (from src/anon/auto80_199_queue.cpp)
namespace n001d8c70 {
// Sets the fill of the mission gauge to `a1` when the mission display `a0` is running.
void YS__MISSION__SetGauge(u32 a0, f32 a1) asm("YS__MISSION__SetGauge");
void YS__MISSION__SetGauge(u32 a0, f32 a1) {
    f32 s20 = a1;
    u32 s16 = a0;

    if (YS__MISSION__is_exec_flag4_clear(s16) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    u32 mission_flags = ((YsMission*)parts)->mission_flags;
    if (mission_flags != 0) {
        return;
    }

    parts = func_001bbcb0();
    s16 = s16 * 52;
    parts = parts + s16;

    U32U8_001d8c70 t8;
    t8.u = ((YsMissionGauge*)(parts + 400))->flags.word;
    t8.u = t8.u & 1u;
    if (t8.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    YS__MISSION_GAUGE__set(slotBase + 400, s20);
}
} // n001d8c70

// 001d8d08 (from src/anon/batch_w1565.cpp)
namespace n001d8d08 {
s32 YS__MISSION__is_exec_flag4_clear(s32) asm("YS__MISSION__is_exec_flag4_clear");
void* func_001bbcb0(void) asm("func_001bbcb0");
void YS__MISSION__SetGauge(s32, f32) asm("YS__MISSION__SetGauge");
// Adds to a mission gauge value if the mission runs and the gauge is shown.
void YS__MISSION__AddGauge(s32 i, f32 v) asm("YS__MISSION__AddGauge");
void YS__MISSION__AddGauge(s32 i, f32 v) {
    if (YS__MISSION__is_exec_flag4_clear(i) == 0) return;
    u8* b = (u8*)func_001bbcb0();
    s32 o = i * 52;
    if (!(u8)((YsMissionGauge*)(b + o + 400))->flags.bits.on) return;
    YS__MISSION__SetGauge(i, ((YsMissionGauge*)((u8*)func_001bbcb0() + o + 400))->value + v);
}
} // n001d8d08

// 001d8da0 (from src/anon/auto80_199_queue.cpp)
namespace n001d8da0 {
void YS__MISSION__SetGauge(u32 a0, f32 a1) asm("YS__MISSION__SetGauge");
// Sets the mission gauge to `a1` (scaled to its max, probably) when the mission display
// is running.
void func_001d8da0(u32 a0, f32 a1) asm("func_001d8da0");
void func_001d8da0(u32 a0, f32 a1) {
    f32 s20 = a1;
    u32 s16 = a0;

    if (YS__MISSION__is_exec_flag4_clear(s16) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    u32 s17 = s16 * 52;
    parts = parts + s17;

    U32U8_001d8da0 flags;
    flags.u = ((YsMissionGauge*)(parts + 400))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    parts = parts + s17;
    f32 max = (f32)((YsMissionGauge*)(parts + 400))->max;
    max = max * s20;
    YS__MISSION__SetGauge(s16, max);
}
} // n001d8da0

// 001d8e38 (from src/anon/auto80_199_queue.cpp)
namespace n001d8e38 {
// Returns mission gauge `a0`'s value divided by its max, or 0 when the gauge is not shown (flag
// bit 1 clear).
f32 func_001d8e38(u32 a0) asm("func_001d8e38");
f32 func_001d8e38(u32 a0) {
    u32 s16 = a0;

    if (func_001bb4a0(s16) == 0) {
        return 0.0f;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 52;
    parts = parts + s16;

    U32U8_001d8e38 flags;
    flags.u = ((YsMissionGauge*)(parts + 400))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return 0.0f;
    }

    parts = func_001bbcb0();
    parts = parts + s16;
    parts = parts + 400;
    f32 max = (f32)((YsMissionGauge*)parts)->max;
    f32 value = ((YsMissionGauge*)parts)->value;
    return value / max;
}
} // n001d8e38

// 001d8eb8 (from src/anon/auto80_199_queue.cpp)
namespace n001d8eb8 {
// Returns mission gauge `a0`'s second value (field_1c) divided by its max, or 0 when the gauge is
// not shown (flag bit 1 clear).
f32 func_001d8eb8(u32 a0) asm("func_001d8eb8");
f32 func_001d8eb8(u32 a0) {
    u32 s16 = a0;

    if (func_001bb4a0(s16) == 0) {
        return 0.0f;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 52;
    parts = parts + s16;

    U32U8_001d8eb8 flags;
    flags.u = ((YsMissionGauge*)(parts + 400))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return 0.0f;
    }

    parts = func_001bbcb0();
    parts = parts + s16;
    parts = parts + 400;
    f32 result = (f32)((YsMissionGauge*)parts)->field_1c;
    f32 max = (f32)((YsMissionGauge*)parts)->max;
    result = result / max;
    return result;
}
} // n001d8eb8

// 001d8f38 (from src/anon/batch_w1519.cpp)
namespace n001d8f38 {
u32 func_001bb4a0() asm("func_001bb4a0");
u32 func_001bbcb0() asm("func_001bbcb0");
// Returns whether the given mission gauge is shown and in its warning range; zero when no mission display is
// active.
u32 IsGaugeWarning_w1519(s32 i) asm("_ZN2YS7MISSION14IsGaugeWarningEi");
u32 IsGaugeWarning_w1519(s32 i) {
    if (func_001bb4a0()) {
        u32 b = func_001bbcb0();
        u32 o = i * 0x34;
        if ((u8)((YsMissionGauge*)(b + o + 0x190))->flags.bits.on) { u32 m = ((YsMissionGauge*)(func_001bbcb0() + o + 0x190))->flags.word & 8; return m != 0; }
    }
    return 0;
}
} // n001d8f38

// 001d8fa8 (from src/anon/batch_w58.cpp)
namespace n001d8fa8 {
struct VObj { void** vt; };
typedef void (*VFn)(void*);
s32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
// Mission: turns the warning on or off on mission gauge `i`.
void YS__MISSION__WarningGauge(u8 on, s32 i) asm("YS__MISSION__WarningGauge");
void YS__MISSION__WarningGauge(u8 on, s32 i) {
    if (!func_001bb4a0()) return;
    u8* e = func_001bbcb0() + i * 52;
    u8 f = ((volatile YsMissionGauge*)(e + 400))->flags.word & 1;
    if (!f) return;
    VObj* o = (VObj*)(e + 400);
    if (on) ((VFn)o->vt[3])(o);
    else ((VFn)o->vt[4])(o);
}
} // n001d8fa8

// 001d9028 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001d9028 {
u32 YS__MISSION__init_mission2d(u32, u32, u32, u32) asm("YS__MISSION__init_mission2d");
// Starts a mission combo counter in its slot.
u32 YS__MISSION__start_combo(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MISSION__start_combo");
u32 YS__MISSION__start_combo(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15;
    r15 = (u32)(((YsMissionPartParam*)r5)->slot);
    r15 = (u32)(r15 << 6);
    r6 = (u32)(r4 + r15);
    r6 = (u32)((s32)r6 + (608));
    return YS__MISSION__init_mission2d(r4, r5, r6, r7);
}
} // n001d9028

// 001d9050 (from src/anon/auto80_199_queue.cpp)
namespace n001d9050 {
// Adds `a2` to the combo counter display of mission `a0`, slot `a1`, if the mission is
// running and that counter is active.
void YS__MISSION__AddComboCounter(u32 a0, u32 a1, f32 a2) asm("YS__MISSION__AddComboCounter");
void YS__MISSION__AddComboCounter(u32 a0, u32 a1, f32 a2) {
    f32 s20 = a2;
    u32 s16 = a1 << 6;
    u32 s17 = a0;

    if (YS__MISSION__is_exec_flag4_clear(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    parts = parts + s16;

    U32U8_001d9050 flags;
    flags.u = ((YsMissionCombo*)(parts + 608))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    mission2d_add_count(slotBase + 608, s17, s20);
}
} // n001d9050

// 001d90e0 (from src/anon/auto80_199_queue.cpp)
namespace n001d90e0 {
// Resets the combo counter display of mission `a0`, if the mission is running and that
// counter is active.
void func_001d90e0(u32 a0) asm("func_001d90e0");
void func_001d90e0(u32 a0) {
    u32 s16 = a0 << 6;

    if (YS__MISSION__is_exec_flag4_clear(a0) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    parts = parts + s16;

    U32U8_001d90e0 flags;
    flags.u = ((YsMissionCombo*)(parts + 608))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    YS__COMBOCOUNTER__reset(slotBase + 608);
}
} // n001d90e0

// 001d9148 (from src/anon/batch_w28.cpp)
namespace n001d9148 {
u32 YS__MISSION__GetMaxComboCounter(u32, u32, u32, u32) asm("_Z31YS__MISSION__GetMaxComboCounterjjjj");
u32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
static inline bool entry_on(u32 o) { return ((YsMissionCombo*)(func_001bbcb0() + o + 0x260))->flags.bits.on; }
// Returns the max combo count of the given mission combo counter, or 0.
u32 YS__MISSION__GetMaxComboCounter(u32 i, u32, u32, u32) {
    u32 o = i << 6;
    if (func_001bb4a0()) {
        if (entry_on(o)) return ((YsMissionCombo*)(func_001bbcb0() + o + 0x260))->max_counter;
    }
    return 0;
}
} // n001d9148

// 001d91a8 (from src/anon/auto80_199_queue.cpp)
namespace n001d91a8 {
// Updates the peak value of combo counter slot `a1` with `a0`, if that counter is
// active.
void func_001d91a8(u32 a0, u32 a1) asm("func_001d91a8");
void func_001d91a8(u32 a0, u32 a1) {
    u32 s16 = a1 << 6;
    u32 s17 = a0;

    if (func_001bb4a0(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    parts = parts + s16;

    U32U8_001d91a8 flags;
    flags.u = ((YsMissionCombo*)(parts + 608))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    YS__MISSION2D__update_peak(slotBase + 608, s17);
}
} // n001d91a8

// 001d9228 (from src/anon/batch_w29.cpp)
namespace n001d9228 {
u32 YS__MISSION__GetComboCounter(s32 i) asm("_Z28YS__MISSION__GetComboCounterjjjj");
u32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
// Mission: returns combo counter `i`, or 0.
u32 YS__MISSION__GetComboCounter(s32 i) {
    s32 o = i * 64;
    if (func_001bb4a0()) {
        u32 f = ((YsMissionCombo*)(o + func_001bbcb0() + 608))->flags.word;
        if ((u8)(f & 1))
            return ((YsMissionCombo*)(o + func_001bbcb0() + 608))->counter;
    }
    return 0;
}
} // n001d9228

// 001d9288 (from src/anon/auto80_199_queue.cpp)
namespace n001d9288 {
// Sets the combo counter parameters of the mission display when it is running.
void YS__MISSION__SetComboCounterParam(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MISSION__SetComboCounterParam");
void YS__MISSION__SetComboCounterParam(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 s16 = a3 << 6;
    u32 s17 = a0;
    u32 s18 = a1;
    u32 s19 = a2;

    if (YS__MISSION__is_exec_flag4_clear(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    parts = parts + s16;

    U32U8_001d9288 flags;
    flags.u = ((YsMissionCombo*)(parts + 608))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    u32 a5 = s17;
    u32 t6 = ((YsMissionCombo*)(slotBase + 608))->vtbl;
    u32 a6 = s18;
    u32 a7 = s19;
    u32 fn = ((u32*)t6)[5];
    ((Fn_001d9288)fn)(slotBase + 608, a5, a6, a7);
}
} // n001d9288

// 001d9320 (from src/anon/batch_w41.cpp)
namespace n001d9320 {
struct W41VO { void** vt; u32 f4, f8; u32 flags; };
u32 func_001bb4a0(void) asm("func_001bb4a0");
u8* func_001bbcb0(void) asm("func_001bbcb0");
// Combo counter warning: if the mission display is on and this combo counter is shown but not yet warned,
// triggers its warning.
void WarningComboCounter(s32 i) asm("_ZN2YS7MISSION19WarningComboCounterEi");
void WarningComboCounter(s32 i) {
    u8* e = func_001bbcb0() + i * 64;
    W41VO* o = (W41VO*)(e + 608);
    if (func_001bb4a0()) {
        u32 f = ((YsMissionCombo*)(e + 608))->flags.word;
        if ((u8)(f & 1) && !(f & 8)) ((void (*)(W41VO*))o->vt[3])(o);
    }
}
} // n001d9320

// 001d9388 (from src/anon/auto80_199_queue.cpp)
namespace n001d9388 {
// Sets the warning sound of combo counter slot `a1` of the mission to `a0`, if that
// counter is active.
void func_001d9388(u32 a0, u32 a1) asm("func_001d9388");
void func_001d9388(u32 a0, u32 a1) {
    u32 s16 = a1 << 6;
    u32 s17 = a0;

    if (func_001bb4a0(s17) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    parts = parts + s16;

    U32U8_001d9388 flags;
    flags.u = ((YsMissionCombo*)(parts + 608))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    parts = parts + s16;
    ((YsMissionCombo*)(parts + 608))->field_28 = s17;
}
} // n001d9388

// 001d93f0 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d93f0 {
u32 YS__MISSION__init_mission2d(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__MISSION__init_mission2d");
u32 YS__MISSION__start_watch(u32 a0, u32 a1) asm("YS__MISSION__start_watch");
u32 YS__MISSION__start_watch(u32 a0, u32 missionPartParam) {
    u32 a2 = a0 + ((YsMissionPartParam*)missionPartParam)->slot * 52 + 556;
    return ((u32(*)(u32, u32, u32))YS__MISSION__init_mission2d)(a0, missionPartParam, a2);
}
} // n001d93f0

// 001d9418 (from src/anon/auto80_199_queue.cpp)
namespace n001d9418 {
// Sets the parameter of watch slot `a1` of mission `paramArg` to the mission id, if the
// slot is active.
void func_001d9418(u32 a0, u32 a1) asm("func_001d9418");
void func_001d9418(u32 paramArg, u32 a1) {
    u32 s16 = a1;
    u32 param = paramArg;

    if (func_001bb4a0(param) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 52;
    parts = parts + s16;

    U32U8_001d9418 flags;
    flags.u = ((YsMissionWatch*)(parts + 556))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    parts = parts + s16;
    ((YsMissionWatch*)(parts + 556))->param = param;
}
} // n001d9418

// 001d9488 (from src/anon/auto80_199_queue.cpp)
namespace n001d9488 {
// Disables the watch display of mission `a0`, if it is active.
void YS__MISSION__DisableWatch(u32 a0) asm("YS__MISSION__DisableWatch");
void YS__MISSION__DisableWatch(u32 a0) {
    u32 s16 = a0;

    if (func_001bb4a0(s16) == 0) {
        return;
    }

    u32 parts = func_001bbcb0();
    s16 = s16 * 52;
    parts = parts + s16;

    U32U8_001d9488 flags;
    flags.u = ((YsMissionWatch*)(parts + 556))->flags.word;
    flags.u = flags.u & 1u;
    if (flags.b == 0) {
        return;
    }

    parts = func_001bbcb0();
    u32 slotBase = parts + s16;
    YS__MISSION2D__disable(slotBase + 556);
}
} // n001d9488

// 001d94f8 (from src/anon/batch_w95.cpp)
namespace n001d94f8 {
extern u8 saveram_battle[] asm("saveram_battle");
s32 get_bits5_at(u32*, s32) asm("get_bits5_at");
void masked_byte_store(u32*, s32, s32) asm("masked_byte_store");
u32 func_001a8c10(u32*, s32) asm("func_001a8c10");
u8* YS__SAVERAM_BATTLE__get_partram(u8*, u32) asm("YS__SAVERAM_BATTLE__get_partram");
void give_and_clear_items(u8*, u32) asm("give_and_clear_items");
// Removes party members: for each member in `a` not also in `other`, returns all their
// items to the inventory and clears the equip flags of their abilities.
void party_remove_members_in(u32 a, u32* other) asm("party_remove_members_in");
void party_remove_members_in(u32 a, u32* other) {
    u32 p = a;
    for (s32 i = 0; i < 4; i++) {
        get_bits5_at(&p, i);                 
        for (s32 j = 0; j < 4; j++) {
            if (get_bits5_at(&p, i) == get_bits5_at(other, j)) {                 
                masked_byte_store(&p, i, 18);                      
                break;
            }
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if (get_bits5_at(&p, i) == 18) continue;
        u8* e = YS__SAVERAM_BATTLE__get_partram(saveram_battle, func_001a8c10(&p, i));
        give_and_clear_items(e + 20, 8);
        give_and_clear_items(e + 36, 8);
        give_and_clear_items(e + 52, 8);
        u16* q = (u16*)(e + 80);
        for (s32 n = 0; n < 80; n++) q[n + 2] &= 0x7fff;
    }
}
} // n001d94f8

// 001d9630 (from src/anon/batch_w60.cpp)
namespace n001d9630 {
void YS__ITEM__Get(u16, s32, s32) asm("YS__ITEM__Get");
// Gives each item in a list to the player and clears it.
void give_and_clear_items(u16* p, s32 n) asm("give_and_clear_items");
void give_and_clear_items(u16* p, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        if (p[i]) {
            YS__ITEM__Get(p[i], 100, 0);
            p[i] = 0;
        }
    }
}
} // n001d9630

// 001d9688 (from src/anon/batch_w22.cpp)
namespace n001d9688 {
struct R3 { u8 v[3]; };
u8 counter_inc_cap99(R3*, u32, u32, u32) asm("_Z17counter_inc_cap99jjjj");
u8 counter_inc_cap99(R3* a, u32 b, u32 c, u32) {
    if (a[b].v[c] < 99) a[b].v[c]++;
    return a[b].v[c];
}
} // n001d9688

// 001d96c0 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n001d96c0 {
u32 counter_inc_cap99(u32, u32, u32, u32) asm("counter_inc_cap99");
extern u32 ys_battle_report_counters_ptr asm("ys_battle_report_counters_ptr");  // pointer to the battle report counters (save_data + 0x3fc4)
u32 battle_report_counter_inc(u32 a0, u32 a1, u32 a2, u32 a3) asm("battle_report_counter_inc");
u32 battle_report_counter_inc(u32 a0, u32 a1, u32 a2, u32 a3) {
    return counter_inc_cap99(ys_battle_report_counters_ptr, a0, a1, a3);
}
} // n001d96c0

// 001d96e8 (from src/anon/tiny_leaf.cpp)
namespace n001d96e8 {
u32 battle_report_counter_get(u32 a0, u32 a1, u32 a2, u32 a3) asm("battle_report_counter_get");
extern u32 ys_battle_report_counters_ptr asm("ys_battle_report_counters_ptr");
// Battle report: returns the counter byte for row `a0`, column `a1`.
u32 battle_report_counter_get(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r13 = 0u, r14 = 0u, r15 = 0u;
    r15 = (u32)(r4 << 1);
    r13 = ys_battle_report_counters_ptr;
    r15 = (u32)(r15 + r4);
    r15 = (u32)(r15 + r13);
    r15 = (u32)(r15 + r5);
    r2 = (u32)(*(u8*)((u32)r15 + (s32)(0)));
    return r2;
}
} // n001d96e8

// 001d9708 (never written before)
namespace n001d9708 {
// Clears a Coliseum record block: three counters, then a group of seven and a group of
// four halfword values.
void func_001d9708(u16* p) asm("func_001d9708");
void func_001d9708(u16* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    u16* q = p + 3;
    for (s32 i = 6; i >= 0; i--) { *q = 0; q++; }
    p += 10;
    for (s32 i = 3; i >= 0; i--) { *p = 0; p++; }
}
} // n001d9708

// 001d9768 (from src/anon/auto80_199_queue.cpp)
namespace n001d9768 {
// Constructor of the battle report: clears its counters.
void YS__BATTLE_REPORT__BATTLE_REPORT(u16* a0) asm("YS__BATTLE_REPORT__BATTLE_REPORT");
void YS__BATTLE_REPORT__BATTLE_REPORT(u16* a0) {
    a0[0] = 0;
    a0[1] = 0;
    a0[2] = 0;

    s32 t6 = 6;
    u16* t7 = a0 + 3;
    do {
        *t7 = 0;
        t6 = t6 - 1;
        t7 = t7 + 1;
    } while (t6 >= 0);

    a0 = a0 + 10;
    s32 t7c = 3;
    do {
        *a0 = 0;
        t7c = t7c - 1;
        a0 = a0 + 1;
    } while (t7c >= 0);
}
} // n001d9768

// 001d97c8 (from src/anon/batch_w14.cpp)
namespace n001d97c8 {
extern u16 D_0032fafe[] asm("D_0032fafe");
void YS__BATTLE_REPORT__IncrementFriendRecov(void) asm("YS__BATTLE_REPORT__IncrementFriendRecov");
void YS__BATTLE_REPORT__IncrementFriendRecov(void) {
    if (D_0032fafe[1] < 999) D_0032fafe[1]++;
}
} // n001d97c8

// 001d97f0 (from src/anon/batch_w11.cpp)
namespace n001d97f0 {
extern u16 D_0032fafe[] asm("D_0032fafe");
void YS__BATTLE_REPORT__IncrementFormCount(s32 i) asm("YS__BATTLE_REPORT__IncrementFormCount");
void YS__BATTLE_REPORT__IncrementFormCount(s32 i) {
    if (D_0032fafe[i + 3] < 999) D_0032fafe[i + 3]++;
}
} // n001d97f0

// 001d9820 (from src/anon/batch_w6.cpp)
namespace n001d9820 {
extern u16 D_0032fafe[] asm("D_0032fafe");
void YS__BATTLE_REPORT__IncrementSummonCount(s32 i) asm("YS__BATTLE_REPORT__IncrementSummonCount");
void YS__BATTLE_REPORT__IncrementSummonCount(s32 i) {
    if (D_0032fafe[i + 9] < 999) D_0032fafe[i + 9]++;
}
} // n001d9820

// 001d9850 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d9850 {
u32 func_00181500(...) asm("func_00181500");
// Returns 1 if three story flags are all set.
u32 func_001d9850() asm("func_001d9850");
u32 func_001d9850() {
    u32 result = 0;
    if (func_00181500(4215) != 0) {
        if (func_00181500(9289) != 0) {
            result = (u32)(func_00181500(11325) != 0);
        }
    }
    return result;
}
} // n001d9850

// 001d98a0 (from src/anon/batch_w76.cpp)
namespace n001d98a0 {
s32 YS__ITEM__GetNum(s32, u32) asm("YS__ITEM__GetNum");
extern u8 save_data[] asm("save_data");
extern u8 D_0033bc10[] asm("D_0033bc10");
s32 func_00105868(void*) asm("func_00105868");
s32 func_00276fd0(void) asm("func_00276fd0");
s32 func_001e0a90(void*) asm("func_001e0a90");
static inline bool Is100() { return func_00276fd0() == 100; }
// Returns whether the secret movie can be watched, depending on the game's mode setting:
// the 100% check, a flag, or owning three special items.
bool IsFMSecretMovie(void) asm("_ZN2YS13BATTLE_REPORT15IsFMSecretMovieEv");
bool IsFMSecretMovie(void)
{
    switch (func_00105868(save_data)) {
    case 0:
        return false;
    case 1:
        if (!Is100()) return false;
        return func_001e0a90(D_0033bc10) != 0;
    case 2:
        return Is100();
    case 3:
        return YS__ITEM__GetNum(593, 100) > 0 && YS__ITEM__GetNum(594, 100) > 0 && YS__ITEM__GetNum(595, 100) > 0;
    }
    return false;
}
} // n001d98a0

// 001d9980 (from src/anon/batch_w51.cpp)
namespace n001d9980 {
u32 YS__BATTLE_REPORT__get_result_picture_kind(u32, u32, u32, u32) asm("_Z42YS__BATTLE_REPORT__get_result_picture_kindjjjj");
s32 func_00105868(void*) asm("func_00105868");
s32 func_00276fd0(void) asm("func_00276fd0");
extern u8 save_data[] asm("save_data");
// Picks the battle report result picture kind from func_00105868(save_data) (probably the
// difficulty): 0 and 1 map directly, 2 and 3 give 2/3 and 4/5, the higher one when func_00276fd0
// returns 100.
u32 YS__BATTLE_REPORT__get_result_picture_kind(u32, u32, u32, u32) {
    s32 v = func_00105868(save_data);
    switch (v) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return func_00276fd0() == 100 ? 3 : 2;
    case 3:
        return func_00276fd0() == 100 ? 5 : 4;
    }
    return 0;
}
} // n001d9980

// 001d9a18 (from src/anon/batch_w84.cpp)
namespace n001d9a18 {
u64 __udivdi3(u64, u64) asm("__udivdi3");
extern u32 rand_state asm("rand_state");
static inline u32 Rand() { return rand_state = rand_state * 69069; }
// Picks one of five lottery slots at random (avoiding `a1` when given) and marks it as
// the winner.
void area_lottery_reset(u32 a0, u32 a1, u32, u32) asm("area_lottery_reset");
void area_lottery_reset(u32 a0, u32 a1, u32, u32) {
    u8* p = (u8*)a0;
    s32 n = a1;
    for (s32 i = 0; i < 5; i++) p[i] = 0;
    s32 r;
    if (n < 0) {
        r = __udivdi3(Rand(), 0x33333334);
    } else {
        r = (s32)((s64)((u64)Rand() << 2) >> 32);
        if (!(r < n)) r++;
    }
    p[r] = 2;
}
} // n001d9a18

// 001d9ad8 (from src/anon/tiny_wrappers_more80_reloc.cpp)
namespace n001d9ad8 {
u32 area_lottery_reset(u32, u32, u32, u32) asm("area_lottery_reset");
extern u8 D_01d5baa0 asm("D_01d5baa0");
u32 area_lottery_reset_global(u32 a0, u32 a1, u32 a2, u32 a3) asm("area_lottery_reset_global");
u32 area_lottery_reset_global(u32 a0, u32 a1, u32 a2, u32 a3) {
    return area_lottery_reset((u32)&D_01d5baa0, a0, a2, a3);
}
} // n001d9ad8

// 001d9af8 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d9af8 {
extern u8 D_0036e648 asm("D_0036e648");
// Returns the index (0-4) of the area-lottery entry whose world and area match `a0`, or
// 0 if none.
u32 area_lottery_find_current(u8* a0) asm("area_lottery_find_current");
u32 area_lottery_find_current(u8* a0) {
    u32 t11 = a0[0];
    u8* t12 = &D_0036e648;
    s32 result = 0;
    while (1) {
        u32 t15 = t12[0];
        if (t11 == t15) {
            u32 t14 = t12[1];
            u32 t15b = a0[1];
            if (t15b == t14) {
                return result;
            }
        }
        result += 1;
        if (result < 5) {
            t12 += 2;
            continue;
        }
        break;
    }
    return 0;
}
} // n001d9af8

// 001d9b40 (from src/anon/batch_wcx2.cpp)
namespace n001d9b40 {
extern u8 D_01d5baa0[5] asm("D_01d5baa0");
extern u32 rand_state asm("rand_state");
s32 area_lottery_find_current(void) asm("area_lottery_find_current");
u64 __udivdi3(u64, u64) asm("__udivdi3");
s32 all5_equal_one(u8*) asm("all5_equal_one");
void area_lottery_reset_global(s32) asm("area_lottery_reset_global");
// Area lottery: marks the current area as visited, returns whether it was the chosen one
// (2), picks a new random unvisited area of the 5 as chosen, and resets once all are
// visited.
bool area_lottery_visit(void) asm("area_lottery_visit");
bool area_lottery_visit(void)
{
    s32 k = area_lottery_find_current();
    bool r = D_01d5baa0[k] == 2;
    D_01d5baa0[k] = 1;
    u8 buf[5];
    s32 n = 0;
    for (s32 i = 0; i < 5; i++) {
        if (!D_01d5baa0[i]) buf[n++] = i;
    }
    if (n > 0) {
        u32 seed = rand_state *= 0x10dcd;
        u64 step = __udivdi3((u32)(n - 1) + 0x100000000ULL, (u32)n);
        D_01d5baa0[(s8)buf[(s32)__udivdi3(seed, step)]] = 2;
    }
    if (all5_equal_one(D_01d5baa0)) area_lottery_reset_global(k);
    return r;
}
} // n001d9b40

// 001d9c68 (from src/anon/batch_w23.cpp)
namespace n001d9c68 {
// Returns whether all 5 bytes are 1.
s32 all5_equal_one(u8* p) asm("all5_equal_one");
s32 all5_equal_one(u8* p) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (p[i] != 1) return 0;
    }
    return 1;
}
} // n001d9c68

// 001d9ca0 (from src/anon/batch_w16.cpp)
namespace n001d9ca0 {
void unit_001d7458__static_init_destruct(u32, u32, u32, u32);
void area_lottery_reset(void*, s32) asm("area_lottery_reset");
extern u8 D_01d5baa0 asm("D_01d5baa0");
void unit_001d7458__static_init_destruct(u32 a0, u32 a1, u32, u32) asm("unit_001d7458__static_init_destruct");
void unit_001d7458__static_init_destruct(u32 a0, u32 a1, u32, u32) {
    if (a1 == 0xffff && a0 == 1) area_lottery_reset(&D_01d5baa0, -1);
}
} // n001d9ca0

// 001d9ce0 (from src/anon/tiny_wrappers_more.cpp)
namespace n001d9ce0 {
u32 unit_001d7458__static_init_destruct(u32, u32, u32, u32) asm("unit_001d7458__static_init_destruct");
u32 unit_001d7458__global_ctors(u32 a0, u32 a1, u32 a2, u32 a3) asm("unit_001d7458__global_ctors");
u32 unit_001d7458__global_ctors(u32 a0, u32 a1, u32 a2, u32 a3) {
    return unit_001d7458__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n001d9ce0
