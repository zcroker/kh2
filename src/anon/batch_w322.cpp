#include "../common/types.h"
struct W322Ent { s8 c0; s8 c1; s8 c2; s8 c3; };
struct W322Sav { u8 pad[488]; W322Ent e[1][48]; };
struct W322G { u8 pad[28]; s16 h28; s16 h30; s16 h32; s16 h34; u8 pad2[44-36]; u32 bits[2];
    u32 :11; u32 b11:1; u32 b12:2; };
struct W322S3 { u8 b0; u8 b1; u8 b2; };
union W322GU { W322G* p; u8 c; };
struct W322Pr { s8 a; s8 b; };
extern "C" {

extern W322GU D_0035f638;
W322Sav* func_002a9d68(void);
W322S3* Tz__JmPuzzle__GetImageInfo(s32);  // list_entry_by_index_checked
u32 func_002b2380(s32, s32);
void Tz__JmPuzzle__ShowCursor(s32);
void Tz__JmPuzzle__UpdateCursor(s32);
void Tz__JmPuzzle__UpdatePiece(s32);
void Tz__JmPuzzle__HideCursor(s32);
extern W322Pr D_003741b0[];
s32 find_halfword_index(u32, s32);  // find_halfword_index
s32 func_002811b0(u32, s32);
u32 Tz__ItemInfo__GetItemTypeMask(u8* o, s32 a1, s32 m);  // 0x00281fe0: definition moved into src/anon/unit_00281cf0.cpp
static inline void w322_setbit(u32* p, u32 n) { p += n >> 5; *p |= 1 << (n & 31); }
void Tz__JmPuzzle__PieceSel(u32 fl);  // 0x002b0fc8: definition moved into src/anon/unit_002b0950.cpp
}
