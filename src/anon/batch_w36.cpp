#include "../common/types.h"
#include <stdarg.h>

struct Obj { struct VT { void* f[16]; }* vt; };
typedef void (*VFn)(void*);
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));
struct Blk64 { u32 w[16]; };

extern "C" {
u32 dk__OctCollFile__getPolygon(u32, u32, u32, u32) asm("_Z27dk__OctCollFile__getPolygonjjjj");
void ctarget_00185b00(u32, u32, u32, u32) asm("_Z16ctarget_00185b00jjjj");
u32 YS__NPC__get_start_rtn_action(u32, u32, u32, u32) asm("_Z29YS__NPC__get_start_rtn_actionjjjj");

s32 obj_state_is_5(u8*, s32);
extern s8 D_00457458;
extern u8 D_00457460[];
void func_002fd188(void*);  // pool_alloc_block
void func_00142c88(void);
void dk__OctCollFile__createPolygon(u8*, u32, u8*);  // collect_entry_ptrs_by_halves
extern u8 D_00348d68[];
void func_00149448(u8*);
u32 dk__MapFile__getBopAddress(u8*);
void dk__ObjEntry__setup(u32);
u32 func_001050c8(void);
void dk__Map__create(u8*, u32, u32, u32);
extern f32 D_0034a780;
extern f32 D_0034a784;
extern f32 D_0034a788;
s32 func_001541d8(u8*, u32*, u32);
u32 state_index_0_1_2(u8*, u32);  // state_index_0_1_2
void dk__Sprite__initSqd(u8*, u32, u8*, u32);
s32 func_00197920(u8*);
extern f32 D_00349e14;
s32 func_001ad938(void);
struct Flags34f240 { u32 b0 : 1; };
extern Flags34f240 D_0034f240;
void dk__Sprite__update(u8*);
s32 func_0017e310(u32);
u32 func_001a8bd0(s32);
u32 func_0016a070(u32);
s32 func_001a90a8(u32, u32);
void func_001d7cd0(u8*);
extern u8 D_0034ed78[];
s32 get_byte74(u8*);  // get_byte74
u32 YS__OBJ__get_pos(void);  // obj_get_attach_or_alt
u32 func_0018c490(u8*, u32);
void func_0018c480(u8*, u32);
u8* YS__LIMIT__start_effect(u32, u32, u32, u32);
Q16* func_001dc5f8(u8*);
struct S1c620c8 { u8 pad[96]; s32 a[4]; };
extern S1c620c8 D_01c620c8;
extern s32 D_01c62138;
struct Pair { s32 a, b; };
static inline void pair_clear(Pair* p) { p->a = 0; p->b = 0; }
extern Pair D_01c62140;
void func_00199280(void);
void func_00102c18(u32, u32, void*);
s32 YS__AREAINFO__IsKnown(u32, s32);
extern u32 D_0032de28[][2];
static inline s32 bit_test(const u32* bits, u32 n) { return (bits[n >> 5] & (1 << (n & 31))) != 0; }
extern u32 D_00350790;
extern u8 D_0036d4e8[];
void func_001a5420(u32, u8*, u32);
void func_00239700(u8*);
void func_001abb28(u8*);
u32 YS__FONT__GetSequence(void);  // get_global_1c7cec0
u32 func_001ab800(void);
void YI__SEQUENCE__Init(u8*, u32, u32);
u8* request_pool_block64(void);  // request_pool_block64
extern Blk64 D_01d49388[];

s32 func_0013b9e0(u8* p, s32 b);  // 0x0013b9e0: definition moved into src/anon/unit_0013a8b8.cpp

// Function-local static: guard byte, destructor registered once.
u32 dk__OctCollFile__getPolygon(u32 a0, u32 a1, u32, u32);  // 0x00142208: definition moved into src/anon/unit_00141458.cpp

// 00149c40: moved to src/harata/libdk/area.cpp

f32 func_00153610(f32 x);  // 0x00153610: definition moved into src/anon/unit_00153158.cpp

// 001542c8: moved to src/anon/unit_00153ea0.cpp
void dk__FACE__reload(u8* p, u32 a, u32 b);

void dk__BILLBOARD_BASE__update(u8* p);  // 0x0015aaf8: definition moved into src/anon/unit_0015a810.cpp

void dk__BILLBOARD_PLACE__update(u8* p);  // 0x0015ac68: definition moved into src/anon/unit_0015a810.cpp

// Which side of a plane: (b - a) . n
s32 func_00163828(const f32* a, const f32* b, const f32* n);  // 0x00163828: definition moved into src/anon/unit_001614e8.cpp

// 0017e358: moved to src/yasui/libys/friend.cpp

// 00185b00: moved to src/anon/unit_001855e0.cpp

u32 YS__NPC__get_start_rtn_action(u32 a0, u32, u32, u32);  // 0x0018bbf8: definition moved into src/yasui/libys/npc.cpp

void YS__trap_limit_effect_start_pos(u32* p);  // 0x0018fe80: definition moved into src/anon/unit_0018f140.cpp

// 00199548: moved to src/anon/unit_001991a8.cpp

s32 func_0019eeb8(s32 a, u32 b);  // 0x0019eeb8: definition moved into src/anon/unit_0019ee80.cpp

// 001a5880: moved to src/anon/unit_001a4db0.cpp

// 001abd90: moved to src/anon/unit_001abb28.cpp

// 001c1130: moved to src/anon/unit_001c0638.cpp
Blk64* YS__SELECTOR__SetPauseMode(void);
}



