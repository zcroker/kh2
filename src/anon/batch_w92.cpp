#include "../common/types.h"

// ---- 1007c0 ----
extern "C" {
u32 DIntr(void);
void EIntr(void);  // ee_intr_get_enable
void abort(void) __attribute__((noreturn));
void free(void*);

struct Obj100 {
    void* pc_begin;
    void* tbase;
    void* dbase;
    union { void* single; void** array; struct { void* pad; void* single; }* sort; } u;
    union { struct { unsigned long sorted : 1; unsigned long rest : 63; } b; unsigned long i; } s;
    Obj100* next;
};
extern u32 D_0037aa2c;
extern Obj100* D_0037aa30;
extern Obj100* D_0037aa34;

void* f_001007c0(void* begin) asm("_Z29__deregister_frame_info_basesPv");
// libgcc __deregister_frame_info_bases: unlinks the object registered for this .eh_frame
void* f_001007c0(void* begin);  // 0x001007c0: definition moved into src/libgcc/unwind-dw2-fde.c
}

// ---- 105748 ----
extern "C" {
void bzero(void*, u32);
void clear_18x64_entries(void*);  // clear_18x64_entries
void func_00188e08(void*);
void init_18x4_entries(void*);  // init_18x4_entries
void func_00319930(void*);
void func_003199d0(void*);
void clear_fixed_blocks(void*);  // clear_fixed_blocks
void func_002e7768(void*);
void ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(void*);
u32 func_00105870(void);
void YS__SAVERAM_BATTLE__new_game(void*);
void func_002be760(void*);
void func_001e0998(void*);
void dk__Clock__newGame(void);
void func_00105860(void*, s32);
void YS__VMCOMMON__NewGame(void);
void Tz__MenuCommon__NewGame(void);

struct Q { u32 w[4]; u8 b; };
// 00105748: moved to src/common/saveram.cpp
}

// ---- 136020 ----
extern "C" {
struct Ent { void* obj; u32 id; };
struct List { u32 pad[3]; s32 count; Ent e[32]; };
s32 get_bit20_of_field8(void*);  // get_bit20_of_field8
u32 func_001dc5f0(void*);

// drops dead/stale entries from a 32-slot handle list
// 00136020: moved to src/naka/libkn/effect_observer.cpp
}

