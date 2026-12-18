/*
 * System overview: the area map file.
 * What it does in the game: builds the map file name for the current area, reads the file
 * through the cache buffer, and hands out its parts: map model and textures, background object
 * models/motions/textures, collision (occ/och/ocl/ocd), lights, effects (pax), radar, monsters.
 * Main class: dk::MapFile (init, exit, clear, buildMapFileName, setAreaName, setMapFile,
 * readRequest, and the getXxxAddress accessors such as getMapModelAddress, getBgObjModelAddress,
 * getOccAddress, getPointLightAddress, getRadarAddress, getPaxAddress).
 * Connections: YS::CACHE_BUFF (alloc, free, read request), bar_find_named/bar_find_nth,
 * area_current. Used by dk::Area (area.cpp), dk::Map (map.cpp) and dk::BgObj (bgobj.cpp).
 */
#include "mapfile.hpp"

// dk::MapFile (0x1491a8-0x149be8): builds the map file name for an area, reads the file through
// the cache buffer, and finds its entries.

struct BAR_ENT { u8 pad[8]; u32 data; };

extern "C" {
extern AREA area_current;          // the current area
extern const char* region_data_language;   // the voice language ("jp", "us", ...)
const char* func_00105140(const AREA*, s32);  // AREA::GetName
void sprintf(char*, const char*, ...);  // sprintf
u32 func_002ff3fc(const char*);              // strlen
void strcpy(char*, const char*);      // strcpy
s32 bar_count_type(u32, s32);
void YS__BINARC__get_file_num(u32, s32*, s32, u32);
BAR_ENT* bar_find_nth(u32, s32, s32);
BAR_ENT* bar_find_named(u32, s32, u32, s32);
}
u32 CacheBuffAlloc(const char*, s32) asm("_ZN2YS10CACHE_BUFF5AllocEPKci");
void CacheBuffReadRequest(const char*, s32, s32) asm("func_00170518");
void CacheBuffFree(u32) asm("func_00170950");

static inline u32 Tag(const char* s) { return s[0] | s[1] << 8 | s[2] << 16 | s[3] << 24; }
static inline BAR_ENT* GetEnt(u32 bar, s32 t, const char* s, s32 i) { return bar_find_named(bar, t, Tag(s), i); }

