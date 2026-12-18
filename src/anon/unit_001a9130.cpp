/*
 * System overview: drawing message text (YS::MESSAGEDRAW) plus object data and save flag helpers.
 * What it does in the game: lays out and draws dialogue text in a window: font size, line space,
 * alignment, pages, italic letters and space widths; checks if the window is open.
 * Main functions: YS::MESSAGEDRAW (Draw, draw_line, draw_letter, AlignDrawPos, set_window,
 * set_font_size, set_line_space, set_page), YS::FONT width helpers and italic packets,
 * YS::MESSAGE style and page size, YS::OBJDATA (set, clear, reset, start_model_effect) and
 * YS::SAVEFLAG Set/Check.
 * Connections: part of the YS file 0x1a8618-0x1abad8; windows in yasui/libys/window_obj.h.
 */
// Linked unit 0x1a9130-0x1aa980 (YS file 0x1a8618-0x1abad8, part).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"
#include "unit_001a9130_structs.hpp"

#ifndef QCOPY
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#endif

// 001a9130 (from src/anon/tiny.cpp)
namespace n001a9130 {
extern u32 ys_area_bgm asm("ys_area_bgm");
u32 ys_area_bgm_get(u32 a0, u32 a1, u32 a2, u32 a3) asm("ys_area_bgm_get");
u32 ys_area_bgm_get(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&ys_area_bgm;
}
} // n001a9130

// 001a9140 (from src/anon/tiny_auto80_solver.cpp)
namespace n001a9140 {
extern u8 save_data asm("save_data");
// Stores (value - 1) as a byte in the save data table at offset 9196 plus the given index.
void save_set_world_bgm_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("save_set_world_bgm_index");
void save_set_world_bgm_index(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r15;
    r15 = (u32)&save_data;
    r5 = (u32)((s32)r5 + (-1));    r4 = (u32)(r4 + r15);
    r4 = (u32)((s32)r4 + (9184));
    *(u8*)((u32)r4 + (s32)(12)) = (u8)r5;
}
} // n001a9140

// 001a9160 (from src/anon/batch_w1669.cpp)
namespace n001a9160 {
extern u32 saveflag_bits[] asm("saveflag_bits");
void YS__SAVEFLAG__Set(u32 n) asm("YS__SAVEFLAG__Set");
void YS__SAVEFLAG__Set(u32 n) {
    saveflag_bits[n >> 5] |= 1 << (n & 31);
}
} // n001a9160

// 001a9190 (from src/anon/tiny_auto80_solver.cpp)
namespace n001a9190 {
extern u8 saveflag_bits asm("saveflag_bits");
// Clears save flag bit `a0`.
void func_001a9190(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001a9190");
void func_001a9190(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 idx = a0 >> 5;
    u32 base = (u32)&saveflag_bits;
    idx <<= 2;
    idx += base;
    a0 &= 31;
    u32 mask = 1;
    u32 val = *(u32*)idx;
    mask <<= a0;
    mask = ~mask;
    val &= mask;
    *(u32*)idx = val;
}
} // n001a9190

// 001a91c8 (from src/anon/auto200_999.cpp, YS::SAVEFLAG::Check)
namespace n001a91c8 {
extern u8 saveflag_bits asm("saveflag_bits");
// Returns whether the given story save flag bit is set.
u32 SAVEFLAG_Check(u32 a0) asm("_ZN2YS8SAVEFLAG5CheckEj");
u32 SAVEFLAG_Check(u32 a0) {
    u32 idx = a0 >> 5;
    u32 *p = (u32 *)((u8 *)&saveflag_bits + (idx << 2));
    u32 bit = a0 & 31;
    u32 val = *p;
    u32 mask = 1u << bit;
    return (val & mask) != 0;
}
} // n001a91c8

// 001a91f8 (from src/anon/batch_w2.cpp)
namespace n001a91f8 {
// Clears an object data record: id (word 0) to -1 and words 1, 3, 4 and 5 to 0 (word 2 is left
// alone).
void YS__OBJDATA__clear(s32* p) asm("YS__OBJDATA__clear");
void YS__OBJDATA__clear(s32* p) {
    p[0] = -1;
    p[1] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
}
} // n001a91f8

// 001a9218 (from src/anon/auto80_199_queue.cpp)
namespace n001a9218 {
// Object data load: requests the model (MDLX) file, the APDX file for non-actor objects
// that need one, and the motion set (MSET) for non-actors, storing each cache handle in
// the record.
void YS__OBJDATA___set(u32* a0) asm("YS__OBJDATA___set");
void YS__OBJDATA___set(u32* a0) {
    u32 v0 = YS__OBJENTRY__make_mdlx_path(a0[2], 0);
    a0[3] = func_001708f8(v0, a0[0]);

    if (YS__OBJENTRY__IsActor(a0[1]) == 0) {
        if (YS__OBJENTRY__AllocFriendPriority(a0[1]) == 0) {
            u32 t7 = ((u8*)(a0[2]))[0x48];
            t7 = t7 ^ 1;
            t7 = t7 & 1;
            if (t7 != 0) {
                v0 = YS__OBJENTRY__make_apdx_path(a0[2], 0);
                a0[4] = func_001708f8(v0, a0[0]);
            }
        }
    }

    if (YS__OBJENTRY__IsActor(a0[1]) == 0) {
        v0 = YS__OBJENTRY__make_mset_path(a0[2], a0[1], 0);
        if (v0 != 0) {
            a0[5] = func_001708f8(v0, 0xffffffffU);
        }
    }
}
} // n001a9218

// 001a92d8 (from src/anon/perm_001a92d8.cpp)
namespace n001a92d8 {
typedef signed int s32;
void func_001a9350(void *, s32, s32) asm("func_001a9350");
s32 func_0016e920(s32) asm("func_0016e920");
s32 func_001a9758(s32, s32) asm("func_001a9758");
void func_00170e58(void) asm("func_00170e58");
void YS__OBJDATA___set(void *) asm("YS__OBJDATA___set");
typedef struct B1
{
  s32 a;
  s32 f4;
  s32 f8;
} B1;
// Sets object data `p` to character `a` (with variant `b`): looks up the character data
// and loads or links its model data.
void YS__OBJDATA__set(B1 *p, s32 a, s32 b) asm("YS__OBJDATA__set");
void YS__OBJDATA__set(B1 *p, s32 a, s32 b)
{
  s32 new_var;
  new_var = b;
  func_001a9350(p, a, b);
  if (0 == new_var)
  {
    b = func_0016e920(a);
  }
  if (!func_001a9758(a, b))
  {
    if (a || p)
    {
      func_00170e58();
    }
    else
    {
      func_00170e58();
    }
  }
  p->f4 = a;
  (*p).f8 = b;
  YS__OBJDATA___set(p);
}
} // n001a92d8

// 001a9350 (from src/anon/auto80_199_queue.cpp)
namespace n001a9350 {
// Frees an object data record's three loaded files (slots 3-5), then clears it.
void func_001a9350(u32* a0) asm("func_001a9350");
void func_001a9350(u32* a0) {
    u32 t7 = a0[3];
    if (t7 != 0) {
        func_00170950(t7);
    }

    t7 = a0[4];
    if (t7 != 0) {
        func_00170950(t7);
    }

    t7 = a0[5];
    if (t7 != 0) {
        func_00170950(t7);
    }

    YS__OBJDATA__clear(a0);
}
} // n001a9350

// 001a93b0 (from src/anon/batch_w18.cpp)
namespace n001a93b0 {
void func_001a9350(void*) asm("func_001a9350");
void YS__OBJDATA___set(void*) asm("YS__OBJDATA___set");
// Resets object data to a new value.
void YS__OBJDATA__reset(u32* p, u32 v) asm("YS__OBJDATA__reset");
void YS__OBJDATA__reset(u32* p, u32 v) {
    func_001a9350(p);
    *p = v;
    YS__OBJDATA___set(p);
}
} // n001a93b0

// 001a93e8 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a93e8 {
u32 bar_find_nth(...) asm("bar_find_nth");
// Returns the first message data (type 4) entry in the object's BAR file, or 0.
u32 func_001a93e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001a93e8");
u32 func_001a93e8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = (u32)((s32)0u + (4));
    r6 = 0u;
    r4 = ((U1a9ObjData*)r4)->bar_c;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = 0u;
    if (r2 != 0u) {
        r15 = ((U1a9BarEntry*)r2)->data;
    }
    r2 = r15;
    return r2;
}
} // n001a93e8

