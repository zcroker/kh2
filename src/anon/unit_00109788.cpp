/*
 * System overview: one function of the VU1 model drawing code (kn::VU1Draw).
 * What it does in the game: kn::VU1Draw::entryImage adds a texture image to the VU1 draw packet
 *   when it is not yet in video memory, and returns whether it did.
 * Connections: the whole-asm draw functions on either side (0x109708 and 0x1097e8).
 */
#include "../common/types.h"

// One function between the whole-asm functions 0x109708 and 0x1097e8.
// Each function keeps the declarations of the source it was matched in (namespace nADDR); every symbol
// is bound by asm label.
#include "../tozawa/cmenu_top.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/menu_sound.hpp"
#include "../kn/fvector.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"

// 00109788 (from src/anon/batch_w2367.cpp)
namespace n00109788 {
s32 kn__VU1Draw__checkVRAM(s32, s32) asm("kn__VU1Draw__checkVRAM");
void forward_sub24_to_133980(s32, s32, s32, s32, s32) asm("forward_sub24_to_133980");
// Adds an image to the VU1 draw packet if it is not yet in VRAM; returns whether it did.
s32 kn__VU1Draw__entryImage(s32 a, s32 b) asm("kn__VU1Draw__entryImage");
s32 kn__VU1Draw__entryImage(s32 a, s32 b) {
    if (kn__VU1Draw__checkVRAM(b, b) == 0) {
        forward_sub24_to_133980(a, b, 0, 0, 0);
        return 1;
    }
    return 0;
}
}  // namespace n00109788

