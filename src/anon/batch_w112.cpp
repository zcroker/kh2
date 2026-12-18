/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system.
 * Not in the current build list (no object file is made from it); 10 unit files note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 * Functions: func_00105110, func_00106450, vsub, vdot, QvCopy, MtxCopy, MtxInverse, B4, B2, U0 and
 *   4 more.
 */
#include "../common/types.h"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
extern "C" {
Vec4* YS__OBJ__get_pos(void*);  // obj_get_attach_or_alt
f32 fabsf(f32);  // fabsf
}

// ---- 001011e0
namespace n001011e0 {
struct EhObj { u32 pc_begin, tbase, dbase, u; u64 sorted : 1, from_array : 1, mixed : 1, encoding : 8, count : 21; };
struct EhFde { u32 length; s32 cie; u8 pc_begin[8]; };
extern "C" {
u32 base_from_object(u8, EhObj*);  // classify_subtype
s32 get_cie_encoding(void*);
u8* fde_read_encoded_value_with_base(u8, u32, u8*, u32*);
u32 fde_size_of_encoded_value(u8);  // classify_arg_masked3
// linear_search_fdes: walks an FDE list for the entry covering pc.
EhFde* linear_search_fdes(EhObj* ob, EhFde* fde, u32 pc);  // 0x001011e0: definition moved into src/libgcc/unwind-dw2-fde.c
}
}

// ---- 00110b00
namespace n00110b00 {
struct RayQ { Vec4 a, b, c, hit; u8 pad[48]; u64 on : 1, rest : 33, hitflag : 1, rest2 : 29; u8 pad2[24]; };
extern "C" {
extern u8 D_003a9250[];
extern u8* kn_friend_party_chara;
s32 w146730(void*, u32) asm("_Z25aabbox_transform_verticesjjjj");
void func_00319e90(RayQ*, void*);
void dk__Octree__collisionToMap(RayQ*);
}
static inline void vsub(Vec4* d, const Vec4* a, const Vec4* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 vdot(const Vec4* a, const Vec4* b) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvmul.xyz $vf1, $vf1, $vf2\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tqmfc2 $8, $vf1\n\tmtc1 $8, %0" : "=f"(r) : "r"(a), "r"(b) : "$8");
    return r;
}
static inline void QvCopy(Vec4* d, Vec4* s) { if (d != s) QCOPY(d, s); }
extern "C" {
// Checks whether pos is in front of / reachable from the object with a ground ray test.
s32 kn__Friend__canWarp(u8* o, Vec4* pos, u32 a2);  // 0x00110b00: definition moved into src/anon/unit_00110b00.cpp
}
}

// ---- 0011e450
namespace n0011e450 {
struct Node { void** vt; };
struct Alloc { void** vt; };
struct Owner { u8 pad[16]; Alloc* alloc; u8 pad2[36]; Node* list; };
typedef Node* (*AllocFn)(Alloc*, u32, u32);
typedef void (*LoadFn)(Node*, void*);
extern "C" {
void* func_00132350(Node*);
void* kn__Chunk__searchChunkData(void*, u32);
void* kn__Chunk__getNext(void*);
void kn__TEXAnmWork__TEXAnmWork(Node*, void*);
void kn__UVScrollWork__ctor(Node*, void*);
void func_00132358(Node*, Node*);
// Builds TEXA (texture) and UVSC (uv scroll) nodes from a chunk list and appends them to the owner's list.
void kn__ModelObj__addAnimation(Owner* o, void* c);  // 0x0011e450: definition moved into src/anon/unit_0011c128.cpp
}
}