// 001a9420 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a9420 {
u32 bar_find_nth(...) asm("bar_find_nth");
// Returns the message data entry of type 7 in the object's BAR file, or 0.
u32 func_001a9420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001a9420");
u32 func_001a9420(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = (u32)((s32)0u + (7));
    r6 = 0u;
    r4 = ((U1a9ObjData*)r4)->bar_c;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = 0u;
    if (r2 != 0u) {
        r15 = ((U1a9BarEntry*)r2)->data;
    }
    r2 = r15;
    return r2;
}
} // n001a9420

// 001a9458 (from src/anon/batch_w78.cpp)
namespace n001a9458 {
struct W78Vec {
    f32 x, y, z, w;
    W78Vec& operator=(const W78Vec& o) {
        if (this != &o) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(this), "r"(&o) : "$8", "memory");
        return *this;
    }
} __attribute__((aligned(16)));
static inline void vsub(W78Vec* d, const W78Vec* a, const W78Vec* b) {
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(d), "r"(a), "r"(b) : "memory");
}
static inline W78Vec operator-(const W78Vec& a, const W78Vec& b) { W78Vec r; vsub(&r, &a, &b); return r; }
s32 get_flag_bit0(u32) asm("get_flag_bit0");
u8* func_001a97b8(u32, s32) asm("func_001a97b8");
u8* bar_find_nth(u8*, s32, s32) asm("bar_find_nth");
// Returns the data pointer of the motion file (entry 9) for slot `a`; if the object has
// 4 variants per slot it uses variant `b`, or the highest available one. Returns 0 if
// not found.
u32 YS__OBJDATA__get_kna(u8* o, s32 a, s32 b) asm("YS__OBJDATA__get_kna");
u32 YS__OBJDATA__get_kna(u8* o, s32 a, s32 b) {
    u8* r = 0;
    if (get_flag_bit0(((U1a9ObjData*)o)->bar_14)) {
        a *= 4;
        if (b >= 0) r = func_001a97b8(((U1a9ObjData*)o)->bar_14, a + b);
        if (!r) {
            for (b = 3; b >= 0; b--) {
                r = func_001a97b8(((U1a9ObjData*)o)->bar_14, a + b);
                if (r) break;
            }
        }
    } else {
        r = func_001a97b8(((U1a9ObjData*)o)->bar_14, a);
    }
    u8* v;
    if (r && (v = bar_find_nth(r, 9, 0)) != 0) return ((U1a9BarEntry*)v)->data;
    return 0;
}
} // n001a9458

// 001a9528 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a9528 {
u32 bar_find_nth(...) asm("bar_find_nth");
// Returns the message data entry of type 18 in the object's BAR file, or 0.
u32 func_001a9528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001a9528");
u32 func_001a9528(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r5 = (u32)((s32)0u + (18));
    r6 = 0u;
    r4 = ((U1a9ObjData*)r4)->bar_c;
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = 0u;
    if (r2 != 0u) {
        r15 = ((U1a9BarEntry*)r2)->data;
    }
    r2 = r15;
    return r2;
}
} // n001a9528

