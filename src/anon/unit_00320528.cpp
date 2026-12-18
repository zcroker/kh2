/*
 * System overview: linkonce (inline and template) copies gathered by the linker after the toolchain
 * libraries, one namespace per old matched source.
 * What it holds: a constructor that clears fields and builds sub-objects at +0xbc, +0xe8, +0x190
 * (x3), +0x22c and +0x260 (probably YS::MISSION, whose layout has those members), and
 * constructors/destructors using the mission 2D, mission gauge, prize box, player command,
 * party, enemy base and trplayer (probably the Tron player) vtables.
 * Connections: layouts in yasui/libys/mission_obj.h, prizebox_obj.h and playercommand_obj.h.
 */
// Linked unit 0x00320528: linkonce (template) copies of game code that the linker gathered after the
// toolchain libraries. One namespace per old matched source.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../global/misc.hpp"
#include "./unit_00320528_structs.hpp"
#include "./unit_00321728_structs.hpp"


// 00320528 (was src/anon/batch_w3718.cpp)
namespace n00320528 {
void func_001ddd10(void*) asm("func_001ddd10");
void func_00320400(void*) asm("func_00320400");
void YS__MISSION2D__init(void*, s32) asm("YS__MISSION2D__init");
void obj_ctor_3525c8(void*) asm("obj_ctor_3525c8");
void YS__MISSION_SCORE__MISSION_SCORE_base(void*) asm("YS__MISSION_SCORE__MISSION_SCORE_base");
extern u8 ys_mission2d_vtable[] asm("ys_mission2d_vtable");
extern u8 ys_mission_timer_vtable[] asm("ys_mission_timer_vtable");
extern u8 ys_mission_count_vtable[] asm("ys_mission_count_vtable");
extern u8 ys_mission_gauge_vtable[] asm("ys_mission_gauge_vtable");
extern u8 ys_mission_watch_vtable[] asm("ys_mission_watch_vtable");
struct Word4_320 { u32 w0; u32 w4; };          // first two words of a YsMission2D, field_4 outside a union
struct PtrWord4_320 { void* p0; void* p4; };   // the same, stored as pointers
static inline void c320528_B(YsMission2D* p) { p->field_4 = 0; p->field_8 = 0; p->vt = ys_mission2d_vtable; func_00320400(p->sub_c); YS__MISSION2D__init(p, -1); }
/*TARGET 00320528*/
// Constructor: zeroes fields, builds the embedded sub-objects at +0xbc, +0xe8 (x3), +0x190 (x3), +0x22c and +0x260.
// The +0x5c/+0x78/+0x94/+0xb0 and +0x22c members are pointer-typed (their alias set fixes the store order).
// The +0xbc/+0x22c word stores at q + 4 go through plain two-word views (Word4_320, PtrWord4_320):
// the union member YsMission2D::field_4 has another alias set and changes the store order.
void __sti___11_mission_cpp_fcee223a(MissionObj320* p) asm("__sti___11_mission_cpp_fcee223a");
void __sti___11_mission_cpp_fcee223a(MissionObj320* p) {
    p->field_4 = 0;
    func_001ddd10(p->sub_c);
    p->field_58 = 0;
    p->field_74 = 0;
    p->field_90 = 0;
    p->field_ac = 0;
    { u8* q = (u8*)&p->sub_bc;
    p->field_5c = 0;
    ((Word4_320*)q)->w4 = 0;
    p->field_78 = 0;
    p->sub_bc.vtbl = (u32)ys_mission2d_vtable;
    p->field_94 = 0;
    p->field_b0 = 0;
    p->sub_bc.field_8 = 0;
    func_00320400(p->sub_bc.sub_c); YS__MISSION2D__init(q, -1); }
    p->sub_bc.vt = ys_mission_timer_vtable;
    { Mission38_320* q = p->m_e8; s32 i = 2; do { c320528_B(&q->base); q->base.vt = ys_mission_count_vtable; q->field_30 = 0; i--; q++; } while (i != -1); }
    { YsMissionGauge* q = p->m_190; s32 i = 2; do { c320528_B(q); q->vt = ys_mission_gauge_vtable; q->field_30 = 0; i--; q++; } while (i != -1); }
    u8* q;
    q = (u8*)&p->sub_22c;
    p->sub_22c.field_8 = 0; ((PtrWord4_320*)q)->p4 = 0; p->sub_22c.vt = ys_mission2d_vtable; func_00320400(p->sub_22c.sub_c); YS__MISSION2D__init(q, -1); p->sub_22c.vt = ys_mission_watch_vtable;
    q = p->sub_260;
    obj_ctor_3525c8(q);
    p->field_2d0 = 0;
    p->field_2d4 = 0;
    YS__MISSION_SCORE__MISSION_SCORE_base(p->sub_2e4);
}
}  // namespace n00320528

