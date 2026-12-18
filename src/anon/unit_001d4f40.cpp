/*
 * System overview: Drive form levels (YS::FORM_LEVEL), Anti form (YS::ANTI_FORM), event skip and
 * area skip checks.
 * What it does in the game: levels up Drive forms and checks form conditions (Brave,
 * Limit, Wisdom and Final), gives summon experience tables, decides when the Anti form appears,
 * remembers which events can be skipped, and checks areas in a skip list (YS::CA_SHIP).
 * Main functions: YS::FORM_LEVEL (LevelUp, CheckBrave, CheckLimit, CheckWisdomAndFinal,
 * GetSummonExp, GetSummonTable), YS::ANTI_FORM (CheckForm, IsAnti, IsFinal), YS::EVENT_SKIP
 * (FieldInit, IsSkip, SetSkipFlag, ResetSkipFlag), YS::CA_SHIP (IsSkipArea, ArriveArea,
 * ProgressCallback).
 * Connections: YS::DATABUFF reads the tables; YS::ENEMY::GetLastAttacker; YS::EVENT.
 */
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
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
#include "tiny_auto80_solver_structs.hpp"
#include "unit_001b87a0_obj.h"
#include "../yasui/libys/areadata.h"
#include "unit_001d4f40_structs.hpp"
#include "../tozawa/menu_sound.hpp"

// 001d4f40 (from src/anon/batch_w8017.c)
namespace n001d4f40 {
typedef struct T8 { u8 pad[0x2c]; s32 w2c; } T8;
f32 f_powf(f32, f32) asm("f_powf");
void _Z22YS__MISSION_COUNT__setjjjj(T8*, s32) asm("_Z22YS__MISSION_COUNT__setjjjj");
// Adds a mission count that is halved for each step of a level (at least 1).
void YS__MISSION_COUNT__add_decayed(T8* a0, s32 a1, s32 a2) asm("YS__MISSION_COUNT__add_decayed");
void YS__MISSION_COUNT__add_decayed(T8* a0, s32 a1, s32 a2) {
    a1 = (s32)(a1 * f_powf(0.5f, a2));
    if (a1 == 0) a1 = 1;
    _Z22YS__MISSION_COUNT__setjjjj(a0, a0->w2c + a1);
}
} // n001d4f40

// 001d4fa8 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d4fa8 {
u32 YS__MISSION_COUNT__set(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__MISSION_COUNT__set");
// Sets the step values of a mission counter.
u32 YS__MISSION_COUNT__set_steps(u32 countObj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("YS__MISSION_COUNT__set_steps");
u32 YS__MISSION_COUNT__set_steps(u32 countObj, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 offset = a1;
    u32 stride = ((U1d4f40CountObj*)countObj)->step;
    u32 base = ((U1d4f40CountObj*)countObj)->count;
    offset *= stride;
    base += offset;
    return YS__MISSION_COUNT__set(countObj, base, a2, a3, a4, a5, a6, a7);
}
} // n001d4fa8

// 001d4fd0 (from src/anon/tiny_wrappers_more.cpp)
namespace n001d4fd0 {
u32 YS__MISSION_COUNT__set(u32, u32, u32, u32) asm("YS__MISSION_COUNT__set");
u32 func_001d4fd0(u32 countObj, u32 a1, u32 a2, u32 a3) asm("func_001d4fd0");
u32 func_001d4fd0(u32 countObj, u32 a1, u32 a2, u32 a3) {
    return YS__MISSION_COUNT__set(countObj, (u32)((U1d4f40CountObj*)countObj)->count + (u32)((U1d4f40CountObj*)countObj)->count_bias, a2, a3);
}
} // n001d4fd0

// 001d4ff0 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d4ff0 {
u32 YS__LEVELUP__AddExp(...) asm("YS__LEVELUP__AddExp");
// Turns a count into steps (count / step, rounded up, capped at max_steps) and adds them with
// YS__LEVELUP__AddExp.
u32 func_001d4ff0(u8* a0) asm("func_001d4ff0");
u32 func_001d4ff0(u8* a0) {
    U1d4f40CountObj* o = (U1d4f40CountObj*)a0;
    s32 d = o->step;
    s32 n = o->count;
    s32 q = (n + d - 1) / d;
    u32 v = o->max_steps;
    if ((s32)v >= q) {
        v = (u32)q;
    }
    return YS__LEVELUP__AddExp(v);
}
} // n001d4ff0

// 001d5030 (from src/anon/batch_w19.cpp)
namespace n001d5030 {
void* bar_find_nth(u32, s32, s32) asm("bar_find_nth");
extern u32 sys_vbrt asm("sys_vbrt");
extern u32 sys_vbrt_table asm("sys_vbrt_table");
void sys_table_set_vbrt(u32 a) asm("sys_table_set_vbrt");
void sys_table_set_vbrt(u32 a) {
    sys_vbrt = a;
    sys_vbrt_table = ((BarEntry*)bar_find_nth(a, 2, 0))->data;
}
} // n001d5030

// 001d5068 (from src/anon/batch_w59.cpp)
namespace n001d5068 {
extern u8* sys_vbrt_table asm("sys_vbrt_table");
extern u8 D_00321790[] asm("D_00321790");
extern u32 sys_vbrt asm("sys_vbrt");
u8* bsearch(u32, u8*, u32, u32, void*) asm("bsearch");
u8* bar_find_nth(u32, u32, u8) asm("bar_find_nth");
void YI__VIBRATION__Create(u32) asm("YI__VIBRATION__Create");
// Starts the pad vibration with the given key.
void vibration_create_by_key(u32 key) asm("vibration_create_by_key");
void vibration_create_by_key(u32 key) {
    U1d4f40Table* t = (U1d4f40Table*)sys_vbrt_table;
    u8* r = bsearch(key, t->entries, t->count, 2, D_00321790);
    YI__VIBRATION__Create(((BarEntry*)bar_find_nth(sys_vbrt, 47, r[1]))->data);
}
} // n001d5068

