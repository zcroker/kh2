/*
 * Positioned 3D sound nodes (SE3D and SOUND lists; a pool of 64 nodes of 0x40 bytes). A node has
 * the sound or voice number inside its bank, the handle returned by the SOUND create functions and
 * the bank. Replaces several older views of the same node. Used by unit_002bb8b0.cpp and
 * unit_002bb070.cpp.
 */
#ifndef UNIT_002BB8B0_STRUCTS_HPP
#define UNIT_002BB8B0_STRUCTS_HPP
// Data layouts used by unit_002bb8b0.cpp (SE3D / SOUND sound-effect nodes).
// Offsets come from the matched code; field_<hex> names are fields whose use is not yet clear.
// Other views of the same node in unit_002bb8b0.cpp: Snd9b8, S2bb, U20_Fade, L2b, w1736_Node,
// W1746Node, LNode, Node2bc (the pool keeps 64 nodes of 0x40 bytes).
#include "../common/types.h"

#define U2BB8B0_CHECK(T, f, off) typedef char check_##T##_##f[((unsigned)&((T*)0)->f == (off)) ? 1 : -1]

struct Se3dNode {
    u8 pad_0x00[0x10];
    u32 sound_no;        // 0x10 se or voice number inside bank (second half of se_number_split)
    u32 handle;          // 0x14, returned by the SOUND__create* functions
    u32 bank;            // 0x18, matched by SOUND__destroy*Bank
    Se3dNode* next;      // 0x1c, next node of the active list
    u8 pad_0x20[0x4];
    u32 flags;           // 0x24, 4: volume * 0.8 (muted bg se), 8: stop
    s16 volume;          // 0x28
    u16 field_2a;        // 0x2a, 0 for se nodes; set by the iop/vsb voice inits
    s16 field_2c;        // 0x2c
    u16 polygon;         // 0x2e, polygon id passed to dk__POLYGONSE__calc
    u8 state;            // 0x30, 4 once destroyed
    u8 type;             // 0x31, 2: bg se, 3: fixed volume, 5: iop voice, 6: vsb voice
    u8 pad_0x32[0xe];
};
U2BB8B0_CHECK(Se3dNode, sound_no, 0x10);
U2BB8B0_CHECK(Se3dNode, handle, 0x14);
U2BB8B0_CHECK(Se3dNode, bank, 0x18);
U2BB8B0_CHECK(Se3dNode, next, 0x1c);
U2BB8B0_CHECK(Se3dNode, flags, 0x24);
U2BB8B0_CHECK(Se3dNode, volume, 0x28);
U2BB8B0_CHECK(Se3dNode, field_2a, 0x2a);
U2BB8B0_CHECK(Se3dNode, field_2c, 0x2c);
U2BB8B0_CHECK(Se3dNode, polygon, 0x2e);
U2BB8B0_CHECK(Se3dNode, state, 0x30);
U2BB8B0_CHECK(Se3dNode, type, 0x31);
typedef char check_Se3dNode_size[(sizeof(Se3dNode) == 0x40) ? 1 : -1];

#endif
