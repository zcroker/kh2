/*
 * System overview: the command indication (YS::INDICATION), the summon table and summon levels, and
 *   mission options (YS::MISSION).
 * What it does in the game: shows and hides an on-screen command prompt with its lock-on and gauge;
 *   tracks which summons can be used and raises the summon level with EXP (with the level-up reward
 *   and message); and starts or ends the special mode tied to a mission, such as the Hundred Acre
 *   Wood minigames or the weapon-swap missions.
 * Main functions: YS::INDICATION::init_area, start, exec, hide, end; YS::SUMMON_TABLE::has_any;
 *   YS::SUMMON_LEVEL::GetMax, add_exp; YS::MISSION::OptionInit, OptionStart, OptionEnd.
 * Globals: sys_sumn, saveram_battle, ys_player.
 * Connections: YS::FIELD_COMMAND, YS::LOCKON, YS::PLAYER_COMMAND and worldmap::Manager.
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
#include "unit_001d68e0_obj.h"

// 001d68e0 (from src/anon/tiny.cpp)
namespace n001d68e0 {
void YS__FIELD_COMMAND__init_field(void*) asm("YS__FIELD_COMMAND__init_field");
void YS__INDICATION__init_field(BD_VALUE* bd) asm("YS__INDICATION__init_field");
void YS__INDICATION__init_field(BD_VALUE* bd) { YS__FIELD_COMMAND__init_field(bd); }
} // n001d68e0

// 001d68f8 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d68f8 {
u32 YS__FIELD_COMMAND__init_area(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__FIELD_COMMAND__init_area");
u32 YS__INDICATION__init_area(u32) asm("YS__INDICATION__init_area");
u32 YS__INDICATION__release_lockon(u32) asm("YS__INDICATION__release_lockon");
// Command indication: resets it for a new area and sets its counter to 15.
u32 YS__INDICATION__init_area(u32 a0) asm("YS__INDICATION__init_area");
u32 YS__INDICATION__init_area(u32 a0) {
    u32 s0 = a0;
    ((YsIndication*)a0)->flags = 0;
    ((YsIndication*)a0)->player = 0;
    ((u32(*)(u32))YS__INDICATION__release_lockon)(a0);
    u32 v0 = ((u32(*)(u32))YS__FIELD_COMMAND__init_area)(s0);
    ((YsIndication*)s0)->counter = 15;
    return v0;
}
} // n001d68f8

// 001d6938 (from src/anon/batch_w50.cpp)
namespace n001d6938 {
extern void* ys_indication_instance asm("ys_indication_instance");
void func_0019c9e0(void*) asm("func_0019c9e0");
void dk__GAUGE__create(s32, void*) asm("dk__GAUGE__create");
void YS__FIELD_COMMAND__initialize(void*, void*, u32) asm("YS__FIELD_COMMAND__initialize");
void func_001d6ab0(void*) asm("func_001d6ab0");
// Command indication start: sets up the lock-on, HUD gauge and field command for the
// player.
void YS__INDICATION__start(YsIndication* o, YsIndPlayer* p) asm("YS__INDICATION__start");
void YS__INDICATION__start(YsIndication* o, YsIndPlayer* p) {
    ys_indication_instance = o;
    func_0019c9e0(o->lockon);
    if (p->sheet) dk__GAUGE__create(0, p);
    if (!o->player) YS__FIELD_COMMAND__initialize(o, p, p->field_b38);
    else o->field_9e0 = p;
    o->player = p;
    if (!o->counter) func_001d6ab0(o);
}
} // n001d6938

// 001d69d0 (from src/anon/batch_w58.cpp)
namespace n001d69d0 {
void func_001d6a28(u8*) asm("func_001d6a28");
void func_0019ca20(u8*) asm("func_0019ca20");
void gauge_global_clear_obj(s32) asm("gauge_global_clear_obj");
void YS__FIELD_COMMAND__reset_special_command(u8*) asm("YS__FIELD_COMMAND__reset_special_command");
extern u32 ys_indication_instance asm("ys_indication_instance");
// Ends the on-screen indication: frees it, removes the lock-on, clears the gauge and
// resets the special command.
void YS__INDICATION__end(YsIndication* p) asm("YS__INDICATION__end");
void YS__INDICATION__end(YsIndication* p) {
    func_001d6a28((u8*)p);
    func_0019ca20(p->lockon);
    if (p->player->sheet) gauge_global_clear_obj(0);
    YS__FIELD_COMMAND__reset_special_command((u8*)p);
    *(u32*)&p->player = 0;
    ys_indication_instance = 0;
}
} // n001d69d0

// 001d6a28 (from src/anon/auto80_199_queue.cpp)
namespace n001d6a28 {
// Command indication: releases the reaction command and resets its flags and counter.
void func_001d6a28(u32 a0) asm("func_001d6a28");
void func_001d6a28(u32 a0) {
    YsIndication* s16 = (YsIndication*)a0;
    recom_release_and_init((u32)s16->field_9f8);

    s16->flags_a18 = s16->flags_a18 & ~1u;
    s16->flags_20 = s16->flags_20 | 1u;
    s16->flags = s16->flags & ~1u;
    s16->counter = 0;
}
} // n001d6a28

// 001d6a80 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d6a80 {
u32 YS__LOCKON__release(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__LOCKON__release");
u32 func_001d6a28(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_001d6a28");
u32 YS__INDICATION__release_lockon(u32) asm("YS__INDICATION__release_lockon");
// Releases the indication's lock-on, then resets the indication.
u32 YS__INDICATION__release_lockon(u32 indication) asm("YS__INDICATION__release_lockon");
u32 YS__INDICATION__release_lockon(u32 indication) {
    u32 s0 = indication;
    ((u32(*)(u32))YS__LOCKON__release)((u32)((YsIndication*)indication)->lockon);
    return ((u32(*)(u32))func_001d6a28)(s0);
}
} // n001d6a80

// 001d6ab0 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001d6ab0 {
// Turns the indication on: sets the active flags, clears flag 1 at offset 0x20 and
// resets the counter.
void func_001d6ab0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d6ab0");
void func_001d6ab0(u32 a0, u32 a1, u32 a2, u32 a3) {
    YsIndication* r4 = (YsIndication*)a0;
    u32 r5 = a1, r6 = a2, r7 = a3, r12, r13, r14, r15;
    r14 = r4->flags_a18;
    r15 = (u32)((s32)0u + (-2));
    r13 = r4->flags_20;
    r12 = r4->flags;
    r14 = (u32)(r14 | 0x0001u);
    r13 = (u32)(r13 & r15);
    r4->flags_a18 = r14;
    r12 = (u32)(r12 | 0x0001u);
    r4->flags_20 = r13;
    r4->flags = r12;
    r4->counter = (u8)0u;
}
} // n001d6ab0

// 001d6ae0 (from src/anon/auto80_199_queue.cpp)
namespace n001d6ae0 {
void func_001a26b8(u32 a0) asm("func_001a26b8");
// Shows the command menu and HUD for an indication once: opens the command draw and
// turns on the player's gauge.
void func_001d6ae0(u32 a0) asm("func_001d6ae0");
void func_001d6ae0(u32 a0) {
    YsIndication* s16 = (YsIndication*)a0;
    if ((s16->flags & 0x2u) == 0) {
        func_0013b348();
        func_001bdc48((u32)s16);
        YsIndPlayer* player = s16->player;
        u32 sheet = player->sheet;
        if (sheet != 0) {
            func_001a26b8(sheet);
        }
        s16->flags = s16->flags | 0x2u;
    }
}
} // n001d6ae0

// 001d6b40 (from src/anon/auto80_199_queue.cpp)
namespace n001d6b40 {
// Hides the player command menu and status sheet shown by an indication, if they are
// shown.
void YS__INDICATION__hide(u32 a0) asm("YS__INDICATION__hide");
void YS__INDICATION__hide(u32 a0) {
    YsIndication* s16 = (YsIndication*)a0;
    if ((s16->flags & 0x2u) != 0) {
        YS__PLAYER_COMMAND__hide();
        YsIndPlayer* player = s16->player;
        u32 sheet = player->sheet;
        if (sheet != 0) {
            YS__SHEET__hide(sheet);
        }
        s16->flags = s16->flags & ~2u;
    }
}
} // n001d6b40

// 001d6ba0 (from src/anon/batch_wcx.cpp)
namespace n001d6ba0 {
void YS__LOCKON__exec(u8*) asm("YS__LOCKON__exec");
void YS__PLAYER_COMMAND__exec(u8*) asm("YS__PLAYER_COMMAND__exec");
void func_001d6ab0(u8*) asm("func_001d6ab0");
typedef s32 (*Fn64)(u8*);
// Runs the on-screen command indication: updates the lock-on (if enabled), the player
// commands, and counts down the indication timer.
void YS__INDICATION__exec(YsIndication* p) asm("YS__INDICATION__exec");
void YS__INDICATION__exec(YsIndication* p)
{
    if (!p->player) return;
    struct BF { u32 on : 1; };
    if ((u8)((BF*)&p->flags)->on) YS__LOCKON__exec(p->lockon);
    YS__PLAYER_COMMAND__exec((u8*)p);
    u8 c = p->counter;
    if (!c) return;
    if (c < 2) {
        YsIndPlayer* o = p->player;
        if (!(*(Fn64*)(o->vtbl + 16))((u8*)o)) return;
    }
    if (--p->counter == 0) func_001d6ab0((u8*)p);
}
} // n001d6ba0

// 001d6c48 (never written before)
namespace n001d6c48 {
extern u32 ys_indication_instance asm("ys_indication_instance");
u32 func_001d6c48() asm("func_001d6c48");
u32 func_001d6c48() { return ys_indication_instance; }
} // n001d6c48

// 001d6c58 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6c58 {
u32 YS__INDICATION__release_lockon(...) asm("YS__INDICATION__release_lockon");
extern YsIndication* ys_indication_instance asm("ys_indication_instance");
// Releases the command hint lock-on, if any.
void func_001d6c58(void) asm("func_001d6c58");
void func_001d6c58(void) {
    YsIndication* t6 = ys_indication_instance;
    if (t6 != 0u) {
        YS__INDICATION__release_lockon(t6);
    }
}
} // n001d6c58

// 001d6c88 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6c88 {
u32 func_001d6ab0(...) asm("func_001d6ab0");
extern YsIndication* ys_indication_instance asm("ys_indication_instance");
// Hides the command hint, if any (probably).
void func_001d6c88(void) asm("func_001d6c88");
void func_001d6c88(void) {
    YsIndication* t6 = ys_indication_instance;
    if (t6 != 0u) {
        func_001d6ab0(t6);
    }
}
} // n001d6c88

// 001d6cb8 (from src/anon/tiny.cpp)
namespace n001d6cb8 {
void sys_table_set_sumn(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_sumn");
extern YsSummonTable* sys_sumn asm("sys_sumn");
void sys_table_set_sumn(u32 a0, u32 a1, u32 a2, u32 a3) {
    sys_sumn = (YsSummonTable*)a0;
}
} // n001d6cb8

// 001d6cc8 (from src/anon/batch_w2361.cpp)
namespace n001d6cc8 {
struct W2361Ent { u8 d[64]; };
struct W2361Tab { u32 x; s32 n; W2361Ent e[1]; };
extern W2361Tab* sys_sumn asm("sys_sumn");
// Walks the summon table: returns the first entry for 0, else the next one, or 0 after
// the last.
W2361Ent* YS__SUMMON_TABLE__Each(W2361Ent* e) asm("YS__SUMMON_TABLE__Each");
W2361Ent* YS__SUMMON_TABLE__Each(W2361Ent* e) {
    if (!e) e = sys_sumn->e;
    else {
        e++;
        if (!(e < sys_sumn->e + sys_sumn->n)) e = 0;
    }
    return e;
}
} // n001d6cc8

// 001d6d00 (from src/anon/batch_w59.cpp)
namespace n001d6d00 {
extern YsSummonTable* sys_sumn asm("sys_sumn");
u16* YS__SUMMON_TABLE__Each(u16*) asm("YS__SUMMON_TABLE__Each");
// Returns the 1-based index of a summon in the summon table, or 0.
s32 YS__SUMMON_TABLE__find_index(u32 id) asm("YS__SUMMON_TABLE__find_index");
s32 YS__SUMMON_TABLE__find_index(u32 id) {
    u16* e = 0;
    while ((e = YS__SUMMON_TABLE__Each(e))) {
        if (*e == id) return (YsSummonEnt*)e - sys_sumn->e + 1;
    }
    return 0;
}
} // n001d6d00

// 001d6d58 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6d58 {
extern YsSummonTable* sys_sumn asm("sys_sumn");
// Returns summon table entry `a0` (1-based), or 0 when out of range.
u8* YS__SUMMON_TABLE__Get(s32 a0) asm("YS__SUMMON_TABLE__Get");
u8* YS__SUMMON_TABLE__Get(s32 a0) {
    YsSummonTable* t6;
    if (a0 <= 0) {
        goto ret0;
    }
    t6 = sys_sumn;
    if (t6->count < a0) {
        goto ret0;
    }
    return (u8*)t6 + (a0 << 6) - 56;
ret0:
    return 0;
}
} // n001d6d58

// 001d6d88 (from src/anon/tiny_wrappers_imp.cpp)
namespace n001d6d88 {
u32 YS__SUMMON_TABLE__Get(u32, u32, u32, u32) asm("YS__SUMMON_TABLE__Get");
u32 func_001d6d88(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d6d88");
extern u8 save_current_summon_id asm("save_current_summon_id");
// Returns the summon table entry for the current summon.
u32 func_001d6d88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r4 = (u32)save_current_summon_id;
    return YS__SUMMON_TABLE__Get(r4, r5, r6, r7);
}
} // n001d6d88

// 001d6da8 (from src/anon/batch_w49.cpp)
namespace n001d6da8 {
u8* YS__SUMMON_TABLE__Each(u8*) asm("YS__SUMMON_TABLE__Each");
s32 func_001a3570(u16) asm("func_001a3570");
// Writes the ids of all summons the player has into a list ending with 0.
void YS__SUMMON_TABLE__MakeList(u16* out) asm("YS__SUMMON_TABLE__MakeList");
void YS__SUMMON_TABLE__MakeList(u16* out) {
    u8* n = 0;
    while ((n = YS__SUMMON_TABLE__Each(n)) != 0)
        if (func_001a3570(((YsSummonEnt*)n)->item_id) > 0) *out++ = ((YsSummonEnt*)n)->id;
    *out = 0;
}
} // n001d6da8

// 001d6e08 (from src/anon/batch_w28.cpp)
namespace n001d6e08 {
void YS__OBJENTRY__ReadRequest(u32, s32, u32) asm("YS__OBJENTRY__ReadRequest");
// Summon table: queues reads of the summon's two object entries.
void YS__SUMMON_TABLE__read(u8* p) asm("YS__SUMMON_TABLE__read");
void YS__SUMMON_TABLE__read(u8* p) {
    u32* q = (u32*)(p + 4);
    for (s32 i = 1; i >= 0; i--) {
        u32 x = *q++;
        if (x) YS__OBJENTRY__ReadRequest(x, -1, 30);
    }
}
} // n001d6e08

// 001d6e60 (from src/anon/batch_w39.cpp)
namespace n001d6e60 {
extern YsSummonTable* sys_sumn asm("sys_sumn");
void YS__SUMMON_TABLE__MakeList(u16*) asm("YS__SUMMON_TABLE__MakeList");
// Returns whether any summon can be chosen.
int YS__SUMMON_TABLE__has_any(void) asm("YS__SUMMON_TABLE__has_any");
int YS__SUMMON_TABLE__has_any(void) {
    u16 buf[(u32)sys_sumn->count + 1];
    YS__SUMMON_TABLE__MakeList(buf);
    return buf[0] != 0;
}
} // n001d6e60

// 001d6ec8 (from src/anon/batch_w36.cpp)
namespace n001d6ec8 {
u8* YS__SUMMON_TABLE__Each(u8*) asm("YS__SUMMON_TABLE__Each");
s32 func_001a3570(u16) asm("func_001a3570");
// Returns the highest summon level: 2 plus one for each summon whose item is owned; a result of 6
// is raised to 7.
s32 YS__SUMMON_LEVEL__GetMax(void) asm("YS__SUMMON_LEVEL__GetMax");
s32 YS__SUMMON_LEVEL__GetMax(void) {
    s32 n = 2;
    u8* p = 0;
    while ((p = YS__SUMMON_TABLE__Each(p)) != 0) n += func_001a3570(((YsSummonEnt*)p)->item_id) > 0;
    if (n == 6) n++;
    return n;
}
} // n001d6ec8

// 001d6f28 (from src/anon/batch_w78.cpp)
namespace n001d6f28 {
s32 YS__MISSION__IsNoExp(void) asm("YS__MISSION__IsNoExp");
u8* YS__FORM_LEVEL__GetSummonTable(void) asm("YS__FORM_LEVEL__GetSummonTable");
void func_001d7000(u8, u8*) asm("func_001d7000");
void YS__LEVELUP__ShowEffectDrive(u32) asm("YS__LEVELUP__ShowEffectDrive");
extern u8 saveram_battle[] asm("saveram_battle");
extern u32 ys_player asm("ys_player");
// Adds `n` summon EXP and raises the summon level as needed (with rewards); shows the
// level up effect if it rose. Not in no-EXP missions.
void YS__SUMMON_LEVEL__add_exp(s32 n) asm("YS__SUMMON_LEVEL__add_exp");
void YS__SUMMON_LEVEL__add_exp(s32 n) {
    if (n <= 0) return;
    if (YS__MISSION__IsNoExp()) return;
    YsSaveData* g = (YsSaveData*)saveram_battle;
    s32 up = 0;
    g->summon_exp += n;
    while (1) {
        u8* e = YS__FORM_LEVEL__GetSummonTable();
        if (!e) { g->summon_exp = 0; break; }
        if (g->summon_exp < ((YsSummonLevelEnt*)e)->exp) break;
        up = 1;
        u8 lv = ++g->summon_level;
        g->summon_exp -= ((YsSummonLevelEnt*)e)->exp;
        func_001d7000(lv, e);
    }
    if (up) YS__LEVELUP__ShowEffectDrive(ys_player);
}
} // n001d6f28

// 001d7000 (from src/anon/auto80_199_queue.cpp)
namespace n001d7000 {
void func_001b7538(u32 a0, u32 a1) asm("func_001b7538");
// Summon level up to level `a0`: builds the message list, gives the level's item, shows
// the summon level up info and refreshes the player's stats.
void func_001d7000(u32 a0, u32 summonLevelEntArg) asm("func_001d7000");
void func_001d7000(u32 a0, u32 summonLevelEntArg) {
    u8 buf[80];
    YsSummonLevelEnt* summonLevelEnt = (YsSummonLevelEnt*)summonLevelEntArg;
    u32 s17 = a0;
    YsIndPlayer* indPlayer = (YsIndPlayer*)ys_player;

    func_001b74b8((u32)buf);
    func_001b74c8((u32)buf, 0xc5bd);

    u32 item = summonLevelEnt->item;
    if (item != 0) {
        YS__ITEM__Get(item, 1, 0);
        func_001b7538((u32)buf, summonLevelEnt->item);
    }

    YS__LEVELUP__INFO__show_summon((u32)buf, s17);
    func_001a1460(indPlayer->sheet);
    func_001d7778();
}
} // n001d7000

// 001d7098 (from src/anon/batch_w92.cpp)
namespace n001d7098 {
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
void worldmap__Manager__readPack(void) asm("worldmap__Manager__readPack");
void* YS__SAVERAM_BATTLE__get_partram(void*, s32) asm("YS__SAVERAM_BATTLE__get_partram");
void partram_set_h0_backup(void*, s32) asm("partram_set_h0_backup");
void YS__SAVERAM_BATTLE__set_partram(void*, s32, s32, s32) asm("YS__SAVERAM_BATTLE__set_partram");
extern s32 ys_player_camera_type asm("ys_player_camera_type");
extern u8 saveram_battle asm("saveram_battle");
// Initialises a mission's options for mission `id`: recovers the party, reads the world
// map pack and sets the party RAM.
void YS__MISSION__OptionInit(s32 id) asm("YS__MISSION__OptionInit");
void YS__MISSION__OptionInit(s32 id) {
    switch (id) {
    case 12:
        YS__RECOV__Exec(1);
        ys_player_camera_type = 4;
        worldmap__Manager__readPack();
        break;
    case 50: case 51: case 52:
        ys_player_camera_type = 3;
        break;
    case 176: case 179: case 184:
        partram_set_h0_backup(YS__SAVERAM_BATTLE__get_partram(&saveram_battle, 1), 41);
        break;
    case 182: case 183: case 186: case 296: case 297: case 298:
        partram_set_h0_backup(YS__SAVERAM_BATTLE__get_partram(&saveram_battle, 1), 384);
        break;
    case 187:
        YS__SAVERAM_BATTLE__set_partram(&saveram_battle, 1, 41, 0);
        break;
    case 189:
        partram_set_h0_backup(YS__SAVERAM_BATTLE__get_partram(&saveram_battle, 1), 43);
        break;
    }
}
} // n001d7098

// 001d71f0 (from src/anon/batch_w4.cpp)
namespace n001d71f0 {
void worldmap__Manager__read(void) asm("worldmap__Manager__read");
void YS__MISSION__OptionRead(s32 a) asm("YS__MISSION__OptionRead");
void YS__MISSION__OptionRead(s32 a) {
    if (a == 12) worldmap__Manager__read();
}
} // n001d71f0

// 001d7218 (from src/anon/batch_wcx2.cpp)
namespace n001d7218 {
void Ti__MGOarashi__init(s32, s32) asm("Ti__MGOarashi__init");
void func_002d6f28(s32, s32) asm("func_002d6f28");
void Ti__MGJump__init(s32, s32) asm("Ti__MGJump__init");
void worldmap__Manager__initialize(void) asm("worldmap__Manager__initialize");
void YS__LIGHTCYCLE__Init(void) asm("YS__LIGHTCYCLE__Init");
void Ti__MG_ALEscape__init(s32) asm("Ti__MG_ALEscape__init");
void Ti__MG_EHSidecar__init(s32) asm("Ti__MG_EHSidecar__init");
// Starts the minigame or special mode tied to mission option `k`: Hundred Acre Wood
// games (three difficulty sets), the world map, Light Cycle, Agrabah carpet escape and the
// Sidecar game.
void YS__MISSION__OptionStart(s32 k) asm("YS__MISSION__OptionStart");
void YS__MISSION__OptionStart(s32 k)
{
    switch (k) {
    case 3: Ti__MGOarashi__init(1, 0); break;
    case 4: func_002d6f28(1, 0); break;
    case 5: Ti__MGJump__init(1, 0); break;
    case 12: worldmap__Manager__initialize(); break;
    case 50:
    case 51:
    case 52: YS__LIGHTCYCLE__Init(); break;
    case 58: Ti__MGOarashi__init(0, 0); break;
    case 59: func_002d6f28(0, 0); break;
    case 60: Ti__MGJump__init(0, 0); break;
    case 226: Ti__MG_ALEscape__init(0); break;
    case 255: Ti__MGOarashi__init(2, 0); break;
    case 256: func_002d6f28(2, 0); break;
    case 257: Ti__MGJump__init(2, 0); break;
    case 271:
    case 310: Ti__MG_EHSidecar__init(0); break;
    case 349: Ti__MGJump__init(2, 0); break;
    case 367: Ti__MG_ALEscape__init(0); break;
    }
}
} // n001d7218

// 001d7380 (from src/anon/batch_w51.cpp)
namespace n001d7380 {
void worldmap__Manager__exit(void) asm("worldmap__Manager__exit");
void YS__PARTRAM__pop_weapon(u32, u32) asm("YS__PARTRAM__pop_weapon");
u32 YS__SAVERAM_BATTLE__get_partram(void*, u32) asm("YS__SAVERAM_BATTLE__get_partram");
extern u8 saveram_battle[] asm("saveram_battle");
// Mission option end: option 12 leaves the world map; several weapon-swap missions give
// back the player's weapon.
void YS__MISSION__OptionEnd(s32 a0) asm("YS__MISSION__OptionEnd");
void YS__MISSION__OptionEnd(s32 a0) {
    switch (a0) {
    case 12:
        worldmap__Manager__exit();
        break;
    case 176:
    case 181:
    case 182:
    case 183:
    case 185:
    case 186:
    case 189:
    case 296:
    case 297:
    case 298:
        YS__PARTRAM__pop_weapon(YS__SAVERAM_BATTLE__get_partram(saveram_battle, 1), 2);
        break;
    }
}
} // n001d7380

