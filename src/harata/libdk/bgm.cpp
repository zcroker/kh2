/*
 * System overview: background music.
 * What it does in the game: picks and plays the music of each area, with two slots (field music
 * and battle music) that crossfade when a battle starts or ends; also the game over and
 * continue music and loading the music wave data.
 * Main class: dk::BGM.
 * Key functions: init, areaRead/areaInit/areaStart (per area), checkFieldBgm, typeChange/
 * typeHold (switch field/battle), fadeToField/fadeOutPending, fieldExit, GameOver, Continue,
 * transferWaveFile, the bgm_slot_* helpers (id, volume, current slot).
 * Globals: the two music slots (built by bgm_static_init) and the battle-mode watcher task.
 * Connections: the watcher follows the battle mode of YS::STATUS (yasui/libys/status.cpp);
 * loads through YS::FILE/YS::CACHE; dk::BGSE plays the area's ambient sound; AREA
 * (src/common/area.cpp) calls it on map jumps.
 */
// dk::BGM (0x136a98-0x1374c8): the two background music slots (field music and battle music) and
// the battle-mode watcher task that crossfades between them. The file was built with
// -fno-strength-reduce: its two 2-element loops (the slot flag clear in 0x136fd0 and the slot
// ctor loop of the static init 0x137458, which sets flags = 0) stay loops instead of being unrolled.
#include "../../common/types.h"

struct TASK;

// A music slot: the requested number, the playing number, the volume and the restart flags.
struct BGM_SLOT {
    s32 id;
    s32 cur;
    s32 vol;
    u32 flags;
    BGM_SLOT() { flags = 0; }
};

extern "C" {
BGM_SLOT dk_bgse_bgm_slots[2];
s32 D_00347d50;
u8 D_00347d54;
u8 D_00347d55;
u8 D_00347d56;
}

// Other views of the slot table (as the matched functions saw it).
struct Slot347d30 {
    s32 id;
    void* p4;
    void* p8;
    s32 flags;
    void Clear() { *(s32*)this = 0; p4 = 0; p8 = 0; }
};
struct W1618Bgm { s32 f0; s32 id; s32 vol; u32 flags; };
struct Flag36fd0 { u32 pad[3]; u32 f0 : 1; u32 f1 : 1; u32 rest : 30; };
struct PadState { s32 a; s32 b; s32 c; u32 f; };
struct P137180 { u32 cur; u32 prev; u32 f8; u32 flags; };
extern Slot347d30 D_00347d30_clr[2] asm("dk_bgse_bgm_slots");
extern W1618Bgm D_00347d30_bgm[2] asm("dk_bgse_bgm_slots");
extern Flag36fd0 D_00347d30_flg[2] asm("dk_bgse_bgm_slots");
extern PadState D_00347d30_pad[2] asm("dk_bgse_bgm_slots");
extern P137180 D_00347d30_req[2] asm("dk_bgse_bgm_slots");
extern s32 D_00347d30_w asm("dk_bgse_bgm_slots");
extern s32 D_00347d40 asm("D_00347d40");
extern s32 D_00347d44 asm("D_00347d44");

struct W1618Req { u32 f0; s32 handle; s32 id; s32 slot; void* alloc; };
struct Heap;
struct HeapVt { void* (*alloc)(Heap*, u32, u32); void (*free)(Heap*, void*); };
struct Heap { HeapVt* vt; };
struct Pair36fd0 { u32 a; u32 b; };
union Half36fd0 { u16 h[2]; u32 w; };

