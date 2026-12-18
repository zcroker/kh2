#include "../../common/types.h"
#include "../../anon/unit_0013fca8_structs.hpp"

// dk::CannonCamera (0x1585e8-0x158708): the camera used while riding a cannon. It follows the
// target with the normal object-camera radius code and has no data of its own.

namespace YS { class OBJ; }

struct CcTarget;
struct CcTargetVt { void* f[16]; s32 (*IsValid)(CcTarget*); };
struct CcTarget { CcTargetVt* vt; };

extern "C" {
extern f32 dk_vsync_func_frame_time;  // frame time
u8* func_00167f18(u32) asm("_ZN2Tz10MenuCursor13GetInputStateEz");
void func_0013fd78(f32, u8*, u8*) asm("_ZN2dk9ObjCamera10initRadiusEv");
void dk__ObjCamera__objectiveUpDown(f32, u8*, u8*);
f32 dk__ObjCamera__getTargetYaw(u8*);
void dk__ObjCamera__setTargetFromObj(u8*);
void dk__ObjCamera__calcEyeTarget(u8*, u8*, u32);
void func_0013fca8(u8*) asm("_ZN2dk9ObjCamera9collisionEv");
u8* func_00140df0(void) asm("_ZN2dk9ObjCamera11getInstanceEv");
void func_00140dd0(u8*) asm("_ZN2dk9ObjCamera10returnModeEv");
void dk__ObjCamera__loadPreset(u8*, u32) asm("_Z25dk__ObjCamera__loadPresetjjjj");

// Turns the camera with the pad (or resets the radius while the hold flag is set).
void dk__CannonCamera__control(u8* p) {
    u8* pad = func_00167f18(0);
    f32 t = dk_vsync_func_frame_time;
    f32 yaw;
    if (((ObjCamInput*)pad)->trig & 0x20000) {
        yaw = t;
        func_0013fd78(yaw, p, pad);
    } else {
        dk__ObjCamera__objectiveUpDown(t, p, pad);
    }
    yaw = dk__ObjCamera__getTargetYaw(p);
    f32 target_yaw = yaw;
    ((ObjCamData*)p)->target_yaw = target_yaw;
    ((ObjCamData*)p)->yaw = target_yaw;
}

// Cannon camera update: steers if the target is valid, then follows the target and works out the camera.
void dk__CannonCamera__update(u8* p) {
    CcTarget* t = (CcTarget*)((ObjCamData*)p)->target;
    if (t->vt->IsValid(t)) dk__CannonCamera__control(p);
    dk__ObjCamera__setTargetFromObj(p);
    dk__ObjCamera__calcEyeTarget(p, p + 128, 0);
    func_0013fca8(p);
}

}  // extern "C"

namespace dk {

class CannonCamera {
public:
    static void create(YS::OBJ* obj);
    static void destroy();
};

// Cannon camera start: sets the object camera to mode 8 with preset 3.
void CannonCamera::create(YS::OBJ*) {
    u8* cam = func_00140df0();
    ((ObjCamData*)cam)->mode = 8;
    dk__ObjCamera__loadPreset(cam, 3);
}

void CannonCamera::destroy() {
    func_00140dd0(func_00140df0());
}

}  // namespace dk
