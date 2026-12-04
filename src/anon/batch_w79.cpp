#include "../common/types.h"

typedef unsigned int u128 __attribute__((mode(TI)));

struct Q16 {
    u128 v;
    Q16() {}
    Q16(const Q16& o) {
        asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
    }
    Q16& operator=(const Q16& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};

struct Q16Pair {
    Q16 v[2];
};

struct E1a5 { f32 f; u8 b4, b5, b6, b7; };

typedef s32 (*VF4)(void*, u8, s32, s32);

typedef void (*VF0)(void*);

typedef s32 (*VF24)(void*, f32*, f32);

struct S1c2 {
    u32 w[8];
    u8 b32[5];
    u8 pad37[3];
    u32 f40;
    u8 b44, b45, b46, b47;
    u8 b48;
    u8 pad49[3];
    u32 f52;
    f32 f56, f60, f64;
    s16 h68, h70, h72, h74, h76, h78, h80, h82;
    u32 f84, f88;
    f32 f92, f96;
    u32 f100, f104;
    f32 f108, f112;
    u32 f116;
};

typedef u8* (*AllocFn)(void*, s32, s32);

struct Ent8 { u32 id; u32 v; };

struct Rec40 { struct Ent8 e[5]; };

typedef void (*DtorFn)(void*);

typedef void (*FreeFn)(void*, void*);

struct S2bb { u8 pad0[16]; u32 f16; u32 f20; u32 f24; u8 pad28[12]; s16 h40; s16 pad42; s16 h44; u8 pad46[2]; u8 state; };

struct E16 { s8 id; u8 pad[15]; };

struct T294 { u8 pad[8]; s32 n; u8 pad12[4]; struct E16 e[1]; };

struct OBv { u32 f0; volatile s32 f4; s32 f8; volatile s32 f12; u8 pad16[32]; volatile s32 f48; u8 pad52[12]; Q16 v64; s32 f80; };

struct VB { u16 a, b, c, d; };

struct K36 { s16 h0; u8 pad[18]; s16* f20; u8 pad24[12]; };

struct KE { s16 h0; s16 h2; u16* f4; };

struct KG { u8 pad[16]; struct K36* f16; u8 pad20[4]; struct KE* f24; };

extern "C" {
void func_001ae590(void*, u32);
void func_001ae4c0(u32, u32, void*);
char** REGION__GetProductCode(s32);  // entry12_34cae4
s32 strncmp(const void*, const void*, u32);
void REGION__Init(s32);
extern u32 D_0033caf8;
void dk__Field2DD__initArea(void);
void func_00103bb0(s32);
u32 func_001050c8(void);
void dk__Obj2D__init(u32);
extern u32 D_0034b278;
void func_00153c60(void);
void dk__Pause__init(void);
void kn__VU1Draw__close(void);
void func_0015df68(void);
void func_00140ce8(void);
void dk__Camera__crossFadeInit(void);
void dk__Camera__createSingleCameraTask(void);
void dk__Camera__createEffectDestroyTask(void);
void dk__BlindCollision__init(void);
extern u8 D_00348d68[];
void func_0014f268(void*);
void dk__LAYER_MAP__init(void*);
void func_0014f208(void);
void func_0014f118(void);
void dk__COMMAND_DRAW__resetBGskip(void);
extern char D_0032bae0[];
extern char D_0032bb10[];
s32 func_001051a0(const char*, const char*);
s32 YS__MISSION__IsActivate2d(void);
void func_0015b2d0(void);
void dk__COMMAND_DRAW__setBGskip(void);
void func_00192290(u8, s32);
void YS__WINDOW__Init(void);
void func_001b8348(void);
void YS__VM__Init(u32);
void YS__TARGET__Init(void);
void func_001b9230(void);
void func_0017dec0(void);
void YS__ENEMY__Init(void);
void func_001aeae0(void);
void YS__UNITSCRIPT__Init(void);
void func_001a0bc0(void);
void YS__ATTACK__Init(void);
void YS__MAGIC__Init(void);
void YS__SIGNAL__Init(void);
void YS__TEAMWORK__Init(void);
void YS__LIGHT__Init(void);
void YS__BLUR__Init(void);
void YS__LIMIT__Init(void);
void YS__PLAYER__AreaInit(void);
void YS__SUMMON__Init(void);
void func_001d3b60(void);
void YS__EVENT_SKIP__ResetSkipFlag(void);
void YS__EFFECT__Init(void);
void YS__ITEM_EFFECT__Init(void);
void YS__PRIZE__Init(void);
void func_001b24c0(void);
void YS__UNIT__ActivateAll(void);
s32 dk__Octree__intersectLineCamera(Q16Pair*, Q16*, void*, s32*);
Q16* YS__OBJ__get_pos(void*);  // obj_get_attach_or_alt
s32 func_0019b3d0(void*, Q16*);
void func_0018c438(void*);
s32 func_0019b308(void*);
void YS__NPC__RTN_ACTION__lot(void*, Q16*, u32, s32, s32, f32, f32);
extern s32 D_0035037c;
s32 YS__EVENT__exec(s32);
void YS__EVENT__dtor(void*);
void func_00105110(void*);
extern s32 D_01c61b40;
s32 func_001991a8(s32, s32);
void TASK__kill(void*);
extern struct E1a5 D_0036d578[];
void YS__PARTY__prize_recov(void*, f32);
void YS__BTLOBJ__add_mp(void*, u8, s32);
void YS__PLAYER__add_drive(void*, f32);
void func_001d6110(u8, void*);
void dk__INFORMATION__openGetMunny(u8);
void func_00242500(u8);
s32 func_002f79c8(s32);
s32 sceCdRead(u32, u32, void*, void*);
void to_306698_arg10(void);  // to_306698_arg10
void func_001ae620(void);
s32 func_002f7dc8(void);
void func_001ae650(void);
extern u8 D_00350ca0[];
extern s32 D_00350c88;
s32 func_00139d78(u32);
extern u32 D_0035ed00;
extern u8* D_0035ed10;
extern u32 D_0035ece8;
void memset(void*, s32, u32);
u32 func_002891e8(u32);
s32 func_00244ee8(u32);
void func_00139858(s32);
void func_001398d0(s32);
u8* func_001d56c8(s32);
u32 YS__MESSAGE__Sprintf(u8*, void*, u32);
s32 func_00192b30(u32);
u32 func_00192048(u16);
void func_00192c90(u32, u8*);
extern u8 D_00371958[];
s32 func_00257070(s32);
s32 func_00257088(s32);
s32 func_0028afa8(u32);
s32 func_002892f8(u32);
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32);
void Tz__Select__SetSelectTop(u32, s32);  // obj_set_signed18
extern u32 D_0035f01c;
void YS__PLAYER__move_stop(void*, void*);  // clear_vecs_three
void func_00178cf8_1(void*) asm("YS__PLAYER__move_stop");
u32 func_0016a020(u32);
s32 func_002c5d38(void*, u32);
void func_002c8648(void);
void func_002ca0a8(void);
void YS__TARGET__get_pos(Q16*, void*);  // vec4_from_arg
void func_0016aef0(void*, Q16*);
void func_002c5190(void*);
void func_002c17a0(void);
extern void* D_00361f60;
u8* func_002d1878(void*);
void func_00187750(void*);
extern f32 D_00349e10;
f32 fabsf(f32);  // fabsf
void func_00144450(f32*);
void YS__OBJCLSN__calc_bounding_box(void*, f32*);
void YS__OBJ__get_dir(Q16*, void*);
s32 func_00180cd0(void*);
f32 func_002f8ad0(f32, f32);
extern u8* D_00347f80;
extern u8 D_0035e050[];
extern u8 D_00347f98[];
extern u8 D_00347e60[];
void func_0031a838(void*);
void func_00239700(void*);
void sa__MUSICAL_GAUGE3__create(void*);
extern u8 D_0035e340[];
extern u8 D_00347e80[];
void func_002361a0(void*);
void func_0022bda0(void*, s32, s32);
extern s32 D_0035de64;
extern s32 D_0035f680[];
extern struct Rec40* D_0035f660;
u32* entry_ptr_12(u32);
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, s32, u32, s32, u32);
void YS__MESSAGEDRAW__draw(void*, s32, s32, s32);
extern u8 D_0035e238[];
void func_00239870(void*);
void dk__Obj2D__dtor_base(void*);
void SE3D__checkVolume(void*);
void func_002b7c34(u32, u32, s16, s16);
s32 se3d_node_is_playing(void*);
void func_002bb5f8(void*);
void func_002b7cec(u32, u32, s16, s16);
void SOUND__destroySe(u32, s32);
extern s32 D_0034dcc0[];
extern s32 D_0034dcc8[];
s32 func_0016ffc8(void*);
u8* YS__SAVERAM_BATTLE__get_formram(void*, s32);
s32 YS__ANTI_FORM__IsAnti(void*, void*);
s32 func_001917c0(void);
s32 YS__ANTI_FORM__IsFinal(void*);
void YS__ITEM__GetBackyard(s32, s32);
extern u8* D_00352130;
extern u8 D_0032e020[];
struct T294* func_00294000(s32);
s32 func_002941a8(void*);
s32 func_00276c18(void);
void* YS__OBJ__search_collision(u32, s32, s32);
void YS__FADE__start(void*, f32, f32, f32);
extern struct KG* D_01d9e6e4;
union FH { f32 f; s16 h; };
void sceVu0ApplyMatrix(union FH*, void*, union FH*);
void* func_0014e638(void*);
void* ptr_add752(void*);  // ptr_add752
void func_00166968(void*, s32, s32, s32, s32, s32, s32, s32);
void func_0014db78(void*, s32, s32, s32, s32, s32, s32);
void store_3bytes_470(void*, s32, s32, s32);  // store_3bytes_470
void store_byte_473(void*, s32);  // store_byte_473
void func_0014dd18(void*);
void func_0014e2c0(void*);
void func_00102788(u32, s32, s32, void (*)(void));
void func_0014df48(void);
extern u8 D_00349f00[];
extern u32 D_0032b91c;
void dk__GAUGE_PLAYER__checkHPold(u32);
void func_00138c10(u32, u32);
u32 table_word_indexed_by_3(u32, s32);  // table_word_indexed_by_3
void dk__FACE__setFaceType_2(u32, s32, u32);
s32 func_001581a8(u32);
s32 func_002ba358(void);
void sound_se_alert_play_on(void);

