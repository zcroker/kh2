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

ryj::PAX D_0034c6f0 asm("D_0034c6f0");
u8 D_0034c70c asm("D_0034c70c");  // the PAX holds the map's effects
u8 D_0034c70d asm("D_0034c70d");
u64 D_0034c710 asm("D_0034c710");  // visible groups, one bit each

extern "C" {
void ryj__PAX__start_group(void*, s32, s32, s32, s32, s32);
void dk__ObjEntry__hide(u32);
void ryj__PAX__kill_group(void*, u32);
void dk__ObjEntry__show(u32);
u8* ryj__PAX__each_group(void*, s32, u8*);
s32 func_001dc9e0(u8*) asm("_ZN3ryj6EFFECT9is_activeEv");
void set_flag_bit21(u8*, s32);
void func_001431c0(void);
void func_001431d0(void);
void func_00161228(void);
void func_00161238(void);
void func_00143248(void);
void func_00143228(void);
void dk__BgObj__showGroup(s32);
void dk__BgObj__hideGroup(s32) asm("_Z20dk__BgObj__hideGroupjjjj");
void func_001dcc48(u8*) asm("_ZN3ryj6EFFECT13reset_no_drawEv");
void func_001dcc30(u8*) asm("_ZN3ryj6EFFECT11set_no_drawEv");
u32 dk__Octree__showSky(u32);
u32 func_00143208(u32);

u8 func_0015f268(void) { return D_0034c70d; }
void dk__Map__changeColorDisable(void) { D_0034c70d = 1; }
void func_0015f288(void) { D_0034c70d = 0; }

void func_0015f298(void)
{
    u8* o = 0;
    func_001431c0();
    func_00161228();
    if (D_0034c70c != 1) return;
    for (s32 i = 0; i < 64; i++) {
        while ((o = ryj__PAX__each_group(&D_0034c6f0, i, o))) {
            if (func_001dc9e0(o)) set_flag_bit21(o, 0);
        }
    }
}

void func_0015f340(void)
{
    u8* o = 0;
    func_001431d0();
    func_00161238();
    if (D_0034c70c != 1) return;
    for (s32 i = 0; i < 64; i++) {
        while ((o = ryj__PAX__each_group(&D_0034c6f0, i, o))) {
            if (func_001dc9e0(o)) set_flag_bit21(o, 1);
        }
    }
}

void func_0015f3e8(void)
{
    func_00143248();
    for (s32 i = 0; i < 64; i++) {
        u64 bit = (u64)1 << i;
        if (!(D_0034c710 & bit)) continue;
        dk__ObjEntry__show(i);
        if (D_0034c70c == 1) ryj__PAX__start_group(&D_0034c6f0, i, 1, 2, 0, 0);
    }
}

void dk__Map__hideAll(void)
{
    func_00143228();
    for (s32 i = 0; i < 64; i++) {
        u64 bit = (u64)1 << i;
        if (!(D_0034c710 & bit)) continue;
        dk__ObjEntry__hide(i);
        if (D_0034c70c == 1) ryj__PAX__kill_group(&D_0034c6f0, i);
    }
}

void dk__Map__drawAll(void)
{
    s32 i;
    u64 one = 1;
    u8* p;
    func_00143248();
    for (i = 0; i < 64; i++) {
        if ((D_0034c710 & (one << i)) != 0) dk__BgObj__showGroup(i);
    }
    p = 0;
    if (D_0034c70c == 1) {
        s32 j;
        for (j = 0; j < 64; j++) {
            while ((p = ryj__PAX__each_group(&D_0034c6f0, j, p)) != 0) {
                if (func_001dc9e0(p)) func_001dcc48(p);
            }
        }
    }
}

void dk__Map__noDrawAll(void)
{
    s32 i;
    u64 one = 1;
    u8* p;
    func_00143228();
    for (i = 0; i < 64; i++) {
        if ((D_0034c710 & (one << i)) != 0) dk__BgObj__hideGroup(i);
    }
    p = 0;
    if (D_0034c70c == 1) {
        s32 j;
        for (j = 0; j < 64; j++) {
            while ((p = ryj__PAX__each_group(&D_0034c6f0, j, p)) != 0) {
                if (func_001dc9e0(p)) func_001dcc30(p);
            }
        }
    }
}

u32 dk__Map__showSky(u32 a) { return dk__Octree__showSky(a); }
u32 dk__Map__hideSky(u32 a) { return func_00143208(a); }

u8 dk__Map__isOnGroup(u32 g) { return (D_0034c710 >> g) & 1; }
}
