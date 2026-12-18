/*
 * System overview: the keyhole jump effect (dk::KeyHoleJumpEffect), a field 2D demo sequence.
 * What it does in the game: when travelling through a keyhole, starts the fade out, a task and its
 *   image and animation sequence (a YI::IMAGE and a YI::SEQUENCE), plays the keyhole sequence until
 *   it ends and the fade is done, then kills itself; the "in" variant starts the task and fades in.
 * Notes: some functions of the file are linked in unit_0015d440a.cpp. Connections: dk::Fade and the
 *   map jump in src/common/area.cpp.
 */
#include "../common/types.h"

// 0x15d440-0x15d828 (unit: 0x15d540-0x15d828): the field 2D-demo sequence player. It owns a YI::IMAGE (0x34af40) and a
// YI::SEQUENCE (0x34b0e0), and runs them from a field task.

namespace YI {
class IMAGE {
public:
    IMAGE();   // 0x2361a0
    ~IMAGE();  // 0x2361d0
    u8 data[0x1a0];
};
class SEQUENCE {
public:
    SEQUENCE();   // 0x239700
    ~SEQUENCE();  // 0x239870
    u8 pad0[276];
    u32 loop;     // 276
    u8 pad1[48];
    u32 f148;     // 328
    u32 f14c;     // 332
};
}  // namespace YI

YI::IMAGE dk_keyhole_jump_effect_image;
YI::SEQUENCE dk_keyhole_jump_effect_seq;

extern "C" {
void to_236830(void*);  // to_236830
s32 func_00239d30(void*, u32);
s32 func_00239d10(void*);
u8* func_0014aba8(void);
void func_0014aa58(u8*, s32, s32);
void func_0013f020(void);
void YI__SEQUENCE__Control(void*);
void YI__SEQUENCE__Draw(void*);
void func_00102448(u32, s32);  // Tz::TaskYield
void func_0014e098(s32);
void dk__JumpEffect__outInit(void);
void* c8006_getFieldMode(void) asm("_Z12getFieldModev");
void* c8006_create_task(void*, int, int, void*) asm("_ZN12TASK_MANAGER11create_taskEiiPFvP4TASKE");
void TASK_MANAGER__create_thread(s32, s32, s32, void (*)(), s32);
void c8006_clear(void) asm("_ZN2dk20clearDrawFrameEnableEv");
s32 c8006_getAllFade(void) asm("_ZN2dk10getAllFadeEv");
s32 c8006_getImd(int) asm("_ZN2dk8Field2DD6getImdEi");
s32 c8006_getSqd(int) asm("_ZN2dk8Field2DD6getSqdEi");
void c8006_239bf8(void*, u32) asm("_Z23YI__SEQUENCE__SetNumberjjjj");
void dk__Fade__fadeIn(s32, s32, s32);
void YI__IMAGE__Init(void*, s32);
/* Declared as returning s32: this gives the original a2, a0, a1 argument move order. */
s32 YI__SEQUENCE__Init(void*, s32, void*);
s32 dk__JumpEffect__outIsExist(u32);  // get_global_byte_358700
void TASK__kill(u32);
void func_0013f048(void);

// 0x15d440 (one step of the player) and 0x15d4e8 (the task that waits for it to finish) open this
// file; they are linked in unit_0015d440a.cpp.
s32 dk__KeyHoleJumpEffect__jumpEffectOut_task();
void func_0015d4e8(u32 task);

struct FieldModeV { u32 f_0; s32 f_4; };
struct FieldV { u8 pad_0[0xfc]; s32 f_fc; };
// Keyhole jump effect: starts the fade out, its task and its image and animation sequence.
void dk__KeyHoleJumpEffect__out(void) {
    dk__JumpEffect__outInit();
    TASK_MANAGER__create_thread(((FieldModeV*)c8006_getFieldMode())->f_4, 0, 0x1d4c0, (void (*)())func_0015d4e8, 0x1000);
    YI__IMAGE__Init(&dk_keyhole_jump_effect_image, c8006_getImd(2));
    YI__SEQUENCE__Init(&dk_keyhole_jump_effect_seq, c8006_getSqd(2), &dk_keyhole_jump_effect_image);
    c8006_239bf8(&dk_keyhole_jump_effect_seq, 1);
}

// Keyhole jump effect task: plays the keyhole sequence until it ends and the fade is
// done, then kills itself.
void dk__KeyHoleJumpEffect__jumpEffectIn_task(u32 a0) {
    if (!dk__JumpEffect__outIsExist(a0)) { TASK__kill(a0); func_0013f048(); }
    to_236830(&dk_keyhole_jump_effect_image);
    if (!(u8)func_00239d30(&dk_keyhole_jump_effect_seq, dk_keyhole_jump_effect_seq.loop) && !func_00239d10(&dk_keyhole_jump_effect_seq)
        && !((FieldV*)func_0014aba8())->f_fc) { TASK__kill(a0); func_0013f048(); }
    YI__SEQUENCE__Control(&dk_keyhole_jump_effect_seq);
    dk_keyhole_jump_effect_seq.f148 = 0;
    dk_keyhole_jump_effect_seq.f14c = 0;
    YI__SEQUENCE__Draw(&dk_keyhole_jump_effect_seq);
}

// Keyhole jump effect in: starts its task and fades in.
void dk__KeyHoleJumpEffect__in(void) {
    c8006_clear();
    c8006_create_task(*(void**)((u8*)c8006_getFieldMode() + 4), 1, 0x1D4C0, (void*)dk__KeyHoleJumpEffect__jumpEffectIn_task);
    dk__Fade__fadeIn(c8006_getAllFade(), 1, 0);
    YI__IMAGE__Init(&dk_keyhole_jump_effect_image, c8006_getImd(2));
    YI__SEQUENCE__Init(&dk_keyhole_jump_effect_seq, c8006_getSqd(2), &dk_keyhole_jump_effect_image);
    c8006_239bf8(&dk_keyhole_jump_effect_seq, 0);
}

}
