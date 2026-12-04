#include "../common/types.h"
extern "C" {

/* 0010cbc8 */
void YS_TARGET_set_obj(void* t, void* o, s32) asm("_ZN2YS6TARGET7set_objEPNS_3OBJEi");
void* YS_ITEM_GetCommandElem(s32) asm("_ZN2YS4ITEM14GetCommandElemEi");
void YS__PARTY__exec_item(void*, void*, void*, s32);
void kn__Friend__setCommandItem(u8* p, s32 item, void* obj, s32 d);  // 0x0010cbc8: definition moved into src/anon/unit_0010b978.cpp

/* 00187e58 */
struct W1773Tgt { u8 pad[0x154]; s32 kind; u8 pad2[0x588 - 0x158]; u32 flags; };
struct W1773Link { u32 x0; W1773Tgt* t; };
struct W1773Obj { u8 pad[0x88]; W1773Link* l; u8 pad2[0x9c - 0x8c]; u32 off : 1; u32 rest : 31; };
s32 YS__BTLOBJ__is_damage_motion(W1773Tgt*) asm("_Z28YS__BTLOBJ__is_damage_motionjjjj");
s32 YS__BTLOBJ__is_reflect_motion(W1773Tgt*);
// 00187e58: moved to src/anon/unit_00185d10.cpp
s32 YS__ACT__is_damage_motion(W1773Obj* a);

}
