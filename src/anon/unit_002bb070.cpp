/*
 * System overview: 3D sound nodes (SE3D).
 * What it does in the game: sounds placed in the world (positional effects, looping background
 *   sounds, polygon sound sources, event sounds and IOP or VSB voices) are nodes in a list; each gets
 *   an id, bank and sound number, a position and a distance scale, can be stopped and reports whether
 *   it is still playing.
 * Main functions: SE3D::playPolygonSe, se3d_node_init_se, se3d_node_init_pos_se,
 *   se3d_node_init_bg_loop_se, se3d_node_init_event_se, se3d_node_init_iop_voice,
 *   se3d_node_init_vsb_voice, se3d_node_stop, se3d_node_is_playing, se3d_node_set_pos,
 *   se3d_set_distance_scale, se_number_split.
 * Globals: sound_node_list.
 */
#include "../common/types.h"
#include "../kn/fvector.hpp"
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
#include "unit_002bb8b0_structs.hpp"

// 002bb070 (from src/anon/batch_w8.cpp)
namespace n002bb070 {
void transfer_request(u32, u32, u32, u32, u32, u32) asm("transfer_request");
void sound_request_iop_voice_transfer(u32 a, u32 b, u32 c, u32 d, u32 e) asm("sound_request_iop_voice_transfer");
void sound_request_iop_voice_transfer(u32 a, u32 b, u32 c, u32 d, u32 e) {
    transfer_request(a, 3, b, c, d, e);
}
} // n002bb070

// 002bb0a0 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bb0a0 {
// Splits a sound number into bank (thousands) and sound index.
void se_number_split(s32 a0, s32* a1, s32* a2) asm("se_number_split");
void se_number_split(s32 a0, s32* a1, s32* a2) {
    s32 q = a0 / 1000;
    s32 r = a0 % 1000;
    *a2 = r;
    *a1 = q;
}
} // n002bb0a0

// 002bb0c8 (from src/anon/tiny_auto80_solver.cpp)
namespace n002bb0c8 {
extern u8 se3d_distance_scale asm("se3d_distance_scale");
void se3d_set_distance_scale(u32, u32, u32, u32, u32, u32, u32, u32) asm("se3d_set_distance_scale");
// Sets the 3D sound distance scale; -1 means the default of 100.
void se3d_set_distance_scale(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("se3d_set_distance_scale");
void se3d_set_distance_scale(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r13 = ~a0;
    u32 r15 = 100u;
    if (r13 == 0u) {
        a0 = r15;
    }
    *(u32*)((u32)&se3d_distance_scale) = a0;
}
} // n002bb0c8

// 002bb0e0 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bb0e0 {
// Marks a 3D sound node as done (state 3) when it has no bank.
void se3d_node_check_handle(u32 se3dNode) asm("se3d_node_check_handle");
void se3d_node_check_handle(u32 se3dNode) {
    if (((Se3dNode*)se3dNode)->bank == 0xffffffffu) {
        ((Se3dNode*)se3dNode)->state = 3;
    }
}
} // n002bb0e0

// 002bb100 (from src/anon/batch_w58.cpp)
namespace n002bb100 {
struct Nd28 { u8 pad[20]; s32 id; u8 pad2[4]; Nd28* next; u8 pad3[4]; s32 f36; u16 h40 : 16; u8 pad4[2]; u16 h44 : 16; u8 pad5[2]; u8 b48; u8 b49; };
struct L28 { Nd28* head; Nd28* tail; };
extern L28 sound_node_list asm("sound_node_list");
extern s32 se3d_next_node_id asm("se3d_next_node_id");
// Gives a sound node a new id and default volume/pan values and adds it to the end of
// the sound node list.
void next_global_id(Nd28* n, s32 a1, s32 a2) asm("next_global_id");
void next_global_id(Nd28* n, s32 a1, s32 a2) {
    s32 id = se3d_next_node_id;
    n->id = id;
    se3d_next_node_id = ++id;
    if (id == 0) se3d_next_node_id = 1;
    n->b49 = a2;
    n->f36 = 0;
    n->b48 = 1;
    if (a1 == 1) n->f36 = 2;
    n->h40 = 16383;
    n->h44 = 64;
    L28* L = &sound_node_list;
    if (!L->tail) { L->tail = n; L->head = n; n->next = 0; } else { L->tail->next = n; n->next = 0; L->tail = n; }
}
} // n002bb100

