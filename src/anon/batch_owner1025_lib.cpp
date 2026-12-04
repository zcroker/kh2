/* Third-party code notice: this file contains functions rebuilt to match the GNU Compiler
 * Collection's runtime libraries (libgcc / libsupc++, GCC 3.2) that the game links.
 * Copyright (C) Free Software Foundation, Inc. That code is licensed under the GNU General
 * Public License, version 2 or later, with the GCC runtime library exception. It is not
 * covered by this project's MIT License. */
#include "../common/types.h"
extern "C" {
/* libsupc++ eh_terminate.cc (gcc 3.2): __cxxabiv1::__unexpected, std::unexpected and
 * std::set_terminate. std__terminate is std::terminate. */
typedef void (*W2361Handler)(void);
extern W2361Handler D_003677a8;  // __terminate_handler
extern W2361Handler D_003677ac;  // __unexpected_handler
__attribute__((noreturn)) void std__terminate(void);
__attribute__((noreturn)) void __cxxabiv1____terminate(W2361Handler);  // __cxxabiv1::__terminate
__attribute__((noreturn)) void __cxxabiv1____unexpected(W2361Handler handler);
__attribute__((noreturn)) void std__unexpected(void);

/* std::terminate: calls __terminate with the current handler. */
void std__terminate(void);  // 0x00315440: definition moved into src/libsupc++/eh_terminate.cpp

void __cxxabiv1____unexpected(W2361Handler handler);  // 0x00315458: definition moved into src/libsupc++/eh_terminate.cpp

void std__unexpected(void);  // 0x00315470: definition moved into src/libsupc++/eh_terminate.cpp

W2361Handler std__set_terminate(W2361Handler func) throw();  // 0x00315488: definition moved into src/libsupc++/eh_terminate.cpp
}
