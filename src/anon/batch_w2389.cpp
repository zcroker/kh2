/* Third-party code notice: this file contains functions rebuilt to match the GNU Compiler
 * Collection's runtime libraries (libgcc / libsupc++, GCC 3.2) that the game links.
 * Copyright (C) Free Software Foundation, Inc. That code is licensed under the GNU General
 * Public License, version 2 or later, with the GCC runtime library exception. It is not
 * covered by this project's MIT License. */
#include "../common/types.h"
// 00272758: fills the list rows (436-byte entries at +24740) from the item list, skipping the scrolled-off part.
extern "C" {
struct Ent272 { u8 pad[408]; void* data; u8 pad2[24]; };
struct Base272 { u8 pad[24740]; Ent272 e[16]; };
struct Item272 { u16 id; u8 pad[4]; };
extern s32 D_0035f014;
extern s32 D_0035f01c;
Base272* func_00257770(void);
s32 func_0028b038(s32);
s32 func_00281f18(s32);
s32 func_00257140(s32);
void func_00138c10(Ent272*, s32);
void* func_00282d58(s32);
u8* func_00281f30(s32);
Item272* func_00281f20(s32);
s32 Tz__CmTop__GetItemFontColor(s32, s32, s32);
void func_00272758(void);  // 0x00272758: definition moved into src/anon/unit_00271e08.cpp
}

// 00316af8 is libsupc++'s __cxa_get_globals (eh_globals.cc, gcc 3.2-ee-040921, EE gthreads),
// byte-identical to the toolchain's libsupc++.a eh_globals.o.
struct W2389EhGlobals { void* caughtExceptions; u32 uncaughtExceptions; };
extern "C" {
extern s32 D_00367920;                 // use_thread_key
extern W2389EhGlobals D_01e4c798;      // globals_static
extern s32 D_01e4c7a0;                 // globals_key
void get_globals_init_once(void);              // get_globals_init_once
void** __gthread_get_ee_key_value(void);            // __gthread_get_ee_key_value
s32* __gthread_get_ee_key_use(void);              // __gthread_get_ee_key_use
s32 ee_intr_disabled(void);               // QueryIntrContext
s32 func_00305510(void);               // GetThreadId
void* malloc(u32);              // malloc
void std__terminate(void) __attribute__((noreturn)); // std::terminate

static inline s32 w2389_tid(void)
{
    if (ee_intr_disabled() == 1) return 0;
    return func_00305510();
}

static inline void* w2389_getspecific(s32 key)
{
    void** value = __gthread_get_ee_key_value();
    s32* use = __gthread_get_ee_key_use();
    if (key >= 9 || !use[key]) return 0;
    return value[w2389_tid() * 8 + key];
}

static inline s32 w2389_setspecific(s32 key, const void* ptr)
{
    void** value = __gthread_get_ee_key_value();
    s32* use = __gthread_get_ee_key_use();
    if (key >= 9 || !use[key]) return -1;
    value[w2389_tid() * 8 + key] = (void*)ptr;
    return 0;
}

W2389EhGlobals* __cxa_get_globals(void);  // 0x00316af8: definition moved into src/libsupc++/eh_globals.cpp
}
