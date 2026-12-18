#include "../../common/types.h"

// dk::CameraConfig (0x158450-0x1585e8): pad tests for the camera controls. The button masks
// for zoom in/out and turn left/right depend on the config's camera settings.

u64 dk_camera_config_button_masks[4] = { 0x40000, 0x80000, 0x100000, 0x200000 };  // zoom in, zoom out, left, right

extern "C" {
u8 Tz__Config__isCameraVRev(void);
u32 Tz__Config__isCameraHRev(void);
u32 isCameraAuto(void) asm("_ZN2Tz6Config12isCameraAutoEv");

s32 cameraconfig_is_pitch_inc(u64* p) {
    s32 i = Tz__Config__isCameraVRev();
    return (*p & dk_camera_config_button_masks[i]) != 0;
}

s32 cameraconfig_is_pitch_dec(u64* p) {
    u8 b = Tz__Config__isCameraVRev();
    return (*p & dk_camera_config_button_masks[(u8)(b ^ 1)]) != 0;
}

s32 cameraconfig_is_yaw_dec(u64* p) {
    u32 i = Tz__Config__isCameraHRev();
    return (*p & dk_camera_config_button_masks[i + 2]) != 0;
}

s32 cameraconfig_is_yaw_inc(u64* p) {
    u8 i = Tz__Config__isCameraHRev() ^ 1;
    return (*p & dk_camera_config_button_masks[i + 2]) != 0;
}

}  // extern "C"

// Returns whether the camera is in manual mode from the pad and the auto camera setting.
u32 isManual(u64* pad) asm("_ZN2dk12CameraConfig8isManualEPN2YS3PADE");
u32 isManual(u64* pad) {
    u32 manual = 1;
    if (!(*pad & 0x100000000ULL)) manual = 0;
    if (!isCameraAuto()) manual = !manual;
    return manual;
}
