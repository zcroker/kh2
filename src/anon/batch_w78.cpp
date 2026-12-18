/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 19 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Functions: ppp_cur_pobj, func_002a9d68, vsub, vadd, vnormalize, vlength, next, inRange,
 *   w78_assert, w78_scale and 1 more.
 */
#include "../common/types.h"
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct W78Mtx {
    W78Vec r[4];
    W78Mtx& operator=(const W78Mtx& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
};
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void vadd(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 vnormalize(W78Vec* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
static inline f32 vlength(const W78Vec* v) {
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
        : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}

// ---- c1
extern "C" {
u32 strlen(const u8*);  // strlen
u8* fde_read_uleb128(u8*, u64*);  // varint64_decode_c
u8* fde_read_sleb128(u8*, s64*);
u8* fde_read_encoded_value_with_base(u8, u32, u8*, u32*);
W78Vec* forward_sub24_to_133848(u32, s32, u32, u32);  // forward_sub24_to_133848
void func_0015cb78(void*, u32);
void func_00141c18(void*, u32, u32, u32, u32);
s32 dk__OctCollFile__intersectLine(void*, void*, void*, void*, s32);
struct W78VecC { f32 x,y,z,w; W78VecC(const W78VecC& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); } } __attribute__((aligned(16)));
void pointlight_calc_color(void*, W78VecC);
void copy_bytes_232_to_12(u8*, u8*, f32);  // copy_bytes_232_to_12
u8* func_001058e8(void);
f32 func_0017ce10(f32);
u32 table_word_indexed_by_3(u32, s32);  // table_word_indexed_by_3
void func_00138c10(u32, u32);
void func_00154408(u32, u32);
s32 func_001581d0(u32);
s32 func_002ba358(void);
void func_002ba390(void);
extern u8* dk_octree_ocl_file;
extern f32 dk_gauge_player_turn_step;
extern u32 D_0032b984;
extern u8 area_current[];

// Reads a CIE's augmentation data and returns its FDE pointer encoding.
s32 get_cie_encoding(u8* cie);  // 0x001009a0: definition moved into src/libgcc/unwind-dw2-fde.c

// 00134c00: moved to src/anon/unit_00134668.cpp

struct W78Ent { u8 b; u8 pad[15]; };
struct W78Hit { u8 pad[12]; u8* tbl; };
void* dk__Octree__getColorInfo(void* self, W78VecC* v);  // 0x00143860: definition moved into src/anon/unit_00142c90.cpp

static inline u8* next(u8* o, u8* c) { if (!c) return *(u8**)(o + 240); return *(u8**)(c + 236); }
struct W78Flag { u32 f, g; };
struct W78Grp { u32 a; f32 f; u8* ptr[214]; s32 n; u8 pad[12]; };
struct W78World { u8 pad[3168]; W78Grp grp[4]; };

struct W78Pair { u32 a, b; u32 c[19]; };
struct W78Loc { u32 a, b; s32 i; u32 n; };

// 00155758: moved to src/anon/unit_00153ea0.cpp
s32 gauge_player_calc_ring_params(s32 n, f32* a, s32* b, s32* c, s32* d, f32* ang);
}

void dk__GAUGE_PLAYER__setCure(u8* p) asm("_Z25dk__GAUGE_PLAYER__setCurejjjj");
// 001575c0: moved to src/anon/unit_00153ea0.cpp

// ---- c2
extern "C" {
u8* func_00102c80(void);
void to_1025f8(u32, void*);  // to_1025f8
void task_kill_group5(void);
void task_kill_group3(void);
void dk__Camera__createMultiCameraTask(void);
u8* func_00102c18(s32, u32, void*);
void TASK__kill(void*);
void func_00161d48(void);
void func_00161c88(void);
void func_00161de0(void);
union W78Any { u8* p; f32 f; u32 u; };
extern W78Any dk_camera_crossfade_task;

struct W78Snd { u32 x0; f32 f4; u32 x8, x12; s32 mode; };
struct W78Task { u32 x0; f32 f4; f32 f8; f32 inv; s32 mode; u8 pad[28]; W78Any fn; };

static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }

void YS__VM__ctor(void*, u32, u32, u32);
void stream_init_fields(void*, s32, u32, u32);  // stream_init_fields
void YS__VM__exec(void*, u32*);
void YS__VM__dtor(void*);
extern u32 D_0034d8a4;
extern u32 D_0034d8a0;

s32 YS__SHEET__is_mpdrive(u32);
u8* func_00177860(void*);
void YS__BTLOBJ__add_mp(void*, s32, s32);
void YS__BTLOBJ___OVR_add_hp(void*, s32, u32, u8);
// 00177c50: moved to src/yasui/libys/party.cpp
}

s32 func_00190180(u32*);
void YS__TARGET__get_pos(W78Vec*, u32*);  // vec4_from_arg
W78Vec* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void YS__OBJ__turn_to_dir(u8*, W78Vec*, f32);
extern "C" {
u32 YS__BTLOBJ___turn_to_target_range(u8* o, u32* tgt, f32 f) asm("_Z33YS__BTLOBJ___turn_to_target_rangejjjj");
}

extern "C" {
struct W78Range { u16 start; u16 end; };  // AnmatrRange in unit_00189d38_structs.hpp
static inline bool inRange(u8* p, f32 t) {
    bool r = false;
    if ((f32)((W78Range*)p)->start <= t) {
        if (((W78Range*)p)->end != 0xffff) { if (t < (f32)((W78Range*)p)->end) r = true; }
        else r = true;
    }
    return r;
}
typedef void (*W78Cb)(u8*, void*);
void YS__ANMATR__each_range(u8* tbl, W78Cb cb, void* arg, f32 t);  // 0x00189f20: definition moved into src/anon/unit_00189d38.cpp

struct W78Hdr { u32 a, b, c, d; };
struct W78St {
    W78Hdr h;
    W78Vec v1;
    u32 x20; u8 x24; f32 x28, x2c; u8 x30, x31;
    W78Vec v2;
    f32 x50;
};
void YS__NPC__rtn_action_set_reached(W78St*, s32);
void npc_rtn_action_reset(W78St*);
void YS__NPC__end_rtn_action(u8* p);  // 0x0018c150: definition moved into src/yasui/libys/npc.cpp
}

// ---- c3
extern "C" {
s32 YS__MESSAGE__is_control_code(u8*, s32);  // is_byte_lt25
u8* YS__MESSAGE__each(u8*);  // skip_control_codes
// 00192b80: moved to src/yasui/libys/message.cpp

struct W78Sub { u8 pad[24]; u8 kind; u8 p25; u16 id; u8 pad2[12]; };
struct W78Ent64 { u32 x0; W78Sub s; u8 pad[20]; };
struct W78List { u8 pad[4]; u16 n; u8 pad2[38]; W78Ent64 e[1]; };
s32 YS__OBJ__SearchBySerial(u16);
u8* func_00199938(W78Ent64*, void*);
void YS__FADE__start(u8*, f32, f32, f32);
void YS__UNIT_GROUP__appear_npc(u8* o);  // 0x0019b500: definition moved into src/anon/unit_00199688.cpp

extern u8 area_current[];
void YS__STDOBJ___OVR_initialize(u8*);
u32 func_0016c008(u8*, s32);
u8* YS__TREASURE__TABLE__Get(u8, u8, u32);
s32 YS__TREASURE__TABLE__IsTaken(u8*);
void YS__MOTION__start_2(u8*, s32, f32, f32);
void YS__TREASURE_BOX__set_opened(u8*);
void YS__TREASURE_BOX___OVR_initialize(u8* o);  // 0x001a86b8: definition moved into src/anon/unit_001a8618.cpp

s32 get_flag_bit0(u32);
u8* func_001a97b8(u32, s32);
u8* bar_find_nth(u8*, s32, s32);  // entry_array_find_nth
u32 YS__OBJDATA__get_kna(u8* o, s32 a, s32 b);  // 0x001a9458: definition moved into src/anon/unit_001a9130.cpp

u8* bar_find_named(u32, s32, s32, s32);  // find_entry16_by_half_word
#define W78_FOURCC(c) ((c)[0] | ((c)[1] << 8) | ((c)[2] << 16) | ((c)[3] << 24))

struct W78Five { u32 w[5]; };
struct W78Slot { u16 x0; u16 cnt; u8 pad[8]; W78Five v; u8 lvl; u8 pad2[3]; };
u32 YS__COMMAND_ELEM__Get(u32);
void YS__COMMAND_SLOT__set(W78Slot*, u32, u32, W78Five*, u32);
W78Slot* YS__PLAYER_COMMAND__force_override(u8* o, s32 idx, u32 key, W78Five* src, u32 arg, s32 lvl);  // 0x001bd418: definition moved into src/anon/unit_001bc568.cpp
}

// ---- c4
extern "C" {
u8 YS__SUMMON_TABLE__find_index(s32);
void func_001c8d80(void*, s32);
u8 YS__SUMMON__pick_random_genie_form(void);
u8* TASK_MANAGER__create_thread(u32, s32, s32, void*, s32);
void func_001c83f8(void);
void func_001c86e8(void);
void YS__SACRIFICE__start_for_friends(f32);
void YS__SUMMON__Start(void);
void YS__BATTLE_REPORT__IncrementSummonCount(u8);
extern u8 D_00351eb8;
extern u8 save_data[];
extern s32 summon_mode;
extern u32 ys_task_manager;
extern u8* ys_summon_appear_task;
// 0x1c8300: moved to src/yasui/libys/summon.cpp

void YS__PLAYER__ctor_b(u8*, u32, s32, u32, u32);
void func_00158a90(u8*);
extern u8 ys_nmplayer_vtable[];
struct W78V4 {
    f32 x, y, z, w;
    void set(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
};
struct W78Cam { W78V4 a; W78V4 b; f32 r0, r1, r2, r3; u32 z0, z1; };

void func_001d86a0(s32, s32);
void func_001d8820(s32, s32);
void YS__MOTION__start_2(u8*, s32, f32, f32);
void func_0017f5e0(u8*, s32, s32, f32, f32);

s32 YS__MISSION__IsNoExp(void);
u8* YS__FORM_LEVEL__GetSummonTable(void);
void func_001d7000(u8, u8*);
void YS__LEVELUP__ShowEffectDrive(u32);
extern u8 saveram_battle[];
extern u32 ys_player;
void YS__SUMMON_LEVEL__add_exp(s32 n);  // 0x001d6f28: definition moved into src/anon/unit_001d68e0.cpp

void printf(const char*, ...);  // device_vprintf_va
u8* ppp_counted_list_items(void*);  // ptr_add4
s32* ppp_counted_list_skip(u8*, s32);
void ppp_tex_load_image(u32, s32);
extern char str_ryj_assertion_failed[];
extern char str_assert_pchdpddata_nonnull[];
extern char str_assert_file_line[];
extern char str_part_mng_c[];
extern char str_assert_pchbuf_align16[];
// "RyjAssertion failed: %s\n" / "   File %s, Line %u\n" (partMng.c), then break.
static inline void w78_assert(const char* e, const char* f, s32 l) {
    printf(str_ryj_assertion_failed, e);  // device_vprintf_va
    printf(str_assert_file_line, f, l);  // device_vprintf_va
    asm volatile("break");
}
}

// ---- c5
extern "C" {
struct W78Prm {
    u16 x0;
    u16 flags;
    u8 rgba[4];
    u64 z8;
    u8* mtx;
    u32 tex;
    u8 b24;
    u32 x28;
    u8 pad[16];
};
extern u8* ppp_data_header;
extern u8* ppp_cur_pobj;
extern u32 ppp_model_packet_last;
u32 func_0021d048(u8*, W78Prm*, u32);

extern u8* volatile D_01d9e6e8v asm("ppp_cur_pobj");
void ppp_rot_matrix_xzy(u8*, u8*);
static inline void w78_scale(u8* v, u32 s) {
    asm volatile("qmtc2 %1, $vf9\n\tlqc2 $vf10, 0(%0)\n\tvmulx.xyz $vf10, $vf10, $vf9x\n\tsqc2 $vf10, 0(%0)" : : "r"(v), "r"(s) : "memory");
}

void sceVu0UnitMatrix(W78Vec*);  // vu_store_w_splat
void sceVu0MulMatrix(W78Vec*, void*, W78Vec*);
void sceVu0ScaleVector(u8*, u8*, f32);  // vec_scale_by_f12
void sceVu0ApplyMatrix(u8*, W78Vec*, u8*);
extern u8 ppp_camera_matrix[];
extern u8 ppp_proj_matrix[];
void pppRyjDrawDrawMatrixWorldFront(u8* o, u32 a1, u8* a2);  // 0x00200700: definition moved into src/anon/unit_00200578.cpp

void event_free_heap_buffers(void);
u32 sa__EVENT__getEventPriority(void);  // limit_15000_or_25000
u8* func_00102c80(void);
u8* func_00102788(u32, u32, u32, void*);
void sa__EVENT__event_file(void);
void sa__EVENT__event_ctrl(void);
void func_00228058(void);
void func_002280f8(void);
extern u8* sa_event_file_thread;
extern u8* sa_event_ctrl_thread;
extern u8* D_0035de38;
extern u32 sa_event_task_mgr;
extern u8 D_0035de27;
void sa__EVENT__event_task_create(u32 a);  // 0x00228150: definition moved into src/anon/unit_00224780.cpp

struct W78Alloc;
typedef u8* (*W78AllocFn)(W78Alloc*, s32, s32);
struct W78Alloc { W78AllocFn* vt; };
struct W78Item { void* vt; u8 p4[8]; u8 m1[12]; u8 m2[384]; };
extern u8* dk_obj2d_heap;
extern u8 sa_musical_gauge4_vtable[];
extern u8 dk_obj2d_vtable[];
extern u8 dk_sprite_vtable[];
void func_0031a838(u8*);
void func_00239700(u8*);
void sa__MUSICAL_GAUGE4__create(u8*);
void sa__MUSICAL_GAUGE4__init(void);  // 002289f0: moved to src/anon/unit_00228618.cpp (linked unit)
}

// ---- c6
extern "C" {
extern u8 sa_event_tt_voice_play;
extern char str_voice_tt_titlel_fmt[];
extern char str_voice_tt_titler_fmt[];
u32 sa__EVENT__getVoiceLanguage(void);
void sprintf(char*, const char*, ...);
s32 strncmp(const char*, const char*, s32);
void SOUND__voicePlay(u32, u32, s32, s32);
// Plays the title voice lines when the event name matches.
s32 sa__EVENT__isTTPacheVoicePlay(u8* o);  // 0x002325f0: definition moved into src/anon/unit_00231500.cpp

s32 sa__EVENT__checkStart(s16);
s32 func_00227ca8(void*);
s32 sa__EVENT__isJumpMode(s16);  // flag_query_by_index
u32 func_002bc238(s32);
void SOUND__destroySe(u32, s32);
extern s32 D_0035e35c;
extern u32 D_0035db60[];
struct W78Snd2 { s16 x0, x2, slot, kind; u8 name[4]; s16 id; };
void sa__EVENT__set_se_seq(W78Snd2* o);  // 0x00232c88: definition moved into src/anon/unit_00231500.cpp
}

void func_00106450(void*);
void func_00106420(void*);
void Tz__McSys__dtor(void*);
extern void* mcard_fname_buf;
extern void* mcard_dir_path;
extern void* mcard_save_buf;
extern void* m_card_info;
extern void* mcard_local_save_list;
extern u32 mcard_dir_entries;
extern void* D_0035eca0;
extern void* mcard_mcsys;
void Tz__MCard__End(void) asm("_Z14Tz__MCard__Endv");
void Tz__MCard__End(void);  // 0x00240000: definition moved into src/anon/unit_0023f5b8.cpp

extern "C" {
s32 func_00276c18(void);
u8* func_001d56c8(u8);
extern u32 D_0035edf4;
extern s32 ttpt_item_count0;
extern s32 ttpt_item_count1;
extern u8 D_003722e0[];
extern u8 D_003722e8[];
s32 ttpt_any_minigame_cleared(void);  // 0x0024e080: definition moved into src/anon/unit_0024cda8.cpp

u32 func_00257770(void);
s32 func_00287bc0(void);
s32 Tz__CmAbility__Cur2AbiltyType(void);  // check_state16_then_loop
void func_0028dac8(u32, s16);
s32 func_0028be58(u32);
void func_0028bdb8(u32);
s32 func_0028acc8(u32);
s32 func_0028acb8(u32);
void func_0028aa40(u32);
extern u32 camp_menu_scroll_bar;
extern u32 camp_menu_list_sel;
struct W78E6 { s16 a, b, c; };
extern W78E6 cm_ability_type_table[];
}

// ---- c7
extern "C" {
extern u8 lead_data_layfile;
u32 func_0023f948(void*, u32);
u32 func_0023f908(void*, u32);
void Tz__Layout__create(u32, u32, u32, u32, u32, u32);
void Tz__Layout__setNextNum(u32, u32);
void Tz__MenuUtil__CreateLay(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 x, u32 y, u32 z);  // 0028d7f0: moved to src/anon/unit_0028c878.cpp

void munnydraw_is_exist(u8*);
void dk__Sprite__create(u32, u32, u32, u32, s32, s32);
void func_00259020(u32, u32, u32, u32, u32, u16*, s32, s32);
void func_0028ff00(u8*);
struct W78Mot { u32 obj; u32 x4; s16 a8; s16 pad; s16 a12; s16 pad2; u16 a16; };

s32 Tz__JmTreasure__Cur2WorldId(s32);
s32 menu_mode_is_8_or_33(void);
s32 menu_mode_is_7_or_26(void);
void Tz__JmNewInfo__SetPuzzleInfoFlg(s32);
void Tz__JmNewInfo__SetTreasureFlg(s32);
void Tz__JmNewInfo__SetNaviFlg(s32);
void Tz__JmTreasure__UpdateList(void);
extern u8* jm_treasure_work;
struct W78Slot8 { u8 a, b, on, done; u8 pad[4]; };
struct W78Tbl { u8 pad[4096]; W78Slot8 e[1]; };
void Tz__JmTreasure__UpdateNewMark(void);  // 0x002a3aa8: definition moved into src/anon/unit_002a3648.cpp

u8* func_002a9d68(s32);
extern u8* jm_new_info_flags;
static inline u32 w78_bit(u32* bits, u32 i) { return bits[i >> 5] & (1 << (i & 31)); }

u8* YS__TREASURE__TABLE__Each(u8*);
s32 Tz__Jiminy__AreaWorld2JmWorld(u8);
void Tz__JmNewInfo__SetTreasureFlg(s32 id);  // 0x002ab728: definition moved into src/anon/unit_002a99c8.cpp

extern s32 jm_complete_done;
extern s32 jm_complete_total;
void Tz__JmComplete__CheckChara(void);
void Tz__JmComplete__CheckAnsem(void);
void Tz__JmComplete__CheckAlbum(void);
void Tz__JmComplete__CheckBattle(void);
void Tz__JmComplete__CheckQuest(void);
void Tz__JmComplete__CheckMiniGame(void);
void Tz__JmComplete__CheckTreasure(void);
void Tz__JmComplete__CheckNavi(void);
void Tz__JmComplete__CheckSynthesis(void);
void Tz__JmComplete__CheckPuzzle(void);
void Tz__JmComplete__CheckStory(void);
s32 Tz__JmComplete__isStoryComp(s32);
void Tz__JmComplete__CheckAll(void);  // 0x002acf48: definition moved into src/anon/unit_002a99c8.cpp
}

// ---- c8
extern "C" {
u8* func_00294000(s32);
s32 func_002943e8(u8*);
extern s32 jm_complete_total;
extern s32 jm_complete_done;
extern u8* jm_complete_flags;

u8* Tz__JmPuzzle__GetImageInfo(s32);  // list_entry_by_index_checked
u8* w78_9d68(void) asm("func_002a9d68");
s32 jmpuzzle_grid_index(s16, s16);
extern u8* jm_puzzle_work;
s32 Tz__JmPuzzle__GameSelCheck(u32 mask);  // 0x002b3c38: definition moved into src/anon/unit_002b3ac8.cpp

u32 se_bank_data_get_id(u32);
s32 se_bank_find_slot(u8*, u32);
void find_entry12_set_field(u8*, s32, u32);  // find_entry12_set_field
s32 se_bank_data_slot_count(u32);
void se_bank_reset_entry(u8*, s32);
void se_bank_clear_slot(u8*, s32);
}

extern W78Vec D_01e2bd20;
extern W78Vec D_01e2bd30;
extern W78Vec D_01e2bd40;
void dk__WM_LANDING__static_init_body(u32 a, u32 b) asm("_Z32dk__WM_LANDING__static_init_bodyjjjj");

// ---- c9
extern "C" {
f32 tanf(f32);
f32 fabsf(f32);  // fabsf
struct W78VecC2 {
    f32 x, y, z, w;
    W78VecC2& operator=(const W78VecC2& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
W78VecC2* Ti__MGOarashi__to_screen_ratio_pos(W78VecC2* out, u8* cam, W78VecC2* pos);  // 0x002d1d30: definition moved into src/anon/unit_002cf260.cpp

extern u32 ti_mini_game_current;
extern u8 D_00362380;
extern u8 D_00362388;
void func_0017f540(u8*, s32, f32, f32);
u32 func_002d1260(void);
void YS__OBJ__attach(u8*, u32, s32, s32);
void Ti__play_voice_rand(u8*, s32, void*, f32);
u8* func_002d1878(u32);
void Ti__IntervalVoice__start(u8*, u8*, s32, void*, f32, f32);

u8* YS__OBJ__Each(u8*);
s32 func_0019c768(u8*);
s32 func_0016a060(u8*);
void Ti__LFlag__set(u8*, s32, s32);
}
