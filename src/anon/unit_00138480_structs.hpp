/*
 * Two objects read by the pause thread (dk::Pause): one with a pause lock word (pause is allowed
 * only while it is 0) and the pad state, where bit 2 of the word at 0x08 opens the camp menu. Used
 * by unit_00138480.cpp.
 */
#ifndef UNIT_00138480_STRUCTS_HPP
#define UNIT_00138480_STRUCTS_HPP
// Objects returned by two getters used by dk__Pause__pause_thread (unit_00138480.cpp).
#include "../common/types.h"

// Object returned by func_0014aba8 (only the word at 0xfc is used here).
struct U138480Obj14aba8 {
    u8 pad_0x0[0xfc];
    u32 pause_lock;     // 0xfc pause is allowed only while this is 0
};
typedef char check_U138480Obj14aba8_field_fc[(((u32)&((U138480Obj14aba8*)0)->pause_lock) == 0xfc) ? 1 : -1];

// Object returned by func_00167f18(0) (only the 64-bit word at 0x08 is used here).
struct U138480Obj167f18 {
    u8 pad_0x0[0x8];
    u64 buttons;      // 0x08 bit 2 opens the camp menu
};
typedef char check_U138480Obj167f18_field_8[(((u32)&((U138480Obj167f18*)0)->buttons) == 0x8) ? 1 : -1];

#endif
