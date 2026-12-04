#include "../common/types.h"
extern "C" {
void sprintf(char*, char*, s32, s32, s32, s32, s32, s32, s32, s32);
extern char D_0036eeb0[];
extern char D_01d9e4b0[];
/* Empty asm ties keep the two lo_sum addresses of the buffer apart and place the second one before the load. */
char* ppp_format_performance(u8* p);  // 0x001e6100: definition moved into src/anon/unit_001e0cb8.cpp
}
