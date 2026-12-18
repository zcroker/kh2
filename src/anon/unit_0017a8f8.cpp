/*
 * System overview: a few default YS::ACTION methods that sit right after YS::PLAYER.
 * What it does in the game: the base action class gives every object a default jump, a default
 *   movement result (a function-local static zero vector) and a default reaction to being hit (blow
 *   picks the reaction motion); a small word table holds the default actions per command.
 * Main functions: YS::ACTION::jump, calc_movement, blow, the action table getter.
 * Globals: ys_action_zero_vector and its guard, ys_action_singletons, saveram_battle.
 * Connections: used through the action vtables of the player and other YS objects.
 */
#include "../common/types.h"
#include "../yasui/libys/obj_obj.h"

// 0x17a8f8-0x17bf40: the small file after YS::PLAYER: base-class methods used by the vtables at 0x34eb58/
// 0x34eb88 (0x17a8f8, 0x17a938) and helpers with a function-local static (guard 0x1c60500, object
// 0x1c60510, its __tcf_0 at 0x17bef8), then the 5 KB static initialiser 0x17aad0 (plain function, partial asm moved as
// is), __tcf_0 and the _GLOBAL__I_/_GLOBAL__D_ stubs.
// Each function keeps the declarations of the source it was matched in (namespace bN); every symbol is
// bound by asm label.

// 0017a8f8 (src/anon/batch_w11.cpp)
// shared by the functions below (was copied into each namespace)
struct Q16;
struct Q16 { u32 w[4]; } __attribute__((aligned(16)));

namespace b0 {
extern u32 dk_vsync_game_speed_lerp asm("dk_vsync_game_speed_lerp");
extern u32 D_0032b91c asm("D_0032b91c");
void obj_set_lerp_params(void*, f32, f32, f32) asm("obj_set_lerp_params");  // obj_set_lerp_params
void func_00102788(u32, u32, u32, void (*)(void)) asm("func_00102788");
void dk__Vsync__gameSpeedTask(void) asm("dk__Vsync__gameSpeedTask");
void Vsync_setGameSpeed(f32, f32, f32) asm("_ZN2dk5Vsync12setGameSpeedEfff");
void GAUGE_FRIEND_reload(u8*) asm("_ZN2dk12GAUGE_FRIEND6reloadEv");
struct RadarS { u8 pad[2928]; void* data; s32 n; };
void dk__RadarRect__createRect(void*) asm("dk__RadarRect__createRect");
void dk__RadarRect__updateRect(void*) asm("dk__RadarRect__updateRect");
void Radar_create(RadarS*, void*) asm("_ZN2dk5Radar6createEPv");
extern u32 saveram_battle asm("saveram_battle");
void* YS__SAVERAM_BATTLE__get_formram(void*, u32) asm("YS__SAVERAM_BATTLE__get_formram");
void func_001891b8(void*, u32) asm("func_001891b8");
void trap_saveram_set_form_ability(u32*) asm("_ZN2YS29trap_saveram_set_form_abilityEP8BD_VALUE");
void YS__OBJ__prepare_jump(void*, Q16*) asm("YS__OBJ__prepare_jump");
void func_0016bd60(void*, s32) asm("func_0016bd60");

// Default jump: makes the object jump with the given speed.
void f17a8f8(void*, void*, Q16*) asm("_Z16YS__ACTION__jumpPv");
void f17a8f8(void*, void* o, Q16* q) {
    Q16 t;
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(&t), "r"(q) : "$8", "memory");
    YS__OBJ__prepare_jump(o, &t);
    func_0016bd60(o, 1);
}
}  // namespace b0

// 0017a938 (src/anon/batch_w8.cpp)
namespace b1 {
typedef void (*VFn)(void*);
typedef void (*VF3)(void*, u32, u32);
typedef u32 (*VR3)(void*, u32, u32);
void YS__OBJ__prepare_jump_height(void*) asm("YS__OBJ__prepare_jump_height");
void func_0016bd60(void*, u32) asm("func_0016bd60");

void YS__ACTION__jump_height(void*, void* o) {
    YS__OBJ__prepare_jump_height(o);
    func_0016bd60(o, 1);
}
}  // namespace b1