namespace dk {

MapFile::MapFile() {
    clear();
}

// Resets the map file tables: clears the model, texture and motion set entries.
void MapFile::clear(void) {
    bar = 0;
    model = 0;
    tex = 0;
    ocd = 0;
    occ = 0;
    och = 0;
    ocl = 0;
    owa = 0;
    mon = 0;
    bop = 0;
    pointLight = 0;
    plx = 0;
    pax = 0;
    mcl = 0;
    f104 = 0;
    nSk0 = 0;
    nSk1 = 0;
    nBob = 0;
    nRadar = 0;
    name[0] = 0;
    for (s32 i = 0; i < 96; i++) {
        bgObj[i].model = 0;
        bgObj[i].tex = 0;
        bgObj[i].motionSet = 0;
    }
    for (s32 i = 0; i < 4; i++) radar[i] = 0;
}

u32 MapFile::getMapBarAddress(void) { return bar; }
u32 MapFile::getMapModelAddress(void) { return model; }
u32 MapFile::getMapTexAddress(void) { return tex; }
u32 MapFile::getOcdAddress(void) { return ocd; }
u32 MapFile::getOccAddress(void) { return occ; }
u32 MapFile::getOchAddress(void) { return och; }
u32 MapFile::getOclAddress(void) { return ocl; }
u32 MapFile::getOwaAddress(void) { return owa; }
u32 MapFile::getMonAddress(void) { return mon; }
u32 MapFile::getBopAddress(void) { return bop; }
u32 MapFile::getPointLightAddress(void) { return pointLight; }
u32 MapFile::getPlxAddress(void) { return plx; }
u32 MapFile::getPaxAddress(void) { return pax; }
u32 MapFile::getRadarAddress(s32 i) { return radar[i]; }
u32 MapFile::getMclAddress(void) { return mcl; }
u32 MapFile::get104(void) { return f104; }
s32 MapFile::getBgObjModelAddress(s32 i) { return bgObj[i].model; }
u32 MapFile::getBgObjTexAddress(s32 i) { return bgObj[i].tex; }
u32 MapFile::getBgObjMotionSetAddress(s32 i) { return bgObj[i].motionSet; }

void MapFile::setAreaName(char* buf) {
    buildMapFileName(&area_current, buf);
}

void MapFile::buildMapFileName(const AREA* area, char* buf) {
    sprintf(buf, "map/%s/%s.map", region_data_language, func_00105140(area, 0));
    func_002ff3fc(buf);
}

void MapFile::setMapFile(void) {
    if (!name[0]) setAreaName(name);
}

void MapFile::setMapFile(const char* s) {
    func_002ff3fc(s);
    strcpy(name, s);
}

void MapFile::readRequest(void) {
    CacheBuffReadRequest(name, 1070, 0);
}

// Reads the MAP/SK0/SK1/BOB entries and the other typed entries and the radar list.
void MapFile::init(void) {
    char map[4] = "MAP";
    char sk0[4] = "SK0";
    char sk1[4] = "SK1";
    char bob[4] = "BOB";
    u32 buf = CacheBuffAlloc(name, -1);
    clear();
    bar = buf;
    bar_find_named(buf, 4, Tag(map), 0);
    GetEnt(bar, 4, map, 0);
    model = GetEnt(bar, 4, map, 0)->data;
    if (GetEnt(bar, 7, map, 0)) tex = GetEnt(bar, 7, map, 0)->data;
    bar_find_nth(bar, 5, 0);
    bar_find_nth(bar, 5, 0);
    ocd = bar_find_nth(bar, 5, 0)->data;
    if (bar_find_nth(bar, 6, 0)) occ = bar_find_nth(bar, 6, 0)->data;
    if (bar_find_nth(bar, 11, 0)) och = bar_find_nth(bar, 11, 0)->data;
    YS__BINARC__get_file_num(bar, &nBob, 4, Tag(bob));
    YS__BINARC__get_file_num(bar, &nSk0, 4, Tag(sk0));
    YS__BINARC__get_file_num(bar, &nSk1, 4, Tag(sk1));
    s32 n = 0;
    s32 i;
    s32 j;
    for (i = 0; i < nSk0; i++, n++) {
        bgObj[n].model = GetEnt(bar, 4, sk0, 0)->data;
        bgObj[n].tex = GetEnt(bar, 7, sk0, 0)->data;
    }
    for (i = 0; i < nSk1; i++, n++) {
        bgObj[n].model = GetEnt(bar, 4, sk1, 0)->data;
        bgObj[n].tex = GetEnt(bar, 7, sk1, 0)->data;
    }
    for (j = 0; j < nBob; j++, n++) {
        bgObj[n].model = GetEnt(bar, 4, bob, j)->data;
        if (GetEnt(bar, 7, bob, j)) bgObj[n].tex = GetEnt(bar, 7, bob, j)->data;
        if (GetEnt(bar, 30, bob, j)) bgObj[n].motionSet = GetEnt(bar, 30, bob, j)->data;
    }
    if (bar_find_nth(bar, 14, 0)) plx = bar_find_nth(bar, 14, 0)->data;
    if (bar_find_nth(bar, 15, 0)) ocl = bar_find_nth(bar, 15, 0)->data;
    if (bar_find_nth(bar, 19, 0)) owa = bar_find_nth(bar, 19, 0)->data;
    if (bar_find_nth(bar, 39, 0)) mon = bar_find_nth(bar, 39, 0)->data;
    if (bar_find_nth(bar, 18, 0)) pax = bar_find_nth(bar, 18, 0)->data;
    if (bar_find_nth(bar, 21, 0)) bop = bar_find_nth(bar, 21, 0)->data;
    if (bar_find_nth(bar, 27, 0)) pointLight = bar_find_nth(bar, 27, 0)->data;
    if (bar_find_nth(bar, 24, 0)) mcl = bar_find_nth(bar, 24, 0)->data;
    if (bar_find_nth(bar, 25, 0)) f104 = bar_find_nth(bar, 25, 0)->data;
    nRadar = bar_count_type(bar, 10);
    for (s32 t = 0; t < nRadar; t++) radar[t] = bar_find_nth(bar, 10, t)->data;
}

void MapFile::exit(void) {
    CacheBuffFree(bar);
}

}  // namespace dk