extern "C" {
extern char str_bgm_music118_vsb[];
u32 func_002ba848(u32);
void SOUND__bgmPlay(s32, s32, s32, s32, s32, s32);
void SOUND__bgmFadeOut(s32, s32);
s32 ssl_bgm_play_pending_count(s32);
s32 sound_global_pair_get_second();
s32 SOUND__getBgmFileName(s32);
void SOUND__readBgmThread(W1618Req*);
s32 get_global_byte_36de29(void);
void sound_request_iop_voice_transfer(u32, u32, u32, u32, u32);
s32 func_002ba200(void);
void YS__FILE__ReadBack(void*, u32, u32, u32);
s32 YS__CACHE_BUFF__IsFlushing(void);
u16* ys_area_bgm_get(void);
void dk__BGSE__terminate(void);
void dk__BGSE__playBackGroundSe(void);
}
u32 Tz_Config_isEventViewer() asm("_ZN2Tz6Config13isEventViewerEv");
void* W1618_GetAllocator(void) asm("_ZN4AREA12GetAllocatorEv");
Heap* AREA_GetAllocator(void) asm("_ZN4AREA12GetAllocatorEv");
void W1618_bgmFade(s32, s32, s32) asm("_ZN5SOUND7bgmFadeEiii");
u32 YS_FILE_GetSize(const char*) asm("_ZN2YS4FILE7GetSizeEPKc");
void TaskYield(u32, u32) asm("func_00102448");
void FIELD_CreateTask(s32, s32, void (*)(TASK*)) asm("_ZN5FIELD10CreateTaskEiiPFvP4TASKE");
s32 YS_STATUS_IsBattleMode() asm("_ZN2YS6STATUS12IsBattleModeEv");
void BGSE_clearOff() asm("_ZN2dk4BGSE8clearOffEv");

namespace dk {
class BGM {
public:
    static void fieldExit();
};
}

extern "C" {
// Clears the music state flags.
void dk__BGM__resetFlags() {
    D_00347d50 = 0;
    D_00347d54 = 0;
    D_00347d55 = 0;
}

// Clears both slots, then resets the rest of the block.
void dk__BGM__init(void) {
    D_00347d30_clr[0].flags = 0;
    D_00347d30_clr[0].Clear();
    D_00347d30_clr[1].Clear();
    D_00347d30_clr[1].flags = 0;
    dk__BGM__resetFlags();
}
}

// Fades out the field music: shorter in the event viewer.
void dk::BGM::fieldExit() {
    if (Tz_Config_isEventViewer() != 0u) {
        func_002ba848(240u);
        return;
    }
    func_002ba848(960u);
}

