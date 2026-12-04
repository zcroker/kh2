#include "../common/types.h"
extern "C" {
extern void YS__MISSION_GAUGE__deactivate(u8*);
extern float Ti__Cord__init(u8*);
void YS_LIMIT_close_gauge(u8* a) asm("_ZN2YS5LIMIT11close_gaugeEv");
void YS_LIMIT_close_gauge(u8* a);  // 0x001b5878: definition moved into src/anon/unit_001b2780.cpp
float func_002dd218(u8* a);  // 0x002dd218: definition moved into src/anon/unit_002da040.cpp
}
