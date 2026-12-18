/*
 * System overview: the static set-up of the object camera tuning values (dk::ObjCamera).
 * What it does in the game: at startup fills the object camera's tuning values: angles in radians
 *   (such as 60 degrees) and limits; `kind`/`id` are gcc's init and destroy codes.
 * Globals: dk_obj_camera_instance, D_004573f8. Connections: the object camera code in
 *   src/anon/unit_0013fca8.cpp.
 */
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../harata/libdk/lockon.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../tozawa/dbg_smenu.hpp"
#include "../harata/libdk/objcamera.hpp"

#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")

// ---- 00141100 from src/anon/batch_w1625_g.cpp
namespace n00141100 {
extern f32 D_004573d0 asm("D_004573d0");
extern f32 D_004573d4 asm("D_004573d4");
extern f32 D_004573d8 asm("D_004573d8");
extern f32 D_004573dc asm("D_004573dc");
extern f32 D_004573e0 asm("D_004573e0");
extern f32 D_004573e4 asm("D_004573e4");
extern f32 D_004573e8 asm("D_004573e8");
extern f32 D_004573ec asm("D_004573ec");
extern f32 dk_objcamera_subj_pitch_min asm("dk_objcamera_subj_pitch_min");
extern f32 dk_objcamera_subj_pitch_max asm("dk_objcamera_subj_pitch_max");
extern f32 D_004573f8[4][6] asm("D_004573f8");
extern u8 dk_obj_camera_instance[] asm("dk_obj_camera_instance");
void dk__ObjCamera__clearState(u8*) asm("dk__ObjCamera__clearState");
#define W1625_INIT(var, val) if (id == 0xffff && kind == 1) var = val
// Static set-up of the object camera tuning values (angles in radians such as 60 degrees
// and limits); `kind`/`id` are the gcc init and destroy codes.
void func_00141100_ii(s32 kind, s32 id) asm("_Z38unit_00141100__static_init_and_destroyii");
void func_00141100_ii(s32 kind, s32 id)
{
    struct NoTail { ~NoTail() {} } nt;
    W1625_INIT(D_004573d0, 1.0471974611282349f);
    W1625_INIT(D_004573d4, 1.0471974611282349f);
    W1625_INIT(D_004573d8, 1.0471974611282349f);
    W1625_INIT(D_004573dc, 0.1745329201221466f);
    W1625_INIT(D_004573e0, 0.004363323096185923f);
    W1625_INIT(D_004573e4, 0.00017453290638513863f);
    W1625_INIT(D_004573e8, 0.05235987529158592f);
    W1625_INIT(D_004573ec, 0.05235987529158592f);
    W1625_INIT(dk_objcamera_subj_pitch_min, -1.221730351448059f);
    W1625_INIT(dk_objcamera_subj_pitch_max, 1.221730351448059f);
    if (id == 0xffff && kind == 1) {
        D_004573f8[0][0] = 1.5f;
        D_004573f8[0][1] = 420.0f;
        D_004573f8[0][2] = 380.0f;
        D_004573f8[0][3] = 250.0f;
        D_004573f8[0][4] = 500.0f;
        D_004573f8[0][5] = 0.008f;
        D_004573f8[1][0] = D_004573d4;
        D_004573f8[1][1] = 600.0f;
        D_004573f8[1][2] = 520.0f;
        D_004573f8[1][3] = 400.0f;
        D_004573f8[1][4] = 700.0f;
        D_004573f8[1][5] = 0.005f;
        D_004573f8[2][0] = D_004573d0;
        D_004573f8[2][1] = 600.0f;
        D_004573f8[2][2] = 520.0f;
        D_004573f8[2][3] = 400.0f;
        D_004573f8[2][4] = 633.0f;
        D_004573f8[2][5] = 0.005f;
        D_004573f8[3][0] = D_004573d8;
        D_004573f8[3][1] = 600.0f;
        D_004573f8[3][2] = 520.0f;
        D_004573f8[3][3] = 400.0f;
        D_004573f8[3][4] = 700.0f;
        D_004573f8[3][5] = 0.005f;
    }
    if (id == 0xffff && kind == 1) dk__ObjCamera__clearState(dk_obj_camera_instance);
}
}  // namespace n00141100
#undef W1625_INIT

// ---- 00141418 from src/anon/tiny.cpp
namespace n00141418 {
void unit_00141100__static_init_and_destroy(s32, s32) asm("_Z38unit_00141100__static_init_and_destroyii");
void unit_00141100__static_init(BD_VALUE* bd) asm("_Z26unit_00141100__static_initP8BD_VALUE");
void unit_00141100__static_init(BD_VALUE* bd) { unit_00141100__static_init_and_destroy(1, 0xffff); }
}  // namespace n00141418

// ---- 00141438 gap (_GLOBAL__D_ stub)
namespace n00141438 {
void unit_00141100__static_init_and_destroy(s32, s32) asm("_Z38unit_00141100__static_init_and_destroyii");
void func_00141438(void) asm("func_00141438");
void func_00141438(void) { unit_00141100__static_init_and_destroy(0, 0xffff); }
}  // namespace n00141438

