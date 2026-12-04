#include "../common/types.h"
extern "C" {
s32 func_00224e90(void);
void func_0014ce20(s32);
void sa__MUSICAL_2D__init(void);
void func_0022b730(void);
void func_00225208(void);
s32 sa__EVENT__checkMusicalMemory(void);
void func_00229370(void);
void func_00228f18(void);
void sa__MUSICAL_GAUGE3__init(void);
void sa__MUSICAL_GAUGE4__init(void);
void func_00228618(void);
s32 func_002249a8(s32);

// The default call stores into r and returns through the shared return,
// so it stays a jal; the case calls are direct returns (sibcalls).
s32 sa__EVENT__musical_2d_init(void);  // 0x00224d48: definition moved into src/anon/unit_00224780.cpp
}
