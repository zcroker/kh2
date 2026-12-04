#include "../common/types.h"
// ---- 00103590
extern "C" {
void MENU__CreateAllocator_2(void*, u32);
void* func_00106178(void*, u32);
void* func_00104288(void);
u8* YS__CACHE_BUFF__FixAlloc(u32);  // alloc_align128
extern void* D_0032ba14;
extern void* D_0032ba18;
extern s32 D_0032ba24;
extern u8 D_0032ba30;
extern s32 D_003a6a50;
extern u8 D_01f18014[];
extern u8 D_01f4a014[];

// Sets up the menu allocator: uses the given buffer, or picks one by menu mode.
// 00103590: moved to src/common/unit_001031b0.cpp
}
// ---- 00110500
extern "C" {
void func_0010e810(u8*, u8*);
f32 kn__Friend__getMoveSpeed(u8*, s32);  // float2_get_by_index
extern u8* D_00341708;

static inline f32 vlen(void* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\t"
                 "vaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2 $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(v) : "$8");
    return r;
}

void kn__Friend__followPlayer(u8* p);  // 0x00110500: definition moved into src/anon/unit_0010fea0.cpp
}
// ---- 00136560
extern "C" {
s16* get_global_1c9408c(void);  // get_global_1c9408c
void* sound_get_wave_filename(s32);
void* func_00136790(void*, u32*);
void dk__BGSE__readFileThread(void*, void*, void*);
void func_002ba5d0(void*, u32);
void sound_wait_transfer(void*);
void func_001367c8(void*);
void func_001364b8(void*, s32, s32);
extern s16 D_003b8b2c[];

// 00136560: moved to src/harata/libdk/bgse.cpp
}
// ---- 00137fb8
extern "C" {
void func_0031a830(void*);
void func_0031a838(void*);
void func_0031a350(void*);
void func_00239700(void*);
void dk__TREASURE_INFO__create(void*);
extern u8* D_00347f80;
extern u32 D_00347d70[];
extern u32 D_00347f98[];
extern u32 D_00347e60[];
extern u32 D_00347db0[];
extern u8* volatile D_00347d64;
}
typedef u8* (*AllocFn)(void*, u32, u32);

void u_call0_00137fb8(void);  // 0x00137fb8: definition moved into src/anon/unit_001374c8.cpp
// ---- 00140500
extern "C" {
f32 func_0017ce10(f32);
void fmatrix_set_identity(f32*);
void func_0011b6d8(f32*, f32);
void func_0011b720(f32*, f32);
extern f32 D_004573f0;
extern f32 D_004573f4;
}
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));

static inline void qcopy(V4* d, V4* s) {
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline void mulv(V4* out, f32* m, V4* v) {
    V4 t;
    asm volatile("lqc2 $vf5, 0(%1)\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\t"
                 "vmaddw.xyzw $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%2)" : : "r"(m), "r"(v), "r"(&t) : "memory");
    qcopy(out, &t);
}
static inline void addv(V4* out, V4* a, V4* b) {
    V4 t;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&t), "r"(a), "r"(b) : "memory");
    qcopy(out, &t);
}

extern "C" {
void dk__ObjCamera__calcSubjective(u8* p);  // 0x00140500: definition moved into src/anon/unit_0013fca8.cpp
}
// ---- 00156d20
extern "C" {
u32 func_00158290(u8*);
u32 func_0013a7e8(s32);
u32 func_0013d7e0(void);
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*);
u32 func_00155fc0(u8*);
void func_00138c10(u8*, u32);
s32 dk__Obj2D__checkDoubleCreate(u8*);
void dk__Sprite__create(u8*, s32, u32, u32, s32, u32);
void func_001396b0(u8*);
void func_0031a260(u8*, s32);

