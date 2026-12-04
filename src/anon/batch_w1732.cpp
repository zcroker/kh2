#include "../common/types.h"

extern "C" {
void YS__EVENT_CAMERA__make_matrix(void*);
void func_001024a8(void*);
void func_00226ed0(void*);
void func_00226f20(void*);
void func_00139598(void*);
extern u8* D_0035037c;
extern s32 D_0035de60;

void YS__EVENT__ExecCameraTask(void* a);  // 0x00197ac0: definition moved into src/anon/unit_00195d00.cpp

void func_00226ee8(void* p);  // 0x00226ee8: definition moved into src/anon/unit_00224780.cpp

struct T0013d1d0 { u8 pad[0x20]; u32 flags; };
struct S0013d1d0 { u8 pad[0x104]; u8 sub[0x198]; T0013d1d0* q; };
void func_0013d1d0(S0013d1d0* p);  // 0x0013d1d0: definition moved into src/anon/unit_0013a8b8.cpp
}
