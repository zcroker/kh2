#include "./misc.hpp"

// 001024a8: TASK__kill (kills a task; was misnamed printf(void*)), moved to src/global/unit_001022c0.cpp

void pppPartDrawEnd();  // 0x001e6af8: definition moved into src/anon/unit_001e0cb8.cpp

void ErrorRaise(void* self);  // 0x0031a838: definition moved into src/anon/unit_003197d0.cpp

// libgcc's 64-bit helpers live in the game itself (__divdi3 0x3125c0, __udivdi3
// 0x312db8, __muldi3 0x311aa0). Defining them here, in an
// object, keeps ld from pulling the toolchain's own copies out of -lgcc when code
// writes a plain `u64 / u64`, `%` or `*`. __umoddi3 (0x313498) and __muldi3 (0x311aa0) are now
// defined by the linked units src/libgcc/_umoddi3.c and src/libgcc/_muldi3.c.
asm(".globl __divdi3\n\t__divdi3 = 0x003125c0\n\t"
    ".globl __udivdi3\n\t__udivdi3 = 0x00312db8");
