/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 25 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Classes touched: YS::OBJ (2).
 */
#include "../common/types.h"

struct Vq {
    f32 x, y, z, w;
    Vq& operator=(const Vq& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));

struct Vi { f32 x, y, z; u32 w; Vi(f32 a, f32 b, f32 c, u32 d) { x = a; y = b; z = c; w = d; } } __attribute__((aligned(16)));
static inline Vq vsubn(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline Vq vsub(const Vq& a, const Vq& b) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 vlen2(const Vq& a) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
static inline f32 vlen(const Vq& a) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(&a) : "$8", "memory");
    return r;
}
static inline Vq vscale(const Vq& a, f32 s) {
    Vq r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "f"(s) : "$8", "memory");
    return r;
}

extern "C" {

// ---- 00105c68
void pad_lock_all(u32);
void func_0014c9d8(s32);
void func_0014df88(void);
void func_0014e0d8(void);
struct S32b968 { u8 pad[28]; s32 f28; };
extern S32b968 field_mode;
extern char str_ovl_shop_x[];
void YS__FILE__ReadBackReserved(char*, s32, s32);
s32 func_001688b8(void);
void func_00102448(u32, s32);
void func_003058a0(s32, s32);
extern u8 shop_mode[];
void func_01f18014(s32, void*);
// 00105c68: moved to src/common/shop.cpp
// ---- 0010a4d0
struct E10a { u32 f0; u32 f4; u32 f8; u32 pad; u8 v16[64]; u8 v80[64]; u8 v144[64]; u8 v208[64]; u32 f272; u32 pad2[3]; };
extern u32 kn_vu1draw_shadow_queue_count;
extern E10a* kn_vu1draw_shadow_queue;
void vu1draw_model_shadow(u32, void*, void*, u32, void*, void*, u32, u32);
void vu1draw_flush_shadow_queue(void);  // 0010a4d0: moved to src/anon/unit_00109c30.cpp
// ---- 0010b568
void kn__PositionBuffer__entry(u8*, Vq*);
void kn__PositionBuffer__invalidate(u8* a, Vq* b, f32 r) asm("_Z30kn__PositionBuffer__invalidatejjjj");
void kn__PositionBuffer__invalidate(u8* a, Vq* b, f32 r);  // 0x0010b568: definition moved into src/anon/unit_0010b450.cpp
// ---- 0013793c
s32 dk_obj2d_is_registered(u8*);
void func_00139510(u8*);
struct VObj { void (**vt)(VObj*); };
extern VObj* D_00347d5c;
extern s32 D_00347d58;
extern u32 D_00347d60;
void YS__ITEMPIC__FreeImageData(u32);
void dk__TREASURE_EVENT_INFO__destroy(u8* p);  // 0x00137930: definition moved into src/anon/unit_001374c8.cpp
// ---- 001435a0
// Looks up an entry's 2-bit attribute (bits 14-15) in the current table.
struct E143 { u8 pad[14]; u16 h14; };
struct T143 { u8 pad[12]; E143* f12; u8 pad2[4]; u32* f20; };
extern T143* dk_octree_mon_file;
void func_00141980(T143*, u8*);
u32 dk__OctCollFile__selectDownAllPolygon(T143*, u32);
u32 dk__OctCollFile__getOnPolygon(T143*, u32*, u32, u32);
u32 dk__Octree__getSkeltonType(u32 a);  // 0x001435a0: definition moved into src/anon/unit_00142c90.cpp
// ---- 00159b40
void dk__ObjCamera__cancelSubjective(f32);
u8* func_00140df0(void);
void to_161f48_arg1(f32);  // to_161f48_arg1
struct S20 { u32 w[5]; };
extern S20 dk_talk_camera_target;
extern u8 dk_talk_camera_mode;
extern u8 dk_talk_camera_active;
// 00159b40: moved to src/harata/libdk/talkcamera.cpp
// ---- 00178100
extern s32 ys_player_camera_type;
u32 YS__AREAINFO__IsIndoor(void);
void func_00140d38(u32, s32);
void func_001586b8(void);
void dk__LightCycleCamera__start(void);
// 00178100: moved to src/yasui/libys/player.cpp
// ---- 00187a18
u8* YS__ACT__TABLE__search(u32, u32);
u8* YS__ACT__TABLE__find_free(u32);
struct S187 { u32 f0; s16 lo; s16 hi; s16 d; u16 v[11]; };
// Finds (or allocates) a record and fills it.
// 00187a18: moved to src/anon/unit_00185d10.cpp
void YS__ACT__TABLE__add(u32 a, u32 b, s32 c, s32 d, u32* src);

// ---- 00314930: packs an unpacked float (class/sign/exp/fraction) into an f32.
struct Fpn { u32 cls; s32 sign; s32 exp; u32 frac; };
union FU { f32 f; struct { u32 frac : 23; u32 exp : 8; u32 sign : 1; } b; };
static inline int fpn_isnan(Fpn* x) { return x->cls < 2; }
static inline int fpn_isinf(Fpn* x) { return x->cls == 4; }
static inline int fpn_iszero(Fpn* x) { return x->cls == 2; }
f32 __pack_f(Fpn* s);  // 0x00314930: definition moved into src/libgcc/_pack_sf.c

// ---- 0018bd50
// Builds a descriptor for (a, b) and for the global object, then compares them.
struct S18b { u8 pad[12]; u32 f12; u8 pad2[16]; S18b() { f12 = 0; } };
u32 YS__OBJ__search_collision(u32, u32, s32);
void YS__COLLISION__set(S18b*, u32, u32);
s32 state_dispatch_0_1_3(S18b*, S18b*);  // state_dispatch_0_1_3
extern u32 ys_player;
s32 npc_collides_with_player(u32 a, u32 b);  // 0x0018bd50: definition moved into src/yasui/libys/npc.cpp

// ---- 00192a80
s32 YS__MESSAGE__is_control_code(u8*, s32);  // is_byte_lt25
u8* YS__MESSAGE__each(u8*);  // skip_control_codes
// 00192a80: moved to src/yasui/libys/message.cpp
// ---- 00196908
struct E196 { u32 f0; u8* f4; };
extern E196 ys_unitscript_slots[8];
u8* func_0016d080(u32, s32);
void func_0016cce8(u8*, s32, s32, s32, s32);
void func_0016cbc8(u8*, s32, s32, s32);
u32 func_0016cb88(u8*, s32);
s32 YS__UNITSCRIPT__Start(u32 a);  // 0x00196908: definition moved into src/anon/unit_00195d00.cpp
// ---- 00199718
extern u8 area_current;
extern u8* D_01c62148[];
extern u8 D_0031f148[];
u8* bsearch(u32, u8*, u32, s32, u8*);
struct Sub199b { u16 a, b, c; };
struct S199b { u8 b0, b1, b2, b3; Sub199b s; };
static inline void init199(Sub199b* s, u32 a, u32 m) { s->a = a; s->b = m; s->c = m; }
S199b* area_jump_target_build(S199b* p, u32 a, s32 k);  // 0x00199718: definition moved into src/anon/unit_00199688.cpp
// ---- 001b1ab8
struct N1b { u32 f0; N1b* next; u8 pad[32]; };
struct Pool1b { N1b items[16]; s32 freeIdx[16]; s32 nfree; };
struct List1b { N1b* head; N1b* tail; };
extern Pool1b ys_light_pool;
extern List1b ys_light_list;
// 001b1ab8: moved to src/anon/unit_001b14d8.cpp
// ---- 001b9380
struct O1b9 { u8 pad[2228]; O1b9* next; u8 pad2[245]; u8 prio; };
struct List1b9 { O1b9* head; O1b9* tail; };
extern List1b9 ys_obj_list;
static inline O1b9* Next1b9(O1b9* n) { if (!n) return ys_obj_list.head; return n->next; }
void YS__OBJ__link(O1b9* o);  // 0x001b9380: definition moved into src/anon/unit_001b87a0.cpp
// ---- 001b9c90
u32 func_0016a040(u8*);
s32 func_00105300(void);
extern u32 ys_control_off_bits[];
s32 YS__OBJ___OVR_is_control(u8* p);  // 0x001b9c90: definition moved into src/anon/unit_001b9880.cpp
// ---- 001bf930
u32 YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void sound_create_se_at_pos(s32, u32);
void YS__ACTION_PRIZEBOX__land(u32, u8* p);  // 0x001bf930: definition moved into src/anon/unit_001bc568.cpp
// ---- 001c38c0
extern f32 dk_vsync_func_frame_time;
void YS__MOTION__start_2(u8*, s32, f32, f32);
void func_0017f5e0(u8*, s32, s32, f32, f32);
void YS__ACTION_AIRSLIDE__control(u32, u8* p);  // 0x001c38c0: definition moved into src/anon/unit_001c2b58.cpp
// ---- 001c5e88
s32 YS__CROWDEFFECT__is_culling(u8*);
extern Vq D_01d49880;
struct Sub1c5 { u32 a; s32 cnt; u8 pad[8]; };
struct E1c5 { u8 pad[16]; Sub1c5 sub; };
extern E1c5 D_00351680[];
void func_001c5e18(void);
static inline void dec1c5(Sub1c5* s) { s->cnt--; }
void YS__CROWD_M_EX760__ActionLeave(u8* p);  // 0x001c5e88: definition moved into src/anon/unit_001c5b90.cpp
// ---- 001cbc50
u8* YS__SIZEBLOCK__alloc(u8*, s32, void*);  // record_index_calc
void YS__PRIZEEFFECT_PO__PRIZEEFFECT_PO(u8*, u8*, u32, u32, void*, u32);
void func_001cab08(void);
u8* YS__PRIZE_PO__appear(u8* p, u32 a, u32 b, u32 c);  // 0x001cbc50: definition moved into src/anon/unit_001ca8e0.cpp
// ---- 001eed88
static inline f32 rnd01(void) {
    f32 r;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
                 "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1"
                 : "=r"(r) : : "$8");
    return r;
}
f32 ppp_srand_up_cv_vrand2(u8 a);  // 0x001eed88: definition moved into src/anon/unit_001ec098.cpp
f32 ppp_srand_down_cv_vrand2(u8 a);  // 0x001eef90: definition moved into src/anon/unit_001ec098.cpp
// ---- 00229120
void sa__MUSICAL_SCORE_BASE__create(u8*, s32);  // to_1391c8_arg11
u32 sa__MUSICAL__getSuccessNg(void);  // get_global_36daf4
u32 func_0022b9e0(void);
u32 func_0022b720(void);
void dk__Sprite__create(u8*, s32, u32, u32, s32, s32);
void dk__Obj2D__DoubleSuicideOn(u8*);
void dk_sprite_set_parent(u8*, s32);
struct S229 { u8 pad[392]; s32 f392; u32 f396; u32 f400; };
static inline void init229(S229* s, u32 x, u32 y) { dk__Sprite__create((u8*)s, 2800, x, y, 21, 11); s->f396 = 0; s->f392 = 22; }
void sa__MUSICAL_SCORE1__init(u8* p);  // 00229120: moved to src/sasa/musical_score.cpp (linked unit)
// ---- 0022cae8
s32 sa__EVENT__checkStart(s16);
s32 sa__EVENT__isJumpMode(s16);  // flag_query_by_index
u32 sa__EVENT__getEventPriority(void);  // limit_15000_or_25000
u8* func_00102c18(s32, u32, void*);
void sa__EVENT__vibTask(void);
void sa__EVENT__vibTaskFinalizer(void);
u32 func_001050c8(void);
u8* func_001063c0(s32, u32);
void func_0023cd68(u8*);
void YI__VIBRATION__Create(u8*);
void sa__EVENT__set_bin_vib_data(u8* p);  // 0022cae8: moved to src/sasa/event_layout.cpp (linked unit)
// ---- 00249098 / 002b6418
s32 func_002892f8(u32);
s32 func_0028acc8(u32);
void select_clear_items(u32);
extern u32 mumi_top_sel;
extern u32 mumi_sel;
void mumi_clear_select_items(void);  // 0x00249098: definition moved into src/anon/unit_00247ff0.cpp
extern u32 cm_sl_list_sel;
extern u32 cm_sl_confirm_sel;
void Tz__CmSLBase__DeleteSelectorItem(void);  // 0x002b6418: definition moved into src/anon/unit_002b60e8.cpp
// ---- 0026e140
extern u8* selector_sprites;
extern u32 tz_menu_priority;
extern u32 selector_layout;
void func_0028d980(u8*, u32, s32, s32, u32, u32, s32, s32, s32);
u32 YS__MESSAGE__Get(s32);
void Tz__Selector__CreateSeq(s32 i, u32 b, s32 c);  // 0x0026e140: definition moved into src/anon/unit_0026c450.cpp
// ---- 0027a7e0
u8* func_00257770(void);
s32 func_00287bc0(void);
void func_0028dac8(u8*, s32);
void cmability_fade_out_sub_win(void);
s32 func_0028be58(u32);
void func_0028bdb8(u32);
s32 func_0028acb8(u32);
void func_0028aa40(u32);
extern u32 camp_menu_scroll_bar;
extern u32 camp_menu_list_sel;
void cmability_fade_out_list(u8 a);  // 0x0027a7e0: definition moved into src/anon/unit_0027a6d8.cpp
// ---- 0027ad80
s32 cmtop_any_sub_obj_exists(void);
s32 Tz__CmAbility__isExistAbilityList(void);  // 0x0027ad80: definition moved into src/anon/unit_0027a6d8.cpp
// ---- 0027c118
u32 func_002570a0(s32);
void cmability_split_type_index(u32, s32*, s32*);
u8* func_00281180(u32, s32);
extern u32 cm_top_party_info;
extern u8* cm_ability_work;
struct H27c { u16 v : 15; u16 flag : 1; };
struct W27c { u8 pad[4]; H27c h; };
struct E27d { u8 pad[14]; u8 b14; s8 b15; };
void Tz__CmAbility__SetEquip(s32 i, u8 f);  // 0x0027c118: definition moved into src/anon/unit_0027a6d8.cpp
// ---- 002a7d10
struct E2a7 { s16 a, b; };
struct T2a7 { s32 n; E2a7 e[1]; };
extern T2a7* jm_mini_game_work;
extern u32 jiminy_list_sel;
s8* func_00276568(void);
s32 func_0028afa8(u32);
void Tz__Select__SetSelectTop(u32, s32);  // obj_set_signed18
void Tz__JmMiniGame__AdjustPos(void);  // 0x002a7d10: definition moved into src/anon/unit_002a7308.cpp
// ---- 002a8258
struct VObj436 { void** vt; u8 pad[432]; };
extern VObj436 (*jm_mini_game_grid)[2];
void jiminy_leave_list_rows(void);
void jiminy_leave_list_rows2(void);
void jmminigame_leave_list(void);  // 0x002a8258: definition moved into src/anon/unit_002a7308.cpp
// ---- 002a8870
struct E2a8 { u16 h0; u16 h2; u16 h4; u16 h6; };
struct T2a8 { u32 pad[2]; s32 n; u32 pad2; E2a8 e[1]; };
T2a8* func_00294000(s32);
u8* func_001d56c8(u16);
s32 func_00276c18(void);
static inline s32 ok2(u8* v) { return *v < 2; }
static inline s32 bad2(u8* v) { return ok2(v) ^ 1; }
s32 Tz__JmMiniGame__isEnable(s32 a);  // 0x002a8870: definition moved into src/anon/unit_002a8748.cpp
// ---- 002d56a0
u8* func_0016bc20p(u32, s32, s32) asm("YS__OBJ__search_collision");
Vq* func_0016c028v(u32) asm("YS__OBJ__get_pos");
s32 Ti__MGOarashiPlayer__is_contact_piglet_ready(u8* p);  // 0x002d56a0: definition moved into src/anon/unit_002d4548.cpp
// ---- 002e7e58
void func_0016bd60(u8*, s32);
void Ts__trap_obj_tt_ball_blow(u8** p);  // 0x002e7e58: definition moved into src/anon/unit_002e7b10.cpp

}

