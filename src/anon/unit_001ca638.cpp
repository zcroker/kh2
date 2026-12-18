/*
 * System overview: one prize manager type (YS::PRIZE_KIND7); prizes are the orbs, munny and items
 *   that enemies and objects drop.
 * What it does in the game: the constructors (two copies) build the base prize manager, set the
 *   kind 7 vtable (0x351f78) and register the instance (0x351f68); the destructors clear it; one
 *   function scatters a given count of each of the 9 prize kinds; another gives a prize to the
 *   player when it can be picked up and runs the table entry for its kind.
 * Globals: the const tables 0x36e0f8-0x36e140 (retail data).
 */
// Linked unit 0x1ca638-0x1ca8e0: effect class with vtable 0x351f78 and instance pointer 0x351f68
// (C2 constructor copy 0x1ca638 written here). Its const tables 0x36e0f8-0x36e140 stay retail data.

#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"

// ---- 001ca638 gap: C2 copy of the constructor at 0x1ca678
namespace n001ca638 {
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_kind7_vtable asm("ys_prize_kind7_vtable");
u32 func_001ca638(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001ca638");
extern u32 ys_prize_kind7_instance asm("ys_prize_kind7_instance");
// Prize manager constructor (copy of the kind 7 one): builds the base prize manager, sets the kind
// 7 vtable and registers its instance.
u32 func_001ca638(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_kind7_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    ys_prize_kind7_instance = r16;
    return r2;
}
}  // namespace n001ca638

// ---- 001ca678 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001ca678 {
u32 YS__PRIZE__PRIZE(u32, u32, u32, u32) asm("_Z16YS__PRIZE__PRIZEjjjj");
extern u8 ys_prize_kind7_vtable asm("ys_prize_kind7_vtable");
u32 YS__PRIZE_KIND7__PRIZE_KIND7(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z28YS__PRIZE_KIND7__PRIZE_KIND7jjjj");
extern u32 ys_prize_kind7_instance asm("ys_prize_kind7_instance");
// Prize manager constructor (kind 7): builds the base prize manager and registers its
// instance.
u32 YS__PRIZE_KIND7__PRIZE_KIND7(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r6 = (u32)((s32)0u + (256));
    r7 = (u32)((s32)0u + (96));
    r16 = r4;
    r2 = YS__PRIZE__PRIZE(r4, r5, r6, r7);
    r15 = (u32)&ys_prize_kind7_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    ys_prize_kind7_instance = r16;
    return r2;
}
}  // namespace n001ca678

// ---- 001ca6b8 from src/anon/tiny_auto80_fptr4.cpp
namespace n001ca6b8 {
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_kind7_vtable asm("ys_prize_kind7_vtable");
u32 YS__PRIZE_KIND7__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26YS__PRIZE_KIND7__dtor_basejjjj");
extern u32 ys_prize_kind7_instance asm("ys_prize_kind7_instance");
// Prize manager (kind 7) destructor (base): clears the instance pointer and runs the
// base destructor.
u32 YS__PRIZE_KIND7__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_kind7_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    ys_prize_kind7_instance = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001ca6b8

// ---- 001ca6e8 from src/anon/tiny_auto80_fptr4.cpp
namespace n001ca6e8 {
u32 func_001a4e30(u32, u32, u32, u32) asm("_Z13func_001a4e30jjjj");
extern u8 ys_prize_kind7_vtable asm("ys_prize_kind7_vtable");
u32 YS__PRIZE_KIND7__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z21YS__PRIZE_KIND7__dtorjjjj");
extern u32 ys_prize_kind7_instance asm("ys_prize_kind7_instance");
// Prize manager (kind 7) destructor: clears the instance pointer and runs the base
// destructor.
u32 YS__PRIZE_KIND7__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r13, r14;
    r14 = (u32)&ys_prize_kind7_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r14;
    ys_prize_kind7_instance = 0u;
    u32 (*fp_call4_001a4e30)(u32, u32, u32, u32) = func_001a4e30;
    r2 = fp_call4_001a4e30(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001ca6e8

// ---- 001ca718 from src/anon/batch_w13.cpp
namespace n001ca718 {
void func_00105110(void*) asm("func_00105110");
void func_001a4e30(void*) asm("func_001a4e30");
extern u8 ys_prize_kind7_vtable asm("ys_prize_kind7_vtable");
extern void* ys_prize_kind7_instance asm("ys_prize_kind7_instance");
// Prize type 7 destructor: clears its global instance and frees the prize.
void YS__PRIZE_KIND7__dtor_delete(void** p) asm("YS__PRIZE_KIND7__dtor_delete");
void YS__PRIZE_KIND7__dtor_delete(void** p) {
    *p = &ys_prize_kind7_vtable;
    ys_prize_kind7_instance = 0;
    func_001a4e30(p);
    func_00105110(p);
}
}  // namespace n001ca718

// ---- 001ca758 from src/anon/batch_w90.cpp
namespace n001ca758 {
extern void* ys_prize_kind7_instance asm("ys_prize_kind7_instance");
extern const u8 k_prize_kind7_kind_slot[] asm("k_prize_kind7_kind_slot");
extern const u8 k_prize_kind7_desc[][16] asm("k_prize_kind7_desc");
void prize_appear_scattered(void*, const void*, u32) asm("prize_appear_scattered");
// Drops prizes by kind: for each of the 9 prize kinds, scatters the given count of that prize.
void prize_drop_by_counts(u32 a0, u8* cnt) asm("prize_drop_by_counts");
void prize_drop_by_counts(u32 a0, u8* cnt)
{
    if (!ys_prize_kind7_instance) return;
    for (s32 i = 0; i < 9; i++)
        for (s32 j = 0; j < cnt[i + 2]; j++)
            prize_appear_scattered(ys_prize_kind7_instance, k_prize_kind7_desc[k_prize_kind7_kind_slot[i]], a0);
}
}  // namespace n001ca758

// ---- 001ca830 from src/anon/auto80_199_queue.cpp
namespace n001ca830 {
struct PrizeV { u8 pad_0[0x14]; u8 f_14; u8 pad_15[0x13]; u32 f_28; };
void prize_try_collect(u32, u8* a1) asm("_Z17prize_try_collectjPh");
extern u32 ys_player asm("ys_player");
// When the player exists, the prize has bit 0 set and it can be picked up, gives it to the player
// and calls func_001d86a0 with the table entry for its kind.
void prize_try_collect(u32, u8* prizeV) {
    u32 s0 = ys_player;
    if (YS__OBJ__is_exist(s0) == 0) {
        return;
    }
    if ((((PrizeV*)prizeV)->f_28 & 1u) == 0) {
        return;
    }
    if (((u32(*)(u32, u32, f32, f32))YS__PRIZEEFFECT__can_get)((u32)prizeV, s0, 0.0f, 0.0f) == 0) {
        return;
    }
    YS__PRIZEEFFECT__get(prizeV, s0, 0);
    func_001d86a0(D_0036e128[(u32)((PrizeV*)prizeV)->f_14], 0);
}
}  // namespace n001ca830

