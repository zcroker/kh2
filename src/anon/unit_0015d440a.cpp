/*
 * System overview: the keyhole transition effect (dk::KeyHoleJumpEffect).
 * What it does in the game: plays the keyhole-shaped screen transition used when jumping between
 *   worlds/areas; the fade-out task runs the effect sequence and restores the screen when it ends,
 *   and a field task waits each frame until the fade-out has finished.
 * Main functions: dk__KeyHoleJumpEffect__jumpEffectOut_task, func_0015d4e8 (wait task).
 * Connections: the map jump code (common/area.cpp) and the task system (TaskYield).
 */
// Linked unit 0x0015d440-0x0015d540.
#include "../common/types.h"

// 0015d440 (was src/anon/batch_w233.cpp)
namespace n0015d440 {
extern u8 dk_keyhole_jump_effect_image[] asm("dk_keyhole_jump_effect_image");
struct G { u8 p0[276]; u32 f114; u8 p1[48]; u32 f148; u32 f14c; };
extern G dk_keyhole_jump_effect_seq asm("dk_keyhole_jump_effect_seq");
void to_236830(void*) asm("to_236830");
// to_236830
u32 func_00239d30(void*, u32) asm("func_00239d30");
s32 func_00239d10(void*) asm("func_00239d10");
u32 func_0014aba8() asm("func_0014aba8");
void func_0014aa58(u32, s32, s32) asm("func_0014aa58");
void func_0013f020() asm("func_0013f020");
void YI__SEQUENCE__Control(void*) asm("YI__SEQUENCE__Control");
void YI__SEQUENCE__Draw(void*) asm("YI__SEQUENCE__Draw");
// Keyhole jump effect fade-out task: plays the effect sequence and, when it ends,
// restores the screen and returns 1; returns 0 while running.
/*TARGET 0015d440*/
s32 dk__KeyHoleJumpEffect__jumpEffectOut_task() asm("dk__KeyHoleJumpEffect__jumpEffectOut_task");
s32 dk__KeyHoleJumpEffect__jumpEffectOut_task() {
    to_236830(dk_keyhole_jump_effect_image);  // to_236830
    if (!(u8)func_00239d30(&dk_keyhole_jump_effect_seq, dk_keyhole_jump_effect_seq.f114)) {
        if (!func_00239d10(&dk_keyhole_jump_effect_seq)) {
            func_0014aa58(func_0014aba8(), 1, 0);
            func_0013f020();
            return 1;
        }
    }
    YI__SEQUENCE__Control(&dk_keyhole_jump_effect_seq);
    dk_keyhole_jump_effect_seq.f148 = 0;
    dk_keyhole_jump_effect_seq.f14c = 0;
    YI__SEQUENCE__Draw(&dk_keyhole_jump_effect_seq);
    return 0;
}
}  // namespace n0015d440


// 0015d4e8 (gap: the field task that waits until the demo sequence ends). The first step is written out
// before the loop; cross-jumping merges the two TaskYield calls, which puts the argument moves before the loop label.
namespace n0015d4e8 {
s32 dk__KeyHoleJumpEffect__jumpEffectOut_task() asm("dk__KeyHoleJumpEffect__jumpEffectOut_task");
void func_00102448(u32, s32) asm("func_00102448");  // Tz::TaskYield
void func_0014e098(s32) asm("func_0014e098");
// Keyhole jump task: waits each frame until the keyhole fade-out has ended.
/*TARGET 0015d4e8*/
void func_0015d4e8(u32 task) asm("func_0015d4e8");
void func_0015d4e8(u32 task) {
    if (dk__KeyHoleJumpEffect__jumpEffectOut_task()) return;
    func_00102448(task, 0);
    func_0014e098(216);
    while (!dk__KeyHoleJumpEffect__jumpEffectOut_task()) {
        func_00102448(task, 0);
        func_0014e098(216);
    }
}
}  // namespace n0015d4e8
