#pragma once

#include "../../common/types.h"

namespace kn {

// kn::Projection object, 0x100 bytes (the static projection tables step by 0x100).
struct ProjectionLayout {
    f32 matrix[4][4];            // 0x00: written by calcMatrix
    f32 screenZ;                 // 0x40 distance from the eye to the screen plane
    f32 fovX;                    // 0x44: getFOV(0)
    f32 fovY;                    // 0x48: getFOV(1)
    f32 aspectX;                 // 0x4c x aspect factor
    f32 aspectY;                 // 0x50 y aspect factor
    f32 field_54;
    f32 field_58;
    f32 field_5c;
    f32 field_60;
    f32 field_64;
    f32 field_68;
    f32 nearZ;                   // 0x6c near clip distance
    f32 farZ;                    // 0x70 far clip distance
    f32 field_74;
    f32 field_78;
    char _pad7c[4];
    f32 matrix_80[4][4];         // 0x80: makePerspective(p[29], p[30])
    f32 viewClipGsMatrix[4][4];  // 0xc0: getViewClipGsMatrix
};
#define KN_PROJ_CHECK(f, off) typedef char check_ProjectionLayout_##f[((u32)&((ProjectionLayout*)0)->f == (off)) ? 1 : -1]
KN_PROJ_CHECK(screenZ, 0x40);
KN_PROJ_CHECK(fovX, 0x44);
KN_PROJ_CHECK(aspectX, 0x4c);
KN_PROJ_CHECK(field_54, 0x54);
KN_PROJ_CHECK(nearZ, 0x6c);
KN_PROJ_CHECK(farZ, 0x70);
KN_PROJ_CHECK(field_78, 0x78);
KN_PROJ_CHECK(matrix_80, 0x80);
KN_PROJ_CHECK(viewClipGsMatrix, 0xc0);
typedef char check_ProjectionLayout_size[(sizeof(ProjectionLayout) == 0x100) ? 1 : -1];
#undef KN_PROJ_CHECK

    class Projection {
    public:
        enum WorH { WOR_H0 = 0 };
        ~Projection();
        u32 getViewClipGsMatrix();
        f32 getFOV(WorH) const;
        f32 getScreenZ() const;
    };

}  // namespace kn