// ---- destructors and others (C++ part)

struct E16 { u8 d[16]; ~E16() {} };

extern "C" {
void LIGHT__LIGHT(void*);
void LIGHT__dtor(void*);
extern u8 D_00347cc0[];
struct V4 { f32 x, y, z, w; };
extern V4 g_ambient_color;
void ryj__LAST_XEMNUS_LASER__ExecTaskFinalizer(void*);
void menu_obj_destroy_once(void*);
void func_001ddd88(void*);
void func_001070e8(void*);
void func_00106ac8(void*);
extern void* dk_gauge_enemy_vtable[];
extern void* dk_obj2d_vtable[];
extern void* tz_menu_obj_vtable[];
extern void* dk_rect_param_base_vtable[];
}

void light_static_init(int a, int b) asm("_Z17light_static_initii");
// 00135690: moved to src/anon/unit_00134668.cpp

struct Obj1e2 {
    E16 a[10];
    E16 b[10];
    E16 c[200];
    ~Obj1e2() { ryj__LAST_XEMNUS_LASER__ExecTaskFinalizer(this); }
};

struct E408 { void** vt; u8 pad[404]; ~E408() { ((void (*)(E408*))vt[3])(this); } };
struct Base31 { u32 vt; ~Base31() { *(void**)this = dk_obj2d_vtable; } };
struct Obj31c : Base31 {
    u8 pad[44];
    E408 a[6];
    E408 b[32];
    ~Obj31c() { *(void**)this = dk_gauge_enemy_vtable; }
};

struct E320 { u8 pad[192]; u8 m[128]; ~E320() { func_001ddd88(m); } };
struct E400 { u8 pad[256]; u8 m[144]; ~E400() { func_001070e8(m); func_00106ac8(this); } };
struct M784 { u32 vt; u8 pad[780]; ~M784() { *(void**)this = dk_rect_param_base_vtable; } };
struct Obj322 : Base31 {
    u8 pad[28];
    E400 a[4];
    E320 b[4];
    u8 pad2[32];
    M784 m0;
    M784 m1;
    M784 m2;
    ~Obj322() { *(void**)this = tz_menu_obj_vtable; menu_obj_destroy_once(this); }
};

extern "C" {
void ryj__LAST_XEMNUS_LASER__dtor(Obj1e2* p);  // 0x001e2898: definition moved into src/anon/unit_001e0cb8.cpp
void dk__GAUGE_ENEMY__dtor(Obj31c* p);  // 0x0031cf88: definition moved into src/anon/unit_0031b9e0.cpp
void Tz__MenuObj__dtor(Obj322* p);  // 0x00322be0: definition moved into src/anon/unit_00321728.cpp
}
