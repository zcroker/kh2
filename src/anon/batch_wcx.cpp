#include "../common/types.h"

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));

extern "C" {

void dk__Obj2D__DoubleSuicideOn(u8*);
void dk_sprite_set_parent(u8*, s32);
void func_0031ac78(u8*, s32);

// 00138748: reset the state block and run the two settle passes
void dk__Sprite__initWork(u8* p);  // 0x00138748: definition moved into src/anon/unit_00138480.cpp

void func_00138d60(u8*, s32, u32, u32, u32, u32, u32);
void func_00139620(u8*);
void YI__SEQUENCE__Init(u8*, u32, u32);
void func_0013ac60(u8*, u32, u32);

void dk__COMMAND_ONE__start(u8* p, u32 x, u32 y, u32 z, u32 w, u32 v, u32 u);  // 0x0013aa78: definition moved into src/anon/unit_0013a8b8.cpp

s32 dk__COMMAND_DRAW__updateBGSkip(void);
void dk__Obj2D__setPauseGroup(s32);
void dk__Obj2D__localHideByOwner(s32);
void dk__Obj2D__resetPauseGroup(s32);
void dk__Obj2D__localShowGroup(s32);
void command_draw_global_set_f2b0(f32);
f32 mul_float684_692(u8*);  // mul_float684_692
void func_00138d48(u8*, f32, f32, f32, f32);

void dk__COMMAND_DRAW__drawBG(u8* p);  // 0x0013d3f8: definition moved into src/anon/unit_0013a8b8.cpp

f32 fabsf(f32);  // fabsf
void obj_clamp_min(u8*);
void obj_clamp_max(u8*);

// 00140150: step the value at +72 towards the target at +200
void dk__ObjCamera__stepRadiusHalfToDefault(u8* p, f32 x);  // 0x00140150: definition moved into src/anon/unit_0013fca8.cpp

s32 dk__Exp__getSeqNumber(void*, u32, s32*);
void func_00239c38(void*, s32);
s32 func_0023aa98(void*);
extern u8 D_0034a5e8[];
struct E344 { u8 d[344]; };
struct S151 { u8 pad[456]; E344 e[7]; s32 arr[7]; u32 key; s32 n; };

// 00151d48: load up to 7 entries and keep a running total of their sizes
void dk__GET_MUNNY__initNumber(S151* p);  // 0x00151d48: definition moved into src/anon/unit_0014ecb8.cpp

extern void* D_0034aaa8;
extern void* D_0034aaa4;
extern void* D_0034aa9c;
extern void* D_0034aaa0;
typedef void (*VFn)(void*);
#define VDEL(o) if (o) { (*(VFn*)(*(u8**)o + 16))(o); o = 0; }
void dk__BILLBOARD__exit(void*) asm("_Z19dk__BILLBOARD__exitPv");
// 0015b100: destroy the four global singletons
void dk__BILLBOARD__exit(void*);  // 0x0015b100: definition moved into src/anon/unit_0015b100.cpp

extern u8 D_0034af40[];
extern u8 D_0034b0e0[];
void func_002361a0(u8*);
void func_00239700(u8*);
void func_00239870(u8*);
void func_002361d0(u8*);
void unit_0015d440__static_init_and_destroy(u32, u32, u32, u32) asm("_Z38unit_0015d440__static_init_and_destroyjjjj");
// 0015d730: static initialiser, now made by gcc in src/anon/unit_0015d440.cpp

extern u8 ys_savepoint_vtable[];
extern u8 area_current[];
void YS__STDOBJ__STDOBJ_base(u8*, u32, s32, u32);
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32);
s32 func_0016a020(u8*);
s32 YS__WORLDPOINT__AreaToNum(u8, u8);
void worldpoint_set_flag(s32);

void YS__SAVEPOINT__ctor_base(u8* p, u32 a, u32 b);  // 0x00195e28: definition moved into src/anon/unit_00195d00.cpp

extern u8 D_00350e8c;
extern u32 ys_status_flags;
s32 func_0019c590(void);
s32 func_0019c768(u8*);
s32 func_002be5f8(void);

s32 func_0019c650(u8* p);  // 0x0019c650: definition moved into src/anon/unit_0019ba60.cpp

u8* func_001ba158(void);
s32 YS__OBJ__is_exist(u8*);

// 001a2200: scale a count by the party size (divide when the flag is set)
s32 YS__SHEET__adjust_lose_count(u8* p, s32 n);  // 0x001a2200: definition moved into src/anon/unit_0019fb70.cpp

struct Rd { u32 a; u32 obj; u32 buf; u32 size; u32 e; };
extern Rd D_00350cb0;
extern u8 D_00350ca8[];
s32 sceCdDiskReady(s32);
s32 sceCdRead(u32, u32, u32, u8*);
void to_306698_arg10(void);  // to_306698_arg10

// 001ae8d8: record a read request and retry until the drive accepts it
void idx_read_async(u8* p, u32 buf, u32 size, u32 a, u32 e);  // 0x001ae8d8: definition moved into src/anon/unit_001ada38.cpp

V4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
f32 YS__OBJ__get_shadow_height(u8*);

s32 YS__ACTION_CARPETJUMP__CheckLand(u8* p, f32* q);  // 0x001b2d10: definition moved into src/anon/unit_001b2780.cpp

struct Bits { u32 a, b; u64 on; u64 off; };
extern u8* D_01d49978;
extern u8 D_00321058[];
Bits* bsearch(u32, u8*, u32, s32, u8*);
void func_0015ee90(s32);
void func_0015ee10(s32);

void YS__DARKNESS__Set(u32 a0);  // 0x001c8ec0: definition moved into src/anon/unit_001c8e80.cpp

struct B32 { f32 a, y, c; u32 d; V4 pos; };
struct It { u8* cur; u8 pad[28]; };
void func_00190128(It*);
u8* YS__TARGET__each(It*, u8*);
void YS__CHOOSE_ATTACK__check_collision(u32, B32*, s32);
void YS__COLLISION__set(B32*, u8*, u8*);

// 001cddb8: moved to src/anon/unit_001cd660.cpp
void YS__CHOOSE_ATTACK__check_enemy(u32 a);

void YS__MISSION2D__send_signal(u8*, s32);
void func_001d17b0(u8*, s32);

// 001d1da0: clamp the gauge value to [0, max], firing the empty/full events
void YS__MISSION_GAUGE__set(u8* p, f32 x);  // 0x001d1da0: definition moved into src/anon/unit_001d14e0.cpp

extern u8* mumi_top_sel;
extern s8 D_0035ed69;
extern u8* D_0035ed64;
s32 func_002891e8(u8*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32);
void Tz__SubMenu__SetNew(s32, s32);

void mumi_mark_current_seen(void);  // 0x002493c8: definition moved into src/anon/unit_00247ff0.cpp

extern u8* ttpt_top_sel;
extern u8* ttpt_sel;
s32 func_002892f8(u8*);
s32 func_0028acc8(u8*);
void select_clear_items(u8*);

void ttpt_clear_select_items(void);  // 0x0024dea8: definition moved into src/anon/unit_0024cda8.cpp

}

extern "C" {

u8* func_00294000(s32);
s32 func_00276c18(void);
struct Ent16 { u16 id; u8 pad[14]; };
s32 Tz__JmQuest__GetQuestStat(Ent16*);

// 002a9b88: is there a matching table-8 entry (id < 0 = any) that accepts?
s32 Tz__JmQuest__isEnable(s32 id);  // 0x002a9b88: definition moved into src/anon/unit_002a99c8.cpp

// Tz::CmSLBase::GetCurrentListItem: release every live item in the 3x4 slot grid
extern u8* D_0035f690[3][4];
void CmSLBase_GetCurrentListItem(void) asm("_ZN2Tz8CmSLBase18GetCurrentListItemEv");
void CmSLBase_GetCurrentListItem(void);  // 0x002b5a50: definition moved into src/anon/unit_002b3ac8.cpp

f32 kn__vrandf(f32);
s32 kn__vrand(s32);  // int_to_float_scaled
typedef void (*Fn84)(u8*, s32, s32);

// 002e7568: with probability x pick a random entry of the table and apply it
s32 Ti__play_voice_rand(u8* obj, s32 n, u8* tbl, f32 x);  // 0x002e7568: definition moved into src/anon/unit_002e5f70.cpp

u32 skateboard_get_field_23c(u8*);
s32 func_001c0cd8(u32);
void YS__MOTION__start_2(u8*, s32, f32, f32);
s32 YS__OBJ__is_jump(u8*);  // obj_is_enabled
void YS__OBJ__prepare_jump_height(u8*, s32, f32);
void func_0016bd60(u8*, s32);

// 002eb3b8: moved to src/anon/unit_002eaf38.cpp

}

extern "C" {
// 002ffc50: newlib __sbprintf: print through an unbuffered stream via a stack buffer
struct SFile {
    u8* p; s32 r; s32 w; u16 flags; s16 file; u8* base; s32 size; s32 lbfsize;
    void* cookie; void* read; void* write; void* seek; void* close;
    u8 pad[36]; void* data; u8 pad2[8];
};
s32 vfprintf(SFile*, const char*, void*);  // fprintf_stream_va
s32 fflush(SFile*);
s32 __sbprintf(SFile* fp, const char* fmt, void* ap);  // 0x002ffc50: definition moved into src/newlib/libc/vfprintf.c
}

extern "C" {
// 0031f820 / 0031c518: destructors (member arrays destroyed back to front)
extern u8 ys_window_base_vtable[];
extern u8 yi_win_seq_vtable[];
void func_00239870(u8*);
void YI__SEQUENCE__dtor_base(u8*);  // set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*);
void func_00105110(u8*);
void YS__WINDOW_CHECK__dtor_delete(u8* p);  // 0x0031f820: definition moved into src/anon/unit_0031f2f8.cpp
extern u8 dk_mission_gauge_vtable[];
extern u8 dk_sprite_image_vtable[];
extern u8 dk_obj2d_vtable[];
extern u32 dk_obj2d_heap;
void func_002361d0(u8*);
typedef void (*FreeFn)(u8*, u8*);
void dk__MISSION_GAUGE__dtor_delete(u8* p);  // 0x0031c518: definition moved into src/anon/unit_0031b9e0.cpp
}