// 003206c0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n003206c0 {
// is_halfword42_zero
u32 YS__SPECIAL_COMMAND__reset(u32, u32, u32, u32) asm("_Z26YS__SPECIAL_COMMAND__resetjjjj");
extern u8 ys_player_command_vtable asm("ys_player_command_vtable");
// Player command destructor: sets the player command vtable and resets the special command part
// (no other base destructor call here).
/*TARGET 003206c0*/
u32 YS__PLAYER_COMMAND__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z24YS__PLAYER_COMMAND__dtorjjjj");
u32 YS__PLAYER_COMMAND__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r15 = (u32)&ys_player_command_vtable;
    ((VObj321*)r4)->vt = r15;
    r14 = (u32)((s32)r4 + (2496));
    r4 = r14;
    u32 (*fp_call4_001d48b0)(u32, u32, u32, u32) = YS__SPECIAL_COMMAND__reset;
    r2 = fp_call4_001d48b0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n003206c0

// 003206f0 (was src/anon/batch_w18.cpp)
namespace n003206f0 {
void func_00106420(void*) asm("func_00106420");
// 0x003158c8: definition moved into src/libsupc++/tinfo.cpp

extern u32 ys_player_command_vtable asm("ys_player_command_vtable");
void YS__SPECIAL_COMMAND__reset(void*) asm("YS__SPECIAL_COMMAND__reset");
/*TARGET 003206f0*/
void YS__PLAYER_COMMAND__dtor_delete(u8* p) asm("YS__PLAYER_COMMAND__dtor_delete");
void YS__PLAYER_COMMAND__dtor_delete(u8* p) {
    ((VObjP320*)p)->vt = &ys_player_command_vtable;
    YS__SPECIAL_COMMAND__reset(p + 2496);
    func_00106420(p);
}
}  // namespace n003206f0

