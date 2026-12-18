/*
 * System overview: small particle ("ppp") helpers.
 * What it does in the game: an init clears the work of a bone poly effect and
 *   pppRyjDrawShipolyBoneDes frees its buffer; megabirth_can_emit and megabirth_rand_spread_s8 are
 *   emitter checks; vu0_rand01_a returns a VU0 random number (five steps, hand-written VU0).
 * Connections: the Shipoly bone ribbon in unit_00203408.c.
 */
// Linked unit 0x002039c0-0x00203b48 (one namespace per old matched source; class methods in their own namespace).
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_001fb350_obj.h"  // PppCmd
#include "unit_002039c0_structs.hpp"

// 002039c0 (was gap, written for the unit)
namespace n002039c0 {
extern u8* ppp_part_mng asm("ppp_part_mng");
// Effect part init: clears its work (bone poly effect).
void func_002039c0(u8* base, u8* c) asm("func_002039c0");
void func_002039c0(u8* base, u8* c) {
    PppShipolyWork* s = (PppShipolyWork*)(base + (*(s32**)(c + 12))[1] + 160);
    s->field_0 = 0;
    s->field_4 = 0;
    s->field_5 = 1;
    s->buf = 0;
    ppp_part_mng[171] = 1;
}
}  // namespace n002039c0

// 002039f8 (was src/anon/tiny_auto80_queue.cpp)
namespace n002039f8 {
extern u8 ppp_data_header asm("ppp_data_header");
// alloc_aligned16
extern "C" void pppFree(...) asm("pppFree");
// Effect part end: frees the work buffer of a bone poly effect.
/*TARGET 002039f8*/
void pppRyjDrawShipolyBoneDes(u32 a0, u8* pppCmd) asm("_Z24pppRyjDrawShipolyBoneDesjPh");
void pppRyjDrawShipolyBoneDes(u32 a0, u8* pppCmd) {
    PppShipolyWork* pppShipolyWork = (PppShipolyWork*)((u8*)(a0 + (u32)((PppCmd*)pppCmd)->offs[1] + 160));
    u32 v = pppShipolyWork->buf;
    if (v != 0) {
        pppFree(*(u32*)&ppp_data_header, v);
        pppShipolyWork->buf = 0;
    }
}
}  // namespace n002039f8

// 00203a40 (was src/anon/batch_w33.cpp)
namespace n00203a40 {
/*TARGET 00203a40*/
// 0x001dc790: definition moved into src/anon/unit_001dbfd8.cpp

// VU0 random: five vrnext steps seeded with -1, plus 1.0 (hand-written VU0 macro code).
f32 vu0_rand01_a(void) asm("vu0_rand01_a");
// 0x001dc790: definition moved into src/anon/unit_001dbfd8.cpp

// VU0 random: five vrnext steps seeded with -1, plus 1.0 (hand-written VU0 macro code).
f32 vu0_rand01_a(void) {  // vu0_rand01_a
    u32 r;
    asm volatile(
        "addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vrxor R, $vf2x\n\tvrnext.x $vf1, R\n\t"
        "vitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\t"
        "qmfc2 %0, $vf1"
        : "=r"(r) : : "$8");
    union { u32 i; f32 f; } u;
    u.i = r;
    return u.f;
}
}  // namespace n00203a40

// 00203a88 (was src/anon/auto80_199_queue.cpp)
namespace n00203a88 {
/*TARGET 00203a88*/
// 0x001fc678: definition moved into src/anon/unit_001fb350.cpp

s32 megabirth_rand_spread_s8(u32 a0) asm("_Z24megabirth_rand_spread_s8j");
// 0x001fc678: definition moved into src/anon/unit_001fb350.cpp

s32 megabirth_rand_spread_s8(u32 a0) {
    u32 s0 = a0 & 0xFF;
    u32 t7 = s0 << 1;
    f32 f20 = (f32)(s32)t7;
    s0 = s0 >> 1;
    f32 f0 = vu0_rand01_a();  // vu0_rand01_a
    f20 = f20 * f0;
    f0 = (f32)(s32)s0;
    f20 = f20 - f0;
    s32 result = (s32)f20;
    result = (result << 24) >> 24;
    return result;
}
}  // namespace n00203a88

// 00203ae8 (was src/anon/batch_w56.cpp)
namespace n00203ae8 {
/*TARGET 00203ae8*/
// 0x001ef1a0: definition moved into src/anon/unit_001ec098.cpp

// 00203ae8
s32 megabirth_can_emit(u8* a, u8* b) asm("megabirth_can_emit");
// 0x001ef1a0: definition moved into src/anon/unit_001ec098.cpp

// 00203ae8
s32 megabirth_can_emit(u8* a, u8* b)
{
    if (!((PppMbEmitMtx*)a)->parts) return 0;
    u8 t = b[204];
    if (t == 1 || t == 3 || t == 2) { if (!((PppMbEmitMtx*)a)->p84) return 0; }
    if (b[201] && !((PppMbEmitMtx*)a)->p88) return 0;
    return 1;
}
}  // namespace n00203ae8

