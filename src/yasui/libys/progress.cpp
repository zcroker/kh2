/*
 * System overview: story progress flags.
 * What it does in the game: remembers how far the story has gone in each world (which events
 * are done) and answers "can the player do X yet" questions: open the pause menu, battle, use
 * Drive, control commands, use Reaction Commands, the Pooh and "lm" (Atlantica) checks, and
 * whether the game is in the second visit of a world.
 * Main class: YS::PROGRESS (and YS::TEST_PROGRESS for debug set-up).
 * Key functions: Read (load 00progress.bin: per-world flag scripts and the progress tables),
 * SetFlag/CheckFlag/CheckAndSet/progress_clear_flag, progress_set_flags_for_id, IsSecond,
 * IsChapterSora, CanOpenCampMenu, CanBattle, CanDrive, CanCommandControl, CanRc, CheckPooh, CheckLM.
 * Globals: .data at 0x34ec68; the flags themselves are probably part of the save block
 * (SAVERAM, src/common/saveram.cpp).
 * Connections: the flag scripts set YS::WORLDPOINT (world map points), YS::WORLDFLAG and
 * YS::MENUFLAG; read through YS::DATABUFF.
 */
#include "../../common/types.h"

// YS::PROGRESS (0x180f28-0x181ad0): the story progress flags. Loading 00progress.bin (the per-world
// flag scripts and the progress tables), SetFlag with its flag scripts, the clear/test helpers and the
// "can the player do X" checks. Each function keeps the declarations of the source it was matched in
// (namespace gN); every symbol is bound by asm label.

// ---- .data (0x34ec68)
extern "C" {
void* ys_progress_filename = (void*)"00progress.bin";
u32 progress_world_flag_scripts[19] = { 0 };
}

// ---- .rodata: chunk ids in 00progress.bin
extern "C" {
extern const s8 str_tag_dsa[8] = "dsa";
extern const s8 str_tag_wldf[8] = "wldf";
extern const s8 str_tag_epsd[8] = "epsd";
extern const s8 str_tag_wlds[8] = "wlds";
extern const s8 str_tag_link[8] = "link";
extern const s8 str_tag_wmky[8] = "wmky";
}

// 180f28: load 00progress.bin
namespace g0 {
struct Res { u32 f0; u32 f4; u32 data; };
extern void* ys_progress_filename asm("ys_progress_filename");
extern u32 progress_world_flag_scripts[19] asm("progress_world_flag_scripts");
extern s8 str_tag_dsa[8] asm("str_tag_dsa");
extern s8 str_tag_wldf[8] asm("str_tag_wldf");
extern s8 str_tag_epsd[8] asm("str_tag_epsd");
extern s8 str_tag_wlds[8] asm("str_tag_wlds");
extern s8 str_tag_link[8] asm("str_tag_link");
extern s8 str_tag_wmky[8] asm("str_tag_wmky");
void* YS__DATABUFF__ReadBar(void*) asm("YS__DATABUFF__ReadBar");
Res* bar_find_nth(void*, s32, s32) asm("bar_find_nth");  // entry_array_find_nth
Res* bar_find_named(void*, s32, s32, s32) asm("bar_find_named");  // find_entry16_by_half_word
void worldpoint_set_table(u32) asm("worldpoint_set_table");
void progress_table_set_wldf(u32) asm("progress_table_set_wldf");
void progress_table_set_epsd(u32) asm("progress_table_set_epsd");
void progress_table_set_wlds(u32) asm("progress_table_set_wlds");
void sys_table_set_darkness(u32) asm("sys_table_set_darkness");
void progress_table_set_link(u32) asm("progress_table_set_link");
void worldmap__Key__setTable(u32) asm("worldmap__Key__setTable");

static inline u32 TAG(const s8* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }

// Loads the story progress file: stores the 19 world tables and sets the world point,
// world flag, episode, world, darkness, link and world map key tables.
void YS__PROGRESS__Read(void) asm("YS__PROGRESS__Read");
void YS__PROGRESS__Read(void)
{
    void* bar = YS__DATABUFF__ReadBar(ys_progress_filename);
    s32 i;
    for (i = 0; i < 19; i++) {
        Res* entry = bar_find_nth(bar, 2, i);  // entry_array_find_nth
        if (!entry) progress_world_flag_scripts[i] = 0;
        else progress_world_flag_scripts[i] = entry->data;
    }
    worldpoint_set_table(bar_find_named(bar, 2, TAG(str_tag_dsa), 0)->data);
    progress_table_set_wldf(bar_find_named(bar, 2, TAG(str_tag_wldf), 0)->data);
    progress_table_set_epsd(bar_find_named(bar, 2, TAG(str_tag_epsd), 0)->data);
    progress_table_set_wlds(bar_find_named(bar, 2, TAG(str_tag_wlds), 0)->data);
    sys_table_set_darkness(bar_find_nth(bar, 44, 0)->data);
    progress_table_set_link(bar_find_named(bar, 2, TAG(str_tag_link), 0)->data);
    worldmap__Key__setTable(bar_find_named(bar, 2, TAG(str_tag_wmky), 0)->data);
}
}  // namespace g0

