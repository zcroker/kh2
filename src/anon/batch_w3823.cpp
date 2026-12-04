// YS__SAVEPOINT__recover: walks four slots; for each live object either restarts it (1950/1a20, sets the dirty flag)
// or resets it (1a50/1910), then releases it (17c8).
// Partial asm: g pinned to s4; a1 pinned (r) so the call argument 1 is set before the full() test, which lets
// reorg redirect that branch past the second li a1,1; the empty asm volatile keeps that li after the andi so it
// fills the bnez delay slot. Closest pure C: 1 line (bnez slot left empty).
#include "../common/types.h"
struct Obj196 { s32 a0; s32 a4; u8 pad[0x178]; s32 c180; s32 c184; u8 pad2[0xd4]; s32 c25c;
  s32 ilt2() { return c180 < c184; } bool full() { return a0 >= a4; }
};
struct Self { u8 pad[0x9fc]; u8 f9fc; u8 f9fd; };
extern "C" {
Obj196* YS__SHEET__AllocPart(s32, s32);
void YS__SHEET__Free(Obj196*);
void YS__SHEET___add_hp(Obj196*, s32, s32);
void YS__SHEET__add_hp(Obj196*, s32, s32, s32);
void YS__SHEET__add_mp(Obj196*, s32, s32);
void func_001a1a50(Obj196*, s32);
s32 YS__SHEET__is_mpdrive(Obj196*, s32);
s32 func_001a8bd0(s32);
s32 func_001a8c10(s32, s32);
void YS__SAVEPOINT__recover(Self* self);  // 0x00196028: definition moved into src/anon/unit_00195d00.cpp
}
