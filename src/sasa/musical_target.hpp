#pragma once

#include "../common/types.h"
#include "../harata/libdk/sprite_obj.h"
#include "../anon/unit_001391c8_structs.hpp"

// sa::MUSICAL_TARGET object (0x1c0 bytes): a dk::Sprite3D with a flag after it.
struct SaMusicalTarget {
    DkSprite3D s3d;     // 0x000
    u8 started;         // 0x1b4 0 until the first update has run dk::Sprite3D::update
    u8 pad_0x1b5[0xb];
};
typedef char check_SaMusicalTarget_started[(offsetof(SaMusicalTarget, started) == 0x1b4) ? 1 : -1];
typedef char check_SaMusicalTarget_size[(sizeof(SaMusicalTarget) == 0x1c0) ? 1 : -1];

namespace sa {

    class MUSICAL_TARGET {
    public:
        static void* getImage();
        static u32 init();
        static void free();
    };

}  // namespace sa