// 181178 YS::PROGRESS::SetFlag
namespace g1 {
// Progress-flag script record: opcode, argument count, then the arguments.
struct W3721FlagCmd {
    u8 op;
    u8 n;
    u16 arg[1];
};
// Script table: halfword offsets of each flag's record (shares the flag words' alias set).
union W3721FlagTbl {
    u16 off[1];
    u32 w;
};
// 6-byte per-world entry handed to area_ids_merge by opcode 1.
struct W3721WorldEnt {
    u16 v[3];
};

extern u32 progress_world_flag_bits[][8] asm("progress_world_flag_bits");          // progress flag bits, 32 bytes per world
extern W3721FlagTbl* progress_world_flag_scripts[] asm("progress_world_flag_scripts");   // per-world flag script tables
extern W3721WorldEnt D_0032bb40[][64] asm("D_0032bb40");

s32 W3721_CheckFlag(s32) asm("_ZN2YS8PROGRESS9CheckFlagEi");
void W3721_SetFlag(s32) asm("_ZN2YS8PROGRESS7SetFlagEi");
void W3721_MenuFlagReset(s32) asm("_ZN2YS8MENUFLAG5ResetEi");
void W3721_ColosseumCheck(void) asm("_ZN2YS12HE_COLOSSEUM5CheckEv");
void area_ids_merge(W3721WorldEnt*, u16*) asm("area_ids_merge");
void save_data_set_area_pair(u32, u32, u32) asm("save_data_set_area_pair");
void clear_table_entry_u16(u32) asm("clear_table_entry_u16");
void worldpoint_entry_mark_unset(u32) asm("worldpoint_entry_mark_unset");
void worldpoint_entry_clear(u32) asm("worldpoint_entry_clear");
void save_set_world_bgm_index(s32, u32) asm("save_set_world_bgm_index");
void progress_clear_flag(u32) asm("progress_clear_flag");
void YS__MENUFLAG__Set(u32) asm("YS__MENUFLAG__Set");
u8* table_entry_ptr_b(s32) asm("table_entry_ptr_b");
void YS__PROGRESS__CheckPooh(s32) asm("YS__PROGRESS__CheckPooh");
void YS__PROGRESS__CheckLM(void) asm("YS__PROGRESS__CheckLM");
void progress_set_flags_for_id(s32) asm("progress_set_flags_for_id");
void progress_second_pass_set_6151_or_6153(void) asm("progress_second_pass_set_6151_or_6153");
void YS__LINK_FLAG__Check(void) asm("YS__LINK_FLAG__Check");
void YS__CA_SHIP__ProgressCallback(s32) asm("YS__CA_SHIP__ProgressCallback");
void YS__WORLDFLAG__ProgressCallback(s32) asm("YS__WORLDFLAG__ProgressCallback");
void flag_table_set_bits_by_key(s32) asm("flag_table_set_bits_by_key");
void ys_area_flags_clear(void) asm("ys_area_flags_clear");
void YS__WORLDPOINT__ProgressCallback(s32) asm("YS__WORLDPOINT__ProgressCallback");
// Sets progress flag `flag` (world = flag >> 10) and runs the flag's script.
void W3721_SetFlag(s32 flag) {
    s32 world = flag >> 10;
    u32 bit = flag & 0x3ff;
    u32* row = progress_world_flag_bits[world];
    u32* p = &row[bit >> 5];
    *p = *p | (1 << (flag & 0x1f));
    W3721FlagTbl* tbl = progress_world_flag_scripts[world];
    W3721FlagCmd* c = (W3721FlagCmd*)((u8*)tbl + tbl->off[bit]);
    while (c->op) {
        u16* a = c->arg;
        s32 i;
        switch (c->op) {
        case 1:
            for (i = 0; i < (c->n >> 2); i++)
                area_ids_merge(&D_0032bb40[world][a[i * 4]], &a[i * 4 + 1]);
            break;
        case 2:
            save_data_set_area_pair(a[0], a[1], a[2]);
            break;
        case 3:
            clear_table_entry_u16(a[0]);
            break;
        case 4:
            worldpoint_entry_mark_unset(a[0]);
            break;
        case 5:
            worldpoint_entry_clear(a[0]);
            break;
        case 6:
            save_set_world_bgm_index(world, a[0]);
            break;
        case 7:
            for (i = 0; i < c->n; i++) progress_clear_flag(a[i]);
            break;
        case 8:
            for (i = 0; i < c->n; i++) YS__MENUFLAG__Set(a[i]);
            break;
        case 9:
            for (i = 0; i < c->n; i++) W3721_MenuFlagReset(a[i]);
            break;
        case 12:
            for (i = 0; i < c->n; i++)
                if (!W3721_CheckFlag(a[i])) W3721_SetFlag(a[i]);
            break;
        case 13: {
            u8* p = table_entry_ptr_b(world);
            p[1] = a[0] >> 8;
            p[2] = a[0];
            break;
        }
        }
        c = (W3721FlagCmd*)&c->arg[c->n];
    }
    YS__PROGRESS__CheckPooh(flag);
    YS__PROGRESS__CheckLM();
    progress_set_flags_for_id(flag);
    progress_second_pass_set_6151_or_6153();
    YS__LINK_FLAG__Check();
    YS__CA_SHIP__ProgressCallback(flag);
    YS__WORLDFLAG__ProgressCallback(flag);
    flag_table_set_bits_by_key(flag);
    W3721_ColosseumCheck();
    if (flag == 0x8d0) ys_area_flags_clear();
    YS__WORLDPOINT__ProgressCallback(flag);
}
}  // namespace g1