// ---- 140618 ----
extern "C" {
struct V140 {
    f32 x, y, z, w;
    V140& operator=(const V140& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct In140 { u64 f0; u64 f8; u8 pad[20]; f32 f36; u32 pad2; f32 f44; };
s32 YS__OBJ__can_subjective(u32);
s32 func_0019c4d0(u32);
void dk__ObjCamera__cancelSubjective(f32);
f32 func_0013fd10(u8*);
void func_0013f828(u8*);
void dk__ObjCamera__calcEyeTarget(u8*, u8*, s32);
void func_0013fd88(u8*);
V140 YS__OBJ__get_subjective_camera_pos(u32);
void dk__ObjCamera__calcSubjective(u8*);
extern f32 D_004573ec;
extern f32 D_00349e10;

void dk__ObjCamera__subjective_control(u8* p, In140* in);  // 0x00140618: definition moved into src/anon/unit_0013fca8.cpp
}

// ---- 146ab0 ----
struct V146 {
    f32 x, y, z, w;
    V146& operator=(const V146& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
extern "C" {
V146 func_00163650(const V146*, const V146*, const V146*);
void f_00146ab0(V146* pl, const V146* eye, const V146* c) asm("_Z13func_00146ab0Pv");

// builds 5 planes: one from the far corners, four from the eye and corner pairs
void f_00146ab0(V146* pl, const V146* eye, const V146* c);  // 0x00146ab0: definition moved into src/anon/unit_00145600.cpp
}

// ---- 14d530 ----
struct S14d {
    u32 a, one, c, d, e, f;
    S14d() { a = 0; c = 0; one = 1; f = 0; d = 0; e = 0; }
};
struct B14d {
    u32 f0, f4, f8, f12, f16;
    u32 f20;
    u32 f24, f28, f32, f36, f40, f44, f48;
    S14d s;
    u32 pad[3];
};
extern u8 D_0037a800;
extern S14d D_00349e28;
extern B14d D_00349e48[2];
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" {
void wt_0014d530(u32 init, u32 prio, u32, u32) asm("_Z16wtarget_0014d530jjjj");
// static init/teardown for a config record and a 2-entry table
void wt_0014d530(u32 init, u32 prio, u32, u32) ;
// 0014d530: static initialiser, now made by gcc in src/anon/unit_0014d298.cpp
}

// ---- 1571c0 ----
extern "C" {
struct Q157 { u8 pad[396]; void* f396; s32 f400; u32 pad2; };
struct R157 { u32 f0; void* f4; };
R157* func_00102c18(s32, u32, void (*)(void*));
void func_00157160(void*);
s32 func_00156030(u8*);
u32 func_00158290(u8*);
u32 func_0013a7e8(s32);
u32 func_0013d7e0(void);
s32 dk__Obj2D__checkDoubleCreate(u8*);
void dk__Sprite__create(Q157*, s32, u32, u32, s32, u32);
void func_001396b0(Q157*);
void func_0031a260(Q157*, s32);
u32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*);
u32 func_00155fc0(u8*);
void func_00138c10(void*, s32);

// 001571c0: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_PLAYER__summonStart(u8* p);
}

// ---- 159dc0 ----
extern "C" {
struct M159 { f32 m[4][4]; } __attribute__((aligned(16)));
u8* kn__getProjection(s32);  // buffer_get_256
u8* kn__getCamera(s32);  // buffer_get_by_index
s32* dk__Obj2D__get2DPos(void*, M159*);

static inline void mulmat159(M159* d, const void* a, const void* b) {
    asm volatile(
        "lqc2 $vf1,0(%1)\n\tlqc2 $vf2,16(%1)\n\tlqc2 $vf3,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\tlqc2 $vf6,16(%2)\n\tlqc2 $vf7,32(%2)\n\tlqc2 $vf8,48(%2)\n\t"
        "vmulax.wxyz ACC,$vf1,$vf5x\n\tvmadday.wxyz ACC,$vf2,$vf5y\n\tvmaddaz.wxyz ACC,$vf3,$vf5z\n\tvmaddw.wxyz $vf5,$vf4,$vf5w\n\t"
        "vmulax.wxyz ACC,$vf1,$vf6x\n\tvmadday.wxyz ACC,$vf2,$vf6y\n\tvmaddaz.wxyz ACC,$vf3,$vf6z\n\tvmaddw.wxyz $vf6,$vf4,$vf6w\n\t"
        "vmulax.wxyz ACC,$vf1,$vf7x\n\tvmadday.wxyz ACC,$vf2,$vf7y\n\tvmaddaz.wxyz ACC,$vf3,$vf7z\n\tvmaddw.wxyz $vf7,$vf4,$vf7w\n\t"
        "vmulax.wxyz ACC,$vf1,$vf8x\n\tvmadday.wxyz ACC,$vf2,$vf8y\n\tvmaddaz.wxyz ACC,$vf3,$vf8z\n\tvmaddw.wxyz $vf8,$vf4,$vf8w\n\t"
        "sqc2 $vf5,0(%0)\n\tsqc2 $vf6,16(%0)\n\tsqc2 $vf7,32(%0)\n\tsqc2 $vf8,48(%0)"
        : : "r"(d), "r"(a), "r"(b) : "memory");
}

// projects through the current view matrices and returns screen-clip outcode bits
// 00159dc0: moved to src/harata/libdk/targetcamera.cpp
}

// ---- 187520 ----
extern "C" {
struct E187 { u32 f0; u32 f4; u32 f8; };
s32 YS__FRIEND__stun_recov(u8*, s32);
s32 YS__SHEET___add_hp(E187*, s32, s32);  // entry12_add_clamped
void dk__GAUGE__cure(u8*);
void YS__LOCKON__Cure(u8*, s32, s32);
void YS__LOCKON__Damage(u8*, s32, s32);
void func_00187818(u8*);

// 00187520: moved to src/anon/unit_00185d10.cpp
s32 YS__BTLOBJ___OVR_add_hp(u8* self, s32 n, s32 idx, u8 flag);
}

// ---- 196f00 ----
extern "C" {
struct H196 {
    u16 f0;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
};
static inline u8 bit0_196(H196* h) { return h->b0; }
static inline u8 bit2_196(H196* h) { return h->b2; }
static inline u8 bit3_196(H196* h) { return h->b3; }
struct P196 {
    u32 f0; void* f4; u32 f8; u8 pad[48]; H196* f60; u8 pad2[4]; u32 f68; u8 pad3[8]; u8 f80[76]; u32 f156; u32 f160;
};
struct G196 { u32 f0; u32 f4; };
void sa__EVENT__event_run(void*, u8*, u32, u32, void (*)(void), u32, u32);
void func_00197d40(void);
void YS__EVENT__dtor(P196*);
void func_00105110(P196*);
void YS__SELECTOR__SetPauseMode(s32);  // copy_record_block_to_table
void func_0014c9d8(s32);
void func_00197760(void);
void func_00197c90(void);
void func_002ef8d0(void*, u32);
void func_00196e88(P196*, s32, s32, f32);
extern P196* D_0035037c;
extern G196 D_0032b968;
extern u8 D_01c61b10;
extern u8 D_01c61b20;

void YS__EVENT__start(P196* p);  // 0x00196f00: definition moved into src/anon/unit_00195d00.cpp
}

// ---- 1a9ae8 ----
struct Six1a9 { u32 w[6]; };
struct T1a9 {
    u32 f0, f4, f8, f12, f16, f20;
    f32 f24;
    u32 f28;
    Six1a9 f32_;
    u32 pad[2];
    u8 sub[16];
};
struct S1a9 {
    u32 f0; u32 f4; u32 f8; u8* f12; u8 f16[8]; u32 pad; f32 f28; u32 pad2; Six1a9 f36; u32 f60; u32 pad3; s32 f68; s32 f72; u32 pad4[3]; u32 f88;
};
extern "C" {
extern f32 D_00349e10;
void YS__MESSAGEDRAW__ENV__ENV(T1a9*, u32);
void func_001a9a28(u32, u8*, s32*, s32*);
u32 YS__MESSAGEDRAW__AlignDrawPos(S1a9*, u32);
u32 YS__MESSAGE__get_line_length(u8*);
void func_001aa850(T1a9*, u32);
u8* YS__MESSAGEDRAW__draw_line(S1a9*, T1a9*, u8*);
void func_001aa980(T1a9*);
void func_001b7f30(void*);
void wt_001a9ae8(S1a9*, s32, s32, u32) asm("_Z21YS__MESSAGEDRAW__drawjjjj");

void wt_001a9ae8(S1a9* self, s32 x, s32 y, u32 z);  // 0x001a9ae8: definition moved into src/anon/unit_001a9130.cpp
}

// ---- 1ae7d0 ----
extern "C" {
struct S1ae { u32 pos; u32 f4; u8* f8; };
s32 func_002f79c8(s32);
s32 sceCdRead(u32, u32, u8*, void*);
void to_306698_arg10(void);  // to_306698_arg10
void func_001ae620(void);
s32 func_002f7dc8(void);
void func_001ae650(void);
extern u8 D_00350ca8;
extern s32 D_00350c88;

u32 func_001ae7d0(S1ae* s, u8* buf, u32 size);  // 0x001ae7d0: definition moved into src/anon/unit_001ada38.cpp
}

// ---- 1b5b20 ----
extern "C" {
struct C1b5 { u8 pad[384]; s32 f384; u8 pad2[48]; f32 f436; };
void* YS__LIMIT_TABLE__Get(u16);
s32 func_001b58a8(void);
s32 YS__MUTEX__is_lock(void*, s32);
s32 func_001d3f80(void*);
s32 to_1bbf80_field28(u16*);  // to_1bbf80_field28
s32 YS__SHEET__is_mpdrive(C1b5*);
void* func_0017df58(s32);
s32 YS__OBJ__is_exist(void*);
s32 YS__FRIEND__can_sacrifice_leave(void*);
extern u8 D_00351ec0;

s32 YS__LIMIT__GetCommandStatus(u8* self, u16* ev, s32 r);  // 0x001b5b20: definition moved into src/anon/unit_001b2780.cpp
}

// ---- 1cd168 ----
struct A1cd { u16 h[5]; };
struct B1cd { u32 w[522]; };
#ifndef BIG1CD
#define BIG1CD
struct Big1cd { u64 d[0x10fc0 / 8]; } __attribute__((aligned(16)));
#endif
struct Dst1cd { A1cd a; u16 pad; B1cd b; B1cd c; };
struct Src1cd { B1cd b; B1cd c; };
extern "C" {
#ifndef BIG1CD_DECL
#define BIG1CD_DECL
extern Big1cd D_0032bb30;
#endif
extern Big1cd D_01d499b0;
extern A1cd D_0032bae0;
extern Src1cd D_0034f250;
extern Dst1cd D_01d5a970;
s32 func_001cd4c0(void);

// snapshots the live game state into the backup copies
// 001cd168: moved to src/anon/unit_001cd078.cpp
}

// ---- 1ce930 ----
extern "C" {
struct S1ce { s32 state; u32 f4; union { struct { u32 r0 : 1; u32 r1 : 1; } b; u32 req; }; };
u32 func_00167f18(s32);
void func_001ceb40(S1ce*, s32);
s32 YS__BTLOBJ__is_damage_motion(u8*);
void YS__LIGHTCYCLE__check_turn(S1ce*, u8*, u32);
extern u8* D_0034e948;
void wt_001ce930(S1ce*) asm("_Z20YS__LIGHTCYCLE__execjjjj");

void wt_001ce930(S1ce* s);  // 0x001ce930: definition moved into src/anon/unit_001ce6e8.cpp
}

// ---- 1cfcf8 ----
#ifndef BIG1CD
#define BIG1CD
struct Big1cd { u64 d[0x10fc0 / 8]; } __attribute__((aligned(16)));
#endif
extern "C" {
struct Sub1cf { u32 a, b; u32 pad[6]; u32 c; };
static inline void init1cf(Sub1cf* p) { p->a = 0; p->b = 0; p->c = 0; }

struct C1cf { u8 pad[431]; u8 b431; u8 b432; u8 b433; u8 b434; };
struct G1cf { u8 pad[15792]; u16 c0; u16 c1; };
void func_00177dc8(u8*, u32, s32, u32, u32);
void YS__PLAYER___OVR_add_hp(u8*, u32, s32, s32);
void func_001a1a50(C1cf*, s32);
void YS__INTERVAL_INFO__start(u8*, u32, f32);  // clear_fields_0_4_32
void func_001c8d80(void*, s32);
extern u8 D_00352360;
#ifndef BIG1CD_DECL
#define BIG1CD_DECL
extern Big1cd D_0032bb30;
#endif
extern u8 D_00351ec0;
extern f32 D_0036e3bc;

void YS__MICKEY__MICKEY(u8* self, u32 a, u32 b, u32 c);  // 0x001cfcf8: definition moved into src/anon/unit_001cf0b0.cpp
}

// ---- 1d1070 ----
extern "C" {
struct T1d1 { u16 f0, f2, bit; u16 pad[5]; u16 id; };
struct B1d1 { u32 w[8]; };
s32 YS__PLAYER__is_changing(u8*);
s32 count_div4_compare(u32);  // count_div4_compare
u32* func_00177860(u8*);
T1d1* YS__ITEM_TABLE__Get(u16);  // table24_find_by_id
void* YS__COMMAND_ELEM__Get(u16);
s32 YS__COMMAND_SLOT__GetStatus(void*, u8*, s32);
void func_00190128(B1d1*);
void YS__PLAYER_COMMAND__override(u32, s32, u16, B1d1*, s32, s32);
extern u16 D_0036e390[];

s32 func_001d1070(u8* self);  // 0x001d1070: definition moved into src/anon/unit_001d0cb8.cpp
}

// ---- 1d7098 ----
extern "C" {
void YS__RECOV__Exec(s32);
void worldmap__Manager__readPack(void);
void* YS__SAVERAM_BATTLE__get_partram(void*, s32);
void func_00188bf8(void*, s32);
void func_00189028(void*, s32, s32, s32);
extern s32 D_0034ece8;
extern u8 D_0032e020;

void YS__MISSION__OptionInit(s32 id);  // 0x001d7098: definition moved into src/anon/unit_001d68e0.cpp
}

// ---- 1dfca8 ----
extern "C" {
union F1df { f32 f; u32 u; };
struct V1df { F1df x, y, z; };
u8* func_001946f0(u32);
V1df* func_001dc670(u32);
extern s32 D_00352b50;

// sets the model tint from the light colour, optionally as greyscale
void ryj__PAX__MANAGER__set_obj_color(u8* self, u8 grey);  // 0x001dfca8: definition moved into src/anon/unit_001deb58.cpp
}

// ---- 225788 ----
extern "C" {
union K225 { s32 i; s16 h; };
struct R225 { K225 kind; u32 pad[4]; u32 f20; u32 pad2[6]; char name[16]; };
struct S225 { u32 f0; u16 f4; s16 h6; };
void sa__EVENT__initBgmMemory(S225*);
void func_00136cc8(void*, s16);
R225* sa__EVENT__get_free_read_wk(void);
u32 SOUND__getBgmFileName(s16);
u32 sound_get_bgm_wave_filename_from_header(u32, u32*);
char* strcpy(char*, u32);
void sa__EVENT__read_bgm_data(R225*, u32);
void YS__FILE__ReadBack(u32, u32, void (*)(void), R225*);
void func_00226030(void);
s32 func_001688b8(void);
void func_00102448(void*, s32);

static inline void setup225(R225* r, u32 o) {
    strcpy(r->name, o);
    sa__EVENT__read_bgm_data(r, o);
    YS__FILE__ReadBack(o, r->f20, func_00226030, r);
}

void func_00225788(S225* s, void* x);  // 0x00225788: definition moved into src/anon/unit_00224780.cpp
}

// ---- 22f7c0 ----
struct V22f {
    f32 x, y, z, w;
    V22f() {}
    V22f(const V22f& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
extern "C" {
struct E22f { s32 f0; s32 id; void* obj; u32 pad[7]; };
s32 sa__EVENT__checkStart(u16);
void YS__OBJ__is_valid(void*);  // list_contains_ptr
f32 func_00227c78(u8*);
void func_0016adc8(void*, V22f);
void sa__EVENT__set_rot(void*, V22f*);
extern E22f* D_0035dcfc;

void sa__EVENT__set_bin_seq_posi(u8* s);  // 0x0022f7c0: definition moved into src/anon/unit_0022d358.cpp
}

// ---- 231390 ----
extern "C" {
f32 sa__EVENT__calcValue_2(u8*, s32, s32, f32);

void sa__EVENT__calcValue_objDefault(f32* out, u8* c, f32 t);  // 0x00231390: definition moved into src/anon/unit_002302c0.cpp
}

// ---- 2529a8 ----
extern "C" {
u32 func_00103570(void);
s16* func_001063f0(u32, u32);
s32 func_001a6d08(s16);
union P252 { s16* p; u32 u; s16 h; };
extern P252 D_0035ee9c;
extern s16 D_0035eea0;
extern u16* D_0035ee90[];
extern s16 D_003726a8[];

void Tz__ALCA__SetLayList(void);  // 0x002529a8: definition moved into src/anon/unit_00250fb8.cpp
}

// ---- 262af8 ----
extern "C" {
struct I262 { u16 h0; u16 pad[4]; u16 h10; u16 pad2[4]; u16 h20; };
s32 func_00287bc0(void);
s32 func_002891e8(u32);
s32 func_00289300(u32);
void func_00263a58(s32, s32);
u32 func_00257130(void);
s32 func_00281f18(u32);
u32 func_0028b040(u32);
I262* Tz__CmItem__isSoraOnly(u32);
void func_00281cf0(u16);
s32 func_002570a0(s32);
extern u32 D_0035f01c;

void Tz__CmItem__UpdateHelpMess(void);  // 0x00262af8: definition moved into src/anon/unit_0025f6b8.cpp
}

// ---- 268c68 ----
extern "C" {
struct E268 { u16 id; u16 pad[2]; };
s32 func_002570a0(s32);
u32 func_00269508(s32);
s32 func_00281f18(u32);
u32 func_00257130(void);
E268* func_00281f20(u32);
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32);
void Tz__Select__SetSelectTop(u32, s32);  // obj_set_signed18
void Tz__ScrollBar__SetPos(u32, s32);
extern u32 D_0035f0ec;
extern u32 D_0035f01c;
extern u32 D_0035f04c;

void Tz__CmEquip__SetEquipDefaultPos(void);  // 0x00268c68: definition moved into src/anon/unit_00268b30.cpp
}

// ---- 275b60 ----
extern "C" {
struct Sub275 { u8 pad[388]; s32 anim; s32 f392; u8 pad2[40]; };
struct Obj275 { Sub275 sub[4]; };
s32 func_00139d78(Sub275*);
void func_00138c10(void*, s32);
extern Obj275* D_0035f20c;

static inline void reset275(s32 i, s32 id) {
    if (func_00139d78(&D_0035f20c->sub[i])) {
        Sub275* s = &D_0035f20c->sub[i];
        if (s->anim != id) {
            func_00138c10(s, id);
            D_0035f20c->sub[i].f392 = -1;
        }
    }
}

// puts the four menu cursors back on their idle animations
void Tz__Jiminy__SetLoopMainFrame(void);  // 0x00275b60: definition moved into src/anon/unit_002748a0.cpp
}

// ---- 27c5a0 ----
extern "C" {
u32 func_00257770(void);
void Tz__SelHist__Create(s32, s32, s32);
void Tz__CmConfig__GetConfig(void);
void Tz__CmConfig__CreateList(void);
s32 func_00257070(s32);
s32 func_00257088(s32);
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32);
void Tz__Select__SetSelectTop(u32, s32);  // obj_set_signed18
void Tz__Select__SetSelectMax(u32, s32);  // obj_set_field22_from_arg
void Tz__Select__SetPageMode(u32, s32);  // obj_set_flag39_bits3000
void set_field28_half(u32, s32);  // set_field28_half
u8* func_0023f1b0(u32);
u32 func_0023c4b8(u8*, u32);
u32 func_00236ca8(u32, u32);
u32 func_002570f0(void);
void Tz__ScrollBar__Create(u32, u32, u32, u32, u32, s32, s32, u32, s32);
void func_0028af28(u32, s32);
u32 func_0028b040(u32);
void func_0027d810(u32);
void Tz__CmConfig__UpdateList(void);
void func_00287cc0(s32);
extern u32 D_0035f01c;
extern u32 D_0035f03c;
extern u32 D_0035f04c;
extern u32 D_0035ef68;
extern u32 D_0035ef64;
extern u32 D_0035f3d4;

void Tz__CmConfig__Setup(void);  // 0x0027c5a0: definition moved into src/anon/unit_0027a6d8.cpp
}

// ---- 288478 ----
extern "C" {
struct VT288 { void (*f0)(void); void (*f4)(void); void (*f8)(void); };
void func_002883f8(void*);
void func_00102448(void*, s32);
s32 func_00103398(s16);
s32 func_001033b0(s16);
void Tz__SubMenu__InitPriority(void);
VT288* func_00243150(s32);
void Tz__CampMenu__InitPriority(void);  // set_state_30012
VT288* func_00253330(s32);
void MENU__SetPauseExitCallBack(void (*)(void));  // set_hook_ptr
void func_00288638(void);
void YI__IMAGE_CACHE__Clear(void);  // clear_64_entries_24
void func_00288870(void);
void func_0023fad0(void*);
extern s16 D_0035f32a;
extern s16 D_0035f32c;
extern s16 D_0035f32e;
extern u8 D_0035f330;
extern u8 D_0035f3a8;

void Tz__MenuBasic__MenuThread(void* ctx);  // 0x00288478: definition moved into src/anon/unit_002880b8.cpp
}

// ---- 2a10e0 ----
extern "C" {
struct T2a1 { u8 f0; s8 slot; u8 pad[66]; s16 x; s16 y; s16 x0, x1, y0, y1; };
union I2a1 { s32 i; s16 h; };
union PT2a1 { T2a1* p; u16 h; };
union PU2a1 { u8* p; u32 w; };
struct Sub2a1 { u8 pad[184]; u32 flags; };
u8* func_002766d0(void);
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32);
void func_0028dcc0(u8*, u8*);
void func_00138cd0(u8*, I2a1*, I2a1*);
void func_00138c68(u8*, s32, s32);
void Tz__JmDiagram__CalcSelIdx(void);
void Tz__JmDiagram__CreateActive(void);
extern PU2a1 D_0035f5d8;
extern PT2a1 D_0035f5d4;
extern u32 D_0035f14c;
extern u32 D_0035f148;
extern u32 D_0035f210;
static inline Sub2a1* sub2a1(u8* p) { return (Sub2a1*)(p + 840); }

void Tz__JmDiagram__CreateCursor(void);  // 0x002a10e0: definition moved into src/anon/unit_002a0908.cpp
}

// ---- 2ac538 ----
extern "C" {
struct E2ac { s8 id; u8 lo : 4; u8 hi : 4; u8 pad[14]; };
struct L2ac { u32 f0, f4; s32 count; u32 f12; E2ac e[1]; };
u8* func_002a9d68(void);
L2ac* func_00294000(s32);
s32 func_002b3ac8(s8);
extern u8* D_0035f610;

s32 Tz__JmNewInfo__isPuzzlePieceHist(s32 kind);  // 0x002ac538: definition moved into src/anon/unit_002a99c8.cpp
}

// ---- 2cf058 ----
extern "C" {
struct V2cf {
    f32 x, y, z, w;
    V2cf() {}
    V2cf(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
} __attribute__((aligned(16)));
struct M2cf { V2cf r[4]; };
struct T2cf { u16 f0; u16 kind; f32 x, y, z; };
struct Box2cf { u8 d[32]; } __attribute__((aligned(16)));
void fmatrix_set_identity(M2cf*);
void func_001444c8(Box2cf*, V2cf*, V2cf*);
void dk__Aabbox__mulMatrix(Box2cf*, M2cf*);
s32 func_002cec08(u8*, Box2cf*);
void wt_002cf058(u8*, u8*) asm("_Z27Ti__MiniGame___prepare_zonejjjj");

static inline void trans2cf(M2cf* m, V2cf* v) {
    asm volatile("lqc2 $vf1,48(%0)\n\tlqc2 $vf2,0(%1)\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,48(%0)" : : "r"(m), "r"(v) : "memory");
}

void wt_002cf058(u8* self, u8* obj);  // 002cf058: moved to src/taito/minigame_base.cpp (linked unit)
}

// ---- 2d00e0 ----
extern "C" {
struct Mgr2d0 { s32 (**vt)(Mgr2d0*, u8*); };
u8* YS__OBJ__Each(u8*);
s32 func_0019c768(u8*);
s32 func_002cf270(u8*, s32);
void func_002cf2b0(u8*, s32);
void Ti__MGObj__hibernate_req(u8*);
extern Mgr2d0* D_00361f60;
void wt_002d00e0(void) asm("_Z26Ti__MGObj__check_all_leavejjjj");

void wt_002d00e0(void);  // 0x002d00e0: definition moved into src/anon/unit_002cf260.cpp
}

// ---- 319bd0 ----
extern "C" {
struct C319 { u16 a, b, c; };
struct G319 { C319 c[64]; };
struct R319 { u32 w[8]; };
struct P319 { u32 a, b; };
struct S319 {
    u32 f0;
    G319 grid[19];
    R319 rows[19];
    u32 f7908;
    u32 f7912;
    u8 pad[1024];
    P319 pairs[19];
    u32 w9092[7];
    u32 w9120[16];
    u32 pad1[5];
    u32 w9204[16];
    u32 pad2[23];
    u32 f9360;
    P319 tail[10];
};

// constructs the per-map table block (all slots cleared)
void clear_18x64_entries(void* sp);  // 0x00319bd0: definition moved into src/anon/unit_003197d0.cpp
}

// ---- 31b3b8 ----
extern "C" {
void func_0031a838(u8*);
void func_00239700(u8*);
void func_002361a0(u8*);
void func_0013ee88(u8*);
void func_0014b668(u8*);
extern u8 D_00348608[];
extern u8 D_00347f98[];
extern u8 D_00347e60[];
extern u8 D_0034a800[];
extern u8 D_0034a848[];
extern u8 D_0034a958[];
extern u8 D_00348658[];

void func_0031b3b8(u8* s);  // 0x0031b3b8: definition moved into src/anon/unit_003197d0.cpp
}