extern "C" {
void func_0016bd60(u8*, u32);
void YS__MOTION__start_2(u8*, u32, f32, f32);
void YS__ACTION_TORNADO__SetDir(u8*);
void func_001c9c00(void);
void YS__SACRIFICE__Return(u32);
extern s32 D_00351f30;
extern u32 D_01d49980[];
void YS__STDOBJ__STDOBJ_base(u8*, u32, u32);
extern u8 D_00352140[];
extern u8 D_01d5b9e0[];
void YS__CROWDOBJ__inc_child(u32);
u8* YS__SUMMON_TABLE__Each(u8*);
s32 func_001a3570(u16);
s32 sa__EVENT__isTT(void);
u32 sa__EVENT__getProjectName(void);  // get_data_1dbd8f8
s32 strncmp(u32, const char*, u32);
extern const char D_003712f0[];
extern u8 D_0035e359;
extern s32 D_0035e360;
extern s32 D_0035e368;
struct Ev32 { s32 type, id, a, b, c, d, e, f; };
extern Ev32 D_01dadc00[];

struct Fn18 { u8 pad[16]; s32 (*f)(Fn18*); u8 pad2[3]; u8 b23; u32 pad3; u32* f28; u8* f32; };

// 001c18d0: moved to src/anon/unit_001c0638.cpp
s32 YS__MASSEFFECT__exec(Fn18* p);

// 001c1d90: moved to src/anon/unit_001c0638.cpp
void YS__ACTION_FLYTORNADO__control(u32, u8* p);

void func_001c9b90(void);  // 0x001c9b90: definition moved into src/yasui/libys/sacrifice.cpp

// 001ce378: moved to src/anon/unit_001cd660.cpp
void func_001ce378(u8* p, u32 a, u32 b);

s32 YS__SUMMON_LEVEL__GetMax(void);  // 0x001d6ec8: definition moved into src/anon/unit_001d68e0.cpp

struct Comp { u8 pad[20]; VFn f; };
struct Mgr { u8 pad[100]; s32 n; u8 pad2[16]; Comp** c; };
// Runs every component's optional update hook.
void func_001e7878(Mgr* p);  // 0x001e7878: definition moved into src/anon/unit_001e0cb8.cpp

void sa__EVENT__set_audio_data(void);  // 0x00232590: definition moved into src/anon/unit_00231500.cpp

// Queues an event record in a 64-entry ring; returns its serial number.
s32 YI__MCARD__queue_make_file(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);  // 0x00234348: definition moved into src/anon/unit_002335e8.cpp

struct Key44 { u8 pad[20]; f32 x, y; u8 pad2[16]; };
struct Ref20 { u8 pad[16]; s32 idx; };
struct Tbl { u32 pad; Key44* keys; Ref20* refs; u16* ranges; };

s32 YI__SPRITE___GetScrollMode(Tbl* t, s32 i);  // 0x002384f8: definition moved into src/anon/unit_002384f8.cpp

struct Ent144 { u32 flags; u32 pad[2]; s32 v; u8 pad2[128]; };
struct Rng36 { u16 first, count; u8 pad[32]; };

s32 YI__SEQUENCE__GetAllFrame(u8* p, s32 i);  // 0x00239b50: definition moved into src/anon/unit_00239988.cpp
}



