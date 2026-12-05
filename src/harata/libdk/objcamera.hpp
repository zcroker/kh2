#pragma once

#include "../../common/types.h"

namespace dk {

struct ObjCameraLayout {
    char _pad0[59];
    u8 field_3b;           // 0x3b nonzero: returnMode sets field_40 to 2, else 0
    char _pad_3c[4];
    u32 field_40;          // 0x40
    char _pad_44[4];
    f32 radius;
    char _pad1[124];
    f32 defaultRadius;
    f32 defaultLockRadius;
};
typedef char check_ObjCameraLayout_field_3b[((u32)&((ObjCameraLayout*)0)->field_3b == 0x3b) ? 1 : -1];
typedef char check_ObjCameraLayout_field_40[((u32)&((ObjCameraLayout*)0)->field_40 == 0x40) ? 1 : -1];
typedef char check_ObjCameraLayout_radius[((u32)&((ObjCameraLayout*)0)->radius == 0x48) ? 1 : -1];

class ObjCamera {
public:
    static ObjCamera* getInstance();
    static s32 getMode();
    void returnMode();
    void initRadius();
    void initLockRadius();
};

}  // namespace dk
