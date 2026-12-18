/*
 * System overview: the C runtime helpers at the start of the program text (from crtbegin).
 * What it does in the game: nothing game-specific; at exit __do_global_dtors_aux runs the global
 *   destructors once and removes the exception frame info, and frame_dummy registers the exception
 *   frame info at start-up. A few empty stubs keep the original layout.
 * Main functions: __do_global_dtors_aux, call___do_global_dtors_aux, frame_dummy.
 * Connections: __register_frame_info / __deregister_frame_info in src/libgcc/unwind-dw2-fde.c.
 */
// Linked unit 0x001002b0-0x001003c8.
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 001002b0 (was src/anon/batch_w57.cpp)
namespace n001002b0 {
// 0x1008d0 is __deregister_frame_info (src/libgcc/unwind-dw2-fde.c); crtbegin references it weakly.
void __deregister_frame_info(BD_VALUE*) asm("__deregister_frame_info") __attribute__((weak));
// Run the static constructors once (crt-style).
extern u8 crt_dtors_completed asm("crt_dtors_completed");
extern void (**crt_dtors_ptr)() asm("crt_dtors_ptr");
extern BD_VALUE crt_eh_frame_begin asm("crt_eh_frame_begin");
// C runtime: runs the global destructors once at exit and removes the exception frame
// info.
/*TARGET 001002b0*/
void __do_global_dtors_aux(void) asm("__do_global_dtors_aux");
void __do_global_dtors_aux(void) {
    if (!crt_dtors_completed) {
        void (**p)();
        void (*f)();
        while ((f = *(p = crt_dtors_ptr)) != 0) {
            crt_dtors_ptr = p + 1;
            f();
        }
        u32 r = 1;
        if (__deregister_frame_info) {
            __deregister_frame_info(&crt_eh_frame_begin);
        }
        crt_dtors_completed = r;
    }
}
}  // namespace n001002b0

// 00100338 (was src/anon/batch_w2.cpp)
namespace n00100338 {
/*TARGET 00100338*/
// Empty function that still saves ra (clobber forces the frame).
void call___do_global_dtors_aux(void) asm("call___do_global_dtors_aux");
// Empty function that still saves ra (clobber forces the frame).
void call___do_global_dtors_aux(void) {
    asm volatile("" : : : "$31");
}
}  // namespace n00100338

// 00100350 (was src/anon/auto80_199_queue.cpp)
namespace n00100350 {
/*TARGET 00100350*/
// 0x001003c8: definition moved into src/libgcc/unwind-dw2-fde.c

void frame_dummy(void) asm("_Z11frame_dummyv");
// 0x001003c8: definition moved into src/libgcc/unwind-dw2-fde.c

void frame_dummy(void) {
    if (__register_frame_info != 0) {
        __register_frame_info(&crt_eh_frame_begin, (u32)&crt_frame_object);
    }

    if (*(u32*)&crt_jcr_list != 0) {
        if (func_00000000 != 0) {
            func_00000000(&crt_jcr_list);
        }
    }
}
}  // namespace n00100350

// 001003b0 (was src/anon/batch_w3.cpp)
namespace n001003b0 {
/*TARGET 001003b0*/
// Empty function that still saves ra (the clobber forces the frame).
void call_frame_dummy() asm("call_frame_dummy");
// Empty function that still saves ra (the clobber forces the frame).
void call_frame_dummy() { asm volatile("" ::: "$31"); }
}  // namespace n001003b0

