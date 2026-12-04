#include "../common/types.h"
typedef struct P22 { u8 pad[0x210]; u16 r[3]; } P22;
typedef struct Q22 { u8 pad[9]; u8 k; } Q22;
s32 YS__SHEET__adjust_element_ability(s32 a0, s32 v, P22* p, Q22* q);  // 0x001a22b0: definition moved into src/anon/unit_0019fb70.cpp