static inline void vu0_scaled(Q16& r, const Q16& v, f32 s) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\t"
                 "vmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&v), "f"(s) : "$8", "memory");
}

static inline void vu0_sub(Q16& r, const Q16& a, const Q16& b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
}

static inline void vu0_normalize_f1(Q16& v) {
    asm volatile("lqc2 $vf1, 0(%0)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\t"
                 "vaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\t"
                 "vaddq.x $vf2, $vf0, Q\n\tmtc1 $8, $f1\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\t"
                 "vmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&v) : "$8", "$f1", "memory");
}

static inline bool is_up(u8* o) { return *(f32*)(o + 52) > 0.0f; }

static inline u8* alloc_obj(s32 size) {
    u8* a = *(u8**)(D_00347f80 + 20);
    return (**(AllocFn**)a)(a, size, 0);
}

static inline bool is_big(s32 id) { return id >= 10000; }

static inline void sub_clamp(u8* e, s32 d) {
    s32 x = *(s32*)(e + 4) - d;
    if (x < 0) x = 0;
    *(s32*)(e + 4) = x;
}

// 00105b58: moved to src/common/region.cpp

// 00149cb8: moved to src/harata/libdk/area.cpp

void YS__AreaStart(void);  // 0x00169210: definition moved into src/anon/unit_00168aa0.cpp

// 00159240: moved to src/anon/unit_00159240.cpp

void YS__NPC__check_in_zone(u8* p);  // 0x0018b7f8: definition moved into src/yasui/libys/npc.cpp

void YS__EVENT__ExecTask(void* a);  // 0x00197a00: definition moved into src/anon/unit_00195d00.cpp

// 001a52a8: moved to src/anon/unit_001a4db0.cpp

void func_001ae4c0(u32 a, u32 b, void* c);  // 0x001ae4c0: definition moved into src/anon/unit_001ada38.cpp

void Tz__HEFT__UpdateScore(void);  // 0x00244b38: definition moved into src/anon/unit_00242478.cpp

void Tz__CmAbility__AdjustInitCurPos(void);  // 0x0027c2f8: definition moved into src/anon/unit_0027a6d8.cpp

void worldmap__Player__landingWorld(void* a, u32* b);  // 0x002c5c50: definition moved into src/anon/unit_002c53c8.cpp

// Interpolates between two keys by the current time.
f32 Ti__MGOarashiPo__get_separate_speed(u8* p);  // 0x002d60e8: definition moved into src/anon/unit_002d4548.cpp

void Ti__MGHachimitsuGopher___OVR_pre_exec(u8* p);  // 0x002daee8: definition moved into src/anon/unit_002da040.cpp

Q16* Ti__MGOarashiGimObj__get_appear_przie_pos(Q16* out, u8* o);  // 0x002d38e8: definition moved into src/anon/unit_002d2498.cpp

// Flat (y = 0) unit direction from the target to the actor, or the reversed facing.
Q16* YS__ATTACK__get_dir(Q16* out, u8* o, void* a);  // 0x0018d840: definition moved into src/anon/unit_0018d050.cpp

// 0017fe10: moved to src/yasui/libys/motion.cpp

void YS__ABILITY__init(struct S1c2* p, u32 a);  // 0x001c2f90: definition moved into src/anon/unit_001c2b58.cpp

void sa__MUSICAL_GAUGE3__init(void);  // 00228e58: moved to src/anon/unit_00228618.cpp (linked unit)

void sa__EVENT__last_countdown(void);  // 0022c108: moved to src/sasa/event_countdown.cpp (linked unit)

void Tz__CmSLBase__DrawListMess(s32 x, s32 y, s32 a2, s32 a3, s32 key);  // 0x002b6138: definition moved into src/anon/unit_002b60e8.cpp

// Deleting destructor: tears down the member arrays, then frees through the allocator.
void func_00322608(u8* p);  // 0x00322608: definition moved into src/anon/unit_00321728.cpp

void func_002bbbc8(struct S2bb* p);  // 0x002bbbc8: definition moved into src/anon/unit_002bb8b0.cpp

void YS__CACHE_BUFF__HEADER__clear(u8* p);  // 0x00170018: definition moved into src/anon/unit_0016e8f8.cpp

s32 YS__ANTI_FORM__CheckForm(void* a, s32 b);  // 0x001d61b8: definition moved into src/anon/unit_001d4f40.cpp

s32 Tz__JmWorldSel__GetId2CurPos(s32 id);  // 0x002952f8: definition moved into src/anon/unit_00292e60.cpp

// 001b0798: moved to src/yasui/libys/lookat.cpp

void pppVertexAttend(u8* base, u8* a1, u8* a2);  // 0x001e9c28: definition moved into src/anon/unit_001e8ac8.cpp

}

// 0014dfa8: moved to src/anon/unit_0014d680.cpp

// 001574f8: moved to src/anon/unit_00153ea0.cpp