// shared by the functions below (was copied into each namespace)
struct E1815d0;
struct E1817;
// flag pairs checked by 0x1815d0: set `a` when `b` is set (0x36c668)
struct E1815d0 { s32 a; s32 b; };
// flag -> (a, b) handed to set_bit_in_table by 0x1817f0 (0x36c710)
struct E1817 { s32 id; s32 a; s32 b; };

extern "C" const E1815d0 progress_pooh_flag_pairs[5] = {
    { 0x2408, 0x103b }, { 0x2410, 0x2434 }, { 0x2418, 0x2435 }, { 0x2420, 0x2436 }, { 0x2427, 0x2437 },
};

// 1814b8: clear a flag
namespace g2 {
extern u32 progress_world_flag_bits[][8] asm("progress_world_flag_bits");

// Clears flag bit `id` (1024 bits per row).
void progress_clear_flag(s32 id) asm("progress_clear_flag");
void progress_clear_flag(s32 id) {
    u32* word = (u32*)((u8*)progress_world_flag_bits + (id >> 10) * 32);
    id &= 0x3ff;
    word += (u32)id >> 5;
    *word &= ~(1 << (id & 31));
}
}  // namespace g2

// 181500 YS::PROGRESS::CheckFlag
namespace g3 {
extern u32 progress_world_flag_bits[][8] asm("progress_world_flag_bits");

// Story progress flag test (0xffff = none).
u32 progress_CheckFlag(s32 flag) asm("_ZN2YS8PROGRESS9CheckFlagEi");
u32 progress_CheckFlag(s32 flag) {
    u32 is_set = 0;
    if (flag != 0xffff) {
        u32* row = progress_world_flag_bits[flag >> 10];
        flag &= 0x3ff;
        is_set = (row[(u32)flag >> 5] & (1 << (flag & 31))) != 0;
    }
    return is_set;
}
}  // namespace g3