// 00156d20: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_PLAYER__returnNormal(u8* p);
}
// ---- 0015bab8
extern "C" {
void func_0014b1e0(u8*, s32, s16);
void dk__RectScis__setScis(u8*, s32, s16, s32, s32);

void dk__RadarRect__updateRect(u8* p);  // 0x0015bab8: definition moved into src/anon/unit_0015bab8.cpp
}
// ---- 00179308
extern "C" {
u32 func_00177860(u8*);
s32 YS__ABILITY__get_level(u32, s32);
s32 YS__OBJ__is_jump(u8*);  // obj_is_enabled
s32 YS__OBJ__can_control(u8*);  // vtable_call_slot64_flags
u8* to_1ce2a0_index_minus1(s32);  // to_1ce2a0_index_minus1
f32 func_00184a90(u8*);
u8* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void func_0016bd60(u8*, s32);

static inline u8 busy(u8* p) {
    u8 r = 0;
    if ((*(u32*)(*(u8**)(p + 12) + 8) & 2) || (*(u32*)(p + 352) & 0x40)) r = 1;
    return r;
}

// 00179308: moved to src/yasui/libys/player.cpp
}
// ---- 00198ee8
extern "C" {
s32 func_00181500(u32);
void func_00181178(u32);
void YS__MENUFLAG__Set(s32);  // set_bit_in_array_b
u32 YS__TREASURE__TABLE__GetEvent(u32);
void func_001a8438(u32);
void func_0019b2b0(u32);
void func_0019b2d8(u32);

struct Ent198 {
    u16 type : 2;
    u16 id : 13;
};

struct Obj198 {
    s32 state;
    u32 _4;
    u32 se;
    s32 bgm;
    u8 _10[8];
    s32 nres;
    u32* res;
    Ent198 ents[7];
    s16 nents;
};

// 00198ee8: moved to src/anon/unit_00198e40.cpp
}
// ---- 001bf168
extern "C" {
void func_00169398(u8*, u32, u32*, s32, u32, f32);
void func_0016bd60(u8*, s32);
extern u32 D_003638d0;
extern u32 D_003512e8[];

static inline f32 frand(void) {
    u32 s = D_003638d0 * 69069;
    D_003638d0 = s;
    return (f32)s * 2.3283064e-10f;
}
static inline f32 rrange(f32 lo, f32 hi) {
    return lo + frand() * (hi - lo);
}

void func_001bf168(u8* p, u32* src, u32 arg, u32 owner, f32 f);  // 0x001bf168: definition moved into src/anon/unit_001bc568.cpp
}
// ---- 001c0d38
extern "C" {
s32 func_001c0cd8(u8*);
void func_001c0e60(u8*);
void func_0016bd60(u8*, s32);
}

struct Node1c0 {
    u8 _0[236];
    Node1c0* next;
};
struct List1c0 {
    Node1c0* head;
    Node1c0* tail;
};

static inline u8 busy2(u8* p) {
    u8 r = 0;
    if ((*(u32*)(*(u8**)(p + 12) + 8) & 2) || (*(u32*)(p + 352) & 0x40)) r = 1;
    return r;
}

