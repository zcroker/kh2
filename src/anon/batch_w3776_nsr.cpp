#include "../common/types.h"
extern "C" {
struct Ent4 { u8 a; s8 b; u8 c, d; };
struct Tbl { s32 count; Ent4 e[1]; };
u8* func_002a9d68(void);
void func_00287bc0(void);
s32 func_0028b038(u32);
u32 func_002a92a0(s32);
s32 Tz__JmQuest__GetQuestStat(u32);
void Tz__JmNewInfo__SetQuestFlg(s32);
extern u32 D_0035f200;
extern Tbl* D_0035f608;
}

/* Walks up to 10 table entries from a base index; for each valid id that is not
   in state 3 and whose bit is clear in the owner bitset, calls Tz__JmNewInfo__SetQuestFlg. */
extern "C" {
void Tz__JmQuest__UpdateNewMark(void);  // 0x002a98a8: definition moved into src/anon/unit_002a98a8.cpp
}
