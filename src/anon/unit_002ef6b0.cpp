/*
 * System overview: Movie playback (the movie overlay "ovl_movie.x", its heap, the pause flag and
 *   the sound pause count). Linked unit; the globals are .data at 0x3638c0.
 * Classes: MOVIE (3), Tz::MenuSound (1).
 * Functions: MOVIE::ensure, MOVIE::init, Tz::MenuSound::isPauseActive, MOVIE::functionCall,
 *   movie_overlay_load, movie_overlay_loaded, movie_sound_pause_request, qwbuf_select_by_pause.
 * Uses: MENU, YS::CACHE_BUFF, YS::FILE, kn::MemoryAllocator, FlushCache, wtarget_01f18014,
 *   qwbuf_use_ram, qwbuf_use_scratchpad.
 */
#include "../common/types.h"

// 0x2ef6b0-0x2ef8d0: movie playback (the movie overlay "ovl_movie.x", its heap, the pause flag and
// the sound pause count). Linked unit; the globals are .data at 0x3638c0.

void MENU_SetGameMode(s32) asm("_ZN4MENU11SetGameModeEi");
void MENU_DestoryAllocator(void) asm("_ZN4MENU16DestoryAllocatorEv");
void* createMemoryAllocator(void*, u32) asm("_ZN2kn15MemoryAllocator21createMemoryAllocatorEPvj");
void CACHE_BUFF_FixFree(void*) asm("_ZN2YS10CACHE_BUFF7FixFreeEPv");
void ovl_functionCall(s32, void*) asm("_Z16wtarget_01f18014jjjj");
extern "C" {
void* YS__CACHE_BUFF__FixAlloc(u32);
void MENU__CreateAllocator(s32, void*);
void YS__FILE__ReadBackReserved(const char*, void (*)(void), s32);
s32 FlushCache(s32);
void qwbuf_use_ram(void);
void qwbuf_use_scratchpad(void);
}

struct Movie3638d0 {
    s32 v;
    Movie3638d0() { v = 1; }
};

extern "C" {
u8 menu_sound_pause_active;
void* D_003638c4;
s8 D_003638c8;
Movie3638d0 rand_state;
}

extern "C" void MOVIE__init(void) {
    MENU_SetGameMode(5);
    void* h = createMemoryAllocator(YS__CACHE_BUFF__FixAlloc(0xa0000), 0xa0000);
    D_003638c4 = h;
    MENU__CreateAllocator(1, h);
    menu_sound_pause_active = 0;
    D_003638c8 = 0;
}

extern "C" void MOVIE__ensure(void) {
    MENU_DestoryAllocator();
    CACHE_BUFF_FixFree(D_003638c4);
    D_003638c4 = 0;
    MENU_SetGameMode(-1);
    menu_sound_pause_active = 0;
    D_003638c8 = 0;
}

extern "C" void movie_overlay_loaded(void);

extern "C" void movie_overlay_load(void) {
    YS__FILE__ReadBackReserved("ovl_movie.x", movie_overlay_loaded, 0);
}

extern "C" void movie_overlay_loaded(void) {
    FlushCache(2);
    menu_sound_pause_active = 1;
}

namespace MOVIE {
void functionCall(s32 id, void* arg) {
    ovl_functionCall(id, arg);
}
}

namespace Tz {
struct MenuSound {
    static u8 isPauseActive();
};
u8 MenuSound::isPauseActive() {
    return menu_sound_pause_active;
}
}

extern "C" void qwbuf_select_by_pause(void) {
    if (Tz::MenuSound::isPauseActive())
        qwbuf_use_ram();
    else
        qwbuf_use_scratchpad();
}

extern "C" void movie_sound_pause_request(s32 on) {
    if (!Tz::MenuSound::isPauseActive()) return;
    if (on) {
        if (D_003638c8 == 0) MOVIE::functionCall(3, 0);
        D_003638c8++;
    } else if (D_003638c8 != 0) {
        if (--D_003638c8 == 0) MOVIE::functionCall(4, 0);
    }
}

extern "C" const s32 D_0037621c = 2;
