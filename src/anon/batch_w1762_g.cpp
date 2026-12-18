/*
 * System overview: collection file of short functions from different systems, grouped by build
 *   options rather than by system (c++ linkage: the build binds these to their absolute addresses).
 * Not in the current build list (no object file is made from it); 1 unit file note that code came
 *   from here, so it is probably kept as a record of the earlier split.
 */
#include "../common/types.h"

// C++ linkage: the build binds these to their absolute addresses.
void dk__Clock__iupdatePlayTime(void);
void func_003058d0(s32);

extern "C" {
void timer_tick(void);
void worker_isignal_main(void);
extern volatile s32 D_00349e04;
extern volatile s32 D_00349e08;

s32 dk__Vsync__vSyncCallback(void);  // 0x0014cf18: definition moved into src/anon/unit_0014c7f0.cpp
}