// 0017a968 (src/anon/batch_w55.cpp)
namespace b2 {
struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));
static inline void copyQ(void* d, const void* s) {
    asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory");
}
struct HeapW55;
void* operator new[](unsigned int, HeapW55*) asm("func_001063f0");
typedef void (*CbW55)(u8*, u32);
void func_0016bd60(u32, s32) asm("func_0016bd60");
u32 YS__OBJ__Each(u32) asm("YS__OBJ__Each");
s32 func_0016a040(u32) asm("func_0016a040");
void YS__OBJ__stop(u32, u32, f32) asm("YS__OBJ__stop");
extern s8 ys_action_zero_vector_guard asm("ys_action_zero_vector_guard");
extern V4 ys_action_zero_vector asm("ys_action_zero_vector");
void func_0017bef8(void) asm("func_0017bef8");
void func_002fd188(void (*)(void)) asm("func_002fd188");  // pool_alloc_block
void kn__Friend__disableInertia(u32, u32, u32, u32) asm("_Z26kn__Friend__disableInertiajjjj");
void YS__OBJ__StopAllByType(u32, u32, u32, u32) asm("_Z22YS__OBJ__StopAllByTypejjjj");
Q16* YS__ACTION__calc_movement(Q16*) asm("_Z25YS__ACTION__calc_movementjjjj");
u32 YS__MOTION__is_in_loop(u8*) asm("_Z22YS__MOTION__is_in_loopjjjj");
void AddDeadEffect(void*) asm("_ZN2YS6EFFECT13AddDeadEffectEPN3ryj6EFFECTE");
void MissionFailed(void) asm("_ZN2YS7MISSION6FailedEv");
s32 Select_isCreated(u8*) asm("_ZN2Tz6Select9isCreatedEz");
s32 Ti__MGUnitSeq__find_pair_value(u32, u32, u32, u32) asm("_Z30Ti__MGUnitSeq__find_pair_valuejjjj");
void TutorialWidgetCtor(u8*, s32) asm("_ZN4menu14TutorialWidgetC1Ei");
const char* _setlocale_r(u32, u32, u32, u32) asm("_Z12_setlocale_rjjjj");
void kn__Friend__disableInertia(u32 a, u32, u32, u32) asm("kn__Friend__disableInertia");
void YS__OBJ__StopAllByType(u32 a, u32 b, u32, u32) asm("YS__OBJ__StopAllByType");

// Function-local static zero vector, returned by value.
Q16* YS__ACTION__calc_movement(Q16* out) {
    if (!ys_action_zero_vector_guard) {
        ys_action_zero_vector.w = ys_action_zero_vector.z = ys_action_zero_vector.y = ys_action_zero_vector.x = 0.0f;
        ys_action_zero_vector_guard = 1;
        func_002fd188(func_0017bef8);  // pool_alloc_block
    }
    copyQ(out, &ys_action_zero_vector);
    return out;
}
}  // namespace b2

// 0017a9e8 (src/anon/batch_w82.cpp)
namespace b3 {
// ys_pref_player tuning record (only the field read here).
struct PrefPlayer17 { u8 pad_0x0[0x44]; f32 field_44; };
typedef char check_PrefPlayer17_44[(offsetof(PrefPlayer17, field_44) == 0x44) ? 1 : -1];
// Hit record passed to YS__ACTION__blow.
struct BlowHit { u8 pad_0x0[8]; u32 flags; };
typedef char check_BlowHit_flags[(offsetof(BlowHit, flags) == 0x8) ? 1 : -1];
extern PrefPlayer17* ys_pref_player asm("ys_pref_player");
union FU82 { f32 f; u32 u; };
void func_0016bd60(YsObj*, s32) asm("func_0016bd60");
static inline bool Reacts0017(YsObj* a1) { return (((BlowHit*)a1->ctl)->flags & 2) || (a1->flags_160 & 0x40); }

// Picks the reaction motion for the hit described by a0.
void YS__ACTION__blow(BlowHit* a0, YsObj* a1)
{
    u32 f = a0->flags;
    if (f & 0x20) {
        func_0016bd60(a1, 21);
    } else if (f & 0x1000) {
        func_0016bd60(a1, 45);
    } else {
        bool x = Reacts0017(a1);
        if (x) {
            ((FU82*)&a1->vel[1])->f *= ys_pref_player->field_44;
            if (a0->flags & 0x400) func_0016bd60(a1, 33);
            else func_0016bd60(a1, 8);
        } else {
            func_0016bd60(a1, 4);
        }
    }
    a1->field_fc = a1->motion_id;
}
}  // namespace b3