extern "C" {
s32 func_00136b28(s32 i, s32 v) { return dk_bgse_bgm_slots[i].id == v; }
void bgm_slot_set_id(s32 i, s32 v) { dk_bgse_bgm_slots[i].id = v; }
void bgm_slot_set_cur(s32 i, s32 v) { dk_bgse_bgm_slots[i].cur = v; }
void bgm_slot_set_volume(s32 i, s32 v) { dk_bgse_bgm_slots[i].vol = v; }
s32 bgm_slot_get_volume(s32 i) { return dk_bgse_bgm_slots[i].vol; }

// Load the music118 sound data into a temporary 64-byte aligned buffer, send it, free it.
void dk__BGM__transferWaveFile(u32 a) {
    Heap* h = AREA_GetAllocator();
    u32 size = YS_FILE_GetSize(str_bgm_music118_vsb);
    void* mem = h->vt->alloc(h, (size + 0x83f) & ~0x7ff, 0);
    u32 buf = ((u32)mem + 63) & ~63;
    YS__FILE__ReadBack(str_bgm_music118_vsb, buf, 0, 0);
    while (YS__CACHE_BUFF__IsFlushing()) TaskYield(a, 0);
    sound_request_iop_voice_transfer(1, buf, size, 0, 0);
    while (func_002ba200()) TaskYield(a, 0);
    h->vt->free(h, mem);
}

void dk_bgm_on_read_done(W1618Req* r, s32 id) {
    if (id == 118) dk__BGM__transferWaveFile((u32)r);
}

// Fades out a pending background music track.
void dk__BGM__fadeOutPending(void) {
    if (ssl_bgm_play_pending_count(1) != 0) {
        if (D_00347d40 != 0) {
            SOUND__bgmFadeOut(240, 1);
            bgm_slot_set_volume(1, 0);
        }
    }
}

// Handles a request to load the area's BGM: gets the BGM file name, reads it on
// the sound thread, then starts playback in the chosen slot with fade and
// volume settings, or fades out pending music.
void dk__BGM__areaRead(W1618Req* r) {
    s32 id;
    if (D_00347d30_bgm[0].flags & 1) {
        id = D_00347d30_bgm[0].id;
        dk_bgm_on_read_done(r, id);
        r->handle = SOUND__getBgmFileName(id);
        r->id = id;
        r->slot = 0;
        r->alloc = W1618_GetAllocator();
        SOUND__readBgmThread(r);
    }
    W1618Bgm* b = &D_00347d30_bgm[1];
    if (D_00347d30_bgm[1].flags & 1) {
        id = b->id;
        r->handle = SOUND__getBgmFileName(id);
        r->id = id;
        r->slot = 1;
        r->alloc = W1618_GetAllocator();
        SOUND__readBgmThread(r);
    }
    if (D_00347d30_bgm[0].flags & 2) {
        D_00347d50 = 0;
        SOUND__bgmPlay(0, 0x3000, 0x3000, 0, 0, 0);
        bgm_slot_set_volume(0, 0x3000);
        return;
    }
    if (bgm_slot_get_volume(0) != 0x3000) {
        if (D_00347d30_bgm[0].f0 == 0) return;
        if (get_global_byte_36de29()) {
            s32 v = bgm_slot_get_volume(0);
            if (ssl_bgm_play_pending_count(0)) {
                W1618_bgmFade(0, v, 20);
            } else {
                SOUND__bgmPlay(0, 0, 0x3000, 20, 1, 0);
                v = 0x3000;
                D_00347d50 = 0;
            }
            bgm_slot_set_volume(0, v);
        } else if (bgm_slot_get_volume(0) == 0) {
            D_00347d50 = 0;
            SOUND__bgmPlay(0, 0x3000, 0x3000, 0, 0, 0);
            bgm_slot_set_volume(0, 0x3000);
        } else {
            W1618_bgmFade(0, 0x3000, 20);
            bgm_slot_set_volume(0, 0x3000);
        }
        dk__BGM__fadeOutPending();
    } else {
        if (D_00347d40 == 0) return;
        if (ssl_bgm_play_pending_count(1)) return;
        if (D_00347d30_bgm[0].f0 == 0) return;
        if (ssl_bgm_play_pending_count(0)) return;
        D_00347d50 = 0;
        SOUND__bgmPlay(0, 0, 0x3000, 20, 1, 0);
        bgm_slot_set_volume(0, 0x3000);
        dk__BGM__fadeOutPending();
    }
}

void func_00137250(TASK*);
void dk__BGM__areaStart() { FIELD_CreateTask(1, 300000, func_00137250); }

void dk__BGM__typeHold(Pair36fd0*);
void dk__BGM__typeChange(Pair36fd0*);

// Sets up area BGM on area entry: gets the area's BGM ids and either keeps the
// current music or changes type.
void dk__BGM__areaInit(void) {
    Half36fd0* v = (Half36fd0*)ys_area_bgm_get();
    union { u32 w[2]; u16 h; } s;
    Flag36fd0* f;
    s32 i;
    u32 (*w)[2];
    s.w[0] = v->h[0];
    s.w[1] = v->h[1];
    f = D_00347d30_flg;
    w = &s.w;
    i = 1;
    do {
        f->f0 = 0;
        f->f1 = 0;
        f++;
    } while (--i >= 0);
    if ((*w)[0] == s.w[1]) dk__BGM__typeHold((Pair36fd0*)&s);
    else dk__BGM__typeChange((Pair36fd0*)&s);
}

// Push the two requested numbers to the slots when they changed.
void dk__BGM__typeHold(Pair36fd0* arg) {
    s32* nums = (s32*)arg;
    if (ssl_bgm_play_pending_count(1) != 0) {
        SOUND__bgmFadeOut(0xF0, 1);
    }
    D_00347d54 = 0;
    PadState* d = D_00347d30_pad;
    s32 i = 0;
    s32* p = nums;
    PadState* e = d;
    do {
        s32 v = *p;
        s32 ne = e->a != v;
        if (ne || (e->b != v)) {
            e->a = v;
            SOUND__bgmFadeOut(0xF0, i);
            if (i == 0) {
                if (*nums != 0) {
                    d->f |= 2;
                    if (d->b != *nums || d->b != sound_global_pair_get_second()) {
                        d->b = *nums;
                        d->f |= 1;
                    }
                } else {
                    bgm_slot_set_volume(0, 0);
                }
            }
        }
        i++;
        p++;
        e++;
    } while (i < 2);
    D_00347d44 = 0;
}

// Switches between BGM types (e.g. field and battle music): fades out the old
// one and sets slot volumes for the new one.
void dk__BGM__typeChange(Pair36fd0* arg) {
    u32* in = (u32*)arg;
    P137180* p;
    s32 i;
    u32 v;
    u32 f;
    v = 1;
    D_00347d54 = v;
    p = D_00347d30_req;
    for (i = 0; i < 2; i++, in++, p++) {
        v = *in;
        if ((p->cur == v) && (p->prev == v)) {
            continue;
        }
        p->cur = v;
        SOUND__bgmFadeOut(240, i);
        if ((*in) != 0) {
            f = p->flags;
            p->flags = f | 2;
            if (p->prev != (*in)) {
                p->prev = *in;
                p->flags = f | 3;
            }
        } else {
            bgm_slot_set_volume(i, 0);
        }
    }
}

void dk__BGM__checkFieldBgm(void);
void dk__BGM__fadeToField(void);

// Field task: switch between the field and battle music when the battle mode changes.
void func_00137250(TASK*) {
    if (D_00347d54 == 0) return;
    s32 b = YS_STATUS_IsBattleMode();
    if (D_00347d55 == b) return;
    if (b == 1) {
        if (D_00347d50 == 0) dk__BGM__checkFieldBgm();
    } else {
        if (D_00347d50 == 1) dk__BGM__fadeToField();
    }
    D_00347d55 = b;
}

// Music: switches from field music to battle music.
void dk__BGM__checkFieldBgm(void) {
    D_00347d50 = 1;
    if (D_00347d30_w != 0) {
        SOUND__bgmFadeOut(960, 0);
    }
    if (D_00347d40 != 0) {
        SOUND__bgmPlay(1, 0, 12288, 240, 0, 240);
        return;
    }
}

// Music: switches from battle music back to field music.
void dk__BGM__fadeToField(void) {
    D_00347d50 = 0;
    if (D_00347d40 != 0) {
        SOUND__bgmFadeOut(720, 1);
    }
    if (D_00347d30_w != 0) {
        SOUND__bgmPlay(0, 0, 12288, 480, 1, 240);
        return;
    }
}

// Music on game over: remembers the current music, fades it out and stops the area sounds.
void dk__BGM__GameOver(void) {
    D_00347d55 = 0;
    D_00347d56 = D_00347d54;
    D_00347d54 = 0;
    func_002ba848(960);
    dk__BGSE__terminate();
}

// Resumes the field music: restores the saved slot state, replays slot 0 at volume 12288 with slot
// 1 muted when D_00347d30_w is set, then restarts the background sound effects.
void dk__BGM__Continue(void) {
    D_00347d54 = D_00347d56;
    D_00347d50 = 0;
    D_00347d55 = 0;
    if (D_00347d30_w != 0) {
        SOUND__bgmPlay(0, 12288, 12288, 0, 0, 0);
        bgm_slot_set_volume(0, 12288);
        bgm_slot_set_volume(1, 0);
    }
    BGSE_clearOff();
    dk__BGSE__playBackGroundSe();
}
}