// 001a9560 (from src/anon/batch_w109.cpp)
namespace n001a9560 {
s32 func_001a9528(u8*) asm("func_001a9528");
void ryj__PAX__init(s32, s32) asm("ryj__PAX__init");
s32 ryj__PAX__start(s32, s32, s32, s32, s32, s32) asm("ryj__PAX__start");
// Starts the model effect (PAX) of an object from its object data; writes the effect
// handle to `out`.
void YS__OBJDATA__start_model_effect(u8* self, s32 a1, s32 a2, s32* out) asm("YS__OBJDATA__start_model_effect");
void YS__OBJDATA__start_model_effect(u8* self, s32 a1, s32 a2, s32* out) {
    s32 v = func_001a9528(self);
    if (!v) return;
    ryj__PAX__init(a2, v);
    u8* o = (u8*)((U1a9ObjData*)self)->model;
    s32 i;
    switch (((U1a9Model*)o)->model_id) {
    case 5013:
        for (i = 0; i < 3; i++) out[i] = ryj__PAX__start(a2, i, 0, 1, 0, a1);
        break;
    case 1016:
    case 5002:
        *out = ryj__PAX__start(a2, 0, 0, 1, 0, a1);
        break;
    case 5026:
        for (i = 0; i < 9; i++) out[i] = ryj__PAX__start(a2, i, 0, 1, 0, a1);
        break;
    case 5066:
        for (i = 0; i < 14; i++) out[i] = ryj__PAX__start(a2, i, 0, 1, 0, a1);
        break;
    default:
        switch (*(u32*)o) {
        case 2184: case 2186: case 2187: case 2188: case 2428:
            *out = ryj__PAX__start(a2, 0, 0, 1, 0, a1);
            break;
        case 2185:
            for (i = 0; i < 4; i++) out[i] = ryj__PAX__start(a2, i, 0, 1, 0, a1);
            break;
        }
        break;
    }
}
} // n001a9560

// 001a9758 (from src/anon/tiny_jal_wrappers.cpp)
namespace n001a9758 {
u32 YS__OBJENTRY__GetCacheBuffStatus(u32, u32, u32, u32) asm("YS__OBJENTRY__GetCacheBuffStatus");
// Returns whether the object entry's cache status is 0 once bits 2 and 3 are ignored.
u32 func_001a9758(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001a9758");
u32 func_001a9758(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r2 = YS__OBJENTRY__GetCacheBuffStatus(r4, r5, r6, r7);
    r15 = (u32)((s32)0u + (-13));
    r2 = (u32)(r2 & r15);
    r2 = ((u32)r2 < 0x00000001u);
    return r2;
}
} // n001a9758

// 001a9780 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001a9780 {
u32 get_flag_bit0(u32, u32, u32, u32) asm("get_flag_bit0");
// Text window bar: returns flag bit 0 of the header, or 0 when there is none.
u32 get_flag_bit0(u32 a0, u32 a1, u32 a2, u32 a3) asm("get_flag_bit0");
u32 get_flag_bit0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r2 = 0u;
    if (r4 != 0u) {
        r15 = ((U1a9BarHdr*)r4)->flags;
        r2 = (u32)(r15 & 0x0001u);
    }
    return r2;
}
} // n001a9780

// 001a9798 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001a9798 {
// Text window bar: returns 1 if the header exists and flag bit 2 is set.
u32 textbar_header_has_flag2(u32 a0, u32 a1, u32 a2, u32 a3) asm("textbar_header_has_flag2");
u32 textbar_header_has_flag2(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r2 = 0u;
    if (r4 != 0u) {
        r15 = ((U1a9BarHdr*)r4)->flags;
        r15 = (u32)(r15 & 0x0002u);
        r2 = ((u32)0u < (u32)r15);
    }
    return r2;
}
} // n001a9798

// 001a97b8 (from src/anon/tiny_auto80_queue.cpp)
namespace n001a97b8 {
u32 bar_find_nth(...) asm("bar_find_nth");
// Returns the data of entry `a1` (any type) in a BAR file, or 0.
u32 func_001a97b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("func_001a97b8");
u32 func_001a97b8(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r6 = r5;
    r5 = (u32)((s32)0u + (-1));
    r2 = ((u32(*)(u32,u32,u32,u32,u32,u32,u32,u32))bar_find_nth)(r4, r5, r6, r7, r8, r9, r10, r11);
    r15 = 0u;
    if (r2 != 0u) {
        r15 = ((U1a9BarEntry*)r2)->data;
    }
    r2 = r15;
    return r2;
}
} // n001a97b8

// 001a97e8 (from src/anon/tiny.cpp)
namespace n001a97e8 {
void sys_table_set_ftst(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_ftst");
extern u8 sys_ftst asm("sys_ftst");
void sys_table_set_ftst(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&sys_ftst) = (u32)a0;
}
} // n001a97e8

// 001a97f8 (gap, never written before)
namespace n001a97f8 {
s32 func_001a97f8(s32 a, s32* b) asm("func_001a97f8");
s32 func_001a97f8(s32 a, s32* b) {
    a -= *b;
    return a;
}
} // n001a97f8

// 001a9808 (from src/anon/auto80_199_queue.cpp)
namespace n001a9808 {
// Looks up a text entry by id in the system font settings table (binary search) and
// returns the slot for area `a1` (the current area when negative).
u32 func_001a9808(u32 a0, s32 a1) asm("func_001a9808");
u32 func_001a9808(u32 a0, s32 a1) {
    s32 s0 = a1;
    if (s0 < 0) {
        s0 = area_current;
    }

    u32 a1v = sys_ftst[0];
    u32 a3v = 80;
    u32 a2v = ((U1a9Ftst*)a1v)->count;
    u32 v0 = bsearch(a0, a1v + 8, a2v, a3v, (u32)func_001a97f8);
    return v0 + (s0 << 2) + 4;
}
} // n001a9808

