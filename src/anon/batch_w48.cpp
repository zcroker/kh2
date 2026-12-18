/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 25 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Functions: next160, isOff253410, sub275.
 */
#include "../common/types.h"
typedef unsigned int u128 __attribute__((mode(TI)));

struct Vq {
    f32 x, y, z, w;
    Vq() {}
    Vq(const Vq& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

extern "C" {
s32 friend_get_global_3417d0(void);
f32 friend_get_global_3417c8(void);
f32 friend_get_global_3417cc(void);
s32 func_00111e38(s32);
void kn__ChickenLittle__update_lockon(s32);
u8* kn__getCamera(s32);  // buffer_get_by_index
void func_0016aef0(s32, f32*);
void dk__Sprite3D__setPos(void*, Vq);  // vec_copy_at416_if_diff
s32 dk_obj2d_is_registered(void*);
Vq YS__OBJ__get_dir(u32);
void func_0013fcd8(void*, Vq);
void kn__Camera__getPosition(void*, void*);  // vec_copy_at80_if_diff
void dk__OctCollFile__selectOcclusionFrustum(void*, void*, void*, void*, void*);
extern u8* dk_octree_draw_file;
extern u32 dk_octree_owa_file;
extern u8 dk_octree_wall_clip;

/* wrap a signed index into [0, n) and fetch that slot */
// 00135d00: moved to src/naka/libkn/obj_observer.cpp

void kn__ChickenLittle__exec_fps(s32 a);  // 0x0011b038: definition moved into src/anon/unit_0011a660.cpp

void dk__LockOn__setPos(u8* o, Vq* v);  // 0x0013e3b0: definition moved into src/anon/unit_0013dfb8.cpp

void dk__ObjCamera__getTargetYaw(u8* o);  // 0x0013fd10: definition moved into src/anon/unit_0013fca8.cpp

void dk__Octree__buildOcclusionFrustum(void);  // 0x00144060: definition moved into src/anon/unit_00142c90.cpp

s32 func_00150bc0(void*);
s32 func_00150be0(void*);
void func_00150b68(void*);
extern void* dk_information_window;
void dk__INFORMATION__closeInformationWindow(s32 id);  // 0x0014f5d0: definition moved into src/anon/unit_0014ecb8.cpp

extern u8* dk_bgobj_list;
void dk__BgObj__initMotionTime(u8*);
static inline u8* next160(u8* p) {
    if (!p) return dk_bgobj_list;
    return *(u8**)(p + 128);
}
// 00160f10: moved to src/harata/libdk/bgobj.cpp

struct S10 { u8 a; u8 b; s16 c[4]; };
extern S10 area_current;
extern S10 area_last_arrived;
void set_bit_in_table(s32, s32);
void YS__CA_SHIP__ArriveArea(S10*);
// 00178220: moved to src/yasui/libys/player.cpp

struct E1817 { s32 id; s32 a; s32 b; };
extern E1817 progress_id_flag_table[14];
// 001817f0: moved to src/yasui/libys/progress.cpp

s32 func_001c0cd8(void*);
s32 YS__OBJ__is_jump(void*);  // obj_is_enabled
// 001886d0: moved to src/anon/unit_00188550.cpp
s32 func_001886d0(u8* o);
}

f32* YS__PREF__Party(u32);
u32 YS__PREF__Player(u32);
void u_call4_00195858(u32 a0, u32 a1, u32, u32);  // 0x00195858: definition moved into src/anon/unit_00194790.cpp

extern "C" {
void YS__VM__Init(u32);
void* func_0016d080(u32, s32);
void func_0016cbc8(void*, s32, s32, s32);
void YS__VM__exec(void*, s32);
void YS__VM__dtor(void*);
void func_0016c7d8(void*);
void func_0016c770(void);
extern u32 D_0032b91c;
extern u32 ys_vmcommon_data;
void YS__VMCOMMON__NewGame(void);  // 0x00196198: definition moved into src/anon/unit_00195d00.cpp

u8* bar_find_named(void*, s32, s32, s32);  // find_entry16_by_half_word
// 00198738: moved to src/anon/unit_00197fe0.cpp

void func_0018f028(void*);
void YS__OBJ_ATTACK__clear(u8* o);  // 0x0019f9a8: definition moved into src/anon/unit_0019ee80.cpp

void YI__SEQUENCE__Control(u8*);
void YI__SEQUENCE__Draw(u8*);
// 001ac310: moved to src/anon/unit_001abb28.cpp

s32 func_00181550(s32);
s32 func_001b8958(s32);
void YS__WORLDFLAG__Set(s32);
extern s16 ys_worldflag_gumi_stage_flags[][2];
void YS__WORLDFLAG__ClearGumiStage(s32 i);  // 0x001b8e00: definition moved into src/anon/unit_001b87a0.cpp

void func_002ba2e8(s32, s32);
struct Obj1bd5b0 { u8 pad[2240]; u8** p; u8 pad2[2536 - 2244]; u8* q; };
void YS__PLAYER_COMMAND__open(Obj1bd5b0* o, s32 i, u8 flag);  // 0x001bd5b0: definition moved into src/anon/unit_001bc568.cpp

struct G32bb30 { u8 pad[13606]; u8 n; u8 pad2[14052 - 13607]; s32 total; u8 pad3[8]; u8 pad4[8]; u16 cur[4]; };
extern G32bb30 save_data;
u8* YS__COMMAND_ELEM__Get(u32);
u16 func_001a67b0(s32);
void YS__FIELD_COMMAND__InitShortcut(void);  // 0x001bdff0: definition moved into src/anon/unit_001bc568.cpp

void func_001bc778(void*);
u8* func_001bd570(void*, s32);
void YS__COMMAND_MENU__add(void*, u32, void*, u32);
void YS__PLAYER_COMMAND__make_override_menu(void* o, void* b);  // 0x001be890: definition moved into src/anon/unit_001bc568.cpp

u8* YS__FORM_LEVEL__find_entry(s32, s32);
/* sum of the 'count' fields of the first n-1 entries; the nops are the R5900 short-loop padding */
s32 YS__FORM_LEVEL__GetSummonExp(void);  // 0x001d5d20: definition moved into src/anon/unit_001d4f40.cpp

extern u8 ppp_box_corners[];
extern u8 ppp_part_matrix[];
void sceVu0ApplyMatrix(void*, void*, void*);
u8* ppp_transform_box_corners(u8* o);  // 0x001e3468: definition moved into src/anon/unit_001e0cb8.cpp



/* wait until VIF0/VIF1/GIF are idle and VU0 has stopped */
void hw_regs_setup(void);  // 0x001e7538: definition moved into src/anon/unit_001e0cb8.cpp

s32 sa__EVENT__checkStart(s32);
void* func_00227ca8(void*);
void screen_effect_start(void*, s32);
void screen_effect_stop(void);


f32 func_002f8ad0(f32, f32);
f32 func_0017ce10(f32);


struct E232 { s32 a; s32 b; s32 c; u8 pad[52]; };
union U232 { E232* p; s32 i; };
extern U232 sa_event_motion_ctrl_wk;
/* release the slot owned by id */
void sa__EVENT__clearMotionCtrlWk(s32 id);  // 0x00232db0: definition moved into src/anon/unit_00231500.cpp

extern void* ttmy_lay_msg;
extern u32 D_003723a0[];
void Tz__LayMsg__setMsg_2(void*, u32, s32);
void ttmy_set_msg_by_index(s32 i);  // 0x0024eff8: definition moved into src/anon/unit_0024e7e8.cpp

struct Obj253410 { u8 pad[37]; u8 active : 1; };
u8* func_0014aba8(void);
void func_00258b00(void*, s32);
void* campmenu_get_pause_sound_mode(s32);
void Tz__MenuSound__SetPause(void*);
void Tz__CampMenu__Start(s32, s32);
static inline u8 isOff253410(Obj253410* o) { return !o->active; }
void Tz__CampMenu__StartSelector(Obj253410* o, s32 a1);  // 0x00253410: definition moved into src/anon/unit_002530c8.cpp

struct E2538 { s32 a; s32 b; s32 c; u8* d; };
extern E2538 cmdata_entries[7];
extern u8 cmdata_buffer[];
extern s32 cmdata_used_size;
extern s32 cmdata_next_id;
void cmdata_release_from_index(s32 a);  // 0x00253888: definition moved into src/anon/unit_002530c8.cpp
}

extern "C" {
s32 GetMode287bc0(void) asm("_ZN2Tz8MenuBase7GetModeEv");
void* func_00256b68(s32);
void func_0028dac8(void*, s32);
s32 func_0028be58(void*);
void func_0028bdb8(void*);
extern void* camp_menu_scroll_bar;
void FadeOutCategory2621a0(void) asm("_ZN2Tz6CmItem15FadeOutCategoryEv");
void FadeOutCategory2621a0(void);  // 0x002621a0: definition moved into src/anon/unit_0025f6b8.cpp

extern u8* jiminy_main_frame;
s32 YS__MESSAGE__Get(s32);
struct S275 { u8 pad[408]; s32 v; };
static inline S275* sub275() { return (S275*)(jiminy_main_frame + 1308); }
void jiminy_frame_set_item3_text(s32 i);  // 0x00275f08: definition moved into src/anon/unit_002748a0.cpp

u8* func_00294000(s32);
u8 func_002941d8(u8*);
s32 Tz__JmInfo__GetStoryLog(s32 id);  // 0x00294208: definition moved into src/anon/unit_00292e60.cpp

struct E2953 { s8 id; u8 pad[15]; };
E2953* Tz__JmWorldSel__GetId2Info(s32 id);  // 0x002953c8: definition moved into src/anon/unit_00292e60.cpp

void Tz__JmAnsem__UpdateTopList(void*);
void Tz__JmAnsem__UpdateNewMark(void);
s32 func_0028b038(void*);
void Tz__ScrollBar__SetPos(void*, s32);
extern void* jiminy_list_sel;
extern void* jiminy_scroll_bar;
void Tz__JmAnsem__DrawUpdate(void* o, s32 msg);  // 0x002a0168: definition moved into src/anon/unit_0029f938.cpp

struct T2a1 { s16 a; s16 b; s16 c; };
extern T2a1 D_00374b60[2];
extern s8* jm_diagram_work;
void* func_002766d0(void);
void jmdiagram_fade_out_list(void);  // 0x002a1ec8: definition moved into src/anon/unit_002a1d38.cpp

extern u8* jm_puzzle_work;
s32 func_0023f900(void*);
void layfile_free_data(void*);
void func_00293d80(s32);
void Tz__JmPuzzle__LeaveAll(void);  // 0x002b2840: definition moved into src/anon/unit_002b1db8.cpp

s32 se_bank_data_get_id(s32);
void find_entry12_set_field(void*, s32, s32);  // find_entry12_set_field
void SE_BANK__getBackGroundBank(u8* o, s32 a1, s32 a2, s32* a3, s32* t0);  // 0x002bcbf0: definition moved into src/anon/unit_002bc978.cpp

struct VObj { s32 (**vt)(VObj*); };
s32 mgpooh_motion_off_action_time_ge_8(VObj* o, u8* b);  // 0x002df0d8: definition moved into src/anon/unit_002de3c8.cpp

Vq copy_vec4_result(u32, u32);
extern Vq D_01e2be20;
// 002e3b88: moved to src/anon/unit_002e2f08.cpp

void Ts__TARGET_SEARCHER__operator_call(u32, u32, const Vq&, const Vq&, s32, s32, s32);
void Ts__trap_target_seracher_search(u32* o);  // 0x002e7c18: definition moved into src/anon/unit_002e7b10.cpp

struct Bigint { void* next; s32 k; s32 maxwds; s32 sign; s32 wds; u32 x[1]; };
/* newlib __mcmp: compare two bigints */
s32 __mcmp(Bigint* a, Bigint* b);  // 0x00304468: definition moved into src/newlib/libc/mprec.c
}

// 002e76c8: moved to src/anon/unit_002e7658.cpp
