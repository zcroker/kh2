/*
 * System overview: the retry (continue) point and one prize helper, the end of the PRIZE file.
 * What it does in the game: YS::CONTINUE checks whether a continue point may be saved here (mission
 *   flag, area), saves it (area, unit group, position and a copy of the save data) and, on retry
 *   after a game over, restores the save data and world state and restarts the field; YS::PRIZE_TT
 *   scatters prizes from a Twilight Town object when it is hit.
 * Globals: save_data, ys_continue_save_data, ys_continue_point, area_current, ys_unit_group_table.
 */
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

// Last part of the PRIZE file before its static init (0x1cd078-0x1cd548): the HP-orb drop on hit,
// and the snapshot/restore of the game-state blocks around a retry. The static init at 0x1cd548
// (and its stubs) is still a separate function.

extern "C" {

// ---- 0x1cd078: drop orbs from the hit object
struct V1cd078 { f32 x, y, z, w; };
extern s32 ys_prize_tt_effect;
s32 func_0018ca48_x8557(s32) asm("func_0018ca48");
s32 func_001d87b8(s32);
void func_001d86a0_x8559(s32, s32) asm("func_001d86a0");
void YS__OBJ__get_center_pos(V1cd078*, u8*);
void YS__PRIZE_TT__Scatter(V1cd078*, s32, s32);
// Handles damage to a Twilight Town prize object: scatters prizes from its centre.
void YS__PRIZE_TT__ExecDamage(u8* p) {
    V1cd078 v;
    s32 n, a, b;
    if (ys_prize_tt_effect == 0) return;
    n = 0;
    if (((YsObj*)*(u8**)(p + 20))->flags_588 & 0x80) {
        a = 0;
        b = 0;
    } else {
        a = 1;
        b = 2;
    }
    switch (func_0018ca48_x8557(p[38])) {
    case 0: case 2: case 3:
        n = 3;
        break;
    case 4: case 5: case 14:
        n = 15;
        break;
    }
    if (func_001d87b8(a) < n) n = func_001d87b8(a);
    if (n <= 0) return;
    func_001d86a0_x8559(-n, a);
    YS__OBJ__get_center_pos(&v, *(u8**)(p + 20));
    YS__PRIZE_TT__Scatter(&v, b, n);
}

// ---- 0x1cd168: snapshot the live game state into the backup copies
struct A1cd { u16 h[5]; };
struct B1cd { u32 w[522]; };
struct Big1cd { u64 d[0x10fc0 / 8]; } __attribute__((aligned(16)));
struct Dst1cd { A1cd a; u16 pad; B1cd b; B1cd c; };
struct Src1cd { B1cd b; B1cd c; };
extern Big1cd save_data;
extern Big1cd ys_continue_save_data;
extern A1cd area_current;
extern Src1cd ys_unit_group_table;
extern Dst1cd ys_continue_point;
s32 continue_can_save(void);
// Saves a continue point (area, unit group and position) when allowed.
void continue_save_if_allowed(void) {
    if (continue_can_save()) {
        ys_continue_save_data = save_data;
        ys_continue_point.a = area_current;
        ys_continue_point.b = ys_unit_group_table.b;
        ys_continue_point.c = ys_unit_group_table.c;
    }
}

// ---- 0x1cd2b8: restore the saved block and reset the id state
struct Ids81 {
    u16 a, b, c;
    void Fill81(s32 v) { a = v; b = v; c = v; }
};
struct S1cd { u8 a, b, c, pad; Ids81 q; u8 pad2[2]; u8 s1[2088]; u8 s2[16]; };
extern S1cd D_01d5a970s asm("ys_continue_point");
void idset_group_init(u8*);
// Saves the continue point: copies the save data and resets the continue record.
void continue_save(void) {
    ys_continue_save_data = save_data;
    S1cd* s = &D_01d5a970s;
    u8* src = (u8*)&save_data;
    s->q.Fill81(0xffff);
    s->a = src[12];
    s->b = src[13];
    s->c = src[14];
    idset_group_init(s->s1);
    idset_group_init(s->s2);
}

// ---- 0x1cd388: restore the saved copies of the game-state blocks
struct SaveMid { u32 d[2088 / 4]; };
extern Big1cd D_01d499b0b asm("ys_continue_save_data");
extern SaveMid D_01d5a97c;
extern SaveMid D_0034f250m asm("ys_unit_group_table");
extern SaveMid ys_continue_fieldobj_mark_history;
extern SaveMid fieldobj_mark_history;
void YS__RECOV__Exec(u32);
void YS__WORLDWORK__Clear(void);  // to_2fd310_block
void config_apply_vibration_sound(void);
void YS__FieldInit(void);
// Continue: restores the save data and world state from the continue copy and restarts
// the field.
void YS__CONTINUE__Load(void) {
    save_data = D_01d499b0b;
    D_0034f250m = D_01d5a97c;
    fieldobj_mark_history = ys_continue_fieldobj_mark_history;
    YS__RECOV__Exec(8);
    YS__WORLDWORK__Clear();  // to_2fd310_block
    config_apply_vibration_sound();
    YS__FieldInit();
}

// ---- 0x1cd4c0
s32 YS__MISSION__info_flag_bit12(void);
s32 func_001bb4a0(void);
extern u8 D_00350378;
extern u8 D_0032bae0b asm("area_current");
struct AreaCurV { u16 f_0; u16 f_2; u16 f_4; };
// Returns whether the game may save a continue point here (mission flag, area and other
// checks).
s32 continue_can_save(void) {
    s32 r;
    AreaCurV* g = (AreaCurV*)(&D_0032bae0b);
    if (YS__MISSION__info_flag_bit12()) r = 1;
    else if (g->f_4 < 51 && !D_00350378 && !func_001bb4a0()) r = 1;
    else r = 0;
    return r;
}

// ---- 0x1cd520
struct Blob10 { u16 h[5]; };
extern Blob10 D_01d5a970b asm("ys_continue_point");
Blob10* copy_map_jump_info(Blob10* p) {
    *p = D_01d5a970b;
    return p;
}
}
