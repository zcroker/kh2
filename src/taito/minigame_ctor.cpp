// Ti::MiniGame constructor pair: 0x2ce958 (C2, called by every minigame's constructor) and
// 0x2ce9c0 (C1, same bytes). First functions of the minigame base file (minigame_base.cpp);
// kept in their own unit because they need -fno-strict-aliasing and the rest of that file does not.
#include "../common/types.h"

struct E16;
struct MG;
struct MGVt { void* f0; void (*dtor)(MG*); };
struct MG {
    MGVt* vt; u8 drawn; u8 pad5[75];
    const s32 kind; const s32 arg;   // const members: their stores stay behind the register saves
    u8 active; u8 pad89[3]; u32 f5c; u32 f60;
    MG(s32 kind, s32 arg, s32 heap);
};

extern "C" {
void Ti__MGObj__alloc_work(s32);
void Ti__IntervalVoice__clear_all(void);
}
void Ti__MiniGame__create_task(s32 n, E16* e);

extern u8 ti_mini_game_vtable[];
extern u8 ti_minigame_task_table[];
extern MG* ti_mini_game_current;

// Minigame constructor: sets the minigame vtable, makes it the current minigame, creates
// its tasks and allocates its work memory.
MG::MG(s32 kind_, s32 arg_, s32 heap) : kind(kind_), arg(arg_) {
    vt = (MGVt*)ti_mini_game_vtable;
    drawn = 0;
    f5c = 0;
    f60 = 0;
    ti_mini_game_current = this;
    active = 0;
    Ti__MiniGame__create_task(2, (E16*)ti_minigame_task_table);
    Ti__MGObj__alloc_work(heap);
    Ti__IntervalVoice__clear_all();
}
