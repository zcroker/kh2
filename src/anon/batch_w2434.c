#include "../common/types.h"

typedef struct O_0016f610 {
    u8 pad[0x4c];
    u16 h4c;
    u16 h4e;
    u8 p50[7];
    s8 b57;
} O_0016f610;

extern u8 D_0032e020[];
u16* YS__SAVERAM_BATTLE__get_formram(void*, s32);
u16* YS__SAVERAM_BATTLE__get_partram(void*, u16);

static inline __attribute__((always_inline)) u16 getK_0016f610(O_0016f610* o) { return o->h4c; }

u16 func_0016f610(O_0016f610* o, s32 a1);  // 0x0016f610: definition moved into src/anon/unit_0016e8f8.cpp

extern s32 D_0035f12c;
extern u8 D_0035f130;
extern s8 D_0035f129;
extern u8 D_0035f128;
extern s16 D_01e21ec0[2][4];
void Tz__CmCustom__Init(void);

void func_0026ec98(void);  // 0x0026ec98: definition moved into src/anon/unit_0026c450.cpp

/* 0011efe8: clear low nibbles in place (u64 at a time, then bytes); twin of 0011f1a8 */
struct O_0011efe8;
struct Ovt_0011efe8 { u8 pad[0x30]; s32 (*fn)(struct O_0011efe8*); };
struct O_0011efe8 { struct Ovt_0011efe8* vt; };

void kn__Model__clearDisplayFlag(struct O_0011efe8* o, u8* p);  // 0x0011efe8: definition moved into src/anon/unit_0011c128.cpp
