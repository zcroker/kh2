#include "../common/types.h"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

extern "C" {
u32 wtarget_00109450(s32, s32, u32, u32) asm("_Z16wtarget_00109450jjjj");
void wtarget_002e2e50(u32, u32, u32, u32) asm("_Z16wtarget_002e2e50jjjj");

struct Obj;
typedef void (*ObjFn)(Obj*, ...);
struct Obj {
    ObjFn* vt;
};
struct NoTail {
    ~NoTail() {}
};
struct Vec4 {
    f32 x, y, z, w;
} __attribute__((aligned(16)));

void func_0011e350(u8*, u32);
void func_0011c438(u8*);
Obj* func_0011e7e0(u32, Obj*, u32, u32, u32);
void kn__ObjObserver__removeEntry(u8*, u32);
void kn__ObjObserver__update(u8*);
void func_001391c8(u8*, u32, u32);
void YI__IMAGE__Init(u8*, u32);
void YI__IMAGE__InitLoadImage(u8*);  // obj_dispatch_bitfield64
u32 func_00140dc0(void);
extern u8 D_00348710[];
void func_0013fd78(u8*);
void func_0013f558(u8*);
void dk__ObjCamera__update(u8*, u32);
extern u8 D_004574d0[];
void sceGsSetDefStoreImage(u8*, s16, u32, u32, u32, u32, s16, s16);
void func_003058a0(u32);
void sceGsSyncPath(u32, u32);
void sceGsExecStoreImage(u8*, u32);

struct Node11c {
    u8 pad[12];
    Node11c* next;
};

// Releases the pending handle and every queued node, then tears down.
void func_0011c328(u8* p);  // 0x0011c328: definition moved into src/anon/unit_0011c128.cpp

// Visits every match from func_0011e7e0 and calls its slot-4 virtual.
void func_0011e880(u32 a, u32 b, u32 c, u32 d);  // 0x0011e880: definition moved into src/anon/unit_0011c128.cpp

struct Stack135 {
    u8 pad[12];
    s32 count;
    u32 items[32];
};
// Pushes v; when full (32), flushes first.
// 00135bd0: moved to src/naka/libkn/obj_observer.cpp

void dk__SpriteImage__create(u8* p, u32 a, u32 b, u32 c);  // 0x00138650: definition moved into src/anon/unit_00138480.cpp

void func_00140f78(u8* a, u8* b);  // 0x00140f78: definition moved into src/anon/unit_0013fca8.cpp

// 0014dec0: moved to src/anon/unit_0014d680.cpp

struct Job168 {
    u8 pad0[4];
    s32 state;
    u8 ctx[44];
    u32 f52;
    u8 pad56[8];
    u32 result;
    u32 f68;
    u16 pad72;
    u16 n;
};
Job168* func_00168218(void);
void func_0014d430(void);
u32 func_001682f0(void*, u32, u32, u32);
u32 YS__FILE__Read(void*, u32);

// Worker loop: runs queued jobs forever.
// 001685f0: moved to src/yasui/libys/file.cpp

void func_0016ace0(u8*);
void func_0016adc8(u8* p);  // 0x0016adc8: definition moved into src/anon/unit_00169f98.cpp

f32 YS__OBJ__get_bone_matrix(u32, u32, f32*);
// out = m * v (VU0 matrix * vector)
#define MULV(m, v, out) asm volatile( \
    "lqc2 $vf5, 0(%1)\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t" \
    "vmulax.xyzw ACC, $vf1, $vf5x\n\tvmadday.xyzw ACC, $vf2, $vf5y\n\tvmaddaz.xyzw ACC, $vf3, $vf5z\n\t" \
    "vmaddw.xyzw $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%2)" : : "r"(m), "r"(v), "r"(out) : "memory")

Vec4* YS__OBJ__get_bone_pos(Vec4* out, f32 s, u32 a, u32 b);  // 0x0016b478: definition moved into src/anon/unit_00169f98.cpp

extern Vec4 D_01c5f480;
struct Ref173 {
    u32* a;
    u32 b;
    Vec4* v;
};
void trap_obj_bone_pos(Ref173* p);  // 0x00173ce8: definition moved into src/anon/unit_00171e58.cpp

u32 YS__STDOBJ___OVR_check_leave(u8*);
// 001759f0: moved to src/yasui/libys/party.cpp

// 001846a0: moved to src/anon/unit_00183088.cpp

u32 func_00188398(u8*, u32, u32*, u32);
// 00188340: moved to src/anon/unit_00185d10.cpp
u32 YS__ACT__callback(u8* p, s32 i, u32* a2, u32 a3);

void func_00195430(u8*);
void func_00195558(u8* p);  // 0x00195558: definition moved into src/anon/unit_00194790.cpp

void func_00190128(void*);
void* YS__LIMIT_TABLE__GetAutoCommand(u32, u16);
void func_00190878(void*, u32, u32);
void YS__RC_SEARCHER__set(u8*, void*, void*, u32, u32);
u32 func_0019ead0(u8* p, u32 b);  // 0x0019ead0: definition moved into src/anon/unit_0019ea10.cpp

struct E1b8 {
    u8 id;
    u8 pad[3];
    u32 key;
    u32 c, d;
};
struct T1b8 {
    u32 a;
    s32 n;
    E1b8 e[1];
};
extern T1b8* D_01d48d90;
void YS__WORLDFLAG__Set(u8);
void YS__WORLDFLAG__ProgressCallback(u32 key);  // 0x001b8ce0: definition moved into src/anon/unit_001b87a0.cpp

