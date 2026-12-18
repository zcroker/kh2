/*
 * System overview: the save data block.
 * What it does in the game: everything that goes into a save file (0x10fc0 bytes): it is
 * cleared and built again for a new game, holds the difficulty (game level) and the
 * "game complete" flag.
 * Main class: SAVERAM (the save block in .data at 0x32bb30).
 * Key functions: Init (clear and rebuild the block), getSaveRam, GetGameLevel/SetGameLevel,
 * isGameComplete, saveram_get_save_magic.
 * Globals: the save block itself; its member objects are built by the static initialiser.
 * Connections: member parts belong to other systems (YS::SAVERAM, YS::VMCOMMON script values,
 * dk::Clock play time, Tz::MenuCommon menu state, Ts::EDITSAVE); story flags of YS::PROGRESS
 * are probably stored here too. Memory card code (YI::MCARD) probably copies it.
 */
#include "./saveram.hpp"

// SAVERAM (0x105748-0x105a10): the game's save block (0x10fc0 bytes of .data at 0x32bb30): its
// re-initialisation (0x105748), small getters/setters, and the file's static initialiser (0x1058f8)
// with its I/D stubs. The block's member ctors (linkonce copies at 0x319xxx, the YS/sasa ones
// elsewhere) are called out of line from the synthesized ctor and inlined in 0x105748.
// 00105748: clears the whole block and builds it again (ctor work inlined), then sets it up.
namespace n00105748 {
void bzero(void*, u32) asm("bzero");
void clear_18x64_entries(void*) asm("clear_18x64_entries");  // clear_18x64_entries
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(void*) asm("YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1");
void init_18x4_entries(void*) asm("init_18x4_entries");  // init_18x4_entries
void clear_20words_blocks(void*) asm("clear_20words_blocks");
void clear_fields_and_blocks(void*) asm("clear_fields_and_blocks");
void clear_fixed_blocks(void*) asm("clear_fixed_blocks");  // clear_fixed_blocks
void Ts__EDITSAVE__ctor_b(void*) asm("Ts__EDITSAVE__ctor_b");
void ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(void*) asm("ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE");
u32 saveram_get_save_magic(void) asm("saveram_get_save_magic");
void YS__SAVERAM_BATTLE__new_game(void*) asm("YS__SAVERAM_BATTLE__new_game");
void func_002be760(void*) asm("func_002be760");
void ryj__SAVERAM_GUMIBATTLE__new_game(void*) asm("ryj__SAVERAM_GUMIBATTLE__new_game");
void dk__Clock__newGame(void) asm("dk__Clock__newGame");
void SAVERAM__SetGameLevel(void*, s32) asm("SAVERAM__SetGameLevel");
void YS__VMCOMMON__NewGame(void) asm("YS__VMCOMMON__NewGame");
void Tz__MenuCommon__NewGame(void) asm("Tz__MenuCommon__NewGame");
struct Q { u32 w[4]; u8 b; };
// Clears the whole save data block `p` and sets up all sections for a new game:
// battle data, gummi data, edit save, clock, game level and VM/menu defaults.
void SAVERAM__Init(u8* p) asm("SAVERAM__Init");
void SAVERAM__Init(u8* p) {
    u8* a = p + 9456;
    bzero(p, 0x10fc0);
    u8* d = p + 16796;
    u8* b = p + 16364;
    clear_18x64_entries(p + 12);
    YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(a);
    init_18x4_entries(b);
    clear_20words_blocks(p + 16808);
    ((SAVERAM::Layout*)p)->field_49d8 = 0;
    ((SAVERAM::Layout*)p)->field_49dc = 0;
    Q* q = (Q*)(p + 18912);
    u32* w = q->w;
    for (s32 i = 3; i >= 0; i--) *w++ = 0;
    q->b = 0;
    clear_fields_and_blocks(d + 2136);
    clear_fixed_blocks(d + 2716);
    Ts__EDITSAVE__ctor_b(p + 21920);
    u8* c = p + 0x100e0;
    ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(c);
    ((SAVERAM::Layout*)p)->magic = saveram_get_save_magic();
    ((SAVERAM::Layout*)p)->field_4 = 58;
    YS__SAVERAM_BATTLE__new_game(a);
    func_002be760(b);
    ryj__SAVERAM_GUMIBATTLE__new_game(c);
    dk__Clock__newGame();
    SAVERAM__SetGameLevel(p, 1);
    YS__VMCOMMON__NewGame();
    Tz__MenuCommon__NewGame();
}
}  // namespace n00105748