// 001a9860 (from src/anon/auto80_199_queue.cpp)
namespace n001a9860 {
// Message draw constructor: stores the message data, owner and draw arguments, clears
// the text state and sets the font size.
void func_001a9860(u32* a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("func_001a9860");
void func_001a9860(u32* a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    a0[0] = 0;
    a0[1] = func_001aae68(a1);
    a0[2] = a2;
    a0[4] = 0;
    a0[5] = 0;
    a0[6] = 0;
    obj_init_float_const(a0 + 9);

    a0[22] = a4;
    a0[19] = 0;
    a0[20] = 0;
    a0[21] = 0;
    a0[23] = 0;
    YS__MESSAGEDRAW__set_font_size(a0, a3);
}
} // n001a9860

// 001a98e8 (from src/anon/auto200_999.cpp)
namespace n001a98e8 {
void obj_init_float_const(void *) asm("obj_init_float_const");
void YS__MESSAGEDRAW__set_font_size(void *, u32) asm("YS__MESSAGEDRAW__set_font_size");
u32 func_001aae68(u32) asm("func_001aae68");
// Message draw constructor: stores the message data, owner and draw arguments, clears
// the text state and sets the font size.
void YS__MESSAGEDRAW__MESSAGEDRAW(u32 *a0, u32 a1, u32 a2, u32 a3, u32 a4) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__MESSAGEDRAW(u32 *a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    a0[0] = 0;
    a0[1] = func_001aae68(a1);
    a0[2] = a2;
    a0[4] = 0;
    a0[5] = 0;
    a0[6] = 0;
    obj_init_float_const(a0 + 9);

    a0[22] = a4;
    a0[19] = 0;
    a0[20] = 0;
    a0[21] = 0;
    a0[23] = 0;
    YS__MESSAGEDRAW__set_font_size(a0, a3);
}
} // n001a98e8

// 001a9970 (from src/anon/batch_w242.cpp)
namespace n001a9970 {
struct S6 { u32 a[6]; };
void message_measure_text(u32, u32, S6*, char*) asm("message_measure_text");
void YS__MESSAGEDRAW__set_page(char*, u32) asm("YS__MESSAGEDRAW__set_page");
// Sets the message font size: the text scale is `n` divided by the font's base size (1.0
// when `n` is 0); if a message is set, the text is measured again and the page rebuilt.
void YS__MESSAGEDRAW__set_font_size(char* t, int n) asm("YS__MESSAGEDRAW__set_font_size");
void YS__MESSAGEDRAW__set_font_size(char* t, int n) {
    float f;
    if (n) {
        f = (float)n / (float)((U1a9Font*)((U1a9MessageDraw*)t)->font)->size_11;
    } else {
        f = 1.0f;
    }
    ((U1a9MessageDraw*)t)->measure.scale_14 = f;
    ((U1a9MessageDraw*)t)->measure.scale_4 = f;
    u32 o = ((U1a9MessageDraw*)t)->msg;
    if (o) {
        S6 s = *(S6*)&((U1a9MessageDraw*)t)->measure;
        message_measure_text(o, ((U1a9MessageDraw*)t)->font, &s, ((U1a9MessageDraw*)t)->text);
        YS__MESSAGEDRAW__set_page(t, ((U1a9MessageDraw*)t)->msg);
    }
}
} // n001a9970

// 001a9a28 (from src/anon/batch_w1793.cpp)
namespace n001a9a28 {
// Moves a point by a width and height so the text is aligned by mode (left, centre,
// right, bottom).
void align_point_by_mode(u32 m, u32* p, u32* x, u32* y) asm("align_point_by_mode");
void align_point_by_mode(u32 m, u32* p, u32* x, u32* y) {
    switch (m) {
    case 1: *x -= p[0]; break;
    case 2: *x -= p[0] >> 1; break;
    case 3: *x -= p[0] >> 1; *y -= p[1] >> 1; break;
    case 4: *x -= p[0] >> 1; *y -= p[1]; break;
    case 5: *y -= p[1]; break;
    }
}
} // n001a9a28

// 001a9ae8 (from src/anon/batch_w92.cpp)
namespace n001a9ae8 {
struct Six1a9 { u32 w[6]; };
struct T1a9 {
    u32 f0, f4, f8, f12, f16, f20;
    f32 f24;
    u32 f28;
    Six1a9 f32_;
    u32 pad[2];
    u8 sub[16];
};
struct S1a9 {
    u32 f0; u32 f4; u32 f8; u8* f12; u8 f16[8]; u32 pad; f32 f28; u32 pad2; Six1a9 f36; u32 f60; u32 pad3; s32 f68; s32 f72; u32 pad4[3]; u32 f88;
};
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
void YS__MESSAGEDRAW__ENV__ENV(T1a9*, u32) asm("YS__MESSAGEDRAW__ENV__ENV");
void align_point_by_mode(u32, u8*, s32*, s32*) asm("align_point_by_mode");
u32 YS__MESSAGEDRAW__AlignDrawPos(S1a9*, u32) asm("YS__MESSAGEDRAW__AlignDrawPos");
u32 YS__MESSAGE__get_line_length(u8*) asm("YS__MESSAGE__get_line_length");
void font_packet_alloc(T1a9*, u32) asm("font_packet_alloc");
u8* YS__MESSAGEDRAW__draw_line(S1a9*, T1a9*, u8*) asm("YS__MESSAGEDRAW__draw_line");
void gif_packet_write_tag_and_close(T1a9*) asm("gif_packet_write_tag_and_close");
void cache_buff_handle_release(void*) asm("cache_buff_handle_release");
// Draws a message text at (`x`, `y`): sets up the draw environment and alignment,
// allocates the font packet and draws each line.
void wt_001a9ae8(S1a9*, s32, s32, u32) asm("_Z21YS__MESSAGEDRAW__drawjjjj");
void wt_001a9ae8(S1a9* self, s32 x, s32 y, u32 z) {
    u8* it = self->f12;
    if (!it) return;
    T1a9 t;
    YS__MESSAGEDRAW__ENV__ENV(&t, self->f4);
    align_point_by_mode(self->f88, self->f16, &x, &y);
    f32 f = self->f28 + dk_vsync_func_frame_time;
    x = x * 16 + 28672;
    y = y * 16 + 29440;
    self->f28 = f;
    t.f8 = x;
    t.f24 = f;
    t.f12 = y;
    self->f68 = x;
    t.f16 = z;
    self->f72 = y;
    self->f60 = z;
    t.f32_ = self->f36;
    t.f28 = 0;
    t.f20 = YS__MESSAGEDRAW__AlignDrawPos(self, 0x60000000);
    do {
        font_packet_alloc(&t, YS__MESSAGE__get_line_length(it));
        it = YS__MESSAGEDRAW__draw_line(self, &t, it);
        gif_packet_write_tag_and_close(&t);
    } while (it);
    cache_buff_handle_release(t.sub);
}
} // n001a9ae8

// 001a9c20 (from src/anon/batch_wcx2.cpp)
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VA14;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));

