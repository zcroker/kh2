#pragma once

#include "../../common/types.h"

namespace kn {

// kn::Camera object, 0x90 bytes (the static camera tables step by 0x90).
struct CameraLayout {
    u32 vptr;               // 0x00: kn_camera_vtable (Camera vtable)
    char _pad4[12];
    f32 viewMatrix[4][4];   // 0x10: written by calcViewMatrix
    f32 positionX;          // 0x50: eye position (quadword)
    f32 positionY;
    f32 positionZ;
    f32 positionW;
    f32 referenceX;         // 0x60: look-at point (quadword)
    f32 referenceY;
    f32 referenceZ;
    f32 referenceW;
    f32 upX;                // 0x70: up vector (quadword)
    f32 upY;
    f32 upZ;
    f32 upW;
    f32 roll;               // 0x80
    char _pad84[12];
};
#define KN_CAMERA_CHECK(f, off) typedef char check_CameraLayout_##f[((u32)&((CameraLayout*)0)->f == (off)) ? 1 : -1]
KN_CAMERA_CHECK(vptr, 0x00);
KN_CAMERA_CHECK(viewMatrix, 0x10);
KN_CAMERA_CHECK(positionX, 0x50);
KN_CAMERA_CHECK(referenceX, 0x60);
KN_CAMERA_CHECK(upX, 0x70);
KN_CAMERA_CHECK(roll, 0x80);
typedef char check_CameraLayout_size[(sizeof(CameraLayout) == 0x90) ? 1 : -1];
#undef KN_CAMERA_CHECK

class Camera {
public:
    ~Camera();
    f32 getRoll() const;
    void setRoll(f32);
    void setUpVector(f32, f32, f32);
    void setPosition(f32, f32, f32);
    void setReference(f32, f32, f32);
};

void setCameraMulti(bool);
void setCameraNumber(s32);

}  // namespace kn
