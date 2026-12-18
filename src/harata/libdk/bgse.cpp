/*
 * System overview: area sound effects and background (ambient) sound.
 * What it does in the game: when an area loads, reads the sound-effect banks and wave data it
 * needs and starts its looping background sound (wind, water, crowds and so on); a bank is only
 * reloaded when the new area names a different one. Clears and stops it all on field exit.
 * Main class: dk::BGSE. Key functions: dk__BGSE__init/terminate, fieldInit/fieldExit, areaRead,
 * loadAreaSe, loadWave, readFileThread, playBackGroundSe, getBackGroundSeBank, clearOn/clearOff,
 * clearIfRequested, resetBankIds.
 * Globals: the area's sound record (get_global_1c9408c) and the last loaded record.
 * Connections: SOUND (setSe, createBgLoopSe, reverb, bgSeClear), YS::FILE and YS::CACHE_BUFF for
 * loading, area_current. Started by the area change in src/common/area.cpp; music is in bgm.cpp.
 */
// dk::BGSE (0x1363a0-0x136a98): the map's sound-effect banks and its background sound.
// The map's sound record (get_global_1c9408c) names the banks; the last loaded record is kept so that
// a bank is only reloaded when it changed.
#include "../../common/types.h"

struct SeInfo { s16 f0, f2, f4, f6, f8, f10; s16 r[6]; };

extern "C" {
SeInfo* get_global_1c9408c(...);
u32 sound_get_seb_filename(s32);
u32 sound_get_wave_filename(s32);
void sound_set_se_impl(u32, u32, u32, u32, u32, s32*, u32, u32);
void SOUND__setSe(u32, u32, u32, u32, u32, u32, u32);
void transfer_request_ch10(u32, u32);
void sound_wait_transfer(u32);
void SslSetReverbDepth(s32);
void SOUND__worldInit(void);
void SOUND__bgSeClear(void);
u32 SOUND__createBgLoopSe(u32, u32);
void YS__FILE__ReadBack(u32, u32, u32, u32);
s32 YS__CACHE_BUFF__IsFlushing(void);
void* YS__CACHE_BUFF__FixAlloc(u32);
}
void SOUND_setReverb(s32) asm("_ZN5SOUND9setReverbEi");
void TaskYield(u32, u32) asm("func_00102448");
u32 YS_FILE_GetSize(const char*) asm("_ZN2YS4FILE7GetSizeEPKc");
void YS_CACHE_BUFF_FixFree(void*) asm("_ZN2YS10CACHE_BUFF7FixFreeEPv");
void StopBgSeHandle(u32, u32) asm("SOUND__destroySe");

extern "C" {
extern u8 area_current;
s32 dk_bgse_loaded_area = -1;
s32 dk_bgse_back_ground_se_handle = -1;
u8 dk_bgse_clear_request;
static SeInfo dk_bgse_loaded_info;
static s32 dk_bgse_back_ground_se_bank;
}

namespace dk {
class BGSE {
public:
    static u32 alloc(char* name, u32& size);
    static void free(void* p);
    static void clearOff();
};
}

extern "C" {
void dk__BGSE__readFileThread(u32 p, u32 a, u32 b);
void dk_bgse_stop_current(void);
u32 se_make_id(s32 a, s32 b);
void dk__BGSE__resetBankIds(void);
void dk__BGSE__fieldInit(void);
void dk__BGSE__clearOn(void);
void dk__BGSE__clearIfRequested(void);

// Loads the two banks of the record (f6, f4) unless they are the current ones.
void dk__BGSE__loadAreaSe(u32 p) {
    u32 sz[2];
    SeInfo* se_info = get_global_1c9408c(p);
    if (se_info->f6 == dk_bgse_loaded_info.f6 && se_info->f4 == dk_bgse_loaded_info.f4) return;
    if (se_info->f6 == -1) return;
    if (se_info->f4 == -1) return;
    u32 h0 = sound_get_seb_filename(se_info->f6);
    u32 d0 = dk::BGSE::alloc((char*)h0, sz[0]);
    dk__BGSE__readFileThread(p, h0, d0);
    u32 h1 = sound_get_wave_filename(se_info->f4);
    u32 d1 = dk::BGSE::alloc((char*)h1, sz[1]);
    dk__BGSE__readFileThread(p, h1, d1);
    sound_set_se_impl(20, d0, sz[0], d1, sz[1], &dk_bgse_back_ground_se_bank, 0, 0);
    sound_wait_transfer(p);
    dk::BGSE::free((void*)d1);
    dk::BGSE::free((void*)d0);
}

// Loads a sound effect bank file for an area and sends it to sound slot `slot`.
void func_001364b8(u32 p, s32 id, u32 slot) {
    u32 size;
    u32 h = sound_get_seb_filename(id);
    u32 d = dk::BGSE::alloc((char*)h, size);
    if (size != 0) {
        dk__BGSE__readFileThread(p, h, d);
        SOUND__setSe(slot, d, size, 0, 0, 0, 0);
        sound_wait_transfer(p);
    }
    dk::BGSE::free((void*)d);
}

// Loads the wave data for background sound effects: reads the wave file on the
// file thread, transfers it to sound memory and frees the buffer.
void dk__BGSE__loadWave(u32 self) {
    SeInfo* se_info = get_global_1c9408c(self);
    if (se_info->r[0] != dk_bgse_loaded_info.r[0]) {
        u32 a = sound_get_wave_filename(se_info->r[0]);
        u32 n;
        u32 b = dk::BGSE::alloc((char*)a, n);
        if (n) {
            dk__BGSE__readFileThread(self, a, b);
            transfer_request_ch10(b, n);
            sound_wait_transfer(self);
        }
        dk::BGSE::free((void*)b);
    }
    if (se_info->r[1] != -1 && se_info->r[1] != dk_bgse_loaded_info.r[1]) func_001364b8(self, se_info->r[1], 10);
    if (se_info->r[2] != -1 && se_info->r[2] != dk_bgse_loaded_info.r[2]) func_001364b8(self, se_info->r[2], 11);
    if (se_info->r[3] != -1 && se_info->r[3] != dk_bgse_loaded_info.r[3]) func_001364b8(self, se_info->r[3], 12);
    if (se_info->r[4] != -1 && se_info->r[4] != dk_bgse_loaded_info.r[4]) func_001364b8(self, se_info->r[4], 13);
    if (se_info->r[5] != -1 && se_info->r[5] != dk_bgse_loaded_info.r[5]) func_001364b8(self, se_info->r[5], 14);
}

// Area sound load: sets reverb from the area sound info, and on a new area resets the
// field banks and world sound, then loads the area sound effects and wave data.
void dk__BGSE__areaRead(u32 a) {
    SeInfo* se_info = get_global_1c9408c(a);
    if (!se_info) return;
    if (se_info->f0 == -1) SslSetReverbDepth(20);
    else SslSetReverbDepth(se_info->f0);
    SOUND_setReverb(se_info->f2);
    if (area_current != dk_bgse_loaded_area) {
        dk__BGSE__resetBankIds();
        dk__BGSE__fieldInit();
        dk_bgse_loaded_area = area_current;
        SOUND__worldInit();
    }
    dk__BGSE__clearIfRequested();
    dk__BGSE__loadAreaSe(a);
    dk__BGSE__loadWave(a);
}

u32 se_make_id(s32 a, s32 b) { return a * 1000 + b; }
}