#define p ((u8*)self)
#define owner ((u8*)own)
// 001c0d38: moved to src/anon/unit_001c0638.cpp
u8* YS__OBJ__attach(u32 self, u32 own, u32 a, u32 b);
#undef p
#undef owner
// ---- 001f04a8
extern "C" {
void func_001f0430(u8*, f32*);
f32 to_2f9a38(f32, f32);  // to_2f9a38
extern s32 D_01d9ea9c;
extern u8* D_01d9e6e0;
extern s32 D_01d9eab4;

void pppDrawMdlLoop(u8* self, u8* ent, u8* desc);  // 0x001f04a8: definition moved into src/anon/unit_001ef780.cpp
}
// ---- 00225898
extern "C" {
s32 sa__EVENT__checkStart(s32);
s32 ssl_bgm_play_pending_count(s32);
void SOUND__bgmStop(s32);
u32 SOUND__getBgmFileName(s16);
u8* sa__EVENT__get_read_wk_by_name(u32, s32);
u32 sound_get_bgm_wave_filename_from_header(u32, u32*);
void func_002bd230(u32, s16);
void bgm_slot_set_id(s32, s16);  // entry16_set_word0
void bgm_slot_set_cur(s32, s16);
void bgm_slot_set_volume(s32, s32);  // entry16_set_field8
void func_00225738(void);
void transfer_request(s32, s32, u32, u32, void (*)(void), u8*);

void sa__EVENT__set_bgm_send(u8* p);  // 0x00225898: definition moved into src/anon/unit_00224780.cpp
}
// ---- 00226ac0
extern "C" {
s32 func_00197920(void);
void func_00226ea0(void);
void sa__EVENT__event_init(s32);
void func_00227130(u32);
void sa__EVENT__event_task_create(s32);
void func_002272a8(void);
extern u32 D_0035de8c;
extern u32 D_0035de18;
extern u32 D_0035de80;
extern u32 D_0035de68;
extern u32 D_0035de6c;
extern u32 D_0035de84;
extern u8 D_0035de14;
extern f32 D_0035de48;
extern u32 D_0035de88;
extern u8 D_0035de15;
extern u8 D_0035de0c;
extern u8 D_0035de44;

s32 sa__EVENT__event_run(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);  // 0x00226ac0: definition moved into src/anon/unit_00224780.cpp
}
// ---- 0022ea28
extern "C" {
s32 sa__EVENT__checkStart(s32);
u32 sa__EVENT__getEventPriority(void);  // limit_15000_or_25000
u8* func_00227d10(s16);
void YS__OBJ__is_valid(u32);  // list_contains_ptr
s32 sa__EVENT__isJumpMode(s16);  // flag_query_by_index
void func_0022e998(void);
void sa__EVENT__objTurnTaskFinalizer(void);
u8* func_00102c18(s32, u32, void (*)(void));
u32 func_001050c8(void);
u8* func_001063c0(s32, u32);
f32 func_00227c78(u8*);
void dk__Turn__start(u8*, u32, s32, f32, f32);
void func_0016aeb8(u32, f32);

union Slot { u8* p; s16 h; };

void sa__EVENT__set_turn_seq(u8* p);  // 0x0022ea28: definition moved into src/anon/unit_0022d358.cpp
}
// ---- 00243e30
extern "C" {
s32 func_00139d78(void*);
s32 func_0023f0c0(void*);
void func_0023f070(void*, s32, s32);
s32 func_0028acc8(void*);
void func_0028ab20(void*);
u32 func_002891e8(void*);
s32 func_00244ee8(u32);
void func_0028da70(void*, s32);
extern void* D_0035ecf0;
extern void* D_0035ecf4;
extern void* D_0035ecf8;
extern void* D_0035ecfc;
extern void* D_0035ed00;
extern void* D_0035ece8;
struct Ent243 { s16 a, b, mot; };
extern Ent243 D_00371968[];

void Tz__HEFT__LoopAll(void);  // 0x00243e30: definition moved into src/anon/unit_00242478.cpp
}
// ---- 00243f48
extern "C" {
s32 func_00139d78(void*);
s32 func_0028acc8(void*);
void func_0028abe0(void*);
void func_00244db8(void);
void func_0028ce38(void);
extern void* D_0035ecf0;
extern void* D_0035ecf4;
extern void* D_0035ecf8;
extern void* D_0035ecfc;
extern void* D_0035ed00;
extern void* D_0035ece8;
extern void* D_0035ecec;
}
typedef void (*VFn243)(void*);
#define VCALL20(o) (*(VFn243*)(*(u8**)(o) + 20))(o)