// 181550 YS::PROGRESS::IsSecond
namespace g4 {
u32 func_00181500(u32, u32, u32, u32) asm("_ZN2YS8PROGRESS9CheckFlagEi");

// Returns the story progress result for progress flag 4139.
u32 func_00181550(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS8PROGRESS8IsSecondEv");
u32 func_00181550(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result;
    r4 = (u32)((s32)0u + (4139));
    u32 (*fp_call4_00181500)(u32, u32, u32, u32) = func_00181500;
    result = fp_call4_00181500(r4, r5, r6, r7);
    return result;
}
}  // namespace g4

// 181570: set flag a when flag b is set
namespace g5 {
s32 func_00181500(void*) asm("_ZN2YS8PROGRESS9CheckFlagEi");
void func_00181178(void*) asm("_ZN2YS8PROGRESS7SetFlagEi");

// If progress flag a is not set but b is, sets a and returns 1; else 0.
s32 YS__PROGRESS__CheckAndSet(void* a, void* b) asm("YS__PROGRESS__CheckAndSet");
s32 YS__PROGRESS__CheckAndSet(void* a, void* b) {
    if (!func_00181500(a) && func_00181500(b)) {
        func_00181178(a);
        return 1;
    }
    return 0;
}
}  // namespace g5

// 1815d0
namespace g6 {
extern E1815d0 progress_pooh_flag_pairs[] asm("progress_pooh_flag_pairs");
void func_001a3458(s32, s32) asm("func_001a3458");
s32 func_001a3570(s32) asm("func_001a3570");
void YS__PROGRESS__CheckAndSet(s32, s32) asm("YS__PROGRESS__CheckAndSet");

// Pooh world progress check: for five specific event ids calls func_001a3458(32, 100) and returns;
// otherwise, when func_001a3570(32) is set, runs CheckAndSet on the five stored flag pairs.
void YS__PROGRESS__CheckPooh(s32 id) asm("YS__PROGRESS__CheckPooh");
void YS__PROGRESS__CheckPooh(s32 id) {
    switch (id) {
    case 9225: case 9233: case 9241: case 9249: case 9256:
        func_001a3458(32, 100);
        return;
    }
    if (func_001a3570(32)) {
        E1815d0* e = progress_pooh_flag_pairs;
        s32 i;
        for (i = 4; i >= 0; i--, e++) YS__PROGRESS__CheckAndSet(e->a, e->b);
    }
}
}  // namespace g6

// 181670
namespace g7 {
s32 func_00181500(s32) asm("_ZN2YS8PROGRESS9CheckFlagEi");
s32 func_001a3570(s32) asm("func_001a3570");
void func_00181178(s32) asm("_ZN2YS8PROGRESS7SetFlagEi");
extern u8 D_0032f05a asm("D_0032f05a");

// Story progress check for a chain of flags (11302..11309): sets the next flag
// once its prerequisite flag is set and an item/count threshold is met.
void YS__PROGRESS__CheckLM(void) asm("YS__PROGRESS__CheckLM");
void YS__PROGRESS__CheckLM(void) {
    if (!func_00181500(11302)) {
        if (func_00181500(11313) && func_001a3570(87) > 0) func_00181178(11302);
        return;
    }
    if (!func_00181500(11303)) {
        if (func_00181500(11316) && D_0032f05a >= 5) func_00181178(11303);
        return;
    }
    if (!func_00181500(11304)) {
        if (func_00181500(11319) && func_001a3570(87) >= 2) func_00181178(11304);
        return;
    }
    if (!func_00181500(11309)) {
        if (func_00181500(11322) && func_001a3570(23) >= 3) func_00181178(11309);
    }
}
}  // namespace g7

// 181778
namespace g8 {
u32 func_00181550(void) asm("_ZN2YS8PROGRESS8IsSecondEv");
u32 func_00181500(...) asm("_ZN2YS8PROGRESS9CheckFlagEi");
void func_00181178(u32 a0) asm("_ZN2YS8PROGRESS7SetFlagEi");

// Story progress check that runs only on the second pass of a world: depending
// on progress flags 6151/6153/6178/6245 it sets one of the follow-up flags.
void progress_second_pass_set_6151_or_6153(void) asm("progress_second_pass_set_6151_or_6153");
void progress_second_pass_set_6151_or_6153(void) {
    if (func_00181550() == 0) {
        return;
    }
    if (func_00181500(6151) != 0) {
        return;
    }
    if (func_00181500(6153) != 0) {
        return;
    }
    if (func_00181500(6178) == 0) {
        return;
    }

    if (func_00181500(6245) != 0) {
        func_00181178(6153);
    } else {
        func_00181178(6151);
    }
}
}  // namespace g8

extern "C" const E1817 progress_id_flag_table[14] = {
    { 0x1409, 5, 7 }, { 0x1425, 5, 6 }, { 0x2827, 10, 13 }, { 0x899, 2, 3 }, { 0x899, 2, 4 },
    { 0x899, 2, 6 }, { 0x899, 2, 7 }, { 0x899, 2, 13 }, { 0x3804, 14, 0 }, { 0x380f, 14, 9 },
    { 0x102b, 4, 2 }, { 0x1c25, 7, 3 }, { 0x1415, 5, 4 }, { 0x8df, 2, 8 },
};

// 1817f0
namespace g9 {
extern E1817 progress_id_flag_table[14] asm("progress_id_flag_table");
void set_bit_in_table(s32, s32) asm("set_bit_in_table");

// Sets every progress flag that belongs to one id.
void progress_set_flags_for_id(s32 id) asm("progress_set_flags_for_id");
void progress_set_flags_for_id(s32 id) {
    for (E1817* e = progress_id_flag_table; (s32)e < (s32)(progress_id_flag_table + 14); e++) {
        if (e->id == id) set_bit_in_table(e->a, e->b);
    }
}
}  // namespace g9

// 181858 .. 181978: the "can" checks
namespace g10 {
u32 func_00181500(...) asm("_ZN2YS8PROGRESS9CheckFlagEi");

// Returns 1 if reaction commands are allowed by story flags (not 2071 set without 2076).
u32 YS__PROGRESS__CanRc(void) asm("YS__PROGRESS__CanRc");
u32 YS__PROGRESS__CanRc(void) {
    s32 allowed = (u32)0u;
    if (func_00181500(2071u) == 0u) goto L1;
    if (func_00181500(2076u) == 0u) goto L0;
L1:
    allowed = 1u;
L0:
    return (u32)allowed;
}

// Returns 1 unless story flag 2071 is set and 2081 is not.
u32 func_001818a0(void) asm("_ZN2YS8PROGRESS9CanBattleEv");
u32 func_001818a0(void) {
    s32 allowed = (u32)0u;
    if (func_00181500(2071u) == 0u) goto L1;
    if (func_00181500(2081u) == 0u) goto L0;
L1:
    allowed = 1u;
L0:
    return (u32)allowed;
}

// Returns 1 unless story flag 2071 is set and 2121 is not.
u32 func_001818e8(void) asm("_ZN2YS8PROGRESS17CanCommandControlEv");
u32 func_001818e8(void) {
    s32 allowed = (u32)0u;
    if (func_00181500(2071u) == 0u) goto L1;
    if (func_00181500(2121u) == 0u) goto L0;
L1:
    allowed = 1u;
L0:
    return (u32)allowed;
}
}  // namespace g10

namespace YS {
u32 func_00181500(...) asm("_ZN2YS8PROGRESS9CheckFlagEi");

class PROGRESS {
public:
    static u32 CanOpenCampMenu() asm("_ZN2YS8PROGRESS15CanOpenCampMenuEv");
    static u32 CanDrive() asm("_ZN2YS8PROGRESS8CanDriveEv");
};

// Returns 1 if the camp menu may open by story flags (not 2071 set without 2100).
u32 PROGRESS::CanOpenCampMenu() {
    s32 allowed = 0u;
    if (func_00181500(2071u) == 0u) goto L1;
    if (func_00181500(2100u) == 0u) goto L0;
L1:
    allowed = 1u;
L0:
    return (u32)allowed;
}

// Returns 1 if Drive is allowed by story flags (not 2071 set without 2218).
u32 PROGRESS::CanDrive() {
    s32 allowed = 0u;
    if (func_00181500(2071u) == 0u) goto L1;
    if (func_00181500(2218u) == 0u) goto L0;
L1:
    allowed = 1u;
L0:
    return (u32)allowed;
}
}  // namespace YS

// 1819c0
namespace g11 {
s32 func_00181500(s32) asm("_ZN2YS8PROGRESS9CheckFlagEi");

// Returns 1 unless story flag 2071 is set while flags 5163 and 8193 are both clear.
s32 progress_flags_allow_2071_8193(void) asm("progress_flags_allow_2071_8193");
s32 progress_flags_allow_2071_8193(void) {
    s32 allowed = 0;
    if (func_00181500(2071) == 0 || func_00181500(5163) != 0 || func_00181500(8193) != 0) allowed = 1;
    return allowed;
}

// 181a18
s32 progress_flags_allow_2071_8216(void) asm("progress_flags_allow_2071_8216");
s32 progress_flags_allow_2071_8216(void) {
    s32 allowed = 0;
    if (!func_00181500(2071) || func_00181500(5163) || func_00181500(8216)) allowed = 1;
    return allowed;
}
}  // namespace g11

// 181a70 YS::PROGRESS::IsChapterSora
namespace g12 {
u32 func_00181500(u32, u32, u32, u32) asm("_ZN2YS8PROGRESS9CheckFlagEi");

// Returns the story progress result for progress flag 2256.
u32 func_00181a70(u32 a0, u32 a1, u32 a2, u32 a3) asm("_ZN2YS8PROGRESS13IsChapterSoraEv");
u32 func_00181a70(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result;
    r4 = (u32)((s32)0u + (2256));
    u32 (*fp_call4_00181500)(u32, u32, u32, u32) = func_00181500;
    result = fp_call4_00181500(r4, r5, r6, r7);
    return result;
}
}  // namespace g12

// 181a90 YS::TEST_PROGRESS::set_flag
namespace g13 {
void func_00181178(u32) asm("_ZN2YS8PROGRESS7SetFlagEi");
extern u8 save_data[] asm("save_data");

// Sets two story progress flags and fixes a few save data values (probably a debug or story skip helper).
void set_flag_impl(void* self, int) asm("_ZN2YS13TEST_PROGRESS8set_flagEi");
void set_flag_impl(void* self, int) {
    func_00181178(0x4848);
    func_00181178(0x4849);
    save_data[12] = 18;
    save_data[14] = 99;
    save_data[13] = 18;
}
}  // namespace g13