extern "C" {
// 0016d760: pos += normalize(dir) * speed * dt (VU0 macro code, hand-written asm)
extern f32 dk_vsync_func_frame_time;
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
static inline void VScale(V4* d, V4* s, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void VAdd(V4* d, V4* a, V4* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
struct Mv { V4* pos; V4* dir; f32 speed; };
// 0016d760: moved to src/anon/unit_0016d2e0.cpp
}
namespace w70_p {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
struct M4 { V4 r[4]; };
extern M4 D_003478f0;
static inline void VCp(V4* d, V4* s) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory"); }

typedef void (*Fn52)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel

void dk__Sprite__draw(u8*);
void dk__SpriteMessage__drawMessage(u8*);
extern s32 D_0034805c;
void func_0023a9c0(u8*, s32*, s32*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void YI__SEQUENCE__Draw(u8*);

extern u8* dk_command_draw_instance;
extern u32 D_00348050;
struct P2 { u32 a, b; };
extern P2 D_00348578;
void func_0013b348(s32);
void func_00138698(u32, u32);
void command_draw_global_reset(void);
u8* get_global_358050(void);  // get_global_358050
void dk__Sprite__initSqd(u8*, u32, u8*, u32);
void command_draw_global_set_f2b0(f32);
void dk__COMMAND_DRAW__setCommandImage(u32 a, u32 b);  // 0x0013d6b0: definition moved into src/anon/unit_0013a8b8.cpp

void sceVu0ApplyMatrix(f32*);

extern u8* D_00348808;
void func_00141c18(u8*, s32, s32, s32, s32);
s32 dk__OctCollFile__intersectLine(u8*, u32, u32, u16*, s32);

void dk__Aabbox__setMerge(f32* d, f32* a, f32* b) asm("_Z20dk__Aabbox__setMergePv");

void gif_dma_send_sync(u8*);

s32 dk__Exp__getSeqNumber(void*, u32, s32*);
void func_00239c38(void*, s32);
s32 func_0023aa98(void*);
extern u8 D_0034a630[];
struct E344 { u8 d[344]; };
struct S151 { u8 pad[456]; E344 e[7]; s32 arr[7]; u32 key; s32 n; };
void dk__NEXT_EXP__initNumber(S151* p);  // 0x00152120: definition moved into src/anon/unit_0014ecb8.cpp
}

}
namespace w70_q {
extern "C" {
typedef void (*Fn52)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel
void kn__ModelMulti__setDisplayFlag(u8* p, s32 base, u32 c);  // 0x001241b8: definition moved into src/anon/unit_00123990.cpp
void dk__Sprite__draw(u8*);
void dk__SpriteMessage__drawMessage(u8*);
extern s32 D_0034805c;
void func_0023a9c0(u8*, s32*, s32*);
s32 func_0023aa18(u8*);
s32 func_0023aa38(u8*);
void YI__SEQUENCE__Draw(u8*);
union FI { f32 f; s32 i; s16 h; };
void sceVu0ApplyMatrix(FI*);
void dk__Ft4Base__calcRot(u8* p, u32, FI* v, s32* ox, s32* oy);  // 0x0013ea50: definition moved into src/anon/unit_0013dfb8.cpp
static inline f32 Mn(f32 a, f32 b) { return a < b ? a : b; }
static inline f32 Mx(f32 a, f32 b) { return b < a ? a : b; }
}

}
namespace w70_r {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef u8* (*AllocFn)(u8*, s32, void*);
extern u8* D_0032b91c;
void obj_init_name_string(u8*, s32, u32);  // obj_init_name_string

extern u8 area_current;
u8* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void YS__PRIZE_CA__InitAppear(u8*, u8);

extern u8* ys_cache_buff_list;
s32 strcmp(u8*, u32);  // strcmp
static inline u8* NextA(u8* n) { if (!n) return ys_cache_buff_list; return *(u8**)(n + 60); }
u8* YS__CACHE_BUFF__SearchByName(u32, u32, u32, u32) asm("_Z28YS__CACHE_BUFF__SearchByNamejjjj");
u8* YS__CACHE_BUFF__SearchByName(u32 name, u32 id, u32, u32);  // 0x00170240: definition moved into src/anon/unit_0016e8f8.cpp

struct E12 { u32 a; u32 flags; u32 c; };
extern E12 D_01c60588[];
extern s32 D_0034ed00;
void YS__UNIT__ExecTask(void);
void func_00102c18(s32, s32, void (*)(void));
void func_00182940(E12*);

V4* func_0016c028v(u8*) asm("YS__OBJ__get_pos");
void func_0018b008(u8*, V4*, u32, V4*);

extern u8 ys_savepoint_vtable[];
extern u8 D_0032bae0a[] asm("area_current");
void YS__STDOBJ__STDOBJ_base(u8*, u32, s32, u32);
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32);
s32 func_0016a020(u8*);
s32 YS__WORLDPOINT__AreaToNum(u8, u8);
void worldpoint_set_flag(s32);
void YS__SAVEPOINT__SAVEPOINT(u8* p, u32 a, u32 b);  // 0x00195ed8: definition moved into src/anon/unit_00195d00.cpp

f32 func_0017ce10(f32);
u8* YS__OBJENTRY__Appear(u32, u32, f32);
s32 YS__UNIT_GROUP__get_level_cost(u8*);
void YS__HISTORY__set(u8*, u16);
extern u8 D_0034f250[];
typedef void (*Fn56)(u8*, u32, u8*);
u8* YS__UNIT_DATA_OBJ__appear(u8* p, u32 a, u32 b);  // 0x00199890: definition moved into src/anon/unit_00199688.cpp

void lockon_release_libra(u8*);
u32* func_00177860(u8*);
s32 YS__OBJ__is_exist(u8*);
u32 gauge_enemy_set_hp(u32, u32);

struct S20 { u32 w[5]; };
struct Job { u32 b; S20 s; };
extern Job D_01c6cb78;
u32 libretto_slot_alloc(u32, u32);
u8* FIELD__CreateThread(s32, s32, u32, s32);
// 001a6dd8: moved to src/anon/unit_001a6a10.cpp
}

}
namespace w70_s2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef u8* (*AllocFn)(u8*, s32, void*);
extern u8* D_0032b91c;
void obj_init_name_string(u8*, s32, u32);  // obj_init_name_string
// 00168410: moved to src/yasui/libys/file.cpp
struct E12 { u32 a; u32 flags; u32 c; };
extern E12 D_01c60588[];
extern s32 D_0034ed00;
void YS__UNIT__ExecTask(void);
void func_00102c18(s32, s32, void (*)(void));
void func_00182940(E12*);
// 00182b18: moved to src/anon/unit_00182780.cpp
struct B32 { f32 a, y, c; u32 d; V4 pos; };
void lockon_release_libra(u8*);
u32* func_00177860(u8*);
s32 YS__OBJ__is_exist(u8*);
u32 gauge_enemy_set_hp(u32, u32);
}

}
namespace w70_u {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
extern u8 D_0036da70[];
s32 func_001883d8(u8*, u8*);
void func_001880b0(u8*, u8*);
struct Tmp48 { u8 d[16]; };
void ys_obj_get_aim_pos(Tmp48*, u8*);
void YS__PIERROT__AddExp(u8*, u32, Tmp48*);
void func_0016be00(u8*, u16);
void YS__BTLOBJ___OVR__dead(u8*);
void YS__PIERROT___OVR__dead(u8* p);  // 0x001b40e0: definition moved into src/anon/unit_001b2780.cpp

extern u8* ys_obj_list;
static inline u8* NextB(u8* n) { if (!n) return ys_obj_list; return *(u8**)(n + 2228); }
typedef s32 (*Fn60)(u8*);
void YS__OBJ__Show(s32 lv);  // 0x001b9f80: definition moved into src/anon/unit_001b9880.cpp

extern u8* D_01d5ba20;
extern f32 dk_vsync_func_frame_time;
static inline u8* NextC(u8* n) { if (!n) return D_01d5ba20; return *(u8**)(n + 48); }
void YS__VACUUM__add_movement(u8*, V4*, u32);
// 001d3ac0: moved to src/anon/unit_001d35e0.cpp

struct E8 { u16 id; u8 v[3]; u8 pad; u16 res; };
extern E8 D_0036e568[4];
s32 func_00181500(u16);
u32 YS__CA_SHIP__lookup_area(u32, u32, u32, u32) asm("_Z24YS__CA_SHIP__lookup_areajjjj");
u32 YS__CA_SHIP__lookup_area(u32 a, u32 b, u32, u32);  // 0x001d52c0: definition moved into src/anon/unit_001d4f40.cpp

u8* bar_find_nth(u32, s32, u8);  // entry_array_find_nth
void YS__IMAGE_DATA__set_by_bar(u32*, u32, s32);
union UH { u32 w; u16 h; };

typedef void (*VF0)(u8*, u8);
typedef void (*VF5)(u8*, u32, u32, u32);
void func_001d5370b(u8*, u32, s32) asm("YS__IMAGE_DATA__set_by_bar");
void func_001d16e8(u8*, u8, s32);
void YS__MISSION__init_mission2d(u32, u32, u32, u32) asm("_Z27YS__MISSION__init_mission2djjjj");

extern u32 rand_state;
u64 __udivdi3(u64, u64);

extern u8* D_0035dcf0;
s32 strcmp(u8*, u32);  // strcmp
}

}
namespace w70_w {
extern "C" {
typedef void (*VF0)(u8*, u8);
typedef void (*VF5)(u8*, u32, u32, u32);
void func_001d5370b(u8*, u32, s32) asm("YS__IMAGE_DATA__set_by_bar");
void func_001d16e8(u8*, u8, s32);
struct Ow { u8 pad[72]; u32 k; u8 pad2[600]; u8* arr[9]; s32 n; };
void YS__MISSION__init_mission2d(u32, u32, u32, u32) asm("_Z27YS__MISSION__init_mission2djjjj");
void YS__MISSION__init_mission2d(u32 a, u32 b, u32 c, u32);  // 0x001d8190: definition moved into src/anon/unit_001d7458.cpp
extern u8* D_0035dcf0;
s32 strcmp(u8*, u32);  // strcmp
struct E84 { s32 id; u32 used; u8 pad[40]; u8 name[36]; };
extern E84* D_0035dcf0b asm("D_0035dcf0");
E84* sa__EVENT__get_read_wk_by_name(u32 name, s32 id);  // 0x00227a60: definition moved into src/anon/unit_00224780.cpp
}

}
namespace w70_x {
extern "C" {
void YS__SIGNAL__Call(s32, s32);
void sa__MUSICAL__result(s32);
u32 sa__EVENT__getEventPriority(void);  // limit_15000_or_25000
void sa__mu060Task(void);
u8* func_00102c18(s32, u32, void (*)(void));
void sa__EVENT__callTag(s32 a);  // 0022c8f8: moved to src/sasa/event_layout.cpp (linked unit)

struct E40 { u32 a; u32 b; u8* o; u8 pad[28]; };
extern E40* volatile sa_event_entry_pool;
void YS__OBJ__is_valid(u8*);  // list_contains_ptr
void sa__EVENT__clearMotionCtrlWk(u32);
typedef void (*VFn)(u8*);

extern u8* trte_top_sel;
extern s8 D_0035ed9c;
extern u8* D_0035ed8c;
s32 func_002891e8(u8*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32);
void Tz__SubMenu__SetNew(s32, s32);
void trte_mark_current_seen(void);  // 0x0024b0e8: definition moved into src/anon/unit_00249ef0.cpp

extern u8* lmmu_top_sel;
extern u8* lmmu_sel;
s32 func_002892f8(u8*);
s32 func_0028acc8(u8*);
void select_clear_items(u8*);
void lmmu_clear_select_items(void);  // 0x00250698: definition moved into src/anon/unit_0024fbd0.cpp

extern u8* camp_menu_list_sel;
extern u8* camp_menu_confirm_sel;
u32 Tz__Select__GetSelectDisable(u8*);
void func_0028b1b0(u8*, u32);
s32 test_bit_field32(u8*, s32);  // test_bit_field32
void Tz__Select__SetCurrent(u8*, s32, s32, s32, s32);
void func_00287cc0(s32);
void cmparty_update_help_mess(void);
void Tz__CmParty__Setup2ndSel(void);  // 0x0026c760: definition moved into src/anon/unit_0026c450.cpp

// Tz::Jiminy::Init
extern u8* cm_top_party_info;
s32 func_00257070(s32);
s32 func_00281100(u8*);
void func_00257050(s32, s32, s32);
u32 func_00281140(u8*, s32);
void func_0028fb68(s32, u32);
s32 Jiminy_Init(u8, u8) asm("_ZN2Tz6Jiminy4InitEv");
s32 Jiminy_Init(u8 fwd, u8 apply);  // 0x00273de0: definition moved into src/anon/unit_00271e08.cpp

u32 func_0013a1d8(void);
u32* func_001063f0(s32, u32);
void func_00239700(u8*);
}

}
namespace w70_y {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
union GP { s16* p; s16 h; };
extern GP D_0035f4e8;
extern GP D_0035f4ec;
u32 func_00103570(void);
s16* func_001063f0(s32, u32);
void Tz__ChgWeapon__ResetPause(void);
void Tz__ChgWeapon__Init(void);  // 0x00293240: definition moved into src/anon/unit_00292e60.cpp

u32 func_00287bc0(void);
void Tz__Jiminy__GetMainFrameLRMode(u32, s32*, s32*);
s8* func_00276568(void);
s32 Tz__JmCollection__Cur2SelNum(s32);
s32 Tz__JmCollection__SelCheck(s32 a);  // 0x0029a780: definition moved into src/anon/unit_00299920.cpp

u8* func_00294000(s32);
extern u32* jm_new_info_flags;
s32 Tz__JmNewInfo__isCharaNew(s32 id);  // 0x002a9e98: definition moved into src/anon/unit_002a99c8.cpp

struct D8 { u32 a, b; };
extern D8 D_01e2a5e8;
extern D8 D_01e2a5f0;
struct T32 { u8 pad[1024]; s32 v[32]; s32 n; };
extern T32 D_01e2a5f8;
void wtarget_002bafb0(u32, u32, u32, u32) asm("_Z16wtarget_002bafb0jjjj");
// 002bafb0: static initialiser, now made by gcc in src/anon/unit_002bac78.cpp

s32 func_00197920(u8*);
void Ti__MG_EHSidecar__play_path(u8*, s32, u8);
void Ti__MG_EHSidecar__update_path_matrix(u8*);
extern V4 D_00362e70;
extern u8* ys_player;
void func_0016ace0(u8*, V4*);
void Ti__MG_EHSidecar__exec(u32, u32, u32, u32) asm("_Z22Ti__MG_EHSidecar__execjjjj");
// 002e2440: moved to src/anon/unit_002e1908.cpp

u8* YS__OBJ__Each(u8*);
s32 YS__OBJ__is_stop(u32);
void YS__OBJ__stop(u8*, u32, f32);
void Ts__trap_obj_rc_stop_all(u8* p);  // 0x002e8400: definition moved into src/anon/unit_002e7b10.cpp

s32* __gthread_get_ee_key_use(void);  // get_data_369928
s32 DIntr(void);
void EIntr(void);  // ee_intr_get_enable
s32 eh_globals_gthread_key_create(s32* out, s32 flag);  // 0x00316c68: definition moved into src/libsupc++/eh_globals.cpp
}

}
namespace w70_z {
extern "C" {
s32 sa__MUSICAL__getScore(u8*);  // get_global_36dac4
void YI__SEQUENCE__SetScaleY(u8*, f32);  // obj_set_float312_and_flags
static inline f32 Clamp(f32 v, f32 lo, f32 hi) { return v < lo ? lo : (hi < v ? hi : v); }
f32 hermite_key_interp(f32* a, f32* b, f32 x);  // 0028f1e0: moved to src/anon/unit_0028f1e0.cpp
}
extern "C" {
}

}
namespace w70_a2 {
extern "C" {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[];
extern u8 yi_win_seq_vtable[];
void func_00239870(u8*);
void YI__SEQUENCE__dtor_base(u8*);  // set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*);
void func_00105110(u8*);
// same shape as 0031f820
void YS__WINDOW_BASE__dtor_delete(u8* p);  // 0x0031fa18: definition moved into src/anon/unit_0031f2f8.cpp
f32 kn__FriendPersonality__getMagicRatio(u32);
f32 kn__Friend__getFRand(void);  // cvt_20001_scaled
void kn_friend_roll_magic_flag(u8* p);  // 0x001111c8: definition moved into src/anon/unit_00110b00.cpp
}

}
namespace w71_b1 {
extern "C" {
void TASK_MANAGER__removeTask(u8*, u8*);
void TASK_MANAGER__killTasks(u32, u32, u32, u32) asm("_Z23TASK_MANAGER__killTasksjjjj");
typedef void (*Fn60)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel
void kn__ModelMulti__showPart(u8* p, s32 base, u32 c);  // 0x00124278: definition moved into src/anon/unit_00123990.cpp
f32* kn__UVScrollWork__getChunkData(u8*);
f32 fabsf(f32);  // fabsf
void obj_clamp_min(u8*);
void obj_clamp_max(u8*);
void dk__ObjCamera__stepRadiusToDefaultLock(u8* p, f32 x);  // 0x001400b0: definition moved into src/anon/unit_0013fca8.cpp
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Seg { V4 a, b; };
void func_00144490(Seg*, f32, f32, f32, f32, f32, f32);
void zero_6_halfwords(Seg*);  // zero_6_halfwords
u32 vtable_get12(u8*);  // vtable_get12
void aabbox_quantize(Seg*, Seg*, u32);
void func_00141c18(u8*, s32, s32, s32, s32);
void dk__OctCollFile__selectPolygon(u8*, s32, Seg*, u16*, s32);
static inline u8* NextK(u8* n, u8* c) { if (!c) return *(u8**)(n + 240); return *(u8**)(c + 236); }
struct S10 { u8 a, b, c; u16 d, e, f; };
void YS__SIGNAL__Call(s32, s32);
u8* func_001058e8(void);
u8 area_pair_lookup(s32);
void AREA__MapJump(S10*, u32, s32, s32, s32);
void YI__SEQUENCE__SetScaleY(u8*, f32);  // obj_set_float312_and_flags
void func_00138c68(u8*, s32, s32);
// 00155ab0: moved to src/anon/unit_00153ea0.cpp
void gauge_player_set_bar_scale(u8* p, s32 v, s32 i);
}

}
namespace w71_b3 {
extern "C" {
void TASK_MANAGER__removeTask(u8*, u8*);
void TASK_MANAGER__killTasks(u32, u32, u32, u32) asm("_Z23TASK_MANAGER__killTasksjjjj");
f32* kn__UVScrollWork__getChunkData(u8*);
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Seg { V4 a, b; };
void func_00144490(Seg*, f32, f32, f32, f32, f32, f32);
void zero_6_halfwords(V4*);  // zero_6_halfwords
u32 vtable_get12(u8*);  // vtable_get12
void aabbox_quantize(V4*, Seg*, u32);
void func_00141c18(u8*, s32, s32, s32, s32);
void dk__OctCollFile__selectPolygon(u8*, s32, V4*, u16*, s32);
u16 dk__OctCollFile__selectDownAllPolygon(u8* o, u8* p);  // 0x00142848: definition moved into src/anon/unit_00141458.cpp
void dk__Aabbox__generateVertex8(f32* b, f32* v);  // 0x00144b38: definition moved into src/anon/unit_00144450.cpp
static inline u8* NextK(u8* n, u8* c) { if (!c) return *(u8**)(n + 240); return *(u8**)(c + 236); }
void dk__OctDrawFile__drawShadowObject(u32 ctx, u8* n, u8** out, s32* cnt);  // 0x00148e40: definition moved into src/anon/unit_00148c50.cpp
struct S10 { u8 a, b, c; u16 d, e, f; };
void YS__SIGNAL__Call(s32, s32);
u8* func_001058e8(void);
u8 area_pair_lookup(s32);
void AREA__MapJump(S10*, u32, s32, s32, s32);
void dk__Field__WorldMapStart(s32 a, u32 b);  // 00149fe0: moved to src/anon/unit_00149fa8.cpp
}

}
namespace w71_b4 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
struct B32 { f32 a, y, c; u32 d; V4 pos; };
u8* YS__OBJ__Each(u8*);
u32 func_0016bba8(u8*, s32, u32);
void YS__COLLISION__set(B32*, u8*, u32);
extern u8* ys_cache_buff_list;
extern u32 D_0034dcb0;
void YS__CACHE_BUFF__remove_header(u8*, s32);
void YS__CACHE_BUFF__HEADER__flush(u8*);
void YS__CACHE_BUFF__flush_all(void);  // 0x001707d8: definition moved into src/anon/unit_0016e8f8.cpp
s32 strcmp(u8*, u32);  // strcmp
static inline u8* NextA(u8* n) { if (!n) return ys_cache_buff_list; return *(u8**)(n + 60); }
u8* npc_find_colliding_obj(u8*, s32);
u32 YS__NPC__check_friendship(u8*, u8*);
// YS::STDOBJ::hook_command_image
extern s8 D_0036d0c8[4];
u8* bar_find_named(u32, s32, u32, s32);  // find_entry16_by_half_word
void dk__COMMAND_DRAW__setCommandImage(u32, u32);
static inline u32 Key4(s8* k) { return k[0] | k[3] << 24 | (k[2] << 16 | k[1] << 8); }
void STDOBJ_hook_command_image(u8*) asm("_ZN2YS6STDOBJ18hook_command_imageEv");
typedef s32 (*Fn8)(u8*, u32);
static inline u8* NextR(u8* p, u8* n) { if (!n) return *(u8**)(p + 12); return *(u8**)(n + 96); }
struct E56 { u32 a; u32 b; u8 pad[4]; u32 c; u32 d; u8 pad2[36]; };
extern E56 D_01c62198[64];
void unit_group_delete_objs(E56*);
void YS__UNIT_GROUP__static_init_destruct(u32, u32, u32, u32) asm("_Z36YS__UNIT_GROUP__static_init_destructjjjj");
void YS__RC_SEARCHER__check_obj(u8**, u32);
void YS__RC_SEARCHER__check_all_obj(u8** p);  // 0x0019e170: definition moved into src/anon/unit_0019ba60.cpp
extern u8 ys_window_tutorial_vtable[];
void YS__WINDOW_BASE__ctor_base(u8*, s32, s32, u32, s32, s32, s32, s32);
void ys_window_tutorial_part_ctor(u8*);
void func_00239700(u8*);
void YS__MESSAGEDRAW__set_font_size(u8*, s32);
// 001ad280: moved to src/anon/unit_001abb28.cpp
}

}
namespace w71_b6 {
extern "C" {
void YS__MICKEY__recov_elixir(u32);
u8* YS__PARTY__GetByPart(u32);
s32 YS__OBJ__is_exist(u8*);
u8* func_00177860(u8*);
s32 YS__ITEM__Use(u32, u32, u32, s32);
void YS__BATTLE_REPORT__IncrementFriendRecov(void);
// 001ba598: moved to src/yasui/libys/itemeffect.cpp
u32 func_001050c8(void);
void index_pool_init_b(u32*, u32, u32, u32);
u32 func_001050d8(s32);
struct E4 { u8 used; u8 cnt; u16 id; };
void YS__MISSION_COUNT__add_decayed(u8*, u16, u8);
void YS__LOCKON__exec(u8*);
void YS__PLAYER_COMMAND__exec(u8*);
void func_001d6ab0(u8*);
typedef s32 (*Fn64)(u8*);
void YS__INDICATION__exec(u8* p);  // 0x001d6ba0: definition moved into src/anon/unit_001d68e0.cpp
extern u8 D_01dad990[];
s32 sa__EVENT__checkStart(s16);
s32 sa__EVENT__isJumpMode(s16);  // flag_query_by_index
void func_002f1460(u8*, s32, f32, f32, f32, f32);
void sa__shakeTask(void);
void func_00102c18(s32, s32, void (*)(void));
void sa__EVENT__set_bin_shake(s16* p);  // 0022cf60: moved to src/sasa/event_layout.cpp (linked unit)
struct R32 { u32 a; u32 id; u8 pad[24]; };
extern R32 yi_mcard_queue[64];
extern s32 yi_mcard_queue_tail;
extern s32 yi_mcard_queue_head;
extern u32 D_0035e370;
extern u32 D_0035e36c;
}

}
namespace w71_b7 {
extern "C" {
void Tz__Layout__update(u8*);
void YI__LAYOUT__Control(u8*);
s32 YI__LAYOUT__isPlaying(u8*);
void func_0023f108(u8*);
typedef void (*VFn)(u8*);
void layout_full_control(u8* p);  // 0x0023efb8: definition moved into src/anon/unit_0023e5d0.cpp
extern u8* hbte_top_sel;
extern s8 D_0035edc5;
extern u8* D_0035edbc;
s32 func_002891e8(u8*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32);
void Tz__SubMenu__SetNew(s32, s32);
void hbte_mark_current_seen(void);  // 0x0024c898: definition moved into src/anon/unit_0024ba58.cpp
u8* func_001058e8(void);
extern u8* D_0035ee70;
void Tz__CANA__SetNewFlag(s32 i);  // 0x00252660: definition moved into src/anon/unit_00250fb8.cpp
extern u8* D_0035f264;
extern u32 gumi_game_over_layout;
void gumipause_is_exist_advice_gra(void);
u32 func_0023f1b0(u32);
u32 func_0023c4b8(u32, s32);
u32 func_00236ca8(u8*, s32);
void dk__Sprite__create(u8*, s32, u32, u32, s32, s32);
void Tz__GumiPause__CreateAdviceGra(void);  // 0x002805d0: definition moved into src/anon/unit_0027f2b0.cpp
// Tz::CmItem::FadeOutHelp
extern u8 D_0035f299;
extern u32 D_0035f274;
extern u8* D_0035f28c;
extern u8* D_0035f290;
extern s16 D_0035f2a2;
extern s16 D_0035f2aa;
extern s16 D_0035f280;
void func_0028dac8(u8*, s32);
s32 func_00281c30(void);
void CmItem_FadeOutHelp(void) asm("_ZN2Tz6CmItem11FadeOutHelpEv");
void CmItem_FadeOutHelp(void);  // 0x00281b30: definition moved into src/anon/unit_0027f2b0.cpp
// Tz::Select::Destroy
s32 func_0028acc8(u8*);
void Select_Destroy(u8*) asm("_ZN2Tz6Select7DestroyEz");
// Tz::Selector::CreateHelpGra
void func_00290740(u8*);
void YI__IMAGE__Init(u8*, u32);
void YI__IMAGE__InitLoadImage(u8*);  // obj_dispatch_bitfield64
void Selector_CreateHelpGra(u8*, u32, u32, u32) asm("_ZN2Tz8Selector13CreateHelpGraEz");
extern s8* jm_diagram_work;
void Tz__JmDiagram__GetCharaIdx(void);
s32 Tz__JmNewInfo__isCharaNew(s32);
s32 Tz__JmNewInfo__isCharaHist(s32);
u8* func_00294000(s32);
s32 Tz__JmNewInfo__isQuestNew(s32);  // test_bit_global_d
extern u8* jm_new_info_flags;
}

}
namespace w71_b8 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
u8* YS__JIGSAW__Each(u8*);  // record_range_check_or_first
s32 Tz__Jiminy__AreaWorld2JmWorld(u8);
extern u8* jm_new_info_flags;
s32 ssl_cmd32(u32, u32, s32, u32);
s32 vsb_voice_fade(u32, u32, s32, u32);
u8 ssl_se_fade(u32, u32, u32, s32, u32);
extern u8* sound_node_list;
s32 se3d_node_stop(u32, u32, u32, u32) asm("_Z14se3d_node_stopjjjj");
void return_zero_4args(u32, u32, u32, s32);
void Ti__MapPathOpt__get_course_count(u8*);  // obj_get_field8_by_vtable
s32* Ti__MapPathOpt__get_course_info(u8*, s32);  // list_walk_stride12
void func_001d14b0(u8*, s32);
u8 func_002cd008(u8*, u32);
extern u32 D_00363560;
extern u8 D_01e2c064;
extern u32 D_003637d0;
extern f32 D_0036354c;
void Ts__SKATEBOARDSCORE__add_count(u32, s32, f32);
void func_002edaf8(u32, s32, f32);
extern u8* ys_pref_player;
void YS__MOTION__start_2(u8*, s32, f32, f32);
void func_0016bd60(u8*, s32);
// 002f04e0: moved to src/anon/unit_002efd68.cpp
extern u8 D_00347d70[];
extern u8 dk_obj2d_vtable[];
void dk__TREASURE_PRIZE_INFO__dtor(u8*);
void dk__TREASURE_BOX_INFO__dtor(u8*);
}

}
namespace w71_c1 {
extern "C" {
u32 _Unwind_GetTextRelBase(u32);
u32 _Unwind_GetDataRelBase(u32);
u32 _Unwind_GetRegionStart(u32);
void abort(void) __attribute__((noreturn));
// libgcc unwind-pe.h base_of_encoded_value
u32 base_of_encoded_value(u8 enc, u32 ctx);  // 0x00316e88: definition moved into src/libgcc/unwind-dw2.c
extern u8* jm_treasure_work;
s32 Tz__JmTreasure__Cur2WorldId(u8*);
s32 func_002a4ad8(s32 a);  // 0x002a4ad8: definition moved into src/anon/unit_002a40c8.cpp
}

}
namespace w72_d2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef void (*Fn64)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel
void kn__ModelMulti__hidePart(u8* p, s32 base, u32 c);  // 0x00124338: definition moved into src/anon/unit_00123990.cpp
u32 __fixunssfsi(f32);
u32 int_to_float_pair(u8* p, u32 a, u32 b);  // 0x001333f8: definition moved into src/anon/unit_00131418.cpp
void dk__Aabbox__getCenter(f32* b, V4* out);  // 0x00144908: definition moved into src/anon/unit_00144450.cpp
void octdrawfile_slot_table_add(u32, u8*);
void dk__OctDrawFile__drawModelBase(u32, u8*);
static inline u8* NextK(u8* n, u8* c) { if (!c) return *(u8**)(n + 240); return *(u8**)(c + 236); }
s32 func_001541d8(u8*, u32*, u32);
u32 state_index_0_1_2(u8*, u32, u32);  // state_index_0_1_2
void dk__Sprite__create(u8*, u32, u32, u8*, u32, u32);
void func_001391c8(u8*, u32);
void dk__Sprite__initWork(u8*);
// 00153fa0: moved to src/anon/unit_00153ea0.cpp
void dk__FACE__create(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e);
extern s8 D_004f3590;
extern f32 D_004f3598;
f32 func_0017ce10(f32);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_0013edd0(u8*, f32);
void func_0014b1e0(u8*, s32, s32);
// 00155cb0: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_PLAYER__createDriveTimeCircle(u8* p, s32 a, s32 b);
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
static inline void VCp(V4* d, V4* s) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory"); }
static inline f32 VDot(V4* a, V4* b)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}
struct DotArg { V4* a; V4* b; };
// 0016da20: moved to src/anon/unit_0016d2e0.cpp
u32 func_0016a070(u32);
void YS__MOTION__start_2(u8*, s32, f32, f32);
void func_0017f5e0(u8*, s32, s32, f32, f32);
}

}
namespace w72_d3 {
extern "C" {
extern u8 area_current[];
void YS__STDOBJ___OVR_initialize(u8*);
u32 func_0016c008(u8*, s32);
u32 YS__JIGSAW__GetTable(u8, u8, u32);
s32 YS__JIGSAW__is_get(u32);
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32);
typedef void (*VFn)(u8*);
void YS__JIGSAWPIECE___OVR_initialize(u8* p);  // 0x001d9f30: definition moved into src/anon/unit_001d9d00.cpp
extern u8* ryj_effect_list;
s32 func_001dc9d0(u8*);
s32 state_gate_flags(u8*);  // state_gate_flags
void ryj__EFFECT__DestroyTask(void);  // 0x001dda78: definition moved into src/anon/unit_001dd920.cpp
typedef void (*Fn32)(u8*, u8*);
extern u8* ppp_part_mng;
u8* pppCreatePObject(u8*, u8*);
union HF { s16 h; f32 f; };
void pppVertexApLcCreatePObject(u32 x, u8* d, HF* v);  // 0x001ea100: definition moved into src/anon/unit_001e8ac8.cpp
s32 sa__EVENT__checkStart(s16);
u8* func_00227d10(s16);
void YS__OBJ__is_valid(u8*);  // list_contains_ptr
s32 func_001c0cd8(u8*);
void func_001c0e60(u8*);
void sa__EVENT__clearMotionCtrlWk(s16);
void event_free_read_wk_task(void);
u8* func_00102c18(s32, s32, void (*)(void));
union HP { s16 h[4]; u8* q; };
void sa__EVENT__set_bin_seq_mem(HP* hp);  // 0x0022f308: definition moved into src/anon/unit_0022d358.cpp
extern u32 D_0035eb88;
void func_001391c8(u8*, u32, u32);
void func_00236a58(u8*, u32, u32);
void func_0023c100(u8*, u32, u8*, u32);
void func_0023f070(u8*, u32, s32);
void Tz__Layout__update(u8*);
void Tz__Layout__create(u8* p, u32 a, u32 b, u32 c, u32 d, u32 e);  // 0x0023eea0: definition moved into src/anon/unit_0023e5d0.cpp
extern char D_00371698[];
void strcpy(char*, const char*);
s32 strlen(const char*);  // strlen
void Tz__MCard__GetFname(char*, u32, u32);
extern u8* lmmu_top_sel;
extern s8 D_0035ee51;
extern u8* D_0035ee48;
s32 func_002891e8(u8*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00138c10(u8*, s32);
void Tz__SubMenu__SetNew(s32, s32);
void lmmu_mark_current_seen(void);  // 0x00250998: definition moved into src/anon/unit_0024fbd0.cpp
struct S36 { u32 w[9]; };
extern u8 ys_event_skip_skip_flag;
extern u8 D_00350379;
s32 func_001bb4a0(void);
S36 YS__SIGNAL_HOOK__GetJumper(void);
}

}
namespace w72_e1 {
extern "C" {
extern u8 ys_window_tutorial_vtable[];
void YS__WINDOW_BASE__ctor_base(u8*, s32, s32, u32, s32, s32, s32, s32);
void ys_window_tutorial_part_ctor(u8*);
void func_00239700(u8*);
void YS__MESSAGEDRAW__set_font_size(u8*, s32);
// 001ad330: moved to src/anon/unit_001abb28.cpp
}

}
namespace w72_e2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef void (*VFn)(void*);
extern u8 ys_window_base_vtable[];
extern u8 yi_win_seq_vtable[];
void func_00239870(u8*);
void YI__SEQUENCE__dtor_base(u8*);  // set_vtbl_36eb28_then_call
void YS__WINDOW__dtor_base(u8*);
struct NoTail { ~NoTail() {} };
void big_obj_dtor_b(u8* p);  // 0x0031e590: definition moved into src/anon/unit_0031e268.cpp
s32 bar_count_type(u32, s32);
u8* bar_find_nth(u32, s32, s32);  // entry_array_find_nth
void bar_collect_type25_entries(u32* p, u32 a);  // 0x0031ae58: definition moved into src/anon/unit_003197d0.cpp
u8* YS__OBJ__Each(u8*);
s32 func_0016a070(u8*);
s32 func_0016c008(u8*, s32);
u8* Ts__XEMNAS__Get(u32, u32, u32, u32) asm("_Z15Ts__XEMNAS__Getjjjj");
u8* Ts__XEMNAS__Get(u32 want, u32, u32, u32);  // 0x002edbf8: definition moved into src/anon/unit_002ecdb0.cpp
extern u8* ys_player;
extern u8 D_00362698[];
void YS__OBJ__attach(u8*, u8*, s32, s32);
void func_002cf2b0(u8*, s32);
void func_0016ace0(u8*, V4*);
void YS__OBJ__set_xyzrot(u8*, V4*);
s32 Ti__play_voice_rand(u8*, s32, u8*, f32);
void Ti__MGHachimitsuGopher__combine(u8* p);  // 0x002dae38: definition moved into src/anon/unit_002da040.cpp
extern V4 D_01e2be20;
V4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void YS__OBJ__get_dir(V4*, u8*);
void Ti__Path__get_dir(V4*, u32, V4*, V4*, f32, f32);
// 002e35e8: moved to src/anon/unit_002e2f08.cpp
typedef s32 (*Fn8)(u8*);
void worldmap__Camera__clear_flag0(u8*, s32);
void worldmap__CameraManager__remove(u8*, s32);
struct S20 { u32 w[5]; };
extern u8 worldmap_camera_vtable[];
extern u8 worldmap_lock_on_camera_vtable[];
extern u8* D_00361a70;
void func_0031cc28(u8*);
void worldmap__Camera__initialize(u8*);
}

}
namespace w72_e5 {
extern "C" {
#define GS_SET_RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define GS_SET_XYZ(x, y, z) ((u64)(x) | ((u64)(y) << 16) | ((u64)(z) << 32))
struct Spr { u8 pad[4]; u16 w, h; s16 x, y; u32 z; u8 r, g, b, a; u8 pad2[180]; u64 rgbaq; u8 pad3[8]; u64 xyz0; u8 pad4[8]; u64 xyz1; u8 pad5[16]; u8 next[4]; };
void gif_dma_send_sync(u8*);
void rect_sprite_draw_packet(Spr* p);  // 0x0014b838: definition moved into src/anon/unit_0014b838.cpp

void rect_sprite_draw_packet_2(Spr* p);  // 0x0014c350: definition moved into src/anon/unit_0014b838.cpp

void rect_sprite_draw_packet_3(Spr* p);  // 0x0014c738: definition moved into src/anon/unit_0014b838.cpp

}

}
namespace w73_f1 {
extern "C" {
typedef void (*Fn68)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel
void kn__ModelMulti__setStealth(u8* p, s32 base, u32 c);  // 0x001243f8: definition moved into src/anon/unit_00123990.cpp
u32 __fixunssfsi(f32);
u32 kn__UVScrollWork__calcOffset(u8* p, u32 a, u32 b);  // 0x001334a8: definition moved into src/anon/unit_00131418.cpp
void func_0014b220(u8*, s32, s32, s32, s32);
void func_0014b620(u8*, s32);
extern u8* dk_obj2d_heap;
typedef u8* (*AllocFn)(u8*, s32, s32);
void dk__MISSION_GAUGE__ctor(u8*);
void dk__MISSION_GAUGE__create(u8*, u32, u32, u32, u32, u32, f32);
struct T96 { u8 pad[80]; s32 v; u8 pad2[12]; };
void func_002ba2e8(s32, s32);
void func_001395a8(u8*);
void YS__MESSAGEDRAW__MESSAGEDRAW(T96*, s32, u32, s32, s32);
s32 func_0023aa18(u8*);
void dk__INFORMATION_WINDOW__init(u8* p, u32 a);  // 0x001508a0: definition moved into src/anon/unit_0014ecb8.cpp
void func_00139598(u8*);
}

}
namespace w73_f2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
extern "C" {
typedef void (*VFn)(u8*);
static inline void VCopyChk(V4* d, V4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
static inline void VScale(V4* d, V4* s, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void CopyM(M4* d, M4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void ApplyM(V4* d, M4* m, V4* v)
{
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(d), "r"(m), "r"(v) : "memory");
}
s32 func_00197920(u8*);
void func_00138c10(u8*, s32);
void dk__SpriteMessage__update(u8*);
extern f32 dk_vsync_frame_time;
void YS__OBJ__prepare_jump_height(u8*, V4*, f32);
void fmatrix_set_identity(M4*);
M4* func_0011b6d8(M4*, f32);
M4* func_0011b720(M4*, f32);
f32 func_0017ce10(f32);
// 0017d5e8: moved to src/anon/unit_0017c400.cpp
// 0017d538: moved to src/anon/unit_0017c400.cpp
typedef void (*Fn20)(u8*, f32*, f32*);
V4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
s32 SOUND__isPlaySe(u8*);
s32 YS__OBJ__is_stop(u8*);
void SOUND__setVolume0(u8*, V4*);
void SOUND__setPosSe(u8*, V4*);
struct E8b { u32 a; u8* p; };
extern E8b D_01c61970[];
u32 YS__STOP_TABLE__Get(u8*, u32);
void YS__MESSAGE__format_six_numbers(u32);
void u_tail4_00192048(u32, u32, u32, u32) asm("_Z16u_tail4_00192048jjjj");
struct NoTail { ~NoTail() {} };
// 00192048: moved to src/yasui/libys/message.cpp
extern u8 D_01c62fb8[];
extern u8 saveram_battle[];
u8* entry_pool_next_unused(u8*, u8*);
void YS__SHEET__save(u8*);
u8* YS__SHEET__alloc(void);
u32 YS__SAVERAM_BATTLE__get_partram(u8*, s32);
u8* YS__SHEET__AllocParty(s32 k);  // 0x001a1490: definition moved into src/anon/unit_0019fb70.cpp
s32 func_001de2e0(u32, u32);
u8* ryj__PAX__start(u32, s32, u32, u32, u32, s32);  // scan_list_by_half
V4* func_001dc5f8(u8*);
// 001a3b48: moved to src/yasui/libys/effect.cpp
s32 YS__BGHIT__check_line(V4*, V4*, V4*, u32);
s32 YS__BG__GetGroundPos(V4*, V4*, u32, f32, f32) asm("_Z20YS__BG__GetGroundPosjjjff");
}

}
namespace w73_f3 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
static inline void VCopyChk(V4* d, V4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void VScale(V4* d, V4* s, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline void VAdd(V4* d, V4* a, V4* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
void YI__SEQUENCE__Control(u8*);
void YI__SEQUENCE__Draw(u8*);
void YS__CURSOR__draw(u8*, u32, u32);
// 001abf38: moved to src/anon/unit_001abb28.cpp
typedef void (*CbFn)(u32, u32, s32);
struct Rd { CbFn volatile cb; u8* obj; u32 buf; u32 size; s32 e; };
extern Rd D_00350cb0;
void func_003058a0(s32);
s32 sceCdGetError(void);
void obj_init_from_src(u8*, u32, u32, u32);  // obj_init_from_src
struct Hit { u8 pad[16]; u32 a; s32 id; };
s32 dk__Octree__intersectLine(V4*, Hit*, u16*, u32*, u32);
s32 dk__Octree__intersectLineMap_2(V4*, Hit*, u16*);
s32 func_001bb4a0(void);
u8* func_001bbcb0(void);
void YS__MISSION_COUNT__set(u8*, s32);
void YS__MISSION__AddCountForce(s32 base, s32 i);  // 0x001d8718: definition moved into src/anon/unit_001d7458.cpp
extern f32 dk_vsync_func_frame_time;
V4* entry64_by_field32(u8*);  // entry64_by_field32
V4* entry64_by_field32_b(u8*);  // entry64_by_field32_b
void ryj_laser_set_matrix_pos(u8*, V4*);
static inline void VCp(V4* d, V4* s) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory"); }
void ryj__LASER__move(u8* p);  // 0x001e1500: definition moved into src/anon/unit_001e0cb8.cpp
extern u8* ppp_cur_pobj;
void pppKeLnsLpDraw(u8*, u32, u8*);
void sceVu0ApplyMatrix(V4*, u8*, V4*);
void sceVu0ScaleVector(u8*, V4*, f32);  // vec_scale_by_f12
void func_001faea8(u8*, s32, s32);
}

}
namespace w73_f4 {
extern "C" {
extern s32 D_0035ece0;
extern s32 D_003718d0[];
void Tz__MenuCommon__SetOneInter(s32);
void Tz__MenuSound__SetPause(s32);
void Tz__MenuBase__Init(s32, s32, s32);
u32 func_00103570(void);
void Tz__MenuCursor__Init(u32, s32);
void Tz__MenuSound__SetCommonSE(s32);
void Tz__SubMenu__InitPriority(void);
typedef void (*KFn)(s32);
u8* submenu_find_entry_by_id(void);
extern u8* D_0035eea4;
extern s16 D_0035eea0;
extern s16* D_0035ee9c;
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 func_0023f100(u8*);
s32 func_0023f0c0(u8*);
void Tz__Layout__setNextNum(u8*, s32);
void Tz__ALCA__SetNextLay(void);  // 0x00252ce0: definition moved into src/anon/unit_00250fb8.cpp
u8* func_00257770(void);
s32 func_002570a0(s32);
u8* Tz__CmItem__isSoraOnly(s32);
u32 tail4_00192048(u32) asm("_Z16u_tail4_00192048jjjj");
u32 Tz__CmComm__GetItemIconMsgId(u8);
void message_format(u32, u8*, s32, u32, u32);
void Tz__CmTop__SetupWarningWin_2(u8*, s32);
void Tz__CmTop__SetupWarningConfirm(s32);
void func_00287cc0(s32);
void func_001391c8(u8*, u32, u32);
void Tz__MultiSeq__create(u8*, s32);
void multiseq_init(u8*, s32);
void func_0028e3b8(u8*, s32, u32, u32, s16);
void multiseq_create_list(u8* p, u32 a1, u32 a2, u32 a3, s16* list, s32 n, u32 t2);  // 0028e0d8: moved to src/anon/unit_0028c878.cpp
extern u8* D_0035f480;
s16* record884_type_index(s32);  // record884_type_index
void func_00138c10(u8*, s32);
void func_0028d5d0(u8*);
s32 func_0028d6e8(u8*);
union GPi { u8* p; s32 i; };
extern GPi D_0035f480u asm("D_0035f480");
s32 Tz__SelHist__isExist(s32 k);  // 0028f930: moved to src/anon/unit_0028f1e0.cpp
struct E16c { s8 id; u8 pad[3]; u16 a, b; u8 pad2[2]; u16 c, d; u8 pad3[2]; };
u8* func_00294000(s32);
s32 func_002941d8(E16c*);
}

}
namespace w73_f5 {
extern "C" {
u32 _Unwind_GetTextRelBase(u32);
u32 _Unwind_GetDataRelBase(u32);
u32 _Unwind_GetRegionStart(u32);
void abort(void) __attribute__((noreturn));
// libgcc unwind-pe.h base_of_encoded_value (second copy)
u32 gxx_base_of_encoded_value(u8 enc, u32 ctx);  // 0x00314a50: definition moved into src/libsupc++/eh_personality.cpp
void YS__SINGLETON_EFFECT__start_bind(u8*, s32, u8*);
void YS__SINGLETON_EFFECT__loop_end_kill(u8*);
void worldmap__Player__checkDark(u8* p, s32 k);  // 0x002c6050: definition moved into src/anon/unit_002c53c8.cpp
u8* func_00294000(s32);
s32 func_002944d0(u8*);
s32 func_00276c18(void);
union U52 { u8 b; s8 c; u32 w; };
extern u8* jm_puzzle_work;
s32 func_00292630(void);
void Tz__JmPuzzle__LeaveAll(void);
void func_00293bd0(s32, u8*, s32);
void func_002925c0(void);
void Tz__JmPuzzle__RequestGraLoad(u32 v);  // 0x002b2428: definition moved into src/anon/unit_002b1db8.cpp
extern u8 se_bank_table[];
extern u32 D_003616e0;
extern u32 D_01e2a400[3];
void ssl_cmd50(s32);
void ssl_set_output_mode(s32);
void SslSetReverbDepth(s32);
void SOUND__bgmStop(s32);
void func_002ba390(void);
void SE_BANK__setFieldMode(u8*);
void SE_BANK__clearField(u8*);
void se_bank_reset_slots_2_3(void);
void sound_global_pair_clear(void);
void u_tail0_002b9ad0(void) asm("_Z16u_tail0_002b9ad0v");
void u_tail0_002b9ad0(void);  // 0x002b9ad0: definition moved into src/anon/unit_002b9ab8.cpp
extern f32 dk_vsync_func_frame_time;
void func_00187750(u8*);
f32 fabsf(f32);  // fabsf
u8* bar_find_nth(u32, s32, s32);  // entry_array_find_nth
void menu__Motion___start(u32*, f32, f32);
typedef s32 (*Fn8)(u8*);
extern u8 dk_counter_vtable[];
extern u8 dk_sprite_image_vtable[];
extern u8 dk_sprite_vtable[];
void func_002361a0(u8*);
void func_00239700(u8*);
}

}
namespace w74_g1 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef void (*Fn72)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel
void kn__ModelMulti__resetStealth(u8* p, s32 base, u32 c);  // 0x001244b8: definition moved into src/anon/unit_00123990.cpp
extern f32 dk_vsync_func_frame_time;
f32 func_0017ce10(f32);
f32 fabsf(f32);  // fabsf
s32 kn__Stitch__isNearTarget(u8* p);  // 0x00116d08: definition moved into src/anon/unit_00114a90.cpp
void kn__EffectObserver__removeEntry(u8*, u32);
void kn__EffectObserver__update(u8*);
u32 ryj__EFFECT__get_data(u32);
// 00136158: moved to src/naka/libkn/effect_observer.cpp
extern u8 D_003495c0[];
extern u8 D_003496d0[];
extern u8 D_003497e0[];
extern u8 D_003498f0[];
void func_0014b1e0(u8*, s32, s32);
void func_0014b208(u8*, s32, s32);
void dk__initWide(void);  // 0x0014ad58: definition moved into src/harata/libdk/fade.cpp
extern u8 D_0034a6b8[];
u32 pair_get(u8*, u32, u32, u8*);
void levelup_info_create_message(u8*, u32, u32, u32, u32);
void levelup_info_create_q1_entry(u8* p, u32 a1, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);  // 0x00152990: definition moved into src/anon/unit_0014ecb8.cpp
extern u8 tz_layout_vtable[];
extern u8 dk_layout_vtable[];
u8* menu_alloc_caller(s32);
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*);  // obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8*);  // obj_ctor_36eae8
void func_00153cc8(u8*, u32, s32, u32, s32);
s32 func_0013a9d0(void);
void yi_image_freeze_clut_gray_all(u8*, f32);
u8* dk__Layout__create(u32 a, u32 b);  // 0x00153d70: definition moved into src/anon/unit_00153678.cpp
extern u8 D_0034af40[];
extern u8 D_0034b0e0[];
void to_236830(u8*);  // to_236830
u8 func_00239d30(u8*, u32);
s32 func_00239d10(u8*);
u32 func_0014aba8(void);
void func_0014aa58(u32, s32, s32);
void func_0013f020(void);
void YI__SEQUENCE__Control(u8*);
void YI__SEQUENCE__Draw(u8*);
}

}
namespace w74_g2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
extern "C" {
static inline void VCopyChk(V4* d, V4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
static inline void VSub(V4* d, V4* a, V4* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 VDot(V4* a, V4* b)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}
static inline void CopyM(M4* d, M4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void ApplyM(V4* d, M4* m, V4* v)
{
    asm volatile("lqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)" : : "r"(d), "r"(m), "r"(v) : "memory");
}
extern u8 dk_map_pax_exist;
extern u8 dk_map_pax[];
void dk__Octree__clearFlag140(void);
void bgobj_global_flag_clear(void);
u8* ryj__PAX__each_group(u8*, s32, u8*);
s32 func_001dc9e0(u8*);
void set_flag_bit21(u8*, s32);
// 0015f298: moved to src/harata/libdk/map_effect.cpp
struct E12 { u32 a; u32 flags; u32 c; };
extern E12 D_01c60588[];
extern s32 D_0034ed00;
void func_00182940(E12*);
// 00182bc0: moved to src/anon/unit_00182780.cpp
f32 func_0017ce10(f32);
void ys_math_axis_angle_matrix(M4*, u32, f32);
struct B32 { f32 a, y, c; u32 d; V4 pos; };
f32 fabsf(f32);  // fabsf
s32 collision_cylinder_hit(B32* a, B32* b);  // 0x0018a420: definition moved into src/anon/unit_00189d38.cpp
typedef void (*PosFn)(V4*, u8*);
V4* ys_attack_dir_xz(V4* out, u8* p, u8* o);  // 0x0018df90: definition moved into src/anon/unit_0018d050.cpp
struct S36 { u32 w[9]; };
u8* func_001050d8(s32);
u32 func_00181c80(u32);
void YS__EVENT__EVENT(u8*, u32, u32);
void YS__EVENT__start(u8*);
void YS__EVENT__Start(u32 a, u32 b, S36* c);  // 0x00197930: definition moved into src/anon/unit_00195d00.cpp
s32 func_00181500(s32);
s32 YS__VOICE__GetPartyNum(s32 a, s32 b);  // 0x001afee8: definition moved into src/anon/unit_001ada38.cpp
}

}
namespace w74_g3 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
static inline void VCopyChk(V4* d, V4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
typedef void (*Fn20)(u8*, u8*);
void action_jump_calc_movement_limit(V4*, f32, f32);
s32 YS__ACTION_CARPETJUMP__CheckLand(u8*, V4*);
u8* YS__OBJ__Each(u8*);
u8* YS__OBJ__SearchByPart(s32);
s32 YS__OBJ__is_exist(u8*);
void func_00190878(u8*, u8*, s32);
void func_001bc778(u8*);
s32 func_001c8bb8(s8*);
u32 YS__SUMMON__get_tink_msg(s8);
void YS__COMMAND_MENU__add(u8*, u32, u8*, s32);
u8* YS__FIELD_COMMAND__make_genie_form(u8* p);  // 0x001bf010: definition moved into src/anon/unit_001bc568.cpp
extern f32 dk_vsync_func_frame_time;
f32* func_001dc670(u8*);
void func_001dc878(u8*);
void ryj__EFFECT__fade(u8* p);  // 0x001dcae0: definition moved into src/anon/unit_001dbfd8.cpp
u8* func_00102c80(void);
u8* func_00104190(void);
void GAME_MODE__getExecMode(u8**);
void store_global_object(s32);
void ryj__PAX__create_tasks(u32, s32, s32, s32);
extern f32 D_00354be0[3];
extern u8* ppp_cur_pobj;
extern u8 D_01d9e940[];
extern u8 D_01d9e900[];
void sceVu0ScaleVector(u8*, u8*, f32);  // vec_scale_by_f12
void sceVu0MulMatrix(u8*, u8*, u8*);
void sceVu0ApplyMatrix(u8*, u8*, u8*);
union GPV { u8* p; V4 v; };
extern GPV D_01d9e6e8u asm("ppp_cur_pobj");
void pppDrawMatrixWood(void);  // 0x001eb460: definition moved into src/anon/unit_001e8ac8.cpp
}

}
namespace w74_g4 {
extern "C" {
extern u8* heft_top_sel;
extern u8* heft_sel;
s32 func_002892f8(u8*);
s32 func_0028acc8(u8*);
void select_clear_items(u8*);
void heft_clear_select_items(void);  // 0x00244888: definition moved into src/anon/unit_00242478.cpp
struct E6 { s16 a, b, c; };
extern s32 D_0035ee2c;
extern u8* D_0035ee10;
extern E6 D_00372390[];
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
s32 word_table_372368(s32);  // word_table_372368
void func_00138c10(u8*, s32);
void func_0024f1a0(void);  // 0x0024f1a0: definition moved into src/anon/unit_0024e7e8.cpp
extern u8* D_0035f02c;
extern u8 D_0035f056;
void func_0028dac8(u8*, s32);
s32 cmtop_part_exists(s32);
u8* func_00256b68(s32);
u32 func_00287dc0(void);
void Tz__MenuObj__DestroyObj(u32);
void func_00254e60(void);  // 0x00254e60: definition moved into src/anon/unit_00254020.cpp
extern E6 D_00373798[];
u8* func_00257770(void);
s32 func_00287bc0(void);
s32 func_002570a0(s32);
s32 func_00269508(s32);
s32 Tz__CmEquip__isBaseLoop(void);  // 0x00269fc0: definition moved into src/anon/unit_00269a60.cpp
extern u32 D_0035f4bc, D_0035f4c0, D_0035f4c4, D_0035f4c8, D_0035f4cc, D_0035f4d0;
extern u16 D_0035f4d8, D_0035f4e0;
extern u8 D_0035f4e2;
extern void* unit_load_cache;
extern void* D_0035f4dc;
extern void* unit_load_fname;
void func_00106450(void*);
void Tz__UnitLoad__Exit(void);  // 002927b8: moved to src/anon/unit_00292620.cpp
extern u32 jm_info_init;
extern u8* D_0035f574;
extern u32* D_0035f578;
u8* func_001063c0(s32, u32);
void func_002907c0(u8*, u32, s32);
void Tz__Jiminy__GetMainFrameLRMode(u32, s32*, s32*);
s32 func_00276568(void);
s32 func_002956c0(s32);
s32 func_00295710(s32 a);  // 0x00295710: definition moved into src/anon/unit_00292e60.cpp
extern u32 D_0035f59c;
extern s16* D_0035f598;
extern s8 D_0035f5a1;
extern u8 D_0035f5a2;
void func_0023f900(u32);
s32 func_00292630(void);
s8* func_002983d8(s16);
char* func_00293de8(s8);
void strcpy(char*, const char*);
void strcat(char*, const char*);
u32 func_00293db8(s32, char*);
void func_0023fa08(u32, u32);
void Tz__JmAlbum__FileAlloc(void);  // 0x00298ee0: definition moved into src/anon/unit_002982f0.cpp
extern u8* D_0035f5f4;
extern u8* D_0035f5f8;
extern s8 D_0035f5fc;
extern s8 D_0035f5fd;
void func_00106420(u8*);
typedef void (*VFn)(u8*);
void Tz__JmSynthe__Exit(void);  // 0x002a6970: definition moved into src/anon/unit_002a5a90.cpp
}

}
namespace w74_g6 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef void (*VFn)(u8*);
extern u8* sound_node_list;
void se3d_node_destroy(u8*, s32);
static inline u8* NextZ(u8* n) { if (!n) return sound_node_list; return *(u8**)(n + 28); }
void SOUND__destroySeBank(u32 id);  // 0x002bc470: definition moved into src/anon/unit_002bb8b0.cpp
extern u8* ys_player;
extern s8 D_01e2bc20;
extern V4 D_01e2bc30;
u32 YS__OBJ__SearchByEntry(s32);
void YS__OBJ__attach(u8*, u32, s32, s32);
void func_002fd188(void (*)(void));  // pool_alloc_block
void func_002be6e8(void);
void YS__OBJ__set_xyzrot(u8*, V4*);
void YS__MOTION__start_2(u8*, s32, f32, f32);
extern f32 dk_vsync_inv_func_frame_time;
extern f32 dk_vsync_func_frame_time;
static inline void VSub(V4* d, V4* a, V4* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VScale(V4* d, V4* s, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(s), "f"(k) : "$8", "memory");
}
static inline f32 VNormalize(V4* d, V4* s)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%2)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(d), "r"(s) : "$8", "memory");
    return r;
}
// 002c6610: moved to src/anon/unit_002c6420.cpp (linked unit)
extern u32 ti_mini_game_current;
void func_001780d8(u8*);
void func_00198860(u8*, s32);
u8* Ti__MGOarashi__camera_matrix(u32);  // ptr_add160
void func_0016ace0(u8*, V4*);
void func_0016aef0(u8*, V4*);
void func_0016bd60(u8*, s32);
void Ti__MGOarashiPlayer___OVR_initialize(u8* p);  // 0x002d4aa0: definition moved into src/anon/unit_002d4548.cpp
struct HT { u8* head; u8* tail; };
extern HT D_01e2c080;
extern u8 menu_window_vtable[];
extern u32 D_003637f8;
void menu__Widget__ctor(u8*);  // obj_ctor_3637e0
u8* menu__Mode__get(void);  // get_data_1e2c088
void func_002ee498(void);
u32 func_00102788(u32, s32, s32, void (*)(void));
void menu__Window__Window(u8* p);  // 0x002ee220: definition moved into src/anon/unit_002ecdb0.cpp
extern s8 D_003638c8;
s32 func_002ef7b8(void);
void func_002ef7a0(s32, s32);
extern u8 dk_treasure_box_info_vtable[];
extern u8 dk_sprite_vtable[];
extern u8 dk_sprite_image_vtable[];
extern u8 dk_obj2d_vtable[];
extern u32 dk_obj2d_heap;
void func_00239870(u8*);
void func_002361d0(u8*);
void dk__Obj2D__dtor_base(u8*);
typedef void (*FreeFn)(u8*, u8*);
void dk__TREASURE_BOX_INFO__dtor_delete(u8* p);  // 0x0031a460: definition moved into src/anon/unit_003197d0.cpp
extern u8 dk_get_munny_vtable[];
void dk__GET_MUNNY__dtor_delete(u8* p);  // 0x0031c6f8: definition moved into src/anon/unit_0031b9e0.cpp
}

}
namespace w74_b4 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
struct B32 { f32 a, y, c; u32 d; V4 pos; };
u8* YS__OBJ__Each(u8*);
u32 func_0016bba8(u8*, s32, u32);
void YS__COLLISION__set(B32*, u8*, u32);
extern u8* ys_cache_buff_list;
extern u32 D_0034dcb0;
void YS__CACHE_BUFF__remove_header(u8*, s32);
void YS__CACHE_BUFF__HEADER__flush(u8*);
s32 strcmp(u8*, u32);  // strcmp
static inline u8* NextA(u8* n) { if (!n) return ys_cache_buff_list; return *(u8**)(n + 60); }
u8* npc_find_colliding_obj(u8*, s32);
u32 YS__NPC__check_friendship(u8*, u8*);
// YS::STDOBJ::hook_command_image
extern s8 D_0036d0c8[4];
u8* bar_find_named(u32, s32, u32, s32);  // find_entry16_by_half_word
void dk__COMMAND_DRAW__setCommandImage(u32, u32);
static inline u32 Key4(s8* k) { return k[0] | k[1] << 8 | k[2] << 16 | k[3] << 24; }
void STDOBJ_hook_command_image(u8*) asm("_ZN2YS6STDOBJ18hook_command_imageEv");
// image: moved to src/anon/unit_00197fe0.cpp
typedef s32 (*Fn8)(u8*, u32);
static inline u8* NextR(u8* p, u8* n) { if (!n) return *(u8**)(p + 12); return *(u8**)(n + 96); }
struct E56 { u32 a; u32 b; u8 pad[4]; u32 c; u32 d; u8 pad2[36]; };
extern E56 D_01c62198[64];
void unit_group_delete_objs(E56*);
void YS__UNIT_GROUP__static_init_destruct(u32, u32, u32, u32) asm("_Z36YS__UNIT_GROUP__static_init_destructjjjj");
void YS__RC_SEARCHER__check_obj(u8**, u32);
extern u8 ys_window_tutorial_vtable[];
void YS__WINDOW_BASE__ctor_base(u8*, s32, s32, u32, s32, s32, s32, s32);
void ys_window_tutorial_part_ctor(u8*);
void func_00239700(u8*);
void YS__MESSAGEDRAW__set_font_size(u8*, s32);
}

}
namespace w75_h1 {
extern "C" {
typedef void* (*AllocFn)(u8*, u32, void*);
extern s32 D_0033cc68;
extern void* D_0033cc64;
extern void* D_0033cc6c;
extern void* D_0033cc70;
void kn__Vif1__setPacketBuffer(void*, u32);
void draw_buffers_reset(void);
struct E6 { s16 a, b, c; };
extern E6 D_00347770[6];
void func_00194108(u32, s16);
void func_001940f0(u32, s16);
void YS__SUMMON__set_tink_id(s32);
void kn__Genie__changeForm(u8* p, s32 v);  // 0x00119e60: definition moved into src/anon/unit_00119bf8.cpp
u32* sceDmaGetChan(s32);
void func_003058a0(s32);
extern u8* D_00347d64;
void func_00192c90(u8*, u8*);
void func_00192b30(u8*);
void YI__IMAGE__Init(u8*, u32);
s32 func_0013a9d0(void);
void YI__IMAGE__ClutGray(u8*, f32);
void YI__IMAGE__InitLoadImage(u8*);  // obj_dispatch_bitfield64
void dk__Sprite__create(u8*, u32, u32, u8*, u32, u32);
// 00154048: moved to src/anon/unit_00153ea0.cpp
void dk__FACE__createSummon(u8* p, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1);
s32 dk__COMMAND_DRAW__isCommandSkip(void);
s32 table_word_indexed_by_3(u8*, s32);  // table_word_indexed_by_3
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*);
s32 gauge_player_get_panel_sq_num(u8*);
void func_00138c10(u8*, s32);
void dk__GAUGE_PLAYER__skip(u8*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
// 001578d8: moved to src/anon/unit_00157688.cpp
extern u64 dk_map_group_mask;
extern u8 dk_map_pax_exist;
extern u8 dk_map_pax[];
void dk__Octree__forceHideSky(void);
void dk__ObjEntry__hide(s32);
void ryj__PAX__kill_group(u8*, s32);
// 0015f4a0: moved to src/harata/libdk/map_effect.cpp
}

}
namespace w75_h2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M4 { V4 r[4]; };
extern "C" {
static inline void VCopyM(M4* d, M4* s)
{
    if (d != s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
void fmatrix_set_identity(M4*);
M4* func_0011b7b0(M4*, u8*);
// 001604f8: moved to src/harata/libdk/bgobj.cpp
s32 func_0019c5d0(u8*);
u32 YS__OBJ__start_pax(u8*, s32, s32, s32, s32);
s32 func_001dc9e0(u32);
void func_001dc818(u32);
// 00185988: moved to src/anon/unit_001855e0.cpp
V4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void func_0016aef0(u8*, V4*);
s32 YS__OBJ__is_exist(u8*);
void YS__MOTION__start_2(u8*, s32, f32, f32);
void YS__NPC__before_talk(u8* p, V4* v, f32 x);  // 0x0018b288: definition moved into src/yasui/libys/npc.cpp
s32 npc_collides_with_player(u32, s32);
s32 u_call4_0018c598(u32, u32, u32, u32) asm("_Z16u_call4_0018c598jjjj");
extern u8* ys_player;
extern u8 D_01c60d10[];
u8* YS__PRIORITYTARGET__set(u8*);
s32 get_byte74(u8*);  // get_byte74
void func_00190878(u8*, u8*, s32);
s32 bitset_test(u8*, u32);  // test_bit_by_index
s32 bitset_test_after_count(u8*, u32);  // test_bit_addressable
void YS__COLLISION_FLAG__enable(u8*, u32);
typedef void (*Fn80)(u8*, u32, u32, u8*, u32);
// 00198ae0: moved to src/anon/unit_00197fe0.cpp
extern u32 ys_status_flags;
extern u8 D_0036d8b8[];
void func_001c8ba8(void);
u8* func_001050d8(s32);
u32 func_0016e920(s32);
f32 func_0016afe0(u8*);
void YS__SUMMON__SUMMON(u8*, u32, V4*, f32);
void func_001880b0(u8*, u8*);
void dk__BGM__Continue(void);
extern u32 D_01d48cb0;
extern u8 D_00351eb8[];
typedef s32 (*Fn64)(u8*);
void YS__LIMIT__exec(u32, s32);
u8 YS__MUTEX__is_lock(u8*, s32);
void YS__LIMIT_TABLE__CheckRead(void);
}

}
namespace w75_h4 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
void YS__PLAYER_COMMAND__close_all(u8*);
void YS__SPECIAL_COMMAND__set(u8*, u32, u32, u32, u32);
void func_001d48e8(u8*, u32, u8*);
void YS__PLAYER_COMMAND__open(u8*, s32, s32);
void YS__PLAYER_COMMAND__set_special_command(u8* p, u32 a, u32 b, u32 c, u32 d);  // 0x001bdb70: definition moved into src/anon/unit_001bc568.cpp
extern u32 ys_summon_objs;
extern u32 summon_mode;
extern u8 D_0036e068[];
u8* func_001d6d88(void);
u8* func_001050d8(s32);
u32 func_0016e920(u32);
void YS__SUMMON__SUMMON(u8*, u32, V4*, f32);
void func_00188120(u8*, u8*);
// 0x1c88a8: moved to src/yasui/libys/summon.cpp
void ryj__PAX__create_user(u8**, u8*, u32, u32, u32, u32);
void ryj__PAX__start_group(u8** p, u32 k, u32 c, u32 d, u32 e, u32 f);  // 0x001de228: definition moved into src/anon/unit_001ddcf0.cpp
union UF { u32 i; f32 f; };
static inline f32 VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
f32 ppp_srand_up_fv_vrand2(u8 two);  // 0x001ee7a8: definition moved into src/anon/unit_001ec098.cpp
f32 ppp_srand_down_fv_vrand2(u8 two);  // 0x001ee988: definition moved into src/anon/unit_001ec098.cpp
extern u8 D_0035de24, D_0035de25, D_0035de56;
extern s32 D_0035de28, D_0035dd04;
extern u32 D_0035de4c, sa_event_light_table, D_0035de2c;
extern u32 D_0035dd08[64];
extern V4 D_0035de70;
void sa__EVENT__initWide(void);
void sa__EVENT__waitSoundOff(void);  // zero_global_byte_e
void sa__EVENT__waitMessageOff(void);
void sa__EVENT__initMessage(void);
void sa__EVENT__Init(void);  // 0x00226fc8: definition moved into src/anon/unit_00224780.cpp
extern f32 dk_vsync_func_frame_time;
struct Seg { V4 a, b; };
void func_00144490(Seg*, f32, f32, f32, f32, f32, f32);
void YS__CROWD_N_MU060__MakeBow(Seg*);
void TASK__kill(u8*);
void sa__mu060Task(u8* p);  // 0022c840: moved to src/sasa/event_layout.cpp (linked unit)
}

}
namespace w75_h5 {
extern "C" {
extern u8* heco_top_sel;
extern u8* heco_sel;
s32 func_002892f8(u8*);
s32 func_0028acc8(u8*);
void select_clear_items(u8*);
void heco_clear_select_items(void);  // 0x00246708: definition moved into src/anon/unit_00242478.cpp
extern u8 D_0035f0e8;
extern u8* cm_stat_work;
u32 global_ptr_by_flag32(void);  // global_ptr_by_flag32
s32 func_0028b040(u32);
s32 func_0028afa8(u32);
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32);
u32 func_00257130(void);
s32 get_indexed_word(u32, s32);  // get_indexed_word
s32 func_002813b8(void);
s32 func_00281420(void);
extern u32 D_0035f0fc;
u32 func_00293bc0(void);
s32 get_bits5_at(u32, s32);  // get_bits5_at
s32 cmparty_find_old_member_slot(s32 x);  // 0x0026d8c0: definition moved into src/anon/unit_0026c450.cpp
extern u8 D_00373ab0[];
extern u8 D_00373af8[];
extern u8 D_00373ae0[];
u8* Tz__CmCustom__GetFriendInfo(s32 k, s32 id);  // 0x00273180: definition moved into src/anon/unit_00271e08.cpp
extern u8* jm_diagram_layout;
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void func_00139510(u8*);
void Tz__JmDic__LeaveDicSeq(void);  // 0x002a0860: definition moved into src/anon/unit_0029f938.cpp
extern u8* D_0035f5f4;
typedef void (*VFn)(u8*);
void jiminy_leave_list_rows(void);
void jiminy_leave_list_rows2(void);
extern u8* D_0035f604;
s32 jiminy_is_exist_list_rows(void);
void jiminy_is_exist_list_rows2(void);
extern u8* D_0035f5f8;
extern u8 D_0035f5fc;
extern u8 D_0035f5fd;
void func_002b64d8(u8*);
u8* func_00290948(u8*, s32);
void func_002b6530(u8*);
void func_00293d80(s32);
void Tz__JmSynthe__GetMixData(void);  // 0x002a75c0: definition moved into src/anon/unit_002a7308.cpp
extern u32* jm_new_info_flags;
s32 Tz__JmNewInfo__isCharaNew(s32);
u8* func_00294000(s32);
s32 Tz__JmNewInfo__isWorldCharaNew(s32 id);  // 0x002aa098: definition moved into src/anon/unit_002a99c8.cpp
}

}
namespace w75_h7 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
typedef void (*VFn)(u8*);
typedef void (*FreeFn)(u8*, u8*);
extern u8 dk_treasure_event_info_vtable[];
extern u8 dk_sprite_vtable[];
extern u8 dk_sprite_image_vtable[];
extern u8 dk_obj2d_vtable[];
extern u32 dk_obj2d_heap;
void func_00239870(u8*);
void func_002361d0(u8*);
void dk__Obj2D__dtor_base(u8*);
void dk__TREASURE_EVENT_INFO__dtor_delete(u8* p);  // 0x0031a628: definition moved into src/anon/unit_003197d0.cpp
extern u8 dk_next_exp_vtable[];
void dk__NEXT_EXP__dtor_delete(u8* p);  // 0x0031c838: definition moved into src/anon/unit_0031b9e0.cpp
extern u8 dk_information_window_vtable[];
void func_002d00a0(u8*);
void func_0016bd60(u8*, s32);
u32 func_002d1260(void);
void YS__OBJ__attach(u8*, u32, s32, s32);
void YS__OBJ__set_xyzrot(u8*, V4*);
void func_0016ace0(u8*, V4*);
s32 func_001c0cd8(u8*);
void YS__MOTION__start_2(u8*, s32, f32, f32);
void YS__MOTION__capture(u8*, u8*, s32, f32);
void Ti__MGHachimitsuPlayer__start_special_motion(u8* p);  // 0x002da958: definition moved into src/anon/unit_002da040.cpp
}

}
namespace wcx_retry_r1 {
extern "C" {
extern u8* D_0035f5f4;
typedef void (*VFn)(u8*);
u8 dk_obj2d_is_registered(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void jiminy_leave_list_rows(void);
void jiminy_leave_list_rows2(void);
struct E436 { u8 d[436]; };
extern E436 (*D_0035f5f4b)[2] asm("D_0035f5f4");
void jmsynthe_leave_list(void);  // 0x002a73d0: definition moved into src/anon/unit_002a7308.cpp
}
extern "C" {
extern E436 (*D_0035f604b)[2] asm("D_0035f604");
s32 jiminy_is_exist_list_rows(void);
void jiminy_is_exist_list_rows2(void);
s32 func_002a81a8(void);  // 0x002a81a8: definition moved into src/anon/unit_002a7308.cpp
}

}
namespace wcx_retry_f1 {
extern "C" {
typedef void (*Fn68)(u8*, s32, u32);
u8* kn__ModelMulti__getModel(u8*, s32);  // list_nth_node_rel
u32 __fixunssfsi(f32);
void func_0014b220(u8*, s32, s32, s32, s32);
void func_0014b620(u8*, s32);
extern u8* dk_obj2d_heap;
typedef u8* (*AllocFn)(u8*, s32, s32);
void dk__MISSION_GAUGE__ctor(u8*);
void dk__MISSION_GAUGE__create(u8*, u32, u32, u32, u32, u32, f32);
struct T96 { u8 pad[80]; s32 v; u8 pad2[12]; };
void func_002ba2e8(s32, s32);
void func_001395a8(u8*);
void YS__MESSAGEDRAW__MESSAGEDRAW(T96*, s32, u32, s32, s32);
s32 func_0023aa18(u8*);
void func_00139598(u8*);
// 001544b0: moved to src/anon/unit_00153ea0.cpp
void gauge_enemy_reset_bar_visibility(u8* p);
}

}
namespace wcx_retry_r2 {
extern "C" {
u8* func_00294000(s32);
extern u8* jm_complete_flags;
s32 Tz__JmComplete__isQuestComp(s32 id);  // 0x002ad7d0: definition moved into src/anon/unit_002a99c8.cpp
s32 Tz__JmComplete__isMiniGameComp(s32 id);  // 0x002ad950: definition moved into src/anon/unit_002a99c8.cpp
}
extern "C" {
extern u8* jm_new_info_flags;
s32 Tz__JmNewInfo__isQuestNew(s32);  // test_bit_global_d
s32 Tz__JmNewInfo__isMiniGameNew(s32);  // test_bit_global_c
}

}