extern "C" {
s32 sprintf(u8*, const char*, ...) asm("_Z7sprintfjjjj");
s32 vfprintf(u8*, const char*, va_list);  // fprintf_stream_va

extern u32 D_0035ee64;
s32 func_00139d78(u32);
extern u32 D_00372668[];
void func_0023f5b8(u32, u32, u32);
u32 func_00256b68(u32);
extern u32 D_0035f01c;
extern u32 D_0035f04c;
s32 func_0028acc8(u32);
s32 func_0028be58(u32);
u32 func_002570a0(u32);
s32 func_002635d8(u32);
s32 func_00263660(u32);
u8* func_001058e8(void);
extern s8 D_00374188[];
void func_00281f70(u8*, u32, u32);
void Tz__ItemInfo__MakeStockMsg(u8*, u32, u32);
void Tz__ItemInfo__MakeEquipMsg(u8*, u32, u32);
u32 func_00103570(void);
u32 func_001063c0(u32, u32);
void func_00324448(u32);
extern u32 D_0035f600;
extern u32 D_0035f604;
u32* func_002a9d68(void);
extern u8* D_0035f634;
u8 func_00281be0(void);
u32 func_00192048(u32);
void func_00192e50(u32, u32, u32, u32);
struct Ent32 { u32 w[8]; };
struct Stack1e2a5f8 { Ent32 e[32]; s32 free[32]; s32 n; };
extern Stack1e2a5f8 D_01e2a5f8;
void transfer_enqueue(Ent32*, u32, u32, u32, u32, u32, u32);
void YS__MOTION__start_2(u8*, u32, f32, f32);
void func_002c5f78(u8*);
u8* func_001c3748(u32, u8*);
extern s32 D_01e2bfa4;
extern u8* D_01e2bfa0;
void clear_fields_28_48_60(u8*);  // clear_fields_28_48_60
extern f32 D_01e2c048;
void func_001d14b0(u8*, u32);
void YS__ACTION_JUMP__start(u32, u8*);
u32 dma_spr_addr(u32);
void dma_wait_channel_stop(u32*);
s32 DIntr(void);
void EIntr(void);  // ee_intr_get_enable
void sceSifAddCmdHandler(u32, void*, u32);
void func_002f6bd0(void);
extern s32 D_00363da4;
extern s32 D_00363dc8;
extern u8* D_00365c48;
s32 _vfprintf_r(u8*, u8*, const char*, va_list);
void __sinit(u8*);
union FLO;
struct FPN;
void __unpack_d(FLO*, FPN*);
FPN* _fpadd_parts(FPN*, FPN*, FPN*);
double __pack_d(FPN*);

void func_00251ec8(s32 i);  // 0x00251ec8: definition moved into src/anon/unit_00250fb8.cpp

s32 func_00262290(void);  // 0x00262290: definition moved into src/anon/unit_0025f6b8.cpp

s32 func_002637e8(s32 a);  // 0x002637e8: definition moved into src/anon/unit_002632d0.cpp

// Is the current id in the -1-terminated table?
s32 Tz__PartyInfo__isIllegalWorld(void);  // 0x002812e0: definition moved into src/anon/unit_0027f2b0.cpp

void Tz__JmNewInfo__SetSynthesisFlg(void);  // 0x002abdc8: definition moved into src/anon/unit_002a99c8.cpp

// The empty-destructor local keeps the final call from becoming a tail call.
struct NoTail { ~NoTail() {} };

void func_002b1660(void);  // 0x002b1660: definition moved into src/anon/unit_002b0950.cpp

void hash_with_seed_choice(u32 a, u32 b, u32 c, u32 d);  // 0x002b6338: definition moved into src/anon/unit_002b60e8.cpp

// 002baf48: moved to src/anon/unit_002bac78.cpp

// dst = src * s (VU0), then kick a motion.
void worldmap__ActionDash__start(u32, u8* p);  // 0x002c18e0: definition moved into src/anon/unit_002c10e0.cpp

u32 func_002c2598(u32 a, s32 n);  // 0x002c2598: definition moved into src/anon/unit_002c2228.cpp

// 002ec088: moved to src/anon/unit_002eaf38.cpp

struct SFile { u8* p; s32 r; s32 w; s16 flags; s16 file; u8* base; s32 size; u8 pad[60]; u8* data; u8 pad2[8]; };

// sprintf: formats into a string-backed stream.
s32 sprintf(u8* buf, const char* fmt, ...);  // 0x002fee78: definition moved into src/newlib/libc/sprintf.c

// vfprintf: makes sure the stream has an initialised reentrancy struct.
s32 vfprintf(u8* fp, const char* fmt, va_list ap);  // 0x002ffd00: definition moved into src/newlib/libc/vfprintf.c

struct FPN { s32 cls; s32 sign; s32 exp; u64 frac; };
union FLO { double v; u64 u; };

// Soft-float double subtract: a + (-b).
double __subdf3(double a, double b);  // 0x00313ed8: definition moved into src/libgcc/_addsub_df.c
}
