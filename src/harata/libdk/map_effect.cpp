/*
 * System overview: map effects, sky and group visibility (last part of dk::Map).
 * What it does in the game: runs the map's own effect set (a ryj::PAX loaded with the map) and
 * shows, hides or recolours parts of the map by group, including hiding and showing the sky.
 * Key functions: dk__Map__drawAll/noDrawAll/hideAll, showSky/hideSky, isOnGroup,
 * changeColorEnable/changeColorDisable/isChangeColorDisable, clearFlag140.
 * Globals: dk_map_pax, dk_map_pax_exist, dk_map_group_mask.
 * Connections: dk::Octree (sky and visibility flags), dk::BgObj (show/hide group),
 * dk::ObjEntry, ryj::PAX and ryj::EFFECT. The first part of dk::Map is map.cpp.
 */
#include "../../common/types.h"

// dk::Map, last part (0x15f268-0x15f7f0): the map's effect set (a ryj::PAX built by the static
// init), effect show/hide/colour over the visible groups. map.cpp has the first part.

namespace ryj {
    class PAX {
    public:
        PAX();
        ~PAX();
        u32 w[7];
    };
}  // namespace ryj

ryj::PAX dk_map_pax asm("dk_map_pax");
u8 dk_map_pax_exist asm("dk_map_pax_exist");  // the PAX holds the map's effects
u8 D_0034c70d asm("D_0034c70d");
u64 dk_map_group_mask asm("dk_map_group_mask");  // visible groups, one bit each

extern "C" {
void ryj__PAX__start_group(void*, s32, s32, s32, s32, s32);
void dk__ObjEntry__hide(u32);
void ryj__PAX__kill_group(void*, u32);
void dk__ObjEntry__show(u32);
u8* ryj__PAX__each_group(void*, s32, u8*);
s32 func_001dc9e0(u8*) asm("_ZN3ryj6EFFECT9is_activeEv");
void set_flag_bit21(u8*, s32);
void dk__Octree__clearFlag140(void);
void dk__Octree__setFlag140(void);
void bgobj_global_flag_clear(void);
void bgobj_global_flag_set(void);
void dk__Octree__releaseHideSky(void);
void dk__Octree__forceHideSky(void);
void dk__BgObj__showGroup(s32);
void dk__BgObj__hideGroup(s32) asm("_Z20dk__BgObj__hideGroupjjjj");
void func_001dcc48(u8*) asm("_ZN3ryj6EFFECT13reset_no_drawEv");
void func_001dcc30(u8*) asm("_ZN3ryj6EFFECT11set_no_drawEv");
u32 dk__Octree__showSky(u32);
u32 dk__Octree__hideSky(u32);

u8 dk__Map__isChangeColorDisable(void) { return D_0034c70d; }
void dk__Map__changeColorDisable(void) { D_0034c70d = 1; }
void dk__Map__changeColorEnable(void) { D_0034c70d = 0; }

// Clears the draw flag on the map octree, background objects and every map effect group.
void dk__Map__clearFlag140(void)
{
    u8* o = 0;
    dk__Octree__clearFlag140();
    bgobj_global_flag_clear();
    if (dk_map_pax_exist != 1) return;
    for (s32 i = 0; i < 64; i++) {
        while ((o = ryj__PAX__each_group(&dk_map_pax, i, o))) {
            if (func_001dc9e0(o)) set_flag_bit21(o, 0);
        }
    }
}

// Sets a draw flag on the map octree, background objects and every map effect group.
void func_0015f340(void)
{
    u8* o = 0;
    dk__Octree__setFlag140();
    bgobj_global_flag_set();
    if (dk_map_pax_exist != 1) return;
    for (s32 i = 0; i < 64; i++) {
        while ((o = ryj__PAX__each_group(&dk_map_pax, i, o))) {
            if (func_001dc9e0(o)) set_flag_bit21(o, 1);
        }
    }
}

// Shows all map groups and the sky again, and restarts their map effects.
void func_0015f3e8(void)
{
    dk__Octree__releaseHideSky();
    for (s32 i = 0; i < 64; i++) {
        u64 bit = (u64)1 << i;
        if (!(dk_map_group_mask & bit)) continue;
        dk__ObjEntry__show(i);
        if (dk_map_pax_exist == 1) ryj__PAX__start_group(&dk_map_pax, i, 1, 2, 0, 0);
    }
}

// Hides all map groups and the sky, and stops their map effects.
void dk__Map__hideAll(void)
{
    dk__Octree__forceHideSky();
    for (s32 i = 0; i < 64; i++) {
        u64 bit = (u64)1 << i;
        if (!(dk_map_group_mask & bit)) continue;
        dk__ObjEntry__hide(i);
        if (dk_map_pax_exist == 1) ryj__PAX__kill_group(&dk_map_pax, i);
    }
}

// Shows the whole map again: releases the sky hide, shows background object
// groups and map effect groups.
void dk__Map__drawAll(void)
{
    s32 i;
    u64 one = 1;
    u8* p;
    dk__Octree__releaseHideSky();
    for (i = 0; i < 64; i++) {
        if ((dk_map_group_mask & (one << i)) != 0) dk__BgObj__showGroup(i);
    }
    p = 0;
    if (dk_map_pax_exist == 1) {
        s32 j;
        for (j = 0; j < 64; j++) {
            while ((p = ryj__PAX__each_group(&dk_map_pax, j, p)) != 0) {
                if (func_001dc9e0(p)) func_001dcc48(p);
            }
        }
    }
}

// Hides the whole map: forces the sky hidden, hides all background object groups
// and the map effect groups.
void dk__Map__noDrawAll(void)
{
    s32 i;
    u64 one = 1;
    u8* p;
    dk__Octree__forceHideSky();
    for (i = 0; i < 64; i++) {
        if ((dk_map_group_mask & (one << i)) != 0) dk__BgObj__hideGroup(i);
    }
    p = 0;
    if (dk_map_pax_exist == 1) {
        s32 j;
        for (j = 0; j < 64; j++) {
            while ((p = ryj__PAX__each_group(&dk_map_pax, j, p)) != 0) {
                if (func_001dc9e0(p)) func_001dcc30(p);
            }
        }
    }
}

u32 dk__Map__showSky(u32 a) { return dk__Octree__showSky(a); }
u32 dk__Map__hideSky(u32 a) { return dk__Octree__hideSky(a); }

u8 dk__Map__isOnGroup(u32 g) { return (dk_map_group_mask >> g) & 1; }
}
