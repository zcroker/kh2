#include "../common/types.h"

struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

extern "C" {
void func_00134508(s32, s32) asm("_Z13func_00134508ii");
void u_call0_0018d790(void) asm("_Z16u_call0_0018d790v");
void YS__STDOBJ___OVR_post_exec(u32, u32, u32, u32) asm("_Z26YS__STDOBJ___OVR_post_execjjjj");
u32 YS__LIBRETTO__exec(u32, u32, u32, u32) asm("_Z18YS__LIBRETTO__execjjjj");
void pppMemClear(u32, u32, u32, u32) asm("_Z11pppMemClearjjjj");
void Tz__MenuCursor__SetPri(u32, u32, u32, u32) asm("_Z22Tz__MenuCursor__SetPrijjjj");

s32 func_00139d78(void*);
Vec4* YS__OBJ__get_pos(void*);  // obj_get_attach_or_alt

void YS__CACHE_BUFF__WaitFlush(void);
void func_003058a0(s32);
void func_01f18014(s32, void*);
void func_00170c00(u32);
void func_00170320(s32);
extern u8 D_0032ba90[];
extern u32 D_0032bac0;
extern u32 D_0032babc;
extern u32 D_0032bac4;
// 001044f0: moved to src/common/gumimenu.cpp

extern u8 D_00347c88[];
void func_00133570(void*);
void func_00133590(void*);
void func_00134508(s32 a, s32 b);  // 0x00134508: definition moved into src/anon/unit_00133cf0.cpp

// Transforms v by the 4x4 matrix m, divides by w and converts to integer
// screen coordinates (offset by 1792/1840) in a static buffer.
extern s32 D_003b8b40[4];
s32* dk__Obj2D__get2DPos(Vec4* v, Vec4* m);  // 0x0013a178: definition moved into src/anon/unit_001393c8.cpp

// Takes a slot (784 bytes each) from a free-index pool and initialises it.
struct Pool13a { u8 pad[28224]; s32 free[36]; s32 n; };
extern u8* D_00348058;
u8* dk__COMMAND_ONE__start(u8*, u32, u32, u32, u32, u32, u32);
u8* func_0013aca0(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);  // 0x0013aca0: definition moved into src/anon/unit_0013a8b8.cpp

struct S13e { u8 pad[388]; s32 f388; u8 pad2[56]; u8 sub[16]; };
void func_00138c10(void*, s32);
void func_00139510(void*);
void dk__LockOn__end(S13e* p);  // 0x0013e4b8: definition moved into src/anon/unit_0013dfb8.cpp

struct N160 { u8 pad[128]; N160* next; u8 pad2[292]; s32 key; };
extern N160* D_004f3b38;
void dk__BgObj__show(N160*);
static inline N160* Next160(N160* n) { if (!n) return D_004f3b38; return n->next; }
// 00160e50: moved to src/harata/libdk/bgobj.cpp

union U173 { f32 f[4]; u32 u[4]; } __attribute__((aligned(16)));
extern U173 D_01c5f480;
f32 func_00184a90(void*);
void YS__trap_obj_step_pos(u32* p);  // 0x00173f08: definition moved into src/anon/unit_00171e58.cpp

s32 func_0017df70(void);
u8* func_0016e920(s32);
u32 YS__OBJENTRY__GetCacheBuffStatus(s32, u8*);
// 0017dfc8: moved to src/yasui/libys/friend.cpp

void Ti__Path__get_next_movement(Vec4*, u32, Vec4*, u8*);
// 001850a0: moved to src/anon/unit_00183088.cpp

// Formats name [i][j] (32-byte strings, two per row) into buf (or a static buffer).
extern u8* D_01c6088c;
extern char D_01c60890[];
extern char D_0036c8f0[];
void sprintf(char*, const char*, ...);
// 00185920: moved to src/anon/unit_001855e0.cpp

// Deletes every object in the list (virtual destructor, slot 1).
struct O18d { void** vt; u8 pad[188]; O18d* next; };
extern O18d* D_01c60cd8;
extern u8 D_01c60ce0;
static inline O18d* Next18d(O18d* n) { if (!n) return D_01c60cd8; return n->next; }
void u_call0_0018d790(void);  // 0x0018d790: definition moved into src/anon/unit_0018d050.cpp

void to_1b0250_field(u32);  // to_1b0250_field
void YS__SINGLETON_SE__exec(u8*, Vec4*);
void YS__OBJ___OVR_post_exec(u32);
// 00198690: moved to src/anon/unit_00197fe0.cpp

// Calls func_0015ee10 for every bit set in the 64-bit mask.
extern u64 D_0034ecc8;
void func_0015ee10(s32);
void func_0019ebc0(void);  // 0x0019ebc0: definition moved into src/anon/unit_0019ea10.cpp

void YS__MESSAGEDRAW__MESSAGEDRAW(void*, u32, u32, u32, u32);
void YS__MESSAGEDRAW__draw(void*, u32, u32, u32);
void YS__MESSAGEDRAW__Draw(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);  // 0x001aa728: definition moved into src/anon/unit_001a9130.cpp

s32 func_001b58a8(void);
u32 func_001a8bd0(s32);
s32 get_bits5_at(u32, s32);  // get_bits5_at
s32 YS__MUTEX__is_lock(void*, s32);
extern u8 D_00351ec0[];
s32 YS__CHANGEIN__CanExec(void);  // 0x001b6070: definition moved into src/anon/unit_001b2780.cpp

s32 YS__OBJ__is_heavy(u8*);
u8* YS__OBJCLSN__check_collision(u8*, u32);
void func_0018a7d0(u8*, u32, Vec4*);
void func_001b7df0(u8* p, u32 b);  // 0x001b7df0: definition moved into src/anon/unit_001b6a50.cpp

struct S1b8 { u32 f0; u32 f4; u32 f8; u32 pad; u32 f16; };
u32 func_001b8420(u32);
u32 func_001db610(u32, void*, S1b8*);
extern u8 D_001b8520[];
// 001b84b8: moved to src/anon/unit_001b82d8.cpp

s32 YS__OBJ__can_control(u8* p);  // 0x001b9d40: definition moved into src/anon/unit_001b9880.cpp

struct N1e0 { u8 pad[20]; N1e0* next; };
extern N1e0* D_01d9e348;
void func_001e01e8(N1e0*, u32, u32);
static inline N1e0* Next1e0(N1e0* n) { if (!n) return D_01d9e348; return n->next; }
void ryj__PAX__Rebind(u32 a, u32 b);  // 0x001e0230: definition moved into src/anon/unit_001deb58.cpp

// Prints three diagnostic lines, then traps.
extern char D_0036e978[];
extern char D_0036e998[];
extern char D_0036e9b0[];
void printf(const char*, ...);  // device_vprintf_va
void ryj_assert_fail_msg(u32 a, u32 b, u32 c, u32 d);  // 0x001e2ad8: definition moved into src/anon/unit_001e0cb8.cpp

// Zero-fill: words then bytes. The nops reproduce the R5900 short-loop padding.
void pppMemClear(u32 a, u32 b, u32, u32);  // 0x001e7230: definition moved into src/anon/unit_001e0cb8.cpp

extern u8 D_0035de26;
extern u8 D_00232150[];
void func_00102c18(s32, s32, void*);
s32 func_002282f0u(u16) asm("sa__EVENT__checkStart");
void sa__EVENT__set_player_offset_camera(u8* p);  // 0x002322b8: definition moved into src/anon/unit_00231500.cpp

extern u8* D_0035ee48;
void lmmu_leave_new_marks(void);  // 0x00250928: definition moved into src/anon/unit_0024fbd0.cpp

s32 entry16_get_flag_bit(u32);  // entry16_get_flag_bit
s32 entry16_get_bit1(u32);  // entry16_get_bit1
s32 func_00253918(void);
s32 Tz__CMData__BackRead(u32, s32);
s32 Tz__CmComm__DataLoad(u32 a);  // 0x00259350: definition moved into src/anon/unit_002588e8.cpp

extern u8* D_0035f20c;
u32 func_00192048(s32);
void func_00275e68(s32 a);  // 0x00275e68: definition moved into src/anon/unit_002748a0.cpp

// Sets entry b of the table to a, or every entry when b < 0.
extern s32 D_0035f404;
extern u32 D_0035f40c;
// 0028d068: moved to src/anon/unit_0028c878.cpp

s32 func_00293200(void);
extern s16 D_0035f4e0;
extern s32 D_0035f4c4;
u8 Tz__UnitLoad__BackReadItem(void);
u8 Tz__UnitLoad__BackReadFace(void);
s32 Tz__UnitLoad__ReadCallback(void);  // 0x00292eb0: definition moved into src/anon/unit_00292e60.cpp

extern s8* D_0035f5d0;
s32 obj4_entry_by_index(s32);  // obj4_entry_by_index
s32 func_002943e8(s32);
s32 Tz__JmAnsem__GetEnableCnt(void);  // 0x002a00f0: definition moved into src/anon/unit_0029f938.cpp

// 1 if bit a (or every bit 0..3 when a < 0) is set in the mask at +320.
extern u8* D_0035f620;
s32 Tz__JmComplete__isSynthesisComp(s32 a);  // 0x002adf60: definition moved into src/anon/unit_002a99c8.cpp

void next_global_id(u8*, s32, s32);  // next_global_id
void se3d_node_set_pos(u8*, u32);
void func_002bb3f0(u8* p, u32 a, u32 b, u32 c, u32 d);  // 0x002bb3f0: definition moved into src/anon/unit_002bb070.cpp

void Ti__MGObj__set_matrix_2(u8*, u8*);
static inline void mcopy(void* d, void* s) {
    if (d != s) asm volatile("lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlq $11,48(%1)\n\tsq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsq $11,48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
// Saves the current matrix (+2848) to +2912, loads m into it, then updates.
void Ti__MGHachimitsuPo__set_matrix(u8* p, u8* m);  // 0x002dc140: definition moved into src/anon/unit_002da040.cpp

s32 func_002ceb28(u32, u8*);
extern void* D_0034e948;
void func_0016ace0(u8*, Vec4*);
void func_0016aeb8(u8*, f32);
// 002e31f0: moved to src/anon/unit_002e2f08.cpp

extern Vec4 D_01e2be20;
Vec4* func_002cb8e0(u8*);
// 002e3d48: moved to src/anon/unit_002e2f08.cpp

// Destructor body: restores the two vtables around member teardown.
extern u8 D_00363860[];
extern u8 D_003637e0[];
u8* func_001a93e8(u8*);
void func_00106ac8(u8*);
void func_001a9350(u8*);
void func_00106420(u8*);
// 002eed48: moved to src/anon/unit_002ee8a8.cpp

// strrchr-style: last match of c in s (strchr is strchr).
char* strchr(char*, s32);  // memset
char* strrchr(char* s, s32 c);  // 0x002ff8b0: definition moved into src/newlib/libc/strrchr.c
void wtarget_001124f8(u32, u32, u32, u32) asm("_Z16wtarget_001124f8jjjj");
void wtarget_001ce668(u32, u32, u32, u32) asm("_Z16wtarget_001ce668jjjj");

extern u8 D_00341700;
extern u8 D_003a9040[];
extern u16 D_0032bae0;
extern s32 D_00341780;
extern s32 D_003417d0;
extern s32 D_003417c4;
extern s32 D_003417c8;
void func_0010b550(void*);
void func_001127b0(void);
void wtarget_001124f8(u32, u32, u32, u32);  // 0x001124f8: definition moved into src/anon/unit_001117d8.cpp

// Same pool scheme as func_0013aca0 (896-byte slots).
struct Pool13e { u8 pad[8064]; s32 free[9]; s32 n; };
struct G13e { u32 v; };
extern u8* D_003486a4;
extern G13e D_003486a0;
void dk__LockOn__start(u8*, u32, u32);
u8* func_0013e610(u32 a);  // 0x0013e610: definition moved into src/anon/unit_0013dfb8.cpp

s32 func_00228378(u8*, u8*);
s32 func_00147240(u8* p, u8* q, f32 f);  // 0x00147240: definition moved into src/anon/unit_00147140.cpp

struct T1ce { u32 a; u32 b; u32 c; };
struct F1ce { u32 a; u32 b; f32 c; };
extern T1ce D_01d5b9e0;
extern F1ce D_01d5b9f0;
// 001ce668: moved to src/anon/unit_001cd660.cpp
void wtarget_001ce668(u32 a, u32 b, u32, u32);

// The original reloads p->f4 after the first store (no strict aliasing); the
// union destination reproduces that.
struct S22e { u8 pad[4]; s16 f4; u8 pad6[2]; u8 f8; u8 f9; s16 f10; s16 f12; };
union U22 { s32 i; s16 h; };
struct R22e { u8 pad[12]; U22 f12; U22 f16; u8 f20; u8 f21; };
s32 sa__EVENT__checkStart(s32);
R22e* func_00227d10(s32);
void sa__EVENT__set_alpha_seq(S22e* p);  // 0x0022efb8: definition moved into src/anon/unit_0022d358.cpp

// Stores s into the first free (id == -1) of 128 table entries. Unions with a
// char member reproduce the original's reloads (built without strict aliasing).
union GU230 { u32 v; u8 c; };
union SH230 { s16 s; u16 h; u8 c; };
struct S230 { u8 pad[4]; SH230 id; SH230 a; SH230 b; };
struct E230 { s32 id; u16 a; u16 b; };
extern GU230 D_0035dce4;
void func_00230d78(S230* s);  // 0x00230d78: definition moved into src/anon/unit_002302c0.cpp

// Scales the alpha byte of an RGBA colour, clamped to 255.
struct C23 { u8 r, g, b, a; };
u32 func_002338a8(C23 c, f32 s);  // 0x002338a8: definition moved into src/anon/unit_002335e8.cpp

extern u32 D_0035f57c;
extern u8 D_0035f580;
void func_0023f900(u32);
s32 func_00292630(void);
u32 func_00293db8(s32, s32);
void func_0023fa08(u32, u32);
void Tz__JmWorldSel__FileAlloc(void);  // 0x00294e48: definition moved into src/anon/unit_00292e60.cpp
}
