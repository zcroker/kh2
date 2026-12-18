#include "lightcyclecamera.hpp"
#include "objcamera.hpp"
#include "../../yasui/libys/target.hpp"

// The light-cycle camera's target (0x34a9f0). This file's static initialiser (0x1591e8)
// constructs it; _GLOBAL__I_D_0034a9f0 (0x159220) is its .ctors entry.
YS::TARGET D_0034a9f0;

struct V159070 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct C159070;
struct VTC159070 { u8 pad[64]; s32 (*f64)(C159070*); };
struct C159070 { VTC159070* vt; };
struct O159070 { u8 pad[68]; C159070* c; };

extern "C" {
s32 YS__OBJ__can_control(C159070*);
V159070 YS__TARGET__get_camera_collision_pos(YS::TARGET*);
void dk__TargetCamera__updateTargetCamera(O159070*, V159070*, f32);
u32 func_00167f18(u32);
void dk__TargetCamera__control(u32, O159070*);
void dk__TargetCamera__checkEyeCollision(O159070*);
void dk__ObjCamera__cancelSubjective(f32);

// Reaction camera update: aims at the reaction target, or switches to the light cycle
// camera when control returns.
void dk__ReactionCamera__update(O159070* o) {
    if (YS__OBJ__can_control(o->c) || !D_0034a9f0.is_exist()) {
        dk::LightCycleCamera::create();
    } else {
        V159070 target_pos = YS__TARGET__get_camera_collision_pos(&D_0034a9f0);
        dk__TargetCamera__updateTargetCamera(o, &target_pos, 1.0f);
        u32 k = func_00167f18(0);
        if (o->c->vt->f64(o->c)) dk__TargetCamera__control(k, o);
        dk__TargetCamera__checkEyeCollision(o);
    }
}

// Starts the reaction camera aimed at a target.
void dk__ReactionCamera__create(YS::TARGET* a) {
    dk__ObjCamera__cancelSubjective(30.0f);
    ((dk::ObjCameraLayout*)dk::ObjCamera::getInstance())->cam_mode = 3;
    D_0034a9f0 = *a;
}
}

namespace dk {

void LightCycleCamera::create() {
    ObjCamera* cam = ObjCamera::getInstance();
    if (ObjCamera::getMode() == 3) cam->returnMode();
}

}  // namespace dk
