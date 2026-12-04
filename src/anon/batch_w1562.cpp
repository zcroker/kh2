#include "../common/types.h"
extern "C" {
extern u8* D_004f3b38;
void dk__BgObj__stop(u8*);
static inline u8* w1562_next(u8* p) { if (!p) return D_004f3b38; return *(u8**)(p + 0x80); }
// 00160d70: moved to src/harata/libdk/bgobj.cpp
}