// Gets the size of a sound bank file and takes a fixed cache buffer big enough for it.
u32 dk::BGSE::alloc(char* name, u32& size) {
    u32 n = YS_FILE_GetSize(name);
    size = n;
    return (u32)YS__CACHE_BUFF__FixAlloc((n + 2047) & ~2047);
}

void dk::BGSE::free(void* p) { YS_CACHE_BUFF_FixFree(p); }

extern "C" {
void dk__BGSE__readFileThread(u32 p, u32 a, u32 b) {
    YS__FILE__ReadBack(a, b, 0, 0);
    while (YS__CACHE_BUFF__IsFlushing()) TaskYield(p, 0);
}

void dk_bgse_stop_current(void) {
    if (dk_bgse_back_ground_se_handle != -1) StopBgSeHandle(dk_bgse_back_ground_se_handle, 480);
}

// Starts the map's background sound (f6, f8) when the map changed; keeps the record.
void dk__BGSE__playBackGroundSe(void) {
    u64 unused[2];
    SeInfo* p = get_global_1c9408c();
    if (!p) return;
    if (p->f8 == -1) dk_bgse_stop_current();
    else if (p->f8 == dk_bgse_loaded_info.f8 && p->f4 == dk_bgse_loaded_info.f4 && p->f6 == dk_bgse_loaded_info.f6) {}
    else {
        dk_bgse_stop_current();
        dk_bgse_back_ground_se_handle = SOUND__createBgLoopSe(se_make_id(p->f6, p->f8), dk_bgse_back_ground_se_bank);
    }
    dk_bgse_loaded_info = *p;
}

s32 dk__BGSE__getBackGroundSeBank(void) { return dk_bgse_back_ground_se_bank; }

// Area sound effect init: resets the bank ids, field data and loaded info, and turns
// area sounds off.
void dk__BGSE__init(void) {
    dk__BGSE__resetBankIds();
    dk__BGSE__fieldInit();
    dk_bgse_back_ground_se_bank = -1;
    dk_bgse_loaded_info.f2 = -1;
    dk_bgse_loaded_info.f0 = -1;
    dk_bgse_back_ground_se_handle = -1;
    dk_bgse_loaded_area = -1;
    dk::BGSE::clearOff();
}

void dk__BGSE__fieldExit(void) { dk_bgse_stop_current(); }

// Clears the loaded sound bank ids.
void dk__BGSE__resetBankIds(void) {
    dk_bgse_loaded_info.f10 = -1;
    dk_bgse_loaded_info.f8 = -1;
    dk_bgse_loaded_info.f6 = -1;
    dk_bgse_loaded_info.f4 = -1;
}

// Clears the loaded background sound info for a field.
void dk__BGSE__fieldInit(void) {
    dk_bgse_loaded_info.r[5] = -1;
    dk_bgse_loaded_info.r[4] = -1;
    dk_bgse_loaded_info.r[3] = -1;
    dk_bgse_loaded_info.r[2] = -1;
    dk_bgse_loaded_info.r[1] = -1;
    dk_bgse_loaded_info.r[0] = -1;
}

// Shuts down the area sound effects: stops them and clears the bank ids.
void dk__BGSE__terminate(void) {
    dk_bgse_stop_current();
    dk__BGSE__resetBankIds();
    dk__BGSE__clearOn();
}

void dk__BGSE__clearOn(void) { dk_bgse_clear_request = 1; }
}

void dk::BGSE::clearOff() { dk_bgse_clear_request = 0; }

extern "C" void dk__BGSE__clearIfRequested(void) {
    if (dk_bgse_clear_request != 1) return;
    SOUND__bgSeClear();
    dk::BGSE::clearOff();
}