// 00105860
namespace n00105860 {
void SAVERAM__SetGameLevel(void* self, s32 level) asm("_Z21SAVERAM__SetGameLevelPvi");
void SAVERAM__SetGameLevel(void* self, s32 level) { ((SAVERAM::Layout*)self)->gameLevel = level; }
}  // namespace n00105860

// 00105868
namespace SAVERAM {
s32 GetGameLevel(void* self) { return reinterpret_cast<Layout*>(self)->gameLevel; }
}  // namespace SAVERAM

// 00105870: the save id ("KH2J", "KH2E" or "KH2U" by region).
namespace n00105870 {
s32 func_00105c30() asm("func_00105c30");
// Returns the save file magic word "KH2" plus a region letter: 'U' for region 2, 'J' for
// regions 1 and 8, 'E' for others.
u32 saveram_get_save_magic() asm("_Z22saveram_get_save_magicv");
u32 saveram_get_save_magic() {
    s32 region = func_00105c30();
    s32 magic_char;
    switch (region) {
    case 2:
        magic_char = 85;
        break;
    case 1:
    case 8:
        magic_char = 74;
        break;
    default:
        magic_char = 69;
        break;
    }
    return ((u32)magic_char << 24) | 0x0032484b;
}
}  // namespace n00105870

// 001058d8: SAVERAM::isGameComplete
namespace n001058d8 {
// Returns whether flag 0x100 is set in the save data.
u32 func_001058d8(u32 save, u32 a1, u32 a2, u32 a3) asm("_Z13func_001058d8jjjj");
u32 func_001058d8(u32 save, u32 a1, u32 a2, u32 a3) {
    u32 flags = *(u32*)((u32)save + (7896));
    flags &= 0x0100u;
    return (flags != 0);
}
}  // namespace n001058d8

// 001058e8: getSaveRam
namespace n001058e8 {
extern u32 save_data asm("save_data");
u32 func_001058e8(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001058e8jjjj");
u32 func_001058e8(u32 a0, u32 a1, u32 a2, u32 a3) {
    return (u32)&save_data;
}
}  // namespace n001058e8

// The save block itself; gcc makes the static initialiser 0x1058f8 and the stubs 0x1059d0/0x1059f0.
namespace n001058f8 {
void clear_18x64_entries(void*) asm("clear_18x64_entries");
void YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(void*) asm("YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1");
void init_18x4_entries(void*) asm("init_18x4_entries");
void clear_20words_blocks(void*) asm("clear_20words_blocks");
void zero_two_words(void*) asm("zero_two_words");  // zero_two_words
void zero_4_words(void*) asm("zero_4_words");
void store_zero_byte(void*) asm("store_zero_byte");  // store_zero_byte
void clear_fields_and_blocks(void*) asm("clear_fields_and_blocks");
void clear_fixed_blocks(void*) asm("clear_fixed_blocks");
void Ts__EDITSAVE__ctor_b(void*) asm("Ts__EDITSAVE__ctor_b");
void ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(void*) asm("ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE");
void func_002e77a0(void*) asm("_Z13func_002e77a0Pv");
struct SaveBlock {
    u8 b[0x10fc0];
    SaveBlock()
    {
        clear_18x64_entries(b + 12);
        YS__SAVERAM_BATTLE__SAVERAM_BATTLE_C1(b + 9456);
        init_18x4_entries(b + 16364);
        clear_20words_blocks(b + 16808);
        zero_two_words(b + 18904);
        zero_4_words(b + 18912);
        store_zero_byte(b + 18928);
        clear_fields_and_blocks(b + 18932);
        clear_fixed_blocks(b + 19512);
        Ts__EDITSAVE__ctor_b(b + 21920);
        ryj__SAVERAM_GUMIBATTLE__SAVERAM_GUMIBATTLE(b + 0x100e0);
    }
    ~SaveBlock()
    {
        void (*d)(void*) = func_002e77a0;  // called, not tail-jumped, as in retail
        d(b + 21920);
    }
};
SaveBlock s_saveram asm("save_data");
}  // namespace n001058f8