extern u8** D_01d49320;
void func_001bb468(void);
void func_001af2e8(void);
void func_001af360(u32);
// 001bbc30: moved to src/yasui/libys/mission.cpp

s32 func_001c8bb8(s8*);
u64 __udivdi3(u64, u64);  // libgcc 64-bit unsigned divide
extern u32 D_003638d0;
// Picks a random entry from the list filled by func_001c8bb8.
// 0x1c8c38: moved to src/yasui/libys/summon.cpp

u32 func_001e6b90(void);
u32 pppStartPartMng(u32, u32, u32, u32, f32);
void func_001e2c00(u32);
void pppDeleteMng(u32);  // alloc_336_align_171
s32 ryj__EFFECT__start(u32* p, f32 f);  // 0x001dc558: definition moved into src/anon/unit_001dbfd8.cpp

void puts(const char*);
void exit(s32) __attribute__((noreturn));
extern char D_00370748[];
void func_0020e2e8(u32, u8, u16, u32);
void func_0020e548(u8* p, u32 b);  // 0x0020e548: definition moved into src/anon/unit_0020e490.cpp

extern u8* D_0035dcf0;
void func_002278e0(u8*);
void func_00227078(void);  // 0x00227078: definition moved into src/anon/unit_00224780.cpp

u32 sa__EVENT__checkStart(s16);
u32 func_002ba620(void);
void sa__EVENT__set_objcamera_event_in(s16);
extern u8 D_0035de0a[];
extern u8 D_0035de0c[];
extern s32 D_0035de10;
void sa__EVENT__set_bin_seq_objcamera(s16* p);  // 0x00232070: definition moved into src/anon/unit_00231500.cpp

void YI__IMAGE__ClutGray(u8*, f32);
void func_00236bb8(u8* p, f32 f);  // 0x00236bb8: definition moved into src/anon/unit_00236180.cpp

extern u32 D_00349e1c;
extern u8 D_00349e20;
extern u32 D_0035eb54;
extern u8 D_0035eb50;
void func_0014ce20(u32);
void func_0014ce30(u32);
void Tz__MenuCommon__SetOneInter(void);  // 0x0023d320: definition moved into src/anon/unit_0023d260.cpp

u8* YS__ITEM_TABLE__Get(u32);  // table24_find_by_id
s32 func_001a6598(u16);
s32 Tz__CmTop__GetItemFontColor(u32 id, s32 a, u8 b);  // 0x00257158: definition moved into src/anon/unit_00254020.cpp

u8* func_001a8110(u8*);
u32 YS__ITEM__GetCommand(u16);
u32 Tz__CmCustom__Command2Item(u32 key);  // 0x00271870: definition moved into src/anon/unit_002713c8.cpp

extern u8* D_0035f21c;
u32 func_00139d78(u8*);
u32 func_00276b90(void);  // 0x00276b90: definition moved into src/anon/unit_002748a0.cpp

void func_00290580(u8*);
void func_00138c10(u8*, s16);
void func_00290438(u8* p);  // 00290438: moved to src/anon/unit_0028f1e0.cpp

u8* func_002a9d68(u32, u32);
u32 Tz__JmNewInfo__GetAlbumWorldIdx(u32, u32);
// Sets bit `bit` in row a of the bitmap at +68.
void Tz__JmNewInfo__SetAlbumFlg(s32 a, u32 b);  // 0x002aa8e0: definition moved into src/anon/unit_002a99c8.cpp

extern u8* D_0035f620;
// True when flags 0..12 are all set.
u32 Tz__JmComplete__isAnsemComp(void);  // 0x002ad338: definition moved into src/anon/unit_002a99c8.cpp

extern u8* D_0035f680[4];
u32 func_002b56e8(void);  // 0x002b56e8: definition moved into src/anon/unit_002b3ac8.cpp

void dk__BgObj__hideNth(u8);
void dk__BgObj__showNth(u8);
void func_002c1cb0(u8* c, s32 mode);  // 0x002c1cb0: definition moved into src/anon/unit_002c10e0.cpp

// Wraps an angle into [-pi, pi].
f32 float_bucket_index_b(f32 a);  // 0x002d0e10: definition moved into src/anon/unit_002cf260.cpp

void Ti__IntervalVoice__stop(u8*);
void Ti__play_voice_rand(u8*, u32, u8*, f32);
extern u8 D_00362190[];
void Ti__MGOarashiPiglet__game_end(u8* p);  // 0x002d4868: definition moved into src/anon/unit_002d4548.cpp

void Ti__ACTION_PO_JUMP__on_land(u8*, u32);
u8* func_002dc7c8(u32);
void set_float24_scaled(u8*, f32, f32);  // set_float24_scaled
void Ti__ACTION_PO_JUMP__decide_way(u8*, u32, f32, f32);
extern u32 D_00361f60;
void Ti__ACTION_PO_JUMP_TIGGER__on_land(u8* p, u32 b);  // 0x002df470: definition moved into src/anon/unit_002de3c8.cpp

extern Vec4 D_00362e70;
// 002e2e50: moved to src/anon/unit_002e2d18.cpp

void Ts__TRINITY_SHOT_EFFECT__init(u8* p);  // 0x002ed5a8: definition moved into src/anon/unit_002ecdb0.cpp

extern u32 D_003a84d0[512];
// Fills a run of the 512-entry table with val (val 0 clears it all); 1 if nothing changed.
u32 wtarget_00109450(s32 start, s32 count, u32 val, u32);  // 00109450: moved to src/anon/unit_001085a8.cpp

void func_001dc818(u32);
void Ti__MGObj__hibernate(u8* p);  // 0x002d0cf0: definition moved into src/anon/unit_002cf260.cpp
}