namespace n001a9c20 {
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct Font1a9c20 { s32 kind; u8 pad[13]; u8 height; u8 pad2[2]; s32 lineGap; bool IsRuby() { return kind == 4; } };
struct Style1a9c20 { s32 a; f32 scale; f32 alpha; s32 shift; s32 e, f; };
struct Ctx1a9c20 {
    Font1a9c20* font;
    s32 lines;
    s32 x;
    u32 y;
    s32 color;
    u8 pad0[4];
    f32 width;
    s32 count;
    Style1a9c20 style;
    s32 tab;
};
struct Cb1a9c20;
struct Cb1a9c20Vt { void* f[6]; void (*icon)(Cb1a9c20*, s32, s32, s32, u32); void* f7[4]; void (*sprite)(Cb1a9c20*, s32, s32, s32); void (*mark)(Cb1a9c20*, s32, u32, s32); };
struct Cb1a9c20 { Cb1a9c20Vt* vt; };
struct Out1a9c20 { s32 a, lines; };
struct Win1a9c20 {
    u32 flags;
    s32 msg;
    u8 pad0[16];
    Cb1a9c20* cb;
    u8 pad1[32];
    s32 defColor;
    u8 pad2[4];
    s32 baseX;
    u32 baseY;
    u8 pad3[16];
    f32 charW;
};
void YS__MESSAGE___get_page_size(u8*, s32, Style1a9c20*, Out1a9c20*) asm("YS__MESSAGE___get_page_size");
s32 YS__MESSAGE__is_control_code(u8*, s32) asm("YS__MESSAGE__is_control_code");
u8* YS__MESSAGE__each(u8*) asm("YS__MESSAGE__each");
s32 font_space_table_entry(Win1a9c20*, Ctx1a9c20*, s32) asm("font_space_table_entry");
void YS__MESSAGE__STYLE__reset(Style1a9c20*) asm("YS__MESSAGE__STYLE__reset");
s32* w1a9c20_FontStyleGet(s32, s32) asm("_ZN2YS9FONTSTYLE3GetEii");
s32 YS__MESSAGEDRAW__AlignDrawPos(Win1a9c20*, s32) asm("YS__MESSAGEDRAW__AlignDrawPos");
s32 YS__MESSAGE__get_max_size(Ctx1a9c20*, s32, u32, s32, s32) asm("YS__MESSAGE__get_max_size");
s32 get_byte_from_global(s32) asm("get_byte_from_global");
s32 YS__MESSAGE__get_short(u8*, s32) asm("YS__MESSAGE__get_short");
s32 message_decode_char(u8*, s32) asm("message_decode_char");
f32 YS__MESSAGE__STYLE__get_h_scale(Style1a9c20*) asm("YS__MESSAGE__STYLE__get_h_scale");
s32 YS__MESSAGEDRAW__draw_letter(Win1a9c20*, Ctx1a9c20*, s32, u32, s32) asm("YS__MESSAGEDRAW__draw_letter");
// Draws one line of message text starting at `p`: handles control codes,
// font style, ruby text, icons and alignment. Returns the pointer to the next
// line.
u8* YS__MESSAGEDRAW__draw_line(Win1a9c20* w, Ctx1a9c20* c, u8* p) asm("YS__MESSAGEDRAW__draw_line");
u8* YS__MESSAGEDRAW__draw_line(Win1a9c20* w, Ctx1a9c20* c, u8* p)
{
    s32 prev = -1;
    Out1a9c20 out;
    Style1a9c20 st = c->style;
    out.a = 0;
    out.lines = 0;
    YS__MESSAGE___get_page_size(p, w->msg, &st, &out);
    s32 x = c->x;
    u32 y = c->y += out.lines * 16;
    while (p) {
        if (c->width < 0.0f) return 0;
        if (YS__MESSAGE__is_control_code(p, 0)) {
            switch (*p) {
            case 0:
            case 16:
                w->flags |= 1;
                return 0;
            case 1:
                x = font_space_table_entry(w, c, x);
                break;
            case 2:
                c->y += (c->font->lineGap + c->style.shift) * 16;
                return YS__MESSAGE__each(p);
            case 3:
                c->color = w->defColor;
                YS__MESSAGE__STYLE__reset(&c->style);
                break;
            case 4:
                c->color = YS__MESSAGEDRAW__AlignDrawPos(w, *w1a9c20_FontStyleGet(p[1], -1));
                break;
            case 7:
                c->color = YS__MESSAGEDRAW__AlignDrawPos(w, p[1] | p[2] << 8 | p[3] << 16 | p[4] << 24);
                break;
            case 9: {
                s32 ch = p[1];
                if (!c->font->IsRuby() && YS__MESSAGE__get_max_size(c, x, y, c->color, ch)) c->lines++;
                x += get_byte_from_global(ch) * 16;
                c->width -= w->charW;
                break;
            }
            case 10:
                c->style.scale = (f32)p[1] / (f32)c->font->height;
                break;
            case 11:
                c->style.alpha = p[1] / 100.0f;
                break;
            case 12:
                c->style.shift = p[1];
                break;
            case 14:
                c->tab = p[1] * 8;
                break;
            case 15:
                if (w->cb) {
                    s32 a = p[1];
                    s32 b = YS__MESSAGE__get_short(p, 2);
                    w->cb->vt->sprite(w->cb, a, b, YS__MESSAGE__get_short(p, 4));
                }
                break;
            case 17:
                c->x = x = w->baseX + YS__MESSAGE__get_short(p, 1) * 16;
                c->y = y = w->baseY + YS__MESSAGE__get_short(p, 3) * 16 - out.lines * 16;
                break;
            case 20:
                c->width -= (f32)YS__MESSAGE__get_short(p, 1);
                break;
            case 21:
                x += 512;
                if (w->cb) w->cb->vt->icon(w->cb, c->count, YS__MESSAGE__get_short(p, 1), (x - 0x7000) >> 4, (y - ((u32)(out.lines << 4) >> 1) - 0x7300) >> 4);
                c->count++;
                break;
            case 22:
                if (w->cb) w->cb->vt->mark(w->cb, x, y, p[1]);
                x += 512;
                break;
            }
        } else {
            s32 ch = message_decode_char(p, 0);
            if (ch == 70 && prev == 70) {
                ch = 71;
                x -= (s32)(YS__MESSAGE__STYLE__get_h_scale(&c->style) * 32.0f);
            } else {
                prev = ch;
            }
            x = YS__MESSAGEDRAW__draw_letter(w, c, x, y, ch);
            c->width -= w->charW;
        }
        p = YS__MESSAGE__each(p);
    }
    return p;
}
} // n001a9c20