// 002bb180 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bb180 {
u32 se_bank_lookup_loaded_default(...) asm("se_bank_lookup_loaded_default");
void se_number_split(s32 a0, s32* a1, s32* a2) asm("se_number_split");
// Sets up a 3D sound node's sound: splits the sound number into bank and number and
// looks up the loaded bank.
void obj_init_with_temp_blocks(u32 se3dNode, u32 a1) asm("obj_init_with_temp_blocks");
void obj_init_with_temp_blocks(u32 se3dNode, u32 a1) {
    ((Se3dNode*)se3dNode)->field_2a = 0;

    Se3dNode* s0 = (Se3dNode*)se3dNode;
    u32 out0;
    u32 out1;

    ((void(*)(u32, u32*, u32*))se_number_split)(a1, &out0, &out1);
    u32 bank = se_bank_lookup_loaded_default(out0);
    u32 sound_no = out1;

    s0->sound_no = sound_no;
    *&s0->bank = bank;
}
} // n002bb180

// 002bb1c8 (from src/anon/auto80_199_queue.cpp)
namespace n002bb1c8 {
// Sets up a 3D sound node: gives it a new id, sets its position and sound data, then
// checks its handle. Returns the check result.
u32 se3d_node_init_pos_se(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("se3d_node_init_pos_se");
u32 se3d_node_init_pos_se(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a3;
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 s16 = a0;
    u32 s18 = a1;
    u32 s17 = a2;

    next_global_id(s16, 1, 0);
    se3d_node_set_pos(s16, s17);
    obj_init_with_temp_blocks(s16, s18);
    return se3d_node_check_handle(s16);
}
} // n002bb1c8

// 002bb228 (from src/anon/tiny_auto80_solver.cpp)
namespace n002bb228 {
u32 se3d_node_check_handle(u32, u32, u32, u32, u32, u32, u32, u32) asm("se3d_node_check_handle");
u32 next_global_id(u32, u32, u32, u32, u32, u32, u32, u32) asm("next_global_id");
u32 obj_init_with_temp_blocks(u32, u32, u32, u32, u32, u32, u32, u32) asm("obj_init_with_temp_blocks");
// Sets up a normal sound effect node (kind 1) and checks its handle.
u32 se3d_node_init_se(u32 a0, u32 a1) asm("se3d_node_init_se");
u32 se3d_node_init_se(u32 a0, u32 a1) {
    ((u32(*)(u32, u32, u32))next_global_id)(a0, 1, 1);
    ((u32(*)(u32, u32))obj_init_with_temp_blocks)(a0, a1);
    return ((u32(*)(u32))se3d_node_check_handle)(a0);
}
} // n002bb228

// 002bb270 (from src/anon/tiny_auto80_solver.cpp)
namespace n002bb270 {
u32 se3d_node_check_handle(u32, u32, u32, u32, u32, u32, u32, u32) asm("se3d_node_check_handle");
u32 next_global_id(u32, u32, u32, u32, u32, u32, u32, u32) asm("next_global_id");
u32 obj_init_with_temp_blocks(u32, u32, u32, u32, u32, u32, u32, u32) asm("obj_init_with_temp_blocks");
// Sets up an event sound effect node (kind 3) and checks its handle.
u32 se3d_node_init_event_se(u32 a0, u32 a1) asm("se3d_node_init_event_se");
u32 se3d_node_init_event_se(u32 a0, u32 a1) {
    ((u32(*)(u32, u32, u32))next_global_id)(a0, 1, 3);
    ((u32(*)(u32, u32))obj_init_with_temp_blocks)(a0, a1);
    return ((u32(*)(u32))se3d_node_check_handle)(a0);
}
} // n002bb270

// 002bb2b8 (from src/anon/auto80_199_queue.cpp)
namespace n002bb2b8 {
// Sets up a 3D sound node for a looping background sound of bank `bank`: new id, sound
// data, then checks its handle.
u32 se3d_node_init_bg_loop_se(u32 se3dNodeArg, u32 a1, u32 bankArg, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("se3d_node_init_bg_loop_se");
u32 se3d_node_init_bg_loop_se(u32 se3dNodeArg, u32 a1, u32 bankArg, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 se3dNode = se3dNodeArg;
    u32 s17 = a1;
    u32 bank = bankArg;

    next_global_id(se3dNode, a3, 2);
    obj_init_with_temp_blocks(se3dNode, s17);
    ((Se3dNode*)se3dNode)->bank = bank;
    return se3d_node_check_handle(se3dNode);
}
} // n002bb2b8

// 002bb310 (from src/anon/auto80_199_queue.cpp)
namespace n002bb310 {
// Sets up a 3D sound node for a polygon sound source: new id, position data, bank and
// polygon index. Returns the handle check result.
u32 SE3D__playPolygonSe(u32 se3dNodeArg, u32 a1, u32 bankArg, u32 polygonArg, u32 a4, u32 a5, u32 a6, u32 a7) asm("SE3D__playPolygonSe");
u32 SE3D__playPolygonSe(u32 se3dNodeArg, u32 a1, u32 bankArg, u32 polygonArg, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a4;
    (void)a5;
    (void)a6;
    (void)a7;

    u32 se3dNode = se3dNodeArg;
    u32 s17 = a1;
    u32 bank = bankArg;
    u32 polygon = polygonArg;

    next_global_id(se3dNode, 0, 4);
    obj_init_with_temp_blocks(se3dNode, s17);
    ((Se3dNode*)se3dNode)->bank = bank;
    ((Se3dNode*)se3dNode)->polygon = (u16)polygon;
    return se3d_node_check_handle(se3dNode);
}
} // n002bb310

// 002bb378 (from src/anon/auto80_199_queue.cpp)
namespace n002bb378 {
// Sets up a 3D sound node for an IOP voice: new id, position `a3`, bank, sound number
// and the extra value `a4`. Returns the handle check result.
u32 se3d_node_init_iop_voice(u32 se3dNodeArg, u32 bankArg, u32 sound_noArg, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("se3d_node_init_iop_voice");
u32 se3d_node_init_iop_voice(u32 se3dNodeArg, u32 bankArg, u32 sound_noArg, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    (void)a5;
    (void)a6;
    (void)a7;

    u32 se3dNode = se3dNodeArg;
    u32 bank = bankArg;
    u32 sound_no = sound_noArg;
    u32 s17 = a3;
    u32 s20 = a4;

    next_global_id(se3dNode, 1, 5);
    se3d_node_set_pos(se3dNode, s17);
    ((Se3dNode*)se3dNode)->bank = bank;
    ((Se3dNode*)se3dNode)->sound_no = sound_no;
    ((Se3dNode*)se3dNode)->field_2a = (u16)s20;
    return se3d_node_check_handle(se3dNode);
}
} // n002bb378

// 002bb3f0 (from src/anon/batch_w47.cpp)
namespace n002bb3f0 {
void next_global_id(u8*, s32, s32) asm("next_global_id");
void se3d_node_set_pos(u8*, u32) asm("se3d_node_set_pos");
// Sets up a 3D sound node for a VSB voice: kind 6, position, bank and sound number.
void se3d_node_init_vsb_voice(u8* p, u32 a, u32 b, u32 c, u32 d) asm("se3d_node_init_vsb_voice");
void se3d_node_init_vsb_voice(u8* p, u32 a, u32 b, u32 c, u32 d) {
    next_global_id(p, 1, 6);
    se3d_node_set_pos(p, c);
    ((Se3dNode*)p)->bank = a;
    ((Se3dNode*)p)->sound_no = b;
    ((Se3dNode*)p)->field_2a = d;
}
} // n002bb3f0

// 002bb468 (from src/anon/batch_w1783.cpp)
namespace n002bb468 {
struct CT {
    u8 _00[0x10];
    u32 _10;
    u32 _14;
    u32 _18;
    CT* next;
    u8 _20[0x11];
    u8 kind;
};
extern CT* sound_node_list asm("sound_node_list");
u8 f73_u8(u32, u32, u32, s32, u32) asm("ssl_se_fade");
s32 f7d_s(u32, u32, s32, u32) asm("ssl_cmd32");
s32 f97_s(u32, u32, s32, u32) asm("vsb_voice_fade");
static inline CT* ct_next(CT* p) { return p ? p->next : sound_node_list; }
// Stops a 3D sound effect node with the stop call for its kind (5, 6 or other); the active list
// walk before it has no effect.
s32 se3d_node_stop(CT* self, u32 a1, u32 a2, u32 a3) asm("_Z14se3d_node_stopjjjj");
s32 se3d_node_stop(CT* self, u32 a1, u32 a2, u32 a3) {
    CT* p = 0;
    while ((p = ct_next(p)) != 0) {
        if (p == self) break;
    }
    switch (self->kind) {
    case 5: return f7d_s(self->_18, self->_10, -1, a1);
    case 6: return f97_s(self->_18, self->_10, -1, a1);
    default: return f73_u8(self->_18, self->_10, self->_14, -1, a1);
    }
}
} // n002bb468

// 002bb510 (from src/anon/batch_w51.cpp)
namespace n002bb510 {
extern u8 sound_node_list[] asm("sound_node_list");
void list_contains_node(void*, void*) asm("list_contains_node");
u32 ssl_voice_pending_count(u32, u32, u32) asm("ssl_voice_pending_count");
u32 vsb_voice_pending_count(u32, u32) asm("vsb_voice_pending_count");
u32 ssl_se_play_pending_count(u32, u32, u32) asm("ssl_se_play_pending_count");
// Returns 1 if a 3D sound node is still playing (voice, stream or effect), else 0.
u32 se3d_node_is_playing(u8* p) asm("se3d_node_is_playing");
u32 se3d_node_is_playing(u8* p) {
    list_contains_node(sound_node_list, p);
    if (((Se3dNode*)p)->state == 1) return 1;
    switch (((Se3dNode*)p)->type) {
    case 5:
        return ssl_voice_pending_count(((Se3dNode*)p)->bank, ((Se3dNode*)p)->sound_no, 0) != 0;
    case 6:
        return vsb_voice_pending_count(((Se3dNode*)p)->bank, ((Se3dNode*)p)->sound_no) != 0;
    default:
        return ssl_se_play_pending_count(((Se3dNode*)p)->bank, ((Se3dNode*)p)->sound_no, ((Se3dNode*)p)->handle) != 0;
    }
}
} // n002bb510

// 002bb5a8 (from src/anon/tiny_auto80_queue.cpp)
namespace n002bb5a8 {
extern u8  sound_node_list asm("sound_node_list");
void list_contains_node(...) asm("list_contains_node");
// Sets the position of a 3D sound effect node.
void se3d_node_set_pos(void* a0, void* a1) asm("se3d_node_set_pos");
void se3d_node_set_pos(void* a0, void* a1) {
    u32 s0 = (u32)a0;
    u32 s1 = (u32)a1;

    list_contains_node((u32)&sound_node_list, s0);

    if (s0 != s1) {
        *(kn::FVector*)s0 = *(kn::FVector*)s1;
    }
}
} // n002bb5a8