// ---- 00142940
namespace n00142940 {
struct Mtx { f32 m[16]; } __attribute__((aligned(16)));
static inline void MtxCopy(Mtx* d, const Mtx* s) {
    if (d != s)
        asm volatile("lq $8, 0(%1)\n\tlq $9, 16(%1)\n\tlq $10, 32(%1)\n\tlq $11, 48(%1)\n\t"
                     "sq $8, 0(%0)\n\tsq $9, 16(%0)\n\tsq $10, 32(%0)\n\tsq $11, 48(%0)"
                     : : "r"(d), "r"(s) : "$8", "$9", "$10", "$11", "memory");
}
// In-place inverse of an affine matrix (VU0).
static inline void MtxInverse(Mtx* m) {
    asm volatile(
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
        "vmulq.xyzw $vf1, $vf1, Q\n\tvmulq.xyzw $vf2, $vf2, Q\n\tvmulq.xyzw $vf3, $vf3, Q\n\tvmulq.xyz $vf4, $vf4, Q\n\t"
        "sqc2 $vf1, 0(%0)\n\tsqc2 $vf2, 16(%0)\n\tsqc2 $vf3, 32(%0)\n\tsqc2 $vf4, 48(%0)"
        : : "r"(m) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
struct Xf { u8 pad[80]; Mtx world; Mtx inv; u8 pad3[1]; u8 identity; };
extern "C" {
// Sets the world matrix (flagging identity) and its inverse; m is inverted in place.
void dk__OctCollFile__setMatrix(Xf* o, Mtx* m);  // 0x00142940: definition moved into src/anon/unit_00141458.cpp
}
}

// ---- 00147aa8
namespace n00147aa8 {
struct Ob { u8 pad[56]; u32 f56; u8 pad1[4]; u8 f64[184]; u32 flags; u8 pad2[4]; u32 f256; u8 pad3[10]; u8 state[4]; };
struct Mgr { u8 pad[3152]; s32 cnt[(21356 - 3152) / 4]; s32 idx; };
extern "C" {
void lightset_calc_local_directions(u32, u8*, u32);
s32 dk_octdrawfile_is_near_object(Mgr*, Ob*, f32);
void dk_octdrawfile_collect_tree(Mgr*, Ob*, f32);
void dk_octdrawfile_collect_tree_grouped(Mgr*, Ob*, f32);
void dk__OctDrawFile__drawModel(Mgr*, Ob*);
}
extern "C" {
// Per-frame update of an entry: refreshes it, then queues it (bounded at 16 per slot) by state.
void dk_octdrawfile_update_object(Mgr* m, Ob* o, f32 t);  // 0x00147aa8: definition moved into src/anon/unit_00147140.cpp
}
}

// ---- 00157ae0
namespace n00157ae0 {
struct Cfg { u8 pad[384]; u32 f384, f388; };
struct Wk { u8 pad[1164]; Cfg* cfg; };
extern "C" {
s32 YS__SHEET__is_mpdrive(Cfg*);
f32 YS__SHEET__mpdrive_ratio(Cfg*);
s32 func_00158250(u8*);
s32 dk__GAUGE_PLAYER__getDriveLoopSqNum(u8*);
void func_00138c10(u8*, s32);
void gauge_player_hide_overlay_sprite(u8*);
void gauge_player_show_overlay_sprite(u8*);
void gauge_player_set_bar_scale(u8*, u32, u32);
void gauge_player_set_bar_scale_f(u8*, u32, f32);
void func_001395a8(u8*);
}
extern "C" {
// Picks one of two motion sets (by mode) and applies both blend slots.
// 00157ae0: moved to src/anon/unit_00157688.cpp
}
}

// ---- 00179fd0
namespace n00179fd0 {
extern "C" {
u32 func_00167f18(u32);
void* func_001050d8(u32);
void Ti__MGOarashiPlayer__MGOarashiPlayer(void*, u32*, u32, u32, f32);
void Ti__MGHachimitsuPlayer__MGHachimitsuPlayer_2(void*, u32*, u32, u32, f32);
void Ti__MGJumpPooh__MGJumpPooh(void*, u32*, u32, u32, f32);
void YS__LMPLAYER__LMPLAYER(void*, u32*, u32, u32, f32);
void YS__NMPLAYER__NMPLAYER(void*, u32*, u32, u32, f32);
void YS__TRPLAYER__TRPLAYER(void*, u32*, u32, u32, f32);
void YS__SORA__SORA(void*, u32*, u32, u32, u32, f32);
}
extern "C" {
// 00179fd0: moved to src/yasui/libys/player.cpp
}
}

// ---- 001975a0
namespace n001975a0 {
struct Cfg { u16 h0; u16 b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, rest : 11; };
struct Obj { u32 flags; u8 pad[8]; u8 sub[48]; Cfg* cfg; };
struct St { u8 pad[244]; u8 b244; u8 pad2[7]; s32 f252; };
extern "C" {
extern u8 D_00350379;
extern u8 D_0032b9dd;
extern u32 D_0032b9e0;
void dk__Vsync__initGameSpeed(void);
void func_00194980(void);
s32 func_0019f060(u8*);
void YS__JUMPER__exec(u8*, u32);
u32 get_data_3595a0(void);  // get_data_3595a0
u32 get_data_3596b0(void);  // get_data_3596b0
void dk__Fade__fadeIn(u32, u32, u32);
void func_00170320(s32);
void func_00197780(void);
void YS__EVENT__LayerOn(void);
s32 func_00242ea8(void);
s32 func_00242ee8(void);
St* func_0014aba8(void);
u8* func_001058e8(void);
void func_0014a138(u8);
}
static inline bool B4(Cfg* c) { return c->b4; }
static inline bool B2(Cfg* c) { return c->b2; }
static inline u8 U0(Cfg* c) { return c->b0; }
extern "C" {
// Per-frame field update: runs effects/sounds per config bits, then hands off control.
void YS__EVENT__phase_end(Obj* o);  // 0x001975a0: definition moved into src/anon/unit_00195d00.cpp
}
}

// ---- 002267a0
namespace n002267a0 {
extern "C" {
void func_002255f0(void);
void func_00106450(void*);
void func_00105110(void*);
void func_001ddd88(void*);
void func_00170c00(void*);
}
struct E52 {
    u8 a[16];
    u8 b[36];
    ~E52() { func_001ddd88(b); }
    static void operator delete[](void*) asm("func_00105110");
};
struct E64 {
    u8 d[64];
    ~E64() {}
    static void operator delete[](void*) asm("func_00105110");
} __attribute__((aligned(16)));
struct E112 {
    u8 d[112];
    ~E112() {}
    static void operator delete[](void*) asm("func_00106450");
} __attribute__((aligned(16)));
extern "C" {
extern void* D_0035dce0;
extern void* sa_event_camera_wk;
extern void* D_0035dce8;
extern void* sa_event_spline_wk;
extern void* sa_event_read_wk;
extern E52* sa_event_effect_wk;
extern E64* sa_event_motion_ctrl_wk;
extern void* sa_event_entry_pool;
extern E112* sa_event_idx_data;
extern void* sa_event_heap_buf;
}
extern "C" {
// Frees all of this module's buffers.
void sa__EVENT__fixFree(void);  // 0x002267a0: definition moved into src/anon/unit_00224780.cpp
}
}

// ---- 002a99c8
namespace n002a99c8 {
struct LRec { u16 id; u16 val; u16 pad; u16 flags; u16 h8; u16 h10; u16 h12; u16 h14; };
struct Info { u8 type; u8 pad[3]; u32 value; };
extern "C" {
s32 func_00181500(u32);
s32 func_001a6d08(u32);
Info* func_001d56c8(u32);
s32 func_00276c18(void);
void dk__Clock__vCountToHMSMS(u32, s32*, s32*, s32*, s32*);
}
extern "C" {
// Evaluates an entry's unlock condition: 0 = locked, 1 = available, 2 = cleared, 3 = forced.
s32 Tz__JmQuest__GetQuestStat(LRec* r);  // 0x002a99c8: definition moved into src/anon/unit_002a99c8.cpp
}
}

// ---- 002ba3e8
namespace n002ba3e8 {
extern "C" {
extern u8 se_bank_table[];
s32 func_002ba620(void);
s32 SE_BANK__getBackGroundBank(u8*, u32, u32, s32*, s32*);
s32 se_bank_alloc_slots(u8*, u32, u32, s32*, s32*);
s32 se_bank_assign_slot_pair_key(u8*, s32, u32, u32, s32*, s32*);
void transfer_request(s32, u32, u32, u32, void (*)(u32), u32);
void find_entry12_set_flag(u8*, s32);  // find_entry12_set_flag
}
extern "C" {
// Issues a request of the given kind, then registers the transfer(s) and callback on success.
s32 sound_set_se_impl(s32 cmd, u32 a, u32 b, u32 c, u32 d, s32* out, void (*cb)(u32), u32 arg);  // 0x002ba3e8: definition moved into src/anon/unit_002b9ab8.cpp
}
}

// ---- 001d03a0
namespace n001d03a0 {
struct Iter { u8 d[32]; };
struct Lv { u8 pad[433]; u8 cur; u8 max; };
struct Cfg2 { u8 pad[212]; f32 interval; };
struct Ch {
    u8 pad[320]; u8 mot[844]; Lv* lv; u8 pad2[1716]; u32 f2884; u8 pad3[32]; f32 timer; f32 tick; u8 flag; u8 pad4[3]; u8 eff[4];
};
extern "C" {
extern f32 dk_vsync_func_frame_time;
extern f32 D_0036e3bc;
extern Cfg2* ys_pref_player;
void YS__PLAYER___OVR_pre_exec(Ch*);
s32 YS__MOTION__is_in_loop(u8*);
void YS__SHEET__add_drive(Lv*, u32);  // ring_buffer_index
void YS__MOTION__start_2(u8*, u32, f32, f32);
void func_0017f5e0(u8*, u32, u32, f32, f32);
void func_00190128(Iter*);
void YS__MICKEY__start_pax_10_21(Ch*);
void YS__INTERVAL_INFO__start(u8*, u32, f32);  // clear_fields_0_4_32
void YS__INTERVAL_INFO__push(u8*, u32, f32);
u32 func_001d14a0(void);
void func_00190878(Iter*, u32, u32);
void YS__PLAYER_COMMAND__force_override(u32, u32, u32, Iter*, u32, u32);
s32 func_00197920(void);
void YS__INTERVAL_INFO__exec(u8*);
}
static inline bool IsFull(Lv* l) { return l->cur >= l->max; }
extern "C" {
// Character tick: counts down timers, then reports level-up or normal status for this frame.
void YS__MICKEY___OVR_pre_exec(Ch* o);  // 0x001d03a0: definition moved into src/anon/unit_001cf0b0.cpp
}
}

// ---- 001678f0
namespace n001678f0 {
struct Pad {
    u64 btn;
    u8 pad[60];
    union { struct { u8 b68, b69; } c; struct __attribute__((packed)) { u16 lo : 7, act : 2, hi : 7; } f; } __attribute__((packed)) u;
    u8 pad2[2];
    s32 connected;
    s32 port;
    s32 valid;
    u8 info[2];
    u8 mode;
};
extern "C" {
s32 scePad2GetState(s32);
s32 scePad2GetButtonProfile(s32, u8*);
s32 scePad2Read(s32, u8*);
s32 func_00105c30(void);
s32 func_00242bd0(void);
s32 func_00242a00(void);
u64 YS__HARDPAD__get_stick_value(Pad*, u8*);
void sif_send_tag(Pad*, u32);
void pad_update_button_state(Pad*, u64);
void YS__PAD__clear(Pad*, u32);
}
static inline bool IsJp(s32 st) { return func_00105c30() == st || func_00105c30() == 8; }
extern "C" {
// 001678f0: moved to src/anon/unit_00167358.cpp
}
}

// ---- 002d5958
namespace n002d5958 {
struct QV { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Info64 { u8 pad[48]; QV pos; };
extern "C" {
extern u32 ti_mini_game_current;
void YS__OBJ__get_bone_matrix(u32, u32, Info64*);
u8* YS__OBJ__Each(u8*);
s32 func_0016a060(u8*);
s32 func_002cf270(u8*, u32);
s32 Ti__MiniGame__obj_is_visible_2(u32, u8*);
QV* YS__OBJ__get_pos(u8*);  // obj_get_attach_or_alt
}
static inline void qcopy(QV* d, const QV* s) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory"); }
static inline void vsub(QV* d, const QV* a, const QV* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline f32 vlen(const QV* v) {
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0" : "=f"(r) : "r"(v) : "$8");
    return r;
}
extern "C" {
// Returns the nearest active actor of kind 20 that passes the area checks.
u8* mg_find_nearest_actor_kind20(u32 id);  // 0x002d5958: definition moved into src/anon/unit_002d4548.cpp
}
}
