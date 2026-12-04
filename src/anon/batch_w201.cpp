#include "../common/types.h"

extern "C" {
void wtarget_00159728(u32, u32, u32, u32) asm("_Z16wtarget_00159728jjjj");
void wtarget_002ead48(u32, u32, u32, u32) asm("_Z16wtarget_002ead48jjjj");
void Ti__MGJump__task_exec(u32, u32, u32, u32) asm("_Z21Ti__MGJump__task_execjjjj");
extern f32 D_004f35b0;
extern f32 D_00363448;
extern void Ti__Cord__step(void*, s32, f32);

// 00159728: static initialiser, now made by gcc in src/anon/unit_00159240.cpp
void wtarget_002ead48(u32 a, u32 b, u32, u32);  // 002ead48: moved to src/anon/unit_002eaa68.cpp
void Ti__MGJump__task_exec(u32 a, u32, u32, u32);  // 0x002dce80: definition moved into src/anon/unit_002da040.cpp
void Ti__MGHachimitsu__get_horizontal_range(u8* a, f32* b, f32* c);  // 0x002d8d40: definition moved into src/anon/unit_002d6f70.cpp
}
