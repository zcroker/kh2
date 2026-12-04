// w3724 (from helper w2421): built with -fno-strict-aliasing. Plain C, no asm.
#include "../common/types.h"
namespace n002ae320 {
struct Ent { u8 a; u8 b; };
struct Bits {
    u32 w[2];
    s32 Test(u32 b) { return w[b >> 5] & (1 << (b & 31)); }
    void Set(u32 b) { u32* p = &w[b >> 5]; *p |= 1 << (b & 31); }
};
struct HBits {
    u16 h[1];
    s32 Test(u32 b) { return h[b >> 4] & (1 << (b & 15)); }
    void Set(u32 b) { u16* p = &h[b >> 4]; *p |= 1 << (b & 15); }
};
struct Flags { u8 pad[0x144]; Bits x[10]; Bits y[10]; u8 pad2[484 - 0x144 - 160]; HBits hb; };
struct Rec { u8 a; u8 b; u8 pad[14]; };
struct Tbl { u8 pad[8]; s32 n; u8 pad2[4]; Rec r[1]; };
extern "C" {
extern Flags* D_0035f620;
extern Bits* D_0035f624;
extern s32 D_0035f628;
extern s32 D_0035f62c;
Tbl* func_00294000(s32);
Flags* func_002a9d68(void);
Ent* YS__JIGSAW__Each(Ent*);
s32 YS__JIGSAW__is_get(Ent*);
s32 func_002b3ac8(s32);
}
static inline s32 T1(u8 a, u8 b) { return D_0035f624[a].Test(b); }
static inline void S1(u8 a, u8 b) { D_0035f624[a].Set(b); }
static inline s32 TY(u8 a, u8 b) { return D_0035f620->y[a].Test(b); }
static inline void SY(u8 a, u8 b) { D_0035f620->y[a].Set(b); }
extern "C" {
// Rebuilds the seen/collected bit tables and their counters (D_0035f628 total, D_0035f62c set).
// The unused i++ in the second loop gives it one latch, which matches the original block frequencies.
void Tz__JmComplete__CheckPuzzle(void);  // 0x002ae320: definition moved into src/anon/unit_002a99c8.cpp
}
}
