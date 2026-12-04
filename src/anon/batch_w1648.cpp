#include "../common/types.h"
// w1648: target picking near 0x119fc0 (YS::TARGET search loops).
extern "C" void func_00190128(void*);
struct W1648QW { f32 x, y, z, w; W1648QW() {} } __attribute__((aligned(16)));
// YS::TARGET (5 words); the constructor runs the init routine twice.
struct W1648Tgt {
    s32 a, b, c, d, e;
    W1648Tgt() { func_00190128(this); func_00190128(this); }
};
// Hit sphere filled by YS__COLLISION__set: radius at +4, centre at +16.
struct W1648Hit { s32 p0; f32 r; s32 p8; s32 z; W1648QW v; W1648Hit() { z = 0; } };
struct W1648Kind { s32 p0, p4; u32 flags; };
struct W1648Obj { u8 p0[12]; W1648Kind* kind; u8 p1[268 - 16]; u32 f10c; u8 p2[0xae4 - 0x110]; s32 ae4; };
struct W1648Act { u8 pad[0xb7c]; u32 b7c; };
extern "C" {
extern s32 D_00341708;
s32 W1648_is_exist(W1648Tgt*) asm("_ZNK2YS6TARGET8is_existEv");
s32 W1648_can_attack(W1648Tgt*) asm("_ZNK2YS6TARGET10can_attackEv");
s32 YS__TARGET__each(W1648Tgt*, s32);
s32 kn__Friend__is_active_enemy_target(W1648Tgt*);
void YS__COLLISION__set(W1648Hit*, W1648Obj*, s32);
W1648QW* YS__OBJ__get_pos(W1648Act*);
s32 func_00119f48(u32);
void kn__Friend__searchEnemy_playerTarget(W1648Act*, W1648Tgt*, W1648Tgt*);
static inline bool W1648_valid(W1648Tgt* t) { return W1648_is_exist(t) && t->a != 0; }
// Pick the nearest attackable target (distance to its hit sphere surface); fall back to
// kn__Friend__searchEnemy_playerTarget, then to *src. Writes the result to *out when it is valid.
void kn__Friend__searchEnemy_peterpan(W1648Act* self, W1648Tgt* src, W1648Tgt* out);  // 0x00119fc0: definition moved into src/anon/unit_00119f48.cpp
}