extern "C" {
void Tz__HEFT__LeaveAll(void);  // 0x00243f48: definition moved into src/anon/unit_00242478.cpp
}
// ---- 00268b30
extern "C" {
u8* func_00257770(void);
s32 func_00287bc0(void);
u32 func_002570a0(s32);
u32 Tz__CmEquip__GetItemTbl(u32, s32);
u16* YS__ITEM_TABLE__get_param(u32);
u16* YS__ITEM_TABLE__Get(u16);  // table24_find_by_id
u32 func_00257140(s32);
void func_0028d980(u8*, s32, u32, u32, u32, u32, s32, s32, s32);
u32 func_00192048(u16);
void func_0028dcc0(u8*, u8*);
void func_00139620(u8*);
void func_001395f8(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
u32 func_0023aa98(u8*);
void func_00138c68(u8*, u32, u32);
extern u32 D_0035ef64;
extern u32 D_0035ef68;
extern u32 D_0035f03c;

void Tz__CmEquip__SetupTitleAbility(s32 idx);  // 0x00268b30: definition moved into src/anon/unit_00268b30.cpp
}
// ---- 00284538
extern "C" {
s32 func_00139d78(void*);
s32 func_0028acc8(void*);
extern u8* D_0035f2c8;
extern u8* D_0035f2cc;
extern u8* D_0035f2d8;
extern u8* D_0035f2dc;
}
typedef void (*VFn284)(u8*);
#undef VCALL20
#define VCALL20(o) (*(VFn284*)(*(u8**)(o) + 20))(o)

extern "C" {
s32 func_00284538(void);  // 0x00284538: definition moved into src/anon/unit_00284220.cpp
}
// ---- 0029e808
extern "C" {
s32 func_00276638(s32);
u8* func_0029da68(s16);
void Tz__MenuObj__GetRot(f32*, u32, s32);
s32 func_0029ec40(u16);
double fptodp(f32);  // float_to_double
s32 dpcmp(double, double);  // double_compare
void func_0023e8d8(u32, s32, f32);
extern s16* D_0035f5ac;
extern u32 D_0035f5bc;

void Tz__JmDic__ZoomYrot(s32 dir);  // 0x0029e808: definition moved into src/anon/unit_0029d008.cpp
}
// ---- 002a4470
extern "C" {
u8* func_002766d0(void);
void func_00138c78(u8*, u32*, u32*);
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32);
void func_00139620(u8*);
void func_0028dcc0(u8*, u8*);
void func_00138c68(u8*, u32, u32);
void Tz__Jiminy__CreateCursor(s32, u8*);
void func_002759e8(u8*);
s32 Tz__JmTreasure__Cur2WorldId(s32);
void func_00138c10(u8*, u32);
extern u8* D_0035f5e4;
extern u8* D_0035f5e8;
extern s32 D_0035f3d4;
extern u32 D_0035f148;
extern u32 D_0035f14c;
extern u32 D_0035f210;

void Tz__JmTreasure__CreateCursor(void);  // 0x002a4470: definition moved into src/anon/unit_002a40c8.cpp
}
// ---- 002eaf48
extern "C" {
void Ti__Path__get_current_dir(void*, u32);
void YS__OBJ__get_dir(void*, u8*);
double fptodp(f32);  // float_to_double
s32 dpcmp(double, double);  // double_compare
void* func_002cb8b8(u32);
void* func_002cb8e0(u32);
u8* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void func_002cb7a0(u32, s32, void*);
}
struct V4e { f32 x, y, z, w; } __attribute__((aligned(16)));

static inline void qcopy(V4e* d, void* s) {
    if (d != s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
static inline f32 vdot(V4e* a, V4e* b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\t"
                 "vaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0"
                 : "=f"(r) : "r"(a), "r"(b) : "$8", "memory");
    return r;
}

extern "C" {
// 002eaf48: moved to src/anon/unit_002eaf38.cpp
}
// ---- 002e71a0
extern "C" {
u32 func_002e64e8(u8, u8, u32);
u8* Ti__Afp__getData(u32, u32);  // list_advance_count
}
struct Skel2e7 {
    u32 id;
    u8* mats;
};

static inline void mcopy4(void* d, void* s) {
    asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                 "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                 : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
static inline void mmul(void* d, void* a, void* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\tvmaddw.xyzw $vf5, $vf4, $vf5w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf6x\n\tvmadday.xyzw ACC, $vf2, $vf6y\n\tvmaddaz.xyzw ACC, $vf3, $vf6z\n\tvmaddw.xyzw $vf6, $vf4, $vf6w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf7x\n\tvmadday.xyzw ACC, $vf2, $vf7y\n\tvmaddaz.xyzw ACC, $vf3, $vf7z\n\tvmaddw.xyzw $vf7, $vf4, $vf7w\n\t"
                 "vmulax.xyzw ACC, $vf1, $vf8x\n\tvmadday.xyzw ACC, $vf2, $vf8y\n\tvmaddaz.xyzw ACC, $vf3, $vf8z\n\tvmaddw.xyzw $vf8, $vf4, $vf8w\n\t"
                 "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}

// Builds a bone's model matrix by walking up its parent chain.
f32* ctarget_002e71a0(u32 out_, u32 skel_, u32 a, u32 b);  // 0x002e71a0: definition moved into src/anon/unit_002e5f70.cpp