// 00320728 (gap; copy of 0x00105a10, was src/common/unit_00320728.cpp)
namespace n00320728 {
/*TARGET 00320728*/
void func_00320728(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00320728");
void func_00320728(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n00320728

// 00320730 (was src/anon/tiny_leaf.cpp)
namespace n00320730 {
/*TARGET 00320730*/
void zero_halfword(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13zero_halfwordjjjj");
void zero_halfword(u32 a0, u32 a1, u32 a2, u32 a3) {  // zero_halfword
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    ((Half320*)r4)->value = (u16)0u;
}
}  // namespace n00320730

// 00320738 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00320738 {
// is_halfword42_zero
u32 YS__SPECIAL_COMMAND__reset(u32, u32, u32, u32) asm("_Z26YS__SPECIAL_COMMAND__resetjjjj");
extern u8 ys_player_command_vtable asm("ys_player_command_vtable");
// Field command destructor: sets the player command vtable and resets the special command part (no
// other base destructor call here).
/*TARGET 00320738*/
u32 YS__FIELD_COMMAND__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z23YS__FIELD_COMMAND__dtorjjjj");
u32 YS__FIELD_COMMAND__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r14, r15;
    r15 = (u32)&ys_player_command_vtable;
    ((VObj321*)r4)->vt = r15;
    r14 = (u32)((s32)r4 + (2496));
    r4 = r14;
    u32 (*fp_call4_001d48b0)(u32, u32, u32, u32) = YS__SPECIAL_COMMAND__reset;
    r2 = fp_call4_001d48b0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00320738

// 00320768 (was src/anon/batch_w19.cpp)
namespace n00320768 {
// set_vtbl_36eb28_then_call
void func_00106420(void*) asm("func_00106420");
void YS__SPECIAL_COMMAND__reset(void*) asm("YS__SPECIAL_COMMAND__reset");
extern u8 ys_player_command_vtable[] asm("ys_player_command_vtable");
/*TARGET 00320768*/
void YS__FIELD_COMMAND__dtor_delete(u8* p) asm("YS__FIELD_COMMAND__dtor_delete");
void YS__FIELD_COMMAND__dtor_delete(u8* p) {
    ((VObjP320*)p)->vt = ys_player_command_vtable;
    YS__SPECIAL_COMMAND__reset(p + 0x9c0);
    func_00106420(p);
}
}  // namespace n00320768

// 003207a0 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n003207a0 {
u32 YS__OBJ__dtor_base(u32, u32, u32, u32) asm("_Z18YS__OBJ__dtor_basejjjj");
extern u8 ys_prizebox_vtable asm("ys_prizebox_vtable");
/*TARGET 003207a0*/
u32 YS__PRIZEBOX__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18YS__PRIZEBOX__dtorjjjj");
u32 YS__PRIZEBOX__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_prizebox_vtable;
    ((VObj321*)r4)->vt = r15;
    u32 (*fp_call4_0016a358)(u32, u32, u32, u32) = YS__OBJ__dtor_base;
    r2 = fp_call4_0016a358(r4, r5, r6, r7);
    return r2;
}
}  // namespace n003207a0

// 003207c8 (was src/anon/batch_w15.cpp)
namespace n003207c8 {
void func_00105110(void*) asm("func_00105110");
// 0x00315678: definition moved into src/libsupc++/tinfo.cpp

extern u8 ys_prizebox_vtable asm("ys_prizebox_vtable");
void YS__OBJ__dtor_base(void*) asm("YS__OBJ__dtor_base");
/*TARGET 003207c8*/
void YS__PRIZEBOX__dtor_delete(void** self) asm("YS__PRIZEBOX__dtor_delete");
void YS__PRIZEBOX__dtor_delete(void** self) {
    *self = &ys_prizebox_vtable;
    YS__OBJ__dtor_base(self);
    func_00105110(self);
}
}  // namespace n003207c8

// 00320800 (gap; copy of 0x00321468, was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00320800 {
u32 YS__ACTION__calc_movement(u32, u32, u32, u32) asm("_Z25YS__ACTION__calc_movementjjjj");
/*TARGET 00320800*/
u32 func_00320800(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00320800");
u32 func_00320800(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__ACTION__calc_movement(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n00320800

// 00320828 (was src/anon/auto200_999.cpp)
namespace n00320828 {
#define UNLINK_BODY(link_offset)                                               \
    u32 t7 = ((List321 *)a0)->head;                                             \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = ((Link320<link_offset> *)a1)->next;                                \
        t5 = 0;                                                                \
        ((List321 *)a0)->head = t7n;                                            \
    } else {                                                                   \
        u32 t6 = ((Link320<link_offset> *)t7)->next;                                 \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = ((Link320<link_offset> *)t6)->next;                        \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = ((Link320<link_offset> *)a1)->next;                                \
        ((Link320<link_offset> *)t5)->next = t7n;                                    \
    }                                                                          \
    u32 t7c = ((List321 *)a0)->tail;                                             \
    if (a1 == t7c) {                                                           \
        ((List321 *)a0)->tail = t5;                                         \
    }                                                                          \
    ((Link320<link_offset> *)a1)->next = 0;
/*TARGET 00320828*/
// 003204c8: LIST<YS::ITEM_EFFECT>::Remove, now made by gcc in src/yasui/libys/itemeffectlist.cpp
void list_unlink_off80(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17list_unlink_off80jjjj");
// 003204c8: LIST<YS::ITEM_EFFECT>::Remove, now made by gcc in src/yasui/libys/itemeffectlist.cpp
void list_unlink_off80(u32 a0, u32 a1, u32 a2, u32 a3) { UNLINK_BODY(80) }
}  // namespace n00320828

// 00320888 (gap)
namespace n00320888 {
/*TARGET 00320888*/
u32 func_00320888(u32 a, u32* b) asm("func_00320888");
u32 func_00320888(u32 a, u32* b) { a -= *b; return a; }
}  // namespace n00320888

// 00320898 (gap)
namespace n00320898 {
/*TARGET 00320898*/
u32 func_00320898(u32 a, u16* b) asm("func_00320898");
u32 func_00320898(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n00320898

// 003208a8 (was src/anon/auto200_999.cpp)
namespace n003208a8 {
#define UNLINK_BODY(link_offset)                                               \
    u32 t7 = ((List321 *)a0)->head;                                             \
    u32 t5;                                                                    \
    if (a1 == t7) {                                                            \
        u32 t7n = ((Link320<link_offset> *)a1)->next;                                \
        t5 = 0;                                                                \
        ((List321 *)a0)->head = t7n;                                            \
    } else {                                                                   \
        u32 t6 = ((Link320<link_offset> *)t7)->next;                                 \
        if (t6 != a1) {                                                        \
            do {                                                               \
                u32 t7x = ((Link320<link_offset> *)t6)->next;                        \
                t5 = t6;                                                       \
                if (t7x == a1) {                                               \
                    break;                                                     \
                }                                                              \
                t6 = t7x;                                                      \
            } while (1);                                                       \
        } else {                                                               \
            t5 = t7;                                                           \
        }                                                                      \
        u32 t7n = ((Link320<link_offset> *)a1)->next;                                \
        ((Link320<link_offset> *)t5)->next = t7n;                                    \
    }                                                                          \
    u32 t7c = ((List321 *)a0)->tail;                                             \
    if (a1 == t7c) {                                                           \
        ((List321 *)a0)->tail = t5;                                         \
    }                                                                          \
    ((Link320<link_offset> *)a1)->next = 0;
/*TARGET 003208a8*/
void list_unlink_off36(u32 a0, u32 a1) asm("_Z17list_unlink_off36jj");
void list_unlink_off36(u32 a0, u32 a1) { UNLINK_BODY(36) }
}  // namespace n003208a8

// 00320908 (gap; copy of 0x00320938, was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00320908 {
u32 YS__ACTION_TORNADO__CalcMovement(u32, u32, u32, u32) asm("_Z32YS__ACTION_TORNADO__CalcMovementjjjj");
/*TARGET 00320908*/
u32 func_00320908(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00320908");
u32 func_00320908(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r5 = r6;
    r16 = r4;
    r2 = YS__ACTION_TORNADO__CalcMovement(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n00320908

// 00320938 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00320938 {
u32 YS__ACTION_TORNADO__CalcMovement(u32, u32, u32, u32) asm("_Z32YS__ACTION_TORNADO__CalcMovementjjjj");
/*TARGET 00320938*/
u32 YS__ACTION_FLYTORNADO__calc_movement(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z36YS__ACTION_FLYTORNADO__calc_movementjjjj");
u32 YS__ACTION_FLYTORNADO__calc_movement(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r5 = r6;
    r16 = r4;
    r2 = YS__ACTION_TORNADO__CalcMovement(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n00320938

// 00320968 (was src/anon/auto80_199_queue.cpp)
namespace n00320968 {
// Destructor body of a shop point object: destroys its two sound entries, its voice and
// the base object (does not free the memory).
/*TARGET 00320968*/
void YS__SHOPPOINT__dtor(u32 self) asm("_Z19YS__SHOPPOINT__dtorj");
void YS__SHOPPOINT__dtor(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n00320968

// 003209e8 (was src/anon/auto80_199_queue.cpp)
namespace n003209e8 {
// Deleting destructor of a shop point object: runs the shared object teardown (its two
// sound entries, its voice and the base object) and frees it.
/*TARGET 003209e8*/
void YS__SHOPPOINT__dtor_delete(u32 self) asm("_Z26YS__SHOPPOINT__dtor_deletej");
void YS__SHOPPOINT__dtor_delete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
    func_00105110(s18);
}
}  // namespace n003209e8

// 00320a70 (gap; copy of 0x00319fb0, was src/anon/auto200_999.cpp)
namespace n00320a70 {
void YS__VOICE__dtor_base(u32) asm("_Z20YS__VOICE__dtor_basej");
void YS__SINGLETON_SE__dtor(u32) asm("_Z22YS__SINGLETON_SE__dtorj");
void YS__OBJ__dtor_base(u32) asm("_Z18YS__OBJ__dtor_basej");
extern u32 ys_stdobj_vtable asm("ys_stdobj_vtable");
extern u32 ys_voice_ee_vtable asm("ys_voice_ee_vtable");
static inline u32 addr_D_003503e0() { return (u32)&ys_stdobj_vtable; }
static inline u32 addr_D_00350e48() { return (u32)&ys_voice_ee_vtable; }
// Destructor body of a game object: destroys its two sound entries, its voice and the
// base object (does not free the memory).
/*TARGET 00320a70*/
void func_00320a70(u32 self) asm("func_00320a70");
void func_00320a70(u32 self) {  // big_obj_dtor
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n00320a70

// 00320af0 (was src/anon/auto80_199_queue.cpp)
namespace n00320af0 {
// Deleting destructor of a mass object (many simple copies drawn together): runs the
// shared object teardown (its two sound entries, its voice and the base object) and
// frees it.
/*TARGET 00320af0*/
void YS__MASSOBJ__dtor_delete(u32 self) asm("_Z24YS__MASSOBJ__dtor_deletej");
void YS__MASSOBJ__dtor_delete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
    func_00105110(s18);
}
}  // namespace n00320af0

// 00320b78 (gap; copy of 0x002cff98, was src/anon/unit_002cf260.cpp)
namespace n00320b78 {
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
/*TARGET 00320b78*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320b78(u8* o) asm("func_00320b78");
/*TARGET 00320b78*/
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320b78(u8* o) asm("func_00320b78");
// 0x002beea8: definition moved into src/anon/unit_002bebd0.cpp

u8 func_00320b78(u8* o) {
    ((VObjP320*)o)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(o + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(o + 2640);
    return big_obj_dtor(o);  // big_obj_dtor
}
}  // namespace n00320b78

// 00320bc0 (was src/anon/batch_w30.cpp)
namespace n00320bc0 {
// strlen
extern u8 ys_btlobj_vtable[] asm("ys_btlobj_vtable");
void YS__OBJ_ATTACK__clear(void*) asm("YS__OBJ_ATTACK__clear");
// array8_free_slots
void YS__ATTACK_CHECK__dtor(void*) asm("YS__ATTACK_CHECK__dtor");
u8 big_obj_dtor(void*) asm("big_obj_dtor");
// big_obj_dtor
void func_00105110(void*) asm("func_00105110");
/*TARGET 00320bc0*/
void func_00320bc0(u8* p) asm("func_00320bc0");
void func_00320bc0(u8* p) {
    ((VObjP320*)p)->vt = ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(p + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(p + 2640);
    big_obj_dtor(p);  // big_obj_dtor
    func_00105110(p);
}
}  // namespace n00320bc0

// 00320c08 (gap)
namespace n00320c08 {
/*TARGET 00320c08*/
u32 func_00320c08(u32 a, u32* b) asm("func_00320c08");
u32 func_00320c08(u32 a, u32* b) { a -= *b; return a; }
}  // namespace n00320c08

// 00320c18 (was src/anon/batch_w15.cpp)
namespace n00320c18 {
/*TARGET 00320c18*/
Ent8_320* table_find_short(Table8_320* p, u32 id) asm("table_find_short");
Ent8_320* table_find_short(Table8_320* p, u32 id) {  // table_find_short
    int n = p->count;
    Ent8_320* e = p->ents;
    for (int i = 0; i < n; i++, e++) {
        if (e->id == id) return e;
    }
    return 0;
}
}  // namespace n00320c18

// 00320c58 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00320c58 {
u32 func_0031ffc0(u32, u32, u32, u32) asm("_Z13func_0031ffc0jjjj");
extern u8 ys_enemybase_vtable asm("ys_enemybase_vtable");
/*TARGET 00320c58*/
u32 YS__LARGEZAKO__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19YS__LARGEZAKO__dtorjjjj");
u32 YS__LARGEZAKO__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_enemybase_vtable;
    ((VObj321*)r4)->vt = r15;
    u32 (*fp_call4_0031ffc0)(u32, u32, u32, u32) = func_0031ffc0;
    r2 = fp_call4_0031ffc0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00320c58

// 00320c80 (was src/anon/batch_w16.cpp)
namespace n00320c80 {
void func_00105110(void*) asm("func_00105110");
// set_vtbl_367878
void func_0031ffc0(void*) asm("func_0031ffc0");
extern u8 ys_enemybase_vtable asm("ys_enemybase_vtable");
/*TARGET 00320c80*/
// 0x003157b8: definition moved into src/libsupc++/tinfo.cpp

void YS__LARGEZAKO__dtor_delete(void* p) asm("YS__LARGEZAKO__dtor_delete");
// 0x003157b8: definition moved into src/libsupc++/tinfo.cpp

void YS__LARGEZAKO__dtor_delete(void* p) {
    ((VObjP320*)p)->vt = &ys_enemybase_vtable;
    func_0031ffc0(p);
    func_00105110(p);
}
}  // namespace n00320c80

// 00320cb8 (gap; copy of 0x00320da8, was src/anon/auto80_199_queue.cpp)
namespace n00320cb8 {
// Destructor body of a crowd member object (other copy): destroys its two sound entries,
// its voice and the base object (does not free the memory).
/*TARGET 00320cb8*/
void func_00320cb8(u32 self) asm("func_00320cb8");
void func_00320cb8(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n00320cb8

// 00320d30 (was src/anon/auto80_199_queue.cpp)
namespace n00320d30 {
// Deleting destructor of a crowd member object (ex660): destroys its two sound entries,
// its voice and the base object and frees it.
/*TARGET 00320d30*/
void YS__CROWD_M_EX660__dtor_delete(u32 self) asm("_Z30YS__CROWD_M_EX660__dtor_deletej");
void YS__CROWD_M_EX660__dtor_delete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
    func_00105110(s18);
}
}  // namespace n00320d30

// 00320da8 (was src/anon/auto80_199_queue.cpp)
namespace n00320da8 {
// Destructor body of a crowd member object (ex760): destroys its two sound entries, its
// voice and the base object (does not free the memory).
/*TARGET 00320da8*/
void YS__CROWD_M_EX760__dtor(u32 self) asm("_Z23YS__CROWD_M_EX760__dtorj");
void YS__CROWD_M_EX760__dtor(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n00320da8

// 00320e20 (was src/anon/auto80_199_queue.cpp)
namespace n00320e20 {
// Deleting destructor of a crowd member object (ex760): destroys its two sound entries,
// its voice and the base object and frees it.
/*TARGET 00320e20*/
void YS__CROWD_M_EX760__dtor_delete(u32 self) asm("_Z30YS__CROWD_M_EX760__dtor_deletej");
void YS__CROWD_M_EX760__dtor_delete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
    func_00105110(s18);
}
}  // namespace n00320e20

// 00320e98 (was src/anon/auto80_199_queue.cpp)
namespace n00320e98 {
// Destructor body of the mass effect manager object: destroys its two sound entries, its
// voice and the base object (does not free the memory).
/*TARGET 00320e98*/
void YS__MASSEFFECT__MANAGER__dtor_complete(u32 self) asm("_Z38YS__MASSEFFECT__MANAGER__dtor_completej");
void YS__MASSEFFECT__MANAGER__dtor_complete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n00320e98

// 00320f18 (was src/anon/auto80_199_queue.cpp)
namespace n00320f18 {
// Deleting destructor of the mass effect manager object: runs the shared object teardown
// (its two sound entries, its voice and the base object) and frees it.
/*TARGET 00320f18*/
void YS__MASSEFFECT__MANAGER__dtor_delete(u32 self) asm("_Z36YS__MASSEFFECT__MANAGER__dtor_deletej");
void YS__MASSEFFECT__MANAGER__dtor_delete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
    func_00105110(s18);
}
}  // namespace n00320f18

// 00320fa0 (gap; copy of 0x00105a10, was src/common/unit_00320fa0.cpp)
namespace n00320fa0 {
/*TARGET 00320fa0*/
void func_00320fa0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00320fa0");
void func_00320fa0(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n00320fa0

// 00320fa8 (was src/anon/auto80_199_queue.cpp)
namespace n00320fa8 {
// Destructor of the party object: destroys its voice, attack, sound and other sub-
// objects.
/*TARGET 00320fa8*/
void YS__PARTY__dtor_2(u32 self) asm("_Z17YS__PARTY__dtor_2j");
void YS__PARTY__dtor_2(u32 self) {
    u32 c0 = addr_D_0034e8b8();
    u32 c2824 = addr_D_00350e60();
    ((Obj34e8b8_320*)self)->sub_vt = c2824;
    ((Obj34e8b8_320*)self)->vt = c0;

    u32 s18 = self;
    YS__VOICE__dtor_base(s18 + 2824);

    ((Obj3503e0*)s18)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s18 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s18 + 2640);

    ((Obj3503e0*)s18)->vt = addr_D_003503e0();
    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    YS__VOICE_EE__dtor(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n00320fa8

// 00321058 (gap)
namespace n00321058 {
/*TARGET 00321058*/
u32 func_00321058(u32 a, u32* b) asm("func_00321058");
u32 func_00321058(u32 a, u32* b) { a -= *b; return a; }
}  // namespace n00321058

// 00321068 (was src/anon/batch_w262.cpp)
namespace n00321068 {
struct W262In { u32 a[20]; u32 b[3]; u32 c[18]; u32 d[9]; u32 x200, x204; };
struct W262Q { u32 a[4]; u8 b; };
struct W262S {
    u8 pad[12];
    W262In in;
    u8 pad2[2108 - 12 - 208];
    u32 x83c, x840;
    W262Q q;
    u8 pad3[2136 - 2116 - 20];
};
void zero_two_words(void*) asm("zero_two_words");
// zero_two_words
void zero_3_words(void*) asm("zero_3_words");
// zero_3_words
void store_zero_byte(void*) asm("store_zero_byte");
// store_zero_byte
void clear_fixed_blocks(void*) asm("clear_fixed_blocks");
/*TARGET 00321068*/
// clear_fixed_blocks
void clear_19_words(u8* p) asm("clear_19_words");
// clear_fixed_blocks
void clear_19_words(u8* p) {  // clear_19_words
    W262S* s = (W262S*)p;
    W262In* in = &s->in;
    W262Q* q;
    int i;
    for (i = 0; i < 20; i++) in->a[i] = 0;
    for (i = 0; i < 3; i++) in->b[i] = 0;
    for (i = 0; i < 18; i++) in->c[i] = 0;
    for (i = 0; i < 9; i++) in->d[i] = 0;
    in->x200 = 0; in->x204 = 0;
    s->x83c = 0; s->x840 = 0;
    q = &s->q;
    for (i = 0; i < 4; i++) q->a[i] = 0;
    q->b = 0;
    zero_two_words(p + 2136);  // zero_two_words
    zero_two_words(p + 2144);  // zero_two_words
    zero_3_words(p + 2152);  // zero_3_words
    zero_3_words(p + 2164);  // zero_3_words
    zero_3_words(p + 2176);  // zero_3_words
    zero_two_words(p + 2188);  // zero_two_words
    store_zero_byte(p + 2713);  // store_zero_byte
    clear_fixed_blocks(p + 2716);  // clear_fixed_blocks
}
}  // namespace n00321068

// 00321198 (was src/anon/tiny_auto80_queue.cpp)
namespace n00321198 {
/*TARGET 00321198*/
void zero_3_words(u32* a0) asm("_Z12zero_3_wordsPj");
void zero_3_words(u32* a0) {  // zero_3_words
    s32 t7 = 2;
    do {
        *a0 = 0;
        t7 -= 1;
        a0 += 1;
    } while (t7 >= 0);
}
}  // namespace n00321198

// 003211c0 (was src/anon/auto80_199_queue.cpp)
namespace n003211c0 {
// Destructor body of a crowd event object: destroys its two sound entries, its voice and
// the base object (does not free the memory).
/*TARGET 003211c0*/
void YS__CROWD_EVENT__dtor(u32 self) asm("_Z21YS__CROWD_EVENT__dtorj");
void YS__CROWD_EVENT__dtor(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
}
}  // namespace n003211c0

// 00321240 (was src/anon/auto80_199_queue.cpp)
namespace n00321240 {
// Deleting destructor of a crowd event object: runs the shared object teardown (its two
// sound entries, its voice and the base object) and frees it.
/*TARGET 00321240*/
void YS__CROWD_EVENT__dtor_delete(u32 self) asm("_Z28YS__CROWD_EVENT__dtor_deletej");
void YS__CROWD_EVENT__dtor_delete(u32 self) {
    u32 s18 = self;
    ((Obj3503e0*)s18)->vt = addr_D_003503e0();

    if (s18 != (u32)-2524) {
        u32 s16 = s18 + 2548;
        u32 s17 = s18 + 2524;
        do {
            if (s17 == s16) {
                break;
            }
            s16 -= 12;
            YS__SINGLETON_SE__dtor(s16);  // list_free_nodes
        } while (1);
    }

    ((Obj3503e0*)s18)->sub_vt = addr_D_00350e48();
    YS__VOICE__dtor_base(s18 + 2492);
    YS__OBJ__dtor_base(s18);
    u32 t = s18;
    (void)t;
    func_00105110(s18);
}
}  // namespace n00321240

// 003212c8 (gap)
namespace n003212c8 {
extern u32 ys_trplayer_vtable asm("ys_trplayer_vtable");
extern u32 ys_party_vtable asm("ys_party_vtable");
extern u32 ys_btlobj_vtable asm("ys_btlobj_vtable");
void YS__SINGLETON_SE__dtor(u32) asm("YS__SINGLETON_SE__dtor");
void YS__VOICE_IOP__dtor(u32) asm("YS__VOICE_IOP__dtor");
void YS__OBJ_ATTACK__clear(u32) asm("YS__OBJ_ATTACK__clear");
void YS__ATTACK_CHECK__dtor(u32) asm("YS__ATTACK_CHECK__dtor");
void big_obj_dtor(u32) asm("big_obj_dtor");
/*TARGET 003212c8*/
// Destructor (0x321338 is the deleting one).
void func_003212c8(u32 self) asm("func_003212c8");
void func_003212c8(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = (u32)&ys_trplayer_vtable;
    YS__SINGLETON_SE__dtor(s16 + 2932);
    ((VObj321*)s16)->vt = (u32)&ys_party_vtable;
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = (u32)&ys_btlobj_vtable;
    YS__OBJ_ATTACK__clear(s16 + 2568);
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);
    u32 t = s16;
    (void)t;
}
}  // namespace n003212c8

// 00321338 (was src/anon/auto80_199_queue.cpp)
namespace n00321338 {
// Deleting destructor of the temporary player: destroys the sound list, voice, attack
// slots and attack checks, the object base, then frees the memory.
/*TARGET 00321338*/
void YS__TRPLAYER__dtor_delete(u32 self) asm("_Z25YS__TRPLAYER__dtor_deletej");
void YS__TRPLAYER__dtor_delete(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_003521e0();
    YS__SINGLETON_SE__dtor(s16 + 2932);  // list_free_nodes

    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);

    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
    func_00105110(s16);
}
}  // namespace n00321338

// 003213a8 (was src/anon/auto80_199_queue.cpp)
namespace n003213a8 {
// Destructor of a minigame player object: tears down voice, attack and battle parts.
/*TARGET 003213a8*/
void YS__NMPLAYER__dtor(u32 self) asm("_Z18YS__NMPLAYER__dtorj");
void YS__NMPLAYER__dtor(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
}
}  // namespace n003213a8

// 00321400 (was src/anon/auto80_199_queue.cpp)
namespace n00321400 {
// Destructor (deleting) for a minigame player object: tears down voice, attack and
// battle parts, then frees it.
/*TARGET 00321400*/
void YS__NMPLAYER__dtor_delete(u32 self) asm("_Z25YS__NMPLAYER__dtor_deletej");
void YS__NMPLAYER__dtor_delete(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
    func_00105110(s16);
}
}  // namespace n00321400

// 00321460 (gap; copy of 0x002061f0, was src/anon/unit_002061d8.cpp)
namespace n00321460 {
/*TARGET 00321460*/
s64 func_00321460(s64 param0, s64 param1, s64 param2, s64 param3) asm("func_00321460");
/*TARGET 00321460*/
s64 func_00321460(s64 param0, s64 param1, s64 param2, s64 param3) asm("func_00321460");
s64 func_00321460(s64 param0, s64 param1, s64 param2, s64 param3) {
    s64 result = 0, arg0 = param0, arg1 = param1, arg2 = param2, arg3 = param3, returnAddr = 0;
    result = 0 + 0;
    return result;
}
}  // namespace n00321460

// 00321468 (was src/anon/tiny_jal_wrappers_flex.cpp)
namespace n00321468 {
u32 YS__ACTION__calc_movement(u32, u32, u32, u32) asm("_Z25YS__ACTION__calc_movementjjjj");
/*TARGET 00321468*/
u32 YS__ACTION_NMGUN__calc_movement(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z31YS__ACTION_NMGUN__calc_movementjjjj");
u32 YS__ACTION_NMGUN__calc_movement(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r16 = 0u;
    r16 = r4;
    r2 = YS__ACTION__calc_movement(r4, r5, r6, r7);
    r2 = r16;
    return r2;
}
}  // namespace n00321468

// 00321490 (gap; copy of 0x00105a10, was src/common/unit_00321490.cpp)
namespace n00321490 {
/*TARGET 00321490*/
void func_00321490(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_00321490");
void func_00321490(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}
}  // namespace n00321490

// 00321498 (was src/anon/auto80_199_queue.cpp)
namespace n00321498 {
// Sora destructor: tears down voice, attack and battle parts.
/*TARGET 00321498*/
void YS__SORA__dtor(u32 self) asm("_Z14YS__SORA__dtorj");
void YS__SORA__dtor(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
}
}  // namespace n00321498

// 003214f0 (was src/anon/auto80_199_queue.cpp)
namespace n003214f0 {
// Sora destructor (deleting): tears down voice, attack and battle parts, then frees him.
/*TARGET 003214f0*/
void YS__SORA__dtor_delete(u32 self) asm("_Z21YS__SORA__dtor_deletej");
void YS__SORA__dtor_delete(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
    func_00105110(s16);
}
}  // namespace n003214f0

// 00321550 (gap; copy of 0x0031e820, was src/anon/auto80_199_queue.cpp)
namespace n00321550 {
// Destructor of a player kind: tears down voice, attack and battle parts (does not free the
// memory).
/*TARGET 00321550*/
void func_00321550(u32 self) asm("func_00321550");
void func_00321550(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
}
}  // namespace n00321550

// 003215a8 (was src/anon/auto80_199_queue.cpp)
namespace n003215a8 {
// Deleting destructor of the LM player object: tears down voice, attack and battle parts, then
// frees it.
/*TARGET 003215a8*/
void YS__LMPLAYER__dtor_delete(u32 self) asm("_Z25YS__LMPLAYER__dtor_deletej");
void YS__LMPLAYER__dtor_delete(u32 self) {
    u32 s16 = self;
    ((VObj321*)s16)->vt = addr_D_0034e8b8();
    YS__VOICE_IOP__dtor(s16 + 2824);
    ((VObj321*)s16)->vt = addr_D_0034ee08();
    YS__OBJ_ATTACK__clear(s16 + 2568);  // array8_free_slots
    YS__ATTACK_CHECK__dtor(s16 + 2640);
    big_obj_dtor(s16);  // big_obj_dtor
    u32 t = s16;
    (void)t;
    func_00105110(s16);
}
}  // namespace n003215a8

// 00321608 (gap; copy of 0x001395f8, was src/anon/unit_001391c8.cpp)
namespace n00321608 {
/*TARGET 00321608*/
void func_00321608(void* t) asm("func_00321608");
void func_00321608(void* t) {
    u32 v = *reinterpret_cast<u32*>(reinterpret_cast<char*>(t) + 0x0c);
    *reinterpret_cast<u32*>(reinterpret_cast<char*>(t) + 0x0c) = v & static_cast<u32>(-9);
}
}  // namespace n00321608

// 00321620 (was src/anon/tiny_auto80_fptr4.cpp)
namespace n00321620 {
u32 YS__MISSION_GAUGE__destroy(u32, u32, u32, u32) asm("_Z26YS__MISSION_GAUGE__destroyjjjj");
extern u8 ys_mission_gauge_vtable asm("ys_mission_gauge_vtable");
/*TARGET 00321620*/
u32 func_00321620(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_00321620jjjj");
u32 func_00321620(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_mission_gauge_vtable;
    ((VObj321*)r4)->vt = r15;
    u32 (*fp_call4_001d1ed0)(u32, u32, u32, u32) = YS__MISSION_GAUGE__destroy;
    r2 = fp_call4_001d1ed0(r4, r5, r6, r7);
    return r2;
}
}  // namespace n00321620

// 00321648 (was src/anon/batch_w17.cpp)
namespace n00321648 {
// set_vtbl_347c00
void func_00106420(void*) asm("func_00106420");
// 0x00316890: definition moved into src/libsupc++/eh_exception.cpp

extern u32 ys_mission_gauge_vtable asm("ys_mission_gauge_vtable");
void YS__MISSION_GAUGE__destroy(void*) asm("YS__MISSION_GAUGE__destroy");
/*TARGET 00321648*/
void YS__MISSION_GAUGE__dtor_delete(void** p) asm("YS__MISSION_GAUGE__dtor_delete");
void YS__MISSION_GAUGE__dtor_delete(void** p) {
    *p = &ys_mission_gauge_vtable;
    YS__MISSION_GAUGE__destroy(p);
    func_00106420(p);
}
}  // namespace n00321648

// 00321680 (gap)
namespace n00321680 {
/*TARGET 00321680*/
void func_00321680(void) asm("func_00321680");
void func_00321680(void) {}
}  // namespace n00321680

// 00321688 (gap)
namespace n00321688 {
/*TARGET 00321688*/
u32 func_00321688(u32 a, u16* b) asm("func_00321688");
u32 func_00321688(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n00321688

// 00321698 (gap)
namespace n00321698 {
/*TARGET 00321698*/
u32 func_00321698(u32 a, u16* b) asm("func_00321698");
u32 func_00321698(u32 a, u16* b) { a -= *b; return a; }
}  // namespace n00321698

// 003216a8 (gap)
namespace n003216a8 {
/*TARGET 003216a8*/
u32 func_003216a8(u32 a, u8* b) asm("func_003216a8");
u32 func_003216a8(u32 a, u8* b) { a -= *b; return a; }
}  // namespace n003216a8

// 003216b8 (gap)
namespace n003216b8 {
/*TARGET 003216b8*/
u32 func_003216b8(u32 a, u32* b) asm("func_003216b8");
u32 func_003216b8(u32 a, u32* b) { a -= *b; return a; }
}  // namespace n003216b8
