/*
 * System overview: the landing data (YS::LANDING) and small helpers for effects held in a slot.
 * What it does in the game: loads the "70landing.bar" archive by name and finds its landing point
 *   list and other entries by kind (probably the save point/world map landing spots); the effect
 *   helpers start, check, stop and kill a ryj effect whose handle sits in a slot.
 * Main functions: YS::LANDING::ReadRequest/Init/GetList/GetSqd, the archive entry lookup and free,
 *   YS::SINGLETON_EFFECT::start_bind/loop_end/loop_end_kill, ryj_effect_slot_clear_if_dead.
 * Connections: the file loader and the ryj effect library.
 */
#include "../common/types.h"
#include "../yasui/libys/areadata.h"

// Game file 0x2f17e0-0x2f1a68: the "70landing.bar" archive (loaded by name, entries looked up by
// kind) and small helpers that start, check and stop ryj effects held in a handle slot.

extern "C" {
u32 func_00170518(const char*, u32, u32);
u32 func_001708f8(const char*, s32);
u8* bar_find_nth(u32, u32, u32);
void func_00170950(u32);
u32 YS__OBJ__start_pax(u32, u32, u32, u32, u32);
void func_001dc920(u32);
void func_001dc840(u32);
void func_001dc978(u32);
void func_001dc818(u32);
}
u32 ryj_EFFECT_is_alive(u32) asm("_ZN3ryj6EFFECT8is_aliveEv");

const char* landing_bar_file_name = "70landing.bar";
u32 ys_landing_list;
static u32 landing_bar_archive;

extern "C" {

u32 YS__LANDING__ReadRequest(void) {
    return func_00170518(landing_bar_file_name, 950, 0);
}

// Loads the landing bar archive and finds its landing point list.
void YS__LANDING__Init(void) {
    u32 v = func_001708f8(landing_bar_file_name, -1);
    landing_bar_archive = v;
    ys_landing_list = ((BarEntry*)bar_find_nth(v, 2, 0))->data;
}

// Frees the landing bar archive.
void func_002f1850(void) {
    if (landing_bar_archive) {
        func_00170950(landing_bar_archive);
        landing_bar_archive = 0;
    }
}

u32 YS__LANDING__GetList(void) {
    return ys_landing_list;
}

u32 YS__LANDING__GetSqd(void) {
    return ((BarEntry*)bar_find_nth(landing_bar_archive, 25, 0))->data;
}

// Returns the data of entry n in the landing bar archive, or 0 when not found.
u32 func_002f18c8(u8* a0) {
    u8* e = bar_find_nth(landing_bar_archive, 24, a0[3]);
    u32 r = 0;
    if (e) r = ((BarEntry*)e)->data;
    return r;
}

void YS__SINGLETON_EFFECT__start_bind(u32* slot, u32 a1, u32 a2) {
    if (*slot == 0) *slot = YS__OBJ__start_pax(a2, a1, 1, 0, 0);
}

void func_002f1990(u32* slot);

void ryj_effect_slot_clear_if_dead(u32* slot) {
    if (*slot && !ryj_EFFECT_is_alive(*slot)) func_002f1990(slot);
}

// Frees the effect held in a slot and clears the slot.
void func_002f1990(u32* slot) {
    if (*slot) {
        func_001dc920(*slot);
        *slot = 0;
    }
}

// Kills a looping singleton effect held in a slot and clears the slot.
void YS__SINGLETON_EFFECT__loop_end_kill(u32* slot) {
    if (*slot) {
        func_001dc840(*slot);
        *slot = 0;
    }
}

// Stops the effect held in a slot and clears the slot.
void func_002f1a00(u32* slot) {
    if (*slot) {
        func_001dc978(*slot);
        *slot = 0;
    }
}

void YS__SINGLETON_EFFECT__loop_end(u32* slot) {
    if (*slot) func_001dc818(*slot);
}

}
