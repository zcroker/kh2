/*
 * System overview: movie playback from event scripts.
 * What it does in the game: plays the pre-rendered movies that events call for (and the secret
 * movie), loading the movie overlay, choosing the file by region and language, silencing the
 * background sound and stopping effects while it plays, then fading back in.
 * Key functions: sa__EVENT__set_bin_seq_movie, sa__EVENT__movie_end, sa__EVENT__initSecretMovie,
 * sa__EVENT__isSecretMovie, movie_overlay_load, MOVIE__init/MOVIE__ensure.
 * Globals: region_language, sa_event_frame.
 * Connections: sa::EVENT (event scripts), SOUND (silentBgSeOn), dk::Fade, dk::LoopDemo,
 * dk::Octree (skip drawing), ryj::EFFECT tasks, GIF DMA.
 */
// sa::EVENT movie playback (event_movie). Linked unit 0x22ba08-0x22bda0.
#include "../common/types.h"

extern "C" {
u32 SOUND__silentBgSeOn(u32);
void func_0014a4b0(void);
void dk__Glow__off(void);
void MOVIE__init(void);
void movie_overlay_load(void);
s32 func_002ef7b8(void);
s32 func_0014a1f0(void);
void func_00102448(u32, s32);
void func_0022d6d8(void);
void ryj__EFFECT__StopTask(void);
void dk__Octree__setSkipAll(void);
void TASK__kill(u32, s32);
s32 func_002ef7a0(s32, void*);
void gif_dma_send(s32);
u64* func_00167f18(s32);
s32 func_00225e48(void);
void func_00225e28(void);
u32 func_0014abd8(void);
void func_0014aa58(u32, s32, s32);
void dk__Fade__fadeIn(u32, s32, s32);
void MOVIE__ensure(void);
void dk__LoopDemo__reset(void);
void ryj__EFFECT__StartTask(void);
s32 sa__EVENT__checkStart(s32);
s32 sa__EVENT__isJumpMode(s32);
void func_00226ed0(void);
void sprintf(char*, const char*, ...);  // sprintf
s32 func_002ff538(const char*, const char*, s32);  // strncmp
void func_002ff3fc(char*);
void func_00102c18(s32, s32, void*);
}

extern s32 sa_event_frame;
extern u32 region_language;
u8 sa_event_secret_movie_flag;

struct Obj48 { u8 pad[4]; s16 id; char name[1]; };

// Plays a movie from an event: silences background sound, turns off glow, loads the
// movie overlay and waits frame by frame until it is done, then cleans up and stops
// effects.
void func_0022ba08(u32 a0, u32 a1) {
    SOUND__silentBgSeOn(a0);
    func_0014a4b0();
    dk__Glow__off();
    MOVIE__init();
    movie_overlay_load();
    while (1) {
        if (func_002ef7b8() != 0) {
            break;
        }
        func_0014a1f0();
        func_00102448(a1, 0);
    }
    func_0022d6d8();
    ryj__EFFECT__StopTask();
    dk__Octree__setSkipAll();
}

// Per-frame task for an event movie: sends the decoded movie frame to the GS by
// DMA and kills the task when the movie has finished.
void func_0022ba88(u32 task) {
    if (func_002ef7b8() == 0) {
        TASK__kill(task, 0);
        return;
    }
    s32 p = func_002ef7a0(6, 0);
    if (p == 0) {
        return;
    }
    gif_dma_send(p);
    if (func_0014a1f0() == 0) {
        return;
    }
    u64* q = func_00167f18(0);
    if (sa_event_frame < 10) {
        return;
    }
    if (*q == 0) {
        return;
    }
    if (func_00225e48() != 0) {
        return;
    }
    func_00225e28();
}

s32 func_0022bb38(void) { return func_002ef7a0(5, 0) == 5; }

// Ends an event movie: if the movie player is running, restores the screen and stops the movie.
void sa__EVENT__movie_end(void* p) {
    if (p && func_002ef7b8()) {
        func_0014aa58(func_0014abd8(), 0, 0);
        func_002ef7a0(2, p);
    }
}

// Event movie: when the movie is done, resets the loop demo and restarts effects.
void func_0022bbc8() {
    if (func_002ef7b8() != 0) {
        MOVIE__ensure();
        dk__LoopDemo__reset();
        ryj__EFFECT__StartTask();
    }
}

void sa__EVENT__initSecretMovie(void);

// Event command that plays a movie file ("zmovie/<dir>/<name>.pss"); handles
// the secret movies and fades in when done.
void sa__EVENT__set_bin_seq_movie(Obj48* o, u32 w) {
    if (sa__EVENT__checkStart(o->id)) return;
    if (sa__EVENT__isJumpMode(o->id)) return;
    char* name = o->name;
    func_0014aa58(func_0014abd8(), 0, 0);
    func_00226ed0();
    char buf[48];
    sprintf(buf, "zmovie/%s/%s.pss", region_language, name);
    sa__EVENT__initSecretMovie();
    if (!func_002ff538(name, "sec", 3) || !func_002ff538(name, "sec2", 4)) sa_event_secret_movie_flag = 1;
    func_002ff3fc(buf);
    func_002ef7a0(0, buf);
    while (func_002ef7a0(5, 0) != 2) {
        func_0014a1f0();
        func_00102448(w, 0);
    }
    while (func_002ef7a0(1, 0)) {
        func_0014a1f0();
        func_00102448(w, 0);
    }
    dk__Fade__fadeIn(func_0014abd8(), 0, 0);
    func_00102c18(1, 0x16f30, (void*)func_0022ba88);
}

void sa__EVENT__initSecretMovie(void) { sa_event_secret_movie_flag = 0; }

u32 sa__EVENT__isSecretMovie(void) { return sa_event_secret_movie_flag; }
