#include "../common/types.h"
struct V4w1574 {
    f32 x, y, z, w;
    V4w1574() {}
    V4w1574(const V4w1574& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct E15c { f32 m[9]; s32 off; s32 bit; s32 a2c; s32 a30; s32 a34; u8 pad[104-56]; };
struct Alloc15c { union { void* (**vt)(Alloc15c*, s32, void*); f32 f; }; };
struct QW10d { f32 x, y, z, w;
    QW10d() {}
    QW10d(const QW10d& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct Tgt10d { s32 a, b, c, d, e; };
struct Hit10d { s32 p0; f32 r; s32 p8; s32 z; QW10d v; Hit10d() { z = 0; } };
struct Act10d { u8 pad[0xb60]; s32 b60; u8 pad2[0xcec - 0xb64]; s32 cec; };
struct QW187 { f32 x, y, z, w; QW187() {} } __attribute__((aligned(16)));
struct Kind187 { s32 p0; s32 type; };
struct Obj187 { u8 p0[12]; Kind187* kind; u8 p1[320 - 16]; u8 mot[1]; };
struct Ev187 { s32 p0; u32 flags; };
static inline void Scale187(QW187* r, QW187* a, f32 k) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(r), "r"(a), "f"(k) : "$8", "memory");
}
extern "C" {
extern s32 D_0034af28;
extern E15c* D_0034af20;
extern s32 D_0034af24;
union U15c { u64 v; f32 f; };
extern U15c D_0034af30;
extern Alloc15c* D_0034c738;
void dk__BgObj__ctor_b(void*, E15c*, s32, V4w1574, V4w1574, V4w1574, s32, s32, s32, s32, s32);
void dk__ObjEntry__create(s32 base, u64 mask);  // 0x0015c2a0: definition moved into src/anon/unit_0015bab8.cpp
f32 kn__FriendPersonality__getSearchEnemyRange(s32);
void func_00190128(Tgt10d*);
QW10d* YS__OBJ__get_pos(Act10d*);
void kn__Friend__setAttackTarget(s32, Tgt10d*, QW10d*, f32);
s32 Tgt10d_is_exist(Tgt10d*) asm("_ZNK2YS6TARGET8is_existEv");
s32 Tgt10d_can_attack(Tgt10d*) asm("_ZNK2YS6TARGET10can_attackEv");
s32 YS__TARGET__each(Tgt10d*, s32);
s32 kn__Friend__is_active_enemy_target(Tgt10d*);
void YS__COLLISION__set(Hit10d*, s32, s32);
void func_0010d2b8_impl(Act10d* self, void* unused, Tgt10d* out) asm("_Z28kn__Friend__searchEnemy_freePv");
void func_0010d2b8_impl(Act10d* self, void* unused, Tgt10d* out);  // 0x0010d2b8: definition moved into src/anon/unit_0010ce78.cpp
void YS__TRPLAYER__ExecReflect(Obj187*, Ev187*, s32, s32, f32);
s32 YS__OBJ__is_jump(Obj187*);
void f17f488_187(void*, s32, f32, f32) asm("_Z19YS__MOTION__start_2iiff");
void push_187(void*, s32, f32, f32, void*) asm("_ZN2YS6MOTION4pushEiffPFvPNS_3OBJEE");
void YS__OBJ__get_dir(QW187*, Obj187*);
void YS__BTLOBJ__exec_damage_hitback(Obj187*, QW187*, f32);
void ctarget_00186a90_187(Obj187*, QW187*, f32) asm("_Z23YS__BTLOBJ__set_hitbackjjjj");
static inline void Back187(QW187* t, Obj187* self) { QW187 v; YS__OBJ__get_dir(&v, self); Scale187(t, &v, -1.0f); }
// 00187018: moved to src/anon/unit_00185d10.cpp
void YS__BTLOBJ__exec_reflect_default(Obj187* self, Ev187* ev, s32 a2, s32 mot, f32 spd);
}
