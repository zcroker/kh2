/*
 * The Party page of the camp menu and the selector base: the input state from the menu cursor,
 * whose button bits drive Tz::Selector::Control. Used by unit_0026c450.cpp.
 */
#ifndef UNIT_0026C450_STRUCTS_HPP
#define UNIT_0026C450_STRUCTS_HPP
// Struct views used by unit_0026c450.cpp (Tz camp menu: party, selector).
#include "../common/types.h"
#include <stddef.h>

// Input state returned by MenuCursor::GetInputState.
struct TzInputState {
    u8 pad_0[8];
    u64 buttons;    // 0x08 button bits (0xc tested by Selector::Control)
};
typedef char check_TzInputState_field_8[(offsetof(TzInputState, buttons) == 0x8) ? 1 : -1];

#endif