// 001d50b8 (from src/anon/batch_w91.cpp)
namespace n001d50b8 {
struct B36 { u32 w[9]; };
u32 YS__MISSION__GetCurrentId(void) asm("YS__MISSION__GetCurrentId");
u32* func_001ba158(void) asm("func_001ba158");
void YS__SIGNAL_HOOK__GetJumper(B36*, s32) asm("YS__SIGNAL_HOOK__GetJumper");
// Checks whether a map jump can skip ahead during a ship mission: returns 1 and the jump
// target when the destination matches the current world.
u32 YS__CA_SHIP__IsSkipArea(u8* p, B36* out) asm("YS__CA_SHIP__IsSkipArea");
u32 YS__CA_SHIP__IsSkipArea(u8* p, B36* out) {
    if (p[0] != 16) return 0;
    if (YS__MISSION__GetCurrentId() != 225) return 0;
    u32* wp = func_001ba158();
    u32 id = p[1];
    u32 w = *wp;
    if (w == id || ((w == 18 || w == 21) && (id == 18 || id == 21))) {
        B36 buf;
        YS__SIGNAL_HOOK__GetJumper(&buf, 7);
        *out = buf;
        return 1;
    }
    return 0;
}
} // n001d50b8

// 001d5198 (from src/anon/batch_w56.cpp)
namespace n001d5198 {
struct T1d5 { u8 key; u8 val; u16 arg; };
extern T1d5 ys_ca_ship_arrive_table[] asm("ys_ca_ship_arrive_table");
u32* func_001ba158(u8*) asm("func_001ba158");
void func_00181178(u16) asm("func_00181178");
// Carpet/ship arrival: on entering an area, stores the matching value and runs its flag.
void YS__CA_SHIP__ArriveArea(u8* p) asm("YS__CA_SHIP__ArriveArea");
void YS__CA_SHIP__ArriveArea(u8* p)
{
    if (p[0] != 16) return;
    u32* r = func_001ba158(p);
    for (u32 i = 0; i < 4; i++) {
        if (ys_ca_ship_arrive_table[i].key == p[1]) { *r = ys_ca_ship_arrive_table[i].val; func_00181178(ys_ca_ship_arrive_table[i].arg); return; }
    }
}
} // n001d5198

// 001d5218 (from src/anon/batch_w61.cpp)
namespace n001d5218 {
u32* func_001ba158(void) asm("func_001ba158");
void worldpoint_set_flag(u32) asm("worldpoint_set_flag");
struct Pair { s32 id; u32 val; };
extern Pair ys_ca_ship_progress_table[4] asm("ys_ca_ship_progress_table");
// Gummi ship progress callback: stores the value for the story flag and sets world point
// 13 for one flag.
void YS__CA_SHIP__ProgressCallback(s32 id) asm("YS__CA_SHIP__ProgressCallback");
void YS__CA_SHIP__ProgressCallback(s32 id) {
    for (u32 i = 0; i < 4; i++) {
        if (ys_ca_ship_progress_table[i].id == id) {
            *func_001ba158() = ys_ca_ship_progress_table[i].val;
            break;
        }
    }
    if (id == 16414) worldpoint_set_flag(13);
}
} // n001d5218

// 001d52a0 (from src/anon/tiny_jal_wrappers.cpp)
namespace n001d52a0 {
u32 YS__CA_SHIP__lookup_area(u32, u32, u32, u32) asm("YS__CA_SHIP__lookup_area");
// Returns whether the ship (Gummi) has an area for the world.
u32 YS__CA_SHIP__has_area(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__CA_SHIP__has_area");
u32 YS__CA_SHIP__has_area(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = YS__CA_SHIP__lookup_area(r4, r5, r6, r7);
    r2 = ((u32)0u < (u32)r2);
    return r2;
}
} // n001d52a0

// 001d52c0 (from src/anon/batch_wcx.cpp)
namespace n001d52c0 {
struct E8 { u16 id; u8 v[3]; u8 pad; u16 res; };
extern E8 ys_ca_ship_area_table[4] asm("ys_ca_ship_area_table");
s32 func_00181500(u16) asm("func_00181500");
// Looks up a result value for area 16 (probably the Gummi ship area) from a table keyed
// by story flag and value `b`; returns 0 if none.
u32 YS__CA_SHIP__lookup_area(u32, u32, u32, u32) asm("_Z24YS__CA_SHIP__lookup_areajjjj");
u32 YS__CA_SHIP__lookup_area(u32 a, u32 b, u32, u32)
{
    if (a != 16) return 0;
    for (u32 i = 0; i < 4; i++) {
        if (func_00181500(ys_ca_ship_area_table[i].id))
            for (s32 j = 0; j < 3; j++)
                if (ys_ca_ship_area_table[i].v[j] == b) return ys_ca_ship_area_table[i].res;
    }
    return 0;
}
} // n001d52c0

// 001d5370 (from src/anon/batch_w43.cpp)
namespace n001d5370 {
void* bar_find_nth(u32, s32, s32) asm("bar_find_nth");
// Gets the data of two neighbouring archive entries (an image and the next one) into an
// output pair.
void YS__IMAGE_DATA__set_by_bar(u32* out, u32 a, s32 b) asm("YS__IMAGE_DATA__set_by_bar");
void YS__IMAGE_DATA__set_by_bar(u32* out, u32 a, s32 b) {
    u8* v = (u8*)bar_find_nth(a, -1, b);
    u8* w = (u8*)bar_find_nth(a, -1, b + 1);
    u32 x = ((BarEntry*)v)->data;
    u32 y = ((BarEntry*)w)->data;
    out[0] = x;
    out[1] = y;
}
} // n001d5370

// 001d53e8 (from src/anon/batch_w38.cpp)
namespace n001d53e8 {
u32 YS__DATABUFF__ReadBar(const char*) asm("YS__DATABUFF__ReadBar");
extern const char ys_mission_table_slct_tag[] asm("ys_mission_table_slct_tag");
extern u32 ys_mission_table_file_name asm("ys_mission_table_file_name");
u8* bar_find_named(u32, s32, u32, s32) asm("bar_find_named");
void sys_table_set_slct(u32) asm("sys_table_set_slct");
// Loads the mission table file and selects the table for the current world.
void YS__MISSION_TABLE__Init(void) asm("YS__MISSION_TABLE__Init");
void YS__MISSION_TABLE__Init(void) {
    u32 v = YS__DATABUFF__ReadBar((const char*)ys_mission_table_file_name);
    const char* s = ys_mission_table_slct_tag;
    sys_table_set_slct(((BarEntry*)bar_find_named(v, -1, s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24), 0))->data);
}
} // n001d53e8

