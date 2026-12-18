/*
 * System overview: the 16 event (signal hook) slots, part 1.
 * What it does in the game: each slot ties a key pair (a, b) to a sound, a flag, resources and
 *   entries to run, and a YS::JUMPER; game code fires a signal and the matching hook runs.
 * Main functions: signal_hook_pool_init (reset), YS__SIGNAL_HOOK__Search (exact match first, then a
 *   wildcard key), signal_hook_get_or_add, signal_hook_call, signal_hook_exists,
 *   signal_hook_get_f14.
 * Globals: the slot array (16 x 88 bytes at 0x1c61b48).
 * Connections: part 2 is unit_00198e40.cpp; the slot constructor stays outside the units.
 */
// Event slots, part 1 (0x198b88-0x198d50): reset, lookup and allocation of the 16 event slots.
// The slot constructor (0x198d50 C2, 0x198dc0 C1) stays outside the units: its C1 copy calls an
// out-of-line linkonce member constructor (0x31cc28). Part 2 is unit_00198e40.cpp.
#include "../common/types.h"
inline void* operator new(unsigned int, void* p) { return p; }

// Event slots (16 x 88 bytes at 0x1c61b48): a sound, a flag, resources and entries to run, and a
// YS::JUMPER at +52.
struct Ent198 {
    u16 type : 2;
    u16 id : 13;
};
struct JUMPER88 { u8 w[36]; };
struct EVENT88 {
    s32 a;          // 0x00
    s32 b;          // 0x04
    u32 se;         // 0x08
    s32 bgm;        // 0x0c
    u32 f10;        // 0x10
    s32 f14;        // 0x14
    s32 nres;       // 0x18
    u32* res;       // 0x1c
    Ent198 ents[7]; // 0x20
    s16 nents;      // 0x2e
    u8 f30;         // 0x30
    u8 pad31[3];
    JUMPER88 jmp;   // 0x34
    EVENT88();
} __attribute__((aligned(8)));

extern "C" {
extern EVENT88 signal_hook_pool[16];
void YS__SIGNAL_HOOK__exec(EVENT88*);
s32 YS__SIGNAL_HOOK__SignalCall(EVENT88*);

void signal_hook_pool_init(void) {
    EVENT88* p;
    for (p = signal_hook_pool; (s32)p < (s32)(signal_hook_pool + 16); p++) new (p) EVENT88;
}
}

// Finds the signal hook for (a, b); an exact match wins, otherwise one whose key b is a
// wildcard.
EVENT88* YS__SIGNAL_HOOK__Search(s32 a, s32 b) asm("_Z23YS__SIGNAL_HOOK__Searchjjjj");
EVENT88* YS__SIGNAL_HOOK__Search(s32 a, s32 b) {
    EVENT88* best = 0;
    EVENT88* e;
    for (e = signal_hook_pool; (s32)e < (s32)(signal_hook_pool + 16); e++) {
        if (e->a == a) {
            s32 k = e->b;
            if (k == b) return e;
            if (b < 0 || k < 0) best = e;
        }
    }
    return best;
}

extern "C" {
// Returns the signal hook for the key pair (a, b), or sets up a free one for it.
EVENT88* signal_hook_get_or_add(s32 a, s32 b) {
    EVENT88* fr = 0;
    for (s32 i = 0; i < 16; i++) {
        EVENT88* e = &signal_hook_pool[i];
        if (e->a == a && e->b == b) return e;
        if (signal_hook_pool[i].a < 0) fr = &signal_hook_pool[i];
    }
    new (fr) EVENT88;
    fr->a = a;
    fr->b = b;
    return fr;
}

// Runs the signal hook for (a, b) if it exists and returns its signal call result, else
// 0.
s32 signal_hook_call(s32 a, s32 b) {
    EVENT88* e = YS__SIGNAL_HOOK__Search(a, b);
    s32 r;
    if (e != 0) {
        YS__SIGNAL_HOOK__exec(e);
        r = YS__SIGNAL_HOOK__SignalCall(e);
    } else {
        r = 0;
    }
    return r;
}

bool signal_hook_exists(s32 a, s32 b) {
    return YS__SIGNAL_HOOK__Search(a, b) != 0;
}

// Returns the f14 value of the signal hook with the given id, or -1.
s32 signal_hook_get_f14(s32 a) {
    EVENT88* e = YS__SIGNAL_HOOK__Search(a, -1);
    s32 r = -1;
    if (e) r = e->f14;
    return r;
}
}
