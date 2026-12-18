/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system (128-bit copies (lq/sq) are hand-written asm in the original).
 * Not in the current build list (no object file is made from it); 141 unit files note that code
 *   came from here, so it is probably kept as a record of the earlier split.
 * Classes touched: YS::OBJ (7), YS::SHEET (3), Tz::LayMsg (3), ryj::PAX (3), YS::EVENT (3), kn (3),
 *   TASK (2), dk::Sprite (2).
 */
#include "../common/types.h"
#include <stdarg.h>

// 128-bit copies (lq/sq) are hand-written asm in the original.
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// Same, but in a noreorder region so gas doesn't move the sq into a following branch delay slot.
#define QCOPYN(d, s) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(d), "r"(s) : "$8", "memory")

struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));

struct HeapE;
void* operator new[](unsigned int, HeapE*) asm("func_001063f0");

extern "C" {

struct Rec20 { u32 w[5]; };
u32 kn__Friend__isContinueAction(u32 a0);  // test_field2940_bit2
void kn__Friend__setActionTimer(f32 a0, f32 a1, u32 a2);
u32 get_bit3_of_field2940(u32 a0);  // get_bit3_of_field2940
f32 kn__Friend__getActionTimer(u32 a0);  // get_float_3284
u32 kn_friend_choose_action(u32 a0);
u32 kn__Friend__isSameAction(u32 a0, u32 a1);
u32 kn_friend_can_attack_target(u32 a0);
u8* kn__Friend__getEnemyVec(u32 a0);
void YS__OBJ__set_wish_dir(u32, Vec4*);  // obj_set_float1644_from_pair
void YS__OBJ__get_dir(Vec4*, u8*);
void kn__Friend__setMovement(u32, Vec4*, s32);

u8 kn__FriendPersonality__idle(u32 param_1, u32 param_2, Rec20* param_3, u32* param_4, u8 param_5);  // 0x00113848: definition moved into src/anon/unit_00113628.cpp

typedef s32 (*Fn5)(void*, void*, u32, void*, u32, u32, u8, u32);
struct Obj5 { void** vt; };
s32 kn__AnimationWork__getType(u8*);  // get_field8
void kn__TEXAnmWork__swap(u8*);
u8* func_00132350(u8*);
s32 kn__ModelObj__draw_(u8* p, u8* a1, u8 flag, Obj5* o, u32 a4, u32 a5);  // 0x0011c8f8: definition moved into src/anon/unit_0011c128.cpp

struct V4f { f32 x, y, z, w; };
// 00144be0: eight corners of the box min(0,1,2)/max(3,4,5), y and z negated
void dk__Aabbox__generateDrawVertex8(f32* b, V4f* v);  // 0x00144be0: definition moved into src/anon/unit_00144450.cpp

void dk__GAUGE_ONE__create(u8*, s32, u32, u32, s32, s32, u32);
void func_00139598(u8*);
// 00156880: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_PLAYER__createMP(u8* p, u32 a1, u32 a2, u32 a3);

u8* func_00177860(u8*);
void YS__PARTY__blow_recov(u8*);
void YS__PARTY__reset_combo(u8*);  // set_bytes_2820_2821
u8* func_00176fb0(u8*, s32);
s32 YS__PARTYATTACK__is_active(u8*, u8*);
void YS__PARTY__partyattack(u8*, u8*, u32);
// 00176868: moved to src/yasui/libys/party.cpp

s32 YS__PLAYER__is_lkdash_motion(u8*);
void func_001dc818(u32);
u32* func_0015ef28(void);
s32 func_001de2e0(u32*, u64);
u32 ryj__PAX__start(u32*, s32, s32, s32, s32, s32);  // scan_list_by_half
Vec4* func_001dc5f8(u32);
Vec4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
Vec4* func_001dc648(u32);
void YS__OBJ__get_dir(Vec4*, u8*);
void YS__MATH__VectorToAngle(Vec4*, Vec4*);
// 00179cb8: moved to src/yasui/libys/player.cpp

extern f32 dk_vsync_func_frame_time;
f32 fabsf(f32);  // fabsf
// VU0 helpers (hand-written asm in the original)
static inline void vu_Scale11(Vec4* s, Vec4* d, f32 f)
{
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
                 : : "r"(s), "r"(d), "f"(f) : "$8", "memory");
}
static inline void vu_Interp11(Vec4* a, Vec4* b, Vec4* d, f32 t)
{
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\t"
                 "vaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\t"
                 "vmulax.xyzw ACC, $vf2, $vf3x\n\tvmaddx.xyzw $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(a), "r"(b), "r"(d), "f"(t) : "$8", "memory");
}
static inline void vu_Copy11(Vec4* d, Vec4* s)
{
    if (d != s) QCOPYN(d, s);
}
struct Obj11 { u8 pad[16]; Vec4 dir; Vec4 pos; };
// 00184540: moved to src/anon/unit_00183088.cpp

struct Ray12 { Vec4 a, b, c, hit; u8 pad[48]; u64 on:1; u64 mode:2; u64 rest:29; u64 hitflag:1; u64 rest2:31; u8 pad2[24]; };
void func_00319e90(Ray12*, void*);
Vec4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void dk__Octree__collisionToMap(Ray12*);
static inline void Copy12(Vec4* d, Vec4* s)
{
    if (d != s) QCOPY(d, s);
}
// 00185138: moved to src/anon/unit_00183088.cpp

struct B32 { f32 a, y, c; u32 d; Vec4 pos; };
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
void YS__COLLISION__set(B32*, u8*, u32);
s32 YS__BG__GetGroundPos(Vec4*, VecD*, s32, f32, f32);
struct VA14;
void YS__OBJ__make_matrix_sub(u8*, VA14*, void*, u32);
extern u8 D_01c61ae0[];
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
void YS__OBJ__make_matrix_lk(u8* p, u32 a1);  // 0x00193d38: definition moved into src/anon/unit_00193be8.cpp

struct Def15 {
    u8 pad; u8 mode; u16 b0:4; u16 snd:1; u16 alt:1;
    bool Snd() { return snd; }
    bool Alt() { return alt; }
};
struct Obj15 { u8 pad[60]; Def15* def; u8 pad2[80]; f32 vol; };
u32 get_data_3595a0(void);  // get_data_3595a0
u32 get_data_3596b0(void);  // get_data_3596b0
u32 func_0014aba8(void);
void func_0014aa58(u32, s32, s32);
void dk__Fade__fadeIn(u32, s32, s32);
void func_0013f160(void);
void YS__EVENT__set_phase(Obj15*, s32, s32, f32);
void YS__EVENT__phase_fadein(Obj15* p);  // 0x00197430: definition moved into src/anon/unit_00195d00.cpp

extern s8 str_tag_comd2[];
extern u8* ys_player;
void YS__STDOBJ__reset_special_command(u8*) asm("_Z33YS__STDOBJ__reset_special_commandjjjj");
u8* bar_find_named(u32, s32, u32, s32);  // find_entry16_by_half_word
void YS__PLAYER_COMMAND__set_special_command(u8*, s32, u32, u32, u8*);
void recom_release_and_init(u8*);
#define ID4(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
void set_special_command(u8* self, s32 cmd) asm("_ZN2YS6STDOBJ19set_special_commandEi");
// command: moved to src/anon/unit_00197fe0.cpp

extern u8 ys_idx_cd_stream_read_mode[];
extern u8 ys_idx_cd_read_mode[];
extern s32 idx_cd_error;
u8* idx_find_entry(u32);
s32 filename_is_stream(u32);
s32 sceCdDiskReady(s32);
s32 sceCdRead(u32, u32, u32, u8*);
void cd_sync_wait(void);
void cd_break_and_sync(void);
void to_306698_arg10(void);  // to_306698_arg10
s32 sceCdGetError(void);
u32 idx_read_sectors(u32 a0, u32 a1, u32 a2, u16 a3);  // 0x001ae0a0: definition moved into src/anon/unit_001ada38.cpp

struct Q18 { u32 bits[8]; u8 queue[255]; u8 count; };
extern Q18 ys_worldflag_bits;
s32 func_001b8958(s32);
u8* YS__WORLDFLAG__Get(s32);
s32 func_00181550(void);
void YS__WORLDFLAG__Set(s32 code);  // 0x001b8838: definition moved into src/anon/unit_001b87a0.cpp

extern f32 dk_vsync_frame_time;
void YI__SEQUENCE__Calc(u8*);
void func_00237ae8_x421(u8*) asm("YI__SPRITE__Control");
void YI__SEQUENCE__Control(u8* p);  // 0x0023acd8: definition moved into src/anon/unit_00239988.cpp

struct Opt28 { u8 pad[8]; u8 text[8]; s8 def; u8 pad2; u16 id; u8 pad3[16]; };
extern Opt28 ttpt_sel_options[];
extern u32 ttpt_sel;
extern u32 ttpt_layout;
extern u32 ttpt_help_msg;
void Tz__Select__SetItem(u32, s32, s32, s32, u32, u16, Opt28*, u8*);
u8* func_002891b8(u32, s32);
u32 func_0023aa78(u8*);
u32 func_0023aa98(u8*);
void Tz__Select__SetExOffset(u32, s32, u32, s32);
u32 Tz__MenuUtil__GetAlignType(u32);  // mod10_classify_012
u32 func_0028ddd8(u32);
void func_001395f8(u8*);
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32);
void func_002b4388(u32, Opt28*, s32);
void Tz__TTPT__SetupSel(void);  // 0x0024d348: definition moved into src/anon/unit_0024cda8.cpp

struct Sub30 { u8 pad[184]; u32 flags; void SetF() { flags |= 8; } };
struct Obj30 { u8 pad[24]; Sub30 sub; u8 pad2[405 - 24 - 188]; u8 on; u8 pad3[26]; void SetOn() { on = 1; } };
extern Obj30* cana_new_marks;
extern u32 cana_layout;
extern u8 D_00372608[];
extern u8 D_00372610[][8];
u8* func_001058e8(void);
s32 cana_entry_is_open(s32);
void Tz__LaySeq__create(Obj30*, s32, s32, s32, u32, u8*, u8*, s32, s32);
void Tz__CANA__CreateNewMark(void);  // 0x00252208: definition moved into src/anon/unit_00250fb8.cpp

f32 tanf(f32);
f32 fabsf(f32);  // fabsf
// 002d1bf8: clamp v (relative to the camera at +208) inside the view frustum, with margins lo/hi
void Ti__MGOarashi__clamp_to_view(u8* cam, Vec4* v, f32* hi, f32* lo);  // 0x002d1bf8: definition moved into src/anon/unit_002cf260.cpp

struct VB36 {
    f32 x, y, z, w;
    VB36& operator=(const VB36& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB36 operator-(const Vec4& b) const
    {
        VB36 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct B36 { f32 a, rad, c; u32 d; VB36 pos; };
struct It36 { u32 cur; u8 pad[28]; };
void func_00190128(It36*);
u8* func_0016bba8(u8*, s32, u8*);
void func_00190878(It36*, u8*, u8);
void Ts__TARGET_SEARCHER__Search(It36* it, u8* obj, Vec4* pos);  // 002e9fe0: moved to src/anon/unit_002e9a00.cpp

// fdlibm __kernel_cosf
f32 __kernel_cosf(f32 x, f32 y);  // 0x002faaf0: definition moved into src/newlib/libm/kf_cos.c

struct Cam1 {
    u8 pad[1584];
    u32 on : 1;
    u32 rest : 31;
    u8 pad2[12];
    f32 ax, ay, pad3[2];
    f32 bx, by;
    bool On() { return on; }
};
// 00116798: keep the two (x, y) pairs inside their wrap ranges
void kn__Stitch__clamp_position(Cam1* p);  // 0x00116798: definition moved into src/anon/unit_00114a90.cpp

struct Anm3 { u8 pad[276]; s32 cur; };
struct Obj3 {
    void** vt;
    u8 pad[8];
    u32 flags;
    u8 pad2[8];
    Anm3 anm;
    u8 pad3[384 - 24 - 280];
    f32 speed;
    u8 pad4[4];
    s32 next;
    void* wait0;
    void* wait1;
    u8 dirty;
};
s32 dk_obj2d_is_registered(void*);
s32 func_00239d10(void*);
void YI__SEQUENCE__SetScaleX(Anm3*, f32);
s32 func_00239d30(Anm3*, s32);
void func_00138c10(Obj3*, s32);
void func_00139570(Obj3*);
static inline void Idle3(Obj3* p)
{
    if (p->flags & 0x80) func_00139570(p);
    else ((void (*)(Obj3*))p->vt[5])(p);
}
void dk__Sprite__update(Obj3* p) asm("_Z18dk__Sprite__updatePv");
void dk__Sprite__update(Obj3* p);  // 0x00138840: definition moved into src/anon/unit_00138480.cpp

extern u32 dk_field2d_loaded_room;
extern s32 dk_field2d_loaded_chapter;
extern char dk_field2dd_command_filename[];
extern char str_field2d_zz0command_fmt[];
extern char str_field2d_command_fmt[];
extern char* region_data_language;
extern u8 area_current;
extern u8 dk_field2dd_command_buf[];
s32 func_00242ea8(void);
s32 func_0014a1f0(void);
s32 func_00242c70(void);
s32 ys_areainfo_current_byte52(void);
u32 func_00105ee8(u32);
void sprintf(char*, const char*, ...);
void strlen(char*);  // strlen
void func_001688c8(char*);
void YS__FILE__ReadBarBack(char*, u8*, s32, s32);
// 0013a4c8: moved to src/harata/libdk/field2dd.cpp

extern u32 D_00348470[][3];
extern u32 D_00348440[][3];
u32 entry168_by_index(u32, u32);  // entry168_by_index
struct Fl6 { u16 on : 1; u16 rest : 15; u8 On() { return on; } };
void dk__COMMAND_DRAW__checkOverRide(u32 a0, Fl6* fl, u32 a2, s32 col, u8* changed, s32 row, u32* outA, u32* outB);  // 0x0013c080: definition moved into src/anon/unit_0013a8b8.cpp

extern f32 dk_vsync_frame_time;
void dk__INFO_BASE__update(u8*);
s32 func_00139538(u8*);
void func_00139510(u8*);
void scis_set_rect(u8*, s32, s16, u32, s32);
void func_00138c40(u8*, s32, s32);
u32 func_0023aa98(u8*);
void func_00150b68(u8*);
struct NoTail7 { ~NoTail7() {} };
struct Fl7 { u32 busy : 1; u32 alt : 1; u32 rest : 30; };
struct Obj7 { u8 pad[972]; Fl7 fl; };
void dk__INFORMATION_WINDOW__update(u8* p);  // 0x00150a18: definition moved into src/anon/unit_0014ecb8.cpp

extern f32 dk_vsync_func_frame_time;
extern u8* ys_pref_player;
void func_00175af8(u8*);
void YS__PLAYER__exec_barrier_effect(u8*);
s32 func_00197920(void);
s32 func_001917c0(void);
void YS__SHEET__add_drive_time(u8*, f32);
void YS__PLAYER__exec_lkdash_effect(u8*);
s32 YS__OBJ__can_control(u8*);  // vtable_call_slot64_flags
void player_arrive_area(u8*);
void YS__PLAYER__check_command_start(u8*);
// 00178758: moved to src/yasui/libys/player.cpp

struct Ent13 { u32 key; union { s32 v; u16 sub; }; u32 a, b; };
struct Tbl13 { s32 n; Ent13 e[1]; };
u32 idx_name_crc32(u32);
u16 idx_name_crc16(u32);
Ent13* idx_table_find(Tbl13* t, u32 name);  // 0x001ae308: definition moved into src/anon/unit_001ada38.cpp

extern u8 qwbuf_on_spr;
extern u8 qwbuf_sync_pending;
struct Pkt15 { u64* start; u32 pad; u8* cur; };
s32 check_two_globals(Pkt15*);
u32 sceDmaGetChan(s32);
void sceDmaSend(u32, u64*);
void func_003058a0(s32);
void sceGsSyncPath(s32, s32);
static inline u64 Tag15(s32 qwc, s32 irq)
{
    return (s64)qwc | (u64)(s64)irq << 63 | 0x70000000;
}
void gif_packet_close(Pkt15* p);  // 0x001b80d8: definition moved into src/anon/unit_001b6a50.cpp

extern u32 ys_prize_mu_instance;
extern f32 k_prize_mu_scatter_weight[];
extern f32 k_prize_mu_scatter_unit[];
extern u8 k_prize_mu_desc[][16];
void prize_appear_scattered(u32, u8*, u32);
// 0x1c7d90: moved to src/anon/unit_001c7bc8.cpp

struct VB18 {
    f32 x, y, z, w;
    VB18& operator=(const VB18& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB18 operator-(const Vec4& b) const
    {
        VB18 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct It18 { u8 d[80]; };
struct Pt18 { u8 pad[64]; VB18 rel; u32 pad2; void* fn; u8* owner; };
Vec4* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
void copy_2quads_and_ratio(It18*, Vec4*, u32, u32);  // copy_2quads_and_ratio
s32 YS__MASSOBJ__APPEAR_ITER__exec(It18*, VB18*, s32);
Pt18* YS__SIZEBLOCK__alloc(u8*, s32, void*);  // record_index_calc
void YS__CROWDEFFECT__CROWDEFFECT(Pt18*, u8*, VB18*, u32);
void func_001ce618();
// 001ce508: moved to src/anon/unit_001cd660.cpp
void YS__CROWD_EVENT___OVR_appear(u8* p, u32 a1, u32 a2);

extern u8 D_01d5baa0[5];
extern u32 rand_state;
s32 area_lottery_find_current(void);
u64 __udivdi3(u64, u64);
s32 all5_equal_one(u8*);
void area_lottery_reset_global(s32);
bool area_lottery_visit(void);  // 0x001d9b40: definition moved into src/anon/unit_001d7458.cpp

extern f32 ppp_part_scale[3];
extern u8 ppp_camera_matrix[];
extern u8 ppp_proj_matrix[];
void sceVu0UnitMatrix(f32 (*)[4]);  // vu_store_w_splat
void sceVu0RotMatrixZ(f32 (*)[4], f32 (*)[4], f32);
void sceVu0CopyVector(f32*, u8*);  // memcpy16
void sceVu0ApplyMatrix(f32*, u8*, f32*);
void sceVu0MulMatrix(f32 (*)[4], u8*, f32 (*)[4]);
f32 megabirth_filter_set_matrix(u32 a0, f32 (*m)[4], u8* a2, u32 a3, u8* s);  // 0x0020aec8: definition moved into src/anon/unit_0020ad28.cpp

extern u8 yi_sequence_vtable[];
void YI__SPRITE__Init(void*);
struct Obj20 {
    void* vt;
    u8 base[172];
    u32 f176, f180;
    u32 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1, b8 : 1, b9 : 1, b10 : 1, b11 : 1, b12 : 1, b13 : 1, rest : 18;
    u8 f188;
    u32 f192, f196, f200, f204, f208;
    u8 f212;
    u32 f216, f220, f224, f228, f232, f236, f240, f244, f248, f252, f256, f260, f264, f268, f272, f276, f280, f284, f288;
    u32 f292, f296, f300, f304, f308, f312, f316, f320, f324, f328, f332;
};
// 002395b8: constructor (base init, then clear all state)
void YI__SEQUENCE__SEQUENCE_base(Obj20* p);  // 0x002395b8: definition moved into src/anon/unit_002384f8.cpp

struct Snd23 {
    u8 pad[24];
    u32 bank;
    u32 voice;
    u32 f32_;
    s32 f36;
    u8 pad2[4];
    s16 ids[3];
    s16 sel[3];
    s16 cur;
    u8 pad3[2];
    u32 color;
    s32 len;
    u32 f68;
};
void func_001391c8(Snd23*, u32, u32);
void Tz__LayMsg__SetLayNum(Snd23*, u32);  // copy_3halfwords_44
void Tz__LayMsg__SetSeqNum(Snd23*, u32);  // copy_3halfwords_50
u8* func_0023f1b0(u32);
u32 YI__LAYOUT__SearchSequence(u8*, s16, s32);
void Tz__LayMsg__setMsg_2(Snd23*, u32, u32);
s32 func_0023aa58(u32);
void laybase_set_field48(Snd23*, s32);
void laybase_set_field28(Snd23*, s32);
void entry_set_field68(Snd23*, u32);
void func_001395e8(Snd23*);
void func_00139610(Snd23*);
void func_00139638(Snd23*);
void Tz__LayMsg__create(Snd23* p, u32 a1, u32 bank, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3);  // 0x0023f1e0: definition moved into src/anon/unit_0023e5d0.cpp

extern Opt28 lmmu_sel_options[];
extern u32 lmmu_sel;
extern u32 lmmu_layout;
extern u32 lmmu_help_msg;
void Tz__Select__SetItem(u32, s32, s32, s32, u32, u16, Opt28*, u8*);
u8* func_002891b8(u32, s32);
u32 func_0023aa78(u8*);
u32 func_0023aa98(u8*);
void Tz__Select__SetExOffset(u32, s32, u32, s32);
u32 Tz__MenuUtil__GetAlignType(u32);  // mod10_classify_012
u32 func_0028ddd8(u32);
void func_001395f8(u8*);
void Tz__Select__SetCurrent(u32, s32, s32, s32, s32);
void func_002b4388(u32, Opt28*, s32);
void Tz__LMMU__SetupSel(void);  // 0x0024fbd0: definition moved into src/anon/unit_0024fbd0.cpp

extern u32 alca_layout;
extern s16 alca_lay_list_count;
extern s16* alca_lay_list;
extern u8* D_0035eea8;
s16 func_0023f0c0(u32);
s32 dk_obj2d_is_registered(void*);
struct Obj3;
void func_00138c10(Obj3*, s32);
void func_0028d980(u8*, s32, s32, s32, u32, s32, s32, s32, s32);
u32 func_0023aa98(u8*);
u32 Tz__MenuUtil__GetAlignType(u32);  // mod10_classify_012
s32 YS__MESSAGE__Get(s32);
void Tz__ALCA__SetMess(void);  // 0x00252e50: definition moved into src/anon/unit_00250fb8.cpp

extern u8* cm_party_work;
extern u32 camp_menu_lay_unit_image;
extern u32 camp_menu_lay_unit_seq;
extern u32 camp_menu_lay;
s32 dk_obj2d_is_registered(void*);
u32 func_00256b68(s32);
s32 func_00287bc0(void);
s32 Tz__MenuCursor__isExist(u32);
void func_0028d8c0(u8*, s32, u32, u32, u32, s32, s32, s32);
void func_0028dcc0(u8*, u32);
u8* func_0028d0e0(u32);
void func_00138c78(u32, u32*, u32*);
void func_00138c68(u8*, u32, u32);
void func_00139510(u8*);
void Tz__CmParty__UpdateTopSelActive(u32 w, u8 sync);  // 0x0026d620: definition moved into src/anon/unit_0026c450.cpp

extern u8* D_0035f5bc;
s32 func_00287bc0(void);
void func_00274ac8(void);
void func_0028f7e8(s32);
void jmdic_destroy_objs(void);
u8* func_00287dc0(void);
s32 dk_obj2d_is_registered(void*);
void Tz__MenuObj__DestroyObj(u8*);
void func_0029e9d0(void);
void Tz__JmDic__LeaveAll(s32 k);  // 0x0029aac0: definition moved into src/anon/unit_00299920.cpp

struct VB30 {
    f32 x, y, z, w;
    VB30& operator=(const VB30& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB30 operator-(const VB30& b) const
    {
        VB30 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
union UD30 { u32 u; u8* p; VB30* v; };
struct B30 { f32 a, rad, c; UD30 d; VB30 pos; };
void YS__COLLISION__set(B32*, u8*, u32);
s32 YS__OBJ__is_exist(u8*);
u8* func_0016bba8(u8*, s32, u8*);
struct Find30 { s32 idx; VB30* target; };
void Ts__trap_obj_near_parts(Find30* f);  // 0x002e7d20: definition moved into src/anon/unit_002e7b10.cpp

union UD16 { u32 u; f32 f; };
struct B16 { f32 a, y, c; UD16 d; f32 pos[4]; };
struct Fx16 { f32 t; u32 id; u8 pad[8]; u32 target; };
extern f32 dk_vsync_func_frame_time;
void func_001ba340_x1290(Fx16*) asm("YS__ITEM_EFFECT__use");
u8* YS__ITEM_TABLE__Get(u32);  // table24_find_by_id
void func_001ba528(Fx16*, u16, u32);
void YS__ITEM_EFFECT__end(Fx16*);
u8* func_00176b20(s32);
s32 YS__OBJ__is_exist(u8*);
u32 func_0016a070(u8*);
// 001ba408: moved to src/yasui/libys/itemeffect.cpp

struct Task2 { s32 state; u8 pad[36]; u32 flags; u8 pad2[12]; Task2* next; };
struct Mgr2 { u8 pad[8]; Task2* head; u8 pad2[4]; Task2* cur; u8 pad3[252]; Task2* it; };
union UT2 { Task2* p; u8 c; };
extern UT2 task_manager_current_task;
void func_00102350_x1325(Task2*) asm("TASK__exec");
void TASK_MANAGER__removeTask(Mgr2*, Task2*);
static inline Task2* Next2(Mgr2* m, Task2* t, u32 mask, u32 val)
{
    do {
        t = !t ? m->head : t->next;
    } while (t && (t->flags & mask) != val);
    return t;
}
void TASK_MANAGER__execTasks(Mgr2* m, u32 mask, u32 val) asm("_Z23TASK_MANAGER__execTasksjjjj");
// 001028b0: moved to src/global/unit_001022c0.cpp

struct VObj5 { void** vt; };
struct Snd5 { u32 a; VObj5* dev; u8 pad[128]; u32 h; };
extern void* dk_octree_mon_file;
extern void* dk_octree_owa_file;
extern void* dk_octree_ocl_file;
extern void* dk_octree_och_file;
extern Snd5* dk_octree_model;
extern void* dk_octree_coll_file;
extern u8* dk_octree_draw_file;
void dk__POLYGONSE__destroy(void);
void pointlight_exit(void);
void func_00106420(void*);
void dk__OctDrawFile__dtor(u8*);
void dk__Octree__destroy(void);  // 0x00142f50: definition moved into src/anon/unit_00142c90.cpp

struct Node6 { u8 pad[236]; Node6* sib; Node6* child; u8 pad2[4]; u32 flags; u8 pad3[28]; s16 h280; s16 h282; };
struct St6 { u32 f; u32 pad; };
struct Tree6 { u8 pad[17252]; St6 st[511]; u8 pad2[21344 - 17252 - 4088]; s32 cur; };
s32 octdraw_update_visible_flag(Tree6*, Node6*);
void dk__OctDrawFile__cacheFindDrawObject(Tree6*, Node6*);
void dk_octdrawfile_push_draw_entry(Tree6*, Node6*);
void dk__OctDrawFile__insertDrawObject(Tree6* t, Node6* n, u8 flag) asm("_Z33dk__OctDrawFile__insertDrawObjectjjjj");
static inline __attribute__((always_inline)) u32* StP6(Tree6* t, s32 i) { return &t->st[i].f; }
#define ST6(t) (*StP6((t), (t)->cur))
void dk__OctDrawFile__insertDrawObject(Tree6* t, Node6* n, u8 flag);  // 0x00146f28: definition moved into src/anon/unit_00145600.cpp

struct Pg7 { u8 pad[15552]; s32 total; s32 count; s32 last; u8 pad2[4]; s32 page; s32 n0; s32 n1; s32 n2; u8 pad3; u8 one; };
void dk__Obj2D__localShowGroup(s32);
s32 dk__GAUGE_ENEMY__getBarIndex(Pg7*);
s32 dk__GAUGE_ENEMY__getDispBarIndex(Pg7*);
void func_00139598(u8*);
void gauge_enemy_reset_bar_visibility(Pg7*);
void dk__GAUGE_ENEMY__updateHP(Pg7*, s32, s32);
void gauge_enemy_show_bars(Pg7*, s32);
// 00154950: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_ENEMY__initBars(Pg7* p);

struct Sub4 { u8 pad[396]; void* owner; s32 f400; };
extern f32 dk_vsync_frame_time;
void func_00139598(u8*);
s32 YS__ITEMPIC__CanGetImageData(s32);
u32 YS__ITEMPIC__GetImageData(s32);
u32 func_001b1e70(void);
void dk__SpriteImage__create(u8*, s32, u32, s32);
void dk__Sprite__create(Sub4*, s32, u32, u8*, s32, s32);
void YI__IMAGE__SetTexBP(u8*, s32);  // obj_set4_then_call
void YI__IMAGE__SetClutBP(u8*, s32);  // obj_set32_then_call
void YI__IMAGE__InitLoadImage(u8*);  // obj_dispatch_bitfield64
void dk__Obj2D__DoubleSuicideOn(Sub4*);
void dk_sprite_set_parent(Sub4*, s32);
void func_002ba2e8(s32, s32);
void func_001395a8(u8*);
void func_00138840__43679(u8*) asm("dk__Sprite__update");
void dk__TREASURE_BOX_INFO__update(u8* p);  // 0x001376b8: definition moved into src/anon/unit_001374c8.cpp

typedef unsigned int u128 __attribute__((mode(TI)));
struct Mtx5 { u128 r[4]; };
struct Hdr5 { u8 pad[24]; u32 o24, n28, o32, n36, o40, n44, o48, n52, o56, n60, o64, n68, o72, n76; };
struct Mdl5 {
    u32 h;
    u32 p4, p8, p12, p16, p20, p24, p28;
    u32 n32, n36, n40, n44, n48, n52, n56, f60, f64, f68;
    u8 pad[136];
    u8 b208, b209, b210, b211;
    u32 f212, f216, f220;
};
void dk__OctCollFile__setGroupMask(Mdl5*, u32);
void fmatrix_set_identity(Mtx5*);
void dk__OctCollFile__setMatrix(Mdl5*, Mtx5*);
void dk__OctCollFile__checkAttrKind5(Mdl5*);
void dk__OctCollFile__setup(Mdl5* m, u32 hp, u32 a2);  // 0x001415e8: definition moved into src/anon/unit_00141458.cpp

struct VB6 {
    f32 x, y, z, w;
    VB6() {}
    VB6(const VB6& s) { QCOPY(this, &s); }
    VB6& operator=(const VB6& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
struct Tri6 { VB6 v[2]; };
struct Face6 { u8 pad[10]; u16 n; u8 pad2[4]; };
struct Mesh6 { u8 pad[12]; Face6* faces; u8 pad2[8]; VB6* norms; u8 pad3[32]; u16* list; };
void dk__OctCollFile__createPolygon(Mesh6*, Face6*, Tri6*);  // collect_entry_ptrs_by_halves
s32 segment_polygon_intersect(VB6*, Tri6*, VB6*, VB6*);
// squared distance |b - a| (VU0, hand-written)
static inline f32 Dist2_6(const VB6& b, const VB6& a)
{
    f32 r;
    asm volatile("lqc2 $vf6, 0(%1)\n\tlqc2 $vf4, 0(%2)\n\tvsub.xyzw $vf5, $vf6, $vf4\n\tvmove.xyzw $vf4, $vf5\n\tvmul.xyz $vf5, $vf4, $vf5\n\t"
                 "vaddy.x $vf5, $vf5, $vf5y\n\tvaddz.x $vf5, $vf5, $vf5z\n\tqmfc2 $2, $vf5\n\tmtc1 $2, %0"
                 : "=f"(r) : "r"(&b), "r"(&a) : "$2", "memory");
    return r;
}
u32 dk__OctCollFile__getLineCrossPolygon(Mesh6* m, VB6* ray, s32 n, VB6* out);  // 0x00141e78: definition moved into src/anon/unit_00141458.cpp

extern u8 ys_player_vtable[];
extern u8 ys_player_res[];
extern u32 D_0034e948__48451 asm("ys_player");
void YS__PARTY__ctor_b(u8*, u32, s32, u32);
s32 func_0016a070__48451(u8*) asm("func_0016a070");
u8* func_001a15d0(s32, s32);
s32 func_001818a0(void);
u32 func_0016f6a0(u32, s32);
void YS__PARTY__set_weapon(u8*, u32, s32);
void YS__PLAYER__attach(u8*);
static inline bool HasSub7(s32 k)
{
    return k != 0 && k < 7;
}
// 00177dc8: moved to src/yasui/libys/player.cpp

struct Kind9 { u8 pad[4]; u8 k; };
struct Obj9 { u8 pad[12]; u8* owner; u8 pad2[24]; Kind9* kind; u8 team; };
struct Ent9 { Obj9* obj; u8 pad[12]; u8 sub[32]; };
struct List9 { s32 n; u8 pad[12]; Ent9 e[1]; };
extern u8 ys_attack_kind_hit_table[][7];
s32 YS__ATTACK_CHECK__is_hit(u8*, Obj9*);  // state_check5or6
s32 state_dispatch_0_1_3(u8*, u8*);  // state_dispatch_0_1_3
s32 YS__ATTACK_WORK__is_reflect_range(Ent9*, Ent9*);
void func_0018ea40(Ent9*, Ent9*);
void YS__ATTACK_WORK__reflect(Ent9*, Ent9*);
void YS__ATTACK_WORK_MANAGER__check_reflect(List9* l, Ent9* q);  // 0x0018eb98: definition moved into src/anon/unit_0018d050.cpp

struct Mask11 { u32 on, set, off; u32 Get() { return (on | set) & ~off; } };
struct Hit11 { u8 pad[24]; u32 flags; u32 src; u32* def; };
struct Chr11 { void** vt; };
s32 func_001b58a8(void);
s32 func_0018cdd0(Hit11*);
void YS__LIMIT__ComboHit(void);
void YS__PIERROT__damage_se(Chr11*, Hit11*);
void YS__PIERROT__set_attacker(Chr11*, u32);
void YS__BTLOBJ__add_damage(Chr11*, Hit11*);
void YS__PATTERN__Convert(u32, Hit11*, Chr11*);
void YS__ACT__damage(u8*, Hit11*);
void func_0016cce8(u32, s32, Hit11**, s32, s32);
void func_00186148(Chr11*, Hit11*);
void YS__PIERROT___OVR_exec_damage(Chr11* p, Hit11* h);  // 0x001b3d00: definition moved into src/anon/unit_001b2780.cpp

struct VB13 {
    f32 x, y, z, w;
    VB13() {}
    VB13(const VB13& s) { QCOPY(this, &s); }
    VB13& operator=(const VB13& s) { QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
struct Shk13 { u32 a; f32 b, c; u32 d; VB13 pos; };
s32 YS__LIMIT__get_cost(u8*);
u8* bar_find_named(u32, s32, u32, s32);  // find_entry16_by_half_word
u32 YS__STDOBJ__get_camera_data(u32, s8*);
void func_00185278(u32, u8, f32);
void func_0016af58__52620(VB13*, u32) asm("YS__OBJ__get_dir");
void func_0016b010__52620(u32, VB13*) asm("YS__OBJ__set_wish_dir");
double fptodp(f32);  // float_to_double
s32 dpcmp(double, double);  // double_compare
VB13* func_0016c028__52620(u32) asm("YS__OBJ__get_pos");
void YS__ENEMY__push_out_all(Shk13*);
u8* func_001050d8(s32);
void YS__EVENT__EVENT(u8*, s32, u32);
void YS__EVENT__set_camera_target(u8*, u32);
void YS__EVENT__start(u8*);
#define ID4(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
void YS__LIMIT__camera_start(u8* p, s8* id, u8 flag, f32 shake);  // 0x001b50e0: definition moved into src/anon/unit_001b2780.cpp

extern u32 ys_limit_instance;
extern u8 D_00351eb8[];
extern u8 ys_mission_gauge_vtable[];
extern u8 ys_voice_ee_vtable[];
s32 YS__OBJ__is_exist(u8*);
void YS__VM__dtor(u8*);
void func_0016c7d8(u8*);
void ryj__PAX__ensure(u8*);
void fade_to_zero(u32, f32);
void YS__OBJ__StopEndAll(s32);
void YS__LIMIT_TABLE__update_score(u32, u32);
void func_00170950(u32);
s32 YS__LIMIT__get_cost(u8*);
s32 func_001b5cb8(u8*);
void func_001c8d98(u8*, s32);
void YS__MISSION_GAUGE__destroy(u8*);
void YS__COMBOCOUNTER__dtor(u8*);
void YS__VOICE__dtor_base(u8*);
void func_001ddd88(u8*);
struct NoTail14 { ~NoTail14() {} };
void YS__LIMIT__dtor(u8* p);  // 0x001b4dd0: definition moved into src/anon/unit_001b2780.cpp

struct Ev18 { u32 res; u8 pad[4]; u8* obj; };
struct Sn18 { u8 pad[4]; u16 id; u8 pad2[2]; u16 sy; u8 pad3[4]; s16 kind; s16 sx; u8 arg[2]; };
s32 sa__EVENT__checkStart(u16);
Ev18* func_00227d10(s16);
u8* YS__OBJENTRY__Appear(u32, Vec4*, f32);
void YS__OBJ__is_valid(u8*);  // list_contains_ptr
void func_00233280(u8*);
u32 event_motion_wk_get_free(void);
u32 event_motion_wk_find(s16);
u32 sa__EVENT__getSkeltonName(u32);
u8* sa__EVENT__get_read_wk_by_name_sub(u32, s32, u8*);
u8* func_00102c18(s32, s32, void (*)());
void event_free_read_wk_task();
void sa__EVENT__setDeleteMarkTask();
void func_0017f430(u8*, u32, f32, f32);
void event_motion_wk_setup(u32, Sn18*, Ev18*, u8*);
void sa__EVENT__set_seq_blend_motion(Sn18* p);  // 0x002332a8: definition moved into src/anon/unit_00232f08.cpp

// 00177f50: moved to src/yasui/libys/player.cpp

extern s8 mumi_new_mark_bits;
extern u8* mumi_new_marks;
extern s32 tz_menu_priority;
extern u32 mumi_top_sel;
extern u32 mumi_layout;
s32 dk_obj2d_is_registered(void*);
s32 func_0028afa8(u32);
u8* func_002891b8(u32, s32);
void func_0028d8c0__58307(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__58307(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
void func_00138c68(u8*, u32, u32);
void mumi_mark_current_seen(void);
void Tz__MUMI__CreateNewMark(void);  // 0x002491d0: definition moved into src/anon/unit_00247ff0.cpp

extern s8 ttpt_new_mark_bits;
extern u8* ttpt_new_marks;
extern s32 tz_menu_priority;
extern u32 ttpt_top_sel;
extern u32 ttpt_layout;
s32 dk_obj2d_is_registered(void*);
s32 func_0028afa8(u32);
u8* func_002891b8(u32, s32);
void func_0028d8c0__59439(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__59439(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
void func_00138c68(u8*, u32, u32);
void ttpt_mark_current_seen(void);
void Tz__TTPT__CreateNewMark(void);  // 0x0024e3a8: definition moved into src/anon/unit_0024cda8.cpp

extern u8 D_0035f0b0;
s32 func_00287cd0(void);
u32 func_00240ba0(void);
s32 func_002b4ff8(void);
void func_00287cc0(s32);
s32 func_00287d30(void);
s32 YI__MCARD__Sync(s32);
s32 YI__MCARD__GetResultFormat(void);
void store_global_bool_converted(s32);  // store_global_bool_converted
void func_00234570(u32, s32);
void func_00287d20(s32);
s32 func_002348a8(u32, s32);
u32 YI__MCARD__GetFreeCluster(u32, s32);  // entry32_word
void Tz__MCard__SetFreeSize(u32);  // global_store_half2
void func_00241450(s32);
void Tz__CmSLBase__SetWarningMess(s32, u32);
void func_00287bd0(s32, s32);
void func_002400f8(s32);
void Tz__CmSLBase__SetupWarningConfirm(s32);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords
void Tz__CmSave__CtrlSlotCheck(void);  // 0x0025adf0: definition moved into src/anon/unit_002588e8.cpp

void func_00281b30(u32);
s32 func_00289358(u32);
void Tz__CmEquip__UpdateTopList(void);
void Tz__CmEquip__UpdateEquipList(void);
void cmequip_mark_cur_item_seen(void);
void Tz__CmEquip__UpdateHelpMess(void);
u32 func_0028b040(u32);
s32 func_00269508(u32);
u32 func_0028af88(u32);
s32 Tz__CmTutorial__isDrawType(s32);
s32 Tz__CmTop__isEnableSelector(s32);  // get_global_bit
void Tz__CmTop__CreatePadHelp(s32, s32, s32);
void func_0028af18(u32, u32);
void Tz__CmEquip__DrawUpdate(u32 p, s32 k);  // 0x0026a238: definition moved into src/anon/unit_00269a60.cpp

s32 Tz__JmNewInfo__isCharaHist(s32);
s32 Tz__JmNewInfo__isAnsemHist(s32);
s32 Tz__JmNewInfo__isBattleHist(s32);
s32 Tz__JmNewInfo__isWorldQuestHist(s32);
s32 Tz__JmNewInfo__isWorldMiniGameHist(s32);
s32 Tz__JmNewInfo__isTreasureHist(s32);
s32 Tz__JmNewInfo__isNaviHist(s32);
s32 Tz__JmNewInfo__isSynthesisHist(s32);
s32 Tz__JmNewInfo__isPuzzlePieceHist(s32);
s32 Tz__JmNewInfo__isPuzzleInfoHist(s32);
s32 Tz__JmNewInfo__isAlbumHist(s32, s32);
s32 Tz__JmNewInfo__isStoryHist(s32, s32);
s32 Tz__JmDiagram__GetNewInfo(s32, s32);
s32 Tz__JmNewInfo__isWorldHist(s32 a);  // 0x002acb20: definition moved into src/anon/unit_002a99c8.cpp

struct Ob31;
extern Ob31* jm_puzzle_cursor;
s32 dk_obj2d_is_registered(void*);
void func_00139510(u8*);
s32 cmitem_is_exist_help(void);
void func_00281c50(void);
void func_002b2c80(void);
struct Ob31 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[404];
};
static inline void Kill31(s32 off)
{
    if (dk_obj2d_is_registered((u8*)jm_puzzle_cursor + off)) func_00139510((u8*)jm_puzzle_cursor + off);
}
void Tz__JmPuzzle__LeaveSeqTbl(void);  // 0x002b20b8: definition moved into src/anon/unit_002b1db8.cpp

struct V33 {
    f32 x, y, z, w;
    V33& operator=(const V33& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
V33 plane_from_points_2(const V33*, const V33*, const V33*);
void box_corners_to_planes(V33* out, V33* p);  // 0x00146788: definition moved into src/anon/unit_00145600.cpp

struct V34 {
    f32 x, y, z, w;
    V34() {}
    V34& operator=(const V34& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct Ent34 { u8 pad[192]; V34 pos; u8 pad2[40]; u32 fl; };
void dk__OctDrawFile__calcLODLevel(f32);
void dk__OctDrawFile__calcPartsLOD(u8*, Ent34*, f32);
// VU0 vector helpers: hand-written macro code in the original.
#define DIST34(r, p, q) { a = p; b = q; r = Dist34(a, b, c); }
static inline f32 Dist34(V34& a, V34& b, V34& c)
{
    asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"
                 : : "r"(&c), "r"(&b), "r"(&a) : "memory");
    f32 r;
    asm volatile("lqc2 $vf1,0(%1)\n\tvmul.xyz $vf1,$vf1,$vf1\n\tvaddy.x $vf1,$vf1,$vf1y\n\tvaddz.x $vf1,$vf1,$vf1z\n\t"
                 "vsqrt Q,$vf1x\n\tvwaitq\n\tcfc2.ni $8,$vi22\n\tmtc1 $8,%0"
                 : "=f"(r) : "r"(&c) : "$8", "memory");
    return r;
}
f32 dk__OctDrawFile__calcObjZ(u8* o, Ent34* e, const V34* q);  // 0x00148890: definition moved into src/anon/unit_00147140.cpp

struct Tune37 { u8 pad[96]; f32 f96; f32 f100; u8 pad2[12]; f32 f116; };
extern Tune37* D_00352130__67414 asm("ys_pref_player");
struct Sub37 { u8 pad[431]; u8 st; u8 pad2[4]; f32 f436; };
struct Arg37 { u8 pad[41]; u8 k; };
u8* func_0017df58(s32);
s32 YS__OBJ__is_exist(u8*);
void func_0016cce8__67414(u32, s32, u32*, s32, s32) asm("func_0016cce8");
void YS__PLAYER__add_drive(u8*, f32);
void func_001a1b68__67414(Sub37*, f32) asm("YS__SHEET__add_drive_time");
void YS__PARTY___OVR_attack_callback(u8*, u8*, u32, Arg37*);
// 001798d8: moved to src/yasui/libys/player.cpp

struct V38 {
    f32 x, y, z, w;
    V38() {}
    V38& operator=(const V38& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
// VU0 vector helpers: hand-written macro code in the original.
static inline V38 Sub38(const V38& a, const V38& b)
{
    V38 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Len38(const V38& v)
{
    f32 r;
    asm volatile("lqc2 $vf1,0(%1)\n\tvmul.xyz $vf1,$vf1,$vf1\n\tvaddy.x $vf1,$vf1,$vf1y\n\tvaddz.x $vf1,$vf1,$vf1z\n\t"
                 "vsqrt Q,$vf1x\n\tvwaitq\n\tcfc2.ni $8,$vi22\n\tmtc1 $8,%0"
                 : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
struct Hit38 { u8 pad[12]; s32 n; V38 pos; };
struct Node38 { u8 id; u8 pad; u16 fl; };
struct Out38 { u8* e; u32 id; };
void func_00190128__68827(void) asm("func_00190128");
u8* YS__ENEMY__Each(u8*);
s32 YS__OBJ__can_lockon(u8*);
s32 YS__OBJ__is_hit_attack(u8*);
Node38* func_0016bba8__68827(u8*, s32, Node38*) asm("func_0016bba8");
void func_0018a818__68827(Hit38*, u8*, Node38*) asm("YS__COLLISION__set");
V38* func_0016c028__68827(u32) asm("YS__OBJ__get_pos");
s32 func_00190140(Out38*);
void YS__TARGET__search_btlnpc(Out38* out, u32 cam, f32 range);  // 0x00191218: definition moved into src/anon/unit_001900d0.cpp

struct Hdr39 { u8 pad[4]; u16 nb; u16 na; };
struct Ref39 { u8 pad[44]; u16 k; };
struct Item39 { u8 pad[16]; Ref39* r; u8 pad2[16]; s32 cnt; u8 pad3[0]; };
struct It40 { u8 pad[16]; Ref39* r; u8 pad2[16]; s32 cnt; };
struct Ent39 { u8 pad[32]; s32 k; };
struct Obj39 { u32 p0; u32 pad; u32 hh; u8 pad2[28]; u8* p40; };
s32 func_002ceb08(Obj39*);
s32 Ti__MiniGame__is_enable_unit(u32);
u8* Ti__MGObj__find_free_member_buffer(u32);
It40* Ti__MGObj__append_member_from_zone(u8*, u32, Obj39*, u8*);
void Ti__MGObj__append_member__39(u32, Obj39*, Ent39*, It40*, It40*) asm("Ti__MGObj__append_member");
void YS__UNIT_GROUP__init_minigame(Obj39* o);  // 0x0019a308: definition moved into src/anon/unit_00199688.cpp

struct Act40 { u8 pad[20]; u8 kind; u8 pad2[19]; u32 fl; u8 pad3[24]; u8 lv; };
extern u8* ys_player;
s32 YS__STATUS__IsPeterpanPrizeDrain(void);
s32 YS__STATUS__IsPrizeDrain(void);
void prize_get_with_effect(u8*, u8*, Act40*);
u8* func_00176b20(s32);
s32 YS__OBJ__is_exist(u8*);
s32 YS__PRIZEEFFECT__can_get(Act40*, u8*, f32, f32);  // copy_quad_if_flag
struct Vec4x { f32 a,b,c,d; } __attribute__((aligned(16)));
struct NoTail40 { Vec4x v; ~NoTail40() {} };
// 001a5140: moved to src/anon/unit_001a4db0.cpp

struct Obj41 { u8 pad[92]; u32 p92; u32 p96; u8 pad2[12]; s32 n112; u8 pad3[2920 - 116]; s32 n2920; };
u32 func_001ab800(void);
void to_236830(u32);  // to_236830
void YI__IMAGE__ResetGS(void);
void YI__WIN_SEQ__SetSize(u8*, u32, u32);
void YI__SEQUENCE__Control(u8*);
void YI__SEQUENCE__Draw(u8*);
void ys_window_tail_draw(u8*, u32, u32, u32, u32);
void YS__WINDOW__draw(Obj41*);
void YS__TURNPAGE__draw(u8*, u32, u32);
void YI__SEQUENCE__SetNumber(u8*, s32);
// 001acdc0: moved to src/anon/unit_001abb28.cpp

extern u32 rand_state;
struct Ent42 { s8 id; s8 w; };
struct Tab42 { u8 pad[4]; Ent42 e[5]; };
s32 voice_resolve_speaker(Tab42*, u32, s32, u32);
static inline u32 Rand42(void) { return rand_state *= 0x10dcd; }
u64 __udivdi3(u64, u64);  // the game's own 64-bit unsigned divide (libgcc __udivdi3)
static inline s32 RandN42(u32 n)
{
    u32 r = Rand42();
    return (s32)__udivdi3((u64)r, __udivdi3((u64)(n - 1) + 0x100000000ULL, n));
}
// voice_table_pick_random: not yet matching (scheduling around the game's 64-bit divide calls); left as asm.

// Entire body is hand-written VU0 macro code in the original.
void func_00224600(void* out, const void* m, const void* v);  // 0x00224600: definition moved into src/anon/unit_00222aa8.cpp

struct Obj48 { u8 pad[4]; s16 id; char name[1]; };
extern char str_zmovie_pss_fmt[];
extern char D_00371168[];
extern char str_sec2[];
extern u32 region_language;
extern u8 sa_event_secret_movie_flag;
s32 func_002282f0__77693(s32) asm("sa__EVENT__checkStart");
s32 sa__EVENT__isJumpMode(s32);  // flag_query_by_index
u32 func_0014abd8(void);
void func_0014aa58(u32, s32, s32);
void dk__Fade__fadeIn(u32, s32, s32);
void func_00226ed0(void);
void sprintf(char*, const char*, ...);
void sa__EVENT__initSecretMovie(void);
s32 strncmp(const char*, const char*, s32);
void strlen(char*);  // strlen
s32 func_002ef7a0(s32, char*);
void func_0014a1f0__77693(void) asm("func_0014a1f0");
void func_00102448(u32, s32);
void func_00102c18__77693(s32, s32, void*) asm("func_00102c18");
void func_0022ba88(void);
void sa__EVENT__set_bin_seq_movie(Obj48* o, u32 w);  // 0022bc08: moved to src/sasa/event_movie.cpp (linked unit)

struct Hdr49 { u8 pad[8]; s32 n0; s32 o0; s32 n1; s32 o1; };
struct Thr49 { u8 pad[48]; void* fn; };
struct Th49 { u32 pad; u32 id; };
union U49 { Hdr49* p; u8 c; };
extern U49 yi_vibration_header;
extern s32 yi_vibration_data[2];
extern s32 yi_vibration_counts[2];
extern s32 yi_vibration_active;
extern s32 yi_vibration_timer;
extern s32 yi_vibration_length;
extern s32 yi_vibration_task_state;
s32 func_00102c80(void);
Th49* func_00104190(void);
void GAME_MODE__getExecMode(s32*);
Thr49* func_00102c18__79184(s32, s32, void*) asm("func_00102c18");
Thr49* func_00102788(u32, s32, s32, void*);
void func_0023cf60(void);
void func_0023cdd8(void);
s32 YI__VIBRATION__Create(Hdr49* h);  // 0x0023cde8: definition moved into src/anon/unit_0023c968.cpp

struct Ob50 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
};
extern Ob50* D_0035f03c__80579 asm("camp_menu_lay");
extern Ob50* D_0035f030;
extern u32 camp_menu_list_sel;
extern u32 camp_menu_sub_sel;
extern u32 camp_menu_confirm_sel;
extern u32 cm_top_light_cur;
extern u32 D_0035f044;
extern u32 cm_top_time_draw;
s32 dk_obj2d_is_registered(void*);
s32 func_0028acc8(u32);
void func_0028abe0(u32);
void cmtop_leave_top_and_base_sprite(void);
void Tz__SelHist__LeaveAll(void);
void func_0028d620(u32);
void func_00263d28(void);
void cmtop_leave_list_all(void);
void func_00256c40(void);
void func_00256ea8(void);
void munnydraw_leave_parts(u32);
void timedraw_leave_parts(u32);
void global_zero_4dwords(void);  // global_zero_4dwords
void func_0028ce38(void);
void cmtop_leave_menuobj_munny_time(void);
void func_0025f750(void);
void func_00267768(void);
void func_0026bbf8(void);
void func_0026ee30(void);
void func_00277128(void);
void func_0027c570(void);
void Tz__CmTutorial__FadeOutAll(void);
void Tz__SimpleStat__Leave(void);
void Tz__CmStat__LeaveAll(void);
void Tz__CmTop__LeaveAll(void);  // 0x00254f80: definition moved into src/anon/unit_00254020.cpp

struct ObA51 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[404];
};
struct ObB51 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[432];
};
struct Mgr51 {
    ObA51 grp[9][8];
    ObA51 a;
    ObB51 b, c, d;
    ObB51 e[9];
    ObB51 f[9];
};
extern Mgr51* jm_treasure_list;
s32 dk_obj2d_is_registered(void*);
void func_00139510__82352(void*) asm("func_00139510");
void Tz__JmTreasure__LeaveList(void);  // 0x002a41f0: definition moved into src/anon/unit_002a40c8.cpp

struct Pad53 { u8 pad[8]; u64 trg; };
extern u8* D_0035f634__83558 asm("jm_puzzle_cursor");
Pad53* func_00167f18(s32);
s32 func_00287cd0(void);
void Tz__ItemPicDraw__ChkLoadEntry(void);
s32 check_global_blocks(void);
u16* Tz__JmPuzzle__GetImageInfo(s32);  // list_entry_by_index_checked
void YS__ITEM__Get(u16, s32, s32);
u32 jmpuzzle_get_image_help_msg(void);
u32 YS__MESSAGE__Get__83558(u32) asm("YS__MESSAGE__Get");
void jm_puzzle_show_piece_name(void);
void func_00139580(u8*);
void itempicdraw_reset_state(void);
void func_00287c30(void);
void func_00287cc0(s32);
void Tz__JmPuzzle__UpdateHelpMess(void);
void func_00281e20(void);
s32 jm_puzzle_cursor_is_126_81(void);
void func_00287c90(s32);
void func_00242618(s32, s32);
void func_0028dac8(u8*, s32);
void func_00281b30__83558(void) asm("func_00281b30");
void func_00287c00(s32);
void Tz__JmPuzzle__CtrlItemGet(void);  // 0x002b14f0: definition moved into src/anon/unit_002b0950.cpp

struct Ent54 { u8 b[432]; };
struct Lyt54 { u8 b[76]; };
struct Prm54 { u8 b[32]; };
struct Obj54 {
    u8 pad[188];
    Lyt54 lyt[9];
    u8 pad2[1320 - 188 - 9 * 76];
    Ent54 a[8];
    Ent54 b[8];
    u8 pad3[8244 - 4776 - 8 * 432];
    s32 st;
    u32 pad4;
    s32 na;
    s32 nb;
};
extern u8 D_003755b0[];
extern u8 D_003755b8[];
extern Prm54 D_00375638[];
extern u8 D_01e2bd40[];
u32 func_002c3268(Obj54*);
void Tz__LaySeq__SetSeqNum(Ent54*, u32);  // copy_3halfwords_416
void Tz__LaySeq__SetLayNum(Ent54*, u8*);  // copy_3halfwords_422
void Tz__LayMsg__SetLayNum__84943(Lyt54*, u32) asm("Tz__LayMsg__SetLayNum");
void Tz__LayMsg__SetSeqNum__84943(Lyt54*, Prm54*) asm("Tz__LayMsg__SetSeqNum");
s32 dk_obj2d_is_registered(void*);
void func_00138c10__84943(u8*, s32) asm("func_00138c10");
void func_002cb0e8(u8*, u8*, f32);
void dk__WM_LANDING__set_mode2(Obj54* o);  // 0x002c3368: definition moved into src/anon/unit_002c2228.cpp

struct Grid55 { s8 cols; u8 pad; s16 size; };
struct UV55 { s16 u[4]; s16 v[4]; };
extern Grid55 jm_puzzle_grid_layout_table[];
u32* func_002b23e0__86355(s32) asm("Tz__JmPuzzle__GetImageInfo");
static inline void Put55(UV55* o, const UV55& t, s32 a, s32 b, s32 c, s32 d)
{
    o->u[0] = t.u[a]; o->v[0] = t.v[a];
    o->u[1] = t.u[b]; o->v[1] = t.v[b];
    o->u[2] = t.u[c]; o->v[2] = t.v[c];
    o->u[3] = t.u[d]; o->v[3] = t.v[d];
}
void Tz__JmPuzzle__CalcUV(u32 a0, s32 idx, s32 mode, UV55* out);  // 0x002b28b0: definition moved into src/anon/unit_002b1db8.cpp

struct Rec57 { u8 pad[8]; u32 v; };
struct Obj57 { u32 vt; u8 pad[84]; u8 b88; u8 pad2[7]; u32 h; u32 pad3; u8 sub[4]; void* m; };
extern u8 ti_mg_eh_sidecar_vtable[];
extern u8 str_eh_22[];
extern u8 ti_mg_ehsidecar_task_table[];
extern u8* ys_player;
void Ti__MiniGame__MiniGame(Obj57*, s32, u32, s32);
void Ti__MapPathOpt__MapPathOpt(u8*);
void func_002ceae8(Obj57*, char*, u8*);
u32 func_001708f8(char*, s32);
Rec57* bar_find_nth(u32, s32, s32);  // entry_array_find_nth
void Ti__MapPathOpt__set(u8*, u32);
void func_002e64b0(u32);
u32 func_001050c8(void);
void* func_001063c0(s32, u32);
void Ti__Afp__Afp(void*, u32);
void Ti__MiniGame__create_task(s32, u8*);
void func_0016bd60(u8*, s32);
u8* YS__OBJ__SearchByEntry(s32);
void Ti__MG_EHSidecar__start_path(Obj57*);
// 002e1f70: moved to src/anon/unit_002e1908.cpp

V33 plane_from_points_2(const V33*, const V33*, const V33*);
void box_corners_to_planes_2(V33* out, V33* p);  // 0x001468f0: definition moved into src/anon/unit_00145600.cpp

struct V62 {
    f32 x, y, z, w;
    V62() {}
    V62(const V62& o) { QCOPY(this, &o); }
} __attribute__((aligned(16)));
struct Obj62 { u8 pad[86]; u16 pow; u8 pad2[2]; u16 se; };
struct Itm62 { u8 pad[10]; u16 atk; };
struct Hp62 { s32 hp; s32 max; };
struct Tune62 { u8 pad[324]; f32 thr; };
extern u8* ys_player;
extern s32 D_0032dfc8;
extern Tune62* D_00352130__89182 asm("ys_pref_player");
s32 YS__LEVELUP__CanAddExp(Obj62*);
u8* func_00177860(u8*);
Itm62* get_global_35c63c(void);  // get_global_35c63c
s32 YS__OBJ__is_exist(u8*);
s32 YS__LEVELUP__AddExp(s32);
void dk__Exp__print(V62*, s32, s32);
void func_001c0890(u16);
void YS__PIERROT__AddExp(Obj62* o, u8* e, const V62* pos);  // 0x001b4198: definition moved into src/anon/unit_001b2780.cpp

struct Snd63 { u8 pad[5]; u8 pri; };
struct Obj63 { u8 pad[32]; u32 fl; u8 m[2492]; u8* pl; };
s32 func_001bd590(Obj63*);
void YS__PLAYER_COMMAND__make_override_menu(Obj63*, u8*);
void func_001bc778(u8*);
void command_menu_add_first_command(Obj63*, u8*);
void YS__FIELD_COMMAND__rebuild_menu(Obj63*);
s32 YS__FIELD_COMMAND__has_magic(Obj63*);
Snd63* YS__COMMAND_MENU__add(u8*, s32, s32, s32);
s32 YS__PLAYER_COMMAND__is_disable_item(Obj63*);
s32 YS__PLAYER__is_changing(u8*);
s32 func_001917c0(void);
void YS__FIELD_COMMAND__make_top_a(Obj63* o);  // 0x001be5f0: definition moved into src/anon/unit_001bc568.cpp

struct Snd64 { u8 pad[5]; u8 pri; };
struct Obj64 { u8 pad[32]; u32 fl; u8 pad2[348]; u8 m[2144]; u8* pl; };
extern u8 ys_mutex_1[];
extern u8 D_00351eb8[];
void func_001bc778(u8*);
s32 YS__MUTEX__is_lock(u8*, s32);
s32 YS__MISSION__info_flag_bit1(void);
s32 func_001a36e0(s32);
s32 func_001a3570(s32);
u16* func_001a3868(s32);
s32 YS__SACRIFICE__GetCommandStatus(u16*);
Snd64* func_001bc780__91789(u8*, s32, s32, s32) asm("YS__COMMAND_MENU__add");
void YS__FIELD_COMMAND__make_form(Obj64* o);  // 0x001beb00: definition moved into src/anon/unit_001bc568.cpp

void Ti__MGOarashi__init(s32, s32);
void func_002d6f28(s32, s32);
void Ti__MGJump__init(s32, s32);
void worldmap__Manager__initialize(void);
void YS__LIGHTCYCLE__Init(void);
void Ti__MG_ALEscape__init(s32);
void Ti__MG_EHSidecar__init(s32);
void YS__MISSION__OptionStart(s32 k);  // 0x001d7218: definition moved into src/anon/unit_001d68e0.cpp

extern s8 trte_new_mark_bits;
extern u8* trte_new_marks;
extern s32 tz_menu_priority;
extern u32 trte_top_sel;
extern u32 trte_layout;
s32 dk_obj2d_is_registered(void*);
s32 func_0028afa8(u32);
u8* func_002891b8(u32, s32);
void func_0028d8c0__93727(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__93727(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
void func_00138c68(u8*, u32, u32);
void trte_mark_current_seen(void);
void Tz__TRTE__CreateNewMark(void);  // 0x0024aef0: definition moved into src/anon/unit_00249ef0.cpp

struct It70 { u8 type; u8 pad[3]; u32 v; };
extern u8* ttpt_score_msg;
extern char* D_0035edf8;
extern u32 ttpt_top_sel;
extern s32 D_0035edf4;
extern u8 D_003722e0[];
extern u8 D_003722e8[];
extern char str_time_mmssff_fmt[];
extern char str_d_ttpt_score[];
s32 dk_obj2d_is_registered(void*);
void memset(void*, s32, s32);
s32 func_002891e8(u32);
It70* func_001d56c8(u8);
u32 YS__MESSAGE__Get__94859(s32) asm("YS__MESSAGE__Get");
s32 func_00192c40(u32, char*);
void dk__Clock__vCountToHMSMS(u32, s32*, s32*, s32*, s32*);
char* YS__MESSAGE__Sprintf(char*, const char*, ...);
s32 func_00192b30(char*);
void func_00192c90(u32, char*);
void Tz__TTPT__UpdateScore(void);  // 0x0024e228: definition moved into src/anon/unit_0024cda8.cpp

extern s8 lmmu_new_mark_bits;
extern u8* lmmu_new_marks;
extern s32 tz_menu_priority;
extern u32 lmmu_top_sel;
extern u32 lmmu_layout;
s32 dk_obj2d_is_registered(void*);
s32 func_002892f8(u32);
u8* func_002891b8(u32, s32);
void func_0028d8c0__96362(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0__96362(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
void func_00138c68(u8*, u32, u32);
void lmmu_mark_current_seen(void);
void Tz__LMMU__CreateNewMark(void);  // 0x002507a0: definition moved into src/anon/unit_0024fbd0.cpp

struct ObB74 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    u8 pad[432];
};
struct Sys74 {
    u8 w0[816];
    u8 w1[816];
    u8 w2[3376 - 1632];
    ObB74 a[24];
    u8 pad[24304 - 3376 - 24 * 436];
    ObB74 b[24];
};
extern u32 camp_menu_list_sel;
extern u32 camp_menu_sub_sel;
extern u32 camp_menu_confirm_sel;
Sys74* func_00257770(void);
s32 dk_obj2d_is_registered(void*);
void func_00139510__97494(void*) asm("func_00139510");
s32 func_0028acc8(u32);
void func_0028abe0(u32);
void LeaveWarn74(void) asm("_ZN2Tz6CmItem9LeaveWarnEv");
void LeaveWarn74(void);  // 0x00262cb8: definition moved into src/anon/unit_0025f6b8.cpp

s32 Tz__JmNewInfo__isWorldCharaNew(s32);
s32 Tz__JmNewInfo__isAnsemNew(s32);  // test_bit_global_b
s32 Tz__JmNewInfo__isBattleNew(s32);  // test_bit_global_a
s32 Tz__JmNewInfo__isWorldQuestNew(s32);
s32 Tz__JmNewInfo__isWorldMiniGameNew(s32);
s32 Tz__JmNewInfo__isTreasureNew(s32);
s32 Tz__JmNewInfo__isNaviNew(s32);
s32 Tz__JmNewInfo__isSynthesisNew(s32);
s32 Tz__JmNewInfo__isPuzzlePieceNew(s32);
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32);
s32 Tz__JmNewInfo__isAlbumNew(s32, s32);
s32 Tz__JmNewInfo__isStoryNew(s32, s32);
s32 Tz__JmDiagram__GetNewInfo(s32, s32);
s32 Tz__JmNewInfo__isWorldNew(s32 a);  // 0x002ac9b0: definition moved into src/anon/unit_002a99c8.cpp

struct Ent80 { u8 b[432]; };
struct Lyt80 { u8 b[76]; };
struct Prm80 { u8 b[32]; };
struct Obj80 {
    u8 pad[188];
    Lyt80 lyt[9];
    u8 pad2[1320 - 188 - 9 * 76];
    Ent80 a[8];
    Ent80 b[8];
    u8 pad3[8244 - 4776 - 8 * 432];
    s32 st;
    u32 pad4;
    s32 na;
    s32 nb;
};
extern u8 D_003755a0[];
extern u8 D_003755a8[];
extern Prm80 D_00375640[];
extern u8 D_01e2bd30[];
u32 func_002c3268__99908(Obj80*) asm("func_002c3268");
void Tz__LaySeq__SetSeqNum__99908(Ent80*, u32) asm("Tz__LaySeq__SetSeqNum");
void Tz__LaySeq__SetLayNum__99908(Ent80*, u8*) asm("Tz__LaySeq__SetLayNum");
void Tz__LayMsg__SetLayNum__99908(Lyt80*, u32) asm("Tz__LayMsg__SetLayNum");
void Tz__LayMsg__SetSeqNum__99908(Lyt80*, Prm80*) asm("Tz__LayMsg__SetSeqNum");
s32 dk_obj2d_is_registered(void*);
void func_00138c10__99908(u8*, s32) asm("func_00138c10");
void func_002cb0e8(u8*, u8*, f32);
void dk__WM_LANDING__set_mode3(Obj80* o);  // 0x002c34d0: definition moved into src/anon/unit_002c2228.cpp

struct Obj81 { u32 p0; u32 p4; };
struct Ent81 { u8 pad[8]; u32 k; };
void worldmap__Event__execLibretto(Obj81*, u32);
u32 func_002c6218(void);
void worldmap__CameraManager__remove(u32, s32);
s32 YS__WORLDFLAG__GetUpdateFlag(u8*);
void func_00102448(u32, s32);
Ent81* func_001b8800_101452(u8) asm("YS__WORLDFLAG__Get");
void YS__WORLDFLAG__exec(Ent81*, s32);
void qsort(void*, s32, s32, void*);
s32 func_002bfcf8(const void*, const void*);
void worldmap__Event__exec(Obj81* o);  // 0x002bfb90: definition moved into src/anon/unit_002bebd0.cpp

struct Rec83 { u8 pad[8]; u32 v; };
struct Obj83 { u32 vt; u8 pad[84]; u8 b88; u8 pad2[7]; u32 h; u32 pad3; u8 sub[4]; void* m; };
extern u8 ti_mg_eh_sidecar_vtable[];
extern u8 str_eh_22[];
extern u8 ti_mg_ehsidecar_task_table[];
extern u8* ys_player;
void func_002ce958_102666(Obj83*, s32, u32, s32) asm("Ti__MiniGame__MiniGame");
void Ti__MapPathOpt__MapPathOpt(u8*);
void func_002ceae8_102666(Obj83*, char*, u8*) asm("func_002ceae8");
u32 func_001708f8(char*, s32);
Rec83* func_00168b38_102666(u32, s32, s32) asm("bar_find_nth");
void Ti__MapPathOpt__set(u8*, u32);
void func_002e64b0(u32);
u32 func_001050c8(void);
void* func_001063c0(s32, u32);
void Ti__Afp__Afp(void*, u32);
void Ti__MiniGame__create_task(s32, u8*);
void func_0016bd60(u8*, s32);
u8* YS__OBJ__SearchByEntry(s32);
void func_002e2350_102666(Obj83*) asm("Ti__MG_EHSidecar__start_path");
// 002e20d8: moved to src/anon/unit_002e1908.cpp

struct Pr84 { s32 x, y; };
struct St84 {
    s32 a[16]; s32 f64; s32 b[16]; s32 f132; s32 c[3]; s32 d[6]; s32 e[16]; s32 f[16]; s32 g[4];
    s32 f316, f320; Pr84 h[10]; Pr84 k[10]; s16 f484, f486;
};
void clear_fixed_blocks(St84* s);  // 0x00319a60: definition moved into src/anon/unit_003197d0.cpp

struct V86 {
    f32 x, y, z, w;
    V86() {}
    V86& operator=(const V86& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
// VU0 vector helpers: hand-written macro code in the original.
static inline V86 Sub86(const V86& a, const V86& b)
{
    V86 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline void Norm86(V86& v)
{
    asm volatile("lqc2 $vf1,0(%0)\n\tvmul.xyz $vf2,$vf1,$vf1\n\tvaddy.x $vf2,$vf2,$vf2y\n\tvaddz.x $vf2,$vf2,$vf2z\n\t"
                 "vsqrt Q,$vf2x\n\tvwaitq\n\tcfc2.ni $8,$vi22\n\tvaddq.x $vf2,$vf0,Q\n\tmtc1 $8,$f0\n\tvnop\n\t"
                 "vdiv Q,$vf0w,$vf2x\n\tvwaitq\n\tvmulq.xyz $vf1,$vf1,Q\n\tsqc2 $vf1,0(%0)"
                 : : "r"(&v) : "$8", "$f0", "memory");
}
static inline void Cross86(V86& r, const V86& a, const V86& b)
{
    asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf3,$vf0,$vf0\n\t"
                 "vopmula.xyz ACC,$vf1,$vf2\n\tvopmsub.xyz $vf3,$vf2,$vf1\n\tsqc2 $vf3,0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
}
static inline void AddTo86(V86& a, const V86& b)
{
    asm volatile("lqc2 $vf1,0(%0)\n\tlqc2 $vf2,0(%1)\n\tvadd.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"
                 : : "r"(&a), "r"(&b) : "memory");
}
struct Cam86 { u8 pad[80]; V86 eye; V86 at; V86 up; };
// 00107700: moved to src/naka/libkn/camera.cpp

struct Rec91 { u16 id; u8 pad[26]; u8 b28; u8 pad2[3]; u16 h32; };
struct Dat91 { u8 pad; u8 kind; };
struct Wk91 { u8 pad[52]; u32 snd; };
union U91 { Wk91* p; u8 c; };
extern U91 D_01d48cb0_106899 asm("ys_limit_instance");
Rec91* YS__COMMAND_ELEM__Get(u32);
Dat91* YS__LIMIT_TABLE__Get(u16);
Wk91* func_001050d8_106899(s32) asm("func_001050d8");
void YS__LIMIT__LIMIT(Wk91*, Dat91*, u8*, f32);
s32 func_001d3f80(Dat91*);
void YS__PLAYER__add_drive(u8*, f32);
s32 to_1bbf80_field28(Rec91*);  // to_1bbf80_field28
void YS__BTLOBJ__add_mp(u8*, s32, s32);
void func_00176d68(u8*, u8);
u8* func_0017df58(s32);
s32 YS__OBJ__is_exist(u8*);
void func_001c9780(u8*, f32);
void YS__LIMIT__exec(Wk91*, s32);
void YS__FORM_LEVEL__CheckLimit(u8*, u32);
void func_0016cce8_106899(u32, s32, u32*, s32, s32) asm("func_0016cce8");
void YS__LIMIT__Start(u32 id, u8* e);  // 0x001b4430: definition moved into src/anon/unit_001b2780.cpp

struct Sp90 { f32 r; f32 h; u32 pad; f32 x, y, z; u8 pad2[8]; };
struct Obj90 { union { s32 n; f32 nf; }; u8 pad[16]; Sp90 s[1]; };
void func_00144450(f32*);
void func_001447c0(f32*, f32, f32, f32, f32, f32, f32);
#define MIN90(a, b) ((a) < (b) ? (a) : (b))
void YS__OBJCLSN__calc_bounding_box(Obj90* o, f32* b);  // 0x001b7c80: definition moved into src/anon/unit_001b6a50.cpp

struct Gs100 { u8 pad[128]; u8* tab; u8 pad2[36]; u64 st; };
struct Idx100 { s32 f0; s32 f4; s32 f8; };
struct Ctx100 { u8 pad[12]; Idx100* idx; };
struct Req100 { s32 id; s32 snd; s32 off; u8 on; };
extern s32 ppp_stop;
extern Gs100* ppp_part_mng;
u8* pppCreatePObject(Gs100*, u8*);
void KeVu0CopyVecXYZ(u8*, u8*);  // vec3_copy
void pppKeHitBorn(u8* o, Req100* r, Ctx100* c);  // 0x001fc1a0: definition moved into src/anon/unit_001fb350.cpp

extern s8 heft_new_mark_bits;
extern u8* heft_new_marks;
extern s32 tz_menu_priority;
extern u32 heft_top_sel;
extern u32 heft_layout;
s32 dk_obj2d_is_registered(void*);
s32 func_00244938(s32);
u8* func_002891b8(u32, s32);
void func_0028d8c0_110390(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0_110390(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
void func_00138c68(u8*, u32, u32);
void Tz__HEFT__UpdateNewMark(void);
void Tz__HEFT__CreateNewMark(void);  // 0x00244c30: definition moved into src/anon/unit_00242478.cpp

extern s8 hbte_new_mark_bits;
extern u8* hbte_new_marks;
extern s32 tz_menu_priority;
extern u32 hbte_top_sel;
extern u32 hbte_layout;
s32 dk_obj2d_is_registered(void*);
s32 func_0028afa8(u32);
u8* func_002891b8(u32, s32);
void func_0028d8c0_111552(u8*, s32, s32, s32, u32, s32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0_111552(u8*, u8*) asm("func_0028dcc0");
void func_00139648(u8*);
u32 func_0023aa18(u8*);
u32 func_0023aa38(u8*);
void func_00138c68(u8*, u32, u32);
void hbte_mark_current_seen(void);
void Tz__HBTE__CreateNewMark(void);  // 0x0024c6a0: definition moved into src/anon/unit_0024ba58.cpp

extern u32 cm_top_party_info;
extern s8 D_0035f058;
extern s8 D_0035f059;
extern s8 D_0035f05a;
extern s8 D_0035f064;
extern u8 D_0035f060[];
s32 func_00281100(u32);
s32 func_002813b8(void);
s32 func_0027aa78(void);
u8* func_001a8bd0(s32);
s32 get_bits5_at(u8*, s32);  // get_bits5_at
void Tz__CmTop__ResetCurPos(void);
void Tz__CmTop__ChkCurPos(void);  // 0x00257c78: definition moved into src/anon/unit_00254020.cpp

struct Sub96 { u8 pad[184]; u32 fl; };
union UA96 { u8* p; u32 u; };
union UB96 { s8* p; u32 u; };
extern UA96 jm_diagram_layout;
extern UB96 jm_diagram_work;
extern s32 tz_menu_priority;
extern u32 jiminy_item_seq;
extern u32 jiminy_item_image;
extern u32 jiminy_layout;
extern u32 D_00374b3c;
extern u32 D_00374b40;
s32 dk_obj2d_is_registered(void*);
void func_00139510_113723(void*) asm("func_00139510");
u8* func_002766d0(void);
s32 func_00287bc0(void);
void func_0028d8c0_113723(u8*, s32, u32, u32, u32, u32, s32, s32) asm("func_0028d8c0");
void func_0028dcc0_113723(u8*, u8*) asm("func_0028dcc0");
static inline void Flag96(u8* e) { Sub96* sb = (Sub96*)(e + 24); sb->fl |= 8; }
void Tz__JmDiagram__CreateActive(void);  // 0x002a1220: definition moved into src/anon/unit_002a0908.cpp

struct Ref99 { u8 pad[36]; s32 ref; };
struct Hdr99 { u32 type; u8 pad; u8 kind; };
struct Node99 { u32 a; u8 sub[4]; s32 cat; u32* p; u32 f16; u32 b; Ref99* r0; Ref99* r1; u32 pad; s32 f36; };
extern Node99* ti_mg_obj_members;
extern s32 D_00361fb0[];
Hdr99* func_0016e920(u32);
s32 Ti__MGObj__IsInitAppear(Hdr99*);
s32 func_002cf638_115228(s32) asm("Ti__MGObj__find_free_member_buffer");
void func_002cf2d0(u8*);
void Ti__LFlag__set(u8*, s32, s32);
Node99* Ti__MGObj__append_member(u32 a, u32 b, u32* p, Ref99* r0, Ref99* r1);  // 0x002cf750: definition moved into src/anon/unit_002cf260.cpp

struct Obj98 { u8 pad[28]; u8 pos[844]; u32 lst; u8 m[4]; };
s32 func_0028d008_116312(s32) asm("Tz__MenuCursor__isExist");
void Tz__MenuCursor__Create(s32, s32, s32, u8*, s32, s32);
u32 func_002891d0(u32);
void Tz__MenuCursor__SetParent(s32, u32);  // record408_set_and_refresh
s32 func_00289310(u32);
s32 func_002891e8(u32);
void func_002890e0(u32, s32, s32, s32, s32);
void Tz__Select__SetSeqNum(u32, s32, s32, s32, s32, s32, s32);
void Tz__LightCur__setParent(u8*, u32);  // record_set_value_refresh
void func_001396b0_116312(u8*) asm("dk__Obj2D__DoubleSuicideOn");
void dk__WM_LANDING__drawList(Obj98* o);  // 0x002c40d8: definition moved into src/anon/unit_002c3c90.cpp

// ---- 00226478
HeapE* GetAllocatorE(void) asm("_ZN4AREA12GetAllocatorEv");
void* AllocE(u32 n) asm("_ZN4AREA5AllocEj");
void PaxCtorE(void* p) asm("_ZN3ryj3PAXC1Ev");
void EvAllocInitE(void* self, void* buf, s32 n) asm("_ZN2sa11EVENT_ALLOC4initEPvi");
void* YS__CACHE_BUFF__FixAlloc(s32 n);  // alloc_align128
void LIGHTSET__init(void* p);
struct PoolA { u32 v; PoolA() { v = 0; } };
struct PoolB { s32 id; u32 v; PoolB() { id = -1; } };
struct PoolC { u32 a, b; PoolC() { a = 0; b = 0; } };
struct PoolD { u32 a, b, c; PoolD() { a = 0; b = 0; c = 0; } };
struct PoolE {
    u32 f0; s32 f4; u8 pad8[8]; u8 pax[32]; s16 f48; s16 pad50;
    PoolE() { PaxCtorE(pax); f4 = -1; f48 = -1; }
    ~PoolE() {}
    static void* operator new[](unsigned int n) { return AllocE(n); }
};
struct PoolF {
    s32 f0; u32 f4; u8 f8; u8 pad9[7]; s32 f16; u32 f20; u32 f24; u32 f28; u8 f32; u8 pad33[15]; u8 f48; u8 pad49[35];
    PoolF() { f16 = -1; f0 = -1; f4 = 0; f20 = 0; f28 = 0; f8 = 0; f32 = 0; f48 = 0; }
    static void* operator new[](unsigned int n) { return AllocE(n); }
};
struct PoolG {
    s32 f0; s32 f4; u32 f8; u8 pad[52];
    PoolG() { f0 = -1; f4 = -1; f8 = 0; }
    ~PoolG() {}
    static void* operator new[](unsigned int n) { return AllocE(n); }
} __attribute__((aligned(16)));
struct PoolH {
    s32 f0; s32 f4; u32 f8; u8 pad[10]; u8 f22; u8 f23; u8 pad2[16];
    PoolH() { f0 = -1; f4 = -1; f8 = 0; f22 = 0; f23 = 0; }
    static void* operator new[](unsigned int n) { return AllocE(n); }
};
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));

extern PoolA* D_0035dce0;
extern PoolB* sa_event_camera_wk;
extern PoolC* D_0035dce8;
extern PoolD* sa_event_spline_wk;
extern u8 sa_event_read_heap[];
extern void* sa_event_heap_buf;
extern s32 sa_event_heap_size;
extern PoolF* sa_event_read_wk;
extern PoolE* sa_event_effect_wk;
extern PoolG* sa_event_motion_ctrl_wk;
extern PoolH* sa_event_entry_pool;
extern PoolI* sa_event_idx_data;

// Allocate and construct the event/effect object pools.
void sa__EVENT__fixAlloc(void);  // 0x00226478: definition moved into src/anon/unit_00224780.cpp

// ---- 00254770
struct AllocVt254 { void* (*alloc)(void* self, u32 size, void* ra); };
struct AllocObj254 { AllocVt254* vt; };
struct Holder254 { u8 pad[20]; AllocObj254* al; };
extern u8 D_0035f057;
extern u8* g_menuObj254 asm("camp_menu_lay");
extern u8* D_0035f040;
extern void* g_sel0_254 asm("D_0035f044");
extern void* g_sel1_254 asm("cm_top_time_draw");
extern u32 camp_menu_lay_unit_image;
extern u32 camp_menu_lay_unit_seq;
extern s32 tz_menu_priority;
extern u32 D_0035f018;
extern Holder254* dk_obj2d_heap;
extern AllocObj254* menu_allocator;
extern u8 dk_obj2d_vtable[];
extern u8 tz_layout_vtable[];
extern u8 D_0035ebb8[];
extern u8 D_00372988[], D_00372a18[], cm_top_font_color_seq_table[], D_003729a8[], D_003729b0[], D_003729b8[], D_00372990[], D_00372998[];
extern u16 D_00372aa6;
u8* menu_alloc_caller(u32 size);
void func_0031a838(u8* p);
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8* p);  // obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8* p);  // obj_ctor_36eae8
void Tz__MenuUtil__CreateLay(u8* a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i);
void Tz__Layout__SetImageCache(u8* p);
void func_00290cf0(u32 a, u8* b, u32 c, u32 d, s32 e, u8* f, u8* g);
void Tz__SelHist__Init(u32 a, u32 b, u8* c, u8* d, u8* e);
void Tz__CMenuHelp__Init(u32 a, u32 b, u8* c, u8* d, u8* e);  // store_globals_and_init
void func_002590b0(u8* a, u32 b, u8* c, u8* d, u8* e, s32 f, u32 g, u32 h);
u8* GetLayout254(u8* p) asm("func_0023f1b0");
u32 func_0023c4b8(u8* p, u32 a);
u32 func_00236ca8(u32 p, u32 a);
void Tz__MunnyDraw__MunnyDraw(void* p, u32 a, u32 b, u8* c);
void Tz__MunnyDraw__Create(void* p, u32 a, u32 b, u32 c, u32 d);
void Tz__TimeDraw__TimeDraw(void* p, u32 a, u32 b, u32 c, u8* d);
void Tz__TimeDraw__Create(void* p, u32 a, u32 b, u32 c, u32 d);
void unitload_init_buffers(void);
s32 func_00287bc0(void);
void func_0028fb28(u32 a, u32 b);
void func_00257050(u32 a, u32 b, u32 c);
void Tz__CmParty__Setup(void);
void func_0026c9c8(void);
void Tz__CmTop__SetupTop(void);
s32 func_002887c8(void);
void cmtop_restore_top_page(void);
void func_002551a8(void);
void func_00288750(void (*fn)(void));

static inline void* Alloc254(u32 size) { return menu_allocator->vt->alloc(menu_allocator, size, __builtin_return_address(0)); }

// Build the menu layout objects for this screen and start its fade.
void Tz__CmTop__Setup(void);  // 0x00254770: definition moved into src/anon/unit_00254020.cpp

// ---- 0025a660
extern void* cm_sl_confirm_sel;
extern u8 D_0035f0b0;
s32 func_00287cd0(void);
s32 select_update_input(void* s);
s32 func_00287c10(void);
s32 func_0028acc8_a660(void* s) asm("func_0028acc8");
s32 func_00289310_a660(void* s) asm("func_00289310");
void func_0028abe0_a660(void* s) asm("func_0028abe0");
void Tz__CmSLBase__LeaveWarningWin(void);
bool func_002b55e0(void);
s32 YI__MCARD__Sync(s32 a);
s32 func_00233e60(void);
void func_00287c30(void);
void func_00287d20(s32 a);
s32 func_00287bc0(void);
void func_002b5af0(void);
void func_0028f7e8(s32 a);
void cmsave_setup_confirm(void);
void global_zero_4dwords(void);  // global_zero_4dwords
void func_00240be0(void);
s32 Tz__CmSLBase__isExistWarningWin(void);
void Tz__CmSLBase__ResetWarningWinWait(void);  // zero_global_byte_c
s32 func_00240ba0_a660(void) asm("func_00240ba0");
s32 func_002348a8_a660(s32 slot, s32 a) asm("func_002348a8");
void func_002b5108_a660(u32 msg, s32 slot) asm("Tz__CmSLBase__SetWarningMess");
void func_00287c00(s32 m);
void func_002b5558(void);
void func_00287cc0(s32 s);
void func_00234570_a660(s32 slot, void* p) asm("func_00234570");
void func_00287bd0(s32 a, s32 b);
s32 Tz__CmSLBase__isWarningWinWait(void);  // get_global_byte_c
s32 func_0028ae28(void* s, s32 a);
s32 Tz__MenuBase__PadSE(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 func_00242848(s32 a);
void func_002b4ee0(void);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index

// Memory-card menu: per-frame state update.
void Tz__CmSave__CtrlErrorConfirm(void);  // 0x0025a660: definition moved into src/anon/unit_002588e8.cpp

// ---- 0025b7b8
extern void* cm_sl_list_sel;
s32 func_00287cd0(void);
s32 select_update_input(void* s);
s32 func_00289310_b7b8(void* s) asm("func_00289310");
s32 YI__MCARD__Sync(s32 a);
bool func_002b55e0(void);
void global_obj_teardown(void);
void func_00287c30(void);
s32 func_00287bc0(void);
void func_0028af18_b7b8(void* s, u32 a) asm("func_0028af18");
void func_0028f7e8(s32 a);
void cmsave_setup_confirm(void);
s32 func_00240ba0_b7b8(void) asm("func_00240ba0");
s32 func_002b5490(void);
void func_002b54f8(void);
void func_00287cc0(s32 s);
void cmsave_update_help_mess(void);
s32 func_002348a8_b7b8(s32 slot, s32 a) asm("func_002348a8");
void func_00234570_b7b8(s32 slot, void* p) asm("func_00234570");
void Tz__CmSave__SelCheck(void);
s32 func_00287df0_b7b8(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a);
s32 func_0028afa8_b7b8(void* s) asm("func_0028afa8");
void func_00240bc0(s32 a);
void Tz__CmSLBase__SetupWarningWin(s32 a);
s32 func_002419e8(void);
void func_002b5108_b7b8(u32 msg, s32 slot) asm("Tz__CmSLBase__SetWarningMess");
void Tz__CmSLBase__SetupWarningConfirm(s32 a);
void func_00287bd0(s32 a, s32 b);
void Tz__CMenuHelp__FadeOut(void);  // sync_global_index_if_changed
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords
s32 Tz__MCard__isBrokenData(s32 a);
struct SaveEnt { u16 a; s16 b; u8 pad[4]; u32 flags; u8 pad2[20]; };
SaveEnt* func_00241f10(void);
s32 mcard_calc_file_size(s32 a);
void func_00241450(s32 a);
void func_00287d20(s32 a);
s32 Tz__MCard__isFileUse(s32 a);
void func_002400f8(s32 a);
void func_00287da0(void);
void func_002b5558(void);
void func_00287c00(s32 m);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index

// Memory-card load menu: per-frame state update.
void Tz__CmSave__CtrlList(void);  // 0x0025b7b8: definition moved into src/anon/unit_002588e8.cpp

// ---- 002648b8
extern void* D_0035f01c_48b8 asm("camp_menu_list_sel");
s32 func_00287cd0(void);
s32 select_update_input(void* s);
s32 func_00289310_48b8(void* s) asm("func_00289310");
s32 func_00287c10(void);
s32 Tz__SelHist__isExist(s32 a);
s32 Tz__CmStat__isExistTopList(void);
s32 cmtop_list_find_registered(void);
void menu_pad_mask_add(s32 a);
void Tz__CmStat__LeaveTopList(void);
void func_0028f7e8(s32 a);
void func_00287c30(void);
s32 func_00287bc0(void);
void Tz__CmStat__FreePlayerSheet(void);
void Tz__CmTop__SetupTop(void);
void Tz__CmStat__SetupHelp(void);
s32 func_0028ae28(void* s, s32 a);
s32 cmstat_is_top_list_seq_141(void);
void func_0028ab20(void* s);
void cmstat_set_top_list_seq_141(void);
void func_0028fa98(s32 a);
void func_00287cc0(s32 s);
s32 func_00287df0_48b8(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a);
void Tz__CMenuHelp__FadeOut(void);  // sync_global_index_if_changed
void Tz__CmStat__FadeOutTopList(void);
u8* func_002891b8_48b8(void* p, s32 n) asm("func_002891b8");
void func_0028fb68(s32 a, u32 b);
u32 func_002891e8_48b8(void* s) asm("func_002891e8");
u32 cmstat_mask_nth_set_bit(u32 a);
void func_00257050_48b8(s32 a, u32 b, s32 c) asm("func_00257050");
void func_00287c00(s32 m);
void func_00287c90(s32 a);
void func_00287da0(void);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords

// Party/item menu: per-frame state update.
void Tz__CmStat__CtrlTop(void);  // 0x002648b8: definition moved into src/anon/unit_002640a8.cpp

// ---- 00268db8
extern void* D_0035f01c_8db8 asm("camp_menu_list_sel");
extern void* D_0035f018_8db8 asm("D_0035f018");
extern void* D_0035f010_8db8 asm("cm_top_party_info");
extern void* cm_equip_work;
s32 func_00287cd0(void);
s32 select_update_input(void* s);
s32 func_00289310_8db8(void* s) asm("func_00289310");
s32 func_00287bc0(void);
s32 Tz__CmEquip__isExistList(void);
s32 Tz__ItemStat__isExist(void* p);
s32 Tz__SelHist__isExist(s32 a);
s32 cmtop_list_obj_exists(void);
s32 cmtop_list_find_registered(void);
void menu_pad_mask_add(s32 a);
void func_00256c40(void);
void Tz__CmEquip__LeaveList(void);
void statwin_stop_all_parts(void* p);
s32 func_00287c10(void);
void func_00287c30(void);
void func_0028f7e8(s32 a);
void Tz__CmEquip__CheckAutoReplenishment(void);
s32 func_00257070(s32 a);
u8* func_00281180(void* p, s32 i);
void YS__PARTRAM__recharge(u32 a);
void Tz__CmEquip__SetupTop(void);
s32 Tz__CmEquip__isBaseLoop(void);
void Tz__CmEquip__SetLoopList(void);
void func_0028fa98(s32 a);
void Tz__CmEquip__UpdateHelpMess(void);
void func_00287c90(s32 a);
s32 func_0028afa8_8db8(void* s) asm("func_0028afa8");
void func_0026b8f0(void);
s32 func_00287df0_8db8(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a);
struct Ent268 { u16 id; u8 pad[4]; };
Ent268* func_00281f20(void* p);
s32 Tz__CmEquip__isApFull(void);
void Tz__CmEquip__SetupAbilityWarning(void);
void func_00287bd0(s32 a, s32 b);
void func_00287c00(s32 m);
void Tz__ItemPicDraw__ChkLoadEntry(void);
void func_00281e20(void);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords
void cmequip_equip_selected(u32 id);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index
void func_00256e80(void);
void Tz__CMenuHelp__FadeOut(void);  // sync_global_index_if_changed
void Tz__CmEquip__FadeOutList(void);
void func_00281b30_8db8(void) asm("func_00281b30");
void cmtutorial_start(s32 a, s32 b);
void func_00287cc0(s32 s);
void cmequip_pack_and_sort(void);
void func_00287da0(void);

// Item-list menu: per-frame state update.
void Tz__CmEquip__CtrlEquip(void);  // 0x00268db8: definition moved into src/anon/unit_00268b30.cpp

// ---- 002d0290
struct Src2d0 { s32 id; u8 pad; u8 type; };
struct Vec2d0 { f32 x, y, z, w; };
u8* AllocR(u32 size) asm("_ZN4AREA5AllocEj");
u32 func_00167f18_0290(s32 a) asm("func_00167f18");
void Ti__MGOarashiPlayer__MGOarashiPlayer(u8* p, Src2d0* s, u32 v, u32 a, f32 f);
void Ti__MGJumpPooh__MGJumpPooh(u8* p, Src2d0* s, u32 v, u32 a, f32 f);
void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2(u8* p, Src2d0* s, u32 v, u32 a, f32 f);
void Ti__MGObj__MGObj(u8* p, Src2d0* s, s32 k, u32 a, f32 f);
void Ti__MGHachimitsuPo__MGHachimitsuPo(u8* p, Src2d0* s, u32 a, f32 f);
void Ti__MGHachimitsuPod__MGHachimitsuPod(u8* p, Src2d0* s, u32 a, f32 f);
void Ti__MGOarashiPo__ctor_2(u8* p, Src2d0* s, u32 a, f32 f);
void Ti__MGOarashiBalloon__MGOarashiBalloon_2(u8* p, Src2d0* s, u32 a, f32 f);
void Ti__MGOarashiPiglet__MGOarashiPiglet(u8* p, Src2d0* s, u32 a, f32 f);
void func_00177f50_0290(u8* p, Src2d0* s, s32 k, u32 v, u32 a, f32 f) asm("YS__PLAYER__PLAYER");
void Ti__MGOarashiGimObj__MGOarashiGimObj(u8* p, Src2d0* s, s32 k, u32 a, f32 f);
void Ti__MGJumpGimObj__MGJumpGimObj(u8* p, Src2d0* s, u32 a, f32 f);
void Ti__MGHachimitsuGopher__MGHachimitsuGopher(u8* p, Src2d0* s, u32 a, f32 f);
void Ti__MGHachimitsuGimObj__MGHachimitsuGimObj(u8* p, Src2d0* s, u32 a, f32 f);
void obj_ctor_basic(u8* p, Src2d0* s, u32 a, f32 f);
void obj_ctor_arg(u8* p, Src2d0* s, Vec2d0* v, f32 f);

// Create the effect object for a source entry according to its type.
u8* Ti__MGObj__create(Src2d0* s, u32 a, f32 f);  // 0x002d0290: definition moved into src/anon/unit_002cf260.cpp

// ---- 00254ab8
struct ListVt254 { void* f[6]; void (*setItem)(void* self, s32 i, u32 a, s32 b, s32 c, s32 y, u32 col); };
struct List254 { ListVt254* vt; };
extern u8* D_0035f02c;
extern u8* D_0035f030_4ab8 asm("D_0035f030");
extern void* D_0035f010_4ab8 asm("cm_top_party_info");
extern u32 camp_menu_lay_unit_image;
extern u32 camp_menu_lay_unit_seq;
extern u32 camp_menu_lay;
extern u8 D_0035f056;
extern u8 D_0035ef60;
extern u32 D_00372974;
extern u32 D_00372970;
s32 func_00139d78_4ab8(u8* p) asm("dk_obj2d_is_registered");
void func_0028d8c0(u8* q, s32 id, u32 a, u32 b, u32 c, s32 d, s32 e, s32 f);
u8* func_00256b68_4ab8(s32 a) asm("func_00256b68");
List254* func_00287dc0_4ab8(void) asm("func_00287dc0");
void func_0023d808(List254* l, s32 id);
s32 func_00281100_4ab8(void* p) asm("func_00281100");
s32 get_entry20_field16(void* p, s32 i);  // get_entry20_field16
s32 func_00281538(void* p, s32 i);
s32 Tz__MenuObj__isActive(List254* l, s32 i);
s32 party_info_entry_field4(void* p, s32 i);
u32 func_00281238(void* p, s32 i);
s32 func_0027aa78(void);
void func_0023e858(List254* l, s32 i, f32 f);
void func_0023e8b8(List254* l, s32 i, f32 f);
void func_0023e8d8(List254* l, s32 i, f32 f);
s32 func_002811b0(void* p, s32 i);
void Tz__MenuObj__SetHidePartAll(List254* l, s32 i, s32 a, s32 b);
void store_byte_2912(List254* l, s32 i, s32 k);  // store_byte_2912
void Tz__MenuObj__SetColor(List254* l, s32 i, s32 a, s32 b, s32 c, s32 d);
void func_0023e9c8(List254* l, s32 i, u8* p);
void Tz__MenuObj__SetDelaySprite(List254* l, s32 i, u8* p);

void Tz__CmTop__SetupPartyObj(void);  // 0x00254ab8: definition moved into src/anon/unit_00254020.cpp

// ---- 0025fb48
extern void* D_0035f01c_fb48 asm("camp_menu_list_sel");
extern void* D_0035f010_fb48 asm("cm_top_party_info");
s32 func_00287cd0(void);
s32 select_update_input(void* s);
s32 func_00289310_fb48(void* s) asm("func_00289310");
s32 func_00287c10(void);
s32 Tz__CmItem__isExistTop(void);
s32 cmtop_list_find_registered(void);
s32 cmtop_list_obj_exists(void);
s32 Tz__SelHist__isExist(s32 a);
void menu_pad_mask_add(s32 a);
void func_00256ea8(void);
void func_00262118(void);
void Tz__SelHist__LeaveAll(void);
void func_00287c30(void);
void func_0028af18_fb48(void* s, u32 a) asm("func_0028af18");
void func_0028f7e8(s32 a);
void Tz__CmTop__SetupTop(void);
void Tz__CmEquip__SetupTop(void);
s32 func_002570a0(s32 a);
s32 func_00281100_fb48(void* p) asm("func_00281100");
void Tz__CmAbility__SetupFromEquip(s32 a, s32 b);
void cmitem_set_category(s32 a);
void func_00257050_fb48(s32 a, s32 b, s32 c) asm("func_00257050");
void Tz__CmItem__SetupStock(void);
s32 func_0028ae28(void* s, s32 a);
void func_0028ab20(void* s);
void func_00256e30(void);
void func_0028fa98(s32 a);
void func_00287c90(s32 a);
s32 func_0028afa8_fb48(void* s) asm("func_0028afa8");
void Tz__CmItem__SelCheck(void);
s32 func_00287df0_fb48(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a);
s32 func_00257070(s32 a);
s32 func_002891e8_fb48(void* s) asm("func_002891e8");
void func_00287da0(void);
void func_00256e80(void);
void Tz__CMenuHelp__FadeOut(void);  // sync_global_index_if_changed
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index
void func_002620a0(void);
void func_00287c00(s32 m);
u8* func_002891b8_fb48(void* p, s32 n) asm("func_002891b8");
void func_0028fb68(s32 a, u32 b);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords

void Tz__CmItem__CtrlTop(void);  // 0x0025fb48: definition moved into src/anon/unit_0025f6b8.cpp

// ---- 002a0cb8
struct Pad2a0 { u64 trig; u64 rep; };
struct Ent2a0 { u16 a; u16 b; u16 c; u16 d; };
struct Win2a0 { u8 pad0; s8 idx; u8 pad1[70]; s16 x; s16 w; s16 y; s16 h; Ent2a0 ent[1]; };
extern u8 D_0035f5e1;
extern u8 jm_diagram_file_requested;
// Read through a union: the original reloads it after every halfword store (no strict aliasing).
extern union { Win2a0* p; s16 h; } D_0035f5d4_0cb8 asm("jm_diagram_work");
extern union { u8* p; s16 h; } D_0035f5d8_0cb8 asm("jm_diagram_layout");
Pad2a0* func_00167f18_0cb8(s32 a) asm("func_00167f18");
s32 func_00287cd0(void);
s32 func_00287bc0(void);
void func_002a1cd8(void);
void func_002a1bf8(void);
void Tz__JmDiagram__UpdateGra(void);
s32 Tz__Jiminy__isExistParent(void);
s32 Tz__Jiminy__isExistSeqTbl(void);
void menu_pad_mask_add(s32 a);
s32 func_00287c10(void);
void Tz__JmDiagram__LeaveAll(s32 m);
s32 func_00292630(void);
void jmdiagram_file_free(void);
void func_00287c30(void);
s32 func_00276358(void);
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b);
void Tz__Jiminy__LoadData(s32 a);  // state_dispatch_0_1_2
void func_002925c0(void);
void Tz__JmReport__Setup(void);
void Tz__JmCollection__Setup(void);
void Tz__JmNewInfo__SetCharaFlg(u16 a);
void Tz__JmDic__SetupDiagramCharaInfo(Win2a0* w, s32 m);
void func_00138cb8(u8* p, s32* x, s32* y);
s16 func_0023aa18_0cb8(u8* p) asm("func_0023aa18");
s16 func_0023aa38_0cb8(u8* p) asm("func_0023aa38");
s32 state_is_150(void);  // state_is_150
void Tz__Jiminy__SetLoopMainFrame(void);
void func_00287c90(s32 a);
s32 func_00139d78_0cb8(u8* p) asm("dk_obj2d_is_registered");
void Tz__JmDiagram__CreateCursor(void);
void Tz__JmDiagram__CalcSelIdx(void);
void Tz__JmDiagram__SetCharaName(void);
void Tz__JmDiagram__CreateActive(void);
void Tz__JmDiagram__MoveCursor(Pad2a0* p);
s32 func_00242618_0cb8(s32 a, s32 b) asm("func_00242618");
void func_002a1398(void);
void func_00287da0(void);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index
void func_002a0780(void);
void Tz__Jiminy__FadeOutHelp(void);
void func_00287c00(s32 m);
void func_00287cc0(s32 s);
s32 func_00242848(s32 a);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords

void Tz__JmDiagram__CtrlSel(void);  // 0x002a0cb8: definition moved into src/anon/unit_002a0908.cpp

// ---- 002f8e58
f32 __ieee754_sqrtf(f32 x);
typedef union { f32 value; u32 word; } FloatShape2f8;
#define GET_FLOAT_WORD_2F8(i, d) do { FloatShape2f8 gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD_2F8(d, i) do { FloatShape2f8 sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
f32 acosf_2f8e58(f32 x) asm("_Z15__ieee754_acosfjjjj");

// fdlibm/newlib __ieee754_acosf (sqrtf is __ieee754_sqrtf).
static const f32 one = 1.0f, pi = 3.1415925f, pio2_hi = 1.57079625f, pio2_lo = 7.54978942e-08f,
    pS0 = 0.166666657f, pS1 = -0.325565785f, pS2 = 0.201212525f, pS3 = -0.0400555357f,
    pS4 = 0.000791535014f, pS5 = 3.47933092e-05f, qS1 = -2.4033947f, qS2 = 2.02094555f,
    qS3 = -0.68828392f, qS4 = 0.0770381466f;

f32 acosf_2f8e58(f32 x);  // 0x002f8e58: definition moved into src/newlib/libm/ef_acos.c

// ---- 0029ba88
extern void* jiminy_list_sel;
extern s8 D_0035f5c4;
s32 select_update_input(void* s);
s32 func_00287cd0(void);
s32 func_00287bc0(void);
s32 Tz__Jiminy__isExistParent(void);
s32 func_0028acc8_ba88(void* s) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void);
void menu_pad_mask_add(s32 a);
s32 func_00287c10(void);
void Tz__JmDic__LeaveAll(s32 m);
s32 func_00292630(void);
s32 func_00293200(void);
void func_00276690(s32 a);
void func_002766b0(s32 a);
void func_00287c30(void);
void func_0028af18_ba88(void* s, u32 a) asm("func_0028af18");
s32 func_00276358(void);
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b);
void Tz__Jiminy__LoadData(s32 a);  // state_dispatch_0_1_2
void func_002925c0(void);
void Tz__JmCollection__Setup(void);
void Tz__JmDic__SetupWorldSel(void);
void jmdic_setup_chara_info_page(void);
s32 func_00289310_ba88(void* s) asm("func_00289310");
s32 state_is_150(void);  // state_is_150
void Tz__Jiminy__SetLoopMainFrame(void);
void func_00287c90(s32 a);
void func_0029ecf0_x5029(void) asm("Tz__JmDic__SelCheck");
s32 func_00287df0_ba88(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index
void Tz__JmDic__FadeOutAll(void);
void Tz__Jiminy__FadeOutHelp(void);
s32 func_002891e8_ba88(void* s) asm("func_002891e8");
s32 func_0028b038(void* s);
void func_002765e8(s32 a, s32 b, s32 c);
void func_00287c00(s32 m);
void func_00287cc0(s32 s);
void func_00287da0(void);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords

void Tz__JmDic__CtrlCharaSel(void);  // 0x0029ba88: definition moved into src/anon/unit_0029ba88.cpp

// ---- 002af748
struct Win2af { u8 pad[486]; u16 flags; };
extern void* jiminy_list_sel;
Win2af* func_002a9d68(void);
s32 select_update_input(void* s);
s32 func_00287cd0(void);
s32 func_00287bc0(void);
s32 func_00287c10(void);
s32 Tz__Jiminy__isExistParent(void);
s32 func_0028acc8_f748(void* s) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl(void);
void menu_pad_mask_add(s32 a);
void jmpuzzle_leave_on_puzzle_mode(s32 a);
void func_00287c30(void);
void func_0028af18_f748(void* s, u32 a) asm("func_0028af18");
s32 func_00276358(void);
void Tz__Jiminy__SetParentSeqNum(s32 a, s32 b);
void Tz__JmPuzzle__SetupTop(void);
void Tz__JmPuzzle__SetupGame(void);
void Tz__JmPuzzle__SetupTutorial(void);
s32 func_00289310_f748(void* s) asm("func_00289310");
s32 state_is_150(void);  // state_is_150
void Tz__Jiminy__SetLoopMainFrame(void);
void func_00287c90(s32 a);
void func_002b3b78_x5147(void) asm("Tz__JmPuzzle__SelCheck");
s32 func_00287df0_f748(s32 a, s32 b, s32 c, void (*d)(void), s32 e) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32 a);
void Tz__SelHist__FadeOut(s32 a);  // record884_refresh_by_index
void Tz__JmPuzzle__FadeOutAll(void);
void Tz__Jiminy__FadeOutHelp(void);
void func_00287c00(s32 m);
void func_00287cc0(s32 s);
s32 func_002891e8_f748(void* s) asm("func_002891e8");
s32 func_0028b038(void* s);
void func_002765e8(s32 a, s32 b, s32 c);
void func_00287da0(void);
s32 jmpuzzle_nth_flagged_index(s32 a);
void Tz__JmPuzzle__RequestGraLoad(s32 a);
s32 func_00288040(void);
void global_zero_4dwords(void);  // global_zero_4dwords

void Tz__JmPuzzle__CtrlSel(void);  // 0x002af748: definition moved into src/anon/unit_002af748.cpp

// ---- 001c3150
struct Stat1c3 {
    u32 abil[11];
    u8 c44, c45, c46, c47, c48;
    u8 pad49[3];
    f32 f52, f56, f60, f64;
    u16 h68, h70, h72, h74, h76, h78, h80, h82;
    f32 f84, f88, f92, f96, f100, f104, f108, f112, f116;
};
struct Prm1c3 {
    u8 pad[284];
    u16 h284; u16 pad286;
    f32 f288, f292, f296, f300;
    u16 h304; u16 pad306;
    u16 h308; u16 pad310;
    f32 f312, f316, f320;
    u8 pad324[4];
    u8 b328; u8 pad329[3];
    u16 h332; u16 pad334;
    f32 f336, f340, f344, f348, f352;
    u16 h356; u16 pad358;
    u8 pad360[4];
    f32 f364, f368, f372;
};
struct Item1c3 { u8 pad[4]; u16 abil; };
extern Prm1c3* D_00352130_3150 asm("ys_pref_player");
Item1c3* func_001a80c8_3150(s32 id) asm("YS__ITEM_TABLE__Get");

// Apply one equipped ability/item id to the character's stat block, then mark the ability as held.
void YS__ABILITY__set_item(Stat1c3* s, s32 id);  // 0x001c3150: definition moved into src/anon/unit_001c2b58.cpp

// ---- 002859f0
struct Save285 { u32 seen[51]; u32 fresh[64]; };
// Reloaded after every u32 store in the original (no strict aliasing).
extern union { Save285* p; u32 u; } cm_new_flg_bits;
u32* func_002859a0(void);
void* func_001a8bd0_59f0(s32 a) asm("func_001a8bd0");
u32 func_001a8c10(void* p, s32 i);
u8* YS__SHEET__AllocPart(u32 m, s32 a);  // state_dispatch_0_1_14
void YS__SHEET__Free(u8* c);
u32 func_00281420(void);
u32 func_002814b0(s32 i);
u16* func_001a8110(u16* it);
s32 byte_list_contains(u8 a);
s32 func_001a3570_59f0(u16 id) asm("func_001a3570");
void ucall_2859f0(void) asm("_Z29cm_new_flg_mark_new_equipmentv");

static inline void MarkFresh(u32* have, u32 id) {
    if (id && !(have[id >> 5] & (1 << (id & 31)))) {
        u32* f = cm_new_flg_bits.p->fresh;
        f += id >> 5;
        *f |= 1 << (id & 31);
    }
}

static inline void MarkSeen(u32* have, u32 id) {
    if (!(have[id >> 5] & (1 << (id & 31)))) {
        u32* f = cm_new_flg_bits.p->seen;
        f += id >> 5;
        *f |= 1 << (id & 31);
    }
}

// Flag equipment/items the player now holds that were not owned before.
void ucall_2859f0(void);  // 0x002859f0: definition moved into src/anon/unit_002853b8.cpp

// ---- 002b47a0
struct VObj2b4 { void (**vt)(VObj2b4*); };
struct Heap2b4 { void (**vt)(Heap2b4*, void*); };
extern s32 cm_sl_dummy_seq, cm_sl_lay_unit_seq, cm_sl_lay_unit_image;
extern u32 cm_sl_seq_num_tbl;
extern void* cm_sl_list_sel;
extern void* cm_sl_confirm_sel;
extern VObj2b4* cm_sl_warning_win;
extern VObj2b4* D_0035f658;
extern void* D_0035f65c;
extern void* D_0035f660;
extern u32 cm_sl_list_item_sprites[4];
extern u32 cm_sl_list_sprites[3][4];
extern VObj2b4* cm_sl_layout;
extern VObj2b4* D_0035f668;
extern void* D_0035f66c;
extern void* cm_sl_time_draw;
extern VObj2b4* D_0035f674;
extern void* D_0035f678;
extern VObj2b4* cm_sl_light_cur;
extern VObj2b4* D_0035f6c0;
extern void* cm_save_help_msg_buf;
extern void* cm_sl_warning_mess_buf;
extern Heap2b4* D_0032ba14_47a0 asm("menu_allocator");
void SelectDtor2b4(void* p) asm("_ZN2Tz6SelectD1Ev");
void Tz__Select__Free(void* p);
void DeleteArr2b4(void* p) asm("_ZdaPv");
void Tz__MunnyDraw__dtor(void* p);
void obj_release_via_vtable(void* p);
void Tz__ScrollBar__dtor(void* p);
void Tz__CmComm__InitConfirmMess(s32 a);
void Tz__SelHist__Exit(void);
void Tz__CMenuHelp__Exit(void);
void mcard_shutdown(void);
void YI__MCARD__End(void);
void dk__SoftReset__enable(void);

void ttarget_2b47a0(void) asm("_Z17ttarget0_002b47a0v");

// Tear down everything the memory-card menu created.
void ttarget_2b47a0(void);  // 0x002b47a0: definition moved into src/anon/unit_002b3ac8.cpp

// ---- 002fe0c0
typedef int qs_cmp_t(const void*, const void*);
#define min(a, b) (a) < (b) ? a : b
#define swapcode(TYPE, parmi, parmj, n) { \
    long i = (n) / sizeof (TYPE); \
    register TYPE *pi = (TYPE *) (parmi); \
    register TYPE *pj = (TYPE *) (parmj); \
    do { \
        register TYPE t = *pi; \
        *pi++ = *pj; \
        *pj++ = t; \
    } while (--i > 0); \
}
#define SWAPINIT(a, es) swaptype = ((char *)a - (char *)0) % sizeof(long) || \
    es % sizeof(long) ? 2 : es == sizeof(long)? 0 : 1;
static inline __attribute__((always_inline)) void qs_swapfunc(char *a, char *b, int n, int swaptype)
{
    if (swaptype <= 1)
        swapcode(long, a, b, n)
    else
        swapcode(char, a, b, n)
}
#define swap(a, b) \
    if (swaptype == 0) { \
        long t = *(long *)(a); \
        *(long *)(a) = *(long *)(b); \
        *(long *)(b) = t; \
    } else \
        qs_swapfunc(a, b, es, swaptype)
#define vecswap(a, b, n) if ((n) > 0) qs_swapfunc(a, b, n, swaptype)
static inline __attribute__((always_inline)) char *qs_med3(char *a, char *b, char *c, qs_cmp_t *cmp)
{
    return cmp(a, b) < 0 ?
           (cmp(b, c) < 0 ? b : (cmp(a, c) < 0 ? c : a ))
          :(cmp(b, c) > 0 ? b : (cmp(a, c) < 0 ? a : c ));
}
// newlib qsort (med3/swapfunc inlined)
void qsort_2fe0c0(void *a, unsigned int n, unsigned int es, qs_cmp_t *cmp) asm("qsort");
void qsort_2fe0c0(void *a, unsigned int n, unsigned int es, qs_cmp_t *cmp);  // 0x002fe0c0: definition moved into src/newlib/libc/qsort.c
#undef min
#undef swapcode
#undef SWAPINIT
#undef swap
#undef vecswap

// ---- 003191f8
extern u8 D_01e4c7b8;
extern u8 D_01e4c7b9;
extern u8 D_01e4c7ba;
extern u8 D_01e4c7bb;
extern u8 D_01e4c7bc;
extern u8 D_01e4c7bd;
extern u8 D_01e4c7be;
extern u8 D_01e4c7bf;
extern u8 D_01e4c7c0;
extern u8 D_01e4c7c1;
extern u8 D_01e4c7c2;
extern u8 D_01e4c7c3;
extern u8 D_01e4c7c4;
extern u8 D_01e4c7c5;
extern u8 D_01e4c7c6;
extern u8 D_01e4c7c7;
extern u8 D_01e4c7c8;
extern u8 D_01e4c7c9;
extern u8 D_01e4c7ca;
extern u8 D_01e4c7cb;
extern u8 D_01e4c7cc;
extern u8 D_01e4c7cd;
extern u8 D_01e4c7ce;
extern u8 D_01e4c7cf;
extern u8 D_01e4c7d0;
extern u8 D_01e4c7d1;
extern u8 D_01e4c7d2;
extern u8 D_01e4c7d3;
extern u8 D_01e4c7d4;
extern u8 D_01e4c7d5;
extern u8 D_01e4c7d6;
extern u8 D_01e4c7d7;
extern u8 D_01e4c7d8;
extern u8 D_01e4c7d9;
extern u8 D_01e4c7da;
extern u8 D_01e4c7db;
extern u8 D_01e4c7dc;
extern u8 D_01e4c7dd;
extern u8 D_01e4c7de;
extern u8 D_01e4c7df;
extern u8 D_01e4c7e0;
extern u8 D_01e4c7e1;
extern u8 D_01e4c7e2;
extern u8 D_01e4c7e3;
extern u8 D_01e4c7e4;
extern u8 D_01e4c7e5;
extern u8 D_01e4c7e6;
extern u8 D_01e4c7e7;
extern u8 D_01e4c7e8;
extern u8 D_01e4c7e9;
extern u8 D_01e4c7ea;
extern u8 D_01e4c7eb;
extern u8 D_01e4c7ec;
extern u8 D_01e4c7ed;
extern u8 D_01e4c7ee;
extern u8 D_01e4c7ef;
extern u8 D_01e4c7f0;
extern u8 D_01e4c7f1;
extern u8 D_01e4c7f2;
extern u8 D_01e4c7f3;
extern u8 D_01e4c7f4;
extern u8 D_01e4c7f5;
extern u8 D_01e4c7f6;
extern u8 D_01e4c7f7;
extern u8 D_01e4c7f8;
extern u8 D_01e4c7f9;
extern u8 D_01e4c7fa;
extern u8 D_01e4c7fb;
extern u8 D_01e4c7fc;
extern u8 D_01e4c7fd;
extern u8 D_01e4c7fe;
extern u8 D_01e4c7ff;
extern u8 D_01e4c800;
extern u8 D_01e4c801;
extern u8 D_01e4c802;
extern u8 D_01e4c803;
extern u8 D_01e4c804;
extern u8 D_01e4c805;
extern u8 D_01e4c806;
extern u8 D_01e4c807;
extern u8 D_01e4c808;
extern u8 D_01e4c809;
extern u8 D_01e4c80a;
extern u8 D_01e4c80b;
extern u8 D_01e4c80c;
extern u8 D_01e4c80d;
extern u8 D_01e4c80e;
extern u8 D_01e4c80f;
extern u8 D_01e4c810;
extern u8 D_01e4c811;
extern u8 D_01e4c812;
extern u8 D_01e4c813;
extern u8 D_01e4c814;
extern u8 D_01e4c815;
extern u8 D_01e4c816;
extern u8 D_01e4c817;
extern u8 D_01e4c818;
extern u8 D_01e4c819;
extern u8 D_01e4c81a;
extern u8 D_01e4c81b;
extern u8 D_01e4c81c;
extern u8 D_01e4c81d;
extern u8 D_01e4c81e;
extern u8 D_01e4c81f;
extern u8 D_01e4c820;
extern u8 D_01e4c821;
extern u8 D_01e4c822;
extern u8 D_01e4c823;
extern u8 D_01e4c824;
extern u8 D_01e4c825;
extern u8 D_01e4c826;
extern u8 D_01e4c827;
extern u8 D_01e4c828;
extern u8 D_01e4c829;
extern u8 D_01e4c82a;
extern u8 D_01e4c82b;
extern u8 D_01e4c82c;
extern u8 D_01e4c82d;
extern u8 D_01e4c82e;
extern u8 D_01e4c82f;
extern u8 D_01e4c830;
extern u8 D_01e4c831;
extern u8 D_01e4c832;
extern u8 D_01e4c833;
extern u8 D_01e4c834;
extern u8 D_01e4c835;
extern u8 D_01e4c836;
extern u8 D_01e4c837;
extern u8 D_01e4c838;
extern u8 D_01e4c839;
extern u8 D_01e4c83a;
extern u8 D_01e4c83b;
extern u8 D_01e4c83c;
extern u8 D_01e4c83d;
extern u8 D_01e4c83e;
extern u8 D_01e4c83f;
extern u8 D_01e4c840;
extern u8 D_01e4c841;
extern u8 D_01e4c842;
extern u8 D_01e4c843;
extern u8 D_01e4c844;
extern u8 D_01e4c845;
extern u8 D_01e4c846;
extern u8 D_01e4c847;
extern u8 D_01e4c848;
extern u8 D_01e4c849;
extern u8 D_01e4c84a;
extern u8 D_01e4c84b;
extern u8 D_01e4c84c;
extern u8 D_01e4c84d;
extern u8 D_01e4c84e;
extern u8 D_01e4c84f;
extern u8 D_01e4c850;
extern u8 D_01e4c851;
extern u8 D_01e4c852;
extern u8 D_01e4c853;
extern u8 D_01e4c854;
extern u8 D_01e4c855;
extern u8 D_01e4c856;
extern u8 D_01e4c857;
extern u8 D_01e4c858;
extern u8 D_01e4c859;
extern u8 D_01e4c85a;
extern u8 D_01e4c85b;
extern u8 D_01e4c85c;
extern u8 D_01e4c85d;
extern u8 D_01e4c85e;
extern u8 D_01e4c85f;
extern u8 D_01e4c860;
extern u8 D_01e4c861;
extern u8 D_01e4c862;
extern u8 D_01e4c863;
extern u8 D_01e4c864;
extern u8 D_01e4c865;
extern u8 D_01e4c866;
extern u8 D_01e4c867;
void init_dwarf_reg_size_table(void);  // 0x003191f8: definition moved into src/libgcc/unwind-dw2.c

// ---- 002fac40
f32 scalbnf(f32, s32);  // float_round_abs
f32 floorf(f32);
extern const s32 k_rem_pio2f_init_jk[];
extern const f32 k_rem_pio2f_PIo2[];
static const f32 zero_krp = 0.0f, one_krp = 1.0f, two8 = 2.5600000000e+02f, twon8 = 3.9062500000e-03f;
// fdlibm/newlib __kernel_rem_pio2f (scalbnf is scalbnf, floorf is floorf).
s32 __kernel_rem_pio2f(f32 *x, f32 *y, s32 e0, s32 nx, s32 prec, const s32 *ipio2);  // 0x002fac40: definition moved into src/newlib/libm/kf_rem_pio2.c

// ---- 002f9e78
f32 __ieee754_sqrtf(f32 x);
f32 fabsf(f32 x);  // fabsf
f32 scalbnf(f32 x, s32 n);  // float_round_abs
extern const f32 k_powf_bp[];
extern const f32 k_powf_dp_h[];
extern const f32 k_powf_dp_l[];
typedef union { f32 value; u32 word; } FloatShapePw;
#define GET_FLOAT_WORD_PW(i, d) do { FloatShapePw gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD_PW(d, i) do { FloatShapePw sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
#define bp k_powf_bp
#define dp_h k_powf_dp_h
#define dp_l k_powf_dp_l
static const f32
zero_pw =  0.0,
one_pw  =  1.0,
two_pw  =  2.0,
two24_pw =  16777216.0,
huge_pw =  1.0e30,
tiny_pw =  1.0e-30,
L1_pw  =  6.0000002384e-01,
L2_pw  =  4.2857143283e-01,
L3_pw  =  3.3333334327e-01,
L4_pw  =  2.7272811532e-01,
L5_pw  =  2.3066075146e-01,
L6_pw  =  2.0697501302e-01,
P1_pw   =  1.6666667163e-01,
P2_pw   = -2.7777778450e-03,
P3_pw   =  6.6137559770e-05,
P4_pw   = -1.6533901999e-06,
P5_pw   =  4.1381369442e-08,
lg2_pw  =  6.9314718246e-01,
lg2_h_pw  =  6.93145752e-01,
lg2_l_pw  =  1.42860654e-06,
ovt_pw =  4.2995665694e-08,
cp_pw    =  9.6179670095e-01,
cp_h_pw  =  9.6179199219e-01,
cp_l_pw  =  4.7017383622e-06,
ivln2_pw    =  1.4426950216e+00,
ivln2_h_pw  =  1.4426879883e+00,
ivln2_l_pw  =  7.0526075433e-06;

// fdlibm/newlib __ieee754_powf, EE build (_FLT_NO_DENORMALS, _FLT_LARGEST_EXPONENT_IS_NORMAL).
f32 powf_2f9e78(f32 x, f32 y) asm("_Z14__ieee754_powfPv");
f32 powf_2f9e78(f32 x, f32 y);  // 0x002f9e78: definition moved into src/newlib/libm/ef_pow.c
#undef bp
#undef dp_h
#undef dp_l

// ---- 00107a90
extern u8 kn_projection_multi[];
extern u8 kn_camera_multi[];
void func_00106998(s32);
void kn__pushCameraNumber(s32);  // swap_global_word
void func_001069f8(s32);
void kn__Projection__set(void*, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void kn__Projection__setFOV(void*, s32, f32);
void func_00107330(void*, f32, f32, f32);
void func_00107340(void*, f32, f32, f32);
void func_00107350(void*, f32, f32, f32);
void func_00107360(void*, f32);
// 00107a90: moved to src/naka/libkn/camera.cpp

// ---- 00157c88
void dk__Obj2D__DoubleSuicideOn(Sub4*);
void dk_sprite_set_parent(Sub4*, s32);
void func_00156408(u8*);
s32 gauge_player_sheet_mode_is_zero(u8*);
s32 gauge_player_sheet_mode_is_4(u8*);
s32 state_code_is_2(u8*);  // state_code_is_2
s32 state_code_is_3(u8*);  // state_code_is_3
void func_00155d80(u8*);
void gauge_player_calc_drive_bar_fill(u8*, s32*, s32*);
void dk__GAUGE_PLAYER__createDriveTimeCircle(u8*, s32, s32);
s32 dk__GAUGE_PLAYER__getDriveCounter(u8*);
void func_00138c10_7c88(u8*, s32) asm("func_00138c10");
void func_00139598(u8*);
void dk__GAUGE_PLAYER__createDriveCircle(u8*, u8);
s32 func_00105300(void);
void func_002ba2e8(s32, s32);
void func_001395a8(u8*);
u32 func_00158290(u8*);
u32 func_0013a7e8(s32);
u32 func_0013d7e0(void);
s32 dk__Obj2D__checkDoubleCreate(u8*);
s32 func_00139d78_7c88(Sub4*) asm("dk_obj2d_is_registered");
void func_001386e0_7c88(Sub4*, s32, u32, u32, s32, u32) asm("dk__Sprite__create");
// 00157c88: moved to src/anon/unit_00157688.cpp

// ---- 001823d0
extern s32 D_0034ecd0;
extern s32 D_0034ecd4;
extern s32 D_0034ecec;
extern s32 D_0034ecf0;
extern s32 ys_message_wall_msg_id;
extern s64 D_0034ecc0;
extern s64 ys_area_hide_groups;
extern s32 D_0034ecdc;
extern s32 D_0034ecd8;
extern s32 ys_player_camera_type;
extern s32 D_0034ece0;
extern u32 ys_areadata_buffer;
extern f32 ys_areadata_cost_max;
extern s32 ys_areadata_cost;
extern s64 ys_areadata_flags_on;
extern s64 ys_areadata_flags_off;
extern s32 ys_areadata_light;
extern const char str_areadata_chunk_map[];
extern const char str_areadata_chunk_btl[];
extern const char str_areadata_chunk_evt[];
extern u8 ys_unit_group_table[];
extern u8 fieldobj_mark_history[];
void YS__UNIT__ClearPlayer(void);
u8* bar_find_named(u32, s32, u32, s32);  // find_entry16_by_half_word
void chunk_find(u32, u16);
void YS__HISTORY__next(void*, s32);
void bonus_level_set(s32);
#define FCC_3d0(s) ((s)[0] | ((s)[1] << 8) | ((s)[2] << 16) | ((s)[3] << 24))
// 001823d0: moved to src/yasui/libys/areadata.cpp
#undef FCC_3d0

// ---- 002f9bc0
typedef union { f32 value; u32 word; } FloatShapeLg;
#define GET_FLOAT_WORD_LG(i, d) do { FloatShapeLg gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD_LG(d, i) do { FloatShapeLg sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
static const f32
ln2_hi_lg =   6.9313812256e-01,
ln2_lo_lg =   9.0580006145e-06,
two25_lg =    3.355443200e+07,
Lg1_lg = 6.6666668653e-01,
Lg2_lg = 4.0000000596e-01,
Lg3_lg = 2.8571429849e-01,
Lg4_lg = 2.2222198546e-01,
Lg5_lg = 1.8183572590e-01,
Lg6_lg = 1.5313838422e-01,
Lg7_lg = 1.4798198640e-01;
static const f32 zero_lg = 0.0;

// fdlibm/newlib __ieee754_logf, EE build (_FLT_NO_DENORMALS, _FLT_LARGEST_EXPONENT_IS_NORMAL).
f32 logf_2f9bc0(f32 x) asm("_Z14__ieee754_logfjjjj");
f32 logf_2f9bc0(f32 x);  // 0x002f9bc0: definition moved into src/newlib/libm/ef_log.c

// ---- 001620a8
void kn__camera_task(void);
void func_001433e8(void);
void func_00144250(void);
void func_0014df48(void);
void func_0015de18(void);
void dk__Camera__packet_kick(void);
void dk__Camera__draw_queue_flush(void);
void func_001618a0(void);
void camera_set_number0_task(void);
void camera_set_number1_task(void);
void func_00161a40(void);
void func_00161c70(void);
void screen_effect_task(void);
void ryj__EFFECT__CalcTask(void);
void ryj__EFFECT__DrawTask(void);
void func_00106998(s32);
u8* func_00102c18(s32, s32, void (*)(void));
void dk__Camera__createMultiCameraTask(void);  // 0x001620a8: definition moved into src/anon/unit_001614e8.cpp

// ---- 002c3e58
typedef void (*VFn58)(void*);
#define VCALL5_e58(o) ((VFn58)(*(void***)(o))[5])(o)
void YI__IMAGE_CACHE__Clear(void);  // clear_64_entries_24
void func_002c3368_3e58(u8*) asm("dk__WM_LANDING__set_mode2");
void func_002c34d0_3e58(u8*) asm("dk__WM_LANDING__set_mode3");
s32 func_00139d78_3e58(u8*) asm("dk_obj2d_is_registered");
s32 func_00139538(u8*);
s32 func_0028acc8(u32);
void func_0028abe0(u32);
s32 func_002c5120(u8*);
void func_00139510(u8*);
void dk__WM_LANDING_INFO__start(u32);
s32 func_0023f0c0_3e58(u8*) asm("func_0023f0c0");
s32 func_002c3240(u8*, s32);
void dk__WM_LANDING__selectList(u8*);
void dk__WM_LANDING__select(u8*);
void dk__WM_LANDING__update(u8* p);  // 0x002c3e58: definition moved into src/anon/unit_002c3c90.cpp
#undef VCALL5_e58

// ---- 002f97c8
typedef union { f32 value; u32 word; } FloatShapeEx;
#define GET_FLOAT_WORD_EX(i, d) do { FloatShapeEx gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD_EX(d, i) do { FloatShapeEx sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
extern const f32 k_expf_halF[];
extern const f32 k_expf_ln2HI[];
extern const f32 k_expf_ln2LO[];
#define halF_ex k_expf_halF
#define ln2HI_ex k_expf_ln2HI
#define ln2LO_ex k_expf_ln2LO
static const f32
one_ex = 1.0,
huge_ex = 1.0e+30,
twom100_ex = 7.8886090522e-31,
invln2_ex = 1.4426950216e+00,
P1_ex = 1.6666667163e-01,
P2_ex = -2.7777778450e-03,
P3_ex = 6.6137559770e-05,
P4_ex = -1.6533901999e-06,
P5_ex = 4.1381369442e-08,
ln2HI0_ex = 6.9313812256e-01,
ln2LO0_ex = 9.0580006145e-06;

// fdlibm/newlib __ieee754_expf, EE build (_FLT_NO_DENORMALS, _FLT_LARGEST_EXPONENT_IS_NORMAL).
f32 expf_2f97c8(f32 x) asm("_Z14__ieee754_expfjjjj");
f32 expf_2f97c8(f32 x);  // 0x002f97c8: definition moved into src/newlib/libm/ef_exp.c
#undef halF_ex
#undef ln2HI_ex
#undef ln2LO_ex

// ---- 002fb558
typedef union { f32 value; u32 word; } FloatShapeTn;
#define GET_FLOAT_WORD_TN(i, d) do { FloatShapeTn gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD_TN(d, i) do { FloatShapeTn sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
f32 fabsf(f32 x);  // fabsf
static const f32
one_tn   =  1.0000000000e+00,
pio4_tn  =  7.8539812565e-01,
pio4lo_tn =  3.7748947079e-08,
T_tn[] = {
  3.3333334327e-01,
  1.3333334029e-01,
  5.3968254477e-02,
  2.1869488060e-02,
  8.8632395491e-03,
  3.5920790397e-03,
  1.4562094584e-03,
  5.8804126456e-04,
  2.4646313977e-04,
  7.8179444245e-05,
  7.1407252108e-05,
 -1.8558637748e-05,
  2.5907305826e-05,
};

// fdlibm/newlib __kernel_tanf (fabsf is fabsf).
f32 __kernel_tanf(f32 x, f32 y, s32 iy);  // 0x002fb558: definition moved into src/newlib/libm/kf_tan.c

// ---- 001219b8
void kn__ModelSKL__setTexture(u8*, u32, u32, u32, u32);
void kn__Vif1__openGsRegisterPacket(void);
void kn__Vif1__setGsRegisterPacket(s32, u64);
void kn__Vif1__closeGsRegisterPacket(s32);
u32 gs_alpha_for_blend_mode(s32, u32, u8);
u32 gs_test_for_blend_mode(s32, u32, u8);
u32 kn__VU1Draw__getContext(void);  // get_table_34ed8
void kn__VU1DrawContext__setPacketForce(u32, s32, u64, u64, u32, u32, s32, s32);
void vram_block_reserve_default(void);
void kn__ModelSKL__setTexfade(u8* p, u32 a1, u32 a2, u8* q, u32 a4, u8 flag, u32 a6, u32 a7);  // 0x001219b8: definition moved into src/anon/unit_00120520.cpp

// ---- 002f8420
typedef union { f32 value; u32 word; } FloatShapeAt;
#define GET_FLOAT_WORD_AT(i, d) do { FloatShapeAt gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
f32 fabsf(f32 x);  // fabsf
extern const f32 k_atanf_atanhi[];
extern const f32 k_atanf_atanlo[];
#define atanhi_at k_atanf_atanhi
#define atanlo_at k_atanf_atanlo
static const f32 atanhi3_at = 1.5707962513e+00, atanlo3_at = 7.5497894159e-08;
static const f32 aT_at[] = {
  3.3333334327e-01,
 -2.0000000298e-01,
  1.4285714924e-01,
 -1.1111110449e-01,
  9.0908870101e-02,
 -7.6918758452e-02,
  6.6610731184e-02,
 -5.8335702866e-02,
  4.9768779427e-02,
 -3.6531571299e-02,
  1.6285819933e-02,
};
static const f32 one_at = 1.0, huge_at = 1.0e30;

// fdlibm/newlib atanf (fabsf is fabsf), EE build.
f32 atanf(f32 x);  // 0x002f8420: definition moved into src/newlib/libm/sf_atan.c
#undef atanhi_at
#undef atanlo_at

// ---- 002c4e98
struct Init5_98 { u8* obj; u32 w[4]; };
struct La98 { u8 d[32]; };
struct Ent98 { u8 pad[24]; u32 a; u32 b; };
extern u8 D_01e2bd30[];
extern u8 D_01e2bd20[];
extern Ent98 D_00375630[];
s32 dk__WM_LANDING_LIST__createLandingList(u8*, u8, u8*);
void func_0023f800(La98*);
u32 func_001708f8_4e98(u32, s32) asm("func_001708f8");
void func_0023fa08(La98*, u32);
u32 func_0023f948(La98*, s32);
u32 func_0023f908(La98*, s32);
u32 func_002c3240_4e98(u8*, s32) asm("func_002c3240");
void Tz__Layout__create(u8*, s32, u32, u32, u32, s32);
void Tz__Layout__SetImageCache(u8*);
void Tz__Layout__setNextNum(u8*, u32);
u8* func_0023f1b0_4e98(u8*) asm("func_0023f1b0");
u32 func_0023c4b8_4e98(u8*, s32) asm("func_0023c4b8");
u32 func_00236ca8_4e98(u32, s32) asm("func_00236ca8");
s32 func_002c5120(u8*);
void func_002cb0e8_4e98(Init5_98*, u8*, f32) asm("func_002cb0e8");
void dk__WM_LANDING__createSelect(u8*);
void dk__WM_LANDING__createSelectDeparture(u8*);
u32 func_002c3268_4e98(u8*) asm("func_002c3268");
void func_0023f1e0_4e98(u8*, s32, u8*, u32, Ent98*, u32, s32, s32) asm("Tz__LayMsg__create");
void func_00139620(u8*);
void func_001395e8_4e98(u8*) asm("func_001395e8");
void func_001395f8(u8*);
void func_0023f6c0_4e98(u8*, u32) asm("laybase_set_field48");
u32 wm_story_msg_lookup_first(u32);
u32 wm_story_msg_lookup_second(u32);
void func_0023f618(u8*, u32);
void func_00139638_4e98(u8*) asm("func_00139638");
void func_001391c8_4e98(u8*, s32, s32) asm("func_001391c8");
void func_0023f848(La98*);
void dk__WM_LANDING__create(u8* p, u32 res, Init5_98* arg);  // 0x002c4e98: definition moved into src/anon/unit_002c4ca8.cpp

// ---- 0013c820
u32 dk__COMMAND_DRAW__open(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, f32);
void func_00139570_c820(u32) asm("func_00139570");
void dk__COMMAND_DRAW__openHidden(u32 a0, u32 a1);  // 0x0013c820: definition moved into src/anon/unit_0013a8b8.cpp

// ---- 00176818
void func_0017f540(u8*, u32, f32, f32);
void YS__OBJ___OVR_fall(u8*);
// 00176818: moved to src/yasui/libys/party.cpp

// ---- 0017c108
static inline __attribute__((always_inline)) void h_0017c108(u8* q, u32 f, u32 v) {
    if ((f & 4) || ((f & 0x10) && v)) func_0017f540(q, v, 8.0f, 0.0f);
}
// 0017c108: moved to src/anon/unit_0017bf40.cpp

// ---- 001d5cd0
s32 YS__SUMMON_LEVEL__GetMax();
s32 YS__FORM_LEVEL__find_entry(u32, u32);
struct G_001d5cd0 { u8 pad[4150]; u8 c; };
extern G_001d5cd0 saveram_battle;
s32 YS__FORM_LEVEL__GetSummonTable();  // 0x001d5cd0: definition moved into src/anon/unit_001d4f40.cpp

// ---- 001d79b8
struct E_001d79b8 { s32 key; f32 v; };
struct P_001d79b8 { u32 x; E_001d79b8 e[4]; };
void YS__STOP__update_flags(P_001d79b8*);
void YS__STOP__start(P_001d79b8* p, s32 key, f32 v);  // 0x001d79b8: definition moved into src/anon/unit_001d7458.cpp

// ---- 001ddd30
struct Nd_001ddd30 { u8 pad[20]; Nd_001ddd30* next; };
extern Nd_001ddd30* ryj_pax_list;
static inline Nd_001ddd30* Next_001ddd30(Nd_001ddd30* n) { if (!n) return ryj_pax_list; return n->next; }
static inline bool Has_001ddd30(Nd_001ddd30* x) {
    Nd_001ddd30* n = 0;
    while ((n = Next_001ddd30(n))) { if (n == x) return true; }
    return false;
}
void func_001dde40_dd30(Nd_001ddd30*) asm("ryj__PAX__ensure");
void ryj__PAX__dtor_base(Nd_001ddd30* a0);  // 0x001ddd30: definition moved into src/anon/unit_001ddcf0.cpp

// ---- 002e7518
struct Nd_002e7518 { Nd_002e7518* next; };
extern Nd_002e7518* ti_interval_voice_list;
void timer_decrement(Nd_002e7518*);
static inline Nd_002e7518* Next_002e7518(Nd_002e7518* n) { if (!n) return ti_interval_voice_list; return n->next; }
void wt_002e7518() asm("_Z29Ti__IntervalVoice__update_alljjjj");
void wt_002e7518();  // 0x002e7518: definition moved into src/anon/unit_002e5f70.cpp

// ---- 001b9bc8
extern u8* ys_obj_list;
s32 func_0019baa8(u8*);
static inline u8* Next_001b9bc8(u8* n) { if (!n) return ys_obj_list; return *(u8**)(n + 2228); }
u8* ct_001b9bc8(u8* p) asm("_Z13YS__OBJ__Eachjjjj");
u8* ct_001b9bc8(u8* p);  // 0x001b9bc8: definition moved into src/anon/unit_001b9880.cpp

// ---- 00304f50
struct Reent_00304f50 { s32 _errno; };
extern s32 D_00378ae4;
s32 glue_write(u32, u32, u32);
long _write_r(Reent_00304f50* ptr, u32 a, u32 b, u32 c);  // 0x00304f50: definition moved into src/newlib/libc/writer.c

} // extern "C"
// ---- 001b3208
namespace YS {
struct OEnt_001b3208 { s32 id; u32 y; };
struct OTab_001b3208 { u32 x; s32 n; OEnt_001b3208 e[1]; };
union OFl_001b3208 { u32 f; OTab_001b3208* t; };
struct OObj_001b3208 { u8 pad[128]; OFl_001b3208* p; u8 pad2[12]; };
struct OBJOCC { OTab_001b3208* tab; OObj_001b3208* objs; void disable(int); };
// 0x001b3208: definition moved into src/anon/unit_001b2780.cpp
}
extern "C" {

// ---- 001055b8
s32 longjmp_qregs(void* a0);  // 0x001055b8: definition moved into src/anon/unit_00105550.cpp

// ---- 00123c20
extern u8 kn_model_multi_vtable[];
void kn__modelDestroy(u8*);
void kn__Model__dtor_base(u32*);  // set_vtbl_347940
struct NoTail_00123c20 { ~NoTail_00123c20() {} };
void kn__ModelMulti__dtor(u32* p);  // 0x00123c20: definition moved into src/anon/unit_00123990.cpp

// ---- 001fb720
void pppKeLnsClm(u8*, u8*, u8*);
union UH_001fb720 { u16 h; f32 f; };
void pppKeLnsClmT(u8* a0, u8* a1, u8* a2);  // 0x001fb720: definition moved into src/anon/unit_001fb350.cpp

// ---- 00294f00
extern bool jm_world_sel_file_requested;
extern bool jm_world_sel_gra_created;
void Tz__JmWorldSel__FileAlloc();
void Tz__JmWorldSel__CreateGra(u32);
void Tz__JmWorldSel__UpdateLoad();  // 0x00294f00: definition moved into src/anon/unit_00292e60.cpp

// ---- 0029a368
extern bool jm_collection_file_requested;
extern bool jm_collection_gra_created;
void func_0029a2a0();
void Tz__JmCollection__CreateGra(u32);
void Tz__JmCollection__UpdateLoad();  // 0x0029a368: definition moved into src/anon/unit_00299920.cpp

// ---- 00123c98
void func_00106420_3c98(u32*) asm("func_00106420");
void kn__ModelMulti__dtor_delete(u32* p);  // 0x00123c98: definition moved into src/anon/unit_00123990.cpp

// ---- 00143520
struct S_00143520 { u8 pad[48]; Vec4 pos; u8 pad2[32]; s16 h96, h98, h100; u8 pad3[6]; f32 f108; u8 pad4[8]; u32 w120; u8 pad5[20]; };
void obj_reset_state_vectors(S_00143520*);
void dk__Octree__getOnPolygonInfo(S_00143520*, u32);
void dk__Octree__getOnPolygonInfo_2(Vec4* v, u32 a1);  // 0x00143520: definition moved into src/anon/unit_00142c90.cpp

// ---- 00197318
void func_00170320(u32);
void func_00196e88_7318(u32*, u32, u32, f32) asm("YS__EVENT__set_phase");
union UH_00197318 { u16 h; u32 i; };
void YS__EVENT__phase_clear_cache(u32* p);  // 0x00197318: definition moved into src/anon/unit_00195d00.cpp

// ---- 001b5ef0
extern u32 ys_task_manager;
union UDf_001b5ef0 { u8* p; void (*f)(); u32 i; };
extern UDf_001b5ef0 ys_changein_thread;
extern u8 ys_mutex_1[];
void YS__CHANGEIN__Thread();
void func_001b5fe0();
u8* TASK_MANAGER__create_thread(u32, u32, u32, void (*)(), u32);
void func_001c8d80(u8*, u32);
void YS__CHANGEIN__Start(u8* p);  // 0x001b5ef0: definition moved into src/anon/unit_001b2780.cpp

// ---- 001c3670
struct E_001c3670 { u16 id; u8 pad[6]; };
struct T_001c3670 { u32 x; s32 n; E_001c3670 e[1]; };
extern T_001c3670* progress_epsd;
extern u32 D_0032fca8[];
void landing_flag_set_both(u32 id);  // 0x001c3670: definition moved into src/anon/unit_001c2b58.cpp

// ---- 001b14d8
struct T2_001b14d8 { u32 a, b; };
extern T2_001b14d8 ys_light_list;
struct Sub_001b14d8 { u8 pad[640]; s32 arr[16]; };
extern Sub_001b14d8 ys_light_pool;
extern s32 ys_light_pool_free_count;
extern u8 ys_light_lights_off;
void YS__LIGHT__Exec();
void func_001b18e8();
u8* func_00102c18_14d8(u32, u32, void (*)()) asm("func_00102c18");
// 001b14d8: moved to src/anon/unit_001b14d8.cpp

// ---- 001de590
extern u8* D_00352b58;
s32 func_001dc9e0(u8*);
void f1de590_update(u8*) asm("ryj__PAX__MANAGER__exec");
void ryj__PAX__MANAGER__update_all(u8* p);  // 0x001de590: definition moved into src/anon/unit_001ddcf0.cpp

// ---- 0022e368
union UA_0022e368 { s32 i; s16 s; u16 h; };
struct E_0022e368 { UA_0022e368 a; UA_0022e368 b; UA_0022e368 c; UA_0022e368 d; u8 pad2[30]; u16 e; u8 pad3[4]; };
union UG_0022e368 { E_0022e368* p; s32 i; u16 h; };
extern UG_0022e368 D_0035dcf4_e368 asm("sa_event_effect_wk");
void sa__EVENT__set_effect_wk(UA_0022e368* a0);  // 0x0022e368: definition moved into src/anon/unit_0022d358.cpp

// ---- 002aaa38
struct B_002aaa38 { u8 pad[132]; u32 bits[1]; };
extern B_002aaa38* jm_new_info_flags;
static inline bool Bit_002aaa38(u32* b, u32 i) { b += i >> 5; return (*b & (1 << (i & 31))) != 0; }
bool f_002aaa38(s32 n) asm("Tz__JmNewInfo__isBattleNew");
bool f_002aaa38(s32 n);  // 0x002aaa38: definition moved into src/anon/unit_002a99c8.cpp

// ---- 002e0698
extern u8* ti_mini_game_current;
struct VT_002e0698 { u8 pad[48]; u32 (*f)(void*); };
void motion_start_or_capture(u8*, u32, f32);
s32 func_00197920();
void func_001d86a0(s32, u32);
void Ti__MGJump__reset_combo_count(u8*);
void Ti__ACTION_PO_JUMP_PLAYER__on_land(VT_002e0698** o, u8* p);  // 0x002e0698: definition moved into src/anon/unit_002de3c8.cpp

// ---- 002eb6f8
u8* skateboard_get_field_23c(u8*);
void YS__MOTION__start_2(u8*, s32, f32, f32);
// 002eb6f8: moved to src/anon/unit_002eaf38.cpp

// ---- 0011f4b8
union UC_0011f4b8 { u16 h; u32 i; };
void kn__Model__ctor(u8*);  // obj_ctor_347940
extern u8 kn_model_bg_vtable[];
void kn__ModelBG__ctor(u8* p);  // 0x0011f4b8: definition moved into src/anon/unit_0011c128.cpp

// ---- 00142bf8
void dk__POLYGONSE__createSe(u32, s32);
void dk__OctCollFile__createPolygonSe(u8* p);  // 0x00142bf8: definition moved into src/anon/unit_00141458.cpp

// ---- 00180378
void YS__MOTION__clear_queue(u8*);  // obj_walk_children
u32 YS__MOTION__id_to_num(u8*, u32);
u32 YS__MOTION__start_id(u8*, u32);
void YS__MOTION___Capture(u32, u32, u32, u8*, u32, f32);
void YS__MOTION__capture(u8* p, u8* a1, u32 a2, f32 x);  // 0x00180378: definition moved into src/anon/unit_00180408.cpp

// ---- 001b1a30
struct C4_001b1a30 { u8 r, g, b, a; };
f32* func_0015cc70();
// 001b1a30: moved to src/anon/unit_001b14d8.cpp

// ---- 001c0150
struct L_001c0150 { u8* head; u8* tail; };
extern L_001c0150 ys_attack_check_list;
void YS__ATTACK_CHECK__ATTACK_CHECK(u8* p, u32 a1);  // 0x001c0150: definition moved into src/anon/unit_001bff88.cpp

// ---- 00265b88
u8* func_00257770_5b88() asm("func_00257770");
s32 func_00139d78_5b88(u8*) asm("dk_obj2d_is_registered");
extern u32 camp_menu_list_sel, camp_menu_sub_sel;
s32 func_0028acc8(u32);
struct NoTail_00265b88 { ~NoTail_00265b88() {} };
void cmstat_is_exist_list_all();  // 0x00265b88: definition moved into src/anon/unit_00265580.cpp

// ---- 00225550
s32 func_00224e90();
u32 func_001050c8();
u32* func_001063c0_5550(u32, u32) asm("func_001063c0");
u32 func_00170b30_5550(u32) asm("YS__CACHE_BUFF__FixAlloc");
void func_00225e70(u32*, u32, u32);
union UP_00225550 { u32* p; u32 i; };
extern u32 D_0035db18_5550 asm("sa_event_heap_size"); extern UP_00225550 sa_event_bgm_heap; extern u32 D_0035dae8;
void sa__EVENT__initBgmMemory();  // 0x00225550: definition moved into src/anon/unit_00224780.cpp

// ---- 0028e2a8
HeapE* func_0013a1d8();
void func_00239700_e2a8(void*) asm("func_00239700");
struct T380_0028e2a8 { T380_0028e2a8() { func_00239700_e2a8(this); } ~T380_0028e2a8() {} u8 pad[380]; };
void Tz__MultiSeq__create(u8* p, s32 n);  // 0028e2a8: moved to src/anon/unit_0028c878.cpp

// ---- 002ef7f0
s32 func_002ef7b8();
void func_002ef7a0_f7f0(u32, u32) asm("func_002ef7a0");
extern s8 D_003638c8;
// 002ef7f0: moved to src/anon/unit_002ef6b0.cpp

// ---- 00176f00
s32 YS__SHEET__is_mpdrive(u32);
s32 func_001b58a8();
u8* func_00177860(u8*);
void sheet_add_mpdrive_time(u32, f32);
extern f32 dk_vsync_func_frame_time;
// 00176f00: moved to src/yasui/libys/party.cpp

// ---- 0018cd28
union UP_0018cd28 { u8* p; f32 f; };
extern UP_0018cd28 D_00352130_cd28 asm("ys_pref_player");
s32 func_0018ca48(u8);
// 0018cd28: moved to src/yasui/libys/damage.cpp

// ---- 001ab750
void qwbuf_alloc(u8*, u32);
u32 font_make_tex0(u8*, u32);
void gif_packet_add_ad_regs(u8*, u32, u32, u32, u32, u32, u32, u32, s32, u64, s32, u64, s32, u64, u64);
void func_001b80d8_b750(u8*) asm("gif_packet_close");
void font_packet_setup(u8* p, u8* q);  // 0x001ab750: definition moved into src/anon/unit_001ab598.cpp

// ---- 001d5470
u8* func_00168b38_5470(u32, s32, u32) asm("bar_find_nth");
void YS__IMAGE_DATA__set_by_bar(u32*, u32, s32);
union UA_001d5470 { u32 i; u16 h; u8 b; };
void YS__MISSION_CAMERA__set(u32* s, u32 a1, u8* a2);  // 0x001d5470: definition moved into src/anon/unit_001d4f40.cpp

// ---- 002c0370
union UA_002c0370 { u32 i; f32 f; u8* p; };
void func_0031cc28(u8*);
void worldmap__Camera__initialize(u8*);
extern u8 worldmap_camera_vtable[];
extern u8 worldmap_lock_on_camera_vtable[];
extern UA_002c0370 D_00361a70;
void worldmap__LockOnCamera__ctor(u8* p, u32 a1, UA_002c0370* a2);  // 0x002c0370: definition moved into src/anon/unit_002bebd0.cpp

// ---- 002fb850
f32 copysignf(f32, f32);
union FW_002fb850 { f32 f; s32 i; };
static const f32 huge_002fb850 = 1.0e+30, tiny_002fb850 = 1.0e-30;
f32 scalbnf(f32 x, s32 n);  // 0x002fb850: definition moved into src/newlib/libm/sf_scalbn.c

// ---- 001091c8
struct AlVt_001091c8 { void* (*alloc)(void*, u32, void*); };
struct Al_001091c8 { AlVt_001091c8* vt; };
union UG_001091c8 { s32 i; void* p; };
extern UG_001091c8 kn_vu1draw_shadow_queue_count;
extern UG_001091c8 kn_vu1draw_packet_buffer;
extern UG_001091c8 kn_vu1draw_draw_queue_slots;
extern UG_001091c8 kn_vu1draw_shadow_queue;
void kn__Vif1__setPacketBuffer(void*, u32);
void draw_buffers_reset();
void draw_buffers_alloc(Al_001091c8* o, s32 n, u32 sz);  // 001091c8: moved to src/anon/unit_001085a8.cpp

// ---- 00252760
void func_00287b18(u32, u32);
union UG_00252760 { u32 i; u16 h; u8* p; };
extern UG_00252760 D_0035ee9c_2760 asm("alca_lay_list");
extern UG_00252760 D_0035eea0_2760 asm("alca_lay_list_count");
extern UG_00252760 D_0035eea4_2760 asm("alca_layout");
extern UG_00252760 D_0035eea8_2760 asm("D_0035eea8");
extern u8* D_00347f80_2760 asm("dk_obj2d_heap");
struct VT_00252760 { void* (*f)(void*, u32, u32); };
extern u8 dk_sprite_vtable[];
extern u8 dk_sprite_message_vtable[];
void func_00239700(u8*);
u8* func_00103eb0();
void func_00252890();
void func_00102818_2760(u32, u32, u32, void (*)(), u32) asm("TASK_MANAGER__create_thread");
void Tz__ALCA__Init();  // 0x00252760: definition moved into src/anon/unit_00250fb8.cpp

// ---- 0028f6f0
union UG_0028f6f0 { u8* p; u32 i; };
extern UG_0028f6f0 sel_hist_entries;
s32 func_00139d78_f6f0(u8*) asm("dk_obj2d_is_registered");
s16* record884_type_index(s32);  // record884_type_index
void func_00138c10_f6f0(u8*, s32) asm("func_00138c10");
void func_0028d5d0(u8*);
void Tz__SelHist__FadeOut(s32 i);  // 0028f6f0: moved to src/anon/unit_0028f1e0.cpp

// ---- 00304fb0
void* _malloc_r(void*, u32);
void* func_002fde18_4fb0(void*, s32, u32) asm("memset");
void* calloc_r_00304fb0(void* ptr, u32 n, u32 elem) asm("_calloc_r");
void* calloc_r_00304fb0(void* ptr, u32 n, u32 elem);  // 0x00304fb0: definition moved into src/newlib/libc/callocr.c

// ---- 001cedc0
void func_001780d8(u8*);
u8* func_0016b740_edc0(u32) asm("YS__OBJ__SearchByEntry");
void YS__OBJ__attach(u8*, u8*, u32, u32);
void func_0017fd30(u8*, u8*);
void func_0017f488_edc0(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32);
void func_0016bd60_edc0(u8*, u32) asm("func_0016bd60");
void func_00198860(u8*, u32);
void YS__OBJ__VTABLE_TRPLAYER__initialize(u8* p);  // 0x001cedc0: definition moved into src/anon/unit_001ce6e8.cpp
// ---- 002f8960 (newlib sinf)
f32 float_to_int(f32, f32, s32);  // float_to_int
f32 __kernel_cosf(f32, f32);  // float_to_int_b
s32 __ieee754_rem_pio2f(f32, f32*);
union FWs_2f8960 { f32 f; s32 i; };
f32 sinf(f32 x);  // 0x002f8960: definition moved into src/newlib/libm/sf_sin.c

// ---- 001b4c48
u8* func_00168b88_4c48(u32, u32, s32, u32) asm("bar_find_named");
static inline s32 rd4_1b4c48(s8* b) { return b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24); }
void YS__LIMIT__set_image(u8* p, u32* out, s8* b);  // 0x001b4c48: definition moved into src/anon/unit_001b2780.cpp
// ---- 00197828
struct G197 { u8 pad[60]; u8* o; u8 pad2[80]; f32 f144; };
union U197 { G197* g; u8** p; };
extern U197 ys_event_current;
void dk__Vsync__initGameSpeed();
s32 func_00242ea8();
s32 func_00224e90();
void func_00138480(u32);
void YS__SELECTOR__SetPauseMode(u32);  // copy_record_block_to_table
void func_002bc798();
void func_00196e88_7828(G197*, u32, u32, f32) asm("YS__EVENT__set_phase");
struct F197 { u16 pad; u16 b0:1; u16 b1:1; u16 b2:1; u16 b3:1; u16 b4:1; u16 b5:1; };
static inline u8 b0_197828() { return ((F197*)(*(G197* volatile*)&ys_event_current.g)->o)->b0; }
static inline u8 b5_197828() { return ((F197*)(*(G197* volatile*)&ys_event_current.g)->o)->b5; }
void YS__EVENT__StartMainEvent(f32 f);  // 0x00197828: definition moved into src/anon/unit_00195d00.cpp
// ---- 001cf8d0
void func_001d86a0(s32, u32);
void func_001d8820(s32);
void func_0017f488_f8d0(u8*, u32, f32, f32) asm("YS__MOTION__start_2");
void func_0017f5e0(u8*, u32, u32, f32, f32);
void YS__NMPLAYER___OVR_exec_command_player(u8* p, u8* a1);  // 0x001cf8d0: definition moved into src/anon/unit_001cf0b0.cpp
// ---- 0028fe38
void munnydraw_is_exist(u8*, u32, u32, u32);
void func_001386e0_fe38(u32, u32, u32, u32, s32, u32) asm("dk__Sprite__create");
void func_00259020(u32, u32, u32, u32, u32, u16*, u32, u32);
void func_0028ff00(u8*);
union UH28f { u16 h; s32 i; };
void func_0028fe38_fe38(u8* p, u32 a1, u32 a2, u32 a3) asm("Tz__MunnyDraw__Create");
// 0028fe38: moved to src/anon/unit_0028f1e0.cpp
// ---- 0024e5b0
extern u32 ttpt_top_sel;
extern s8 ttpt_new_mark_bits;
extern u8* ttpt_new_marks;
extern s32 D_0035edf4;
s32 func_002891e8(u32);
s32 func_00139d78_e5b0(u8*) asm("dk_obj2d_is_registered");
void func_00138c10_e5b0(u8*, u32) asm("func_00138c10");
void Tz__SubMenu__SetNew(u32, s32);
void ttpt_mark_current_seen();  // 0x0024e5b0: definition moved into src/anon/unit_0024cda8.cpp
// ---- 00295158
u8* func_00294000(u32);
s32 func_002941a8(u8*);
s32 func_00276c18();
s32 Tz__JmWorldSel__GetCur2Idx(s32 k);  // 0x00295158: definition moved into src/anon/unit_00292e60.cpp
// ---- 0029fbf0
s32 func_002943e8(u8*);
extern u8* jm_ansem_work;
void Tz__JmAnsem__GetHaveReport();  // 0x0029fbf0: definition moved into src/anon/unit_0029f938.cpp
// ---- 002a5d30
s32 func_002944d0(u8*);
extern u8* jm_battle_work;
void Tz__JmBattle__GetEnableLimit();  // 0x002a5d30: definition moved into src/anon/unit_002a5a90.cpp
// ---- 00294288
union UH_294288 { u16 h; u32 i; };
s32 func_00294268(u8*);
void jminfo_get_story_msg_ids(s32 id, u32* a, u32* b);  // 0x00294288: definition moved into src/anon/unit_00292e60.cpp

// --------------------
union unaligned {
    void* ptr;
    u16 u2;
    u32 u4;
    u64 u8;
    s16 s2;
    s32 s4;
    s64 s8;
} __attribute__((__packed__));
const u8* fde_read_uleb128(const u8* p, u64* val);
const u8* fde_read_sleb128(const u8* p, s64* val);
void abort(void) __attribute__((noreturn));

const u8* fde_read_encoded_value_with_base(u8 encoding, u32 base, const u8* p, u32* val);  // 0x001004c0: definition moved into src/libgcc/unwind-dw2-fde.c

// --------------------
u32 func_001069e8(void);
void dk__ObjCamera__savePrevious(u8*);
void dk__ObjCamera__updateObjective(u8*);
void dk__ObjCamera__initAngle(u8*);
void func_00140f30(u8*);
void dk__ObjCamera__copyFromEventCamera(u8*);
void dk__ObjCamera__setCamera(u8*, u8);
void dk__ObjCamera__updateSubjective(u8*);
void func_0015a5a8(u8*);
void func_00159070_x8002(u8*) asm("dk__ReactionCamera__update");
void func_00159b00(u8*);
void dk__LightCycleCamera__update(u8*);
void dk__DangleCamera__update(u8*);
void dk__ScopeCamera__update(u8*);
void dk__CannonCamera__update(u8*);
void dk__FPSCamera__update(u8*);
void dk__BookCamera__update(u8*);

void dk__ObjCamera__update(u8* p, u8 flag) asm("_Z21dk__ObjCamera__updatejjjj");
void dk__ObjCamera__update(u8* p, u8 flag);  // 0x00140b68: definition moved into src/anon/unit_0013fca8.cpp

// --------------------
extern f32 dk_vsync_frame_time;  // 1.0f
struct W14aaa8 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    u8 pad[15];
    u8 alpha;
    u8 pad2[228];
    s32 count;
    s32 state;
    f32 t;
    f32 scale;
};
void dk__Fade__update(W14aaa8* p) asm("_Z16dk__Fade__updatejjjj");
// 0x0014aaa8: definition moved into src/harata/libdk/fade.cpp

// --------------------
s32 func_00155d80_r(u8*) asm("func_00155d80");
extern s32 dk_gauge_drive_counter_form2[];
extern s32 dk_gauge_drive_counter_form3[];
extern s32 dk_gauge_drive_counter_default[];
// 00155e30: moved to src/anon/unit_00153ea0.cpp
s32 dk__GAUGE_PLAYER__getDriveCounter(u8* p);

// --------------------
struct Rel168Ent { u16 type; u16 flags; u32 pad; u32 ofs; u32 size; };
struct Rel168Hdr { u32 pad; s32 count; u32 base; u32 pad2; Rel168Ent e[1]; };
void kn__modelSetup(u32);
void color_tree_relocate(u32);
void dk_monochrome_apply(u32);
void ryj__EFFECT_DATA__Setup(u32);
void kn_motion_construct_by_type(u32);
void ryj__PAX__Setup(u32);
void bar_relocate(Rel168Hdr* h);  // 0x00168be8: definition moved into src/anon/unit_00168aa0.cpp

// --------------------
struct Rel168eEnt { u16 type; u16 flags; u32 pad; u32 ofs; u32 size; };
struct Rel168eHdr { u32 pad; s32 count; u32 base; u32 pad2; Rel168eEnt e[1]; };
void func_0011f3b8_x8152(u32) asm("kn__modelDestroy");
void func_00131f40(u32);
void call_vtable_slot0(u32);
void SOUND__destroyVsbVoiceBank(u32);
void bar_release(Rel168eHdr* h);  // 0x00168e30: definition moved into src/anon/unit_00168aa0.cpp

// --------------------
struct T16c168 { u8 pad[14]; s16 a; s16 b; s16 c; s16 d; s16 e; };
s32 func_001849b8(u8*);
T16c168* get_global_1c9408c();
s32 func_0016a070_x8187(u8*) asm("func_0016a070");
void* func_0016c028_x8188(u8*) asm("YS__OBJ__get_pos");
void sound_create_se_at_pos(s32, void*);
void YS__OBJ__footstep(u8* obj, s32 n);  // 0x0016c168: definition moved into src/anon/unit_00169f98.cpp

// --------------------
struct T182280 { u8 pad[72]; s32 a; s32 b; s32 c; u32 flags; };
T182280* signal_hook_get_or_add(s32, s32);
void event_slot_set_flag(T182280*, u32, s32);
void func_0019ef90_x8227(void*, u8*) asm("script_place_desc_fill");
void event_slot_set_se(T182280*, s32);
void event_slot_set_bgm(T182280*, s32);
void event_slot_set_resources(T182280*, s32, u8*);
// 00182280: moved to src/yasui/libys/areadata.cpp

// --------------------
s32 vsprintf(char*, const char*, va_list);
// 00192cc0: moved to src/yasui/libys/message.cpp

// --------------------
extern f32 dk_vsync_func_frame_time;
struct T197028 { u8 pad[48]; s32 state; s32 wait; f32 fwait; };
s32 func_002ee530(T197028*);
void YS__EVENT__phase_fadeout(T197028*);
void func_00197280(T197028*);
void func_00197318_x8314(T197028*) asm("YS__EVENT__phase_clear_cache");
void YS__EVENT__phase_wait_fadeout(T197028*);
void YS__EVENT__phase_start_fadein(T197028*);
void func_00197430_x8317(T197028*) asm("YS__EVENT__phase_fadein");
void YS__EVENT__phase_after_fadein(T197028*);
void YS__EVENT__phase_end(T197028*);
s32 YS__EVENT__exec(T197028* p);  // 0x00197028: definition moved into src/anon/unit_00195d00.cpp

// --------------------
extern s32 D_00350438;
void event_watch_cancel(s32, s32);
void SHOP__StartMenu(s32);
void func_002430b0(s32);
s32 YS__OBJ__SearchBySerial(s32);
void unitscript_signal_callback(s32, s32);
void ys_obj_all_call_slot13(s32, s32);
s32 signal_hook_call(s32, s32);
// 001991a8: moved to src/anon/unit_001991a8.cpp

// --------------------
struct S19ef90 { u8 a; u8 b; u8 c; u8 pad; s16 x; s16 y; s16 z; };
struct T19ef90 { s32 type; S19ef90 s; s32 w; };
union U19ef90 { s16 h; u16 uh; s32 i; };
S19ef90 area_jump_target_build(s32, s32);
void script_place_desc_fill(T19ef90* d, u8* s);  // 0x0019ef90: definition moved into src/anon/unit_0019ee80.cpp

// --------------------
extern u64 D_0032f050;
extern u8 save_data[];
extern u32 ys_status_flags;
void func_001c9770();
void sheet_apply_max_drive();
s32 func_001a1658_x8414(s32, s32) asm("YS__SHEET__AllocPart");
void sheet_max_mp_and_add_hp(s32, s32);
void func_001a17c8_x8416(s32) asm("YS__SHEET__Free");
void YS__RECOV__Exec(s32 n);  // 0x001ada38: definition moved into src/anon/unit_001ada38.cpp

// --------------------
struct C1b8520 { u16 type; u16 pad; union { f32 f; s32 i; } v; };
struct X1b8520 { u8 pad[12]; s32 (*fn)(C1b8520*, X1b8520*); s32 id; };
void func_00102470_x8453(f32, s32) asm("TASK__sleep_2");
s32 YS__SIGNAL__Call(s32, s32);
s32 func_0014aba8_x8455() asm("func_0014aba8");
void func_0014aa58_x8456(s32, s32, s32) asm("func_0014aa58");
void func_0014aa80_x8457(s32, s32, s32) asm("dk__Fade__fadeIn");
// 001b8520: moved to src/anon/unit_001b82d8.cpp

// --------------------
struct C1bb2c8 { u16 type; u16 pad; union { f32 f; s32 i; } a; s32 b; s32 c; u16 n; };
extern u8* ys_player;
void func_001d5470_x8493(u8*, s32, C1bb2c8*) asm("YS__MISSION_CAMERA__set");
void YS__MISSION__start_timer(u8*, C1bb2c8*);
void mission_init_count_part(u8*, C1bb2c8*);
void func_001d8b68(u8*, C1bb2c8*);
void YS__MISSION__start_combo(u8*, C1bb2c8*);
void YS__MISSION__start_watch(u8*, C1bb2c8*);
void func_001d5370_x8499(u8*, s32, s32) asm("YS__IMAGE_DATA__set_by_bar");
void YS__MISSION_SCORE__open(u8*, s32, s32, s32);
void func_0019ba60_x8501(u8*) asm("YS__OBJ__is_exist");
void YS__SHEET__add_drive(u8*, s32);
// 001bb2c8: moved to src/yasui/libys/mission.cpp

// --------------------
struct V1cd078 { f32 x, y, z, w; };
extern s32 ys_prize_tt_effect;
s32 func_0018ca48_x8557(s32) asm("func_0018ca48");
s32 func_001d87b8(s32);
void func_001d86a0_x8559(s32, s32) asm("func_001d86a0");
void YS__OBJ__get_center_pos(V1cd078*, u8*);
void YS__PRIZE_TT__Scatter(V1cd078*, s32, s32);
// 001cd078: moved to src/anon/unit_001cd078.cpp

// --------------------
extern f32 dk_vsync_func_frame_time;
s32 YS__OBJ__is_exist(u8*);
void ryj__LAST_XEMNUS_LASER__start(u8*);
void ryj_xlaser_state1_activate_lasers(u8*);
void ryj_xlaser_state2_wait(u8*);
void ryj_xlaser_state3_wait_attack(u8*);
void ryj__LAST_XEMNUS_LASER__exec_attack(u8*);
void ryj_xlaser_state5_attack_all(u8*);
void ryj_xlaser_state6_wait(u8*);
void ryj__LAST_XEMNUS_LASER__stop_se(u8*);
void ryj__LAST_XEMNUS_LASER__exec_lasers(u8*);
void ryj__LAST_XEMNUS_LASER__sort_pos_list_10(u8*);
void ryj__LAST_XEMNUS_LASER__sort_pos_list_200(u8*);
void ryj__LAST_XEMNUS_LASER__exec_state(u8* p);  // 0x001e2298: definition moved into src/anon/unit_001e0cb8.cpp

// --------------------
extern u8 ppp_view_matrix[];
extern u8* ppp_cur_pobj;
void func_002f4000_x8625(void*, u8*, u8*) asm("sceVu0UnitMatrix");
void func_002f3d08_x8626(void*, u8*, u8*) asm("sceVu0MulMatrix");
void megabirth_model_reset_matrix(void* a, u8* b, u8* c);  // 0x00208978: definition moved into src/anon/unit_002086e0.cpp

// --------------------
struct C22cc38 { u8 pad[4]; s16 id; s16 v; u16 type; };
s32 func_002282f0_x8643(s32) asm("sa__EVENT__checkStart");
s32 func_0014ac08();
s32 func_0014abd8_x8645() asm("func_0014abd8");
s32 func_0014aba8_x8646() asm("func_0014aba8");
void func_0014aa58_x8647(s32, s32, s32) asm("func_0014aa58");
void func_0014aa80_x8648(s32, s32, s32) asm("dk__Fade__fadeIn");
void sa__EVENT__set_bin_seq_fade(C22cc38* c);  // 0022cc38: moved to src/sasa/event_layout.cpp (linked unit)

// --------------------
extern u8 D_0035ed0c;
s32 func_00287cd0();
s32 func_00289380_x8667(s32) asm("select_update_input");
s32 func_00289310_x8668(s32) asm("func_00289310");
s32 func_0028ae28_x8669(s32, s32) asm("func_0028ae28");
void Tz__HEFT__LoopAll();
void func_00287c90(s32);
void Tz__HEFT__CreateNewMark();
void func_00287df0_x8673(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void heft_push_cursor();
void func_002535b0(s32);
void func_00288658(s32, s32);
void Tz__HEFT__LeaveAll();
void Tz__MenuBasic__StartFade(void (*)());
void func_00287da0();
void Tz__HEFT__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__HEFT__CtrlTop();  // 0x00244148: definition moved into src/anon/unit_00242478.cpp

// --------------------
extern u32 mumi_top_sel;
extern u8 D_0035ed68;
s32 func_00287cd0();
s32 func_00289380_x8715(s32) asm("select_update_input");
s32 func_00289310_x8716(s32) asm("func_00289310");
s32 func_0028ae28_x8717(s32, s32) asm("func_0028ae28");
void Tz__MUMI__LoopAll();
void func_00287c90(s32);
void Tz__MUMI__CreateNewMark();
void Tz__MUMI__SelCheck();
s32 func_00287df0_b(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
void func_00287da0();
s32 Tz__MenuSound__is_current_se(s32);
void Tz__MUMI__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__MUMI__CtrlTop();  // 0x002489d8: definition moved into src/anon/unit_00247ff0.cpp

// --------------------
extern u8 D_0035edc4;
s32 func_00287cd0();
s32 func_00289380_x8759(s32) asm("select_update_input");
s32 func_00289310_x8760(s32) asm("func_00289310");
s32 func_0028ae28_x8761(s32, s32) asm("func_0028ae28");
void func_002426a0(s32);
void Tz__HBTE__LoopAll();
void Tz__HBTE__SetupSel();
void func_00287c90(s32);
void Tz__HBTE__CreateNewMark();
void func_00287df0_x8767(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void heft_push_cursor();
void func_002535b0(s32);
void func_00288658(s32, s32);
void Tz__HEFT__LeaveAll();
void Tz__MenuBasic__StartFade(void (*)());
void func_00287da0();
void Tz__HEFT__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__HBTE__CtrlTop();  // 0x0024be68: definition moved into src/anon/unit_0024ba58.cpp

// --------------------
extern u8 D_0035edf0;
s32 func_00287cd0();
s32 func_00289380_x8809(s32) asm("select_update_input");
s32 func_00289310_x8810(s32) asm("func_00289310");
s32 func_0028ae28_x8811(s32, s32) asm("func_0028ae28");
void Tz__TTPT__LoopAll();
void func_00287c90(s32);
void Tz__TTPT__CreateNewMark();
void func_00287df0_x8815(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void ttpt_push_cursor_pos();
void func_002535b0(s32);
void func_00288658(s32, s32);
void func_0024d5a8();
void Tz__MenuBasic__StartFade(void (*)());
void func_00287da0();
void Tz__TTPT__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__TTPT__CtrlTop();  // 0x0024d7a0: definition moved into src/anon/unit_0024cda8.cpp

// --------------------
extern u8 D_0035ee50;
s32 func_00287cd0();
s32 func_00289380_x8859(s32) asm("select_update_input");
s32 func_00289310_x8860(s32) asm("func_00289310");
s32 func_0028ae28_x8861(s32, s32) asm("func_0028ae28");
void func_002426a0(s32);
void Tz__LMMU__LoopAll();
void Tz__LMMU__SetupSel();
void func_00287c90(s32);
void Tz__LMMU__CreateNewMark();
void func_00287df0_x8867(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void heft_push_cursor();
void func_002535b0(s32);
void func_00288658(s32, s32);
void Tz__HEFT__LeaveAll();
void Tz__MenuBasic__StartFade(void (*)());
void func_00287da0();
void Tz__HEFT__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__LMMU__CtrlTop();  // 0x0024ffe0: definition moved into src/anon/unit_0024fbd0.cpp

// --------------------
struct T266c90 { u8 pad[28]; u16 flags; s8 b30; u8 b31; };
union U266c90 { T266c90* p; u32 i; u16 h; u8 b; };
extern U266c90 cm_stat_work;
extern s32 D_0035f010_x8910 asm("cm_top_party_info");
s32 func_00281100_x8911(s32) asm("func_00281100");
s32 party_member_has_item_stock(s32);
s8 cmstat_ansem_report_mask();
void Tz__CmStat__GetTopSelector();  // 0x00266c90: definition moved into src/anon/unit_00265580.cpp

// --------------------
extern s32 D_0035f010_x8940 asm("cm_top_party_info");
u16* func_0026b850(s32);
s32 func_002670a0_x8942(s32) asm("cmstat_mask_nth_set_bit");
s32 Tz__PartyInfo__GetNameId(s32, s32);
s32 Tz__CmStat__GetSelMsg(s32 a);  // 0x00267408: definition moved into src/anon/unit_00265580.cpp

// --------------------
s32 func_00289380_x8962(s32) asm("select_update_input");
s32 func_00287cd0();
void func_00287bc0_x8964() asm("func_00287bc0");
s32 func_002576d0();
void func_002575a8();
void func_00287c30();
void func_00287cc0(s32);
s32 func_00289310_x8969(s32) asm("func_00289310");
s32 Tz__CmTop__isLoopWarningWin(s32);
void func_00257670(s32);
void func_00287c90(s32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32);
s32 func_00242848(s32);
void Tz__CmEquip__CtrlAutoConfirm();
void Tz__CmEquip__UpdateTopList();
void func_00257530(s32);
void func_00287c00(s32);
void Tz__ItemPicDraw__ChkLoadEntry();
void func_00281e20();
void func_002691f8();  // 0x002691f8: definition moved into src/anon/unit_00268b30.cpp

// --------------------
struct E273530 { u8 pad[2]; s8 a; s8 b; u8 pad2[4]; };
extern E273530* cm_custom_work;
s32 func_002570a0(s32);
s32 Tz__CmCustom__CurPos2CustomType(s32);
s32 func_0028b040_x9020(s32) asm("func_0028b040");
void Tz__CmCustom__ChangeCustomInfo();
void Tz__CmCustom__ChageMpDrive();
void Tz__CmCustom__ChangeAutoReplenishment();
void cmcustom_cycle_selected(s32);
void Tz__CmCustom__ChageAbility(s32);
void func_00270c70(s32);
void cmcustom_change_selected();  // 0x00273530: definition moved into src/anon/unit_00271e08.cpp

// --------------------
u8* func_00281180_x9057(s32) asm("func_00281180");
s32 func_00281480(s32, s32);
s32 func_002813b8();
s32 func_00281420_x9060() asm("func_00281420");
s32 Tz__ItemInfo__CalcEquipMax(u8* p, s32 a, s32 k);  // 0x002826f8: definition moved into src/anon/unit_00282620.cpp

// --------------------
extern s32 D_0035f200_x9084 asm("jiminy_list_sel");
extern u8 D_00374ad8[];
extern s8 D_0035f5c4;
void select_clear_items(s32);
s32 func_00287bc0();
void Tz__SelHist__SetSeqList2(void*);
void jmdic_set_setup_flag();
void Tz__JmDic__SetupWorldSel();
void jmdic_set_image_index(s32);
void func_002765e8(s32, s32, s32);
void Tz__JmDic__SetupCharaSel();
void jmdic_setup_chara_info_page();
void Tz__JmDic__Setup();  // 0x0029ae40: definition moved into src/anon/unit_00299920.cpp

// --------------------
struct T29ecf0 { u8 pad[8]; s16 idx[1]; };
extern T29ecf0* jm_dic_work;
s32 func_00287bc0();
u8* func_00294000_x9122(s32) asm("func_00294000");
s32 Tz__JmDic__GetCur2World(s32);
s32 func_002954e0(s32);
s32 test_bit_global_array(u8*);
s32 Tz__JmDic__SelCheck(s32 a);  // 0x0029ecf0: definition moved into src/anon/unit_0029d008.cpp

// --------------------
struct E2b3b78 { s32 flags; u8 pad[32]; };
extern E2b3b78* jm_puzzle_image_info;
s32 func_00287bc0();
s32 Tz__JmPuzzle__SelCheck(s32 a);  // 0x002b3b78: definition moved into src/anon/unit_002b3ac8.cpp

// --------------------
union unaligned3 {
    void* ptr;
    u16 u2;
    u32 u4;
    u64 u8;
    s16 s2;
    s32 s4;
    s64 s8;
} __attribute__((__packed__));
const u8* read_uleb128(const u8* p, u64* val);
const u8* read_sleb128(const u8* p, s64* val);
void abort(void) __attribute__((noreturn));

const u8* read_encoded_value_with_base(u8 encoding, u32 base, const u8* p, u32* val);  // 0x00316fc8: definition moved into src/libgcc/unwind-dw2.c

// --------------------
void* func_001050d8_x9233(u32) asm("func_001050d8");
void* YS__CROWD_M_EX660__Create(u8*);
void* YS__CROWD_M_EX760__Create(u8*);
void* YS__CROWD_EVENT__Create(u8*);
void* YS__CROWD_N_MU060__Create(u8*);
void YS__PRIZE_MU__PRIZE_MU(void*, u8*);
void YS__PRIZE_CA__PRIZE_CA(void*, u8*);
void YS__PRIZE_KIND7__PRIZE_KIND7(void*, u8*);
void YS__PRIZE_TT__PRIZE_TT(void*, u8*);
void YS__PRIZE_PO__PRIZE_PO(void*, u8*);
void YS__PRIZE_TR__PRIZE_TR(void*, u8*);
void YS__PRIZE_COLOSSEUM__PRIZE_COLOSSEUM(void*, u8*);
void YS__PRIZE_KIND16__PRIZE_KIND16(void*, u8*);
// 001c25e8: moved to src/anon/unit_001c0638.cpp
void* YS__MASSOBJ__Create(u8* d);

// --------------------
typedef unsigned int Q1d3148 __attribute__((mode(TI)));
struct V1d3148 {
    union { Q1d3148 q; f32 f[4]; };
    V1d3148& operator=(const V1d3148& o) {
        // 128-bit lq/sq copy: hand-written asm in the original
        if (this != &o) asm volatile("lq $8,0(%1)\n\tsq $8,0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
};
struct M1d3148 {
    Q1d3148 r[3];
    V1d3148 t;
    M1d3148& operator=(const M1d3148& o) {
        // 128-bit lq/sq matrix copy: hand-written asm in the original
        if (this != &o) {
            asm volatile("lq $8,0(%1)\n\tlq $9,16(%1)\n\tlq $10,32(%1)\n\tlq $11,48(%1)\n\tsq $8,0(%0)\n\tsq $9,16(%0)\n\tsq $10,32(%0)\n\tsq $11,48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
};
struct O1d3148 { s32 state; u8* obj; u8 pad[8]; M1d3148 m; };
extern u8* D_00350cc8;
extern u8* D_00350ccc;
s32 YS__OBJ__is_exist(u8*);
V1d3148* func_0016c028_x9291(u8*) asm("YS__OBJ__get_pos");
s32 func_001dc9e0(u8*);
V1d3148* func_001dc5f8_x9293(u8*) asm("func_001dc5f8");
// 001d3148: moved to src/anon/unit_001d30b0.cpp

// --------------------
struct S227e30 { u8* base; s32 pad; s32 ofs; };
struct C227e30 { u16 size; s16 type; };
extern S227e30 sa_event_command_stream[];
extern s32 D_0035dd04;
extern s32 sa_event_heap_size;
extern u8 D_0035de24;
extern u8 D_0035de55;
void sa__EVENT__read_ctrl();
void func_00170888(void*);
void sa__EVENT__musical_2d_init();
void func_00102448_x9334(void*, s32) asm("func_00102448");
void sa__EVENT__set_chara(C227e30*, void*);
void sa__EVENT__seq_event_end_frame(C227e30*);
void func_0022d358(void*);
void sa__EVENT__system_start(C227e30*, void*);
void sa_event_register_cmd(C227e30*);
void func_00230838_x9340(C227e30*) asm("event_spline_list_add");
void func_00230878_x9341(C227e30*) asm("sa__EVENT__set_spline_point_data_set");
void event_audio_list_request(C227e30*);
void event_jump_list_add(C227e30*);
void sa__EVENT__read_se_data(C227e30*, void*);
void sa__EVENT__set_bgm_volume_continue(C227e30*, void*);
void event_read_bgm_and_wave(C227e30*, void*);
void func_00224b60(C227e30*, void*);
void func_0022ba08(C227e30*, void*);
void sa__EVENT__set_bin_seq_cameraCollision(C227e30*, void*);
void sa__EVENT__set_bin_seq_start_camera(C227e30*, void*);
void sa__EVENT__set_bin_light(C227e30*);
void sa__EVENT__event_file(void* th);  // 0x00227e30: definition moved into src/anon/unit_00224780.cpp

// --------------------
extern u32 heco_top_sel;
extern u8 D_0035ed3c;
s32 func_00287cd0();
s32 func_00289380_x9401(s32) asm("select_update_input");
s32 func_00289310_x9402(s32) asm("func_00289310");
s32 func_0028ae28_x9403(s32, s32) asm("func_0028ae28");
void Tz__HECO__LoopAll();
void func_00287c90(s32);
void Tz__HECO__CreateNewMark();
void func_00287df0_x9407(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 Tz__HECO__MoveMaker(s32);
void func_00242618(s32, s32);
void Tz__HECO__UpdateMaker(s32);
void queue_push_word();
void func_002535b0(s32);
void func_00288658(s32, s32);
void Tz__HECO__LeaveAll();
void Tz__MenuBasic__StartFade(void (*)());
void func_00287da0();
void Tz__HECO__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__HECO__CtrlTop();  // 0x00245eb8: definition moved into src/anon/unit_00242478.cpp

// --------------------
extern u8 D_0035ed94;
s32 func_00287cd0();
s32 func_00289380_x9460(s32) asm("select_update_input");
s32 func_00289310_x9461(s32) asm("func_00289310");
s32 func_0028ae28_x9462(s32, s32) asm("func_0028ae28");
void func_002426a0(s32);
void Tz__TRTE__LoopAll();
void func_00287c90(s32);
void Tz__TRTE__CreateNewMark();
void func_0024b1f8();
s32 func_00287df0_k5(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void trte_push_cursor_pos();
void func_002535b0(s32);
void func_00288658(s32, s32);
void func_0024a150();
void Tz__MenuBasic__StartFade(void (*)());
void func_00287da0();
void Tz__TRTE__SetupSel();
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
void Tz__TRTE__CtrlTop();  // 0x0024a348: definition moved into src/anon/unit_00249ef0.cpp

// --------------------
extern u32 ttmy_sel;
extern u32 ttmy_layout;
s32 func_00289380_x9516(s32) asm("select_update_input");
void func_00287bc0_x9517() asm("func_00287bc0");
s32 func_00287cd0();
s32 func_00289310_x9519(s32) asm("func_00289310");
s32 func_0023f0c0_x9520(s32) asm("func_0023f0c0");
void func_0023f070(s32, s32, s32);
void menu_pad_mask_add(s32);
s32 func_002891e8_x9523(s32) asm("func_002891e8");
void Tz__TTMY__SetupCMark();
void ttmy_set_msg_by_index(s32);
void func_00287c90(s32);
void func_00287df0_x9527(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 ttmy_sel_item_anim_is_current();
void func_00287da0();
void ttmy_sel_item_sync_anim();
void Tz__TTMY__CreateHelpWin(s32);
s32 func_00288040();
void global_zero_4dwords();
void Tz__TTMY__CtrlMenu();  // 0x0024ec50: definition moved into src/anon/unit_0024e7e8.cpp


// --------------------
struct O2513b0;
struct VT2513b0 { u8 pad[20]; void (*f20)(O2513b0*); };
struct O2513b0 { VT2513b0* vt; };
extern u32 cana_top_sel;
extern O2513b0* cana_msg_cursor;
s32 func_00287cd0();
void func_00139d78_x9577(s32) asm("dk_obj2d_is_registered");
s32 func_00289380_x9578(s32) asm("select_update_input");
s32 func_00289310_x9579(s32) asm("func_00289310");
s32 func_0023f0c0_x9580(s32) asm("func_0023f0c0");
void func_0023f070(s32, s32, s32);
void func_002426a0(s32);
void func_00287c90(s32);
void Tz__CANA__UpdateGra();
s32 func_002891e8_x9585(s32) asm("func_002891e8");
s32 cana_sel_to_item_index(s32);
void cana_set_msg_by_index(s32);
s32 func_00287df0_x9589(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
s32 cana_msg_cursor_exists();
void cana_msg_cursor_fade_out();
void cana_set_item_lay_seq();
void func_00287da0();
s32 cana_cur_item_flag_on(s32);
void cana_create_msg_cursor();
void Tz__CANA__SetupSel();
void func_00287bd0(s32, s32);
s32 func_00288040();
void global_zero_4dwords();
void Tz__CANA__ControlMenu();  // 0x002513b0: definition moved into src/anon/unit_00250fb8.cpp

// --------------------
extern s32 D_0035f64c_259 asm("cm_sl_list_sel");
s32 func_00289380_x9644(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_0028acc8_x9646(s32) asm("func_0028acc8");
s32 func_00289310_x9647(s32) asm("func_00289310");
void menu_pad_mask_add(s32);
void func_0028abe0_x9649(s32) asm("func_0028abe0");
void func_00287c30();
s32 func_00287bc0();
void func_002b5af0();
void func_0028f7e8(s32);
void cmsave_setup_confirm();
s32 func_0028ae28_x9655(s32, s32) asm("func_0028ae28");
void func_0028ab20_x9656(s32) asm("func_0028ab20");
void func_00287cc0(s32);
void cmsave_update_help_mess();
void Tz__CmSave__SelCheck();
s32 func_00287df0_259(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__CMenuHelp__FadeOut();
void func_00287da0();
void func_0028aa40(s32);
void func_00287c00(s32);
void func_00287bd0(s32, s32);
void func_0025ca78();
s32 func_00288040();
void global_zero_4dwords();
void Tz__CmSave__CtrlTop();  // 0x00259fb8: definition moved into src/anon/unit_002588e8.cpp

// --------------------
extern s32 D_0035f024_261 asm("camp_menu_confirm_sel");
s32 func_00289380_x9720(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_00287c10();
s32 func_002576d0();
s32 cmitem_is_any_part_exist();
s32 func_00289310_x9725(s32) asm("func_00289310");
void menu_pad_mask_add(s32);
void func_002575a8();
void func_00262cb8();
void func_00287c30();
s32 func_00287bc0();
void func_0028af18_x9731(s32, s32) asm("func_0028af18");
void Tz__CmItem__SetupStock();
void Tz__CmItem__SetupItemUse();
s32 Tz__CmTop__isLoopWarningWin(s32);
void func_00257670(s32);
void func_00287c90(s32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32);
s32 func_00242848(s32);
void func_00257530(s32);
void func_00287c00(s32);
s32 func_002570a0(s32);
u16* Tz__CmItem__isSoraOnly(s32);
void func_001a3458(s32, s32);
void func_00262c40();
void Tz__CmItem__CtrlItemDumpConfirm();  // 0x002618d8: definition moved into src/anon/unit_0025f6b8.cpp

// --------------------
extern s32 D_0035f200_29f asm("jiminy_list_sel");
s32 func_00289380_x9795(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_00287bc0();
s32 Tz__Jiminy__isExistParent();
s32 func_0028acc8_x9799(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl();
void menu_pad_mask_add(s32);
void Tz__JmAnsem__LeaveAll();
void func_00287c30();
void func_0028af18_x9804(s32, s32) asm("func_0028af18");
s32 func_00276358();
void Tz__Jiminy__SetParentSeqNum(s32, s32);
void func_00276690(s32);
void func_002766b0(s32);
void func_0028b1e8(s32, s32);
void Tz__JmAnsem__SetupTop();
void Tz__JmAnsem__SetupInfo();
s32 func_00289310_x9812(s32) asm("func_00289310");
s32 state_is_150();
void Tz__Jiminy__SetLoopMainFrame();
void func_00287c90(s32);
void func_002a0518();
s32 func_00287df0_29f(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__JmAnsem__MovePage(s32);
void Tz__JmAnsem__FadeOutAll();
void func_00287c00(s32);
void func_00287cc0(s32);
s32 func_002891e8_x9823(s32) asm("func_002891e8");
s32 func_0028b038_x9824(s32) asm("func_0028b038");
void func_002765e8(s32, s32, s32);
void func_00287da0();
void Tz__Jiminy__FadeOutHelp();
s32 func_00288040();
void global_zero_4dwords();
void Tz__JmAnsem__CtrlInfo();  // 0x0029f938: definition moved into src/anon/unit_0029f938.cpp

// --------------------
extern s8* cm_config_work;
void Tz__Config__SetCameraAuto(s32);
void Tz__Config__SetRightStickCamera(s32);
void Tz__Config__SetCameraVRev(s32);
void Tz__Config__SetCameraHRev(s32);
void Tz__Config__SetSummonEffect(s32);
void Tz__Config__SetNaviMode(s32);
void Tz__Config__SetVibration(s32);
void config_set_sound_mode(s32);
void Tz__Config__SetCommandKH2(s32);
void Tz__CmConfig__SetConfig();  // 0x0027cb48: definition moved into src/anon/unit_0027a6d8.cpp

// --------------------
extern s8* cm_config_work;
s32 func_00242b58();
s32 func_00242bd0();
s32 Tz__Config__isCameraVRev();
s32 Tz__Config__isCameraHRev();
s32 Tz__Config__GetSummonEffect();
s32 func_00242ae8();
s32 func_00242a00();
s32 config_get_sound_mode();
s32 func_00242c70();
s32 func_001058e8_x9950() asm("func_001058e8");
s8 func_00105868(s32);
void Tz__CmConfig__GetConfig();  // 0x0027c9a8: definition moved into src/anon/unit_0027a6d8.cpp

// --------------------
extern s32 D_0035f01c_27c asm("camp_menu_list_sel");
s32 func_00289380_x9988(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_00287c10();
s32 cmconfig_is_exist_list();
s32 Tz__SelHist__isExist(s32);
s32 func_00289310_x9993(s32) asm("func_00289310");
void menu_pad_mask_add(s32);
void cmconfig_leave_list();
void func_00287c30();
void func_0028af18_x9997(s32, s32) asm("func_0028af18");
void func_0028f7e8(s32);
void Tz__CmTop__SetupTop();
s32 func_0027d408();
void cmconfig_set_list_seq_234();
void func_0028ab20_x10002(s32) asm("func_0028ab20");
void func_0028fa98(s32);
void func_00287c90(s32);
void cmconfig_update_help_mess();
void Tz__CmConfig__UpdateActive();
void func_0028afa8_x10007(s32) asm("func_0028afa8");
void func_0027d9e8();
s32 func_00287df0_27c(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__CmConfig__ChgConfig(s32);
void Tz__CmConfig__UpdateList();
void Tz__CmConfig__SetConfig();
void func_0013a460();
void func_00287da0();
s32 func_002891e8_x10016(s32) asm("func_002891e8");
s32 func_0028b038_x10017(s32) asm("func_0028b038");
void func_00257050_x10018(s32, s32, s32) asm("func_00257050");
void Tz__CMenuHelp__FadeOut();
void func_00256e80();
void Tz__SelHist__FadeOut(s32);
void Tz__CmConfig__FadeOutAll();
void func_00287c00(s32);
s32 func_00288040();
void global_zero_4dwords();
void Tz__CmConfig__Ctrl();  // 0x0027c700: definition moved into src/anon/unit_0027a6d8.cpp

// --------------------
extern s32 D_0035f200_2a5 asm("jiminy_list_sel");
s32 func_00289380_x10095(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_00287bc0();
s32 jiminy_battle_records_is_exist_stub();
void func_002a67a8();
void func_002a4df8();
void Tz__JmBattle__SetupTop();
void Tz__JmBattle__SetupInfo();
s32 func_0028acc8_x10103(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl();
void menu_pad_mask_add(s32);
void Tz__JmAnsem__LeaveAll();
void func_00287c30();
void func_0028af18_x10108(s32, s32) asm("func_0028af18");
s32 func_00276358();
void Tz__Jiminy__SetParentSeqNum(s32, s32);
void func_00276690(s32);
void func_002766b0(s32);
void func_0028b1e8(s32, s32);
void Tz__JmAnsem__SetupTop();
void Tz__JmAnsem__SetupInfo();
s32 func_00289310_x10116(s32) asm("func_00289310");
s32 state_is_150();
void Tz__Jiminy__SetLoopMainFrame();
void func_00287c90(s32);
void Tz__JmBattle__SelCheck();
s32 func_00287df0_2a5(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__JmBattle__MovePage(s32);
void Tz__JmBattle__FadeOutAll();
void func_00287c00(s32);
void func_00287cc0(s32);
s32 func_002891e8_x10127(s32) asm("func_002891e8");
s32 func_0028b038_x10128(s32) asm("func_0028b038");
void func_002765e8(s32, s32, s32);
void func_00287da0();
void Tz__Jiminy__FadeOutHelp();
s32 func_00288040();
void global_zero_4dwords();
void Tz__JmBattle__CtrlInfo();  // 0x002a5a90: definition moved into src/anon/unit_002a5a90.cpp

// --------------------
struct E24bfb8 { u8 b[36]; };
extern s32 D_0035edac_24b asm("hbte_sel");
extern s32 D_0035eda8_24b asm("hbte_top_sel");
extern s32 D_0035edc0_24b asm("hbte_help_msg");
extern E24bfb8 D_00372030[];
extern s16 D_00371fc8[];
s32 func_00287cd0();
s32 func_00289380_x10206(s32) asm("select_update_input");
s32 func_0028acc8_x10207(s32) asm("func_0028acc8");
s32 func_00289310_x10208(s32) asm("func_00289310");
void func_0028abe0_x10209(s32) asm("func_0028abe0");
s32 func_002891e8_x10210(s32) asm("func_002891e8");
s32 func_00244ee8(s32);
void func_002b4388_x10212(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
s32 func_0028ae28_x10215(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10216(s32) asm("func_0028ab20");
void func_00287c90(s32);
void func_00287df0_x10218(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32);
void func_00287b08(s32);
void func_00287da0();
void Tz__HBTE__CtrlSel();  // 0x0024bfb8: definition moved into src/anon/unit_0024ba58.cpp

// --------------------
struct E24d910 { u8 b[36]; };
extern s32 D_0035edd0_24d asm("ttpt_sel");
extern s32 D_0035edcc_24d asm("ttpt_top_sel");
extern s32 D_0035edec_24d asm("ttpt_help_msg");
extern s32 D_0035edf4_24d asm("D_0035edf4");
extern s16 D_00372118[];
extern s16 D_00372120[];
u8* ttpt_get_pos_table();
s32 func_00287cd0();
s32 func_00289380_x10264(s32) asm("select_update_input");
s32 func_0028acc8_x10265(s32) asm("func_0028acc8");
s32 func_00289310_x10266(s32) asm("func_00289310");
void func_0028abe0_x10267(s32) asm("func_0028abe0");
s32 func_002891e8_x10268(s32) asm("func_002891e8");
s32 func_00244ee8(s32);
void func_002b4388_x10270(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
s32 func_0028ae28_x10273(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10274(s32) asm("func_0028ab20");
void func_00287c90(s32);
void func_00287df0_x10276(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32);
void func_00287b08(s32);
void func_00287da0();
void ttpt_ctrl_sel();  // 0x0024d910: definition moved into src/anon/unit_0024cda8.cpp

// --------------------
struct E250130 { u8 b[36]; };
extern s32 D_0035ee38_250 asm("lmmu_sel");
extern s32 D_0035ee34_250 asm("lmmu_top_sel");
extern s32 D_0035ee4c_250 asm("lmmu_help_msg");
extern E250130 D_00372490[];
extern s16 D_00372410[];
s32 func_00287cd0();
s32 func_00289380_x10323(s32) asm("select_update_input");
s32 func_0028acc8_x10324(s32) asm("func_0028acc8");
s32 func_00289310_x10325(s32) asm("func_00289310");
void func_0028abe0_x10326(s32) asm("func_0028abe0");
s32 func_002891e8_x10327(s32) asm("func_002891e8");
s32 func_00244ee8(s32);
void func_002b4388_x10329(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
s32 func_0028ae28_x10332(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10333(s32) asm("func_0028ab20");
void func_00287c90(s32);
void func_00287df0_x10335(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32);
void func_00287b08(s32);
void func_00287da0();
void func_00250748();
void lmmu_ctrl_sel();  // 0x00250130: definition moved into src/anon/unit_0024fbd0.cpp

// --------------------
extern s32 D_0035f64c_25a asm("cm_sl_list_sel");
s32 func_00289380_x10375(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_0028acc8_x10377(s32) asm("func_0028acc8");
s32 func_00289310_x10378(s32) asm("func_00289310");
void menu_pad_mask_add(s32);
void func_0028abe0_x10380(s32) asm("func_0028abe0");
void func_00287c30();
s32 func_00287bc0();
void func_002b5af0();
void func_0028f7e8(s32);
void Tz__CmSLBase__SetupSlot();
void func_00240be0();
void Tz__CmSLBase__SetupSlotCheck();
extern u8 D_0035f0b2;
void Tz__SelHist__FadeOut(s32);
void func_00240b90(s32);
s32 func_0028ae28_x10391(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10392(s32) asm("func_0028ab20");
void func_00287cc0(s32);
void cmsave_update_help_mess();
void Tz__CmSave__SelCheck();
s32 func_00287df0_25a(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__CMenuHelp__FadeOut();
void func_00287da0();
void func_0028aa40(s32);
void func_00287c00(s32);
void func_00287bd0(s32, s32);
void func_0025ca78();
s32 func_00288040();
void global_zero_4dwords();
void Tz__CmSave__CtrlSlot();  // 0x0025a200: definition moved into src/anon/unit_002588e8.cpp

// --------------------
extern s32 D_0035f64c_25d asm("cm_sl_list_sel");
s32 func_00289380_x10468(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_0028acc8_x10470(s32) asm("func_0028acc8");
s32 func_00289310_x10471(s32) asm("func_00289310");
void menu_pad_mask_add(s32);
void func_0028abe0_x10473(s32) asm("func_0028abe0");
void func_00287c30();
s32 func_00287bc0();
void func_002b5af0();
void func_0028f7e8(s32);
void Tz__CmSLBase__SetupSlot();
void func_00240be0();
void Tz__CmSLBase__SetupSlotCheck();
extern u8 D_0035f0b2;
void Tz__SelHist__FadeOut(s32);
void func_00240b90(s32);
s32 func_0028ae28_x10484(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10485(s32) asm("func_0028ab20");
void func_00287cc0(s32);
void func_00287c90(s32);
void Tz__CmLoad__UpdateHelpMess();
void func_0025f610();
s32 func_00287df0_25d(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__CMenuHelp__FadeOut();
void func_00287da0();
void func_0028aa40(s32);
void func_00287c00(s32);
void func_00287bd0(s32, s32);
void func_0025ca78();
s32 func_00288040();
void global_zero_4dwords();
void Tz__CmLoad__CtrlSlot();  // 0x0025dbd8: definition moved into src/anon/unit_0025da20.cpp

// --------------------
extern s32 D_0035f024_261b asm("camp_menu_confirm_sel");
s32 func_00289380_x10550(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_00287c10();
s32 func_002576d0();
s32 func_00289310_x10554(s32) asm("func_00289310");
void menu_pad_mask_add(s32);
void func_002575a8();
void func_00287c30();
s32 func_00287bc0();
void func_0028af18_x10559(s32, s32) asm("func_0028af18");
void func_00287cc0(s32);
s32 Tz__CmTop__isLoopWarningWin(s32);
void func_00257670(s32);
void func_00287c90(s32);
s32 Tz__MenuBase__PadSE(s32, s32, s32, s32, s32);
s32 func_00242848(s32);
void func_00257530(s32);
void func_00287c00(s32);
void Tz__CmItem__CtrlItemUseWarning();  // 0x00261668: definition moved into src/anon/unit_0025f6b8.cpp

// --------------------
struct V2e4a08 { f32 x, y; };
void Ti__Cord__Cord(V2e4a08* v);  // 0x002e4a08: definition moved into src/anon/unit_002e3f58.cpp

// --------------------
struct S246070 { u8 b[26]; u16 h26; u8 c[8]; };
extern s32 D_0035ed24_246 asm("heco_sel");
extern s32 D_0035ed20_246 asm("heco_top_sel");
extern s32 D_0035ed38_246 asm("heco_help_msg");
extern u8* D_0035ed40_246 asm("heco_sel_info");
extern u8 heco_menu_flag_table0[];
extern u8 heco_menu_flag_table1[];
s32 func_00287cd0();
s32 func_00289380_x10618(s32) asm("select_update_input");
s32 func_0028acc8_x10619(s32) asm("func_0028acc8");
s32 func_00289310_x10620(s32) asm("func_00289310");
void func_0028abe0_x10621(s32) asm("func_0028abe0");
u8* heco_get_pos_table();
s32 func_002891e8_x10623(s32) asm("func_002891e8");
s32 heco_nth_enabled_index(s32);
s32 heco_entry_is_complete(s32);
s32 func_00246840();
void func_002b4388_x10627(s32, void*, s32) asm("func_002b4388");
void func_00287bd0(s32, s32);
void func_00287cc0(s32);
s32 func_0028ae28_x10630(s32, s32) asm("func_0028ae28");
void func_0028ab20_x10631(s32) asm("func_0028ab20");
void func_00287c90(s32);
void func_00287df0_x10633(s32, s32, s32, s32, s32) asm("Tz__MenuBase__PadSE");
void func_0028aa40(s32);
void func_002468e8(s32, s32);
void YS__HE_COLOSSEUM__Start();
void func_00287da0();
void Tz__HECO__CtrlSel();  // 0x00246070: definition moved into src/anon/unit_00242478.cpp

// --------------------
extern s32 D_0035f200_298 asm("jiminy_list_sel");
s32 func_00289380_x10684(s32) asm("select_update_input");
s32 func_00287cd0();
s32 func_00287bc0();
s32 Tz__Jiminy__isExistParent();
s32 func_0028acc8_x10688(s32) asm("func_0028acc8");
s32 Tz__Jiminy__isExistSeqTbl();
void menu_pad_mask_add(s32);
s32 func_00287c10();
void Tz__JmAlbum__LeaveAll(s32);
void Tz__JmAlbum__Setup();
void Tz__JmAlbum__PhotoSetup();
extern s8 D_0035f5a0;
void Tz__JmAlbum__UpdateGra();
void Tz__JmAlbum__MovePage(s32);
void Tz__JmAlbum__FadeOutAll();
void func_00287c30();
void func_0028af18_x10700(s32, s32) asm("func_0028af18");
s32 func_00276358();
void Tz__Jiminy__SetParentSeqNum(s32, s32);
void func_00276690(s32);
void func_002766b0(s32);
void func_0028b1e8(s32, s32);
void Tz__JmAnsem__SetupTop();
void Tz__JmAnsem__SetupInfo();
s32 func_00289310_x10708(s32) asm("func_00289310");
s32 state_is_150();
void Tz__Jiminy__SetLoopMainFrame();
void func_00287c90(s32);
void func_00299408();
s32 func_00287df0_298(s32, s32, s32, void (*)(), s32) asm("Tz__MenuBase__PadSE");
s32 func_00242848(s32);
void Tz__JmAnsem__MovePage(s32);
void Tz__JmAnsem__FadeOutAll();
void func_00287c00(s32);
void func_00287cc0(s32);
s32 func_002891e8_x10719(s32) asm("func_002891e8");
s32 func_0028b038_x10720(s32) asm("func_0028b038");
void func_002765e8(s32, s32, s32);
void func_00287da0();
void Tz__Jiminy__FadeOutHelp();
s32 func_00288040();
void global_zero_4dwords();
void Tz__JmAlbum__PhotoControl();  // 0x00298988: definition moved into src/anon/unit_002982f0.cpp

// --------------------
extern f32 dk_vsync_func_frame_time;
void swap_context_qregs(u8*, u8*);
union U102470 { u8* p; f32 f; };
// 00102470: moved to src/global/unit_001022c0.cpp

// --------------------
extern u64 D_0036b0d0;
void scis_init_packet(u64* p);  // 0x0014b920: definition moved into src/anon/unit_0014b838.cpp

// --------------------
extern f32 D_01c60be8;
void YS__NPC__static_init_destruct(u32, u32, u32, u32) asm("_Z29YS__NPC__static_init_destructjjjj");
void YS__NPC__static_init_destruct(u32 a0, u32 a1, u32, u32);  // 0x0018c868: definition moved into src/yasui/libys/npc.cpp

// --------------------
struct YS_DAMAGE { u8 pad[39]; u8 type; };
s32 YS_DAMAGE_is_normal(const YS_DAMAGE*) asm("_ZNK2YS6DAMAGE9is_normalEv");
// 0018caf8: moved to src/yasui/libys/damage.cpp

// --------------------
void YS__FADE__start(u8*, f32, f32, f32);
// 001b1be0: moved to src/anon/unit_001b14d8.cpp

// --------------------
void YS__NMPLAYER__set_param(u8* p, f32 a, f32 b, f32 c, f32 d);  // 0x001cfac0: definition moved into src/anon/unit_001cf0b0.cpp

// --------------------
void YS__PRIZE__CheckGetGauge(u8*, f32, s32);
void YS__PRIZE_TR___OVR_check_get(u8* a, u8* b);  // 0x001d29a0: definition moved into src/anon/unit_001d2810.cpp

// --------------------
extern f32 D_01d5ba08;
void unit_001d2810__static_init_destruct(u32, u32, u32, u32) asm("_Z35unit_001d2810__static_init_destructjjjj");
void unit_001d2810__static_init_destruct(u32 a0, u32 a1, u32, u32);  // 0x001d3060: definition moved into src/anon/unit_001d2810.cpp

// --------------------
void Ti__Path__clear_active_path(u8* p);  // 0x002cd260: definition moved into src/taito/path.cpp

// --------------------
// 002eaee8: static initialiser, now made by gcc in src/anon/unit_002eae08.cpp

// --------------------
// 00186110: moved to src/anon/unit_00185d10.cpp
s32 damage_kind_is_0_or_2_to_5(void*, u8* p);

// --------------------
struct E256a58 { u8 pad[20]; u16 id; u8 pad2[14]; };
extern s32 D_0035f01c_256 asm("camp_menu_list_sel");
extern E256a58 cm_top_sel_seq_table[];
s32 func_0028b040_x10886(s32) asm("func_0028b040");
s32 nth_set_bit_index(s32);
void func_00263a58(s32, s32);
void Tz__CmTop__UpdateHelpMess();  // 0x00256a58: definition moved into src/anon/unit_00254020.cpp

// --------------------
struct O2e0720;
struct VT2e0720 { u8 pad[44]; s32 (*f44)(O2e0720*); };
struct O2e0720 { VT2e0720* vt; };
void YS__MOTION__start_2(u8*, s32, f32, f32);
void Ti__ACTION_PO_JUMP_PLAYER__on_fall(O2e0720* o, u8* p);  // 0x002e0720: definition moved into src/anon/unit_002de3c8.cpp

// --------------------
struct E230838 { s32 a; s32 b; };
union U230838 { E230838* p; s32 i; };
extern U230838 D_0035dce8_x10906 asm("D_0035dce8");
void event_spline_list_add(s32 v);  // 0x00230838: definition moved into src/anon/unit_002302c0.cpp

// --------------------
// 00155fc0: moved to src/anon/unit_00153ea0.cpp
s32 gauge_player_get_panel_sq_num(u8* p);

// --------------------
struct E230878 { u8* a; u8* b; };
union U230878 { E230878* p; s32 i; };
extern U230878 D_0035dce8_878 asm("D_0035dce8");
void sa__EVENT__set_spline_point_data_set(u8* q);  // 0x00230878: definition moved into src/anon/unit_002302c0.cpp

// --------------------
extern void* menu_base_save_pad;
void YS__PAD__clear(void*, s32);
void global_zero_4dwords();
void* func_001063c0_x10951(s32, s32) asm("func_001063c0");
void Tz__MenuBase__SavePadInit(s32 a);  // 0x00287ed8: definition moved into src/anon/unit_00286d28.cpp

// --------------------
// 00155ee8: moved to src/anon/unit_00153ea0.cpp
s32 dk__GAUGE_PLAYER__getDriveInSqNum(u8* p);

// --------------------
void ryj_laser_state0_idle(u8*);
void ryj_laser_state1_ramp_up(u8*);
void ryj_laser_state2_wait(u8*);
void ryj__LASER__exec(u8*);
void ryj_laser_state4_move_timed(u8*);
void ryj_laser_state5_clear(u8*);
void ryj_laser_state6_reset(u8*);
void ryj__LASER__exec_state(u8* p);  // 0x001e1728: definition moved into src/anon/unit_001e0cb8.cpp

// --------------------
struct E1815d0 { s32 a; s32 b; };
extern E1815d0 progress_pooh_flag_pairs[];
void func_001a3458(s32, s32);
s32 func_001a3570(s32);
void YS__PROGRESS__CheckAndSet(s32, s32);
// 001815d0: moved to src/yasui/libys/progress.cpp

// --------------------
extern s32 submenu_current_id;
extern s32 submenu_id_table[];
void Tz__MenuCommon__SetOneInter(s32);
void Tz__MenuSound__SetPause(s32);
void Tz__MenuBase__Init(s32, s32, s32);
s32 func_00103570();
void Tz__MenuCursor__Init(s32, s32);
void Tz__MenuSound__SetCommonSE(s32);
void Tz__SubMenu__InitPriority();
struct VT242f00 { void* a; void (*b)(); };
VT242f00* submenu_find_entry_by_id(s32);
void Tz__SubMenu__Init(s32 n);  // 0x00242f00: definition moved into src/anon/unit_00242478.cpp

// --------------------
struct V15a098 {
    f32 x, y, z, w;
    V15a098() {}
    V15a098(const V15a098& o) { if (this != &o) QCOPY(this, &o); }
    V15a098& operator=(const V15a098& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
// VU0 vector helper: hand-written macro code in the original.
static inline V15a098 Sub15a098(const V15a098& a, const V15a098& b)
{
    V15a098 r;
    asm volatile("lqc2 $vf1,0(%1)\n\tlqc2 $vf2,0(%2)\n\tvsub.wxyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,0(%0)"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
f32 func_002f8ad0__15a098(f32, f32) asm("func_002f8ad0");
extern V15a098 dk_target_camera_points[2];
static inline f32 Yaw15a098(V15a098 v) { return func_002f8ad0__15a098(v.x, v.z); }
// 0015a098: moved to src/harata/libdk/targetcamera.cpp

// --------------------
struct V2e2f08 {
    f32 x, y, z, w;
    V2e2f08() {}
    V2e2f08(const V2e2f08& o) { if (this != &o) QCOPY(this, &o); }
    V2e2f08& operator=(const V2e2f08& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
// VU0 matrix * vector: hand-written macro code in the original.
static inline V2e2f08 Mul2e2f08(const f32* m, const V2e2f08& v)
{
    V2e2f08 r;
    asm volatile("lqc2 $vf5,0(%2)\n\tlqc2 $vf1,0(%1)\n\tlqc2 $vf2,16(%1)\n\tlqc2 $vf3,32(%1)\n\tlqc2 $vf4,48(%1)\n\t"
                 "vmulax.wxyz ACC,$vf1,$vf5x\n\tvmadday.wxyz ACC,$vf2,$vf5y\n\tvmaddaz.wxyz ACC,$vf3,$vf5z\n\t"
                 "vmaddw.wxyz $vf5,$vf4,$vf5w\n\tsqc2 $vf5,0(%0)"
                 : : "r"(&r), "r"(m), "r"(&v) : "memory");
    return r;
}
V2e2f08 func_00184540__2e2f08(u32, f32, f32) asm("kn__MotionPrototype0__calcLimitValue");
f32* Ti__MG_EHSidecar__camera_matrix__2e2f08(u32) asm("Ti__MG_EHSidecar__camera_matrix");
extern u32 D_00361f60__2e2f08 asm("ti_mini_game_current");
// 002e2f08: moved to src/anon/unit_002e2f08.cpp

// --------------------
struct N102688 { u8 pad[40]; u32 fl; u8 pad2[12]; N102688* next; };
struct M102688 { u32 f0; u32 f4; N102688* head; };
void TASK_MANAGER__removeTask__102688(M102688*, N102688*) asm("TASK_MANAGER__removeTask");
static inline N102688* Next102688(M102688* m, N102688* p, u32 mask, u32 v)
{
    do {
        p = !p ? m->head : p->next;
    } while (p && (p->fl & mask) != v);
    return p;
}
void TASK_MANAGER__killTasks(M102688* m, u32 mask, u32 v, u32) asm("_Z23TASK_MANAGER__killTasksjjjj");
// 00102688: moved to src/global/unit_001022c0.cpp

// --------------------
struct E182fa0 { u32 a; u32 b; u32 c; };
extern E182fa0 ys_unit_pool[64];
void YS__UNIT__dtor__182fa0(E182fa0*) asm("YS__UNIT__dtor");
static inline void Del182fa0(E182fa0* a)
{
    if (a != 0) {
        E182fa0* p = a + 64;
        E182fa0* b = a;
    top:
        if (p == b) return;
        --p;
        YS__UNIT__dtor__182fa0(p);
        goto top;
    }
}
void YS__UNIT__static_init_destruct(s32 init, s32 prio, u32, u32) asm("_Z30YS__UNIT__static_init_destructjjjj");
// 00182fa0: static initialiser, now made by gcc in src/anon/unit_00182780.cpp

// --------------------
extern u8 ys_summon_vtable[];
extern u8 kn_friend_vtable[];
extern u8 ys_friend_vtable[];
extern void* ys_summon_objs[2];
extern u32 summon_mode;
struct L0_1c8118;
void YS__PARTY__dtor_2__1c8118(L0_1c8118*) asm("YS__PARTY__dtor_2");
struct L0_1c8118 { u32 vt; };
struct L1_1c8118 : L0_1c8118 {
    ~L1_1c8118() { *(u32*)this = (u32)ys_friend_vtable; YS__PARTY__dtor_2__1c8118(this); }
};
struct M1c8118 { u8 d[16]; ~M1c8118() {} };
struct L2_1c8118 : L1_1c8118 {
    u8 pad[3180];
    M1c8118 arr[6];
    ~L2_1c8118() { *(u32*)this = (u32)kn_friend_vtable; }
};
struct L3_1c8118 : L2_1c8118 {
    __attribute__((always_inline)) ~L3_1c8118()
    {
        s32 i, n;
        *(u32*)this = (u32)ys_summon_vtable;
        n = 0;
        for (i = 0; i < 2; i++) {
            if (ys_summon_objs[i]) {
                if (ys_summon_objs[i] == this) ys_summon_objs[i] = 0;
                else n++;
            }
        }
        if (n == 0) summon_mode = 0;
    }
};
// 0x1c8118: moved to src/yasui/libys/summon.cpp

// --------------------
struct X2c62c8;
struct VT2c62c8 { u32 a, b; s32 (*f8)(X2c62c8*); };
struct X2c62c8 { VT2c62c8* vt; };
struct O2c62c8 { u8 pad[16]; X2c62c8* slot[3]; X2c62c8* cur; };
void worldmap__Camera__clear_flag0__2c62c8(X2c62c8*) asm("worldmap__Camera__clear_flag0");
void worldmap__CameraManager__remove__2c62c8(O2c62c8*, s32) asm("worldmap__CameraManager__remove");
s32 worldmap__CameraManager__update(O2c62c8* o);  // 0x002c62c8: definition moved into src/worldmap/cameramanager.cpp

// --------------------
// 00159070: moved to src/harata/libdk/lightcyclecamera.cpp

// --------------------
struct E1a6a20 { u32 key; u8* buf; };
union U1a6a20 { u8* p; u32 u; };
extern E1a6a20 D_01c6cb30[8];
extern s32 D_01c6cb70;
void* func_001050d8__1a6a20(u32) asm("func_001050d8");
void bzero__1a6a20(void*, u32) asm("bzero");
// 001a6a20: moved to src/anon/unit_001a6a10.cpp

// --------------------
extern u8* D_01d49960__1c89a8[2] asm("ys_summon_objs");
extern char str_leave[];
s32 func_0019ba60__1c89a8(u8*) asm("YS__OBJ__is_exist");
void func_001880b0__1c89a8(u8*, char*) asm("func_001880b0");
void func_00102448__1c89a8(u32, u32) asm("func_00102448");
void func_001c9e50__1c89a8(u32) asm("YS__SACRIFICE__WaitStable");
void YS__SACRIFICE__return_all__1c89a8(void) asm("YS__SACRIFICE__return_all");
// 0x1c89a8: moved to src/yasui/libys/summon.cpp

// --------------------
struct V1ba340 {
    f32 x, y, z, w;
    V1ba340() {}
    V1ba340& operator=(const V1ba340& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct Hit1ba340 { u8 pad[12]; s32 n; V1ba340 pos; };
struct O1ba340 { u32 f0; u32 f4; u8* e; };
u32 func_001a3a78__1ba340(void) asm("func_001a3a78");
u32 func_001de168__1ba340(u32, u32, u32, u32, u32, u32) asm("ryj__PAX__start");
void* YS__OBJ__search_collision__1ba340(u8*, u32, s32) asm("YS__OBJ__search_collision");
void func_0018a818__1ba340(Hit1ba340*, u8*, void*) asm("YS__COLLISION__set");
V1ba340* func_001dc5f8__1ba340(u32) asm("func_001dc5f8");
V1ba340* func_0016c028__1ba340(u8*) asm("YS__OBJ__get_pos");
// 001ba340: moved to src/yasui/libys/itemeffect.cpp

// --------------------
extern u64 dk_map_group_mask;
extern u8 dk_map_pax_exist;
extern u8 dk_map_pax[];
void dk__Octree__releaseHideSky__15f548(void) asm("dk__Octree__releaseHideSky");
void dk__BgObj__showGroup__15f548(s32) asm("dk__BgObj__showGroup");
void* ryj__PAX__each_group__15f548(void*, s32, void*) asm("ryj__PAX__each_group");
s32 func_001dc9e0__15f548(void*) asm("func_001dc9e0");
void func_001dcc48__15f548(void*) asm("func_001dcc48");
// 0015f548: moved to src/harata/libdk/map_effect.cpp

// --------------------
struct V2e8d08 {
    f32 x, y, z, w;
    V2e8d08() {}
    V2e8d08& operator=(const V2e8d08& o) { if (this != &o) QCOPY(this, &o); return *this; }
} __attribute__((aligned(16)));
struct E2e8d08 { u32 f0; u8* e; };
struct Hit2e8d08 { u32 f0; u32 f4; f32 f8; union { s32 n; u8* p; E2e8d08* q; V2e8d08* v; }; V2e8d08 pos; };
extern V2e8d08 ts_trap_result_vector;
void* func_0016bba8__2e8d08(u8*, u32, u32) asm("func_0016bba8");
void func_0018a818__2e8d08(Hit2e8d08*, u8*, void*) asm("YS__COLLISION__set");
V2e8d08* func_0016c028__2e8d08(u8*) asm("YS__OBJ__get_pos");
// 002e8d08: moved to src/anon/unit_002e8b50.cpp

// --------------------
struct P1a68e0 { u32 a; u32 b; };
struct E1a68e0 { u32 f0; u32 pad[2]; u8 m[28]; u32 f40; };
extern P1a68e0 D_01c6cb20;
extern E1a68e0 ys_magic_entries[6];
void func_001ddd10__1a68e0(void*) asm("func_001ddd10");
void func_001ddd88__1a68e0(void*) asm("func_001ddd88");
static inline void Del1a68e0(E1a68e0* a)
{
    if (a != 0) {
        E1a68e0* p = a + 6;
        E1a68e0* b = a;
    top:
        if (p == b) return;
        --p;
        func_001ddd88__1a68e0(p->m);
        goto top;
    }
}
void magic_static_init_destruct(s32 init, s32 prio, u32, u32) asm("_Z26magic_static_init_destructjjjj");
// 001a68e0: static initialiser, now made by gcc in src/yasui/libys/magic.cpp

// --------------------
struct C102350 { u8 pad[240]; u8 started; u8 pad2[3]; s32 wait; f32 timer; s32 size; u8 stack[1]; };
struct T102350;
struct T102350 { void (*fn)(T102350*); u8 pad[32]; u8* q; u8 pad2[12]; C102350* co; };
extern f32 dk_vsync_func_frame_time;
void u32_stack_push__102350(u8*) asm("u32_stack_push");
s32 setjmp_qregs__102350(u8*) asm("setjmp_qregs");
void u32_stack_pop__102350(void) asm("u32_stack_pop");
void longjmp_qregs__102350(C102350*) asm("_Z13longjmp_qregsPv");
C102350* u32_stack_top__102350(void) asm("u32_stack_top");
// 00102350: moved to src/global/unit_001022c0.cpp

// --------------------
// 00105400: static initialiser, now made by gcc in src/common/area.cpp

// --------------------
struct V104640 {
    f32 x, y, z, w;
};
struct C104640 { u32 vt; u32 f4; u8 b8; u8 pad[11]; u32 f20; u32 f24; u32 f28; u32 f32; u32 f36; u32 f40; };
extern V104640 D_003a6a80;
extern V104640 D_003a6a90;
extern V104640 D_003a6aa0;
extern V104640 D_003a6ab0;
extern V104640 D_003a6ac0;
extern V104640 D_003a6ad0;
extern f32 D_003a6ae0;
extern f32 D_003a6ae4;
extern f32 D_003a6ae8;
extern f32 D_003a6aec;
extern C104640 gumimenu_mode;
extern u8 proc_vtable[];
static inline void Set104640(V104640* v, f32 a, f32 b, f32 c, f32 d) { v->x = a; v->y = b; v->z = c; v->w = d; }
void gumimenu_static_init(s32 init, s32 prio, u32, u32) asm("_Z20gumimenu_static_initjjjj");
// 00104640: static initialiser, now made by gcc in src/common/gumimenu.cpp

// --------------------
// Bind the battle/system table entries (BAR tags) to their owners.
struct BarEnt194a30 { u32 f0; u32 f4; void* data; };
void* func_001b1490__194a30(void*) asm("YS__DATABUFF__ReadBar");
BarEnt194a30* bar_find_named__194a30(void*, s32, s32, s32) asm("bar_find_named");
BarEnt194a30* bar_find_nth__194a30(void*, s32, s32) asm("bar_find_nth");
void Tz__IShopInfo__SetDataPtr__194a30(void*) asm("Tz__IShopInfo__SetDataPtr");
extern void* ys_system_data_file_name;
extern void* ys_battle_data_file_name;
extern void* ys_system_data_file;
extern void* ys_battle_data_file;
void YS__WEAPON_ENTRY__SysInit__194a30(void*) asm("YS__WEAPON_ENTRY__SysInit");
void YS__WEAPON_MSET__SysInit__194a30(void*) asm("YS__WEAPON_MSET__SysInit");
void sys_table_set_arif__194a30(void*) asm("sys_table_set_arif");
void sys_table_set_atkp__194a30(void*) asm("sys_table_set_atkp");
void YS__PRIZETABLE__Init__194a30(void*) asm("YS__PRIZETABLE__Init");
void YS__MAGIC__SysInit__194a30(void*) asm("YS__MAGIC__SysInit");
void sys_table_set_item__194a30(void*) asm("sys_table_set_item");
void sys_table_set_trsr__194a30(void*) asm("sys_table_set_trsr");
void sys_table_set_memt__194a30(void*) asm("sys_table_set_memt");
void sys_table_set_ftst__194a30(void*) asm("sys_table_set_ftst");
void sys_table_set_vtbl__194a30(void*) asm("sys_table_set_vtbl");
void YS__ITEMPIC__Init__194a30(void*) asm("YS__ITEMPIC__Init");
void sys_table_set_lvup__194a30(void*) asm("sys_table_set_lvup");
void sys_table_set_cmd__194a30(void*) asm("sys_table_set_cmd");
void sys_table_set_bons__194a30(void*) asm("sys_table_set_bons");
void sys_table_set_btlv__194a30(void*) asm("sys_table_set_btlv");
void sys_table_set_lvpm__194a30(void*) asm("sys_table_set_lvpm");
void sys_table_set_patn__194a30(void*) asm("sys_table_set_patn");
void sys_table_set_sklt__194a30(void*) asm("sys_table_set_sklt");
void sys_table_set_plrp__194a30(void*) asm("sys_table_set_plrp");
void func_001ce1a0__194a30(void*) asm("YS__PREF__Init");
void sys_table_set_rcct__194a30(void*) asm("sys_table_set_rcct");
void sys_table_set_evtp__194a30(void*) asm("sys_table_set_evtp");
void sys_table_set_limt__194a30(void*) asm("sys_table_set_limt");
void sys_table_set_vbrt__194a30(void*) asm("sys_table_set_vbrt");
void sys_table_set_fmlv__194a30(void*) asm("sys_table_set_fmlv");
void sys_table_set_sumn__194a30(void*) asm("sys_table_set_sumn");
void sys_table_set_stop__194a30(void*) asm("sys_table_set_stop");
void sys_table_set_ptya__194a30(void*) asm("sys_table_set_ptya");
void sys_table_set_enmp__194a30(void*) asm("sys_table_set_enmp");
extern char str_tag_pref[];
extern char str_tag_rcct[];
extern char str_tag_cmd[];
extern char str_tag_went[];
extern char str_tag_wmst[];
extern char str_tag_arif[];
extern char str_tag_item[];
extern char str_tag_trsr[];
extern char str_tag_memt[];
extern char str_tag_ftst[];
extern char str_tag_ipic[];
extern char str_tag_sklt[];
extern char str_tag_evtp[];
extern char str_tag_atkp[];
extern char str_tag_ptya[];
extern char str_tag_enmp[];
extern char str_tag_przt[];
extern char str_tag_vtbl[];
extern char str_tag_lvup[];
extern char str_tag_bons[];
extern char str_tag_btlv[];
extern char str_tag_lvpm[];
extern char str_tag_patn[];
extern char str_tag_plrp[];
extern char str_tag_limt[];
extern char str_tag_sumn[];
extern char str_tag_magc[];
extern char str_tag_vbrt[];
extern char str_tag_fmlv[];
extern char str_tag_stop[];
static inline s32 Tag194a30(char* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }
void YS__BATTLE__SysInit(void);  // 0x00194a30: definition moved into src/anon/unit_00194790.cpp

// --------------------
// Player constructor body: sets up state, then creates the per-character controller.
struct Pair10b978 { u32 a; u32 b; };
struct Mdl10b978 { u8 pad[78]; u16 id; };
struct Pl10b978 {
    u32 vt; u32 f4; Mdl10b978* mdl; u8 pad0[2748 - 12]; u32 flags2; u8 pad1[2896 - 2752];
    s32 f2896; u32 f2900; u32 f2904; u32 f2908; void* ctl; Pair10b978 pair; s32 kind; s32 pad; u32 f2932;
    u32 f2936; u32 flags; u8 pad2[3120 - 2944]; u8 m3120[8]; u8 m3128[40]; u32 f3168; u32 f3172;
    u8 pad3[3280 - 3176]; s32 f3280; u32 f3284[7]; u8 pad4[3324 - 3312]; u32 f3324;
};
extern u8 kn_friend_vtable[];
extern s32 D_00341800[];
extern const Pair10b978 k_friend_normal_exec_pmf;
extern const Pair10b978 k_friend_stitch_exec_pmf;
extern const Pair10b978 D_0036a450;
void YS__FRIEND__ctor_base__10b978(Pl10b978*) asm("YS__FRIEND__ctor_base");
void func_00190128__10b978(void*) asm("func_00190128");
void func_0017bf40__10b978(void*) asm("YS__COMMAND__clear");
void kn_friend_clear_action_history__10b978(Pl10b978*) asm("kn_friend_clear_action_history");
Pl10b978* func_0017df58__10b978(s32) asm("func_0017df58");
s32 func_0016a070__10b978(Pl10b978*) asm("func_0016a070");
void* func_001050d8__10b978(u32) asm("func_001050d8");
s32 check_2924_lt14__10b978(Pl10b978*) asm("check_2924_lt14");
void kn__FriendPersonality__linkActionParam__10b978(void*) asm("kn__FriendPersonality__linkActionParam");
void kn__Friend__disableFollowEnemy__10b978(Pl10b978*) asm("kn__Friend__disableFollowEnemy");
#define CTL10b978(fn) void fn##__10b978(void*, Pl10b978*, void*) asm(#fn);
CTL10b978(kn__FriendPersonality__FriendPersonality) CTL10b978(kn__Goofy__Goofy) CTL10b978(kn__Donald__Donald) CTL10b978(kn__Beast__Beast_2)
CTL10b978(kn__Sparrow__Sparrow_2) CTL10b978(kn__Mulan__Mulan) CTL10b978(kn__Aladdin__Aladdin_2) CTL10b978(kn__Auron__Auron_2)
CTL10b978(kn__Riku__Riku) CTL10b978(kn__Simba__Simba_2) CTL10b978(kn__Tron__Tron_2) CTL10b978(kn__Genie__Genie)
CTL10b978(kn__Stitch__Stitch) CTL10b978(kn__ChickenLittle__ChickenLittle) CTL10b978(kn__Tink__Tink_2) CTL10b978(kn__Peterpan__Peterpan)
CTL10b978(kn__Pin__Pin_2) CTL10b978(kn__Jack__Jack_2)
static inline void* Tab10b978(s32 k) { return (u8*)D_00341800 + D_00341800[k]; }
#define NEW10b978(sz, fn) { void* c = func_001050d8__10b978(sz); fn##__10b978(c, p, Tab10b978(p->kind)); p->ctl = c; }
static inline void CtorM10b978(u8* m) { func_00190128__10b978(m + 8); func_0017bf40__10b978(m); }
void kn__Friend__Friend_2(Pl10b978* p);  // 0x0010b978: definition moved into src/anon/unit_0010b978.cpp

// --------------------
// Player constructor body: sets up state, then creates the per-character controller.
struct Pair10c078 { u32 a; u32 b; };
struct Mdl10c078 { u8 pad[78]; u16 id; };
struct Pl10c078 {
    u32 vt; u32 f4; Mdl10c078* mdl; u8 pad0[2748 - 12]; u32 flags2; u8 pad1[2896 - 2752];
    s32 f2896; u32 f2900; u32 f2904; u32 f2908; void* ctl; Pair10c078 pair; s32 kind; s32 pad; u32 f2932;
    u32 f2936; u32 flags; u8 pad2[3120 - 2944]; u8 m3120[8]; u8 m3128[40]; u32 f3168; u32 f3172;
    u8 pad3[3280 - 3176]; s32 f3280; u32 f3284[7]; u8 pad4[3324 - 3312]; u32 f3324;
};
extern u8 kn_friend_vtable[];
extern s32 D_00341800[];
extern const Pair10c078 D_0036a440_x11763 asm("k_friend_normal_exec_pmf");
extern const Pair10c078 D_0036a448_x11764 asm("k_friend_stitch_exec_pmf");
extern const Pair10c078 D_0036a450_x11765 asm("D_0036a450");
void YS__FRIEND__ctor_base__10c078(Pl10c078*) asm("YS__FRIEND__ctor_base");
void func_00190128__10c078(void*) asm("func_00190128");
void func_0017bf40__10c078(void*) asm("YS__COMMAND__clear");
void kn_friend_clear_action_history__10c078(Pl10c078*) asm("kn_friend_clear_action_history");
Pl10c078* func_0017df58__10c078(s32) asm("func_0017df58");
s32 func_0016a070__10c078(Pl10c078*) asm("func_0016a070");
void* func_001050d8__10c078(u32) asm("func_001050d8");
s32 check_2924_lt14__10c078(Pl10c078*) asm("check_2924_lt14");
void kn__FriendPersonality__linkActionParam__10c078(void*) asm("kn__FriendPersonality__linkActionParam");
void kn__Friend__disableFollowEnemy__10c078(Pl10c078*) asm("kn__Friend__disableFollowEnemy");
#define CTL10c078(fn) void fn##__10c078(void*, Pl10c078*, void*) asm(#fn);
CTL10c078(kn__FriendPersonality__FriendPersonality) CTL10c078(kn__Goofy__Goofy) CTL10c078(kn__Donald__Donald) CTL10c078(kn__Beast__Beast_2)
CTL10c078(kn__Sparrow__Sparrow_2) CTL10c078(kn__Mulan__Mulan) CTL10c078(kn__Aladdin__Aladdin_2) CTL10c078(kn__Auron__Auron_2)
CTL10c078(kn__Riku__Riku) CTL10c078(kn__Simba__Simba_2) CTL10c078(kn__Tron__Tron_2) CTL10c078(kn__Genie__Genie)
CTL10c078(kn__Stitch__Stitch) CTL10c078(kn__ChickenLittle__ChickenLittle) CTL10c078(kn__Tink__Tink_2) CTL10c078(kn__Peterpan__Peterpan)
CTL10c078(kn__Pin__Pin_2) CTL10c078(kn__Jack__Jack_2)
static inline void* Tab10c078(s32 k) { return (u8*)D_00341800 + D_00341800[k]; }
#define NEW10c078(sz, fn) { void* c = func_001050d8__10c078(sz); fn##__10c078(c, p, Tab10c078(p->kind)); p->ctl = c; }
static inline void CtorM10c078(u8* m) { func_00190128__10c078(m + 8); func_0017bf40__10c078(m); }
void kn__Friend__Friend(Pl10c078* p);  // 0x0010c078: definition moved into src/anon/unit_0010b978.cpp

// --------------------
// newlib _malloc_r (dlmalloc 2.6.x mALLOc; EE: 64-bit long, MALLOC_ALIGN 16).
typedef struct MChunk2fd680 MChunk2fd680;
struct MChunk2fd680 { u32 prev_size; u32 size; MChunk2fd680* fd; MChunk2fd680* bk; };
typedef MChunk2fd680* mchunkptr2fd680;
extern u8 D_00365c50[];
void func_002fded8__2fd680(void*) asm("__malloc_lock");
void func_002fdf30__2fd680(void*) asm("__malloc_unlock");
void malloc_extend_top(void*, u32);
#define M_SIZE_SZ 4
#define M_ALIGN_MASK 15
#define M_MINSIZE 16
#define M_PREV_INUSE 1
#define M_SIZE_BITS 3
#define M_MAX_SMALLBIN 63
#define M_MAX_SMALLBIN_SIZE 512
#define M_SMALLBIN_WIDTH 8
#define M_BINBLOCKWIDTH 4
#define bin_at(i) ((mchunkptr2fd680)(D_00365c50 + 8 * (i)))
#define next_bin(b) ((mchunkptr2fd680)((char*)(b) + 8))
#define prev_bin(b) ((mchunkptr2fd680)((char*)(b) - 8))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define chunksize(p) ((p)->size & ~(M_SIZE_BITS))
#define chunk2mem(p) ((void*)((char*)(p) + 2 * M_SIZE_SZ))
#define chunk_at_offset(p, s) ((mchunkptr2fd680)(((char*)(p)) + (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr2fd680)((char*)(p) + (s)))->prev_size = (s))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr2fd680)(((char*)(p)) + (s)))->size |= M_PREV_INUSE)
#define request2size(req) (((long)((req) + (M_SIZE_SZ + M_ALIGN_MASK)) < (long)(M_MINSIZE + M_ALIGN_MASK)) ? M_MINSIZE : \
    (((req) + (M_SIZE_SZ + M_ALIGN_MASK)) & ~(M_ALIGN_MASK)))
#define is_small_request(nb) (nb < M_MAX_SMALLBIN_SIZE - M_SMALLBIN_WIDTH)
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define bin_index(sz) \
(((((unsigned long)(sz)) >> 9) ==    0) ?       (((unsigned long)(sz)) >>  3): \
 ((((unsigned long)(sz)) >> 9) <=    4) ?  56 + (((unsigned long)(sz)) >>  6): \
 ((((unsigned long)(sz)) >> 9) <=   20) ?  91 + (((unsigned long)(sz)) >>  9): \
 ((((unsigned long)(sz)) >> 9) <=   84) ? 110 + (((unsigned long)(sz)) >> 12): \
 ((((unsigned long)(sz)) >> 9) <=  340) ? 119 + (((unsigned long)(sz)) >> 15): \
 ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18): \
                                          126)
#define idx2binblock(ix) ((unsigned long)1 << (ix / M_BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define unlink(P, BK, FD) { BK = P->bk; FD = P->fd; FD->bk = BK; BK->fd = FD; }
#define link_last_remainder(P) { last_remainder->fd = last_remainder->bk = P; P->fd = P->bk = last_remainder; }
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define long_sub_size_t(x, y) (((x) < (y)) ? -(long)((y) - (x)) : (long)((x) - (y)))
#define frontlink(P, S, IDX, BK, FD) \
{ \
  if (S < M_MAX_SMALLBIN_SIZE) \
  { \
    IDX = smallbin_index(S); \
    mark_binblock(IDX); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
  else \
  { \
    IDX = bin_index(S); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    if (FD == BK) mark_binblock(IDX); \
    else \
    { \
      while (FD != BK && S < chunksize(FD)) FD = FD->fd; \
      BK = FD->bk; \
    } \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
}
void* _malloc_r(void* reent_ptr, u32 bytes) asm("_Z9_malloc_rjjjj");
void* _malloc_r(void* reent_ptr, u32 bytes);  // 0x002fd680: definition moved into src/newlib/libc/mallocr.c
#undef M_SIZE_SZ
#undef M_ALIGN_MASK
#undef M_MINSIZE
#undef M_PREV_INUSE
#undef M_SIZE_BITS
#undef M_MAX_SMALLBIN
#undef M_MAX_SMALLBIN_SIZE
#undef M_SMALLBIN_WIDTH
#undef M_BINBLOCKWIDTH
#undef bin_at
#undef next_bin
#undef prev_bin
#undef first
#undef last
#undef top
#undef last_remainder
#undef binblocks
#undef chunksize
#undef chunk2mem
#undef chunk_at_offset
#undef set_head
#undef set_foot
#undef set_inuse_bit_at_offset
#undef request2size
#undef is_small_request
#undef smallbin_index
#undef bin_index
#undef idx2binblock
#undef mark_binblock
#undef unlink
#undef link_last_remainder
#undef clear_last_remainder
#undef long_sub_size_t
#undef frontlink

// --------------------
// Copy a context block field by field using a lazily built table of field sizes.
struct Ctx318290 { void* fld[177]; u8 pad[708 - 177 * 4]; s32 f708; u8 pad2[24]; s64 f736; };
extern u8 D_01e4c7b8_x12158[176] asm("D_01e4c7b8");
extern u8 D_01e4c7b9;
extern u8 D_01e4c7ba;
extern u8 D_01e4c7bb;
extern u8 D_01e4c7bc;
extern u8 D_01e4c7bd;
extern u8 D_01e4c7be;
extern u8 D_01e4c7bf;
extern u8 D_01e4c7c0;
extern u8 D_01e4c7c1;
extern u8 D_01e4c7c2;
extern u8 D_01e4c7c3;
extern u8 D_01e4c7c4;
extern u8 D_01e4c7c5;
extern u8 D_01e4c7c6;
extern u8 D_01e4c7c7;
extern u8 D_01e4c7c8;
extern u8 D_01e4c7c9;
extern u8 D_01e4c7ca;
extern u8 D_01e4c7cb;
extern u8 D_01e4c7cc;
extern u8 D_01e4c7cd;
extern u8 D_01e4c7ce;
extern u8 D_01e4c7cf;
extern u8 D_01e4c7d0;
extern u8 D_01e4c7d1;
extern u8 D_01e4c7d2;
extern u8 D_01e4c7d3;
extern u8 D_01e4c7d4;
extern u8 D_01e4c7d5;
extern u8 D_01e4c7d6;
extern u8 D_01e4c7d7;
extern u8 D_01e4c7d8;
extern u8 D_01e4c7d9;
extern u8 D_01e4c7da;
extern u8 D_01e4c7db;
extern u8 D_01e4c7dc;
extern u8 D_01e4c7dd;
extern u8 D_01e4c7de;
extern u8 D_01e4c7df;
extern u8 D_01e4c7e0;
extern u8 D_01e4c7e1;
extern u8 D_01e4c7e2;
extern u8 D_01e4c7e3;
extern u8 D_01e4c7e4;
extern u8 D_01e4c7e5;
extern u8 D_01e4c7e6;
extern u8 D_01e4c7e7;
extern u8 D_01e4c7e8;
extern u8 D_01e4c7e9;
extern u8 D_01e4c7ea;
extern u8 D_01e4c7eb;
extern u8 D_01e4c7ec;
extern u8 D_01e4c7ed;
extern u8 D_01e4c7ee;
extern u8 D_01e4c7ef;
extern u8 D_01e4c7f0;
extern u8 D_01e4c7f1;
extern u8 D_01e4c7f2;
extern u8 D_01e4c7f3;
extern u8 D_01e4c7f4;
extern u8 D_01e4c7f5;
extern u8 D_01e4c7f6;
extern u8 D_01e4c7f7;
extern u8 D_01e4c7f8;
extern u8 D_01e4c7f9;
extern u8 D_01e4c7fa;
extern u8 D_01e4c7fb;
extern u8 D_01e4c7fc;
extern u8 D_01e4c7fd;
extern u8 D_01e4c7fe;
extern u8 D_01e4c7ff;
extern u8 D_01e4c800;
extern u8 D_01e4c801;
extern u8 D_01e4c802;
extern u8 D_01e4c803;
extern u8 D_01e4c804;
extern u8 D_01e4c805;
extern u8 D_01e4c806;
extern u8 D_01e4c807;
extern u8 D_01e4c808;
extern u8 D_01e4c809;
extern u8 D_01e4c80a;
extern u8 D_01e4c80b;
extern u8 D_01e4c80c;
extern u8 D_01e4c80d;
extern u8 D_01e4c80e;
extern u8 D_01e4c80f;
extern u8 D_01e4c810;
extern u8 D_01e4c811;
extern u8 D_01e4c812;
extern u8 D_01e4c813;
extern u8 D_01e4c814;
extern u8 D_01e4c815;
extern u8 D_01e4c816;
extern u8 D_01e4c817;
extern u8 D_01e4c818;
extern u8 D_01e4c819;
extern u8 D_01e4c81a;
extern u8 D_01e4c81b;
extern u8 D_01e4c81c;
extern u8 D_01e4c81d;
extern u8 D_01e4c81e;
extern u8 D_01e4c81f;
extern u8 D_01e4c820;
extern u8 D_01e4c821;
extern u8 D_01e4c822;
extern u8 D_01e4c823;
extern u8 D_01e4c824;
extern u8 D_01e4c825;
extern u8 D_01e4c826;
extern u8 D_01e4c827;
extern u8 D_01e4c828;
extern u8 D_01e4c829;
extern u8 D_01e4c82a;
extern u8 D_01e4c82b;
extern u8 D_01e4c82c;
extern u8 D_01e4c82d;
extern u8 D_01e4c82e;
extern u8 D_01e4c82f;
extern u8 D_01e4c830;
extern u8 D_01e4c831;
extern u8 D_01e4c832;
extern u8 D_01e4c833;
extern u8 D_01e4c834;
extern u8 D_01e4c835;
extern u8 D_01e4c836;
extern u8 D_01e4c837;
extern u8 D_01e4c838;
extern u8 D_01e4c839;
extern u8 D_01e4c83a;
extern u8 D_01e4c83b;
extern u8 D_01e4c83c;
extern u8 D_01e4c83d;
extern u8 D_01e4c83e;
extern u8 D_01e4c83f;
extern u8 D_01e4c840;
extern u8 D_01e4c841;
extern u8 D_01e4c842;
extern u8 D_01e4c843;
extern u8 D_01e4c844;
extern u8 D_01e4c845;
extern u8 D_01e4c846;
extern u8 D_01e4c847;
extern u8 D_01e4c848;
extern u8 D_01e4c849;
extern u8 D_01e4c84a;
extern u8 D_01e4c84b;
extern u8 D_01e4c84c;
extern u8 D_01e4c84d;
extern u8 D_01e4c84e;
extern u8 D_01e4c84f;
extern u8 D_01e4c850;
extern u8 D_01e4c851;
extern u8 D_01e4c852;
extern u8 D_01e4c853;
extern u8 D_01e4c854;
extern u8 D_01e4c855;
extern u8 D_01e4c856;
extern u8 D_01e4c857;
extern u8 D_01e4c858;
extern u8 D_01e4c859;
extern u8 D_01e4c85a;
extern u8 D_01e4c85b;
extern u8 D_01e4c85c;
extern u8 D_01e4c85d;
extern u8 D_01e4c85e;
extern u8 D_01e4c85f;
extern u8 D_01e4c860;
extern u8 D_01e4c861;
extern u8 D_01e4c862;
extern u8 D_01e4c863;
extern u8 D_01e4c864;
extern u8 D_01e4c865;
extern u8 D_01e4c866;
extern u8 D_01e4c867;
extern s32 D_00369d50;
s32 func_0030edb0__318290(void) asm("DIntr");
void func_0030ee00__318290(void) asm("EIntr");
extern u8 D_003191f0[];
void func_002fdd68__318290(void*, void*, u32) asm("memcpy");
s64 uw_install_context_1(Ctx318290* dst, Ctx318290* src);  // 0x00318290: definition moved into src/libgcc/unwind-dw2.c

// --------------------
// libgcc unwind-dw2.c execute_stack_op (early GCC 3.x version: DW_OP_swap/shl/shr/shra/xor
// are missing from the outer case list, and results are pushed with stack[++stack_elt]).
typedef u64 UWord3172f0;
typedef s64 USword3172f0;
struct UCtx3172f0 { void* reg[1]; };
union Unal3172f0 {
    void* p;
    unsigned u2 __attribute__((mode(HI)));
    unsigned u4 __attribute__((mode(SI)));
    unsigned u8 __attribute__((mode(DI)));
    signed s2 __attribute__((mode(HI)));
    signed s4 __attribute__((mode(SI)));
    signed s8 __attribute__((mode(DI)));
} __attribute__((packed));
static inline void* read_pointer3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->p; }
static inline int read_1u3172f0(const void* p) { return *(const unsigned char*)p; }
static inline int read_1s3172f0(const void* p) { return *(const signed char*)p; }
static inline int read_2u3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->u2; }
static inline int read_2s3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->s2; }
static inline unsigned int read_4u3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->u4; }
static inline int read_4s3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->s4; }
static inline unsigned long read_8u3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->u8; }
static inline unsigned long read_8s3172f0(const void* p) { const Unal3172f0* up = (const Unal3172f0*)p; return up->s8; }
const unsigned char* read_uleb128__3172f0(const unsigned char*, UWord3172f0*) asm("read_uleb128");
const unsigned char* read_sleb128__3172f0(const unsigned char*, USword3172f0*) asm("read_sleb128");
void abort__3172f0(void) asm("abort") __attribute__((noreturn));
s64 libgcc_divdi3(s64, s64);
s64 __moddi3(s64, s64);
#define read_uleb128 read_uleb128__3172f0
#define read_sleb128 read_sleb128__3172f0
#define abort abort__3172f0
static inline UWord3172f0 GetGR3172f0(UCtx3172f0* context, int index) { return *(UWord3172f0*)context->reg[index]; }
UWord3172f0 execute_stack_op(const unsigned char* op_ptr, const unsigned char* op_end, UCtx3172f0* context, UWord3172f0 initial);  // 0x003172f0: definition moved into src/libgcc/unwind-dw2.c
#undef read_uleb128
#undef read_sleb128
#undef abort

// --------------------
// libgcc unwind-dw2.c execute_cfa_program (GCC 3.2).
typedef u64 UWord317868;
typedef s64 USword317868;
struct RegInfo317868 {
    struct {
        union { UWord317868 reg; USword317868 offset; const unsigned char* exp; } loc;
        int how;
    } reg[177];
    RegInfo317868* prev;
};
struct FState317868 {
    RegInfo317868 regs;
    USword317868 cfa_offset;
    UWord317868 cfa_reg;
    const unsigned char* cfa_exp;
    int cfa_how;
    void* pc;
    void* personality;
    USword317868 data_align;
    UWord317868 code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void* eh_ptr;
};
struct UCtx317868 { void* reg[178]; void* ra; u8 pad[20]; UWord317868 args_size; };
union Unal317868 {
    void* p;
    unsigned u2 __attribute__((mode(HI)));
    unsigned u4 __attribute__((mode(SI)));
} __attribute__((packed));
static inline int read_1u317868(const void* p) { return *(const unsigned char*)p; }
static inline int read_2u317868(const void* p) { const Unal317868* up = (const Unal317868*)p; return up->u2; }
static inline unsigned int read_4u317868(const void* p) { const Unal317868* up = (const Unal317868*)p; return up->u4; }
const unsigned char* read_uleb128(const unsigned char*, UWord317868*);
const unsigned char* read_sleb128(const unsigned char*, USword317868*);
u32 base_of_encoded_value(unsigned char, UCtx317868*);
const unsigned char* read_encoded_value_with_base(unsigned char, u32, const unsigned char*, u32*);
void abort__317868(void) asm("abort") __attribute__((noreturn));
static inline const unsigned char* read_encoded_value317868(UCtx317868* context, unsigned char encoding,
                                                            const unsigned char* p, u32* val)
{
    return read_encoded_value_with_base(encoding, base_of_encoded_value(encoding, context), p, val);
}
#define read_uleb128 read_uleb128
#define read_sleb128 read_sleb128
#define abort abort__317868
void execute_cfa_program(const unsigned char* insn_ptr, const unsigned char* insn_end, UCtx317868* context, FState317868* fs);  // 0x00317868: definition moved into src/libgcc/unwind-dw2.c
#undef read_uleb128
#undef read_sleb128
#undef abort

// --------------------
// newlib (BSD) __sfvwrite: write a uio scatter list to a stdio stream.
struct Siov3032d0 { const char* iov_base; u32 iov_len; };
struct Suio3032d0 { Siov3032d0* uio_iov; s32 uio_iovcnt; s32 uio_resid; };
struct Sbuf3032d0 { u8* _base; s32 _size; };
struct File3032d0 {
    u8* _p; s32 _r; s32 _w; s16 _flags; s16 _file; Sbuf3032d0 _bf; s32 _lbfsize;
    void* _cookie; s32 (*_read)(void*, char*, s32); s32 (*_write)(void*, const char*, s32);
};
s32 __swsetup(File3032d0*);
s32 fflush(File3032d0*);
void* memmove(void*, const void*, u32);
void* memchr(const void*, s32, u32);
s32 __sfvwrite(File3032d0* fp, Suio3032d0* uio);  // 0x003032d0: definition moved into src/newlib/libc/fvwrite.c

// --------------------
// fdlibm/newlib __ieee754_rem_pio2f, EE build (_FLT_LARGEST_EXPONENT_IS_NORMAL: no inf/NaN case).
// npio2_hw is rem_pio2f_npio2_hw, two_over_pi is rem_pio2f_two_over_pi.
extern const s32 rem_pio2f_npio2_hw[];
extern const s32 rem_pio2f_two_over_pi[];
typedef union { f32 value; u32 word; } FloatShapeRp;
#define GET_FLOAT_WORD_RP(i, d) do { FloatShapeRp gf_u; gf_u.value = (d); (i) = gf_u.word; } while (0)
#define SET_FLOAT_WORD_RP(d, i) do { FloatShapeRp sf_u; sf_u.word = (i); (d) = sf_u.value; } while (0)
static const f32 zero_rp = 0.0f, half_rp = 5.0000000000e-01f, two8_rp = 2.5600000000e+02f,
    invpio2_rp = 6.3661980629e-01f,
    pio2_1_rp = 1.5707855225e+00f, pio2_1t_rp = 1.0804333214764483e-05f,
    pio2_2_rp = 1.0804272278619464e-05f, pio2_2t_rp = 6.0770999344e-11f,
    pio2_3_rp = 6.0770943833e-11f, pio2_3t_rp = 6.123233601181349e-17f;
s32 __ieee754_rem_pio2f(f32 x, f32 *y);  // 0x002fa678: definition moved into src/newlib/libm/ef_rem_pio2.c

// --------------------
// Sort the item list by kind, then by id within each kind; build per-kind groups and page counts.
struct Item2a2ff8 { u8 kind; u8 b1; u8 b2; u8 b3; u16 id; u16 x6; };
struct Grp2a2ff8 { u8 count; u8 pages; u16 pad; Item2a2ff8* first; };
struct Mgr2a2ff8 { Item2a2ff8 items[512]; Grp2a2ff8 grp[15]; s32 num; s32 x4220; s32 total; };
union MgrP2a2ff8 { Mgr2a2ff8* p; u32 u; u8 c; };
extern MgrP2a2ff8 jm_treasure_work;
#define G2a2ff8 jm_treasure_work.p
s32 menu_mode_is_7_or_26(void);
s32 Tz__JmTreasure__isNoneTreasureWorld(s32 i);
s32 func_002954e0(s32 i);
void Tz__JmTreasure__SortList(void);  // 0x002a2ff8: definition moved into src/anon/unit_002a1d38.cpp

// --------------------
// Assign ring slots to the requested ids that are not already resident.
union Ent292b40 { s16 v; u8 c; };
union Slot292b40 { u32 w; struct { u16 id; u16 slot; } h; };
struct Res292b40 { s32 id; s32 used; s32 pad[2]; };
union U0035f4bc { s32 v; u8 c; };
extern U0035f4bc unit_load_cache_count;
union U0035f4d0 { s32 v; u8 c; };
extern U0035f4d0 unit_load_queue_max;
union U0035f4d4 { Res292b40* v; u8 c; };
extern U0035f4d4 unit_load_cache;
union U0035f4d8 { s16 v; u8 c; };
extern U0035f4d8 unit_load_cur_slot;
union U0035f4dc { Slot292b40* v; u8 c; };
extern U0035f4dc unit_load_queue;
union U0035f4e0 { s16 v; u8 c; };
extern U0035f4e0 unit_load_queue_count;
s32 Tz__UnitLoad__isLoad(s16 id);
s32 unitload_has_id(s16 id);
void unitload_reset_requests(void);
void Tz__UnitLoad__ReadCallback(void);
void unitload_add_ids(s16* list, s32 n);  // 00292b40: moved to src/anon/unit_00292998.cpp

// --------------------
// Pick the offset position for the given mode (random for unknown modes).
struct Obj1169e8 { u8 pad[1600]; f32 dir; u8 pad2[12]; f32 x; f32 y; f32 z; };
void float_table_lookup_b(Obj1169e8* p, f32* px, f32* py);
void float_table_lookup_a(Obj1169e8* p, f32* px, f32* py);
f32 kn__Friend__getFRand(void);
u32 func_0010f648(s32 n);
void kn__Stitch__calc_move_target(Obj1169e8* p, s32 mode);  // 0x001169e8: definition moved into src/anon/unit_00114a90.cpp

// --------------------
// Sort the slot list by kind, then by the order the ids appear in the 0x13-type entry list.
struct Item279a10 { u16 id; u8 b2; u8 b3; s8 kind; u8 pad[3]; };
struct Mgr279a10 { u8 pad[7]; s8 count; u8 pad2[4]; Item279a10 items[1]; };
struct Ent279a10 { u16 id; u8 type; };
union MgrP279a10 { Mgr279a10* p; u32 u; u8 c; };
extern MgrP279a10 cm_ability_work;
Ent279a10* func_001a8110_x13535(Ent279a10* p) asm("func_001a8110");
void Tz__CmAbility__SortAbilityInfo(void);  // 0x00279a10: definition moved into src/anon/unit_002793b0.cpp

// --------------------
// newlib _free_r (dlmalloc 2.6.x fREe; no mmap; EE: 64-bit long).
typedef struct MChunk302e90 MChunk302e90;
struct MChunk302e90 { u32 prev_size; u32 size; MChunk302e90* fd; MChunk302e90* bk; };
typedef MChunk302e90* mchunkptr302e90;
extern u8 D_00365c50[];
void func_002fded8__302e90(void*) asm("__malloc_lock");
void func_002fdf30__302e90(void*) asm("__malloc_unlock");
#define M_SIZE_SZ 4
#define M_ALIGN_MASK 15
#define M_MINSIZE 16
#define M_PREV_INUSE 1
#define M_SIZE_BITS 3
#define M_MAX_SMALLBIN 63
#define M_MAX_SMALLBIN_SIZE 512
#define M_SMALLBIN_WIDTH 8
#define M_BINBLOCKWIDTH 4
#define bin_at(i) ((mchunkptr302e90)(D_00365c50 + 8 * (i)))
#define next_bin(b) ((mchunkptr302e90)((char*)(b) + 8))
#define prev_bin(b) ((mchunkptr302e90)((char*)(b) - 8))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define chunksize(p) ((p)->size & ~(M_SIZE_BITS))
#define chunk2mem(p) ((void*)((char*)(p) + 2 * M_SIZE_SZ))
#define chunk_at_offset(p, s) ((mchunkptr302e90)(((char*)(p)) + (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr302e90)((char*)(p) + (s)))->prev_size = (s))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr302e90)(((char*)(p)) + (s)))->size |= M_PREV_INUSE)
#define request2size(req) (((long)((req) + (M_SIZE_SZ + M_ALIGN_MASK)) < (long)(M_MINSIZE + M_ALIGN_MASK)) ? M_MINSIZE : \
    (((req) + (M_SIZE_SZ + M_ALIGN_MASK)) & ~(M_ALIGN_MASK)))
#define is_small_request(nb) (nb < M_MAX_SMALLBIN_SIZE - M_SMALLBIN_WIDTH)
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define bin_index(sz) \
(((((unsigned long)(sz)) >> 9) ==    0) ?       (((unsigned long)(sz)) >>  3): \
 ((((unsigned long)(sz)) >> 9) <=    4) ?  56 + (((unsigned long)(sz)) >>  6): \
 ((((unsigned long)(sz)) >> 9) <=   20) ?  91 + (((unsigned long)(sz)) >>  9): \
 ((((unsigned long)(sz)) >> 9) <=   84) ? 110 + (((unsigned long)(sz)) >> 12): \
 ((((unsigned long)(sz)) >> 9) <=  340) ? 119 + (((unsigned long)(sz)) >> 15): \
 ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18): \
                                          126)
#define idx2binblock(ix) ((unsigned long)1 << (ix / M_BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define unlink(P, BK, FD) { BK = P->bk; FD = P->fd; FD->bk = BK; BK->fd = FD; }
#define link_last_remainder(P) { last_remainder->fd = last_remainder->bk = P; P->fd = P->bk = last_remainder; }
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define long_sub_size_t(x, y) (((x) < (y)) ? -(long)((y) - (x)) : (long)((x) - (y)))
#define frontlink(P, S, IDX, BK, FD) \
{ \
  if (S < M_MAX_SMALLBIN_SIZE) \
  { \
    IDX = smallbin_index(S); \
    mark_binblock(IDX); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
  else \
  { \
    IDX = bin_index(S); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    if (FD == BK) mark_binblock(IDX); \
    else \
    { \
      while (FD != BK && S < chunksize(FD)) FD = FD->fd; \
      BK = FD->bk; \
    } \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
}
extern u64 __malloc_trim_threshold;
extern u64 __malloc_top_pad;
s32 func_00303170__302e90(void*, u32) asm("_malloc_trim_r");
#define trim_threshold __malloc_trim_threshold
#define top_pad __malloc_top_pad
void _free_r(void* reent_ptr, void* mem) asm("_Z7_free_rjjjj");
void _free_r(void* reent_ptr, void* mem);  // 0x00302e90: definition moved into src/newlib/libc/freer.c
#undef trim_threshold
#undef top_pad
#undef M_SIZE_SZ
#undef M_ALIGN_MASK
#undef M_MINSIZE
#undef M_PREV_INUSE
#undef M_SIZE_BITS
#undef M_MAX_SMALLBIN
#undef M_MAX_SMALLBIN_SIZE
#undef M_SMALLBIN_WIDTH
#undef M_BINBLOCKWIDTH
#undef bin_at
#undef next_bin
#undef prev_bin
#undef first
#undef last
#undef top
#undef last_remainder
#undef binblocks
#undef chunksize
#undef chunk2mem
#undef chunk_at_offset
#undef set_head
#undef set_foot
#undef set_inuse_bit_at_offset
#undef request2size
#undef is_small_request
#undef smallbin_index
#undef bin_index
#undef idx2binblock
#undef mark_binblock
#undef unlink
#undef link_last_remainder
#undef clear_last_remainder
#undef long_sub_size_t
#undef frontlink

// --------------------
// libgcc unwind.inc _Unwind_RaiseException (GCC 3.2).
typedef u64 UWord3189e0;
typedef s64 USword3189e0;
struct RegInfo3189e0 {
    struct {
        union { UWord3189e0 reg; USword3189e0 offset; const unsigned char* exp; } loc;
        int how;
    } reg[177];
    RegInfo3189e0* prev;
};
struct UCtx3189e0;
struct UExc3189e0;
typedef int (*UPers3189e0)(int, int, u64, UExc3189e0*, UCtx3189e0*);
struct FState3189e0 {
    RegInfo3189e0 regs;
    USword3189e0 cfa_offset;
    UWord3189e0 cfa_reg;
    const unsigned char* cfa_exp;
    int cfa_how;
    void* pc;
    UPers3189e0 personality;
    USword3189e0 data_align;
    UWord3189e0 code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void* eh_ptr;
};
struct UBases3189e0 { void* tbase; void* dbase; void* func; };
struct UCtx3189e0 {
    void* reg[177];
    void* cfa;
    void* ra;
    void* lsda;
    UBases3189e0 bases;
    UWord3189e0 args_size;
};
struct UExc3189e0 { u64 exception_class; void (*cleanup)(int, UExc3189e0*); UWord3189e0 private_1; UWord3189e0 private_2; };
int func_00317d80_x13824(UCtx3189e0* context, FState3189e0* fs) asm("uw_frame_state_for");
void uw_update_context(UCtx3189e0* context, FState3189e0* fs);
void uw_init_context_1(UCtx3189e0* context, void* outer_cfa, void* outer_ra);
int _Unwind_RaiseException_Phase2(UExc3189e0* exc, UCtx3189e0* context);
long uw_install_context_1__3189e0(UCtx3189e0* current, UCtx3189e0* target) asm("uw_install_context_1");
static inline u32 uw_identify_context3189e0 (UCtx3189e0 *context) { return (u32)context->ra; }
int _Unwind_RaiseException(UExc3189e0* exc);  // 0x003189e0: definition moved into src/libgcc/unwind-dw2.c

// --------------------
// 4x4 matrix copy: hand-written lq/sq through t0-t3 (as in the original).
#define MCOPY10abf0(d, s) asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t" \
    "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)" : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory")
struct Mtx10abf0 {
    f32 m[16];
    Mtx10abf0& operator=(const Mtx10abf0& o) {
        if (this != &o) MCOPY10abf0(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
struct Blk10abf0 { u32 flags; u32 f4; u64 q[6]; };
union BlkU10abf0 { Blk10abf0 b; u8 c; };
union LP10abf0 { u32* p; u8 c; };
union Id10abf0 { s16 v; u8 c; };
union IP10abf0 { Id10abf0* p; u8 c; };
struct Ent10abf0 {
    LP10abf0 list;
    union { void* p; u8 c; } key;
    IP10abf0 ids;
    u32 pad12;
    Blk10abf0 blk;
    u8 pad72[8];
    Mtx10abf0 m1;
    Mtx10abf0 m2;
    Mtx10abf0 m3;
    u32 f272;
    u8 pad276[12];
};
extern u32 D_0033cc68_x13907 asm("kn_vu1draw_shadow_queue_count");
extern Ent10abf0* D_0033cc70_x13908 asm("kn_vu1draw_shadow_queue");
void* draw_bump_alloc(u32 size);
void model_draw_add_block(void* key, Mtx10abf0* m1, BlkU10abf0* blk, Id10abf0* ids, Mtx10abf0* m2, Mtx10abf0* m3, u32* list, u32 v);  // 0010abf0: moved to src/anon/unit_0010a918.cpp

// --------------------
// Quantise six floats to s16 with the per-mode bias/scale tables.
extern f32 aabbox_quantize_bias[];
extern f32 aabbox_quantize_scale[];
#define Q144e50(f) do { \
    if (!(-32768.0f < (f))) { \
        (f) = ((f) < -32767.0f) ? -32767.0f : ((32767.0f < (f)) ? 32767.0f : (f)); \
    } \
} while (0)
#define R144e50(f) do { \
    if (!((f) < 32768.0f)) { \
        (f) = ((f) < -32767.0f) ? -32767.0f : ((32767.0f < (f)) ? 32767.0f : (f)); \
    } \
} while (0)
union O144e50 { s16 v; u8 c; };
void aabbox_quantize(O144e50* out, f32* in, s32 mode);  // 0x00144e50: definition moved into src/anon/unit_00144450.cpp

// --------------------
// Effect particle: integrate motion, apply the per-frame delta, then emit its sprite.
struct Gs1f7398 { u8 pad[16]; u8* ent; u8 pad2[148]; u64 st; };
struct Idx1f7398 { s32 f0; s32 f4; s32 f8; };
struct Ctx1f7398 { u8 pad[12]; Idx1f7398* idx; };
struct Mot1f7398 { f32 x, vx, ax, pad; f32 y, vy, ay, z, vz, az; };
struct Req1f7398 {
    s32 id; s32 tex; f32 dx, dvx, dax; s32 sx; s32 sy; u8 frame; u8 pad29[3];
    f32 dy, dvy, day, dz, dvz, daz; u8 f56;
};
struct Tex1f7398 { u8 pad[16]; u32 bits; u8 pad2[16]; };
extern s32 ppp_stop;
extern Gs1f7398* D_01d9e6e0_x13984 asm("ppp_part_mng");
extern Gs1f7398* ppp_data_header;
extern u8* ppp_model_packet_last;
union IdU1f7398 { s32 v; u8 c; };
union TagU1f7398 { u64 v; u8 c; };
union PkU1f7398 { u8* p; u8 c; };
void sceGsSetDefLoadImage(u8* p, u32 a, s32 b, u32 c, s32 d, s32 e, s32 f, s32 g);
void clut256_fill_gradient(s32 a, s32 b, u8* p, f32 x);
void dma_pri_list_add(u8* p, s32 a, s32 b, s32 c);
void ppp_draw_model_with_flags(s32 tex, u8* pos, u32 frame, s32 y, s32 z, s32 a, s32 b);
void pppKeMdlTfdUvDraw(u8* o, Req1f7398* r, Ctx1f7398* c);  // 0x001f7398: definition moved into src/anon/unit_001f7010.cpp

// --------------------
// Effect particle: integrate motion, apply the per-frame delta, then emit its sprite.
struct Gs1f7878 { u8 pad[16]; u8* ent; u8 pad2[148]; u64 st; };
struct Idx1f7878 { s32 f0; s32 f4; s32 f8; };
struct Ctx1f7878 { u8 pad[12]; Idx1f7878* idx; };
struct Mot1f7878 { f32 x, vx, ax, pad; f32 y, vy, ay, z, vz, az; };
struct Req1f7878 {
    s32 id; s32 tex; f32 dx, dvx, dax; s32 sx; s32 sy; u8 frame; u8 pad29[3];
    f32 dy, dvy, day, dz, dvz, daz; u8 f56;
};
struct Tex1f7878 { u8 pad[16]; u32 bits; u8 pad2[16]; };
extern s32 ppp_stop;
extern Gs1f7878* D_01d9e6e0_x14045 asm("ppp_part_mng");
extern Gs1f7878* D_01d9e6e4_x14046 asm("ppp_data_header");
extern u8* ppp_model_packet_last;
union IdU1f7878 { s32 v; u8 c; };
union TagU1f7878 { u64 v; u8 c; };
union PkU1f7878 { u8* p; u8 c; };
void sceGsSetDefLoadImage(u8* p, u32 a, s32 b, u32 c, s32 d, s32 e, s32 f, s32 g);
void clut256_fill_gradient(s32 a, s32 b, u8* p, f32 x);
void dma_pri_list_add(u8* p, s32 a, s32 b, s32 c);
void ppp_draw_model_with_flags(s32 tex, u8* pos, u32 frame, s32 y, s32 z, s32 a, s32 b);
void pppKeMdlTfdUv2Draw(u8* o, Req1f7878* r, Ctx1f7878* c);  // 0x001f7878: definition moved into src/anon/unit_001f7010.cpp

// --------------------
// Effect particle: integrate motion, apply the per-frame delta, then emit its sprite.
struct Gs1fe398 { u8 pad[16]; u8* ent; u8 pad2[148]; u64 st; };
struct Idx1fe398 { s32 f0; s32 f4; s32 f8; s32 f12; };
struct Ctx1fe398 { u8 pad[12]; Idx1fe398* idx; };
struct Mot1fe398 { f32 x, vx, ax, pad; f32 y, vy, ay, z, vz, az; };
struct Req1fe398 {
    s32 id; s32 tex; f32 dx, dvx, dax; s32 sx; s32 sy; u8 frame; u8 pad29[3];
    f32 dy, dvy, day, dz, dvz, daz; u8 b56, b57, b58, b59, b60;
};
struct Tex1fe398 { u8 pad[16]; u32 bits; u8 pad2[16]; };
extern s32 ppp_stop;
extern Gs1fe398* D_01d9e6e0_x14106 asm("ppp_part_mng");
extern Gs1fe398* D_01d9e6e4_x14107 asm("ppp_data_header");
extern u8* ppp_model_packet_last;
union IdU1fe398 { s32 v; u8 c; };
union TagU1fe398 { u64 v; u8 c; };
union PkU1fe398 { u8* p; u8 c; };
void sceGsSetDefLoadImage(u8* p, u32 a, s32 b, u32 c, s32 d, s32 e, s32 f, s32 g);
void clut256_fill_gradient(s32 a, s32 b, u8* p, f32 x);
void dma_pri_list_add(u8* p, s32 a, s32 b, s32 c);
void func_00222d40_x14115(s32 tex, u8* pos, u32 frame, s32 y, s32 z, s32 a, u8* b) asm("ppp_draw_model_with_flags");
void pppKeMdlTfdUv3Draw(u8* o, Req1fe398* r, Ctx1fe398* c);  // 0x001fe398: definition moved into src/anon/unit_001fe158.cpp

// --------------------
// newlib malloc_extend_top (dlmalloc 2.6.x; no mmap; EE: 64-bit long).
typedef struct MChunk2fd428 MChunk2fd428;
struct MChunk2fd428 { u32 prev_size; u32 size; MChunk2fd428* fd; MChunk2fd428* bk; };
typedef MChunk2fd428* mchunkptr2fd428;
extern u8 D_00365c50[];
void func_002fded8__2fd428(void*) asm("__malloc_lock");
void func_002fdf30__2fd428(void*) asm("__malloc_unlock");
#define M_SIZE_SZ 4
#define M_ALIGN_MASK 15
#define M_MINSIZE 16
#define M_PREV_INUSE 1
#define M_SIZE_BITS 3
#define M_MAX_SMALLBIN 63
#define M_MAX_SMALLBIN_SIZE 512
#define M_SMALLBIN_WIDTH 8
#define M_BINBLOCKWIDTH 4
#define bin_at(i) ((mchunkptr2fd428)(D_00365c50 + 8 * (i)))
#define next_bin(b) ((mchunkptr2fd428)((char*)(b) + 8))
#define prev_bin(b) ((mchunkptr2fd428)((char*)(b) - 8))
#define first(b) ((b)->fd)
#define last(b) ((b)->bk)
#define top (bin_at(0)->fd)
#define last_remainder (bin_at(1))
#define binblocks (bin_at(0)->size)
#define chunksize(p) ((p)->size & ~(M_SIZE_BITS))
#define chunk2mem(p) ((void*)((char*)(p) + 2 * M_SIZE_SZ))
#define chunk_at_offset(p, s) ((mchunkptr2fd428)(((char*)(p)) + (s)))
#define set_head(p, s) ((p)->size = (s))
#define set_foot(p, s) (((mchunkptr2fd428)((char*)(p) + (s)))->prev_size = (s))
#define set_inuse_bit_at_offset(p, s) (((mchunkptr2fd428)(((char*)(p)) + (s)))->size |= M_PREV_INUSE)
#define request2size(req) (((long)((req) + (M_SIZE_SZ + M_ALIGN_MASK)) < (long)(M_MINSIZE + M_ALIGN_MASK)) ? M_MINSIZE : \
    (((req) + (M_SIZE_SZ + M_ALIGN_MASK)) & ~(M_ALIGN_MASK)))
#define is_small_request(nb) (nb < M_MAX_SMALLBIN_SIZE - M_SMALLBIN_WIDTH)
#define smallbin_index(sz) (((unsigned long)(sz)) >> 3)
#define bin_index(sz) \
(((((unsigned long)(sz)) >> 9) ==    0) ?       (((unsigned long)(sz)) >>  3): \
 ((((unsigned long)(sz)) >> 9) <=    4) ?  56 + (((unsigned long)(sz)) >>  6): \
 ((((unsigned long)(sz)) >> 9) <=   20) ?  91 + (((unsigned long)(sz)) >>  9): \
 ((((unsigned long)(sz)) >> 9) <=   84) ? 110 + (((unsigned long)(sz)) >> 12): \
 ((((unsigned long)(sz)) >> 9) <=  340) ? 119 + (((unsigned long)(sz)) >> 15): \
 ((((unsigned long)(sz)) >> 9) <= 1364) ? 124 + (((unsigned long)(sz)) >> 18): \
                                          126)
#define idx2binblock(ix) ((unsigned long)1 << (ix / M_BINBLOCKWIDTH))
#define mark_binblock(ii) (binblocks |= idx2binblock(ii))
#define unlink(P, BK, FD) { BK = P->bk; FD = P->fd; FD->bk = BK; BK->fd = FD; }
#define link_last_remainder(P) { last_remainder->fd = last_remainder->bk = P; P->fd = P->bk = last_remainder; }
#define clear_last_remainder (last_remainder->fd = last_remainder->bk = last_remainder)
#define long_sub_size_t(x, y) (((x) < (y)) ? -(long)((y) - (x)) : (long)((x) - (y)))
#define frontlink(P, S, IDX, BK, FD) \
{ \
  if (S < M_MAX_SMALLBIN_SIZE) \
  { \
    IDX = smallbin_index(S); \
    mark_binblock(IDX); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
  else \
  { \
    IDX = bin_index(S); \
    BK = bin_at(IDX); \
    FD = BK->fd; \
    if (FD == BK) mark_binblock(IDX); \
    else \
    { \
      while (FD != BK && S < chunksize(FD)) FD = FD->fd; \
      BK = FD->bk; \
    } \
    P->bk = BK; \
    P->fd = FD; \
    FD->bk = BK->fd = P; \
  } \
}
extern u64 __malloc_top_pad;
extern char* __malloc_sbrk_base;
extern u64 __malloc_max_sbrked_mem;
extern u64 __malloc_max_total_mem;
struct mallinfo { int arena, ordblks, smblks, hblks, hblkhd, usmblks, fsmblks, uordblks, fordblks, keepcost; };
extern struct mallinfo __malloc_current_mallinfo;
char* _sbrk_r(void* reent, s32 size);
void _free_r(void* reent_ptr, void* mem) asm("_Z7_free_rjjjj");
#define top_pad __malloc_top_pad
#define sbrk_base __malloc_sbrk_base
#define max_sbrked_mem __malloc_max_sbrked_mem
#define max_total_mem __malloc_max_total_mem
#define sbrked_mem (__malloc_current_mallinfo.arena)
#define initial_top ((mchunkptr2fd428)(bin_at(0)))
void malloc_extend_top(void* reent_ptr, u32 nb);  // 0x002fd428: definition moved into src/newlib/libc/mallocr.c
#undef top_pad
#undef sbrk_base
#undef max_sbrked_mem
#undef max_total_mem
#undef sbrked_mem
#undef initial_top
#undef M_SIZE_SZ
#undef M_ALIGN_MASK
#undef M_MINSIZE
#undef M_PREV_INUSE
#undef M_SIZE_BITS
#undef M_MAX_SMALLBIN
#undef M_MAX_SMALLBIN_SIZE
#undef M_SMALLBIN_WIDTH
#undef M_BINBLOCKWIDTH
#undef bin_at
#undef next_bin
#undef prev_bin
#undef first
#undef last
#undef top
#undef last_remainder
#undef binblocks
#undef chunksize
#undef chunk2mem
#undef chunk_at_offset
#undef set_head
#undef set_foot
#undef set_inuse_bit_at_offset
#undef request2size
#undef is_small_request
#undef smallbin_index
#undef bin_index
#undef idx2binblock
#undef mark_binblock
#undef unlink
#undef link_last_remainder
#undef clear_last_remainder
#undef long_sub_size_t
#undef frontlink

// --------------------
// Fade controller: advance the timer for the current fade state and update the output level.
struct Fade237ae8 {
    u8 pad[68]; f32 speed; f32 time; u8 pad76[4]; s32 state; f32 t; f32 dur; f32 wait;
    s32 dur_init; s32 wait_init; u8 pad104[4]; f32 out;
};
extern f32 dk_vsync_frame_time;
f32 sinf(f32 x);
void YI__SPRITE__Control(Fade237ae8* p);  // 0x00237ae8: definition moved into src/anon/unit_00237068.cpp

// --------------------
// newlib dtoa.c quorem (Pack_32, IEEE_8087).
struct Bigint301708 { Bigint301708* _next; s32 _k, _maxwds, _sign, _wds; u32 _x[1]; };
s32 __mcmp(Bigint301708* a, Bigint301708* b);
#define Storeinc301708(a, b, c) (((unsigned short*)a)[1] = (unsigned short)b, ((unsigned short*)a)[0] = (unsigned short)c, a++)
s32 quorem(Bigint301708* b, Bigint301708* S);  // 0x00301708: definition moved into src/newlib/libc/dtoa.c
#undef Storeinc301708

// --------------------
// libgcc fp-bit.c _fpadd_parts (DFmode; GCC 3.2).
typedef enum { CLASS_SNAN313c58, CLASS_QNAN313c58, CLASS_ZERO313c58, CLASS_NUMBER313c58, CLASS_INFINITY313c58 } fp_class313c58;
struct Fp313c58 {
    u32 fclass;
    unsigned int sign;
    int normal_exp;
    union { u64 ll; u32 l[2]; } fraction;
};
extern const Fp313c58 k_fpbit_thenan_df;
static inline int isnan313c58(Fp313c58* x) { return x->fclass == CLASS_SNAN313c58 || x->fclass == CLASS_QNAN313c58; }
static inline int isinf313c58(Fp313c58* x) { return x->fclass == CLASS_INFINITY313c58; }
static inline int iszero313c58(Fp313c58* x) { return x->fclass == CLASS_ZERO313c58; }
#define LSHIFT313c58(a) { a = (a & 1) | (a >> 1); }
#define IMPLICIT_1_313c58 ((u64)1 << 60)
#define IMPLICIT_2_313c58 ((u64)1 << 61)
Fp313c58* _fpadd_parts(Fp313c58* a, Fp313c58* b, Fp313c58* tmp);  // 0x00313c58: definition moved into src/libgcc/_addsub_df.c
#undef LSHIFT313c58
#undef IMPLICIT_1_313c58
#undef IMPLICIT_2_313c58

// --------------------
// libgcc fp-bit.c _fpmul_parts (DFmode; GCC 3.2).
typedef enum { CLASS_SNAN313f98, CLASS_QNAN313f98, CLASS_ZERO313f98, CLASS_NUMBER313f98, CLASS_INFINITY313f98 } fp_class313f98;
struct Fp313f98 {
    u32 fclass;
    unsigned int sign;
    int normal_exp;
    union { u64 ll; u32 l[2]; } fraction;
};
extern const Fp313f98 D_00378498_x14674 asm("k_fpbit_thenan_df");
static inline int isnan313f98(Fp313f98* x) { return x->fclass == CLASS_SNAN313f98 || x->fclass == CLASS_QNAN313f98; }
static inline int isinf313f98(Fp313f98* x) { return x->fclass == CLASS_INFINITY313f98; }
static inline int iszero313f98(Fp313f98* x) { return x->fclass == CLASS_ZERO313f98; }
#define LSHIFT313f98(a) { a = (a & 1) | (a >> 1); }
#define IMPLICIT_1_313f98 ((u64)1 << 60)
#define IMPLICIT_2_313f98 ((u64)1 << 61)
Fp313f98* _fpmul_parts(Fp313f98* a, Fp313f98* b, Fp313f98* tmp);  // 0x00313f98: definition moved into src/libgcc/_mul_df.c
#undef LSHIFT313f98
#undef IMPLICIT_1_313f98
#undef IMPLICIT_2_313f98

// --------------------
// libgcc unwind-dw2.c uw_update_context_1 (GCC 3.2).
typedef u64 UWord317fc8;
typedef s64 USword317fc8;
struct RegInfo317fc8 {
    struct {
        union { UWord317fc8 reg; USword317fc8 offset; const unsigned char* exp; } loc;
        u32 how;
    } reg[177];
    RegInfo317fc8* prev;
};
struct UCtx317fc8;
struct UExc317fc8;
typedef int (*UPers317fc8)(int, int, u64, UExc317fc8*, UCtx317fc8*);
struct FState317fc8 {
    RegInfo317fc8 regs;
    USword317fc8 cfa_offset;
    UWord317fc8 cfa_reg;
    const unsigned char* cfa_exp;
    int cfa_how;
    void* pc;
    UPers317fc8 personality;
    USword317fc8 data_align;
    UWord317fc8 code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void* eh_ptr;
};
struct UBases317fc8 { void* tbase; void* dbase; void* func; };
struct UCtx317fc8 {
    void* reg[177];
    void* cfa;
    void* ra;
    void* lsda;
    UBases317fc8 bases;
    UWord317fc8 args_size;
};
struct UExc317fc8 { u64 exception_class; void (*cleanup)(int, UExc317fc8*); UWord317fc8 private_1; UWord317fc8 private_2; };
const unsigned char* read_uleb128(const unsigned char*, UWord317fc8*);
UWord317fc8 func_003172f0_x14819(const unsigned char* op_ptr, const unsigned char* op_end, UCtx317fc8* context, UWord317fc8 initial) asm("execute_stack_op");
void abort__317fc8(void) asm("abort") __attribute__((noreturn));
static inline UWord317fc8 _Unwind_GetGR317fc8 (UCtx317fc8 *context, int index)
{
  return * (UWord317fc8 *) context->reg[index];
}
void uw_update_context_1(UCtx317fc8* context, FState317fc8* fs);  // 0x00317fc8: definition moved into src/libgcc/unwind-dw2.c

// --------------------
// libgcc unwind.inc _Unwind_Resume (GCC 3.2).
typedef u64 UWord318fc0;
typedef s64 USword318fc0;
struct RegInfo318fc0 {
    struct {
        union { UWord318fc0 reg; USword318fc0 offset; const unsigned char* exp; } loc;
        int how;
    } reg[177];
    RegInfo318fc0* prev;
};
struct UCtx318fc0;
struct UExc318fc0;
typedef int (*UPers318fc0)(int, int, u64, UExc318fc0*, UCtx318fc0*);
struct FState318fc0 {
    RegInfo318fc0 regs;
    USword318fc0 cfa_offset;
    UWord318fc0 cfa_reg;
    const unsigned char* cfa_exp;
    int cfa_how;
    void* pc;
    UPers318fc0 personality;
    USword318fc0 data_align;
    UWord318fc0 code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void* eh_ptr;
};
struct UBases318fc0 { void* tbase; void* dbase; void* func; };
struct UCtx318fc0 {
    void* reg[177];
    void* cfa;
    void* ra;
    void* lsda;
    UBases318fc0 bases;
    UWord318fc0 args_size;
};
struct UExc318fc0 { u64 exception_class; void (*cleanup)(int, UExc318fc0*); UWord318fc0 private_1; UWord318fc0 private_2; };
void func_003181f8_x14925(UCtx318fc0* context, void* outer_cfa, void* outer_ra) asm("uw_init_context_1");
int func_00318908_x14926(UExc318fc0* exc, UCtx318fc0* context) asm("_Unwind_RaiseException_Phase2");
int _Unwind_ForcedUnwind_Phase2(UExc318fc0* exc, UCtx318fc0* context);
long uw_install_context_1__318fc0(UCtx318fc0* current, UCtx318fc0* target) asm("uw_install_context_1");
void abort__318fc0(void) asm("abort") __attribute__((noreturn));
void _Unwind_Resume(UExc318fc0* exc);  // 0x00318fc0: definition moved into src/libgcc/unwind-dw2.c

// --------------------
// Model instance setup: construct members, point at the model data tables and reset the bounds.
struct Hdr145830 { u8 pad[20]; s32 o20; u32 n24; s32 o28; u32 n32; s32 o36; u32 n40; };
union P145830 { u8* p; u8 c; };
union H145830 { struct Hdr145830* p; u8 c; };
struct E8_145830 { s32 a; u32 b; };
struct Obj145830 {
    H145830 hdr; P145830 t4; P145830 t8; P145830 t12; u32 n16, n20, n24, f28;
    u8 m32[256]; u8 m288[1624]; u8 f1912; u8 f1913; u8 pad1914[22]; u8 m1936[1232];
    u8 e3168[16][880]; E8_145830 e17248[512];
    s32 f21344, f21348, f21352, f21356, f21360, f21364, f21368, f21372;
};
void kn__Projection__Projection(u8* p);
void kn__Camera__Camera(u8* p);
void gm__SPRITEFROM3D__draw_common(u8* p);
void dk__ModelSprite__ModelSprite(u8* p);
void zero_one_word(u32* p);
void func_001447c0_x14971(u8* p, f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) asm("func_001447c0");
void dk__OctDrawFile__setGroupMask(Obj145830* o, s32 a);
void dk__OctDrawFile__clearNodeObjDrawList(Obj145830* o);
void dk__OctDrawFile__OctDrawFile(Obj145830* o, Hdr145830* h, u8 flag, s32 a);  // 0x00145830: definition moved into src/anon/unit_00145600.cpp

// --------------------
// Copy constructor: base part, vtable, then the member data.
union W324bc0 { s32 v; u8 c; };
struct Obj324bc0 {
    u32 vt;
    u8 pad4[172];
    s32 f176;
    s32 f180;
    W324bc0 a184[13];
    s32 f236;
    s32 f240;
    s32 f244;
    s32 f248;
    s32 f252;
    f32 f256;
    f32 f260;
    f32 f264;
    s32 f268;
    s32 f272;
    s32 f276;
    f32 f280;
    f32 f284;
    f32 f288;
    f32 f292;
    f32 f296;
    f32 f300;
    f32 f304;
    f32 f308;
    f32 f312;
    f32 f316;
    s32 f320;
    s32 f324;
    s32 f328;
    s32 f332;
    s32 f336;
    s32 f340;
};
extern u8 yi_sequence_vtable[];
void YI__SPRITE__copy_ctor(Obj324bc0* d, Obj324bc0* s);
void obj_ctor_copy(Obj324bc0* d, Obj324bc0* s);  // 0x00324bc0: definition moved into src/anon/unit_00324808.cpp

// --------------------
// dk::Camera::draw2Camera: lazily construct the two full-screen fade sprites, then draw them.
extern s8 dk_camera_draw2_rect_guard;
extern s8 D_004f3b58;
extern u8 dk_camera_draw2_rect[];
extern u8 D_004f3e70[];
extern u8 screen_blend_b_alpha;
extern u8 screen_blend_a_alpha;
void rect_sprite_create_packet_2(u8* s);
void func_002fd188(void (*fn)(void));
void func_001623d8(void);
void func_001623f0(void);
void func_0014b5e0(u8* s, s32 tex);
void func_0014b630(u8* s, s32 a);
void func_0014b208(u8* s, u16 w, u16 h);
void func_0014b5e8(u8* s, u64 uv0, u64 uv1);
void func_0014b628(u8* s, u64 a);
void func_0014b220(u8* s, u8 r, u8 g, u8 b, u8 a);
void rect_sprite_draw_packet_2(u8* s);
void func_0014e098(s32 a);
void draw2Camera_161aa8(void) asm("_ZN2dk6Camera11draw2CameraEv");
void draw2Camera_161aa8(void);  // 0x00161aa8: definition moved into src/anon/unit_001614e8.cpp

// --------------------
// libgcc unwind-dw2.c uw_frame_state_for (GCC 3.2).
typedef u64 UWord317d80;
typedef s64 USword317d80;
struct RegInfo317d80 {
    struct {
        union { UWord317d80 reg; USword317d80 offset; const unsigned char* exp; } loc;
        u32 how;
    } reg[177];
    RegInfo317d80* prev;
};
struct UCtx317d80;
struct UExc317d80;
typedef int (*UPers317d80)(int, int, u64, UExc317d80*, UCtx317d80*);
struct FState317d80 {
    RegInfo317d80 regs;
    USword317d80 cfa_offset;
    UWord317d80 cfa_reg;
    const unsigned char* cfa_exp;
    int cfa_how;
    void* pc;
    UPers317d80 personality;
    USword317d80 data_align;
    UWord317d80 code_align;
    unsigned char retaddr_column;
    unsigned char fde_encoding;
    unsigned char lsda_encoding;
    unsigned char saw_z;
    void* eh_ptr;
};
struct UBases317d80 { void* tbase; void* dbase; void* func; };
struct UCtx317d80 {
    void* reg[177];
    void* cfa;
    void* ra;
    void* lsda;
    UBases317d80 bases;
    UWord317d80 args_size;
};
struct UExc317d80 { u64 exception_class; void (*cleanup)(int, UExc317d80*); UWord317d80 private_1; UWord317d80 private_2; };
struct Fde317d80 { u32 length; s32 CIE_delta; unsigned char pc_begin[1]; };
struct Cie317d80 { u32 length; s32 CIE_id; u8 version; unsigned char augmentation[1]; };
void* memset__317d80(void* p, s32 c, u32 n) asm("memset");
Fde317d80* _Unwind_Find_FDE(void* pc, UBases317d80* bases);
const unsigned char* extract_cie_info(Cie317d80* cie, UCtx317d80* context, FState317d80* fs);
void execute_cfa_program__317d80(const unsigned char* insn, const unsigned char* end, UCtx317d80* context, FState317d80* fs) asm("execute_cfa_program");
u32 size_of_encoded_value(unsigned char encoding);
const unsigned char* read_uleb128(const unsigned char*, UWord317d80*);
u32 base_of_encoded_value__317d80(unsigned char, UCtx317d80*) asm("base_of_encoded_value");
const unsigned char* read_encoded_value_with_base(unsigned char, u32, const unsigned char*, u32*);
static inline const unsigned char* read_encoded_value317d80(UCtx317d80* context, unsigned char encoding, const unsigned char* p, u32* val)
{
  return read_encoded_value_with_base (encoding, base_of_encoded_value__317d80 (encoding, context), p, val);
}
static inline Cie317d80* get_cie317d80(Fde317d80* f)
{
  return (Cie317d80*) ((char*) &f->CIE_delta - f->CIE_delta);
}
int uw_frame_state_for(UCtx317d80* context, FState317d80* fs);  // 0x00317d80: definition moved into src/libgcc/unwind-dw2.c

// --------------------
// Menu teardown: free the windows, delete the helper objects and the item panel array.
struct VObj00247e80 { struct { void* f0; void* f4; void* f8; void (*dtor)(VObj00247e80*); void (*del)(VObj00247e80*); }* vt; };
struct Panel00247e80 { struct { void* f0; void* f4; void* f8; void (*dtor)(Panel00247e80*); }* vt; u8 pad[404]; };
struct Alloc00247e80 { struct { void* f0; void (*free)(Alloc00247e80*, void*); }* vt; };
struct Heap00247e80 { u8 pad[20]; Alloc00247e80* a; };
extern void* D_0035ed4c_x15274 asm("mumi_top_sel");
extern void* mumi_sel;
extern VObj00247e80* D_0035ed54_x15276 asm("mumi_layout");
extern VObj00247e80* D_0035ed58;
extern VObj00247e80* mumi_item_info_layout;
extern void* mumi_help_msg;
extern Panel00247e80* D_0035ed64_x15280 asm("mumi_new_marks");
extern Alloc00247e80* D_0032ba14_x15281 asm("menu_allocator");
extern Heap00247e80* D_00347f80_x15282 asm("dk_obj2d_heap");
void func_00288b00(void* w);
void Tz__Select__Free(void* w);
void Tz__SmHelpMsg__dtor(void* o);
void Tz__MUMI__Exit(void);  // 0x00247e80: definition moved into src/anon/unit_00242478.cpp

// --------------------

// --------------------

// --------------------
// Menu teardown: free the windows, delete the helper objects and the item panel array.
struct VObj0024b3a0 { struct { void* f0; void* f4; void* f8; void (*dtor)(VObj0024b3a0*); void (*del)(VObj0024b3a0*); }* vt; };
struct Panel0024b3a0 { struct { void* f0; void* f4; void* f8; void (*dtor)(Panel0024b3a0*); }* vt; u8 pad[404]; };
struct Alloc0024b3a0 { struct { void* f0; void (*free)(Alloc0024b3a0*, void*); }* vt; };
struct Heap0024b3a0 { u8 pad[20]; Alloc0024b3a0* a; };
extern void* D_0035eda8_x15319 asm("hbte_top_sel");
extern void* hbte_sel;
extern VObj0024b3a0* D_0035edb0_x15321 asm("hbte_layout");
extern VObj0024b3a0* D_0035edb4;
extern VObj0024b3a0* hbte_item_info_layout;
extern void* hbte_help_msg;
extern Panel0024b3a0* D_0035edbc_x15325 asm("hbte_new_marks");
extern Alloc0024b3a0* D_0032ba14_x15326 asm("menu_allocator");
extern Heap0024b3a0* D_00347f80_x15327 asm("dk_obj2d_heap");
void func_00288b00(void* w);
void Tz__Select__Free(void* w);
void Tz__SmHelpMsg__dtor(void* o);
void Tz__HBTE__Exit(void);  // 0x0024b3a0: definition moved into src/anon/unit_00249ef0.cpp

// --------------------
// Menu teardown: free the windows, delete the helper objects and the item panel array.
struct VObj0024f528 { struct { void* f0; void* f4; void* f8; void (*dtor)(VObj0024f528*); void (*del)(VObj0024f528*); }* vt; };
struct Panel0024f528 { struct { void* f0; void* f4; void* f8; void (*dtor)(Panel0024f528*); }* vt; u8 pad[404]; };
struct Alloc0024f528 { struct { void* f0; void (*free)(Alloc0024f528*, void*); }* vt; };
struct Heap0024f528 { u8 pad[20]; Alloc0024f528* a; };
extern void* D_0035ee34_x15360 asm("lmmu_top_sel");
extern void* D_0035ee38_x15361 asm("lmmu_sel");
extern VObj0024f528* D_0035ee3c_x15362 asm("lmmu_layout");
extern VObj0024f528* D_0035ee40;
extern VObj0024f528* lmmu_item_info_layout;
extern void* D_0035ee4c_x15365 asm("lmmu_help_msg");
extern Panel0024f528* D_0035ee48_x15366 asm("lmmu_new_marks");
extern Alloc0024f528* D_0032ba14_x15367 asm("menu_allocator");
extern Heap0024f528* D_00347f80_x15368 asm("dk_obj2d_heap");
void func_00288b00(void* w);
void Tz__Select__Free(void* w);
void Tz__SmHelpMsg__dtor(void* o);
void Tz__LMMU__Exit(void);  // 0x0024f528: definition moved into src/anon/unit_0024e7e8.cpp

// --------------------
// Build an object's world matrix: rotation (fixed-point angles), per-axis scale, translation, then the height offset.
struct Src20c860 { f32 pos[4]; u8 pad16[24]; union { u64 xy; s32 r[2]; } rot; s32 rz; u8 pad52[32]; f32 scl[3]; };
struct Par20c860 { u8 pad[224]; f32 hs; f32 ho; };
extern u8 D_01d9ea40[];
extern u8 ppp_camera_matrix[];
extern u8 ppp_proj_matrix[];
void func_002f4000_x15402(f32* m) asm("sceVu0UnitMatrix");
void sceVu0RotMatrix(f32* o, void* a, f32* v);
void func_002f3d08_x15404(f32* o, void* a, void* b) asm("sceVu0MulMatrix");
void sceVu0ScaleVector(f32* o, f32* a, f32 s);
void func_002f3f88_x15406(f32* o, Src20c860* a) asm("sceVu0CopyVector");
void func_002f3cd8_x15407(f32* o, void* a, f32* b) asm("sceVu0ApplyMatrix");
f32 megabirth_model_filter_set_matrix(void* self, f32* m, Par20c860* par, void* a3, Src20c860* src);  // 0x0020c860: definition moved into src/anon/unit_0020c580.cpp

// --------------------
s32 func_001c0cd8(u8*);
s32 YS__OBJ__attach_parent_is_player(u8*);
s32 Ts__TARGET_SEARCHER__is_type(void* self, u8* o, s32 k);  // 002e9a78: moved to src/anon/unit_002e9a00.cpp

// --------------------
// lq/sq 128-bit copy (hand-written VU-style copy), source operand first
#define QCOPYS_2c6780(d, s) asm volatile("lq $8, 0(%0)\n\tsq $8, 0(%1)" : : "r"(s), "r"(d) : "$8", "memory")
union UA_002c6780 { u32 i; f32 f; u8* p; };
extern u8 worldmap_obj_camera_vtable[];
extern UA_002c6780 worldmap_obj_camera_instance;
extern u8 D_01e2bdd0[];
extern u8 D_01e2bdc0[];
// 002c6780: moved to src/anon/unit_002c6420.cpp (linked unit)

// --------------------
// lq/sq 128-bit copy and VU0 vf0 store (hand-written VU idioms)
#define QCOPY_15eba8(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V15eba8 {
    f32 x, y, z, w;
    V15eba8() {}
    V15eba8(const V15eba8& o) { QCOPY_15eba8(this, &o); }
    void Set15eba8(const V15eba8& o) { QCOPY_15eba8(this, &o); }
} __attribute__((aligned(16)));
static inline void Unit15eba8(V15eba8* v) { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(v) : "memory"); }
struct A15eba8;
struct AV15eba8 { void* (*alloc)(A15eba8*, u32, void*); };
struct A15eba8 { AV15eba8* vt; };
extern A15eba8* dk_bgobj_allocator;
void dk__Map__changeColorEnable();
void dk__BgObj__init(u8*, u8*);
void dk__Octree__create(u8*, u8*, u8, u64);
void dk__Sky__Sky(void*, s32, V15eba8*, V15eba8*, V15eba8*, s32, s32);
void dk__ObjEntry__create(s32, u64);
u32 dk__MapFile__getPaxAddress(u8*);
void ryj__PAX__init(u8*, u32);
void ryj__PAX__start_group(u8*, s32, s32, s32, s32, s32);
// 0015eba8: moved to src/harata/libdk/map.cpp

// --------------------
// VU0 macro-mode vector helpers (hand-written vu0 library idioms) and lq/sq copy
struct V1d38a0 {
    f32 x, y, z, w;
    V1d38a0() {}
    V1d38a0& operator=(const V1d38a0& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void VSub1d38a0(V1d38a0* d, const V1d38a0* a, const V1d38a0* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VAdd1d38a0(V1d38a0* d, const V1d38a0* a, const V1d38a0* b)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline void VScale1d38a0(V1d38a0* d, const V1d38a0* a, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(d), "r"(a), "f"(k) : "$8", "memory");
}
static inline f32 VNormalize1d38a0(V1d38a0* v)
{
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct F1d38a0 { V1d38a0 pos; u32 mask; f32 f14, f18, f1c, f20, f24, f28, f2c; };
s32 YS__OBJ__is_heavy(u8*);
s32 func_0016a040(u8*);
V1d38a0* func_0016c028_1d38a0(u8*) asm("YS__OBJ__get_pos");
f32 YS__OBJ__get_weight(u8*);
void YS__MATH__VectorRotY(f32, V1d38a0*, V1d38a0*);
// 001d38a0: moved to src/anon/unit_001d35e0.cpp

// --------------------
// VU0 macro-mode vector helpers (hand-written vu0 library idioms) and lq/sq copy
#define QCOPY_2e87e0(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V2e87e0 {
    f32 x, y, z, w;
    V2e87e0() {}
    V2e87e0(const V2e87e0& o) { QCOPY_2e87e0(this, &o); }
    V2e87e0& operator=(const V2e87e0& o) { if (this != &o) QCOPY_2e87e0(this, &o); return *this; }
} __attribute__((aligned(16)));
static inline V2e87e0 Cross2e87e0(const V2e87e0& a, const V2e87e0& b)
{
    V2e87e0 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf3, $vf0, $vf0\n\t"
                 "vopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline V2e87e0 Scale2e87e0(const V2e87e0& a, f32 k)
{
    V2e87e0 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.xyzw $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)"
                 : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline f32 Normalize2e87e0(V2e87e0* v)
{
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\t"
                 "vsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\t"
                 "vdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(len) : "r"(v) : "$8", "memory");
    return len;
}
struct M2e87e0 { V2e87e0 r[4]; V2e87e0 t; };
struct A2e87e0 { V2e87e0* dir; V2e87e0* up; };
extern V2e87e0 ts_trap_result_vec;
void func_0011b6a8_2e87e0(M2e87e0*) asm("fmatrix_set_identity");
void fmatrix_to_euler_nearest(M2e87e0*, V2e87e0*);
void func_002e87e0(A2e87e0* a);  // 0x002e87e0: definition moved into src/anon/unit_002e7b10.cpp

// --------------------
// VU0 macro-mode vector helpers (hand-written vu0 library idioms) and lq/sq copy
struct V2e9d08 {
    f32 x, y, z, w;
    V2e9d08() {}
    V2e9d08& operator=(const V2e9d08& o)
    {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline V2e9d08 Sub2e9d08(const V2e9d08& a, const V2e9d08& b)
{
    V2e9d08 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Length2e9d08(const V2e9d08& v)
{
    f32 len;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\t"
                 "vsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0"
                 : "=f"(len) : "r"(&v) : "$8", "memory");
    return len;
}
struct B2e9d08 { f32 a, y, c; u32 d; V2e9d08 pos; };
struct S2e9d08 { u8 pad[4]; u32 flags; u8 pad8[4]; s32 fc; f32 minDist, maxDist, maxAng; };
void func_0018a818_2e9d08(B2e9d08*, u8*, u8*) asm("YS__COLLISION__set");
void func_00190128_2e9d08(u32*) asm("func_00190128");
void func_00190878_2e9d08(u32*, u8*, u8) asm("func_00190878");
u8* YS__OBJ__Each(u8*);
s32 scan_records_by_pair(S2e9d08*, u8*, u8);
s32 Ts__TARGET_SEARCHER__check_target(S2e9d08*, u8*);
void Ts__TARGET_SEARCHER__add_2(S2e9d08*, u32*);
f32 func_002f8ad0(f32, f32);
f32 func_0017ce10(f32);
void Ts__TARGET_SEARCHER__operator_call(S2e9d08* s, u32* res, V2e9d08* origin, V2e9d08* dir, u8 nearest, u8 flat, u8 check);  // 002e9d08: moved to src/anon/unit_002e9a00.cpp

// --------------------
extern u8 ys_attack_obj_vtable[];
void YS__ATTACK__ctor_base(u8*, u8*, u32, u32, u32, s32, u32);
static inline u32 K1a3f08(u8* p)
{
    u8* q;
    if (p != 0 && (q = *(u8**)(p + 0x48c)) != 0) return q[0x24c];
    return 0;
}
// 001a3f08: moved to src/anon/unit_001a3e70.cpp

// --------------------
struct N170a90 { u8 pad0[4]; char name[0x24]; s32 f28; u8 pad2c[0x10]; N170a90* next; };
extern N170a90* ys_cache_buff_list;
s32 strcmp(const char*, const char*);
void YS__CACHE_BUFF__remove_header(N170a90*, s32);
static inline N170a90* Next170a90(N170a90* n) { if (n == 0) return ys_cache_buff_list; return n->next; }
static inline bool Ok170a90(N170a90* n) { return n->f28 >= 10000; }
void YS__CACHE_BUFF__remove_by_name(const char* name);  // 0x00170a90: definition moved into src/anon/unit_0016e8f8.cpp

// --------------------
// libgcc fp-bit.c (double): float_to_si / float_to_usi
enum FpC3143e0 { FPC_SNAN, FPC_QNAN, FPC_ZERO, FPC_NUMBER, FPC_INFINITY };
struct FpN3143e0 { FpC3143e0 cls; u32 sign; s32 normal_exp; u64 fraction; };
static inline s32 iszero3143e0(FpN3143e0* x) { return x->cls == FPC_ZERO; }
static inline s32 isnan3143e0(FpN3143e0* x) { return x->cls == FPC_SNAN || x->cls == FPC_QNAN; }
static inline s32 isinf3143e0(FpN3143e0* x) { return x->cls == FPC_INFINITY; }
void func_003147a0_3143e0(u64*, FpN3143e0*) asm("__unpack_d");
s32 dptoli(u64 arg_a);  // 0x003143e0: definition moved into src/libgcc/_df_to_si.c
u32 dptoul(u64 arg_a);  // 0x00314508: definition moved into src/libgcc/_df_to_usi.c

// --------------------
// Wait for VIF1 DMA / GIF DMA / VIF1 / VU1 idle, then start VIF1 DMA (chain mode) at tadr.
void vif1_dma_kick_chain(u32 tadr);  // 0x001e75a8: definition moved into src/anon/unit_001e0cb8.cpp

// --------------------
struct R2e2728 { s32 a, b; };
struct O2e2728 { u8 pad[0x64]; R2e2728* r; u8 m68[0x98]; s32 idx; f32 v; s32 n; u8 pad10c[4]; s32 state; };
void Ti__MapPathOpt__get_course_count(u8*);
R2e2728* Ti__MapPathOpt__get_course_info(u8*, s32);
// 002e2728: moved to src/anon/unit_002e1908.cpp

// --------------------
// lq/sq 128-bit copy (hand-written VU-style copy)
#define QCOPY_11bfa0(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct V11bfa0 {
    f32 x, y, z, w;
    void Set(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    V11bfa0& operator=(const V11bfa0& o) { if (this != &o) QCOPY_11bfa0(this, &o); return *this; }
} __attribute__((aligned(16)));
struct M11bfa0 { V11bfa0 r[4]; };
extern M11bfa0 D_003478f0;
void fmatrix_static_init_destruct(s32 init, s32 prio, u32, u32) asm("_Z28fmatrix_static_init_destructjjjj");
void fmatrix_static_init_destruct(s32 init, s32 prio, u32, u32);  // 0x0011bfa0: definition moved into src/anon/unit_0011b3f8.cpp

// --------------------
struct P1eaf50 { f32 x, y, z; };
struct M1eaf50 { u8 pad[16]; f32 m[4][4]; };
union G1eaf50 { M1eaf50* p; u32 u; };
extern G1eaf50 D_01d9e6e8_1eaf50 asm("ppp_cur_pobj");
struct O1eaf50 { u32 a; u32 b; };
struct H1eaf50 { u8 pad[0xc]; O1eaf50* ofs; };
void sceVu0UnitMatrix(f32 (*)[4]);
void pppMatrixScl(u8* base, u32, H1eaf50* h);  // 0x001eaf50: definition moved into src/anon/unit_001e8ac8.cpp

// --------------------
struct E295430 { s8 key; u8 pad[3]; u16 a, b; u8 pad8[2]; u16 c, d; u8 pade[2]; };
struct T295430 { u8 pad[8]; s32 n; u8 pad2[4]; E295430 e[1]; };
T295430* func_00294000_295430(s32) asm("func_00294000");
s32 func_002941d8(E295430*);
u16 Tz__JmWorldSel__GetId2WorldName(s32 key, u8 alt);  // 0x00295430: definition moved into src/anon/unit_00292e60.cpp

// --------------------
struct E2a9c40 { u16 a; u16 id; u8 pad[12]; };
struct T2a9c40 { u8 pad[8]; s32 n; u8 pad2[4]; E2a9c40 e[1]; };
T2a9c40* func_00294000_2a9c40(s32) asm("func_00294000");
s32 Tz__JmQuest__GetQuestStat(E2a9c40*);
s32 jmquest_is_quest_active(u32 id);  // 0x002a9c40: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2ae280 { u8 b[12]; };
struct T2ae280 { u8 pad[8]; s32 n; u8 pad2[4]; E2ae280 e[1]; };
T2ae280* func_00294000_2ae280(s32) asm("func_00294000");
s32 Tz__JmInfo__isEnableDiagramChara(E2ae280*);
void Tz__JmComplete__CheckDiagram(s32* cnt, s32* total);  // 0x002ae280: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct I1de328 { u16 a; u16 id; };
struct N1de328 { u8 pad[0x40]; u32 f40; I1de328* info; u8 pad48[0x18]; N1de328* next; };
struct L1de328 { N1de328* head; N1de328* tail; };
struct O1de328 { u8 pad[0xc]; L1de328 list; };
void func_001dc920(u32);
void ryj__PAX__watch(N1de328*);
void effect_list_remove_by_id(O1de328* o, u32 id);  // 0x001de328: definition moved into src/anon/unit_001ddcf0.cpp

// --------------------
struct E2417a0 { u8 pad[8]; u32 f8; u8 pad2[20]; };
struct T2417a0 { u8 pad[2]; s16 lim; u8 pad4; s8 b5; };
union G2417a0 { T2417a0* p; u32 u; };
extern G2417a0 m_card_info;
s32 mcard_calc_file_size(s32);
void Tz__MCard__SetSizeFullInfo();  // 0x002417a0: definition moved into src/anon/unit_0023f5b8.cpp

// --------------------
// libgcc fp-bit.c (double): si_int_to_float
enum FpC314330 { FPC2_SNAN, FPC2_QNAN, FPC2_ZERO, FPC2_NUMBER, FPC2_INFINITY };
struct FpN314330 { FpC314330 cls; u32 sign; s32 normal_exp; u64 fraction; };
u64 func_003146c8_314330(FpN314330*) asm("__pack_d");
u64 litodp(s32 arg_a);  // 0x00314330: definition moved into src/libgcc/_si_to_df.c

// --------------------
struct E2abf40 { s8 key; u8 pad[11]; };
struct T2abf40 { u8 pad[8]; s32 n; u8 pad2[4]; E2abf40 e[1]; };
T2abf40* func_00294000_2abf40(s32) asm("func_00294000");
s32 Tz__JmNewInfo__GetStoryWorldIdx(s32 key, s32 nth);  // 0x002abf40: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2aa5b8 { s8 key; u8 pad[11]; };
struct T2aa5b8 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa5b8 e[1]; };
T2aa5b8* func_00294000_2aa5b8(s32) asm("func_00294000");
s32 Tz__JmNewInfo__GetAlbumWorldIdx(s32 key, s32 nth);  // 0x002aa5b8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2aae88 { u16 id; u8 pad[14]; };
struct T2aae88 { u8 pad[8]; s32 n; u8 pad2[4]; E2aae88 e[1]; };
T2aae88* func_00294000_2aae88(s32) asm("func_00294000");
s32 Tz__JmNewInfo__isQuestNew(s32);
extern u8* D_0035f610_2aae88 asm("jm_new_info_flags");
s32 Tz__JmNewInfo__isWorldQuestNew(s32 id);  // 0x002aae88: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
extern u8* D_0035f610_2ac748 asm("jm_new_info_flags");
u8* YS__JIGSAW__Each(u8*);
s32 Tz__Jiminy__AreaWorld2JmWorld(u8);
s32 Tz__JmNewInfo__isPuzzleInfoNew(s32 key);  // 0x002ac748: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct O2e50f8 { u8 pad[4]; f32 w; u8 pad8[0x1148]; f32 tbl[22]; };
f32 Ti__Cord__get_vertical_pos(O2e50f8*, f32);
f32 Ti__Cord__init(O2e50f8* o, f32 a, f32 b);  // 0x002e50f8: definition moved into src/anon/unit_002e3f58.cpp

// --------------------
struct E131e80 { u8 pad[0x74]; u32 ptr; u8 pad78[0x18]; };
struct N131e80 { s16 type; u16 done; u32 nkids; s32 last; u8 padc[8]; u32 tbl; };
N131e80* Reloc131e80(N131e80* n) asm("color_tree_relocate");
N131e80* Reloc131e80(N131e80* n);  // 0x00131e80: definition moved into src/anon/unit_00131418.cpp

// --------------------
struct A31a6d0 { u8 b[476]; };
struct B31a6d0 { u8 b[1328]; };
void dk__TREASURE_PRIZE_INFO__dtor(A31a6d0*);
void dk__TREASURE_BOX_INFO__dtor(B31a6d0*);
struct SB31a6d0 { u8 pad[16]; B31a6d0 b[8]; };
struct SA31a6d0 { u8 pad[8]; A31a6d0 a[16]; };
struct O31a6d0 { u32 vt; u8 pad[44]; SB31a6d0 sb; u8 pad2[4]; SA31a6d0 sa; };
static inline __attribute__((always_inline)) void DelA31a6d0(SA31a6d0* s)
{
    if (s->a != 0) {
        A31a6d0* p = s->a + 16;
        A31a6d0* b = s->a;
        for (;;) {
            if (b == p) break;
            --p;
            dk__TREASURE_PRIZE_INFO__dtor(p);
        }
    }
}
static inline __attribute__((always_inline)) void DelB31a6d0(SB31a6d0* s)
{
    if (s->b != 0) {
        B31a6d0* p = s->b + 8;
        B31a6d0* b = s->b;
        for (;;) {
            if (b == p) break;
            --p;
            dk__TREASURE_BOX_INFO__dtor(p);
        }
    }
}
struct AL31a6d0;
struct ALV31a6d0 { void* f0; void (*free)(AL31a6d0*, void*); };
struct AL31a6d0 { ALV31a6d0* vt; };
union G31a6d0 { u8* p; u32 u; };
extern G31a6d0 D_00347f80_31a6d0 asm("dk_obj2d_heap");
extern u8 D_00347d70_31a6d0[] asm("dk_treasure_info_vtable");
extern u8 D_00347f98_31a6d0[] asm("dk_obj2d_vtable");
void dk__TREASURE_INFO__dtor_delete(O31a6d0* o);  // 0x0031a6d0: definition moved into src/anon/unit_003197d0.cpp

// --------------------
struct E31c450;
struct EV31c450 { void* f[3]; void (*dtor)(E31c450*); };
struct E31c450 { EV31c450* vt; u8 pad[404]; };
struct O31c450 { u32 vt; u8 pad4[44]; u32 vt2; u8 pad34[28]; u8 m50[416]; E31c450 b[10]; E31c450 a[4]; u8 m1840[4]; };
extern u8 D_0034a5b0_31c450[] asm("dk_timer_vtable");
extern u8 D_00347e80_31c450[] asm("dk_sprite_image_vtable");
extern u8 D_00347f98_31c450[] asm("dk_obj2d_vtable");
void func_00239870(u8*);
void func_002361d0(u8*);
static inline __attribute__((always_inline)) void DelA31c450(O31c450* o)
{
    if ((u8*)o + 4576 != 0) {
        E31c450* p = o->a + 4;
        E31c450* b = o->a;
        for (;;) {
            if (b == p) break;
            --p;
            p->vt->dtor(p);
        }
    }
}
static inline __attribute__((always_inline)) void DelB31c450(O31c450* o)
{
    if ((u8*)o + 496 != 0) {
        E31c450* p = o->b + 10;
        E31c450* b = o->b;
        for (;;) {
            if (b == p) break;
            --p;
            p->vt->dtor(p);
        }
    }
}
void dk__TIMER__dtor(O31c450* o);  // 0x0031c450: definition moved into src/anon/unit_0031b9e0.cpp

// --------------------
struct F11c148 { u64 lo : 51; u64 b51 : 1; u64 b52 : 1; u64 b53 : 1; u64 hi : 10; };
struct O11c148 { u8 pad[0x10]; F11c148 fl; f32 k; u16 h; u16 id; };
u16 kn__Model__getHrcParent(u32, u32);
void kn__IKAdjust__set(O11c148* o, u32 a, u32 id, u8 x, u8 y, f32 k);  // 0x0011c148: definition moved into src/anon/unit_0011c128.cpp

// --------------------
struct A196ca8 { u8 a, b, c; };
struct X196ca8 { u16 d, e, f; };
struct O196ca8 {
    u32 f0; union { u32 u; u16 h; u8 b; } f4; u32 f8; u8 m0c[4]; A196ca8 bytes; u8 pad13; X196ca8 shorts; u8 pad1a[0x12];
    u8 m2c[0x10]; u32 f3c, f40; u8 pad44[0xc]; u8 m50[0x44]; u32 f94, f98, f9c, fa0;
};
void func_0019ef70(u8*);
u32 event_table_bsearch(u32);
void func_0011b6a8_196ca8(u8*) asm("fmatrix_set_identity");
void func_00138480(u32);
static inline void Init196ca8(X196ca8* x, s32 v)
{
    A196ca8* p = (A196ca8*)((u8*)x - 4);
    p->a = v; p->b = v; p->c = v; x->d = v; x->e = v; x->f = v;
}
void YS__EVENT__EVENT(u8* p, s32 flags, u32 v);  // 0x00196ca8: definition moved into src/anon/unit_00195d00.cpp

// --------------------
// libgcc fp-bit.c (double): pack_d (no rounding, denormals flushed)
union FpU3146c8 { u64 value; struct { u64 fraction : 52; u32 exp : 11; u32 sign : 1; } bits; };
static inline s32 isnan_3146c8(FpN314330* x) { return x->cls == FPC2_SNAN || x->cls == FPC2_QNAN; }
static inline s32 isinf_3146c8(FpN314330* x) { return x->cls == FPC2_INFINITY; }
static inline s32 iszero_3146c8(FpN314330* x) { return x->cls == FPC2_ZERO; }
u64 __pack_d(FpN314330* src);  // 0x003146c8: definition moved into src/libgcc/_pack_df.c

// --------------------
struct V2e2350 {
    f32 x, y, z, w;
    V2e2350() {}
    V2e2350(f32 a, f32 b, f32 c, f32 d) { x = a; y = b; z = c; w = d; }
    // 128-bit lq/sq copy (hand-written)
    V2e2350& operator=(const V2e2350& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
union U2e2350 { s32* p; s32 i; u32 u; };
struct O2e2350 {
    u8 pad[100]; U2e2350 cur; u8 b104[152]; u32 f256; f32 f260; u32 f264; u8 f268; u8 p269[3];
    U2e2350 f272; U2e2350 f276; u8 p280[8]; V2e2350 v288; V2e2350 v304;
};
extern "C" {
s32* func_002e34d8_2e2350(u8*, s32) asm("Ti__MapPathOpt__get_course_info");
void Ti__MG_EHSidecar__update_path_matrix(O2e2350*);
void Init2e2350(O2e2350* o) asm("Ti__MG_EHSidecar__start_path");// 002e2350: moved to src/anon/unit_002e1908.cpp
}

// --------------------
struct AVt322c98 { void* alloc; void (*free)(void* self, void* p); };
struct AO322c98 { AVt322c98* vt; };
struct H322c98 { u8 pad[20]; AO322c98* al; };
union HU322c98 { H322c98* h; u32 u; };
extern HU322c98 D_00347f80_322c98 asm("dk_obj2d_heap");
extern u8 D_0035eb60_322c98[] asm("tz_menu_obj_vtable");
extern u8 D_00348698_322c98[] asm("dk_rect_param_base_vtable");
extern u8 D_00347f98_322c98[] asm("dk_obj2d_vtable");
void menu_obj_destroy_once(void*);
void func_001070e8(u8*);
void func_00106ac8(void*);
struct EA322c98 { u8 pad[256]; u8 m[144]; };
struct EB322c98 { u8 pad[192]; u8 m[128]; };
struct O322c98 { u32 vt; u8 pad4[28]; EA322c98 a[4]; EB322c98 b[4]; u8 pad2[32]; u32 v1; u8 p1[780]; u32 v2; u8 p2[780]; u32 v3; };
static inline __attribute__((always_inline)) void DelB322c98(O322c98* o)
{
    if ((u8*)o + 1632 != 0) {
        EB322c98* p = o->b + 4;
        EB322c98* b = o->b;
        for (;;) {
            if (b == p) break;
            --p;
            func_001ddd88(p->m);
        }
    }
}
static inline __attribute__((always_inline)) void DelA322c98(O322c98* o)
{
    if ((u8*)o + 32 != 0) {
        EA322c98* p = o->a + 4;
        EA322c98* b = o->a;
        for (;;) {
            if (b == p) break;
            --p;
            func_001070e8(p->m);
            func_00106ac8(p);
        }
    }
}
void Tz__MenuObj__dtor_delete(O322c98* o);  // 0x00322c98: definition moved into src/anon/unit_00321728.cpp

// --------------------
u8* func_002a9d68_2ab180() asm("func_002a9d68");
extern u8* D_0035f610_2ab180 asm("jm_new_info_flags");
s32 Tz__JmNewInfo__isMiniGameHist(s32 id);  // 0x002ab180: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2aa220 { u8 d[8]; };
struct T2aa220 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa220 e[1]; };
T2aa220* func_00294000_2aa220(s32) asm("func_00294000");
u8* func_002a9d68_2aa220() asm("func_002a9d68");
s32 func_002943e8_2aa220(E2aa220*) asm("func_002943e8");
extern u8* D_0035f610_2aa220 asm("jm_new_info_flags");
void Tz__JmNewInfo__CheckAnsem();  // 0x002aa220: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2aa960 { u8 d[8]; };
struct T2aa960 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa960 e[1]; };
T2aa960* func_00294000_2aa960(s32) asm("func_00294000");
u8* func_002a9d68_2aa960() asm("func_002a9d68");
s32 func_002944d0_2aa960(E2aa960*) asm("func_002944d0");
extern u8* D_0035f610_2aa960 asm("jm_new_info_flags");
void Tz__JmNewInfo__CheckBattle();  // 0x002aa960: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2ad258 { u8 d[8]; };
struct T2ad258 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad258 e[1]; };
T2ad258* func_00294000_2ad258(s32) asm("func_00294000");
u8* func_002a9d68_2ad258() asm("func_002a9d68");
s32 func_002943e8_2ad258(E2ad258*) asm("func_002943e8");
extern u8* jm_complete_flags;
union C2ad258 { s32 i; u32 u; };
extern C2ad258 jm_complete_total;
extern s32 jm_complete_done;
void Tz__JmComplete__CheckAnsem();  // 0x002ad258: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2ad580 { u8 d[8]; };
struct T2ad580 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad580 e[1]; };
T2ad580* func_00294000_2ad580(s32) asm("func_00294000");
u8* func_002a9d68_2ad580() asm("func_002a9d68");
s32 func_002944d0_2ad580(E2ad580*) asm("func_002944d0");
extern u8* D_0035f620_2ad580 asm("jm_complete_flags");
union C2ad580 { s32 i; u32 u; };
extern C2ad580 D_0035f628_2ad580 asm("jm_complete_total");
extern s32 D_0035f62c_2ad580 asm("jm_complete_done");
void Tz__JmComplete__CheckBattle();  // 0x002ad580: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
u8* func_002a9d68_2abac8() asm("func_002a9d68");
extern u8* D_0035f610_2abac8 asm("jm_new_info_flags");
u8* func_001a82b0_2abac8(u8*) asm("YS__TREASURE__TABLE__Each");
u8* func_001a80c8_2abac8(u16) asm("YS__ITEM_TABLE__Get");
s32 func_002764b0_2abac8(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
void Tz__JmNewInfo__SetNaviFlg(s32 key);  // 0x002abac8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
extern u8* D_0035f610_2ac8e0 asm("jm_new_info_flags");
u8* func_001d9e30_2ac8e0(u8*) asm("YS__JIGSAW__Each");
s32 func_002764b0_2ac8e0(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
u8* func_002a9d68_2ac8e0() asm("func_002a9d68");
void Tz__JmNewInfo__SetPuzzleInfoFlg(s32 key);  // 0x002ac8e0: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct O28d1c0 { u8 pad[392]; s32 f392; u8 pad2[10]; s16 h[3]; };
void func_0028d6e8(O28d1c0*);
u32 func_0023c4b8(u8*, u32);
u8* func_00236ca8_28d1c0(u32, u32) asm("func_00236ca8");
void lightcur_init_fields(O28d1c0*);
void func_001386e0_28d1c0(O28d1c0*, s32, u32, u8*, s32, s32) asm("dk__Sprite__create");
void Tz__LightCur__Create(O28d1c0* o, s32 id, u32 a, u32 b, u32 bank, s16* src);  // 0028d1c0: moved to src/anon/unit_0028c878.cpp

// --------------------
struct E2ad6e8 { u8 d[16]; };
struct T2ad6e8 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad6e8 e[1]; };
T2ad6e8* func_00294000_2ad6e8(s32) asm("func_00294000");
u8* func_002a9d68_2ad6e8() asm("func_002a9d68");
s32 func_002a99c8_2ad6e8(E2ad6e8*) asm("Tz__JmQuest__GetQuestStat");
extern u8* D_0035f620_2ad6e8 asm("jm_complete_flags");
union C2ad6e8 { s32 i; u32 u; };
extern C2ad6e8 D_0035f628_2ad6e8 asm("jm_complete_total");
extern s32 D_0035f62c_2ad6e8 asm("jm_complete_done");
void Tz__JmComplete__CheckQuest();  // 0x002ad6e8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2aabe8 { u8 d[16]; };
struct T2aabe8 { u8 pad[8]; s32 n; u8 pad2[4]; E2aabe8 e[1]; };
T2aabe8* func_00294000_2aabe8(s32) asm("func_00294000");
u8* func_002a9d68_2aabe8() asm("func_002a9d68");
s32 func_002a99c8_2aabe8(E2aabe8*) asm("Tz__JmQuest__GetQuestStat");
extern u8* D_0035f610_2aabe8 asm("jm_new_info_flags");
void Tz__JmNewInfo__CheckQuest();  // 0x002aabe8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct AVt31ca70 { void* alloc; void (*free)(void* self, void* p); };
struct AO31ca70 { AVt31ca70* vt; };
struct H31ca70 { u8 pad[20]; AO31ca70* al; };
union HU31ca70 { H31ca70* h; u32 u; };
extern HU31ca70 D_00347f80_31ca70 asm("dk_obj2d_heap");
extern u8 D_0034a700_31ca70[] asm("dk_levelup_info_vtable");
extern u8 D_00347f98_31ca70[] asm("dk_obj2d_vtable");
struct E31ca70 { u8 d[600]; };
void levelup_info_no_sub_dtor(E31ca70*);
void levelup_info_opt_summon_dtor(E31ca70*);
void obj_dtor_parts_b(E31ca70*);
struct MA31ca70 { u8 hdr[8]; E31ca70 e[16]; };
struct MB31ca70 { u8 hdr[8]; E31ca70 e[4]; };
struct O31ca70 { u32 vt; u8 pad[32]; MA31ca70 a; u8 p2[12]; MB31ca70 b; u8 p3[12]; MB31ca70 c; };
#define DEL31ca70(name, M, n, fn) \
static inline __attribute__((always_inline)) void name(M* m) \
{ \
    if (m->e != 0) { E31ca70* p = m->e + n; E31ca70* b = m->e; for (;;) { if (b == p) break; --p; fn(p); } } \
}
DEL31ca70(DelC31ca70, MB31ca70, 4, levelup_info_no_sub_dtor)
DEL31ca70(DelB31ca70, MB31ca70, 4, levelup_info_opt_summon_dtor)
DEL31ca70(DelA31ca70, MA31ca70, 16, obj_dtor_parts_b)
void dk__LEVELUP_INFO__dtor_delete(O31ca70* o);  // 0x0031ca70: definition moved into src/anon/unit_0031b9e0.cpp

// --------------------
u8* func_00177860_19e758(u8*) asm("func_00177860");
u8* func_0017df58_19e758(s32) asm("func_0017df58");
s32 func_0019ba60_19e758(u8*) asm("YS__OBJ__is_exist");
u8 func_0019e848_19e758(u8*, u8*, u8*, s32) asm("YS__RC_SEARCHER__check_auto");
extern u8 ys_rc_auto_summon_commands[];
s32 YS__RC_SEARCHER__check_auto_summon(u8* o, u8* t);  // 0x0019e758: definition moved into src/anon/unit_0019ba60.cpp

// --------------------
struct Q26b008 { u8 pad[18]; u8 n; u8 pad2[33]; u16 h52[8]; u16 h68[8]; };
struct P26b008 { u8 pad[580]; Q26b008* q; };
extern u32 D_0035f010_26b008 asm("cm_top_party_info");
s32 func_00257070_26b008(s32) asm("func_00257070");
P26b008* func_00281180_26b008(u32, s32) asm("func_00281180");
void Tz__CmEquip__CheckAutoReplenishment();  // 0x0026b008: definition moved into src/anon/unit_0026a900.cpp

// --------------------
struct E2adfd0 { s8 k; u8 pad[11]; };
struct T2adfd0 { u8 pad[8]; s32 n; u8 pad2[4]; E2adfd0 e[1]; };
T2adfd0* func_00294000_2adfd0(s32) asm("func_00294000");
s32 func_00294268_2adfd0(E2adfd0*) asm("func_00294268");
extern u8* D_0035f620_2adfd0 asm("jm_complete_flags");
void Tz__JmComplete__CheckStory();  // 0x002adfd0: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct AVt31db80 { void* alloc; void (*free)(void* self, void* p); };
struct AO31db80 { AVt31db80* vt; };
struct H31db80 { u8 pad[20]; AO31db80* al; };
union HU31db80 { H31db80* h; u32 u; };
extern HU31db80 D_00347f80_31db80 asm("dk_obj2d_heap");
extern u8 D_0034af08_31db80[] asm("dk_radar_vtable");
extern u8 D_00349b40_31db80[] asm("dk_rect_base_vtable");
extern u8 D_00347f98_31db80[] asm("dk_obj2d_vtable");
struct E31db80;
struct EVt31db80 { void (*dtor)(E31db80*); };
struct E31db80 { EVt31db80* vt; u8 pad[252]; };
struct M31db80 { u32 vt; u8 pad[332]; u8 m336[288]; u8 m624[256]; E31db80 a[4]; E31db80 b[4]; };
struct O31db80 { u32 vt; u8 pad[44]; M31db80 m; };
void set_vtbl_348c08_b(u8*);
void dk__Ft4__dtor(u8*);
void set_vtbl_3486a8(M31db80*);
#define DELARR31db80(name, fld) \
static inline __attribute__((always_inline)) void name(M31db80* m) \
{ \
    if (m->fld != 0) { E31db80* p = m->fld + 4; E31db80* b = m->fld; for (;;) { if (b == p) break; --p; p->vt->dtor(p); } } \
}
DELARR31db80(DelB31db80, b)
DELARR31db80(DelA31db80, a)
static inline __attribute__((always_inline)) void DelM31db80(M31db80* m)
{
    DelB31db80(m);
    DelA31db80(m);
    set_vtbl_348c08_b(m->m624);
    dk__Ft4__dtor(m->m336);
    m->vt = (u32)D_00349b40_31db80;
    set_vtbl_3486a8(m);
}
void dk__Radar__dtor_delete(O31db80* o);  // 0x0031db80: definition moved into src/anon/unit_0031b9e0.cpp

// --------------------
struct AVt322300 { void* alloc; void (*free)(void* self, void* p); };
struct AO322300 { AVt322300* vt; };
struct H322300 { u8 pad[20]; AO322300* al; };
union HU322300 { H322300* h; u32 u; };
extern HU322300 D_00347f80_322300 asm("dk_obj2d_heap");
extern u8 D_0035e1b8_322300[] asm("sa_musical_combo_vtable");
extern u8 D_00347e60_322300[] asm("dk_sprite_vtable");
extern u8 D_00347f98_322300[] asm("dk_obj2d_vtable");
struct EA322300;
struct EAVt322300 { void* p[3]; void (*dtor)(EA322300*); };
struct EA322300 { EAVt322300* vt; u8 pad[408]; };
struct EB322300;
struct EBVt322300 { void* p[3]; void (*dtor)(EB322300*); };
struct EB322300 { EBVt322300* vt; u8 pad[844]; };
struct X322300 { u32 vt; u8 pad[20]; u8 y[16]; };
struct O322300 { u32 vt; u8 pad[20]; u8 m24[416]; EA322300 a[1]; u8 p2[12]; EB322300 b[2]; X322300 x; };
void dk__Obj2D__dtor_base(O322300*);
void sa__MUSICAL_COMBO__dtor_delete(O322300* o);  // 0x00322300: definition moved into src/anon/unit_00321728.cpp

// --------------------
u8* func_002a9d68_2ab9c8() asm("func_002a9d68");
extern u8* D_0035f610_2ab9c8 asm("jm_new_info_flags");
u8* func_001a82b0_2ab9c8(u8*) asm("YS__TREASURE__TABLE__Each");
u8* func_001a80c8_2ab9c8(u16) asm("YS__ITEM_TABLE__Get");
s32 func_002764b0_2ab9c8(u8) asm("Tz__Jiminy__AreaWorld2JmWorld");
s32 Tz__JmNewInfo__isNaviHist(s32 key);  // 0x002ab9c8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct W2891f0 { u8 pad[392]; s32 f392; };
struct O2891f0 { s16 cur; u8 p2[2]; s16 n; u8 p6[12]; s16 off; u8 p20[2]; s16 max; u8 p24[13]; u8 b37; u8 p38[2]; W2891f0** w; u8 p44[4]; s16 (*tab)[4]; };
s32 test_bit_field32(O2891f0*);
void select_cursor_next_enabled(O2891f0*, O2891f0*, s16*);
void func_00138c10_2891f0(W2891f0*, s32) asm("func_00138c10");
void func_002891f0_def(O2891f0* o, s32 v, u8 flag, s32 a, s32 b) asm("Tz__Select__SetCurrent");
void func_002891f0_def(O2891f0* o, s32 v, u8 flag, s32 a, s32 b);  // 0x002891f0: definition moved into src/anon/unit_00288b00.cpp

// --------------------
struct E2aa4a8 { s8 k; u8 pad[11]; };
struct T2aa4a8 { u8 pad[8]; s32 n; u8 pad2[4]; E2aa4a8 e[1]; };
T2aa4a8* func_00294000_2aa4a8(s32) asm("func_00294000");
s32 func_00294268_2aa4a8(E2aa4a8*) asm("func_00294348");
extern u8* D_0035f610_2aa4a8 asm("jm_new_info_flags");
u8* func_002a9d68_2aa4a8() asm("func_002a9d68");
void Tz__JmNewInfo__CheckAlbum();  // 0x002aa4a8: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct T2b4dd0 { s16 h0; s16 h2; s16 h4; };
struct C2b4dd0 { u8 pad[20]; T2b4dd0* t; };
union G2b4dd0 { u8* p; u32 u; };
extern G2b4dd0 D_0035f654_2b4dd0 asm("cm_sl_warning_win");
extern C2b4dd0* D_0035f6cc_2b4dd0 asm("cm_sl_seq_num_tbl");
extern s32 D_0035f640_2b4dd0 asm("cm_sl_lay_unit_seq");
extern s32 D_0035f644_2b4dd0 asm("cm_sl_lay_unit_image");
extern u32 D_0035f664_2b4dd0 asm("cm_sl_layout");
union B2b4dd0 { u8 b; u32 u; };
extern B2b4dd0 D_0035f6d0_2b4dd0 asm("cm_sl_warning_win_wait");
void func_00139620(u8*);
void Tz__CmSLBase__SetupWarningWin(s32 code);  // 0x002b4dd0: definition moved into src/anon/unit_002b3ac8.cpp

// --------------------
struct E2ad390 { s8 k; u8 pad[11]; };
struct T2ad390 { u8 pad[8]; s32 n; u8 pad2[4]; E2ad390 e[1]; };
T2ad390* func_00294000_2ad390(s32) asm("func_00294000");
s32 func_00294268_2ad390(E2ad390*) asm("func_00294348");
extern u8* D_0035f620_2ad390 asm("jm_complete_flags");
union C2ad390 { s32 i; u32 u; };
extern C2ad390 D_0035f628_2ad390 asm("jm_complete_total");
extern s32 D_0035f62c_2ad390 asm("jm_complete_done");
void Tz__JmComplete__CheckAlbum();  // 0x002ad390: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct E2abe28 { s8 k; u8 pad[11]; };
struct T2abe28 { u8 pad[8]; s32 n; u8 pad2[4]; E2abe28 e[1]; };
T2abe28* func_00294000_2abe28(s32) asm("func_00294000");
s32 func_00294268_2abe28(E2abe28*) asm("func_00294268");
extern u8* D_0035f610_2abe28 asm("jm_new_info_flags");
u8* func_002a9d68_2abe28() asm("func_002a9d68");
void Tz__JmNewInfo__CheckStory();  // 0x002abe28: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
struct T2aa668 { u8 pad[8]; s32 n; };
T2aa668* func_00294000_2aa668(s32) asm("func_00294000");
s32 func_002aa5b8_2aa668(s32, s32) asm("Tz__JmNewInfo__GetAlbumWorldIdx");
extern u8* D_0035f610_2aa668 asm("jm_new_info_flags");
s32 Tz__JmNewInfo__isAlbumNew(s32 key, s32 nth);  // 0x002aa668: definition moved into src/anon/unit_002a99c8.cpp

// --------------------
extern u8 D_00361aa0_2c10e0[] asm("dk_wm_total_info_vtable");
extern u8 D_00347e60_2c10e0[] asm("dk_sprite_vtable");
extern u8 D_00347f98_2c10e0[] asm("dk_obj2d_vtable");
extern u8 D_0035eb98_2c10e0[] asm("tz_layout_vtable");
struct E2c10e0;
struct EVt2c10e0 { void* p[3]; void (*dtor)(E2c10e0*); };
struct E2c10e0 { EVt2c10e0* vt; u8 pad[404]; };
struct X2c10e0 { u32 vt; u8 pad[20]; u8 y[16]; };
struct Z2c10e0 { u32 vt; u8 pad[20]; u8 m24[24]; u8 m48[112]; u32 f160; };
struct O2c10e0 { u32 vt; u8 pad[24]; Z2c10e0 z; X2c10e0 y; u8 p2[368]; E2c10e0 b[3]; X2c10e0 x; u8 p3[368]; E2c10e0 a[2]; u8 p4[188 - 188]; };
extern struct O2c10e0* dk_wm_total_info_instance;
void func_00170950(u32);
void YI__LAYOUT__dtor(u8*);
void YI__IMAGE_FREEZE__dtor(u8*);
void dk__WM_TOTAL_INFO__dtor_2(O2c10e0* o);  // 0x002c10e0: definition moved into src/anon/unit_002c10e0.cpp

// --------------------
struct S28c198 { u8 pad[184]; u32 flags; void Set() { flags |= 8; } void Clr() { flags &= ~8; } };
struct W28c198 { u8 pad[24]; S28c198 sub; u8 pad2[436 - 24 - 188]; u32 f436; };
struct P28c198 { u8 pad[14080]; s32 free[32]; s32 n; };
extern P28c198* tz_menu_item_pool;
union C28c198 { s32 i; u32 u; };
extern C28c198 tz_menu_item_count;
u32 func_0023c4b8_28c198(u8*, u32) asm("func_0023c4b8");
u8* func_00236ca8_28c198(u32, u32) asm("func_00236ca8");
void Tz__MenuItem__start_2(W28c198*, u32, u32, u8*, u32, u32);
W28c198* Tz__MenuItem__start(u32 id, u32 a, u32 b, u32 bank, u32 c, u32 d);  // 0x0028c198: definition moved into src/anon/unit_0028bfc0.cpp


// --------------------
// 001cc220: find the first object in range that can be targeted and hand it over
struct O1cc220 { u8 pad[0x588]; u32 flags; u8 pad2[0x7f8 - 0x58c]; u32 flags2; };
s32 o1cc220_get_entry_id(void*) asm("_ZN2YS3OBJ12get_entry_idEv");
O1cc220* YS__BTLOBJ__Each(O1cc220*);
s32 c1cc220_00186ce8(O1cc220*) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");
s32 YS__BTLOBJ__is_reflect_motion(O1cc220*);
s32 c1cc220_001c7950(void*, O1cc220*, f32, f32) asm("YS__PRIZEEFFECT__can_get");
s32 YS__PRIZE_CA__on_get(O1cc220*, void*);
extern f32 k_prize_get_range;
// 001cc220: moved to src/anon/unit_001cc048.cpp


// --------------------
// 0014a500: per-frame update of the full-screen Ft4 sprite (store/load image, UVs, rotation)
extern u8 dk_blur_ft4[];
extern f32 dk_blur_rot_speed;
extern s32 dk_blur_rot_frames;
extern f32 dk_blur_rot_timer;
extern u8 dk_blur_enable;
extern u8 dk_blur_type;
extern u8 D_0034939e;
extern f32 dk_vsync_func_frame_time;
void f14a500_setRot(void*, f32) asm("_ZN2dk7Ft4Base6setRotEf");
f32 dk__Ft4Base__getRot(void*);
void f14a500_setGsTex0(void*, u64) asm("_ZN2dk7Ft4Base9setGsTex0Ey");
void dk__Ft4Base__setGsTex1(void*, s64);
void f14a500_setGsUV(void*, u64, u64, u64, u64) asm("_ZN2dk7Ft4Base7setGsUVEyyyy");
void dk__Ft4__drawPacket(void*);
void f14a500_setXY(void*, s16, s16) asm("_ZN2dk13RectParamBase5setXYEss");
void f14a500_loadImage(u32) asm("_ZN2dk9loadImageEj");
void f14a500_storeImage(void) asm("_ZN2dk10storeImageEv");
f32 f14a500_FixRadian(f32) asm("_ZN2YS4MATH9FixRadianEf");
void dk__Blur__update(void);  // 0014a500: moved to src/anon/unit_00149fa8.cpp


// --------------------
// 0015e070 / 0015e608: draw the queued 3D models with a snapshot of the current kn::Projection
// and kn::Camera (copied by value), then the overlay rects. Matrix product and lq/sq copies are VU0 asm.
// 4x4 float matrix (16-byte aligned rows), copied with lq/sq.
struct M15e608 {
    f32 m[4][4];
    M15e608() {}
    M15e608(const M15e608& o)
    {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
} __attribute__((aligned(16)));
struct V15e608 {
    f32 x, y, z, w;
    V15e608(const V15e608& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
static inline M15e608 Mul15e608(const M15e608& l, const M15e608& r)
{
    M15e608 d;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                 "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
                 "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
                 "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
                 : : "r"(&d), "r"(&l), "r"(&r) : "memory");
    return d;
}
// kn::Projection members at 128/192 (out-of-line copy ctor).
struct PM15e608;
void b15e_0031bae0(PM15e608*, const PM15e608*) asm("memcpy64");
struct PM15e608 {
    M15e608 m;
    PM15e608(const PM15e608& o) { b15e_0031bae0(this, &o); }
};
// Field types reproduce the original's alias sets (see batch_w1681.cpp).
struct H15e608 { void* p; };
union U15e608 { s32 i; s32* p; };
struct R15e608 { s32* begin; s32* end; } __attribute__((aligned(8)));
struct Proj15e608 {
    M15e608 world;
    f32 f40;
    H15e608 h44;
    void* p48;
    s32 i4c;
    U15e608 v50;
    void* p54;
    R15e608 r58;
    s32* p60;
    f32 f64, f68, f6c, f70, f74, f78;
    PM15e608 view;
    PM15e608 clip;
    Proj15e608(const Proj15e608& o) __attribute__((always_inline));
    ~Proj15e608();
};
void b15e_projDtor(Proj15e608*) asm("_ZN2kn10ProjectionD1Ev");
inline Proj15e608::~Proj15e608() { b15e_projDtor(this); }
inline Proj15e608::Proj15e608(const Proj15e608& o)
    : world(o.world), f40(o.f40), h44(o.h44), p48(o.p48), i4c(o.i4c), v50(o.v50), p54(o.p54), r58(o.r58), p60(o.p60),
      f64(o.f64), f68(o.f68), f6c(o.f6c), f70(o.f70), f74(o.f74), f78(o.f78), view(o.view), clip(o.clip) {}
extern u8 kn_camera_vtable;
struct Cam15e608 {
    u32 vt;
    M15e608 m;
    V15e608 a, b, c;
    f32 d;
    Cam15e608(const Cam15e608& o) : m(o.m), a((vt = (u32)&kn_camera_vtable, o.a)), b(o.b), c(o.c), d(o.d) {}
    ~Cam15e608();
} __attribute__((aligned(16)));
void b15e_camDtor(Cam15e608*) asm("_ZN2kn6CameraD1Ev");
inline Cam15e608::~Cam15e608() { b15e_camDtor(this); }
struct Model15e608 { u32 handle; u8 pad0[4]; u8 f8[16]; u64 f24; u64 f32; u8 pad1[88]; u8 f128[107]; u8 f235; u8 f236[33]; u8 f269; };
struct Rect15e608 { u8 pad[16]; };
struct Owner15e608 {
    u8 pad0[4];
    f32 z;
    Model15e608* models[18];
    Rect15e608 rect;
    u8 pad1[864 - 96];
    s32 nModels;
};
extern Rect15e608 D_004f3820;
extern u8 D_0034b280[];
Proj15e608* b15e_00106a18(s32) asm("kn__getProjection");
Cam15e608* b15e_00106a60(s32) asm("kn__getCamera");
void m15e608_swap(u32) asm("_ZN2kn8ModelObj10matrixSwapEv");
void b15e_0011cdf0(u32, M15e608*, void*, void*, u8) asm("kn__ModelObj__drawImmediate");
void r15e608_setXY(Rect15e608*, s16, s16) asm("_ZN2dk13RectParamBase5setXYEss");
void r15e608_setZ(Rect15e608*, u32) asm("_ZN2dk13RectParamBase4setZEj");
void r15e608_setWH(Rect15e608*, u16, u16) asm("_ZN2dk13RectParamBase14setWidthHeightEtt");
void r15e608_setColor(Rect15e608*, u8, u8, u8, u8) asm("_ZN2dk13RectParamBase8setColorEhhhh");
void r15e608_setPrim(Rect15e608*, u64) asm("_ZN2dk8RectBase9setGsPrimEy");
void r15e608_setFrame(Rect15e608*, u64) asm("_ZN2dk8RectBase10setGsFrameEy");
void r15e608_setZbuf(Rect15e608*, u64) asm("_ZN2dk8RectBase9setGsZbufEy");
void r15e608_setTex0(Rect15e608*, u64) asm("_ZN2dk8RectBase9setGsTex0Ey");
void b15e_0014b838(Rect15e608*) asm("rect_sprite_draw_packet");
void b15e_0014c350(Rect15e608*) asm("rect_sprite_draw_packet_2");
u64 b15e_00166148(u8*, s32, s32) asm("dk__Tim2__loadImage");
u32 b15e_00313bc0(f32) asm("__fixunssfsi");
// 0015e608: moved to src/anon/unit_0015e070.cpp

struct Owner15e070 {
    u8 pad0[4];
    f32 z;
    Model15e608* models[34];
    Rect15e608 rect;
    u8 pad1[416 - 160];
    Rect15e608 rect2;
    u8 pad2[1200 - 432];
    s32 nModels;
    s16 x; u8 pad3[2];
    s16 y; u8 pad4[2];
    u16 size;
};
// 0015e070: moved to src/anon/unit_0015e070.cpp


// --------------------
// 001a9c20: message window text layout: walk the encoded string, run control codes (colour, scale, icons, line feeds) and place characters
struct Font1a9c20 { s32 kind; u8 pad[13]; u8 height; u8 pad2[2]; s32 lineGap; bool IsRuby() { return kind == 4; } };
struct Style1a9c20 { s32 a; f32 scale; f32 alpha; s32 shift; s32 e, f; };
struct Ctx1a9c20 {
    Font1a9c20* font;
    s32 lines;
    s32 x;
    u32 y;
    s32 color;
    u8 pad0[4];
    f32 width;
    s32 count;
    Style1a9c20 style;
    s32 tab;
};
struct Cb1a9c20;
struct Cb1a9c20Vt { void* f[6]; void (*icon)(Cb1a9c20*, s32, s32, s32, u32); void* f7[4]; void (*sprite)(Cb1a9c20*, s32, s32, s32); void (*mark)(Cb1a9c20*, s32, u32, s32); };
struct Cb1a9c20 { Cb1a9c20Vt* vt; };
struct Out1a9c20 { s32 a, lines; };
struct Win1a9c20 {
    u32 flags;
    s32 msg;
    u8 pad0[16];
    Cb1a9c20* cb;
    u8 pad1[32];
    s32 defColor;
    u8 pad2[4];
    s32 baseX;
    u32 baseY;
    u8 pad3[16];
    f32 charW;
};
void YS__MESSAGE___get_page_size(u8*, s32, Style1a9c20*, Out1a9c20*);
s32 YS__MESSAGE__is_control_code(u8*, s32);
u8* YS__MESSAGE__each(u8*);
s32 font_space_table_entry(Win1a9c20*, Ctx1a9c20*, s32);
void YS__MESSAGE__STYLE__reset(Style1a9c20*);
s32* w1a9c20_FontStyleGet(s32, s32) asm("_ZN2YS9FONTSTYLE3GetEii");
s32 YS__MESSAGEDRAW__AlignDrawPos(Win1a9c20*, s32);
s32 YS__MESSAGE__get_max_size(Ctx1a9c20*, s32, u32, s32, s32);
s32 get_byte_from_global(s32);
s32 YS__MESSAGE__get_short(u8*, s32);
s32 message_decode_char(u8*, s32);
f32 YS__MESSAGE__STYLE__get_h_scale(Style1a9c20*);
s32 YS__MESSAGEDRAW__draw_letter(Win1a9c20*, Ctx1a9c20*, s32, u32, s32);
u8* YS__MESSAGEDRAW__draw_line(Win1a9c20* w, Ctx1a9c20* c, u8* p);  // 0x001a9c20: definition moved into src/anon/unit_001a9130.cpp



// --------------------
// 0010e368: camera/look-direction update by state (aim at a point or follow the message direction, zoom level hysteresis)
// VU0 macro-mode vector helpers (hand-written asm in the original math library)
struct V10e368 {
    f32 x, y, z, w;
    V10e368() {}
    V10e368& operator=(const V10e368& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V10e368 operator-(const V10e368& b) const
    {
        V10e368 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&b) : "memory");
        return r;
    }
    V10e368 operator*(f32 k) const
    {
        V10e368 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "f"(k) : "$8", "memory");
        return r;
    }
    V10e368& operator+=(const V10e368& b)
    {
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&b) : "memory");
        return *this;
    }
    f32 dot(const V10e368& o) const
    {
        f32 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(r) : "r"(this), "r"(&o) : "$8");
        return r;
    }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct Msg10e368 { f32 x; u8 pad[12]; V10e368 dir; V10e368 up; };
struct St10e368 { s32 f0; u32 state; };
struct O10e368 {
    u8 pad0[12];
    St10e368* st;
    u8 pad1[1360 - 16];
    V10e368 fwd;
    u8 pad2[2912 - 1376];
    s32 f2912;
    u8 pad3[2928 - 2916];
    s32 point;
    u8 pad4[4];
    s32 level;
    u32 flags;
    Msg10e368 msg;
    u8 pad5[3072 - 2992];
    V10e368 dir;
};
extern V10e368 D_00341720[];
void set_bit_and_fields(O10e368*, s32, f32);
V10e368* f10e368_attach(O10e368*) asm("YS__OBJ__get_pos");
f32 kn__FriendPersonality__getMoveRangeHi(s32, s32, s32, s32);
f32 kn__FriendPersonality__getMoveRangeLow(s32, s32, s32, s32);
f32 kn__Friend__getMoveSpeed(O10e368*, s32);
s32 kn__Friend__restrictedMove(O10e368* o, Msg10e368* m);  // 0x0010e368: definition moved into src/anon/unit_0010dee8.cpp


// --------------------
// 001112a8: party member AI tick (state fixups, choose a target, copy the camera vectors)
struct V1112a8 {
    f32 x, y, z, w;
    V1112a8& operator=(const V1112a8& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct St1112a8 { s32 f0; u32 state; };
struct Fr1112a8 {
    u8 pad0[12];
    St1112a8* st;
    V1112a8 pos;
    V1112a8 rot;
    u8 pad1[352 - 48];
    u32 f352;
    u8 pad2[1632 - 356];
    u64 f1632;
    u8 pad3[2040 - 1640];
    u32 f2040;
    u8 pad4[2064 - 2044];
    s32 f2064;
    u8 pad5[2924 - 2068];
    s32 f2924;
    u8 pad6[2940 - 2928];
    u32 flags;
    f32 f2944;
    u8 pad7[3072 - 2948];
    V1112a8 dir;
    u8 pad8[3104 - 3088];
    V1112a8 up;
    u8 pad9[3288 - 3120];
    s32 f3288;
    bool isA() { if (f352 & 4) return true; return false; }
    bool isB() { if (f352 & 8) return true; return false; }
    bool isC() { if (f352 & 0x10) return true; return false; }
    bool busy() { return isA() || isB() || isC(); }
};
extern Fr1112a8* g1112a8_leader asm("kn_friend_party_chara");
void f1112a8_setState(Fr1112a8*, s32) asm("func_0016bd60");
s32 kn__FriendLayout__is_state_16_12_15(Fr1112a8*);
s32 is_field912_set(Fr1112a8*);
void kn__Friend__updateTarget(Fr1112a8*, s32);
f32 fabsf(f32);
s32 func_001917c0(void);
void kn_friend_roll_magic_flag(Fr1112a8*);
void kn__Friend__updateEmergencyTarget(Fr1112a8*);
s32 kn__Friend__emergencyAction(Fr1112a8*);
void kn__Friend__battleAction(Fr1112a8*);
void kn__Friend__followPlayer(Fr1112a8*);
void kn__Friend__adjustSpeed(Fr1112a8*);
void func_00140dc0(void);
void kn__Friend__normal_exec(Fr1112a8* o);  // 0x001112a8: definition moved into src/anon/unit_00110b00.cpp


// --------------------
// 001dfa38: effect object per-frame update (attach/transform, spawn the linked effect after the delay, end conditions)
struct H1dfa38 { u8 pad[8]; s32 bits; };
struct Def1dfa38 { u8 pad[16]; u32 flags; u8 pad2[4]; s32 effect; };
struct Src1dfa38 { u16 f0; u16 flags; };
struct O1dfa38 {
    u8 pad[64];
    H1dfa38* h;
    Def1dfa38* def;
    s32 f72;
    f32 time;
    f32 delay;
    s32 effect;
    Src1dfa38* src;
    union { u32 flags; struct { u32 local : 1; u32 rest : 31; } fb; };
};
void ryj__PAX__MANAGER__bind_camera(O1dfa38*);
void ryj__PAX__MANAGER__get_obj_data(O1dfa38*);
void ryj__PAX__MANAGER__bind(O1dfa38*);
s32 func_001dc9f0(H1dfa38*);
void ryj__PAX__MANAGER__set_obj_color(O1dfa38*, s32);
void ryj__PAX__MANAGER__set_bg_color(O1dfa38*, s32);
void ryj__PAX__MANAGER__set_obj_fade(O1dfa38*);
void ryj__PAX__update_se_pos(O1dfa38*);
void* f1dfa38_pos(H1dfa38*) asm("func_001dc5f8");
s32 f1dfa38_effect(s32, void*) asm("sound_create_se_at_pos");
s32 ryj__PAX__MANAGER__bind_effect_off(O1dfa38*);
void ryj__PAX__MANAGER__system_delete(O1dfa38*);
void ryj__PAX__MANAGER__exec(O1dfa38* o);  // 0x001dfa38: definition moved into src/anon/unit_001deb58.cpp


// --------------------
// 0010a1d0: draw queued 2D image entries (GS alpha/test setup with libgraph-style register packing, pre/post callbacks)
#define GS_SET_RGBAQ(r, g, b, a, q) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)(q) << 32))
#define GS_SET_FOGCOL(r, g, b) ((u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16))
struct L4_10a1d0 { u8 pad[4]; s32 id; };
struct L3_10a1d0 { u8 pad[4]; L4_10a1d0* l4; };
struct Img10a1d0 { u8 pad[20]; L3_10a1d0* l3; };
struct E10a1d0;
typedef void (*Cb10a1d0)(E10a1d0*, s32);
struct E10a1d0 {
    Img10a1d0* img;
    s32 f4, f8, f12;
    E10a1d0* next;
    u8 pad0[4];
    s32 f24;
    u8 r, g, b, a;
    u8 fr, fg, fb;
    u8 pad1[5];
    u64 alpha;
    u64 test;
    u8 pad2[24];
    Cb10a1d0 pre;
    Cb10a1d0 post;
};
extern s32 kn_vu1draw_pass_id;
extern u8 kn_vu1draw_context[];
u32 f10a1d0_w(s32, s32, u8) asm("gs_alpha_for_blend_mode");
u32 f10a1d0_h(s32, s32, u8) asm("gs_test_for_blend_mode");
void kn__VU1DrawContext__setPacket(u8*, s32, u64, u64, u32, u32, u64, u64);
s32 f10a1d0_draw(Img10a1d0*, s32*, s32, s32, s32, s32) asm("kn__ModelObj__draw_");
void kn__Vif1__addFlushTag(void);
void vu1draw_draw_image_list(E10a1d0* e);  // 0010a1d0: moved to src/anon/unit_00109c30.cpp


// --------------------
// 00115c08: decompose a model node into screen-space scale / rotation / position (inverse node * matrix, view, camera)
#define W115c08_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W115c08Vec {
    f32 x, y, z, w;
    W115c08Vec() {}
    W115c08Vec(const W115c08Vec& o) { W115c08_QCOPY(this, &o); }
    W115c08Vec& operator=(const W115c08Vec& o) { if (this != &o) W115c08_QCOPY(this, &o); return *this; }
    void zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    void unit() { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(this) : "memory"); }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct W115c08Mtx {
    W115c08Vec r0, r1, r2, r3;
    W115c08Mtx() {}
    W115c08Mtx(const W115c08Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W115c08Mtx& operator=(const W115c08Mtx& o) {
        if (this != &o) {
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
    // inverse of a rigid (orthonormal) transform in place: transpose + negated translation
    void invOrtho() {
        asm volatile(".set noreorder\n\t"
                 "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * matrix (each column of b transformed by this).
    W115c08Mtx operator*(const W115c08Mtx& b) const {
        W115c08Mtx o;
        const W115c08Mtx& a = *this;
        asm volatile(".set noreorder\n\t"
                     "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
                     "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
                     : : "r"(&o), "r"(&a), "r"(&b) : "memory");
        return o;
    }
    // general 4x4 inverse in place (affine: cofactors via outer products, 1/det in Q)
    void inverse() {
        asm volatile(".set noreorder\n\t"
            "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t"
            "vopmula.xyz ACC, $vf2, $vf3\n\tvopmsub.xyz $vf5, $vf3, $vf2\n\t"
            "vopmula.xyz ACC, $vf3, $vf1\n\tvopmsub.xyz $vf6, $vf1, $vf3\n\t"
            "vopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf7, $vf2, $vf1\n\t"
            "vmul.xyz $vf8, $vf1, $vf5\n\tvmul.xyz $vf1, $vf4, $vf5\n\tvmul.xyz $vf2, $vf4, $vf6\n\tvmul.xyz $vf3, $vf4, $vf7\n\t"
            "vaddy.x $vf8, $vf8, $vf8y\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddx.y $vf2, $vf2, $vf2x\n\tvaddx.z $vf3, $vf3, $vf3x\n\t"
            "vaddz.x $vf8, $vf8, $vf8z\n\tvaddz.x $vf4, $vf1, $vf1z\n\tvaddz.y $vf4, $vf2, $vf2z\n\tvaddy.z $vf4, $vf3, $vf3y\n\t"
            "vdiv Q, $vf0w, $vf8x\n\t"
            "qmfc2 $8, $vf5\n\tqmfc2 $9, $vf6\n\tqmfc2 $10, $vf7\n\tqmfc2 $11, $vf0\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\tvwaitq\n\t"
            "vmulq.wxyz $vf1, $vf1, Q\n\tvmulq.wxyz $vf2, $vf2, Q\n\tvmulq.wxyz $vf3, $vf3, Q\n\tvmulq.xyz $vf4, $vf4, Q\n\t"
            "sqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * column vector.
    W115c08Vec operator*(const W115c08Vec& v) const {
        W115c08Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct O115c08 { u8 pad0[4]; void* model; u8 pad1[1656]; W115c08Mtx view; };
void f115c08_node(void*, s32, W115c08Mtx*) asm("YS__OBJ__get_bone_matrix");
s32 kn__getProjection(u8);
f32 func_001070a0(s32);
u8* kn__getCamera(u8);
void f115c08_euler(W115c08Mtx*, W115c08Vec*) asm("fmatrix_to_euler_nearest");
f32 func_0017ce10(f32);
void kn__Stitch__stitch2world(O115c08* o, W115c08Mtx* m, W115c08Vec* scaleOut, W115c08Vec* rotOut, W115c08Vec* posOut, u8 cam);  // 0x00115c08: definition moved into src/anon/unit_00114a90.cpp


// --------------------
// 001161c8: like 00115c08 for the party leader model (scale normalised before the camera inverse)
#define W1161c8_QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct W1161c8Vec {
    f32 x, y, z, w;
    W1161c8Vec() {}
    W1161c8Vec(const W1161c8Vec& o) { W1161c8_QCOPY(this, &o); }
    W1161c8Vec& operator=(const W1161c8Vec& o) { if (this != &o) W1161c8_QCOPY(this, &o); return *this; }
    void zero() { asm volatile(".set noreorder\n\tvsub.wxyz $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(this) : "memory"); }
    void unit() { asm volatile("sqc2 $vf0, 0(%0)" : : "r"(this) : "memory"); }
    f32 normalize()
    {
        f32 len;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder" : "=f"(len) : "r"(this) : "$8", "memory");
        return len;
    }
} __attribute__((aligned(16)));
struct W1161c8Mtx {
    W1161c8Vec r0, r1, r2, r3;
    W1161c8Mtx() {}
    W1161c8Mtx(const W1161c8Mtx& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    W1161c8Mtx& operator=(const W1161c8Mtx& o) {
        if (this != &o) {
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                         "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        }
        return *this;
    }
    // inverse of a rigid (orthonormal) transform in place: transpose + negated translation
    void invOrtho() {
        asm volatile(".set noreorder\n\t"
                 "lq $8, 0(%0)\n\tlq $9, 16(%0)\n\tlq $10, 32(%0)\n\tqmfc2 $11, $vf0\n\tlqc2 $vf4, 48(%0)\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vmulax.xyz ACC, $vf1, $vf4x\n\tvmadday.xyz ACC, $vf2, $vf4y\n\tvmaddz.xyz $vf4, $vf3, $vf4z\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\t"
            "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * matrix (each column of b transformed by this).
    W1161c8Mtx operator*(const W1161c8Mtx& b) const {
        W1161c8Mtx o;
        const W1161c8Mtx& a = *this;
        asm volatile(".set noreorder\n\t"
                     "lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\t"
                     "lqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
                     "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
                     "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)\n\t.set reorder"
                     : : "r"(&o), "r"(&a), "r"(&b) : "memory");
        return o;
    }
    // general 4x4 inverse in place (affine: cofactors via outer products, 1/det in Q)
    void inverse() {
        asm volatile(".set noreorder\n\t"
            "lqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 16(%0)\n\tlqc2 $vf3, 32(%0)\n\tlqc2 $vf4, 48(%0)\n\t"
            "vopmula.xyz ACC, $vf2, $vf3\n\tvopmsub.xyz $vf5, $vf3, $vf2\n\t"
            "vopmula.xyz ACC, $vf3, $vf1\n\tvopmsub.xyz $vf6, $vf1, $vf3\n\t"
            "vopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf7, $vf2, $vf1\n\t"
            "vmul.xyz $vf8, $vf1, $vf5\n\tvmul.xyz $vf1, $vf4, $vf5\n\tvmul.xyz $vf2, $vf4, $vf6\n\tvmul.xyz $vf3, $vf4, $vf7\n\t"
            "vaddy.x $vf8, $vf8, $vf8y\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddx.y $vf2, $vf2, $vf2x\n\tvaddx.z $vf3, $vf3, $vf3x\n\t"
            "vaddz.x $vf8, $vf8, $vf8z\n\tvaddz.x $vf4, $vf1, $vf1z\n\tvaddz.y $vf4, $vf2, $vf2z\n\tvaddy.z $vf4, $vf3, $vf3y\n\t"
            "vdiv Q, $vf0w, $vf8x\n\t"
            "qmfc2 $8, $vf5\n\tqmfc2 $9, $vf6\n\tqmfc2 $10, $vf7\n\tqmfc2 $11, $vf0\n\t"
            "pextlw $12, $9, $8\n\tpextuw $13, $9, $8\n\tpextlw $14, $11, $10\n\tpextuw $15, $11, $10\n\t"
            "pcpyld $8, $14, $12\n\tpcpyud $9, $12, $14\n\tpcpyld $10, $15, $13\n\t"
            "qmtc2 $8, $vf1\n\tqmtc2 $9, $vf2\n\tqmtc2 $10, $vf3\n\t"
            "vsub.xyz $vf4, $vf0, $vf4\n\tvwaitq\n\t"
            "vmulq.wxyz $vf1, $vf1, Q\n\tvmulq.wxyz $vf2, $vf2, Q\n\tvmulq.wxyz $vf3, $vf3, Q\n\tvmulq.xyz $vf4, $vf4, Q\n\t"
            "sqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)\n\tsqc2 $vf4, 48(%0)\n\t.set reorder"
            : : "r"(this) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
    }
    // VU0 matrix * column vector.
    W1161c8Vec operator*(const W1161c8Vec& v) const {
        W1161c8Vec o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
s32 f1161c8_cam(u8) asm("kn__getProjection");
f32 f1161c8_fov(s32) asm("func_001070a0");
u8* f1161c8_camm(u8) asm("kn__getCamera");
struct O1161c8 { u8 pad0[1792]; W1161c8Mtx view; };
void* func_00111e38(s32);
void f1161c8_node(void*, s32, W1161c8Mtx*) asm("YS__OBJ__get_bone_matrix");
void f1161c8_euler(W1161c8Mtx*, W1161c8Vec*) asm("fmatrix_to_euler_nearest");
void kn__Stitch__player2world(O1161c8* o, W1161c8Mtx* m, W1161c8Vec* scaleOut, W1161c8Vec* rotOut, W1161c8Vec* posOut, u8 cam);  // 0x001161c8: definition moved into src/anon/unit_00114a90.cpp


// --------------------
// 00119830: spawn the attack effects for a party move kind and scatter extra hits around the camera target
struct V119830 {
    f32 x, y, z, w;
    V119830() {}
    V119830(const V119830& o) { asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V119830& operator=(const V119830& o)
    {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct Handle119830;
s32 f119830_ok(Handle119830*) asm("func_00190140");
s32 func_001901c0(Handle119830*);
struct Handle119830 {
    s32 id;
    bool valid() { return f119830_ok(this) && id != 0; }
};
struct Model119830 { u8 pad0[268]; u32 f268; u8 pad1[2548 - 272]; Handle119830 h; };
struct Who119830 { u8 pad0[4]; Model119830* model; u8 pad1[1928 - 8]; s32 count; };
void* func_00111e38(s32);
void* kn__Stitch__startEffect(Who119830*, s32, void*, s32, s32, s32, s32, s32);
void entry64_set_bit10(Who119830*, void*);
void kn__Stitch__set_target(Who119830*);
void* f119830_cam(s32) asm("kn__getCamera");
void kn__Camera__getPosition(void*, V119830*);
f32 kn__Friend__getFRand(void);
void kn__Friend__strike_2(Model119830*, V119830*, Handle119830*, s32, s32, s32);
void kn__Stitch__shotEffect(Who119830* w, s32 kind);  // 0x00119830: definition moved into src/anon/unit_001195a8.cpp


struct V11ca20 {
    f32 x, y, z, w;
    V11ca20() {}
    V11ca20(const V11ca20& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
    V11ca20& operator*=(f32 s) {
        asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(this), "f"(s) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
struct M11ca20 {
    V11ca20 r[4];
    M11ca20() {}
    M11ca20(const M11ca20& o) {
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
    }
    M11ca20& operator=(const M11ca20& o) {
        if (this != &o)
            asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\tsq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                         : : "r"(this), "r"(&o) : "$8", "$9", "$10", "$11", "memory");
        return *this;
    }
    static void mul(M11ca20* o, const M11ca20* a, const M11ca20* b) {
        asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf6, 16(%2)\n\tlqc2 $vf7, 32(%2)\n\tlqc2 $vf8, 48(%2)\n\t"
            "vmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf6x\n\tvmadday.wxyz ACC, $vf2, $vf6y\n\tvmaddaz.wxyz ACC, $vf3, $vf6z\n\tvmaddw.wxyz $vf6, $vf4, $vf6w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf7x\n\tvmadday.wxyz ACC, $vf2, $vf7y\n\tvmaddaz.wxyz ACC, $vf3, $vf7z\n\tvmaddw.wxyz $vf7, $vf4, $vf7w\n\t"
            "vmulax.wxyz ACC, $vf1, $vf8x\n\tvmadday.wxyz ACC, $vf2, $vf8y\n\tvmaddaz.wxyz ACC, $vf3, $vf8z\n\tvmaddw.wxyz $vf8, $vf4, $vf8w\n\t"
            "sqc2 $vf5, 0(%0)\n\tsqc2 $vf6, 16(%0)\n\tsqc2 $vf7, 32(%0)\n\tsqc2 $vf8, 48(%0)" : : "r"(o), "r"(a), "r"(b) : "memory");
    }
    M11ca20 operator*(const M11ca20& b) const {
        M11ca20 o;
        mul(&o, this, &b);
        return o;
    }
} __attribute__((aligned(16)));
struct XfB11ca20 {
    u32 vt;
    M11ca20 m;
    XfB11ca20(const XfB11ca20& o) : m(o.m) { vt = (u32)&kn_camera_vtable; }
};
struct Xf11ca20 : XfB11ca20 {
    V11ca20 a, b, c;
    f32 s;
};
struct Hdr11ca20 { s16 kind; u8 pad[2]; u32 count; s32 off[1]; };
struct Res11ca20 { u8 pad0[60]; Hdr11ca20* hdr; u8 b64; u8 pad1[11]; M11ca20* xf; };
struct Seq11ca20 { s32 id; };
struct Mdl11ca20;
struct Mdl11ca20 {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17();
    virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22();
    virtual s32 frames(s32);
    Seq11ca20* seq;
    u8 pad[4];
    u32 flags;
};
struct Self11ca20 {
    u8 pad0[20];
    Mdl11ca20* mdl;
    u8 pad1[64 - 24];
    M11ca20 world;
    M11ca20 local;
    M11ca20 xf;
    u8 pad2[256 - 256];
    s32 nframes;
    s32 base;
    s32* tbl;
};
Mdl11ca20* kn__ModelMulti__getModel(Mdl11ca20*, u32);
s32 kn__ModelMulti__getGroupNumOffset(Mdl11ca20*, u32);
Res11ca20* kn__VU1Draw__draw(Self11ca20*, s32, Mdl11ca20*, s32*, s32);
Xf11ca20* f11ca20_get(s32) asm("kn__getCamera");
void f11ca20_submit(Xf11ca20*) asm("func_001070e8");
Res11ca20* kn__ModelObj__draw(Self11ca20* s, const M11ca20* w, const M11ca20* l, s32 arg, u32 idx);  // 0x0011ca20: definition moved into src/anon/unit_0011c128.cpp

struct V125860 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct M125860 { V125860 r[4]; };
static inline void lerp125860(V125860* d, const V125860* a, const V125860* b, f32 t)
{
    asm volatile(".set noreorder
	lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tmfc1 $8, %3\n\tqmtc2 $8, $vf3\n\tvaddw.x $vf4, $vf0, $vf0w\n\tvsub.x $vf4, $vf4, $vf3\n\tvmulax.wxyz ACC, $vf2, $vf3x\n\tvmaddx.wxyz $vf1, $vf1, $vf4x\n\tsqc2 $vf1, 0(%0)\n\t.set reorder"
                 : : "r"(d), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}
static inline f32 dot125860(const V125860* a, const V125860* b)
{
    f32 r;
    asm volatile(".set noreorder
	lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(r) : "r"(a), "r"(b) : "$8");
    return r;
}
static inline f32 norm125860(V125860* v)
{
    f32 r;
    asm volatile(".set noreorder
	lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)\n\t.set reorder"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
static inline void cross125860(V125860* d, const V125860* a, const V125860* b)
{
    asm volatile(".set noreorder
	lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf3, $vf0, $vf0\n\tvopmula.xyz ACC, $vf1, $vf2\n\tvopmsub.xyz $vf3, $vf2, $vf1\n\tsqc2 $vf3, 0(%0)\n\t.set reorder"
                 : : "r"(d), "r"(a), "r"(b) : "memory");
}
void matrix_lerp_orthonormal_best_axis(M125860* d, const M125860* a, const M125860* b, f32 t);  // 0x00125860: definition moved into src/anon/unit_00123990.cpp

struct V14e8b8 {
    f32 x, y, z, w;
    V14e8b8() {}
    V14e8b8& operator=(const V14e8b8& o) {
        if (this != &o) asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
    V14e8b8 operator+(const V14e8b8& o) const {
        V14e8b8 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(this), "r"(&o) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct M14e8b8 {
    V14e8b8 r[4];
    V14e8b8 operator*(const V14e8b8& v) const {
        V14e8b8 o;
        asm volatile(".set noreorder\n\tlqc2 $vf5, 0(%2)\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 16(%1)\n\tlqc2 $vf3, 32(%1)\n\tlqc2 $vf4, 48(%1)\n\tvmulax.wxyz ACC, $vf1, $vf5x\n\tvmadday.wxyz ACC, $vf2, $vf5y\n\tvmaddaz.wxyz ACC, $vf3, $vf5z\n\tvmaddw.wxyz $vf5, $vf4, $vf5w\n\tsqc2 $vf5, 0(%0)\n\t.set reorder" : : "r"(&o), "r"(this), "r"(&v) : "memory");
        return o;
    }
} __attribute__((aligned(16)));
struct Pad14e8b8 { u8 pad0[8]; u64 flags; u8 pad1[36 - 16]; f32 stick; u8 pad2[4]; f32 scale; };
struct Cam14e8b8 {
    V14e8b8 eye;
    V14e8b8 at;
    u8 pad32[76 - 32];
    f32 f76;
    f32 f80;
    u8 pad84[96 - 84];
    V14e8b8 tgt;
    u8 pad112[128 - 112];
    V14e8b8 pos;
    u8 pad144[192 - 144];
    f32 yaw;
    f32 pitch;
};
extern void* dk_fps_camera_target;
extern f32 dk_fps_camera_height;
extern f32 dk_vsync_func_frame_time;
s32 c14e8b8_19ba60(void*) asm("YS__OBJ__is_exist");
void func_0014ebd8();
void dk__ObjCamera__setDefaultFovRoll(Cam14e8b8*);
V14e8b8* c14e8b8_16c028(void*) asm("YS__OBJ__get_pos");
Pad14e8b8* c14e8b8_167f18(s32) asm("func_00167f18");
void fpscamera_calc_look_angles(Cam14e8b8*);
void dk__FPSCamera__clamp(Cam14e8b8*);
void c14e8b8_11b6a8(M14e8b8*) asm("fmatrix_set_identity");
void c14e8b8_11b6d8(M14e8b8*, f32) asm("func_0011b6d8");
void c14e8b8_11b720(M14e8b8*, f32) asm("func_0011b720");
s32 cameraconfig_is_yaw_dec(Pad14e8b8*);
s32 cameraconfig_is_yaw_inc(Pad14e8b8*);
s32 cameraconfig_is_pitch_inc(Pad14e8b8*);
s32 cameraconfig_is_pitch_dec(Pad14e8b8*);
f32 func_0017ce10(f32);
f32 fabsf(f32);
void c14e8b8_def(Cam14e8b8* c) asm("dk__FPSCamera__update");
// 0014e8b8: moved to src/harata/libdk/fpscamera.cpp

// Static init/destroy of six 2-element global arrays (gcc's __static_initialization_and_destruction_0).
struct W1633Big { u8 pad[256]; };                       // ctor 00106ab8, dtor 00106ac8
struct W1633Virt { void (**vtbl)(W1633Virt*); u8 pad[140]; }; // ctor 001070c8, virtual dtor
extern W1633Big w1633_003a7b70[2] asm("kn_projection_multi");
extern W1633Big w1633_003a7d70[2] asm("kn_projection_single");
extern W1633Virt w1633_003a7f70[2] asm("kn_camera_multi");
extern W1633Virt w1633_003a8090[2] asm("kn_camera_single");
extern W1633Big w1633_003a81b0[2] asm("kn_projection_saved");
extern W1633Virt w1633_003a83b0[2] asm("kn_camera_saved");
void w1633_00106ab8(W1633Big*) asm("kn__Projection__Projection");
void w1633_00106ac8(W1633Big*) asm("func_00106ac8");
void w1633_001070c8(W1633Virt*) asm("kn__Camera__Camera");

void camera_static_init_destruct(int init, int prio) asm("_Z27camera_static_init_destructii");
// 00107d20: moved to src/naka/libkn/camera.cpp


} // extern "C"

extern "C" {
struct Font1aa0a8 { s32 kind; bool IsRuby() { return kind == 4; } };
struct Style1aa0a8 { s32 a; f32 scale; f32 alpha; s32 shift; s32 e, f; };
struct Ctx1aa0a8 {
    Font1aa0a8* font;
    s32 lines;
    s32 x;
    u32 y;
    u32 color;
    u32 shadow;
    f32 width;
    s32 count;
    Style1aa0a8 style;
};
struct Win1aa0a8 { u8 pad[76]; f32 fade; };
extern s32 D_00350a18[4];
s32 a0a8_001aa310(Win1aa0a8*, Ctx1aa0a8*, s32) asm("font_space_table_entry");
s32 font_packet_make_italic(Ctx1aa0a8*, s32, u32, u32, s32);
s32 font_packet_put_glyph(Ctx1aa0a8*, s32, u32, u32, s32);
u32 YS__FONT__get_width(Font1aa0a8*, s32);
f32 a0a8_00192fb8(Style1aa0a8*) asm("YS__MESSAGE__STYLE__get_h_scale");
u32 __fixunssfsi(f32);
s32 YS__MESSAGEDRAW__draw_letter(Win1a9c20* w_, Ctx1a9c20* c_, s32 x, u32 y, s32 ch);  // 0x001aa0a8: definition moved into src/anon/unit_001a9130.cpp
} // extern "C"
