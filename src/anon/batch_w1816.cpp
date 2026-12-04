#include "../common/types.h"

// --- 002f12b0: start a timed turn towards an angle (degrees) around an object
struct W1816Turn { bool rev; u32 h; f32 time; f32 dst; f32 speed; f32 val; };
struct W1816Q { f32 x, y, z, w; };

// --- 00187300
#define W1816_AI __attribute__((always_inline))
struct W1816V {
    f32 x, y, z, w;
    W1816V& operator=(const W1816V& o) {
        if (this != &o) {
            asm volatile(".set noreorder\n\tlq $8, 0(%1)\n\tsq $8, 0(%0)\n\t.set reorder" : : "r"(this), "r"(&o) : "$8", "memory");
        }
        return *this;
    }
} __attribute__((aligned(16)));
static inline W1816_AI W1816V operator+(const W1816V& a, const W1816V& b) {
    W1816V r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W1816_AI W1816V operator-(const W1816V& a, const W1816V& b) {
    W1816V r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline W1816_AI f32 W1816Len(const W1816V& v) {
    f32 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tvmul.xyz $vf1, $vf1, $vf1\n\tvaddy.x $vf1, $vf1, $vf1y\n\tvaddz.x $vf1, $vf1, $vf1z\n\tvsqrt Q, $vf1x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tmtc1 $8, %0\n\t.set reorder" : "=f"(r) : "r"(&v) : "$8", "memory");
    return r;
}
struct W1816Ob { u8 pad[1376]; W1816V pos; };
struct W1816Tg { W1816Ob* owner; };

// --- 00189e18
struct W1816Act;
struct W1816Sub { u8 pad[32]; u32 flags; u8 pad2[252 - 36]; W1816Act* tgt; };
struct W1816Act { u8 p0[320]; W1816Sub sub; };
struct W1816Buf { f32 v[8]; };
#define W1816F(o, off, T) (*(T*)((u8*)(o) + (off)))

extern "C" {
void YS__OBJ__get_dir(W1816Q*, u32);
f32 func_0017ce10(f32);
f32 func_002f8ad0(f32, f32);
void dk__Turn__start(W1816Turn* s, f32 deg, u32 h, f32 t, s32 flag);  // 0x002f12b0: definition moved into src/anon/unit_002f12b0.cpp

s32 func_00190180(W1816Tg*);
void YS__TARGET__get_pos(W1816V*, W1816Tg*);
W1816V* YS__OBJ__get_pos(W1816Ob*);
void YS__OBJ__turn_to_dir(W1816Ob*, W1816V*, f32);
}
static inline W1816V W1816Pos(W1816Tg* t) { W1816V r; YS__TARGET__get_pos(&r, t); return r; }
extern "C" {
s32 YS__BTLOBJ___turn_to_target_range(W1816Ob* self, W1816Tg* t, f32 r) asm("_Z33YS__BTLOBJ___turn_to_target_rangejjjj");
// 00187300: moved to src/anon/unit_00185d10.cpp

extern W1816Act* D_0034e948;
s32 YS__OBJ__is_exist(W1816Act*);
void func_00190128(W1816Buf*);
void func_00190878(W1816Buf*, W1816Act*, s32);
s32 YS__PLAYER_COMMAND__force_override(s32, s32, s32, W1816Buf*, s32, s32);
s32 YS__PLAYER_COMMAND__override(s32, s32, s32, W1816Buf*, s32, s32);
void YS__ANMATR__ReactionCommand(W1816Act* self, s32 a, s32 b);  // 0x00189e18: definition moved into src/anon/unit_00189d38.cpp
}
