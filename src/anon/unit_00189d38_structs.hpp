/*
 * Animation attributes and collision shapes: the frame window of an attribute entry (YS::ANMATR,
 * start and end frame, 0xffff = open ended) and the body cylinder (radius and height) used for
 * overlap tests. Used by unit_00189d38.cpp.
 */
#pragma once
// Data layouts used by src/anon/unit_00189d38.cpp.
#include <stddef.h>
#include "../common/types.h"
#include "../yasui/libys/party_obj.h"

// Frame window of an animation-attribute entry (inRange in YS::ANMATR).
struct AnmatrRange {
    u16 start;    // 0x0 first frame
    u16 end;      // 0x2 end frame, 0xffff = open ended
};
YS_CHECK_OFFSET(AnmatrRange, end, 0x2);

// Body cylinder tested by body_cylinder_overlap.
struct BodyCylinder {
    u8 pad_0x0[4];
    f32 radius;   // 0x4 horizontal reach (summed with the other cylinder's)
    f32 height;   // 0x8 vertical reach (summed with the other cylinder's)
    u8 pad_0xc[4];
    f32 pos[4];   // 0x10 centre
};
YS_CHECK_OFFSET(BodyCylinder, radius, 0x4);
YS_CHECK_OFFSET(BodyCylinder, height, 0x8);
YS_CHECK_OFFSET(BodyCylinder, pos, 0x10);