// 001d5450 (never written before)
namespace n001d5450 {
void func_001d5450(void* self) asm("func_001d5450");
void func_001d5450(void* self) {}
} // n001d5450

// 001d5458 (from src/anon/misc_1.cpp)
namespace n001d5458 {
void mission_map_prepare_nop(void* self) asm("mission_map_prepare_nop");
void mission_map_prepare_nop(void* self) {}
} // n001d5458

// 001d5460 (from src/anon/tiny_leaf.cpp)
namespace n001d5460 {
// Returns whether the object kind byte is 30.
u32 is_byte8_eq30(u32 a0, u32 a1, u32 a2, u32 a3) asm("is_byte8_eq30");
u32 is_byte8_eq30(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = (u32)((U1d4f40Kind*)r4)->kind;
    r2 = (u32)(r2 ^ 0x001eu);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
} // n001d5460

// 001d5470 (from src/anon/batch_wcx2.cpp)
namespace n001d5470 {
u8* func_00168b38_5470(u32, s32, u32) asm("bar_find_nth");
void YS__IMAGE_DATA__set_by_bar(u32*, u32, s32) asm("YS__IMAGE_DATA__set_by_bar");
union UA_001d5470 { u32 i; u16 h; u8 b; };
// Mission camera: sets the camera data entry and its mode from the mission data; if the data has
// an image entry, also switches mode 12 to 13 and sets the image.
void YS__MISSION_CAMERA__set(u32* s, u32 a1, u8* a2) asm("YS__MISSION_CAMERA__set");
void YS__MISSION_CAMERA__set(u32* s, u32 a1, u8* a2) {
    s[1] = ((BarEntry*)func_00168b38_5470(a1, -1, ((UA_001d5470*)(a2 + 4))->b))->data;
    s[2] = ((UA_001d5470*)(a2 + 6))->h;
    if (!((UA_001d5470*)(a2 + 5))->b) return;
    if (s[0] == 12) s[0] = 13;
    YS__IMAGE_DATA__set_by_bar(s + 3, a1, ((UA_001d5470*)(a2 + 5))->b - 1);
}
} // n001d5470

// 001d5518 (from src/anon/batch_w93.cpp)
namespace n001d5518 {
struct W93Spec { u32 f0; u32 f4; u32 kind; u32 f12; u32 f16; u32 f20; u32 f24; };
struct W93Ef { u32 flags; u8 pad[4]; u32 f8; u8 p2[64 - 12]; u8 f64[148 - 64]; u32 f148; u32 f152; u32 f156; u32 f160; };
void* func_001050d8(u32) asm("func_001050d8");
void YS__EVENT__EVENT(W93Ef*, u32, u32) asm("YS__EVENT__EVENT");
u32 YS__OBJ__SearchByEntry(u32) asm("YS__OBJ__SearchByEntry");
void YS__EVENT__set_camera_target(W93Ef*, u32) asm("YS__EVENT__set_camera_target");
void YS__EVENT__start(W93Ef*) asm("YS__EVENT__start");
void store_pair(void*, s32, s32) asm("store_pair");
u32 YS__ENEMY__GetLastAttacker(void) asm("YS__ENEMY__GetLastAttacker");
extern u32 D_00350438 asm("D_00350438");
// Starts a mission camera event: builds an event aimed at the last attacker or a named
// object and starts it.
void YS__MISSION_CAMERA__start(W93Spec* s, u32 a, u8 flag) asm("YS__MISSION_CAMERA__start");
void YS__MISSION_CAMERA__start(W93Spec* s, u32 a, u8 flag)
{
    if (s->f4 == 0) return;
    W93Ef* o = (W93Ef*)func_001050d8(176);
    YS__EVENT__EVENT(o, s->f0, s->f4);
    o->f8 = a;
    if (flag) o->flags |= 8;
    o->f148 = s->f12;
    o->f152 = s->f16;
    if (s->f24) {
        o->f156 = 2;
        o->f160 = s->f24;
    } else if (s->f20) {
        o->f156 = s->f20;
    }
    switch (s->kind) {
    case 0: break;
    case 902: YS__EVENT__set_camera_target(o, YS__ENEMY__GetLastAttacker()); break;
    case 1679: store_pair(o->f64, 4, 0); break;
    case 1726: YS__EVENT__set_camera_target(o, D_00350438); break;
    default: YS__EVENT__set_camera_target(o, YS__OBJ__SearchByEntry(s->kind)); break;
    }
    YS__EVENT__start(o);
}
} // n001d5518

// 001d5668 (from src/anon/auto200_999.cpp)
namespace n001d5668 {
extern u8 ys_mission_flag_bits asm("ys_mission_flag_bits");
// Tests one mission flag bit.
u32 mission_flag_test(u32 a0) asm("mission_flag_test");
u32 mission_flag_test(u32 a0) {
    u32 idx = a0 >> 5;
    u32 *p = (u32 *)((u8 *)&ys_mission_flag_bits + (idx << 2));
    u32 bit = a0 & 31;
    u32 val = *p;
    u32 mask = 1u << bit;
    return (val & mask) != 0;
}
} // n001d5668

// 001d5698 (from src/anon/auto200_999.cpp)
namespace n001d5698 {
extern u8 ys_mission_flag_bits asm("ys_mission_flag_bits");
// Sets mission flag bit `a0`.
void mission_flag_set(u32 a0) asm("mission_flag_set");
void mission_flag_set(u32 a0) {
    u32 idx = a0 >> 5;
    u32 *p = (u32 *)((u8 *)&ys_mission_flag_bits + (idx << 2));
    u32 bit = a0 & 31;
    u32 val = *p;
    u32 mask = 1u << bit;
    val |= mask;
    *p = val;
}
} // n001d5698

// 001d56c8 (from src/anon/tiny.cpp)
namespace n001d56c8 {
extern u32 D_0032f8e4 asm("D_0032f8e4");
u32 func_001d56c8(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d56c8");
u32 func_001d56c8(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&D_0032f8e4 + ((u32)a0 << 3);
}
} // n001d56c8

// 001d56e0 (never written before)
namespace n001d56e0 {
void func_001d56e0(u32* p) asm("func_001d56e0");
void func_001d56e0(u32* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
}
} // n001d56e0

// 001d56f0 (from src/anon/tiny_more2.cpp)
namespace n001d56f0 {
void YS__SINGLETON_SE__SINGLETON_SE(u32 a0,u32 a1,u32 a2,u32 a3) asm("YS__SINGLETON_SE__SINGLETON_SE");
void YS__SINGLETON_SE__SINGLETON_SE(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; U1d4f40SingletonSe* p = (U1d4f40SingletonSe*)a0; p->handle = 0; p->cur_se = 0; p->req_se = 0; }
} // n001d56f0

// 001d5700 (from src/anon/tiny.cpp)
namespace n001d5700 {
void YS__SINGLETON_SE__stop(void*) asm("YS__SINGLETON_SE__stop");
void singleton_se_stop_bd(BD_VALUE* bd) asm("singleton_se_stop_bd");
void singleton_se_stop_bd(BD_VALUE* bd) { YS__SINGLETON_SE__stop(bd); }
} // n001d5700

// 001d5718 (from src/anon/tiny.cpp)
namespace n001d5718 {
void YS__SINGLETON_SE__stop(void*) asm("YS__SINGLETON_SE__stop");
void YS__SINGLETON_SE__dtor(BD_VALUE* bd) asm("YS__SINGLETON_SE__dtor");
void YS__SINGLETON_SE__dtor(BD_VALUE* bd) { YS__SINGLETON_SE__stop(bd); }
} // n001d5718

// 001d5730 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d5730 {
u32 SOUND__destroySe(...) asm("SOUND__destroySe");
// Stops a single looping sound with a short fade and clears its handle.
void YS__SINGLETON_SE__stop(u32* bd) asm("YS__SINGLETON_SE__stop");
void YS__SINGLETON_SE__stop(u32* bd) {
    if (bd[0] != 0u) {
        SOUND__destroySe(bd[0], 10);
        bd[0] = 0u;
        bd[1] = 0u;
        bd[2] = 0u;
    }
}
} // n001d5730

// 001d5770 (from src/anon/auto80_199_queue.cpp)
namespace n001d5770 {
// Single sound effect per frame: when a sound is requested, starts it at position `a1`
// (replacing a different one) and moves it there; with no request it stops the sound.
void YS__SINGLETON_SE__exec(u32* a0, u32 a1) asm("YS__SINGLETON_SE__exec");
void YS__SINGLETON_SE__exec(u32* a0, u32 a1) {
    U1d4f40SingletonSe* s16 = (U1d4f40SingletonSe*)a0;
    u32 s17 = a1;
    u32 req_se = s16->req_se;

    if (req_se != 0) {
        if (s16->cur_se != req_se) {
            YS__SINGLETON_SE__stop();
            u32 handle = sound_create_se_at_pos(s16->req_se, s17);
            s16->handle = handle;
            s16->cur_se = s16->req_se;
        }

        if (s16->handle != 0) {
            SOUND__setPosSe(s16->handle, s17);
        }
        s16->req_se = 0;
        return;
    }

    YS__SINGLETON_SE__stop();
}
} // n001d5770

// 001d5800 (from src/anon/auto80_199_queue.cpp)
namespace n001d5800 {
// Sets a linked game flag: type 1 sets a story flag, type 2 a world flag, type 3 a menu
// flag, using the id in `a0[1]`.
void YS__LINK_FLAG__FLAG__set(u16* a0) asm("YS__LINK_FLAG__FLAG__set");
void YS__LINK_FLAG__FLAG__set(u16* a0) {
    u32 t6 = a0[0];
    if (t6 == 2) goto L2;
    if ((s32)t6 < 3) {
        if (t6 != 1) goto Lret;
        goto L1;
    }
    if (t6 != 3) goto Lret;
    YS__MENUFLAG__Set(a0[1]);
    return;

L1:
    func_00181178(a0[1]);
    return;

L2:
    YS__WORLDFLAG__Set(a0[1]);
    return;

Lret:
    return;
}
} // n001d5800

// 001d5868 (from src/anon/batch_w44.cpp)
namespace n001d5868 {
u8 func_00181500(u16) asm("func_00181500");
u8 func_001b8958(u16) asm("func_001b8958");
u8 func_001a6d08(u16) asm("func_001a6d08");
// Checks a link condition: types 1, 2 and 3 use three different flag tests; any other type fails.
u8 YS__LINK_FLAG__is_ok(u16* p) asm("YS__LINK_FLAG__is_ok");
u8 YS__LINK_FLAG__is_ok(u16* p) {
    switch (p[0]) {
    case 1: return func_00181500(p[1]);
    case 2: return func_001b8958(p[1]);
    case 3: return func_001a6d08(p[1]);
    }
    return 0;
}
} // n001d5868

// 001d58e0 (from src/anon/tiny.cpp)
namespace n001d58e0 {
void progress_table_set_link(u32 a0, u32 a1, u32 a2, u32 a3) asm("progress_table_set_link");
extern u32 progress_link asm("progress_link");
void progress_table_set_link(u32 a0, u32 a1, u32 a2, u32 a3) {
    progress_link = a0;
}
} // n001d58e0

// 001d58f0 (from src/anon/auto80_199_queue.cpp)
namespace n001d58f0 {
// Returns 1 if at least the needed number of the 13 linked flags in set `a0` are on,
// else 0.
u32 link_flag_set_is_reached(u32 a0) asm("link_flag_set_is_reached");
u32 link_flag_set_is_reached(u32 a0) {
    s32 s17 = 12;
    s32 s18 = 0;
    u32 linkSet = a0;
    u32 s16 = a0 + 4;

    do {
        u32 v0 = YS__LINK_FLAG__is_ok(s16);
        s17 = s17 - 1;
        s16 = s16 + 4;
        s32 t15 = s18 + 1;
        if (v0 != 0) {
            s18 = t15;
        }
    } while ((s32)s17 >= 0);

    s32 need = ((U1d4f40LinkSet*)linkSet)->need;
    u32 v = (s18 < need);
    v = v ^ 1;
    return v;
}
} // n001d58f0

// 001d5960 (from src/anon/batch_w60.cpp)
namespace n001d5960 {
s32 YS__LINK_FLAG__is_ok(void*) asm("YS__LINK_FLAG__is_ok");
s32 link_flag_set_is_reached(void*) asm("link_flag_set_is_reached");
void YS__LINK_FLAG__FLAG__set(void*) asm("YS__LINK_FLAG__FLAG__set");
void YS__LINK_FLAG__exec(void* p) asm("YS__LINK_FLAG__exec");
void YS__LINK_FLAG__exec(void* p) {
    if (!YS__LINK_FLAG__is_ok(p) && link_flag_set_is_reached(p)) YS__LINK_FLAG__FLAG__set(p);
}
} // n001d5960

// 001d59b0 (from src/anon/batch_w38.cpp)
namespace n001d59b0 {
struct Item1d59b0 { u8 d[60]; };
struct Tbl1d59b0 { u32 f0; s32 count; Item1d59b0 items[1]; };
extern Tbl1d59b0* progress_link asm("progress_link");
void YS__LINK_FLAG__exec(void*) asm("YS__LINK_FLAG__exec");
void YS__LINK_FLAG__Check(void) asm("YS__LINK_FLAG__Check");
void YS__LINK_FLAG__Check(void) {
    for (s32 i = 0; i < progress_link->count; i++) YS__LINK_FLAG__exec(&progress_link->items[i]);
}
} // n001d59b0

// 001d5a20 (from src/anon/tiny_wrappers_more.cpp)
namespace n001d5a20 {
u32 YS__EVENT_SKIP__ResetSkipFlag(u32, u32, u32, u32) asm("YS__EVENT_SKIP__ResetSkipFlag");
u32 YS__EVENT_SKIP__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__EVENT_SKIP__FieldInit");
u32 YS__EVENT_SKIP__FieldInit(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__EVENT_SKIP__ResetSkipFlag(a0, a1, a2, a3);
}
} // n001d5a20

// 001d5a38 (from src/anon/tiny.cpp)
namespace n001d5a38 {
extern u32 ys_event_skip_skip_flag asm("ys_event_skip_skip_flag");
void YS__EVENT_SKIP__SetSkipFlag(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__EVENT_SKIP__SetSkipFlag");
void YS__EVENT_SKIP__SetSkipFlag(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    u32 v = (u32)((s32)1);
    *(u8*)&ys_event_skip_skip_flag = (u8)v;
}
} // n001d5a38

// 001d5a48 (from src/anon/tiny.cpp)
namespace n001d5a48 {
void YS__EVENT_SKIP__ResetSkipFlag(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__EVENT_SKIP__ResetSkipFlag");
extern u8 ys_event_skip_skip_flag asm("ys_event_skip_skip_flag");
void YS__EVENT_SKIP__ResetSkipFlag(u32 a0, u32 a1, u32 a2, u32 a3) {
    ys_event_skip_skip_flag = (u8)0;
}
} // n001d5a48

// 001d5a58 (from src/anon/batch_w2369.cpp)
namespace n001d5a58 {
struct Blk36 { u32 w[9]; };
extern u8 ys_event_skip_skip_flag asm("ys_event_skip_skip_flag");
extern u8 D_00350379 asm("D_00350379");
s32 func_001bb4a0(void) asm("func_001bb4a0");
void YS__SIGNAL_HOOK__GetJumper(Blk36*, s32) asm("YS__SIGNAL_HOOK__GetJumper");
// Returns whether the event can be skipped now; if so, gets the jump target to skip to.
s32 YS__EVENT_SKIP__IsSkip(void* self, Blk36* out) asm("YS__EVENT_SKIP__IsSkip");
s32 YS__EVENT_SKIP__IsSkip(void* self, Blk36* out) {
    if (ys_event_skip_skip_flag == 0 || D_00350379 == 0 || func_001bb4a0() != 0) return 0;
    Blk36 t;
    YS__SIGNAL_HOOK__GetJumper(&t, 0);
    *out = t;
    return 1;
}
} // n001d5a58

// 001d5af8 (from src/anon/auto80_199_queue.cpp)
namespace n001d5af8 {
// Updates a mission score record with a new `value` at `rank`: ignores lower ranks and
// keeps the better value for the same rank. Returns nonzero if the record changed.
u32 YS__SCORE__update(u8* score, s32 rank, u32 value) asm("YS__SCORE__update");
u32 YS__SCORE__update(u8* score, s32 rank, u32 value) {
    u32 result = 0;
    s32 curRank = ((U1d4f40Score*)score)->rank;
    u32 t7;
    if (rank < curRank) {
        return result;
    }

    if (rank == 4 || rank == 6) {
        if (rank != curRank) {
            ((U1d4f40Score*)score)->value = value;
            goto L_set;
        }
        t7 = ((U1d4f40Score*)score)->value;
        result = 0;
        t7 = (value < t7);
        if (t7 == 0) {
            return 0;
        }
        ((U1d4f40Score*)score)->value = value;
        goto L_set;
    }

    if (rank != curRank) {
        ((U1d4f40Score*)score)->value = value;
        goto L_set;
    }

    t7 = ((U1d4f40Score*)score)->value;
    result = 0;
    t7 = (t7 < value);
    if (t7 == 0) {
        return 0;
    }
    ((U1d4f40Score*)score)->value = value;

L_set:
    result = 1;
    ((U1d4f40Score*)score)->rank = rank;
    return result;
}
} // n001d5af8

// 001d5b68 (from src/anon/tiny.cpp)
namespace n001d5b68 {
void sys_table_set_fmlv(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_fmlv");
extern u32 sys_fmlv asm("sys_fmlv");
void sys_table_set_fmlv(u32 a0, u32 a1, u32 a2, u32 a3) {
    sys_fmlv = a0;
}
} // n001d5b68

// 001d5b78 (from src/anon/batch_w15.cpp)
namespace n001d5b78 {
u8 bsearch(u32, void*, u32, u32, void*) asm("bsearch");
extern u8* sys_fmlv asm("sys_fmlv");
extern u8 D_003217a0 asm("D_003217a0");
u8 YS__FORM_LEVEL__find_entry(u32 a, u32 b) asm("YS__FORM_LEVEL__find_entry");
u8 YS__FORM_LEVEL__find_entry(u32 a, u32 b) {
    U1d4f40Table* t = (U1d4f40Table*)sys_fmlv;
    return bsearch((a << 4) | b, t->entries, t->count, 8, &D_003217a0);
}
} // n001d5b78

// 001d5bb8 (from src/anon/auto80_199_queue.cpp)
namespace n001d5bb8 {
// Returns 2 plus the number of Drive forms (ids 1 to 5) that have a level above 0.
u32 YS__FORM_LEVEL__count_forms_plus2() asm("YS__FORM_LEVEL__count_forms_plus2");
u32 YS__FORM_LEVEL__count_forms_plus2() {
    u32 s16 = 1;
    u32 result = 2;

    do {
        u32 v0 = func_001a36e0(s16);
        s16 = s16 + 1;
        s32 v1 = func_001a3570(v0);
        v0 = (0 < v1);
        result = result + v0;
    } while ((s32)s16 < 6);

    return result;
}
} // n001d5bb8

// 001d5c10 (from src/anon/auto80_199_queue.cpp)
namespace n001d5c10 {
u32 YS__FORM_LEVEL__count_forms_plus2() asm("YS__FORM_LEVEL__count_forms_plus2");
// Returns the Drive Form level entry for a form, or 0 when the form index is out of
// range.
u32 form_level_get_entry(u32 a0, u8* a1) asm("form_level_get_entry");
u32 form_level_get_entry(u32 a0, u8* a1) {
    u32 t14 = YS__FORM_LEVEL__count_forms_plus2();
    u32 t15 = a1[2];
    if ((s32)t15 < (s32)t14) {
        return YS__FORM_LEVEL__find_entry(a0, t15);
    }
    return 0;
}
} // n001d5c10

// 001d5c70 (from src/anon/auto80_199_queue.cpp)
namespace n001d5c70 {
// Returns the total EXP of a Drive form: its current EXP plus the EXP needed for every
// level below its current level.
u32 YS__FORM_LEVEL__get_total_exp(u32 a0, u8* formEntryArg) asm("YS__FORM_LEVEL__get_total_exp");
u32 YS__FORM_LEVEL__get_total_exp(u32 a0, u8* formEntryArg) {
    U1d4f40FormEntry* formEntry = (U1d4f40FormEntry*)formEntryArg;
    u32 levelEntry = YS__FORM_LEVEL__find_entry(a0, 1);
    u32 level = formEntry->field_2;
    u32 remaining = 1;
    u32 exp = formEntry->exp;

    if ((s32)remaining < (s32)level) {
        remaining = level - 1;
        do {
            u32 levelExp = ((U1d4f40FormEntry*)levelEntry)->exp;
            remaining = remaining - 1;
            exp = exp + levelExp;
            if (remaining != 0) {
                levelEntry = levelEntry + 8;
            }
        } while (remaining != 0);
    }

    return exp;
}
} // n001d5c70

// 001d5cd0 (from src/anon/batch_wcx2.cpp)
namespace n001d5cd0 {
s32 YS__SUMMON_LEVEL__GetMax() asm("YS__SUMMON_LEVEL__GetMax");
s32 YS__FORM_LEVEL__find_entry(u32, u32) asm("YS__FORM_LEVEL__find_entry");
struct G_001d5cd0 { u8 pad[4150]; u8 c; };
extern G_001d5cd0 saveram_battle asm("saveram_battle");
// Returns the summon level up table entry for the next summon level, or 0 at max.
s32 YS__FORM_LEVEL__GetSummonTable() asm("YS__FORM_LEVEL__GetSummonTable");
s32 YS__FORM_LEVEL__GetSummonTable() {
    G_001d5cd0* g = &saveram_battle;
    s32 n = YS__SUMMON_LEVEL__GetMax();
    if (g->c < n) return YS__FORM_LEVEL__find_entry(0, g->c);
    return 0;
}
} // n001d5cd0

// 001d5d20 (from src/anon/batch_w48.cpp)
namespace n001d5d20 {
struct G32bb30 { u8 pad[13606]; u8 n; u8 pad2[14052 - 13607]; s32 total; u8 pad3[8]; u8 pad4[8]; u16 cur[4]; };
extern G32bb30 save_data asm("save_data");
u8* YS__FORM_LEVEL__find_entry(s32, s32) asm("YS__FORM_LEVEL__find_entry");
// Returns the total summon experience: the stored total plus the experience needed for
// each level below the current summon level.
s32 YS__FORM_LEVEL__GetSummonExp(void) asm("YS__FORM_LEVEL__GetSummonExp");
s32 YS__FORM_LEVEL__GetSummonExp(void) {
    u8* e = YS__FORM_LEVEL__find_entry(0, 1);
    s32 v = save_data.total;
    s32 n = save_data.n;
    s32 i = 1;
    if (i < n) {
        i = n - 1;
        do {
            v += ((U1d4f40FormEntry*)e)->exp;
            i--;

            e += 8;
        } while (i != 0);
    }
    return v;
}
} // n001d5d20

// 001d5d80 (from src/anon/batch_w8009_nsa.cpp)
namespace n001d5d80 {
struct Buf1d5d80 { u8 d[80]; };
struct Ent1d5d80 { u8 pad0; u8 n; u16 snd; };
struct Cnt1d5d80 { u8 pad[2]; u8 cnt; u8 pad2[5]; u8 tbl[1]; };
struct Sub1d5d80 { u8 pad[580]; u8* tbl; Cnt1d5d80* c; };
struct Obj1d5d80 { u8 pad[1164]; Sub1d5d80* sub; };
struct NoTail1d5d80 { ~NoTail1d5d80() {} };
Ent1d5d80* YS__FORM_LEVEL__find_entry(void*, u8) asm("YS__FORM_LEVEL__find_entry");
void func_001b74b8(Buf1d5d80*) asm("func_001b74b8");
void func_001b74c8(Buf1d5d80*, s32) asm("func_001b74c8");
s32 halfword_table_lookup(void*, s32, void*, s32) asm("halfword_table_lookup");
void func_001b7538(Buf1d5d80*, s32) asm("func_001b7538");
void YS__ITEM__Get(s32, s32, s32) asm("YS__ITEM__Get");
void func_001b76c8(Buf1d5d80*, void*, s32) asm("func_001b76c8");
void func_001a1460(Sub1d5d80*) asm("func_001a1460");
void func_001d7778(void) asm("func_001d7778");
// Levels up a Drive form: increments its level, finds the level table entry, records the
// new stats and any bonus ability (which is given to the player) in two result lists,
// then refreshes the status and the menu.
void YS__FORM_LEVEL__LevelUp(Obj1d5d80* o, void* a) asm("YS__FORM_LEVEL__LevelUp");
void YS__FORM_LEVEL__LevelUp(Obj1d5d80* o, void* a) {
    NoTail1d5d80 nt; s32 r;
    Buf1d5d80 b0, b1;
    Sub1d5d80* s = o->sub;
    Cnt1d5d80* c = s->c;
    u8* t = s->tbl;
    Ent1d5d80* e = YS__FORM_LEVEL__find_entry(a, ++c->cnt);
    func_001b74b8(&b0);
    func_001b74b8(&b1);
    func_001b74c8(&b0, 0xc3f2);
    if (((u8*)e)[-7] < e->n) {
        r = halfword_table_lookup(c->tbl, 24, a, e->n); func_001b7538(&b0, r);
        r = halfword_table_lookup(t + 84, 80, a, e->n - 1); func_001b7538(&b1, r);
    }
    if (e->snd) {
        YS__ITEM__Get(e->snd, 1, 0);
        func_001b7538(&b1, e->snd);
    }
    func_001b76c8(&b0, a, c->cnt);
    func_001b76c8(&b1, 0, c->cnt);
    func_001a1460(o->sub);
    func_001d7778();
}
} // n001d5d80

// 001d5ec0 (from src/anon/batch_w39.cpp)
namespace n001d5ec0 {
struct Row1d5 { u16 v[5]; };
extern Row1d5 D_0036e5a0[] asm("D_0036e5a0");
// Replaces a halfword id in a list using the form ability upgrade table (keeps the top
// bit); returns the new id.
u16 halfword_table_lookup(u16* p, int n, int a, int b) asm("halfword_table_lookup");
u16 halfword_table_lookup(u16* p, int n, int a, int b) {
    Row1d5* r = &D_0036e5a0[a - 1];
    u16* e = &r->v[b];
    u16 from = e[-1];
    u16 to = e[0];
    for (int i = 0; i < n; i++, p++) {
        if ((*p & 0x7fff) == from) {
            *p = (*p & 0x8000) | (to & 0x7fff);
            return to;
        }
    }
    return to;
}
} // n001d5ec0

// 001d5f30 (from src/anon/batch_w90.cpp)
namespace n001d5f30 {
s32 YS__MISSION__IsNoExp(void*) asm("YS__MISSION__IsNoExp");
struct Level { u32 a; s32 v; };
extern u8 saveram_battle[] asm("saveram_battle");
Level* YS__SAVERAM_BATTLE__get_formram(void*, u32) asm("YS__SAVERAM_BATTLE__get_formram");
Level* form_level_get_entry(u32, Level*) asm("form_level_get_entry");
void YS__FORM_LEVEL__LevelUp(void*, u32) asm("YS__FORM_LEVEL__LevelUp");
void YS__LEVELUP__ShowEffectDrive(void*) asm("YS__LEVELUP__ShowEffectDrive");
// Adds `add` EXP to the current Drive form and levels it up as many times as needed (EXP
// reset at max level); shows the Drive level up effect if it rose.
void YS__FORM_LEVEL__AddExp(u8* self, s32 add) asm("YS__FORM_LEVEL__AddExp");
void YS__FORM_LEVEL__AddExp(u8* self, s32 add)
{
    if (YS__MISSION__IsNoExp(self)) return;
    u32 k = ((U1b87a0Obj*)self)->form_id;
    s32 up = 0;
    Level* e = YS__SAVERAM_BATTLE__get_formram(saveram_battle, k);
    e->v += add;
    for (;;) {
        Level* nx = form_level_get_entry(k, e);
        if (!nx) { e->v = 0; break; }
        if (e->v < nx->v) break;
        YS__FORM_LEVEL__LevelUp(self, k);
        up = 1;
        e->v -= nx->v;
    }
    if (up) YS__LEVELUP__ShowEffectDrive(self);
}
} // n001d5f30

// 001d6020 (from src/anon/auto80_199_queue.cpp)
namespace n001d6020 {
// Brave (Valor) form EXP hook: when the linked object is the player in form 1, adds 1
// form EXP.
void YS__FORM_LEVEL__CheckBrave(u32 a0, u32 a1) asm("YS__FORM_LEVEL__CheckBrave");
void YS__FORM_LEVEL__CheckBrave(u32 a0, u32 a1) {
    U1d4f40BraveArg* braveArg = (U1d4f40BraveArg*)a1;
    U1d4f40Link* t7 = braveArg->link;
    if (YS__OBJ__is_exist(t7->obj) == 0) {
        return;
    }

    U1d4f40Link* link = braveArg->link;
    u32 p = link->obj;
    u32 t = ((U1b87a0Obj*)p)->flags_588 & 0x80;
    if (t == 0) {
        return;
    }
    if (((U1b87a0Obj*)p)->form_id != 1) {
        return;
    }
    YS__FORM_LEVEL__AddExp(p, 1);
}
} // n001d6020

// 001d6088 (from src/anon/batch_w62.cpp)
namespace n001d6088 {
s32 func_0019c898(u32) asm("func_0019c898");
void YS__FORM_LEVEL__AddExp(u8*, u32) asm("YS__FORM_LEVEL__AddExp");
// Gives Wisdom Form EXP for defeated Heartless and Final Form EXP for defeated Nobodies.
void YS__FORM_LEVEL__CheckWisdomAndFinal(u32 id, u8* o) asm("YS__FORM_LEVEL__CheckWisdomAndFinal");
void YS__FORM_LEVEL__CheckWisdomAndFinal(u32 id, u8* o) {
    switch (((U1b87a0Obj*)o)->form_id) {
    case 2:
        if (id - 1000 >= 1012) return;
        if (func_0019c898(id)) return;
        break;
    case 5:
        if (id - 3000 >= 1015) return;
        break;
    default:
        return;
    }
    YS__FORM_LEVEL__AddExp(o, 1);
}
} // n001d6088

// 001d6110 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6110 {
void YS__FORM_LEVEL__AddExp(...) asm("YS__FORM_LEVEL__AddExp");
// Adds form EXP only when the form is form 4.
void func_001d6110(u32 a0, u8* obj) asm("func_001d6110");
void func_001d6110(u32 a0, u8* obj) {
    if (((U1b87a0Obj*)obj)->form_id != 4) {
        return;
    }
    YS__FORM_LEVEL__AddExp((u32)obj, a0);
}
} // n001d6110

// 001d6148 (from src/anon/batch_w40.cpp)
namespace n001d6148 {
void YS__FORM_LEVEL__AddExp(u8*, u32) asm("YS__FORM_LEVEL__AddExp");
// Gives Drive Form experience for certain actions while in form 3.
void YS__FORM_LEVEL__CheckLimit(u8* p, s32 id) asm("YS__FORM_LEVEL__CheckLimit");
void YS__FORM_LEVEL__CheckLimit(u8* p, s32 id) {
    if (((U1b87a0Obj*)p)->form_id == 3) {
        switch (id) {
        case 686: case 700: case 703: case 706:
            YS__FORM_LEVEL__AddExp(p, 1);
        }
    }
}
} // n001d6148

// 001d61b8 (from src/anon/batch_w79.cpp)
namespace n001d61b8 {
u8* YS__SAVERAM_BATTLE__get_formram(void*, s32) asm("YS__SAVERAM_BATTLE__get_formram");
s32 YS__ANTI_FORM__IsAnti(void*, void*) asm("YS__ANTI_FORM__IsAnti");
s32 func_001917c0(void) asm("func_001917c0");
s32 YS__ANTI_FORM__IsFinal(void*) asm("YS__ANTI_FORM__IsFinal");
void YS__ITEM__GetBackyard(s32, s32) asm("YS__ITEM__GetBackyard");
extern u8* ys_pref_player asm("ys_pref_player");
extern u8 saveram_battle[] asm("saveram_battle");
static inline void sub_clamp(u8* e, s32 d) {
    s32 x = ((U1d4f40FormEntry*)e)->exp - d;
    if (x < 0) x = 0;
    ((U1d4f40FormEntry*)e)->exp = x;
}
// Applies Anti Form when Sora drives: forced Final Form (5) uses up Anti points;
// otherwise if the Anti check fires and the area allows it, he either becomes Final Form
// (an item is given) or Anti Form (6). Returns the form to use.
s32 YS__ANTI_FORM__CheckForm(void* a, s32 b) asm("YS__ANTI_FORM__CheckForm");
s32 YS__ANTI_FORM__CheckForm(void* a, s32 b) {
    u8* e = YS__SAVERAM_BATTLE__get_formram(saveram_battle, 6);
    if (b == 5) {
        sub_clamp(e, ((U1d4f40Params*)ys_pref_player)->anti_drop_final);
        return 5;
    }
    if (!YS__ANTI_FORM__IsAnti(a, e)) return b;
    if (!func_001917c0()) return b;
    if (YS__ANTI_FORM__IsFinal(a)) {
        YS__ITEM__GetBackyard(29, 1);
        sub_clamp(e, ((U1d4f40Params*)ys_pref_player)->anti_drop_final);
        return 5;
    }
    sub_clamp(e, ((U1d4f40Params*)ys_pref_player)->anti_drop_anti);
    return 6;
}
} // n001d61b8

// 001d62b0 (from src/anon/batch_w91.cpp)
namespace n001d62b0 {
u32 YS__SACRIFICE__GetFormStatus(s32) asm("YS__SACRIFICE__GetFormStatus");
struct R8 { u8 a; u8 b; u8 pad[2]; s32 v; };
R8* YS__FORM_LEVEL__find_entry(s32, s32) asm("YS__FORM_LEVEL__find_entry");
u8* func_00177860(u8*) asm("func_00177860");
s32 mission_get_info_field_e(void) asm("mission_get_info_field_e");
u64 __udivdi3(u64, u64) asm("__udivdi3");
extern u32 rand_state asm("rand_state");
// Rolls whether Sora turns into Anti Form when he drives, using the chance table for his
// Anti counter (always 100% in some cases); bumps the counter.
u32 YS__ANTI_FORM__IsAnti(u8* who, u8* st) asm("YS__ANTI_FORM__IsAnti");
u32 YS__ANTI_FORM__IsAnti(u8* who, u8* st) {
    s32 r = 0;
    if (YS__SACRIFICE__GetFormStatus(6)) return r;
    R8* e = YS__FORM_LEVEL__find_entry(6, 1);
    s32 lv = ((U1d4f40FormEntry*)st)->exp;
    while (lv < e->v) e++;
    s32 chance = 100;
    if (!(((U1d4f40Status*)func_00177860(who))->flags_14 & 0x8000)) chance = e->b * mission_get_info_field_e();
    rand_state = rand_state * 0x10dcd;
    s32 v = __udivdi3(rand_state, 42949673);
    ((U1d4f40FormEntry*)st)->exp += 1;
    r = v < chance;
    return r;
}
} // n001d62b0

