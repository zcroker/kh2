#pragma once

#include "../../common/types.h"
#include "sprite_obj.h"  // DkSprite, DkSpriteMessage, DkSprite3D field layouts

namespace dk {

class Sprite {
public:
    u32 getSeqActiveXY(s32&, s32&);
    void getSeqActiveXYAddOffset(s32&, s32&);
    void setPos(s32, s32);
    void getPos(s32&, s32&);
    void setOffsetPos(s32, s32);
    void getOffsetPos(s32&, s32&);
};

}  // namespace dk
