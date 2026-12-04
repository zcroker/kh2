#include "../common/types.h"
struct Sub {
    s32 a; s32 b; u8 c; s32 d; s32 e; s32 f; s32 g;
};
// The c..f fields are cleared through these one-field types: a type unrelated to Sub
// keeps the stores ordered after the p->/q-> field stores the way the original schedules them.
struct Word { s32 v; };
struct Byte { u8 v; };
#define CLEAR_WORD(base, off) (((Word*)((u8*)(base) + (off)))->v = 0)
#define CLEAR_BYTE(base, off) (((Byte*)((u8*)(base) + (off)))->v = 0)
struct Tmr { u8 pad[0x30]; void* f30; };
struct Mgr {
    s32 mode; s32 f4; s32 f8; u8 fc; u8 pad[7];
    Sub s1; Sub s2;
    Tmr* f4c;
};
extern "C" {
extern Mgr* D_00350df0;
extern u32 D_0034f240;
extern u8 D_00351ec8[];
s32 func_001bb9f0(void);
void YS__GAMEOVER__check_mickey(Mgr*);
void func_001c8d80(void*, s32);
void YS__GAMEOVER__setup(Mgr*);
void dk__BGM__GameOver(void);
void func_002ba2e8(s32, s32);
s32 func_00195328(s32);
void* func_001050d8(s32);
void YS__EVENT__EVENT(void*, s32, s32);
void YS__EVENT__set_camera_target(void*, s32);
void YS__EVENT__start(void*);
void func_00138480(s32);
Tmr* func_00102c18(s32, s32, void*);
void func_001af398(void);
void func_001af3e0(void);

// Initialises the manager, registers it globally and starts its timer (built with -fno-strict-aliasing).
void YS__GAMEOVER__GAMEOVER(Mgr* m, s32 arg1, s32 mode);  // 0x001aedf8: definition moved into src/anon/unit_001ada38.cpp
}