// 001aa0a8 (from src/anon/batch_wcx2.cpp)
namespace n001aa0a8 {
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct Font1a9c20 { s32 kind; u8 pad[13]; u8 height; u8 pad2[2]; s32 lineGap; bool IsRuby() { return kind == 4; } };
struct Style1a9c20 { s32 a; f32 scale; f32 alpha; s32 shift; s32 e, f; };
struct Ctx1a9c20 {
    Font1a9c20* font;
    s32 lines;
    s32 x;
    u32 y;
    s32 color;
    u8 pad0[4];
    f32 width;
    s32 count;
    Style1a9c20 style;
    s32 tab;
};
struct Cb1a9c20;
struct Cb1a9c20Vt { void* f[6]; void (*icon)(Cb1a9c20*, s32, s32, s32, u32); void* f7[4]; void (*sprite)(Cb1a9c20*, s32, s32, s32); void (*mark)(Cb1a9c20*, s32, u32, s32); };
struct Cb1a9c20 { Cb1a9c20Vt* vt; };
struct Win1a9c20 {
    u32 flags;
    s32 msg;
    u8 pad0[16];
    Cb1a9c20* cb;
    u8 pad1[32];
    s32 defColor;
    u8 pad2[4];
    s32 baseX;
    u32 baseY;
    u8 pad3[16];
    f32 charW;
};
s32 YS__MESSAGEDRAW__draw_letter(Win1a9c20*, Ctx1a9c20*, s32, u32, s32) asm("YS__MESSAGEDRAW__draw_letter");
struct Font1aa0a8 { s32 kind; bool IsRuby() { return kind == 4; } };
struct Style1aa0a8 { s32 a; f32 scale; f32 alpha; s32 shift; s32 e, f; };
struct Ctx1aa0a8 {
    Font1aa0a8* font;
    s32 lines;
    s32 x;
    u32 y;
    u32 color;
    u32 shadow;
    f32 width;
    s32 count;
    Style1aa0a8 style;
};
struct Win1aa0a8 { u8 pad[76]; f32 fade; };
extern s32 D_00350a18[4] asm("D_00350a18");
s32 a0a8_001aa310(Win1aa0a8*, Ctx1aa0a8*, s32) asm("font_space_table_entry");
s32 font_packet_make_italic(Ctx1aa0a8*, s32, u32, u32, s32) asm("font_packet_make_italic");
s32 font_packet_put_glyph(Ctx1aa0a8*, s32, u32, u32, s32) asm("font_packet_put_glyph");
u32 YS__FONT__get_width(Font1aa0a8*, s32) asm("YS__FONT__get_width");
f32 a0a8_00192fb8(Style1aa0a8*) asm("YS__MESSAGE__STYLE__get_h_scale");
u32 __fixunssfsi(f32) asm("__fixunssfsi");
// Draws one letter `ch` of message text at (`x`, `y`): handles ruby text, italics,
// colour, shadow and fade. Returns the letter width.
s32 YS__MESSAGEDRAW__draw_letter(Win1a9c20* w_, Ctx1a9c20* c_, s32 x, u32 y, s32 ch) asm("YS__MESSAGEDRAW__draw_letter");
s32 YS__MESSAGEDRAW__draw_letter(Win1a9c20* w_, Ctx1a9c20* c_, s32 x, u32 y, s32 ch)
{
    Win1aa0a8* w = (Win1aa0a8*)w_;
    Ctx1aa0a8* c = (Ctx1aa0a8*)c_;
    u32 color = c->color;
    if (ch == 0) return a0a8_001aa310(w, c, x);
    Font1aa0a8* font = c->font;
    switch (font->kind) {
    case 2:
        for (s32 i = 0; i < 4; i++) {
            if (font_packet_make_italic(c, x + D_00350a18[i], y + D_00350a18[(i + 1) & 3], c->shadow, ch)) c->lines++;
        }
        font = c->font;
        break;
    case 1:
        { s32 rr = font_packet_make_italic(c, x + 32, y + 32, c->shadow, ch); font = c->font; if (rr) c->lines++; }
        break;
    }
    if (0.0f < w->fade && c->width / w->fade < 1.0f) {
        color = (color & 0xffffff) | (__fixunssfsi(c->width / w->fade * 128.0f) << 24);
    }
    s32 r;
    if (font->IsRuby()) r = font_packet_put_glyph(c, x, y, color, ch);
    else r = font_packet_make_italic(c, x, y, color, ch);
    if (r) c->lines++;
    return x + (s32)(YS__FONT__get_width(c->font, ch) * a0a8_00192fb8(&c->style) + 0.5f) * 16;
}
} // n001aa0a8

// 001aa310 (from src/anon/batch_w40.cpp)
namespace n001aa310 {
s32 YS__FONT__get_space_width(u32) asm("YS__FONT__get_space_width");
f32 YS__MESSAGE__STYLE__get_h_scale(u32*) asm("YS__MESSAGE__STYLE__get_h_scale");
u8* font_space_table_entry(u32 a0, u32* a, u8* tbl) asm("font_space_table_entry");
u8* font_space_table_entry(u32 a0, u32* a, u8* tbl) {
    f32 s = (f32)YS__FONT__get_space_width(*a);
    return tbl + (s32)(s * YS__MESSAGE__STYLE__get_h_scale(a + 8) + 0.5f) * 16;
}
} // n001aa310

