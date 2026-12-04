#include "../common/types.h"

extern "C" {

struct E24 { s16 id; s16 k; u8 pad4[10]; u16 f14; u16 n; u16 pad18; u32 off; };
struct H16 { u8 pad0[6]; s16 count; u8 pad8[8]; E24 e[1]; };
struct Sub8 { s16 a; u16 b; u32 off; };
H16* get_global_36f1d0(void);
u32 func_001a6d08(s32);
void Tz__IShopInfo__AddItemData(u32, u8*, u32, u32);

void func_002640a8(s32 a0, u16 a1, u32 a2);  // 0x002640a8: definition moved into src/anon/unit_002640a8.cpp

s32 func_00287cd0(void);
s32 func_00289310(u32);
void func_002890e0(u32, s32, s32, s32, s32);
u32 func_002891e8(u32);
void Tz__Select__SetSeqNum(u32, u32, s32, s32, s32, s32, s32);
s32 func_00289358(u32);
void Tz__CmSLBase__UpdateListMess(s32);
s32 Tz__MenuCursor__isExist(u32);
u32 func_002891d0(u32);
void Tz__MenuCursor__SetParent(u32, u32);
s32 func_0028d6e8(u32);
void Tz__LightCur__setParent(u32, u32);
void func_0025d560(void);
void func_0025f588(void);
extern u32 D_0035f67c;
extern u32 D_0035f64c;

void func_0025d3c8(u32 a0, s32 a1, u32 a2);  // 0x0025d3c8: definition moved into src/anon/unit_002588e8.cpp

void Tz__CmLoad__DrawSelector(u32 a0, s32 a1, u32 a2);  // 0x0025f430: definition moved into src/anon/unit_0025da20.cpp

struct P6 { s16 x, y, z; };
extern P6* D_0035f4e8;
union UP6 { P6* p; s16 h; };
extern UP6 D_0035f4ec_ asm("D_0035f4ec");
#define D_0035f4ec D_0035f4ec_.p

void Tz__ChgWeapon__Set(s32 a0, s32 a1, s32 a2, P6* a3);  // 0x002933d8: definition moved into src/anon/unit_00292e60.cpp

union UN { s32 n; u16 h; };
struct T9 { u8 pad[8]; UN n; };
struct G { u8 pad[484]; u16 bits[1]; };
union UPg { G* p; u16 h; };
G* func_002a9d68(void);
T9* func_00294000(s32);
extern UPg D_0035f620;

static inline u32 bt(u16* b, s32 i) { return b[(u32)i >> 4] & (1 << (i & 15)); }
static inline void bs(u16* b, s32 i) {
    if (!bt(b, i)) b[(u32)i >> 4] |= 1 << (i & 15);
}

s32 Tz__JmComplete__isPuzzleGameComp(s32 a0);  // 0x002ae768: definition moved into src/anon/unit_002a99c8.cpp

}
