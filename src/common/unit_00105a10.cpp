#include "types.h"

// Boot reset (0x105a10-0x105af8): two empty functions, then the reset of the sound, graphics,
// pad and memory systems. The SAVERAM file before it ends at its _GLOBAL__D_ stub (0x1059f0);
// region.cpp follows.

extern "C" {
void SOUND__getBgmFileName(u32);
void SOUND__readBgmThread(u32);
void SOUND__bgmPlay(u32, u32, u32, u32, u32, u32);
void field_jump_to_world_map(void);
void WORLDMAP__gumiToWorldMap(void);
void sound_stream_init(u32);
void sound_stream_start(u32, u32, u32, u32);
void sound_stream_fade(u32);
void global_cleanup(void);
void func_002f8aa0(f32);
void cosf_v(f32) asm("cosf");
void func_0016f448(u32);
void index(u32, u32);
u32 YS__CACHE_BUFF__FixAlloc(u32);
void func_00170c00(u32);
void func_00170320(u32);
void title_get_flag_bit0(void);
void title_clear_flag_bit0(void);

void func_00105a10(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
}

// 0x105a18 (not in the layout): another empty function.
void func_00105a18(void) {
}

// Game mode step that loads and starts BGM and handles a jump from the field to
// the world map (gummi ship): starts the sound stream, cleans up globals and
// sets up caches. Probably the world-map transition handler.
void field_to_world_map_bgm_step(void) {
    u8 pad[64];

    SOUND__getBgmFileName(0);

    f32 angle = 0.0f;
    SOUND__readBgmThread(0);

    SOUND__bgmPlay(0, 12288, 12288, 0, 0, 0);

    field_jump_to_world_map();
    WORLDMAP__gumiToWorldMap();

    sound_stream_init(0);
    sound_stream_start(0, 0, 0, 0);
    sound_stream_fade(720);
    global_cleanup();

    func_002f8aa0(angle);
    cosf_v(angle);

    func_0016f448(0);
    index(0, 0);

    YS__CACHE_BUFF__FixAlloc(0);  // alloc_align128
    func_00170c00(0);
    func_00170320(0);

    title_get_flag_bit0();
    title_clear_flag_bit0();
}
}
