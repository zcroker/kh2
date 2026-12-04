#include "../common/types.h"
struct S2 { u16 a; u16 id; };
struct B { u8 pad[6]; u16 h; u8 pad2[4]; s32 v; };
struct A { u8 pad[0xb44]; B* b; };
extern "C" {
void YS__PLAYER__exec_reaction_command(A*, S2*);
void YS__PLAYER__move_stop(A*);
void YS__PLAYER__savemenu(A*, s32);
void func_001991a8(u32, s32);
void YS__SYSRC__check(s32, A*, void*);
void YS__SYSRC__talk(s32, A*, void*);
void YS__TREASURE_BOX__open(s32, A*);
// 00178ae8: moved to src/yasui/libys/player.cpp
}
