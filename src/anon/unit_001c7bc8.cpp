/*
 * System overview: Effect-spawner object file (0x1c7b88-0x1c7f10). One instance lives at a time;
 *   its pointer is ys_prize_mu_instance and its vtable ys_prize_mu_vtable (both retail .data, left as data).
 *   The base class ctor/dtor are 0x1a4db0 / 0x1a4e30.
 * Classes: YS::PRIZE_MU (7), YS::PRIZEOBJ::VTABLE_PRIZE_MU (1).
 * Functions: YS::PRIZEOBJ::VTABLE_PRIZE_MU::check_get, YS::PRIZE_MU::AppearTable,
 *   YS::PRIZE_MU::ClearAll, YS::PRIZE_MU::PRIZE_MU, YS::PRIZE_MU::Scatter, YS::PRIZE_MU::dtor,
 *   YS::PRIZE_MU::dtor_base, YS::PRIZE_MU::dtor_delete, func_001c7b88.
 * Uses: YS::PRIZE, YS::MASSEFFECT::MANAGER, prize_appear_scattered, ys_prize_mu_vtable.
 */
#include "../common/types.h"

// Effect-spawner object file (0x1c7b88-0x1c7f10). One instance lives at a time; its pointer is
// ys_prize_mu_instance and its vtable ys_prize_mu_vtable (both retail .data, left as data). The base class
// ctor/dtor are 0x1a4db0 / 0x1a4e30. The C2 ctor copy at 0x1c7b88 has the same body as 0x1c7bc8.

extern "C" {
extern void* ys_prize_mu_instance;
extern u8 ys_prize_mu_vtable;
extern const u8 D_0036dfe0[];       // 9 table indexes
extern const f32 D_0036dff0[];      // 3 scales
extern const u8 D_0036e000[][16];   // 3 effect descriptors
extern const f32 D_0036e030[];      // 3 unit sizes

void YS__PRIZE__PRIZE(void*, u32, s32, s32);
void func_001a4e30(void*);
void func_00105110(void*);
f32 func_00191b70(void);
s32 func_001a5bd0(u32, s32, f32);
void prize_appear_scattered(void*, const void*, u32);
void YS__PRIZE__CheckGetGauge(u8*, u32, f32);
void YS__MASSEFFECT__MANAGER__clear(u32);
}

extern "C" {

// 0x1c7b88: C2 constructor (same body as the C1).
void func_001c7b88(void* p, u32 a1)
{
    YS__PRIZE__PRIZE(p, a1, 256, 96);
    *(void**)p = &ys_prize_mu_vtable;
    ys_prize_mu_instance = p;
}

// 0x1c7bc8: C1 constructor.
void YS__PRIZE_MU__PRIZE_MU(void* p, u32 a1)
{
    YS__PRIZE__PRIZE(p, a1, 256, 96);
    *(void**)p = &ys_prize_mu_vtable;
    ys_prize_mu_instance = p;
}

// 0x1c7c08 / 0x1c7c38: D2 / D1 destructors.
void YS__PRIZE_MU__dtor_base(void* p)
{
    struct NoTail { ~NoTail() {} } nt;
    *(void**)p = &ys_prize_mu_vtable;
    ys_prize_mu_instance = 0;
    func_001a4e30(p);
}

// Prize spawner destructor: clears the instance pointer and runs the base destructor.
void YS__PRIZE_MU__dtor(void* p)
{
    struct NoTail { ~NoTail() {} } nt;
    *(void**)p = &ys_prize_mu_vtable;
    ys_prize_mu_instance = 0;
    func_001a4e30(p);
}

// 0x1c7c68: D0 (deleting) destructor.
void YS__PRIZE_MU__dtor_delete(void* p)
{
    *(void**)p = &ys_prize_mu_vtable;
    ys_prize_mu_instance = 0;
    func_001a4e30(p);
    func_00105110(p);
}

// Drops the prizes of a table with the prize manager (MU variant), scattered.
void YS__PRIZE_MU__AppearTable(u32 a, u32 b)
{
    f32 k = func_00191b70();
    if (ys_prize_mu_instance) {
        for (s32 i = 0; i < 9; i++) {
            for (s32 j = 0; j < func_001a5bd0(b, i, k); j++)
                prize_appear_scattered(ys_prize_mu_instance, D_0036e000[D_0036dfe0[i]], a);
        }
    }
}

// Prize MU: scatters prizes worth value `x`, largest kinds first.
void YS__PRIZE_MU__Scatter(u32 a0, f32 x)
{
    if (!ys_prize_mu_instance) return;
    for (s32 i = 0; i < 3; i++) {
        s32 n = (s32)(x * D_0036dff0[i] / D_0036e030[i]);
        for (s32 j = 0; j < n; j++) prize_appear_scattered(ys_prize_mu_instance, D_0036e000[i], a0);
        x -= D_0036e030[i] * (f32)n;
    }
}

// 0x1c7ea8: virtual method (last vtable slot); `this` is unused.
void YS__PRIZEOBJ__VTABLE_PRIZE_MU__check_get(void* self, u8* o)
{
    YS__PRIZE__CheckGetGauge(o, 0, D_0036e030[o[20]]);
}

struct PrizeMuV { u8 pad_0[0x9f4]; u32 f_9f4; };
// Clears all Atlantica prize effects, if the prize object exists.
void YS__PRIZE_MU__ClearAll(void)
{
    u8* p = (u8*)ys_prize_mu_instance;
    if (p) YS__MASSEFFECT__MANAGER__clear(((PrizeMuV*)p)->f_9f4);
}

}  // extern "C"