// 001aa388 (from src/anon/batch_w1962.cpp)
namespace n001aa388 {
struct W1962Cmd { u8 op; u8 a; u8 b; u8 c; };
struct W1962S24 { u32 w[6]; };
struct W1962S8 { u32 a, b; };
struct W1962Tgt;
typedef void (*W1962TF1)(W1962Tgt*, u8);
typedef void (*W1962TF3)(W1962Tgt*, u8, u8, u8);
struct W1962Tgt { void** vt; s32 f4; s32 f8; };
struct W1962Ob2 { u32 f0; u32 f4; u32 f8; W1962Cmd* cur; W1962S8 f10; W1962Tgt* tg; u32 f1c; u32 f20; W1962S24 s; u8 p3c[0x10]; f32 f4c; u8 p50[0xc]; f32 f5c; };
void YS__MESSAGE__measure_line(W1962Cmd*, u32, W1962S24, W1962S8*) asm("YS__MESSAGE__measure_line");
s32 YS__MESSAGE__is_control_code(W1962Cmd*, s32) asm("YS__MESSAGE__is_control_code");
W1962Cmd* YS__MESSAGE__each(W1962Cmd*) asm("YS__MESSAGE__each");
s32 YS__MESSAGE__get_short(W1962Cmd*, s32) asm("YS__MESSAGE__get_short");
void YS__SIGNAL__Call(s32, s32) asm("YS__SIGNAL__Call");
// Message layout callback for one text line: measures the line, handles control codes
// and sends signals for them.
void wt_001aa388(W1962Ob2* o, W1962Cmd* c, u32, u32) asm("_Z25YS__MESSAGEDRAW__set_pagejjjj");
void wt_001aa388(W1962Ob2* o, W1962Cmd* c, u32, u32) {
    W1962Cmd* p = c;
    o->f0 = 0;
    YS__MESSAGE__measure_line(c, o->f4, o->s, &o->f10);
    o->f1c = 0;
    o->f20 = 0;
    while (p != 0) {
        if (YS__MESSAGE__is_control_code(p, 0)) {
            switch (p->op) {
            case 0: case 16:
                p = 0;
                break;
            case 6:
                if (o->tg) ((W1962TF1)o->tg->vt[9])(o->tg, p->a);
                break;
            case 8:
                if (o->tg) ((W1962TF3)o->tg->vt[10])(o->tg, p->a, p->b, p->c);
                break;
            case 18:
                YS__SIGNAL__Call(YS__MESSAGE__get_short(p, 1), 0);
                break;
            case 19: {
                W1962Tgt* t = o->tg;
                if (t) {
                    s32 x = YS__MESSAGE__get_short(p, 1);
                    s32 y = YS__MESSAGE__get_short(p, 3);
                    t->f4 = x;
                    t->f8 = y;
                }
                break;
            }
            case 21:
                o->f20++;
                break;
            case 23:
                o->f5c = p->a;
                o->f4c = p->b;
                break;
            }
        }
        if (p == 0) break;
        p = YS__MESSAGE__each(p);
    }
    o->cur = c;
}
} // n001aa388

// 001aa558 (from src/anon/batch_w98.cpp)
namespace n001aa558 {
s32 YS__MESSAGE__is_control_code(u8*, s32) asm("YS__MESSAGE__is_control_code");
u32 YS__MESSAGE__get_short(u8*, s32) asm("YS__MESSAGE__get_short");
u8* YS__MESSAGE__each(u8*) asm("YS__MESSAGE__each");
// Checks a message for control codes that open a window and sets the window state.
void YS__MESSAGEDRAW__check_open_window(u8* o) asm("YS__MESSAGEDRAW__check_open_window");
void YS__MESSAGEDRAW__check_open_window(u8* o) {
    u8* n = *(u8**)(o + 12);
    while (n) {
        if (YS__MESSAGE__is_control_code(n, 0)) {
            switch (*n) {
            case 0:
            case 16:
                n = 0;
                break;
            case 5:
                if (*(u8**)(o + 24)) {
                    u32 a = YS__MESSAGE__get_short(n, 1);
                    u32 b = YS__MESSAGE__get_short(n, 3);
                    u32 c = YS__MESSAGE__get_short(n, 5);
                    u8* t = *(u8**)(o + 24);
                    (*(void (**)(u8*, u32, u32, u32))(*(u8**)t + 28))(t, a, b, c);
                }
                break;
            }
        }
        if (!n) break;
        n = YS__MESSAGE__each(n);
    }
}
} // n001aa558

