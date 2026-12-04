#include "../common/types.h"
struct W1636Vec {
    f32 x, y, z, w;
    W1636Vec() {}
    W1636Vec(const W1636Vec& o) { asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory"); }
} __attribute__((aligned(16)));
struct W1636Sprite;
struct W1636SpriteVt {
    void* pad0[7];
    void (*hide)(W1636Sprite*);          // 0x1c
    void* pad20[2];
    void (*setLength)(W1636Sprite*, s32); // 0x28
    void* pad2c[2];
    void (*setPos)(W1636Sprite*, s32);    // 0x34
    void (*setOn)(W1636Sprite*);          // 0x38
    void (*setOff)(W1636Sprite*);         // 0x3c
};
struct W1636Sprite { W1636SpriteVt* vt; };
struct W1636Note {
    u32 unk0;
    s32 mode;      // 0x04
    s32 start;     // 0x08
    u32 unkc, unk10;
    s32 end;       // 0x14
    s32 limit;     // 0x18
    f32 time;      // 0x1c
    u32 unk20;
    s32 id;        // 0x24
    u32 bone;      // 0x28
    W1636Sprite* spr; // 0x2c
    s32 se;        // 0x30
    s32 sound;     // 0x34
    u8 hit;        // 0x38
    s32 count;     // 0x3c
};
struct W1636Task { u32 unk0; W1636Note* note; };
struct W1636Pad { u32 unk0, unk4; u64 bits; };
struct W1636Ent { u32 unk0, unk4; u32 obj; };
extern "C" {
extern f32 D_00349e10;
s32 func_00225e48(void);
W1636Ent* func_00227d10(s32);
s32 YS__OBJ__is_valid(u32);  // list_contains_ptr
W1636Vec YS__OBJ__get_bone_pos(f32, u32, u32);
void* sa__MUSICAL_INPUT__BadPrint(W1636Vec*);
void sa__MUSICAL_INPUT__BadScore(s32);
void func_00105110(void*);
void func_001024a8(void*);
W1636Pad* func_00167f18(s32);
void sa__MUSICAL_INPUT__GoodScore(s32);
u32 sa__MUSICAL_INPUT__GoodPrint(W1636Vec*);
void sa__MUSICAL_INPUT__ExcellentScore(s32);
u32 sa__MUSICAL_INPUT__ExcellentPrint(W1636Vec*);
void musical_combo_pending_set(s32);
void dk__Sprite3D__setPos(W1636Sprite*, W1636Vec);  // vec_copy_at416_if_diff

void sa__MUSICAL_COMBO__printTask(W1636Task* t);  // 00229e58: moved to src/sasa/musical_input.cpp (linked unit)
}
