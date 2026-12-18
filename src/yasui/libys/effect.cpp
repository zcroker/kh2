/*
 * System overview: the system effect file and effect spawning.
 * What it does in the game: loads effect.bar (the shared effects used everywhere: hits, sparks,
 * pickups), keeps its PAX (particle/effect set), starts effects by category, and keeps a ring of
 * the last four finished effects so they are released only when replaced.
 * Main class: YS::EFFECT (Init, Read, Ensure, Exec, GetSystemPax, AddDeadEffect).
 * Key functions: YS__EFFECT__CategoryStart, effect_start_pax_lookup.
 * Globals: the system PAX object and the four-entry dead-effect ring (built by the static
 * initialiser 0x1a3d70).
 * Connections: ryj::PAX (init, ensure, start, kill_all; the effect engine), bar_find_nth for the
 * .bar entries. Used by itemeffect.cpp and other YS objects.
 */
#include "effect.hpp"

// YS::EFFECT (0x1a3a50-0x1a3d70): the system effect file (effect.bar, its PAX), effect spawning,
// and a ring of the last four dead effects (released when replaced).
// The static initialiser (0x1a3d70, constructs the PAX and clears the ring) and its stubs stay
// separate functions: gcc keeps the ring's base in a register differently. So the objects here
// are plain data.

namespace ryj {
    struct PAX {
        u8 d[0x1c];
    };
}

struct V4 { f32 x, y, z, w; } __attribute__((aligned(16)));

// The last four dead effects.
struct DEAD_RING {
    void* e[4];
    s32 idx;
    void Clear() {
        void** q = e;
        for (s32 i = 3; i >= 0; i--) *q++ = 0;
        idx = 0;
    }
};

extern "C" {
const char* ys_effect_bar_file_name = "00effect.bar";
void func_00170518(const char*, s32, s32);
s32 func_001708f8(const char*, s32);
u8* bar_find_nth(s32, s32, s32);
struct EffBarEntry { u32 f_0; u32 f_4; u32 f_8; u32 f_c; };  // BAR entry (16 bytes)
void ryj__PAX__init(ryj::PAX*, u32);
void ryj__PAX__kill_all(ryj::PAX*);
void ryj__PAX__ensure(ryj::PAX*);
void func_00170950(s32);
s32 func_001de2e0(u32, u32);
u8* ryj__PAX__start(u32, s32, u32, u32, u32, u32);
V4* func_001dc5f8(u8*);
s32 func_001dc9d0(void*);
void func_001dc978(void*, f32);
}

static ryj::PAX s_pax;
static s32 s_cache;
static DEAD_RING s_dead;

namespace YS {

void EFFECT::Read(void) {
    func_00170518(ys_effect_bar_file_name, 1000, 0);
}

ryj::PAX* EFFECT::GetSystemPax(void) {
    return &s_pax;
}

// Loads the shared effect file, starts its PAX effects and clears the dead effect list.
void EFFECT::Init(void) {
    s_cache = func_001708f8(ys_effect_bar_file_name, -1);
    ryj__PAX__init(&s_pax, ((EffBarEntry*)bar_find_nth(s_cache, 18, 0))->f_8);
    s_dead.Clear();
}

// Effect shutdown: kills all shared PAX effects, ensures they have ended and frees the shared
// effect file.
void EFFECT::Ensure(void) {
    ryj__PAX__kill_all(&s_pax);
    ryj__PAX__ensure(&s_pax);
    func_00170950(s_cache);
}

}  // namespace YS

extern "C" {

// Starts effect `effect_no` from a category at position `pos`. Returns the effect or 0.
u8* YS__EFFECT__CategoryStart(u32 pax, u32 effect_no, V4* pos, u32 c, u32 d, u32 e)
{
    s32 id = func_001de2e0(pax, effect_no);
    u8* effect = 0;
    if (id >= 0) {
        u8* o = ryj__PAX__start(pax, id, c, d, e, 0);
        if (o) {
            V4* dst = func_001dc5f8(o);
            if (dst != pos) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(dst), "r"(pos) : "$8", "memory");
        }
        effect = o;
    }
    return effect;
}

// Starts a PAX effect by number, or returns null if the effect is missing.
u8* effect_start_pax_lookup(u32 pax, u32 effect_no, u32 e, u32 c, u32 d, u32 f) {
    s32 effect_id = func_001de2e0(pax, effect_no);
    if (effect_id < 0) return 0;
    return ryj__PAX__start(pax, effect_id, c, d, f, e);
}

}  // extern "C"

namespace YS {

// Effect manager update: forgets finished effects in the four deferred-kill slots.
void EFFECT::Exec(void) {
    void** p = s_dead.e;
    s32 i = 3;
    do {
        if (*p) {
            if (!func_001dc9d0(*p)) *p = 0;
        }
        i--;
        p++;
    } while (i >= 0);
}

// Keeps a dying effect in a small ring buffer, fading out the oldest.
void EFFECT::AddDeadEffect(ryj::EFFECT* e) {
    if (!e) return;
    DEAD_RING* ring = &s_dead;
    void* old = ring->e[ring->idx];
    if (old) func_001dc978(old, 4.0f);
    ring->e[ring->idx] = e;
    ring->idx = (ring->idx + 1) % 4;
}

}  // namespace YS
