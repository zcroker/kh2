#include "../common/types.h"

struct W1634CharaData {
    u32 id;
    u8 type;
    u8 pad5[79];
    u8 cost;
    u8 pad55[2];
    s8 level;
};

extern "C" {
extern u8 D_0032f054;
void* W1634_AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
W1634CharaData* W1634_GetCharaData(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
u32 W1634_SORA_GetEntryId(s32) asm("_ZN2YS4SORA10GetEntryIdEi");
s32 W1634_AREADATA_CanAddCost(f32) asm("_ZN2YS8AREADATA10CanAddCostEf");
s32 YS__OBJENTRY__IsActor(u32);
s32 YS__OBJENTRY__AllocFriendPriority(u32);
s32 func_0016f7a0(u32);
void func_00197fe0(void*, W1634CharaData*, s32, void*, f32);
void* YS__PLAYER__Appear(W1634CharaData*, s32, void*, f32);
void* YS__FRIEND__Appear(W1634CharaData*, void*, f32);
void func_001aea00(void*, W1634CharaData*, void*, f32);
void YS__ZAKO__ZAKO(void*, W1634CharaData*, void*, f32);
void YS__SAVEPOINT__SAVEPOINT(void*, W1634CharaData*, void*, f32);
void YS__BTLNPC__BTLNPC(void*, W1634CharaData*, void*, f32);
void YS__TREASURE_BOX__TREASURE_BOX(void*, W1634CharaData*, void*, f32);
void func_001aeb40(void*, W1634CharaData*, void*, f32);
void func_001b20a0(void*, W1634CharaData*, void*, f32);
void YS__FIELDOBJ__FIELDOBJ(void*, W1634CharaData*, void*, f32);
void YS__NPC__NPC(void*, W1634CharaData*, s32, void*, f32);
void* Ti__MGObj__create(W1634CharaData*, void*, f32);
void* worldmap__Obj__appear(W1634CharaData*, void*, f32);
void YS__PRIZEBOX__PRIZEBOX(void*, W1634CharaData*, void*, s32, f32);
void YS__SUMMON__SUMMON(void*, W1634CharaData*, void*, f32);
void YS__SHOPPOINT__SHOPPOINT(void*, W1634CharaData*, void*, f32);
void YS__LARGEZAKO__LARGEZAKO(void*, W1634CharaData*, void*, f32);
void* YS__MASSOBJ__Create(W1634CharaData*, void*, f32);
void func_001c2ce8(void*, W1634CharaData*, void*, f32);
void YS__JIGSAWPIECE__JIGSAWPIECE(void*, W1634CharaData*, void*, f32);

}

// Allocates an SZ-byte object from the area heap and runs its constructor F on it.
typedef void (*W1634Ctor)(void*, W1634CharaData*, void*, f32);
template <W1634Ctor F, u32 SZ>
static inline void* W1634New(W1634CharaData* cd, void* pos, f32 rot) {
    void* p = W1634_AREA_Alloc(SZ);
    F(p, cd, pos, rot);
    return p;
}

// Builds the object for a chara data entry of the given type (0 if the type creates nothing).
static inline __attribute__((always_inline)) void* W1634Create(W1634CharaData* cd, void* pos, f32 rot) {
    switch (cd->type) {
    case 0:
        return (void*)YS__PLAYER__Appear(cd, cd->level, pos, rot);
    case 1:
        return (void*)YS__FRIEND__Appear(cd, pos, rot);
    case 3:
        return (void*)W1634New<func_001aea00, 0xb00>(cd, pos, rot);
    case 4:
        return (void*)W1634New<YS__ZAKO__ZAKO, 0xb00>(cd, pos, rot);
    case 7:
        return (void*)W1634New<YS__SAVEPOINT__SAVEPOINT, 0xa00>(cd, pos, rot);
    case 9:
        return (void*)W1634New<YS__BTLNPC__BTLNPC, 0xaf0>(cd, pos, rot);
    case 10:
        return (void*)W1634New<YS__TREASURE_BOX__TREASURE_BOX, 0xa00>(cd, pos, rot);
    case 12:
        return (void*)W1634New<func_001aeb40, 0xb00>(cd, pos, rot);
    case 13:
        return (void*)W1634New<func_001b20a0, 0xaf0>(cd, pos, rot);
    default:
        return (void*)W1634New<YS__FIELDOBJ__FIELDOBJ, 0xaf0>(cd, pos, rot);
    case 15:
        { void* p = W1634_AREA_Alloc(0xb40); YS__NPC__NPC(p, cd, 5, pos, rot); return p; }
    case 16:
        return (void*)Ti__MGObj__create(cd, pos, rot);
    case 17:
        return (void*)worldmap__Obj__appear(cd, pos, rot);
    case 18:
        { void* p = W1634_AREA_Alloc(0x9f0); YS__PRIZEBOX__PRIZEBOX(p, cd, pos, 0, 1.0f); return p; }
    case 19:
        return (void*)W1634New<YS__SUMMON__SUMMON, 0xd00>(cd, pos, rot);
    case 20:
        return (void*)W1634New<YS__SHOPPOINT__SHOPPOINT, 0xa00>(cd, pos, rot);
    case 21:
        return (void*)W1634New<YS__LARGEZAKO__LARGEZAKO, 0xb00>(cd, pos, rot);
    case 22:
        return (void*)YS__MASSOBJ__Create(cd, pos, rot);
    case 23:
        return (void*)W1634New<func_001c2ce8, 0xaf0>(cd, pos, rot);
    case 24:
        return (void*)W1634New<YS__JIGSAWPIECE__JIGSAWPIECE, 0xa00>(cd, pos, rot);
    case 14:  // same as default; this extra copy reproduces the original's aligned default label
        return (void*)W1634New<YS__FIELDOBJ__FIELDOBJ, 0xaf0>(cd, pos, rot);
    }
    return 0;
}

extern "C" {
// Creates the object for chara id at pos with rotation rot (class picked by the chara data type).
// The original keeps the result in the id register, so id doubles as the result variable here.
void* YS__OBJENTRY__Appear(u32 id, void* pos, f32 rot);  // 0x0016f000: definition moved into src/anon/unit_0016e8f8.cpp
}