// 001aa668 (from src/anon/tiny_wrappers_more.cpp)
namespace n001aa668 {
u32 YS__MESSAGEDRAW__set_page(u32, u32, u32, u32) asm("YS__MESSAGEDRAW__set_page");
u32 YS__MESSAGEDRAW__set_window(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MESSAGEDRAW__set_window");
u32 YS__MESSAGEDRAW__set_window(u32 a0, u32 a1, u32 a2, u32 a3) {
    ((U1a9MessageDraw*)a0)->window = (u32)(a1);
    return YS__MESSAGEDRAW__set_page(a0, ((u32)((U1a9MessageDraw*)a0)->page), a2, a3);
}
} // n001aa668

// 001aa688 (from src/anon/tiny_auto80_queue.cpp)
namespace n001aa688 {
u32 message_next_page(...) asm("message_next_page");
void YS__MESSAGEDRAW__set_page(...) asm("YS__MESSAGEDRAW__set_page");
// Message window: goes to the next page if there is one; returns 1 if it moved.
u32 messagedraw_try_next_page(u32 a0) asm("messagedraw_try_next_page");
u32 messagedraw_try_next_page(u32 a0) {
    u32 r = message_next_page(((U1a9MessageDraw*)a0)->page);
    u32 out = 0;
    if (r != 0u) {
        YS__MESSAGEDRAW__set_page(a0, r);
        out = 1;
    }
    return out;
}
} // n001aa688

// 001aa6d0 (from src/anon/tiny_wrappers_more.cpp)
namespace n001aa6d0 {
u32 YS__MESSAGEDRAW__set_page(u32, u32, u32, u32) asm("YS__MESSAGEDRAW__set_page");
u32 YS__MESSAGEDRAW__set_line_space(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__MESSAGEDRAW__set_line_space");
u32 YS__MESSAGEDRAW__set_line_space(u32 a0, u32 a1, u32 a2, u32 a3) {
    ((U1a9MessageDraw*)a0)->measure.line_space = (u32)(a1);
    return YS__MESSAGEDRAW__set_page(a0, ((u32)((U1a9MessageDraw*)a0)->page), a2, a3);
}
} // n001aa6d0

// 001aa6f0 (from src/anon/auto200_999.cpp)
namespace n001aa6f0 {
// Scales the alpha of a text colour by the message's fade alpha, capped at 255.
u32 YS__MESSAGEDRAW__AlignDrawPos(u32 a0, u32 a1) asm("YS__MESSAGEDRAW__AlignDrawPos");
u32 YS__MESSAGEDRAW__AlignDrawPos(u32 a0, u32 a1) {
    u32 alpha = ((a1 >> 24) * ((U1a9MessageDraw*)a0)->alpha) >> 7;
    if (alpha >= 256) {
        alpha = 255;
    }
    return (a1 & 0x00ffffff) | (alpha << 24);
}
} // n001aa6f0

// 001aa728 (from src/anon/batch_w47.cpp)
namespace n001aa728 {
void YS__MESSAGEDRAW__MESSAGEDRAW(void*, u32, u32, u32, u32) asm("YS__MESSAGEDRAW__MESSAGEDRAW");
void YS__MESSAGEDRAW__draw(void*, u32, u32, u32) asm("YS__MESSAGEDRAW__draw");
// Draws a text message once with a temporary message drawer.
void YS__MESSAGEDRAW__Draw(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) asm("YS__MESSAGEDRAW__Draw");
void YS__MESSAGEDRAW__Draw(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g) {
    u8 t[96];
    YS__MESSAGEDRAW__MESSAGEDRAW(t, a, b, f, g);
    YS__MESSAGEDRAW__draw(t, c, d, e);
}
} // n001aa728

// 001aa790 (from src/anon/batch_w29.cpp)
namespace n001aa790 {
struct Tri { u32 a, b, c; };
void obj_init_float_const(void*) asm("obj_init_float_const");
void font_packet_setup(u32, void*) asm("font_packet_setup");
// Font packet constructor: sets default font values and builds the font packet.
void font_packet_init(u32* p, u32 a) asm("font_packet_init");
void font_packet_init(u32* p, u32 a) {
    p[0] = a;
    p[5] = 0x60000000;
    p[1] = 0;
    obj_init_float_const(p + 8);
    p[14] = 0;
    p[15] = 0;
    Tri* q = (Tri*)(p + 16);
    q->a = 0;
    q->c = 0;
    q->b = 0;
    p[19] = 0;
    font_packet_setup(p[0], q);
}
} // n001aa790

// 001aa7f0 (from src/anon/batch_w30.cpp)
namespace n001aa7f0 {
void obj_init_float_const(void*) asm("obj_init_float_const");
void font_packet_setup(u32, void*) asm("font_packet_setup");
struct Q3 {
    u32 a, b, c;
};
// Message draw environment constructor: sets default font values and builds the font
// packet.
void YS__MESSAGEDRAW__ENV__ENV(u32* p, u32 a) asm("YS__MESSAGEDRAW__ENV__ENV");
void YS__MESSAGEDRAW__ENV__ENV(u32* p, u32 a) {
    p[0] = a;
    p[5] = 0x60000000;
    p[1] = 0;
    obj_init_float_const(p + 8);
    p[14] = 0;
    p[15] = 0;
    Q3* q = (Q3*)(p + 16);
    q->a = 0;
    q->c = 0;
    q->b = 0;
    p[19] = 0;
    font_packet_setup(p[0], q);
}
} // n001aa7f0

// 001aa850 (from src/anon/auto80_199_queue.cpp)
namespace n001aa850 {
// Font: allocates the glyph packet buffer for `a1` glyphs.
void font_packet_alloc(s32* a0, s32 a1) asm("font_packet_alloc");
void font_packet_alloc(s32* a0, s32 a1) {
    qwbuf_alloc(a0 + 16, (((U1a9Font*)a0[0])->glyph_pkt_size * a1) + 1);
    s32 t15 = a0[18];
    a0[1] = 0;
    s32 t14 = t15;
    t15 = t15 + 16;
    a0[19] = t14;
    a0[18] = t15;
}
} // n001aa850

// 001aa8a8 (from src/anon/batch_w29.cpp)
namespace n001aa8a8 {
u8 YS__FONT__make_packet_italic(u32, u32*, u32, u32, u32, u32, f32, f32) asm("YS__FONT__make_packet_italic");
u8 font_packet_make_italic(u32* p, u32 a, u32 b, u32 c, u32 d) asm("font_packet_make_italic");
u8 font_packet_make_italic(u32* p, u32 a, u32 b, u32 c, u32 d) {
    return YS__FONT__make_packet_italic(p[0], p + 16, a, b, c, d, ((U1a9FontPacket*)p)->scale, ((U1a9FontPacket*)p)->aspect);
}
} // n001aa8a8

// 001aa8f0 (from src/anon/batch_w56.cpp)
namespace n001aa8f0 {
struct NoTail { ~NoTail() {} };
void font_put_glyph(u32, u8*, u32, u32, u32, u32, u32, f32, f32) asm("font_put_glyph");
// Puts one glyph into the font packet.
void font_packet_put_glyph(u8* p, u32 a1, u32 a2, u32 a3, u32 a4) asm("font_packet_put_glyph");
void font_packet_put_glyph(u8* p, u32 a1, u32 a2, u32 a3, u32 a4)
{
    NoTail g;
    U1a9FontPacket* fp = (U1a9FontPacket*)p;
    font_put_glyph(fp->font, fp->qwbuf, a1, a2, a3, a4, fp->slant, fp->scale, fp->aspect);
}
} // n001aa8f0

// 001aa940 (from src/anon/batch_w16.cpp)
namespace n001aa940 {
u8 font_put_cell24(u32, void*, u32, u32, u32, u32) asm("font_put_cell24");
u8 YS__MESSAGE__get_max_size(u8* p, u32 a, u32 b, u32 c, u32 d) asm("YS__MESSAGE__get_max_size");
u8 YS__MESSAGE__get_max_size(u8* p, u32 a, u32 b, u32 c, u32 d) {
    return font_put_cell24(*(u32*)p, p + 64, a, b, c, d);
}
} // n001aa940