// 0017aab8 (src/anon/tiny_more2.cpp)
namespace b4 {
extern u32 ys_action_singletons asm("ys_action_singletons");

u32 table_word_get(u32 a0,u32 a1,u32 a2,u32 a3) { (void)a1; (void)a2; (void)a3; return *(u32*)((u32)&ys_action_singletons + ((u32)a0 << 2) + (0)); }
}  // namespace b4

// 0017aad0 (src/anon/batch_w3737.cpp): static init/destruct of the battle command objects. The id field is an
// enum: its own alias set lets the id store schedule apart from the vtable store, while the flags store stays
// ordered after it (w4072).
namespace b5 {

// Static construction/destruction of the battle command table objects at 0x01c60030.
struct Flags { u32 v; };
enum CmdId { CMD_ID_MAX = 0x7fffffff };
struct Cmd { void* vt; CmdId id; Flags f; u32 pad; };
struct Big { void* vt; };
struct NoTail { ~NoTail() {} };

extern "C" {
void store_zero_u32(Flags*);
void Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER_2(Big*);
void Ts__ACTION_TT_BALL_BLOW__ctor(Big*);
void obj_init_with_floats(Big*, f32, f32);
void set_vtbl_362d20(Big*);
extern void* D_0034eb00[];
extern void* D_0034eb30[];
extern void* D_0034eb60[];
extern void* D_0034eb90[];
extern void* ys_action_hang_vtable[];
extern void* ys_action_blow_vtable[];
extern void* D_003504b0[];
extern void* D_003506c0[];
extern void* D_003506f0[];
extern void* D_00350720[];
extern void* ys_action_hop_vtable[];
extern void* D_00350fe0[];
extern void* ys_action_carpetjump_vtable[];
extern void* ys_action_carpet_vtable[];
extern void* ys_action_flyjump_vtable[];
extern void* D_00351288[];
extern void* ys_action_prizebox_vtable[];
extern void* D_00351348[];
extern void* D_00351378[];
extern void* D_003514f0[];
extern void* D_00351520[];
extern void* ys_action_glide_vtable[];
extern void* ys_action_carpetblow_vtable[];
extern void* ys_action_lkdash_vtable[];
extern void* D_00351f40[];
extern void* ys_action_lkdash_jump_vtable[];
extern void* D_00352330[];
extern void* D_00352610[];
extern void* D_00352640[];
extern void* D_003526e0[];
extern void* D_00352710[];
extern void* D_00361950[];
extern void* worldmap_action_warp_vtable[];
extern void* worldmap_action_dash_vtable[];
extern void* D_003624b8[];
extern void* D_003624e8[];
extern void* ti_action_po_oarashi_tornado_s_vtable[];
extern void* D_00362548[];
extern void* ti_action_po_jump_player_vtable[];
extern void* ti_action_po_jump_roo_vtable[];
extern void* ti_action_po_jump_tigger_vtable[];
extern void* D_00362e00[];
extern void* D_00362e30[];
extern void* D_00362ef0[];
extern void* D_00362f20[];
extern void* D_003633d8[];
extern void* D_00363410[];
extern void* ts_action_diceblow_vtable[];
extern void* ts_action_dicejump_vtable[];
extern void* D_003634c0[];
extern void* D_00363510[];
extern void* ts_action_skateboardrideedge_vtable[];
extern void* ts_action_skateboardedge_vtable[];
extern void* ts_action_skateboardjump_vtable[];
extern void* ts_action_skateboard_vtable[];
extern void* D_00363660[];
extern void* ts_action_limit_peterpan_vtable[];
extern void* D_003636c0[];
extern void* D_003636f0[];
extern void* D_00363928[];
extern void* D_00363958[];
extern void* D_00363988[];
extern void* D_003639b8[];
extern void* kn_action_chickenlittle_fps_jump_vtable[];
extern void* D_00363a18[];
extern Cmd D_01c60030;
extern Cmd D_01c60040;
extern Cmd ys_action_hang_singleton;
extern Cmd D_01c60060;
extern Cmd ys_action_blow_singleton;
extern Cmd D_01c60080;
extern Cmd D_01c60090;
extern Cmd D_01c600a0;
extern Cmd D_01c600b0;
extern Cmd ys_action_hop_singleton;
extern Cmd ys_action_carpet_singleton;
extern Cmd ys_action_flyjump_singleton;
extern Cmd ys_action_prizebox_singleton;
extern Cmd D_01c60100;
extern Cmd D_01c60110;
extern Cmd D_01c60120;
extern Cmd D_01c60130;
extern Cmd D_01c60140;
extern Cmd ys_action_glide_singleton;
extern Cmd D_01c60160;
extern Cmd ys_action_carpetjump_singleton;
extern Cmd ys_action_carpetblow_singleton;
extern Cmd ys_action_lkdash_singleton;
extern Cmd D_01c601a0;
extern Cmd D_01c601b0;
extern Cmd D_01c601c0;
extern Cmd ys_action_lkdash_jump_singleton;
extern Cmd D_01c601e0;
extern Cmd D_01c601f0;
extern Cmd D_01c60200;
extern Cmd D_01c60210;
extern Big ti_action_po_jump_player_singleton;
extern Cmd D_01c602a0;
extern Cmd D_01c602b0;
extern Big ti_action_po_jump_tigger_singleton;
extern Big ti_action_po_jump_roo_singleton;
extern Big ts_action_tt_ball_blow_singleton;
extern Cmd D_01c60350;
extern Cmd D_01c60360;
extern Cmd D_01c60370;
extern Cmd D_01c60380;
extern Cmd D_01c60390;
extern Cmd D_01c603a0;
extern Cmd D_01c603b0;
extern Cmd ts_action_dicejump_singleton;
extern Cmd ts_action_diceblow_singleton;
extern Cmd D_01c603e0;
extern Cmd D_01c603f0;
extern Cmd ts_action_skateboard_singleton;
extern Cmd ts_action_skateboardjump_singleton;
extern Cmd D_01c60420;
extern Cmd ts_action_skateboardedge_singleton;
extern Cmd ts_action_limit_peterpan_singleton;
extern Cmd D_01c60450;
extern Cmd D_01c60460;
extern Cmd ti_action_po_oarashi_tornado_s_singleton;
extern Cmd D_01c60480;
extern Cmd D_01c60490;
extern Cmd worldmap_action_warp_singleton;
extern Cmd worldmap_action_dash_singleton;
extern Cmd D_01c604c0;
extern Cmd ts_action_skateboardrideedge_singleton;
extern Cmd D_01c604e0;
extern Cmd kn_action_chickenlittle_fps_jump_singleton;

static inline void cmd_set(Cmd* o, void** vt, u32 id, u32 fl) { *(u32*)&o->vt = (u32)vt; o->id = (CmdId)id; o->f.v = fl; }
static inline void cmd_def(Cmd* o, void** vt, u32 id) { o->id = (CmdId)id; o->f.v = 0x100; *(u32*)&o->vt = (u32)vt; }
static inline void cmd_base(Cmd* o, u32 id) { o->vt = D_0034eb00; o->id = (CmdId)id; store_zero_u32(&o->f); }

// Static constructor for the shared action objects: when called for init (priority 0xffff),
// constructs the global action table entries one by one (ids 0 and up, each with its vtable and
// flags), plus the Pooh jump player, two float-initialised objects and the TT ball blow action.
void wt17aad0(u32 init, u32 prio, u32, u32) asm("_Z32YS__ACTION__static_init_destructjjjj");
void wt17aad0(u32 init, u32 prio, u32, u32)
{
    NoTail keep;
    if (prio == 0xffff && init == 1) cmd_set(&D_01c60030, D_0034eb60, 0, 0x180);
    if (prio == 0xffff && init == 1) cmd_set(&D_01c60040, D_0034eb90, 1, 0x181);
    if (prio == 0xffff && init == 1) cmd_set(&ys_action_hang_singleton, ys_action_hang_vtable, 2, 0x105);
    if (prio == 0xffff && init == 1) cmd_def(&D_01c60060, D_0034eb30, 3);
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_blow_singleton, 4);
        *(u32*)&ys_action_blow_singleton.vt = (u32)ys_action_blow_vtable;
        ys_action_blow_singleton.f.v |= 0x1c1;
    }
    if (prio == 0xffff && init == 1) cmd_set(&D_01c60080, D_003504b0, 5, 0x102);
    if (prio == 0xffff && init == 1) cmd_def(&D_01c60090, D_003506c0, 6);
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c600a0, 7);
        *(u32*)&D_01c600a0.vt = (u32)D_003506f0;
        D_01c600a0.f.v |= 0x101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c600b0, 8);
        *(u32*)&D_01c600b0.vt = (u32)D_00350720;
        D_01c600b0.f.v |= 0x142;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_hop_singleton, 9);
        *(u32*)&ys_action_hop_singleton.vt = (u32)ys_action_hop_vtable;
        ys_action_hop_singleton.f.v |= 0x101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_carpet_singleton, 10);
        *(u32*)&ys_action_carpet_singleton.vt = (u32)ys_action_carpet_vtable;
        ys_action_carpet_singleton.f.v |= 0x4012a;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_flyjump_singleton, 11);
        *(u32*)&ys_action_flyjump_singleton.vt = (u32)ys_action_flyjump_vtable;
        ys_action_flyjump_singleton.f.v |= 0x103;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_prizebox_singleton, 12);
        *(u32*)&ys_action_prizebox_singleton.vt = (u32)ys_action_prizebox_vtable;
        ys_action_prizebox_singleton.f.v |= 0x101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60100, 13);
        *(u32*)&D_01c60100.vt = (u32)D_00351288;
        D_01c60100.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60110, 14);
        *(u32*)&D_01c60110.vt = (u32)D_00351378;
        D_01c60110.f.v |= 0x311;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60120, 15);
        *(u32*)&D_01c60120.vt = (u32)D_00351348;
        D_01c60120.f.v |= 0x112;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60130, 16);
        *(u32*)&D_01c60130.vt = (u32)D_003514f0;
        D_01c60130.f.v |= 0x100;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60140, 17);
        *(u32*)&D_01c60140.vt = (u32)D_00351520;
        D_01c60140.f.v |= 0x4101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_glide_singleton, 18);
        *(u32*)&ys_action_glide_singleton.vt = (u32)ys_action_glide_vtable;
        ys_action_glide_singleton.f.v |= 0x4101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60160, 19);
        *(u32*)&D_01c60160.vt = (u32)D_00350fe0;
        D_01c60160.f.v |= 0x902;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_carpetjump_singleton, 20);
        *(u32*)&ys_action_carpetjump_singleton.vt = (u32)ys_action_carpetjump_vtable;
        ys_action_carpetjump_singleton.f.v |= 0x40123;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_carpetblow_singleton, 21);
        *(u32*)&ys_action_carpetblow_singleton.vt = (u32)ys_action_carpetblow_vtable;
        ys_action_carpetblow_singleton.f.v |= 0x16b;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_lkdash_singleton, 22);
        *(u32*)&ys_action_lkdash_singleton.vt = (u32)ys_action_lkdash_vtable;
        ys_action_lkdash_singleton.f.v |= 0x100;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c601a0, 23);
        *(u32*)&D_01c601a0.vt = (u32)D_00351f40;
        D_01c601a0.f.v &= ~0x100;
        D_01c601a0.f.v |= 0x20000;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c601b0, 24);
        *(u32*)&D_01c601b0.vt = (u32)D_00362e30;
        D_01c601b0.f.v |= 0x12902;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c601c0, 24);
        *(u32*)&D_01c601c0.vt = (u32)D_00362e00;
        D_01c601c0.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ys_action_lkdash_jump_singleton, 26);
        *(u32*)&ys_action_lkdash_jump_singleton.vt = (u32)ys_action_lkdash_jump_vtable;
        ys_action_lkdash_jump_singleton.f.v |= 0x101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c601e0, 31);
        *(u32*)&D_01c601e0.vt = (u32)D_00363928;
        D_01c601e0.f.v |= 0x502;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c601f0, 13);
        *(u32*)&D_01c601f0.vt = (u32)D_003633d8;
        D_01c601f0.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60200, 28);
        *(u32*)&D_01c60200.vt = (u32)D_00352330;
        D_01c60200.f.v &= ~0x100;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60210, 29);
        *(u32*)&D_01c60210.vt = (u32)D_00352610;
        D_01c60210.f.v |= 0x18a;
    }
    if (prio == 0xffff && init == 1) Ti__ACTION_PO_JUMP_PLAYER__ACTION_PO_JUMP_PLAYER_2(&ti_action_po_jump_player_singleton);
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c602a0, 32);
        *(u32*)&D_01c602a0.vt = (u32)D_00363958;
        D_01c602a0.f.v |= 0x502;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c602b0, 33);
        *(u32*)&D_01c602b0.vt = (u32)D_00363988;
        D_01c602b0.f.v |= 0x542;
    }
    if (prio == 0xffff && init == 1) {
        obj_init_with_floats(&ti_action_po_jump_tigger_singleton, 100.0f, 0.0f);
        ti_action_po_jump_tigger_singleton.vt = ti_action_po_jump_tigger_vtable;
    }
    if (prio == 0xffff && init == 1) {
        obj_init_with_floats(&ti_action_po_jump_roo_singleton, -100.0f, 0.0f);
        ti_action_po_jump_roo_singleton.vt = ti_action_po_jump_roo_vtable;
    }
    if (prio == 0xffff && init == 1) Ts__ACTION_TT_BALL_BLOW__ctor(&ts_action_tt_ball_blow_singleton);
    if (prio == 0xffff && init == 1) cmd_set(&D_01c60350, D_00362548, 37, 0x102);
    if (prio == 0xffff && init == 1) cmd_set(&D_01c60360, D_003624b8, 38, 0x102);
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60370, 39);
        *(u32*)&D_01c60370.vt = (u32)D_00352640;
        D_01c60370.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60380, 40);
        *(u32*)&D_01c60380.vt = (u32)D_00352710;
        D_01c60380.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60390, 41);
        *(u32*)&D_01c60390.vt = (u32)D_003526e0;
        D_01c60390.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c603a0, 42);
        *(u32*)&D_01c603a0.vt = (u32)D_00363660;
        D_01c603a0.f.v |= 0x100;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c603b0, 43);
        *(u32*)&D_01c603b0.vt = (u32)D_003634c0;
        D_01c603b0.f.v |= 0x1900;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ts_action_dicejump_singleton, 44);
        *(u32*)&ts_action_dicejump_singleton.vt = (u32)ts_action_dicejump_vtable;
        ts_action_dicejump_singleton.f.v |= 0x1901;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&ts_action_diceblow_singleton, 45);
        *(u32*)&ts_action_diceblow_singleton.vt = (u32)ts_action_diceblow_vtable;
        ts_action_diceblow_singleton.f.v |= 0x1941;
    }
    if (prio == 0xffff && init == 1) cmd_set(&D_01c603e0, D_00363510, 46, 0x902);
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c603f0, 47);
        *(u32*)&D_01c603f0.vt = (u32)D_00361950;
        D_01c603f0.f.v |= 0x900;
    }
    if (prio == 0xffff && init == 1) cmd_def(&ts_action_skateboard_singleton, ts_action_skateboard_vtable, 48);
    if (prio == 0xffff && init == 1) {
        cmd_base(&ts_action_skateboardjump_singleton, 49);
        *(u32*)&ts_action_skateboardjump_singleton.vt = (u32)ts_action_skateboardjump_vtable;
        ts_action_skateboardjump_singleton.f.v |= 0x101;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60420, 50);
        *(u32*)&D_01c60420.vt = (u32)D_003636f0;
        D_01c60420.f.v |= 0x10a;
    }
    if (prio == 0xffff && init == 1) cmd_set(&ts_action_skateboardedge_singleton, ts_action_skateboardedge_vtable, 51, 0x101);
    if (prio == 0xffff && init == 1) {
        cmd_base(&ts_action_limit_peterpan_singleton, 52);
        *(u32*)&ts_action_limit_peterpan_singleton.vt = (u32)ts_action_limit_peterpan_vtable;
        ts_action_limit_peterpan_singleton.f.v |= 0x10a;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60450, 53);
        *(u32*)&D_01c60450.vt = (u32)D_00362f20;
        D_01c60450.f.v |= 0x10902;
        D_01c60450.f.v |= 0x40000;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60460, 24);
        *(u32*)&D_01c60460.vt = (u32)D_00362ef0;
        D_01c60460.f.v |= 0x102;
    }
    if (prio == 0xffff && init == 1) cmd_set(&ti_action_po_oarashi_tornado_s_singleton, ti_action_po_oarashi_tornado_s_vtable, 55, 0x102);
    if (prio == 0xffff && init == 1) cmd_set(&D_01c60480, D_003624e8, 56, 0x102);
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c60490, 57);
        *(u32*)&D_01c60490.vt = (u32)D_003636c0;
        D_01c60490.f.v |= 0x10a;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&worldmap_action_warp_singleton, 58);
        *(u32*)&worldmap_action_warp_singleton.vt = (u32)worldmap_action_warp_vtable;
        worldmap_action_warp_singleton.f.v |= 0x902;
        worldmap_action_warp_singleton.f.v &= ~0x100;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&worldmap_action_dash_singleton, 59);
        *(u32*)&worldmap_action_dash_singleton.vt = (u32)worldmap_action_dash_vtable;
        worldmap_action_dash_singleton.f.v |= 0x8900;
    }
    if (prio == 0xffff && init == 1) cmd_set(&D_01c604c0, D_003639b8, 60, 0x900);
    if (prio == 0xffff && init == 1) cmd_set(&ts_action_skateboardrideedge_singleton, ts_action_skateboardrideedge_vtable, 61, 0x2101);
    if (prio == 0xffff && init == 1) {
        cmd_base(&D_01c604e0, 62);
        *(u32*)&D_01c604e0.vt = (u32)D_00363a18;
        D_01c604e0.f.v |= 0x900;
    }
    if (prio == 0xffff && init == 1) {
        cmd_base(&kn_action_chickenlittle_fps_jump_singleton, 63);
        *(u32*)&kn_action_chickenlittle_fps_jump_singleton.vt = (u32)kn_action_chickenlittle_fps_jump_vtable;
        kn_action_chickenlittle_fps_jump_singleton.f.v |= 0x901;
    }
    if (prio == 0xffff && init == 0) ts_action_tt_ball_blow_singleton.vt = D_00363410;
    if (prio == 0xffff && init == 0) {
        ti_action_po_jump_roo_singleton.vt = ti_action_po_jump_roo_vtable;
        set_vtbl_362d20(&ti_action_po_jump_roo_singleton);
    }
    if (prio == 0xffff && init == 0) {
        ti_action_po_jump_tigger_singleton.vt = ti_action_po_jump_tigger_vtable;
        set_vtbl_362d20(&ti_action_po_jump_tigger_singleton);
    }
    if (prio == 0xffff && init == 0) {
        ti_action_po_jump_player_singleton.vt = ti_action_po_jump_player_vtable;
        set_vtbl_362d20(&ti_action_po_jump_player_singleton);
    }
}

}
}  // namespace b5

// 0017bef8: __tcf_0 of the function-local static in 0x17a968 (empty dtor).
namespace b6 {
void tcf0(void) asm("func_0017bef8");
void tcf0(void) {}

u32 wt17aad0(u32, u32, u32, u32) asm("_Z32YS__ACTION__static_init_destructjjjj");

// 0017bf00: _GLOBAL__I_ stub.
u32 gi(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__ACTION__static_init");
u32 gi(u32 a0, u32 a1, u32 a2, u32 a3) { return wt17aad0(1, 0xffff, a2, a3); }

// 0017bf20: _GLOBAL__D_ stub (never written before).
u32 gd(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_0017bf20");
u32 gd(u32 a0, u32 a1, u32 a2, u32 a3) { return wt17aad0(0, 0xffff, a2, a3); }
}  // namespace b6
