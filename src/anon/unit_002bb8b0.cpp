/*
 * System overview: positioned 3D sound effects and voices (SE3D and SOUND node lists).
 * What it does in the game: every 3D sound is a node with a kind (normal sound effect, polygon
 *   source, event sound, IOP voice or voice bank voice); each frame its volume is worked out from the
 *   listener's distance (or the nearest point of a polygon) and its state machine starts, updates or
 *   stops it; nodes can be created and destroyed per voice bank.
 * Main functions: SE3D__checkVolume/calcSe, se3d_polygon_se_calc, se3d_iop_voice_calc,
 *   se3d_vsb_voice_calc, se3d_node_calc; SOUND__destroyEventSe, createIopVoice,
 *   destroyIopVoiceBank/destroyVsbVoiceBank, getLinkNum; se_cpp_static_init.
 * Globals: sound_node_list, se3d_disabled.
 * Connections: the IOP sound driver calls for the actual playback.
 * Struct layouts: src/anon/unit_002bb8b0_structs.hpp.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
#include "unit_002bb8b0_structs.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"

// 002bb8b0 (from src/anon/batch_w228.cpp)
namespace n002bb8b0 {
void return_zero_4args(u32, u32, u32, u32) asm("return_zero_4args");
// Returns a 3D sound's volume: fixed for type 3, lowered to 80% with flag 4, 0 when
// muted (flag 8).
s32 SE3D__checkVolume(u8* p) asm("SE3D__checkVolume");
s32 SE3D__checkVolume(u8* p) {
    Se3dNode* n = (Se3dNode*)p;
    if (n->type == 3) return n->volume;
    return_zero_4args(n->bank, n->sound_no, n->handle, 0);
    u32 fl = n->flags;
    s32 v;
    if (fl & 4) v = (s32)((f32)n->volume * 0.8f);
    else v = n->volume;
    if (fl & 8) {
        return_zero_4args(n->bank, n->sound_no, n->handle, 1);
        return 0;
    }
    return v;
}
} // n002bb8b0

// 002bb950 (from src/anon/auto80_199_queue.cpp)
namespace n002bb950 {
// Works out the volume of a polygon sound source from the listener's distance to its
// polygon.
void se3d_polygon_se_calc(u32 se3dNodeArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("se3d_polygon_se_calc");
void se3d_polygon_se_calc(u32 se3dNodeArg, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 se3dNode = se3dNodeArg;
    u8 tmp;

    u32 ok = dk__POLYGONSE__calc(((Se3dNode*)se3dNode)->polygon, se3dNode, (u32)&tmp);
    if (ok != 0) {
        se3d_calc_distance_volume(se3dNode);
        if (tmp == 1) {
            ((Se3dNode*)se3dNode)->field_2c = 64;
        }
        return;
    }

    ((Se3dNode*)se3dNode)->volume = 0;
    ((Se3dNode*)se3dNode)->field_2c = 64;
}
} // n002bb950

// 002bb9b8 (from src/anon/batch_w1997.cpp)
namespace n002bb9b8 {
struct Snd9b8 { u8 pad[0x10]; s32 f10; s32 f14; s32 f18; u8 pad1[8]; u32 f24; u8 pad2[4]; s16 f2c; u8 pad3[2]; u8 b30; u8 b31; };
void ssl_se_play(s32, s32, s32, s32, s32) asm("ssl_se_play");
void wt72e4(u32, u32, u32) asm("_Z11ssl_se_stopjjjj");
void ssl_se_update(s32, s32, s32, s32, s32) asm("ssl_se_update");
void ssl_se_fade(s32, s32, s32, s32, s32) asm("ssl_se_fade");
s32 se3d_node_is_playing(Snd9b8*) asm("se3d_node_is_playing");
void se3d_calc_distance_volume(Snd9b8*) asm("se3d_calc_distance_volume");
s32 SE3D__checkVolume(Snd9b8*) asm("SE3D__checkVolume");
void se3d_polygon_se_calc(Snd9b8*) asm("se3d_polygon_se_calc");
void StopBg9b8(s32, s32) asm("SOUND__destroySe");
// Per-frame update of a 3D sound effect: works out its volume from distance (or the
// nearest polygon point) and plays, fades or stops it.
void SE3D__calcSe(Snd9b8* s) asm("SE3D__calcSe");
void SE3D__calcSe(Snd9b8* s) {
    s32 r;
    switch (s->b30) {
    case 0:
        return;
    case 1:
        switch (s->b31) {
        case 1: case 2: case 3: ssl_se_play(s->f18, s->f10, s->f14, SE3D__checkVolume(s), s->f2c); s->b30 = 2; break;
        case 4: se3d_polygon_se_calc(s); ssl_se_play(s->f18, s->f10, s->f14, SE3D__checkVolume(s), s->f2c); s->b30 = 2; break;
        default: se3d_calc_distance_volume(s); ssl_se_play(s->f18, s->f10, s->f14, SE3D__checkVolume(s), s->f2c); s->b30 = 2; break;
        }
        break;
    case 2:
        if ((s->f24 & 2) && se3d_node_is_playing(s) == 0) {
            StopBg9b8(s->f14, 1);
            return;
        }
        switch (s->b31) {
        case 2:
            ssl_se_fade(s->f18, s->f10, s->f14, SE3D__checkVolume(s), 30);
            return;
        case 4:
            se3d_polygon_se_calc(s);
            r = SE3D__checkVolume(s);
            if (r == 0) {
                if (se3d_node_is_playing(s)) wt72e4(s->f18, s->f10, s->f14);
                return;
            }
            if (se3d_node_is_playing(s)) ssl_se_update(s->f18, s->f10, s->f14, r, s->f2c);
            else ssl_se_play(s->f18, s->f10, s->f14, r, s->f2c);
            return;
        default:
            se3d_calc_distance_volume(s);
        case 1: case 3:
            r = SE3D__checkVolume(s);
            ssl_se_update(s->f18, s->f10, s->f14, r, s->f2c);
            return;
        }
    case 3:
        StopBg9b8(s->f14, 1);
        return;
    }
}
} // n002bb9b8

// 002bbbc8 (from src/anon/batch_w79.cpp)
namespace n002bbbc8 {
struct S2bb { u8 pad0[16]; u32 f16; u32 f20; u32 f24; u8 pad28[12]; s16 h40; s16 pad42; s16 h44; u8 pad46[2]; u8 state; };
void SE3D__checkVolume(void*) asm("SE3D__checkVolume");
void ssl_cmd29_play(u32, u32, s16, s16) asm("ssl_cmd29_play");
s32 se3d_node_is_playing(void*) asm("se3d_node_is_playing");
void se3d_calc_distance_volume(void*) asm("se3d_calc_distance_volume");
void ssl_cmd31_update(u32, u32, s16, s16) asm("ssl_cmd31_update");
void SOUND__destroySe(u32, s32) asm("SOUND__destroySe");
// Same state machine as the voice-bank version but for a voice played on the IOP sound
// driver: start, distance volume updates, and free when done.
void se3d_iop_voice_calc(struct S2bb* p) asm("se3d_iop_voice_calc");
void se3d_iop_voice_calc(struct S2bb* p) {
    switch (p->state) {
    case 0:
        break;
    case 1:
        SE3D__checkVolume(p);
        ssl_cmd29_play(p->f24, p->f16, p->h40, p->h44);
        p->state = 2;
        break;
    case 2:
        if (se3d_node_is_playing(p) == 0) {
            SOUND__destroySe(p->f20, 1);
            break;
        }
        se3d_calc_distance_volume(p);
        SE3D__checkVolume(p);
        ssl_cmd31_update(p->f24, p->f16, p->h40, p->h44);
        break;
    case 3:
        SOUND__destroySe(p->f20, 1);
        break;
    }
}
} // n002bbbc8

// 002bbc90 (from src/anon/batch_w80.cpp)
namespace n002bbc90 {
struct U20_Fade { u8 pad[16]; u32 f16; u32 f20; u32 f24; u8 pad2[12]; s16 f40; u8 pad3[2]; s16 f44; u8 pad4[2]; u8 state; };
s32 se3d_node_is_playing(U20_Fade*) asm("se3d_node_is_playing");
void se3d_calc_distance_volume(U20_Fade*) asm("se3d_calc_distance_volume");
void SE3D__checkVolume(U20_Fade*) asm("SE3D__checkVolume");
void vsb_voice_set_volume(u32, u32, s32, s32) asm("vsb_voice_set_volume");
void vsb_voice_play(u32, u32, s32, s32) asm("vsb_voice_play");
void SOUND__destroySe(u32, u32) asm("SOUND__destroySe");
// Per-frame state machine of a 3D positioned voice from the voice bank: state 1 sets the
// volume and starts playback, state 2 updates volume by distance or frees the sound once
// it stops, state 3 frees it.
void se3d_vsb_voice_calc(U20_Fade* f) asm("se3d_vsb_voice_calc");
void se3d_vsb_voice_calc(U20_Fade* f) {
    switch (f->state) {
    case 0:
        break;
    case 1:
        SE3D__checkVolume(f);
        vsb_voice_play(f->f24, f->f16, f->f40, f->f44);
        f->state = 2;
        break;
    case 2:
        if (!se3d_node_is_playing(f)) {
            SOUND__destroySe(f->f20, 1);
            break;
        }
        se3d_calc_distance_volume(f);
        SE3D__checkVolume(f);
        vsb_voice_set_volume(f->f24, f->f16, f->f40, f->f44);
        break;
    case 3:
        SOUND__destroySe(f->f20, 1);
        break;
    }
}
} // n002bbc90

// 002bbd58 (from src/anon/batch_w26.cpp)
namespace n002bbd58 {
u8 SE3D__calcSe(void*) asm("SE3D__calcSe");
s32 se3d_vsb_voice_calc(void*) asm("se3d_vsb_voice_calc");
s32 se3d_iop_voice_calc(void*) asm("se3d_iop_voice_calc");
// Updates a 3D sound node by its kind: IOP voice, VSB voice or a normal sound effect.
s32 se3d_node_calc(u8* o) asm("se3d_node_calc");
s32 se3d_node_calc(u8* o) {
    switch (o[49]) {
    case 5: return se3d_iop_voice_calc(o);
    case 6: return se3d_vsb_voice_calc(o);
    }
    return SE3D__calcSe(o);
}
} // n002bbd58

// 002bbda0 (from src/anon/batch_w23.cpp)
namespace n002bbda0 {
struct L2b { u8 pad[20]; s32 key; u8 pad2[4]; L2b* next; };
extern L2b* sound_node_list asm("sound_node_list");
static inline L2b* list2b_next(L2b* n) { if (!n) return sound_node_list; return n->next; }
// Finds the 3D sound effect node with the given key in the node list.
L2b* se3d_find_node(s32 key) asm("se3d_find_node");
L2b* se3d_find_node(s32 key) {
    L2b* n = 0;
    while ((n = list2b_next(n)) != 0) {
        if (n->key == key) return n;
    }
    return 0;
}
} // n002bbda0

// 002bbde0 (from src/anon/batch_w2363.cpp)
namespace n002bbde0 {
struct SeList2363 { s32 head; s32 tail; };
extern s32 D_003616f4 asm("D_003616f4");
extern s32 se3d_next_node_id asm("se3d_next_node_id");
extern SeList2363 sound_node_list asm("sound_node_list");
extern SeList2363 D_01e2aa88 asm("D_01e2aa88");
void se3d_set_distance_scale(s32) asm("se3d_set_distance_scale");
void se3d_enable_w2363() asm("_ZN5SOUND10SE3DEnableEv");
// Starts the 3D sound system: clears its node lists, sets the distance scale and enables
// it.
void SE3D__init() asm("SE3D__init");
void SE3D__init()
{
    D_003616f4 = 0;
    se3d_next_node_id = 1;
    se3d_set_distance_scale(100);
    SeList2363* a = &sound_node_list;
    SeList2363* b = &D_01e2aa88;
    a->tail = 0;
    b->tail = 0;
    a->head = 0;
    *(s32*)&b->head = 0;
    se3d_enable_w2363();
}
} // n002bbde0

namespace SE3D {
void exit() {}
}  // namespace SE3D

// 002bbe38 (from src/anon/batch_w1736_nsa.cpp)
// shared by the functions below (was copied into each namespace)
struct w1736_Node;
struct w1736_Node { u8 p0[0x1c]; w1736_Node* next; u8 p1[4]; u32 flags; u8 p2[9]; u8 type; };

namespace n002bbe38 {
extern w1736_Node* sound_node_list asm("sound_node_list");
static inline w1736_Node* w1736_next(w1736_Node* p) {
    if (!p) return sound_node_list;
    return p->next;
}
// Turns on the mute flag (bit 2) on every background sound effect node.
void SOUND__muteBgSeOn(void) asm("SOUND__muteBgSeOn");
void SOUND__muteBgSeOn(void) {
    w1736_Node* p = 0;
    while ((p = w1736_next(p)) != 0) {
        if (p->type == 2) p->flags |= 4;
    }
}
} // n002bbe38

// 002bbe80 (from src/anon/batch_w31.cpp)
namespace n002bbe80 {
extern u32 sound_node_list asm("sound_node_list");
static inline u8* nextNode(u8* n) {
    if (!n) return (u8*)sound_node_list;
    return (u8*)((Se3dNode*)n)->next;
}
// Turns off the mute flag (bit 2) on every background sound effect node.
void SOUND__muteBgSeOff(void) asm("SOUND__muteBgSeOff");
void SOUND__muteBgSeOff(void) {
    u8* n = 0;
    while ((n = nextNode(n)) != 0) {
        if (((Se3dNode*)n)->type == 2) *(u32*)&((Se3dNode*)n)->flags &= ~4;  // u32 cast keeps the list head reloaded
    }
}
} // n002bbe80

// 002bbed0 (from src/anon/batch_w1736_nsa.cpp)
namespace n002bbed0 {
extern w1736_Node* sound_node_list asm("sound_node_list");
static inline w1736_Node* w1736_next(w1736_Node* p) {
    if (!p) return sound_node_list;
    return p->next;
}
// Turns on the silent flag (bit 3) on every background sound effect node.
void SOUND__silentBgSeOn(void) asm("SOUND__silentBgSeOn");
void SOUND__silentBgSeOn(void) {
    w1736_Node* p = 0;
    while ((p = w1736_next(p)) != 0) {
        if (p->type == 2) p->flags |= 8;
    }
}
} // n002bbed0

// 002bbf18 (from src/anon/batch_w1746_nsa.cpp)
namespace n002bbf18 {
struct W1746Node { u8 pad[28]; W1746Node* next; u32 pad2; u32 flags; u8 pad3[9]; u8 type; };
extern W1746Node* sound_node_list asm("sound_node_list");
static inline W1746Node* w1746_next(W1746Node* p) {
    if (!p) return sound_node_list;
    return p->next;
}
// Turns off the silent flag (bit 3) on every background sound effect node.
void SOUND__silentBgSeOff(void) asm("SOUND__silentBgSeOff");
void SOUND__silentBgSeOff(void) {
    W1746Node* p = 0;
    while ((p = w1746_next(p)) != 0) {
        if (p->type == 2) p->flags &= ~8;
    }
}
} // n002bbf18

// 002bbf68 (from src/anon/tiny_jal_wrappers_flex.cpp)
namespace n002bbf68 {
u32 se3d_node_stop(u32, u32, u32, u32) asm("se3d_node_stop");
// Stops a 3D sound node and marks it as destroyed (state 4).
u32 se3d_node_destroy(u32 a0, u32 a1, u32 a2, u32 a3) asm("se3d_node_destroy");
u32 se3d_node_destroy(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = se3d_node_stop(r4, r5, r6, r7);
    r15 = (u32)((s32)0u + (4));
    ((Se3dNode*)r16)->state = (u8)r15;
    return r2;
}
} // n002bbf68

// 002bbf98 (from src/anon/batch_w3741_nsa.cpp)
namespace n002bbf98 {
struct LNode { u8 pad[0x1c]; LNode* next; LNode* next2; u8 pad24[0xc]; u8 state; u8 pad31[0xf]; };
struct LList { LNode* head; LNode* tail; };
struct LPool { LNode nodes[64]; s32 free[64]; s32 count; };
extern LList sound_node_list asm("sound_node_list");
extern LList D_01e2aa88 asm("D_01e2aa88");
extern LPool D_01e2aa90 asm("D_01e2aa90");
extern s32 D_003616f4 asm("D_003616f4");
void se3d_node_calc(LNode*) asm("se3d_node_calc");
static inline LNode* nextA(LNode* n) { return !n ? sound_node_list.head : n->next; }
static inline LNode* nextB(LNode* n) { return !n ? D_01e2aa88.head : n->next2; }
// Per-frame update of all 3D sound effects: walks both lists and works out each one's
// volume.
void SOUND__calcSe3D(void) asm("SOUND__calcSe3D");
void SOUND__calcSe3D(void) {
    LNode* n = 0;
    while ((n = nextA(n)) != 0) {
        se3d_node_calc(n);
        if (n->state == 4) {
            if (!D_01e2aa88.tail) {
                D_01e2aa88.tail = n;
                D_01e2aa88.head = n;
                n->next2 = 0;
            } else {
                D_01e2aa88.tail->next2 = n;
                n->next2 = 0;
                D_01e2aa88.tail = n;
            }
        }
    }
    while ((n = nextB(n)) != 0) {
        LNode* p = sound_node_list.head;
        LNode* prev;
        if (n == p) {
            prev = 0;
            sound_node_list.head = n->next;
        } else {
            prev = p;
            LNode* h = p->next;
            LNode* c = h;
            p = h;
            while (p != n) { p = c->next; prev = c; c = p; }
            prev->next = n->next;
        }
        if (n == sound_node_list.tail) sound_node_list.tail = prev;
        n->next = 0;
        D_01e2aa90.free[D_01e2aa90.count++] = n - D_01e2aa90.nodes;
    }
    LList* l = &D_01e2aa88;
    l->head = 0;
    l->tail = 0;
    D_003616f4 = 0;
}
} // n002bbf98

// 002bc0f0 (from src/anon/batch_w8004.cpp)
namespace n002bc0f0 {
extern u8 se3d_disabled asm("se3d_disabled");
extern s32 D_003616f4 asm("D_003616f4");
typedef struct Ent64 { u8 d[64]; } Ent64;
typedef struct Pool { Ent64 e[64]; s32 idx[64]; s32 n; } Pool;
extern Pool D_01e2aa90 asm("D_01e2aa90");
static inline Ent64* pop_w8004(Pool* p) { p->n--; return &p->e[p->idx[p->n]]; }
// Takes a free 3D sound effect node from the pool, at most 25 in use; 0 when disabled or full.
Ent64* sound_alloc_se_node(void) asm("sound_alloc_se_node");
Ent64* sound_alloc_se_node(void) {
    if (se3d_disabled != 0 || D_01e2aa90.n == 0) return 0;
    if (D_003616f4 >= 25) return 0;
    D_003616f4++;
    return pop_w8004(&D_01e2aa90);
}
} // n002bc0f0

// 002bc158 (from src/anon/batch_w9.cpp)
namespace n002bc158 {
u32 sound_alloc_se_node(s32) asm("sound_alloc_se_node");
// Allocates a sound effect node for a sound id; 0 for invalid ids.
u32 SOUND__allocSe(s32 a) asm("SOUND__allocSe");
u32 SOUND__allocSe(s32 a) {
    if (a == 0) return 0;
    if (a < 0) return 0;
    return sound_alloc_se_node(a);
}
} // n002bc158

// 002bc188 (from src/anon/batch_w38.cpp)
namespace n002bc188 {
u8* func_002bc158_0(void) asm("SOUND__allocSe");
void se3d_node_init_pos_se(void*, u32, u32) asm("se3d_node_init_pos_se");
// Creates a 3D sound effect at a position and returns its handle, or 0 when no node is free.
u32 sound_create_se_at_pos(u32 a, u32 b) asm("sound_create_se_at_pos");
u32 sound_create_se_at_pos(u32 a, u32 b) {
    u8* v = func_002bc158_0();
    if (!v) return 0;
    se3d_node_init_pos_se(v, a, b);
    return ((Se3dNode*)v)->handle;
}
} // n002bc188

// 002bc1e8 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bc1e8 {
u32 se3d_node_init_se(...) asm("se3d_node_init_se");
u32 SOUND__allocSe(...) asm("SOUND__allocSe");
// Plays sound effect `a1`: takes a free sound node and sets it up. Returns its handle,
// or 0 if no node is free.
u32 SOUND__createSe(u32 a0, u32 a1) asm("SOUND__createSe");
u32 SOUND__createSe(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16, r17;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))SOUND__allocSe)(r4, r5);
    r17 = r2;
    r4 = r2;
    r5 = r16;
    r2 = 0u;
    if (r17 != 0u) {
        r2 = ((u32(*)(u32,u32))se3d_node_init_se)(r4, r5);
        r2 = ((Se3dNode*)r17)->handle;
    }
    return r2;
}
} // n002bc1e8

// 002bc238 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bc238 {
u32 se3d_node_init_event_se(...) asm("se3d_node_init_event_se");
u32 SOUND__allocSe(...) asm("SOUND__allocSe");
// Allocates a sound effect for event `a1` and starts it; returns its handle, or 0 if no
// slot was free.
u32 func_002bc238(u32 a0, u32 a1) asm("func_002bc238");
u32 func_002bc238(u32 a0, u32 a1) {
    u32 r4 = a0, r5 = a1, r2, r16, r17;
    r16 = r4;
    r2 = ((u32(*)(u32,u32))SOUND__allocSe)(r4, r5);
    r17 = r2;
    r4 = r2;
    r5 = r16;
    r2 = 0u;
    if (r17 != 0u) {
        r2 = ((u32(*)(u32,u32))se3d_node_init_event_se)(r4, r5);
        r2 = ((Se3dNode*)r17)->handle;
    }
    return r2;
}
} // n002bc238

// 002bc288 (from src/anon/auto80_199_queue.cpp)
namespace n002bc288 {
// Creates a background loop sound with bank `a0` and sound `a1`. Returns its handle, or
// 0 if no sound node is free.
u32 SOUND__createBgLoopSe(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("SOUND__createBgLoopSe");
u32 SOUND__createBgLoopSe(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a2;
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s16 = a0;
    u32 s17 = a1;
    u32 se3dNode = SOUND__allocSe();

    if (se3dNode == 0) {
        return 0;
    }

    se3d_node_init_bg_loop_se(se3dNode, s16, s17, 0);
    return ((Se3dNode*)se3dNode)->handle;
}
} // n002bc288

// 002bc2e8 (from src/anon/batch_w38.cpp)
namespace n002bc2e8 {
u8* func_002bc158_1(u32) asm("SOUND__allocSe");
void SE3D__playPolygonSe(void*, u32, u32, u32) asm("SE3D__playPolygonSe");
// Creates a sound effect on a polygon and returns its handle, or 0 when no node is free.
u32 SOUND__createPolygonSe(u32 a, u32 b, u32 c) asm("SOUND__createPolygonSe");
u32 SOUND__createPolygonSe(u32 a, u32 b, u32 c) {
    u8* v = func_002bc158_1(a);
    if (!v) return 0;
    SE3D__playPolygonSe(v, a, b, c);
    return ((Se3dNode*)v)->handle;
}
} // n002bc2e8

namespace n002bc358 {
u32 se3d_find_node(u32) asm("se3d_find_node");
void se3d_node_destroy(u32, u32) asm("se3d_node_destroy");
void MenuSound_StopBgSeHandle(u32, u32) asm("SOUND__destroySe");
void MenuSound_StopBgSeHandle(u32 a, u32 b) {
    u32 h = se3d_find_node(a);
    if (h) se3d_node_destroy(h, b);
}
} // n002bc358

// 002bc398 (from src/anon/batch_w32.cpp)
namespace n002bc398 {
void* se3d_find_node(void*) asm("se3d_find_node");
void se3d_node_set_pos(void*, void*) asm("se3d_node_set_pos");
// Sets the position of a playing 3D sound effect and clears its "no position" flag (bit 3).
void SOUND__setPosSe(void* a, void* b) asm("SOUND__setPosSe");
void SOUND__setPosSe(void* a, void* b) {
    u8* n = (u8*)se3d_find_node(a);
    if (n) {
        se3d_node_set_pos(n, b);
        ((Se3dNode*)n)->flags &= ~8;
    }
}
} // n002bc398

// 002bc3f0 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bc3f0 {
u32 se3d_find_node(...) asm("se3d_find_node");
// 3D sound: finds a sound node and sets its volume-changed flag.
u32 SOUND__setVolume0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("SOUND__setVolume0");
u32 SOUND__setVolume0(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())se3d_find_node)();
    if (r2 != 0u) {
        r15 = ((u32*)(u32)r2)[9];
        r15 = (u32)(r15 | 0x0008u);
        ((u32*)(u32)r2)[9] = r15;
    }
    return r2;
}
} // n002bc3f0

// 002bc420 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bc420 {
u32 se3d_node_is_playing(...) asm("se3d_node_is_playing");
u32 se3d_find_node(...) asm("se3d_find_node");
// Returns 1 if the sound effect found by the lookup is still playing, else 0.
u32 SOUND__isPlaySe(u32 a0) asm("SOUND__isPlaySe");
u32 SOUND__isPlaySe(u32 a0) {
    u32 r4 = a0, r2, r15;
    r2 = ((u32(*)())se3d_find_node)();
    r4 = r2;
    r15 = 0u;
    if (r2 != 0u) {
        r2 = ((u32(*)(u32))se3d_node_is_playing)(r4);
        r15 = r2;
    }
    r2 = r15;
    return r2;
}
} // n002bc420

// 002bc458 (from src/anon/tiny_wrappers_more.cpp)
namespace n002bc458 {
u32 se3d_set_distance_scale(u32, u32, u32, u32) asm("se3d_set_distance_scale");
u32 func_002bc458(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002bc458");
u32 func_002bc458(u32 a0, u32 a1, u32 a2, u32 a3) {
    return se3d_set_distance_scale(a0, a1, a2, a3);
}
} // n002bc458

// 002bc470 (from src/anon/batch_wcx.cpp)
namespace n002bc470 {
extern u8* sound_node_list asm("sound_node_list");
void se3d_node_destroy(u8*, s32) asm("se3d_node_destroy");
static inline u8* NextZ(u8* n) { if (!n) return sound_node_list; return (u8*)((Se3dNode*)n)->next; }
// Sound: destroys every 3D sound node that uses the given bank.
void SOUND__destroySeBank(u32 id) asm("SOUND__destroySeBank");
void SOUND__destroySeBank(u32 id)
{
    u8* n = 0;
    while ((n = NextZ(n))) {
        if (((Se3dNode*)n)->bank != id) continue;
        u8 s = ((Se3dNode*)n)->type;
        if (s < 3 || s == 4 || s == 3) se3d_node_destroy(n, 1);
    }
}
} // n002bc470

// 002bc518 (from src/anon/batch_w39.cpp)
namespace n002bc518 {
struct Node2bc { u8 pad[28]; Node2bc* next; u8 pad2[17]; u8 kind; };
extern Node2bc* sound_node_list asm("sound_node_list");
void se3d_node_destroy(Node2bc*, int) asm("se3d_node_destroy");
static inline Node2bc* next2bc(Node2bc* n) {
    if (!n) return sound_node_list;
    return n->next;
}
// Destroys every event sound effect node (kind 3).
void SOUND__destroyEventSe(void) asm("SOUND__destroyEventSe");
void SOUND__destroyEventSe(void) {
    Node2bc* n = 0;
    while ((n = next2bc(n)) != 0) {
        if (n->kind == 3) se3d_node_destroy(n, 1);
    }
}
} // n002bc518

// 002bc588 (from src/anon/auto80_199_queue.cpp)
namespace n002bc588 {
// Creates an IOP voice sound with bank `a0`, sound `a1`, position `a2` and value `a3`.
// Returns its handle, or 0 if no sound node is free.
u32 SOUND__createIopVoice(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("SOUND__createIopVoice");
u32 SOUND__createIopVoice(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s16 = a0;
    u32 s17 = a1;
    u32 s18 = a2;
    u32 s19 = a3;

    u32 se3dNode = sound_alloc_se_node();
    if (se3dNode == 0) {
        return 0;
    }

    se3d_node_init_iop_voice(se3dNode, s16, s17, s18, s19);
    return ((Se3dNode*)se3dNode)->handle;
}
} // n002bc588

// 002bc608 (from src/anon/batch_w59.cpp)
namespace n002bc608 {
extern u8* sound_node_list asm("sound_node_list");
void se3d_node_destroy(u8*, u32) asm("se3d_node_destroy");
static inline u8* Next2bc(u8* o) {
    if (!o) return sound_node_list;
    return (u8*)((Se3dNode*)o)->next;
}
// Destroys all 3D sound nodes of type 5 that belong to a given voice bank.
void SOUND__destroyIopVoiceBank(u32 key) asm("SOUND__destroyIopVoiceBank");
void SOUND__destroyIopVoiceBank(u32 key) {
    u8* o = 0;
    while ((o = Next2bc(o))) {
        if (((Se3dNode*)o)->bank != key) continue;
        if (((Se3dNode*)o)->type != 5) continue;
        se3d_node_destroy(o, 1);
    }
}
} // n002bc608

// 002bc688 (never written before)
namespace n002bc688 {
u32 sound_alloc_se_node() asm("sound_alloc_se_node");
void se3d_node_init_vsb_voice(u32, u32, u32, u32, u32) asm("se3d_node_init_vsb_voice");
// Allocates a 3D sound node and starts a voice in it.
u32 func_002bc688(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002bc688");
u32 func_002bc688(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 se3dNode = sound_alloc_se_node();
    if (se3dNode == 0) {
        return 0;
    }
    se3d_node_init_vsb_voice(se3dNode, a0, a1, a2, a3);
    return ((Se3dNode*)se3dNode)->handle;
}
} // n002bc688

// 002bc708 (from src/anon/batch_w60.cpp)
namespace n002bc708 {
extern u8* sound_node_list asm("sound_node_list");
void se3d_node_destroy(void*, s32) asm("se3d_node_destroy");
static inline u8* nextNode2bc(u8* n) {
    if (!n) return sound_node_list;
    return (u8*)((Se3dNode*)n)->next;
}
// Destroys every VSB voice sound node that belongs to the given bank.
void SOUND__destroyVsbVoiceBank(s32 id) asm("SOUND__destroyVsbVoiceBank");
void SOUND__destroyVsbVoiceBank(s32 id) {
    u8* n = 0;
    while ((n = nextNode2bc(n))) {
        if ((s32)((Se3dNode*)n)->bank == id && ((Se3dNode*)n)->type == 6) se3d_node_destroy(n, 1);
    }
}
} // n002bc708

extern u8 se3d_disabled asm("se3d_disabled");
namespace SOUND {
void SE3DDisable() {
    *(u8*)&se3d_disabled = (u8)1u;
}

void SE3DEnable() {
    *(u8*)&se3d_disabled = (u8)0u;

}
}  // namespace SOUND

// 002bc7a8 (from src/anon/batch_w34.cpp)
namespace n002bc7a8 {
extern u8* sound_node_list asm("sound_node_list");
static inline u8* nextNode(u8* p) {
    if (p == 0) return sound_node_list;
    return (u8*)((Se3dNode*)p)->next;
}
// Counts the sound nodes linked to a key.
s32 SOUND__getLinkNum(u32 k) asm("SOUND__getLinkNum");
s32 SOUND__getLinkNum(u32 k) {
    s32 n = 0;
    u8* p = 0;
    while ((p = nextNode(p)) != 0) {
        if (p[49] == k) n++;
    }
    return n;
}
} // n002bc7a8

// 002bc7f0 (from src/anon/batch_w2036.cpp)
namespace n002bc7f0 {
struct L2bc7f0 { s32 a; s32 b; };
struct E2bc7f0 { u8 d[0x40]; ~E2bc7f0() {} };
struct P2bc7f0 { E2bc7f0 e[64]; s32 idx[64]; s32 n; };
extern L2bc7f0 sound_node_list asm("sound_node_list");
extern L2bc7f0 D_01e2aa88 asm("D_01e2aa88");
extern P2bc7f0 D_01e2aa90 asm("D_01e2aa90");
void zero_one_word_c(void*) asm("zero_one_word_c");
// Static init and cleanup for the sound node lists: on init clears the two lists and
// sets up the 64-entry free node pool; on cleanup destroys the pool.
void se_cpp_static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18se_cpp_static_initjjjj");
void se_cpp_static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a1 == 0xffff && a0 == 1) {
        sound_node_list.a = 0;
        sound_node_list.b = 0;
    }
    if (a1 == 0xffff && a0 == 1) {
        D_01e2aa88.a = 0;
        D_01e2aa88.b = 0;
    }
    if (a1 == 0xffff && a0 == 1) {
        E2bc7f0* e = D_01e2aa90.e;
        for (s32 i = 63; i != -1; ) { i--; zero_one_word_c(e->d + 0x24); e++; }
        P2bc7f0* b = &D_01e2aa90;
        s32* q = b->idx;
        for (s32 j = 0; j < 64; j++) *q++ = j;
        b->n = 64;
    }
    if (a1 == 0xffff && a0 == 0) {
        D_01e2aa90.~P2bc7f0();
    }
}
} // n002bc7f0

// 002bc938 (from src/anon/tiny_wrappers_more.cpp)
namespace n002bc938 {
u32 se_cpp_static_init(u32, u32, u32, u32) asm("se_cpp_static_init");
u32 se_cpp_global_ctor(u32 a0, u32 a1, u32 a2, u32 a3) asm("se_cpp_global_ctor");
u32 se_cpp_global_ctor(u32 a0, u32 a1, u32 a2, u32 a3) {
    return se_cpp_static_init(0x00000001u, 0x0000ffffu, a2, a3);
}
} // n002bc938

// 002bc958 (_GLOBAL__D_ stub, never written before)
namespace n002bc958 {
u32 se_cpp_static_init(u32, u32, u32, u32) asm("se_cpp_static_init");
u32 func_002bc958(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_002bc958");
u32 func_002bc958(u32 a0, u32 a1, u32 a2, u32 a3) {
    return se_cpp_static_init(0, 0x0000ffffu, a2, a3);
}
} // n002bc958
