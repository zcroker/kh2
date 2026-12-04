#include "../common/types.h"

inline void* operator new(unsigned int, void* p) { return p; }
struct W1573_Z12 { s32 a, b, c; W1573_Z12() { a = 0; b = 0; c = 0; } };

static inline f32 W1573_VRand(void)
{
    f32 u;
    asm volatile("addi $8, $0, -1\n\tqmtc2 $8, $vf2\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvrxor R, $vf2x\n\tvrnext.x $vf1, R\n\tvitof0.x $vf2, $vf2\n\tvadd.x $vf1, $vf1, $vf2\n\tqmfc2 %0, $vf1" : "=r"(u) : : "$8");
    return u;
}
struct W1573_RandArg { s32 id; s32 off; f32 a; f32 b; f32 c; u8 two; };
struct W1573_T1 { u8 pad[12]; s32* p; };
union W1573_FU { f32 f; s32 i; };

extern "C" {
void func_00190128(void*);
void YS__COMMAND__clear(void*);
void YS__PLAYER_COMMAND__clear_override(void*);
void func_00320730(void*);
void YS__RECOM__init(void*);
void YS__PLAYER_COMMAND__clear_menu(void*);
void func_001bd3a0(void*);
void slot_clear(void*) asm("_ZN2YS12COMMAND_SLOT5clearEv");
void menu_clear(void*) asm("_ZN2YS12COMMAND_MENU5clearEv");
void menu_reset(void*) asm("_ZN2YS12COMMAND_MENU12reset_cursorEv");
extern u8 D_00351228[];
extern s32 D_01d9ea9c;
extern u8* D_01d9e6e0;
extern f32 D_01d9e360[];
f32 ppp_rand_up_fv_scale(f32, f32);
f32 ppp_rand_down_fv_scale(f32, f32);

void YS__PLAYER_COMMAND__PLAYER_COMMAND(u8* p);  // 0x001bcf80: definition moved into src/anon/unit_001bc568.cpp

void pppRandUpFV(u8* o, W1573_RandArg* __restrict__ s, W1573_T1* t);  // 0x001ed2e0: definition moved into src/anon/unit_001ec098.cpp

void pppRandDownFV(u8* o, W1573_RandArg* __restrict__ s, W1573_T1* t);  // 0x001ed490: definition moved into src/anon/unit_001ec098.cpp
}
