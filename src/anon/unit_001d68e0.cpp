#include "../yasui/libys/stop.hpp"
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"

// 001d68e0 (from src/anon/tiny.cpp)
namespace n001d68e0 {
void YS__FIELD_COMMAND__init_field(void*) asm("YS__FIELD_COMMAND__init_field");
void YS__INDICATION__init_field(BD_VALUE* bd) asm("YS__INDICATION__init_field");
void YS__INDICATION__init_field(BD_VALUE* bd) { YS__FIELD_COMMAND__init_field(bd); }
} // n001d68e0

// 001d68f8 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d68f8 {
u32 YS__FIELD_COMMAND__init_area(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__FIELD_COMMAND__init_area");
u32 YS__INDICATION__init_area(u32) asm("YS__INDICATION__init_area");
u32 func_001d6a80(u32) asm("func_001d6a80");
u32 YS__INDICATION__init_area(u32 a0) asm("YS__INDICATION__init_area");
u32 YS__INDICATION__init_area(u32 a0) {
    u32 s0 = a0;
    *(u32*)(a0 + 2800) = 0;
    *(u32*)(a0 + 2804) = 0;
    ((u32(*)(u32))func_001d6a80)(a0);
    u32 v0 = ((u32(*)(u32))YS__FIELD_COMMAND__init_area)(s0);
    *(u8*)(s0 + 2808) = 15;
    return v0;
}
} // n001d68f8

// 001d6938 (from src/anon/batch_w50.cpp)
namespace n001d6938 {
extern void* D_003527e0 asm("D_003527e0");
void func_0019c9e0(void*) asm("func_0019c9e0");
void dk__GAUGE__create(s32, void*) asm("dk__GAUGE__create");
void YS__FIELD_COMMAND__initialize(void*, void*, u32) asm("YS__FIELD_COMMAND__initialize");
void func_001d6ab0(void*) asm("func_001d6ab0");
void YS__INDICATION__start(u8* o, u8* p) asm("YS__INDICATION__start");
void YS__INDICATION__start(u8* o, u8* p) {
    D_003527e0 = o;
    func_0019c9e0(o + 2752);
    if (*(u32*)(p + 1164)) dk__GAUGE__create(0, p);
    if (!*(u32*)(o + 2804)) YS__FIELD_COMMAND__initialize(o, p, *(u32*)(p + 2872));
    else *(u8**)(o + 2528) = p;
    *(u8**)(o + 2804) = p;
    if (!o[2808]) func_001d6ab0(o);
}
} // n001d6938

// 001d69d0 (from src/anon/batch_w58.cpp)
namespace n001d69d0 {
void func_001d6a28(u8*) asm("func_001d6a28");
void func_0019ca20(u8*) asm("func_0019ca20");
void func_0013dde8(s32) asm("func_0013dde8");
void YS__FIELD_COMMAND__reset_special_command(u8*) asm("YS__FIELD_COMMAND__reset_special_command");
extern u32 D_003527e0 asm("D_003527e0");
void YS__INDICATION__end(u8* p) asm("YS__INDICATION__end");
void YS__INDICATION__end(u8* p) {
    func_001d6a28(p);
    func_0019ca20(p + 2752);
    if (*(u32*)(*(u8**)(p + 2804) + 1164)) func_0013dde8(0);
    YS__FIELD_COMMAND__reset_special_command(p);
    *(u32*)(p + 2804) = 0;
    D_003527e0 = 0;
}
} // n001d69d0

// 001d6a28 (from src/anon/auto80_199_queue.cpp)
namespace n001d6a28 {
void func_001d6a28(u32 a0) asm("func_001d6a28");
void func_001d6a28(u32 a0) {
    u32 s16 = a0;
    func_0019d720(s16 + 2552);

    *(u32*)(s16 + 2584) = *(u32*)(s16 + 2584) & ~1u;
    *(u32*)(s16 + 32) = *(u32*)(s16 + 32) | 1u;
    *(u32*)(s16 + 2800) = *(u32*)(s16 + 2800) & ~1u;
    *(u8*)(s16 + 2808) = 0;
}
} // n001d6a28

// 001d6a80 (from src/anon/tiny_auto80_solver.cpp)
namespace n001d6a80 {
u32 YS__LOCKON__release(u32, u32, u32, u32, u32, u32, u32, u32) asm("YS__LOCKON__release");
u32 func_001d6a28(u32, u32, u32, u32, u32, u32, u32, u32) asm("func_001d6a28");
u32 func_001d6a80(u32) asm("func_001d6a80");
u32 func_001d6a80(u32 a0) asm("func_001d6a80");
u32 func_001d6a80(u32 a0) {
    u32 s0 = a0;
    ((u32(*)(u32))YS__LOCKON__release)(a0 + 2752);
    return ((u32(*)(u32))func_001d6a28)(s0);
}
} // n001d6a80

// 001d6ab0 (from src/anon/tiny_auto80_fptr4.cpp)
namespace n001d6ab0 {
void func_001d6ab0(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d6ab0");
void func_001d6ab0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r12, r13, r14, r15;
    r14 = *(u32*)((u32)r4 + (s32)(2584));
    r15 = (u32)((s32)0u + (-2));
    r13 = *(u32*)((u32)r4 + (s32)(32));
    r12 = *(u32*)((u32)r4 + (s32)(2800));
    r14 = (u32)(r14 | 0x0001u);
    r13 = (u32)(r13 & r15);
    *(u32*)((u32)r4 + (s32)(2584)) = r14;
    r12 = (u32)(r12 | 0x0001u);
    *(u32*)((u32)r4 + (s32)(32)) = r13;
    *(u32*)((u32)r4 + (s32)(2800)) = r12;
    *(u8*)((u32)r4 + (s32)(2808)) = (u8)0u;
}
} // n001d6ab0

// 001d6ae0 (from src/anon/auto80_199_queue.cpp)
namespace n001d6ae0 {
void func_001a26b8(u32 a0) asm("func_001a26b8");
void func_001d6ae0(u32 a0) asm("func_001d6ae0");
void func_001d6ae0(u32 a0) {
    u32 s16 = a0;
    if ((*(u32*)(s16 + 2800) & 0x2u) == 0) {
        func_0013b348();
        func_001bdc48(s16);
        u32 t7 = *(u32*)(s16 + 2804);
        u32 t6 = *(u32*)(t7 + 1164);
        if (t6 != 0) {
            func_001a26b8(t6);
        }
        *(u32*)(s16 + 2800) = *(u32*)(s16 + 2800) | 0x2u;
    }
}
} // n001d6ae0

// 001d6b40 (from src/anon/auto80_199_queue.cpp)
namespace n001d6b40 {
void YS__INDICATION__hide(u32 a0) asm("YS__INDICATION__hide");
void YS__INDICATION__hide(u32 a0) {
    u32 s16 = a0;
    if ((*(u32*)(s16 + 2800) & 0x2u) != 0) {
        YS__PLAYER_COMMAND__hide();
        u32 t7 = *(u32*)(s16 + 2804);
        u32 t6 = *(u32*)(t7 + 1164);
        if (t6 != 0) {
            YS__SHEET__hide(t6);
        }
        *(u32*)(s16 + 2800) = *(u32*)(s16 + 2800) & ~2u;
    }
}
} // n001d6b40

// 001d6ba0 (from src/anon/batch_wcx.cpp)
namespace n001d6ba0 {
void YS__LOCKON__exec(u8*) asm("YS__LOCKON__exec");
void YS__PLAYER_COMMAND__exec(u8*) asm("YS__PLAYER_COMMAND__exec");
void func_001d6ab0(u8*) asm("func_001d6ab0");
typedef s32 (*Fn64)(u8*);
void YS__INDICATION__exec(u8* p) asm("YS__INDICATION__exec");
void YS__INDICATION__exec(u8* p)
{
    if (!*(u8**)(p + 2804)) return;
    struct BF { u32 on : 1; };
    if ((u8)((BF*)(p + 2800))->on) YS__LOCKON__exec(p + 2752);
    YS__PLAYER_COMMAND__exec(p);
    u8 c = p[2808];
    if (!c) return;
    if (c < 2) {
        u8* o = *(u8**)(p + 2804);
        if (!(*(Fn64*)(*(u8**)o + 64))(o)) return;
    }
    if (--p[2808] == 0) func_001d6ab0(p);
}
} // n001d6ba0

// 001d6c48 (never written before)
namespace n001d6c48 {
extern u32 D_003527e0 asm("D_003527e0");
u32 func_001d6c48() asm("func_001d6c48");
u32 func_001d6c48() { return D_003527e0; }
} // n001d6c48

// 001d6c58 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6c58 {
u32 func_001d6a80(...) asm("func_001d6a80");
extern u8 D_003527e0 asm("D_003527e0");
void func_001d6c58(void) asm("func_001d6c58");
void func_001d6c58(void) {
    u32 t6 = *(u32*)((u32)&D_003527e0 + (s32)(0));
    if (t6 != 0u) {
        func_001d6a80(t6);
    }
}
} // n001d6c58

// 001d6c88 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6c88 {
u32 func_001d6ab0(...) asm("func_001d6ab0");
extern u8 D_003527e0 asm("D_003527e0");
void func_001d6c88(void) asm("func_001d6c88");
void func_001d6c88(void) {
    u32 t6 = *(u32*)((u32)&D_003527e0 + (s32)(0));
    if (t6 != 0u) {
        func_001d6ab0(t6);
    }
}
} // n001d6c88

// 001d6cb8 (from src/anon/tiny.cpp)
namespace n001d6cb8 {
void sys_table_set_sumn(u32 a0, u32 a1, u32 a2, u32 a3) asm("sys_table_set_sumn");
extern u8 D_01d5ba98 asm("D_01d5ba98");
void sys_table_set_sumn(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)&D_01d5ba98) = (u32)a0;
}
} // n001d6cb8

// 001d6cc8 (from src/anon/batch_w2361.cpp)
namespace n001d6cc8 {
struct W2361Ent { u8 d[64]; };
struct W2361Tab { u32 x; s32 n; W2361Ent e[1]; };
extern W2361Tab* D_01d5ba98 asm("D_01d5ba98");
W2361Ent* YS__SUMMON_TABLE__Each(W2361Ent* e) asm("YS__SUMMON_TABLE__Each");
W2361Ent* YS__SUMMON_TABLE__Each(W2361Ent* e) {
    if (!e) e = D_01d5ba98->e;
    else {
        e++;
        if (!(e < D_01d5ba98->e + D_01d5ba98->n)) e = 0;
    }
    return e;
}
} // n001d6cc8

// 001d6d00 (from src/anon/batch_w59.cpp)
namespace n001d6d00 {
struct Ent1d6 { u8 d[64]; };
struct Tbl1d6 { u8 hdr[8]; Ent1d6 e[1]; };
extern Tbl1d6* D_01d5ba98 asm("D_01d5ba98");
u16* YS__SUMMON_TABLE__Each(u16*) asm("YS__SUMMON_TABLE__Each");
s32 func_001d6d00(u32 id) asm("func_001d6d00");
s32 func_001d6d00(u32 id) {
    u16* e = 0;
    while ((e = YS__SUMMON_TABLE__Each(e))) {
        if (*e == id) return (Ent1d6*)e - D_01d5ba98->e + 1;
    }
    return 0;
}
} // n001d6d00

// 001d6d58 (from src/anon/tiny_auto80_queue.cpp)
namespace n001d6d58 {
extern u8* D_01d5ba98 asm("D_01d5ba98");
u8* YS__SUMMON_TABLE__Get(s32 a0) asm("YS__SUMMON_TABLE__Get");
u8* YS__SUMMON_TABLE__Get(s32 a0) {
    u8* t6;
    if (a0 <= 0) {
        goto ret0;
    }
    t6 = D_01d5ba98;
    if (*(s32*)(t6 + 4) < a0) {
        goto ret0;
    }
    return t6 + (a0 << 6) - 56;
ret0:
    return 0;
}
} // n001d6d58

// 001d6d88 (from src/anon/tiny_wrappers_imp.cpp)
namespace n001d6d88 {
u32 YS__SUMMON_TABLE__Get(u32, u32, u32, u32) asm("YS__SUMMON_TABLE__Get");
u32 func_001d6d88(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001d6d88");
extern u8 D_0032f055 asm("D_0032f055");
u32 func_001d6d88(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3;
    r4 = (u32)D_0032f055;
    return YS__SUMMON_TABLE__Get(r4, r5, r6, r7);
}
} // n001d6d88

// 001d6da8 (from src/anon/batch_w49.cpp)
namespace n001d6da8 {
u8* YS__SUMMON_TABLE__Each(u8*) asm("YS__SUMMON_TABLE__Each");
s32 func_001a3570(u16) asm("func_001a3570");
void YS__SUMMON_TABLE__MakeList(u16* out) asm("YS__SUMMON_TABLE__MakeList");
void YS__SUMMON_TABLE__MakeList(u16* out) {
    u8* n = 0;
    while ((n = YS__SUMMON_TABLE__Each(n)) != 0)
        if (func_001a3570(*(u16*)(n + 2)) > 0) *out++ = *(u16*)n;
    *out = 0;
}
} // n001d6da8

// 001d6e08 (from src/anon/batch_w28.cpp)
namespace n001d6e08 {
void YS__OBJENTRY__ReadRequest(u32, s32, u32) asm("YS__OBJENTRY__ReadRequest");
void YS__SUMMON_TABLE__read(u8* p) asm("YS__SUMMON_TABLE__read");
void YS__SUMMON_TABLE__read(u8* p) {
    u32* q = (u32*)(p + 4);
    for (s32 i = 1; i >= 0; i--) {
        u32 x = *q++;
        if (x) YS__OBJENTRY__ReadRequest(x, -1, 30);
    }
}
} // n001d6e08

// 001d6e60 (from src/anon/batch_w39.cpp)
namespace n001d6e60 {
struct S1d6 { u32 a; u32 n; };
extern S1d6* D_01d5ba98 asm("D_01d5ba98");
void YS__SUMMON_TABLE__MakeList(u16*) asm("YS__SUMMON_TABLE__MakeList");
int func_001d6e60(void) asm("func_001d6e60");
int func_001d6e60(void) {
    u16 buf[D_01d5ba98->n + 1];
    YS__SUMMON_TABLE__MakeList(buf);
    return buf[0] != 0;
}
} // n001d6e60

// 001d6ec8 (from src/anon/batch_w36.cpp)
namespace n001d6ec8 {
u8* YS__SUMMON_TABLE__Each(u8*) asm("YS__SUMMON_TABLE__Each");
s32 func_001a3570(u16) asm("func_001a3570");
s32 YS__SUMMON_LEVEL__GetMax(void) asm("YS__SUMMON_LEVEL__GetMax");
s32 YS__SUMMON_LEVEL__GetMax(void) {
    s32 n = 2;
    u8* p = 0;
    while ((p = YS__SUMMON_TABLE__Each(p)) != 0) n += func_001a3570(*(u16*)(p + 2)) > 0;
    if (n == 6) n++;
    return n;
}
} // n001d6ec8

// 001d6f28 (from src/anon/batch_w78.cpp)
namespace n001d6f28 {
s32 YS__MISSION__IsNoExp(void) asm("YS__MISSION__IsNoExp");
u8* YS__FORM_LEVEL__GetSummonTable(void) asm("YS__FORM_LEVEL__GetSummonTable");
void func_001d7000(u8, u8*) asm("func_001d7000");
void YS__LEVELUP__ShowEffectDrive(u32) asm("YS__LEVELUP__ShowEffectDrive");
extern u8 D_0032e020[] asm("D_0032e020");
extern u32 D_0034e948 asm("D_0034e948");
void func_001d6f28(s32 n) asm("func_001d6f28");
void func_001d6f28(s32 n) {
    if (n <= 0) return;
    if (YS__MISSION__IsNoExp()) return;
    u8* g = D_0032e020;
    s32 up = 0;
    *(s32*)(g + 4596) += n;
    while (1) {
        u8* e = YS__FORM_LEVEL__GetSummonTable();
        if (!e) { *(s32*)(g + 4596) = 0; break; }
        if (*(s32*)(g + 4596) < *(s32*)(e + 4)) break;
        up = 1;
        u8 lv = ++g[4150];
        *(s32*)(g + 4596) -= *(s32*)(e + 4);
        func_001d7000(lv, e);
    }
    if (up) YS__LEVELUP__ShowEffectDrive(D_0034e948);
}
} // n001d6f28

// 001d7000 (from src/anon/auto80_199_queue.cpp)
namespace n001d7000 {
void func_001b7538(u32 a0, u32 a1) asm("func_001b7538");
void func_001d7000(u32 a0, u32 a1) asm("func_001d7000");
void func_001d7000(u32 a0, u32 a1) {
    u8 buf[80];
    u32 s16 = a1;
    u32 s17 = a0;
    u32 s18 = D_0034e948;

    func_001b74b8((u32)buf);
    func_001b74c8((u32)buf, 0xc5bd);

    u32 t7 = *(u16*)(s16 + 2);
    if (t7 != 0) {
        YS__ITEM__Get(t7, 1, 0);
        func_001b7538((u32)buf, *(u16*)(s16 + 2));
    }

    YS__LEVELUP__INFO__show_summon((u32)buf, s17);
    func_001a1460(*(u32*)(s18 + 1164));
    func_001d7778();
}
} // n001d7000

// 001d7098 (from src/anon/batch_w92.cpp)
namespace n001d7098 {
void YS__RECOV__Exec(s32) asm("YS__RECOV__Exec");
void worldmap__Manager__readPack(void) asm("worldmap__Manager__readPack");
void* YS__SAVERAM_BATTLE__get_partram(void*, s32) asm("YS__SAVERAM_BATTLE__get_partram");
void func_00188bf8(void*, s32) asm("func_00188bf8");
void func_00189028(void*, s32, s32, s32) asm("func_00189028");
extern s32 D_0034ece8 asm("D_0034ece8");
extern u8 D_0032e020 asm("D_0032e020");
void YS__MISSION__OptionInit(s32 id) asm("YS__MISSION__OptionInit");
void YS__MISSION__OptionInit(s32 id) {
    switch (id) {
    case 12:
        YS__RECOV__Exec(1);
        D_0034ece8 = 4;
        worldmap__Manager__readPack();
        break;
    case 50: case 51: case 52:
        D_0034ece8 = 3;
        break;
    case 176: case 179: case 184:
        func_00188bf8(YS__SAVERAM_BATTLE__get_partram(&D_0032e020, 1), 41);
        break;
    case 182: case 183: case 186: case 296: case 297: case 298:
        func_00188bf8(YS__SAVERAM_BATTLE__get_partram(&D_0032e020, 1), 384);
        break;
    case 187:
        func_00189028(&D_0032e020, 1, 41, 0);
        break;
    case 189:
        func_00188bf8(YS__SAVERAM_BATTLE__get_partram(&D_0032e020, 1), 43);
        break;
    }
}
} // n001d7098

// 001d71f0 (from src/anon/batch_w4.cpp)
namespace n001d71f0 {
void worldmap__Manager__read(void) asm("worldmap__Manager__read");
void YS__MISSION__OptionRead(s32 a) asm("YS__MISSION__OptionRead");
void YS__MISSION__OptionRead(s32 a) {
    if (a == 12) worldmap__Manager__read();
}
} // n001d71f0

// 001d7218 (from src/anon/batch_wcx2.cpp)
namespace n001d7218 {
void Ti__MGOarashi__init(s32, s32) asm("Ti__MGOarashi__init");
void func_002d6f28(s32, s32) asm("func_002d6f28");
void Ti__MGJump__init(s32, s32) asm("Ti__MGJump__init");
void worldmap__Manager__initialize(void) asm("worldmap__Manager__initialize");
void YS__LIGHTCYCLE__Init(void) asm("YS__LIGHTCYCLE__Init");
void Ti__MG_ALEscape__init(s32) asm("Ti__MG_ALEscape__init");
void Ti__MG_EHSidecar__init(s32) asm("Ti__MG_EHSidecar__init");
void YS__MISSION__OptionStart(s32 k) asm("YS__MISSION__OptionStart");
void YS__MISSION__OptionStart(s32 k)
{
    switch (k) {
    case 3: Ti__MGOarashi__init(1, 0); break;
    case 4: func_002d6f28(1, 0); break;
    case 5: Ti__MGJump__init(1, 0); break;
    case 12: worldmap__Manager__initialize(); break;
    case 50:
    case 51:
    case 52: YS__LIGHTCYCLE__Init(); break;
    case 58: Ti__MGOarashi__init(0, 0); break;
    case 59: func_002d6f28(0, 0); break;
    case 60: Ti__MGJump__init(0, 0); break;
    case 226: Ti__MG_ALEscape__init(0); break;
    case 255: Ti__MGOarashi__init(2, 0); break;
    case 256: func_002d6f28(2, 0); break;
    case 257: Ti__MGJump__init(2, 0); break;
    case 271:
    case 310: Ti__MG_EHSidecar__init(0); break;
    case 349: Ti__MGJump__init(2, 0); break;
    case 367: Ti__MG_ALEscape__init(0); break;
    }
}
} // n001d7218

// 001d7380 (from src/anon/batch_w51.cpp)
namespace n001d7380 {
void worldmap__Manager__exit(void) asm("worldmap__Manager__exit");
void YS__PARTRAM__pop_weapon(u32, u32) asm("YS__PARTRAM__pop_weapon");
u32 YS__SAVERAM_BATTLE__get_partram(void*, u32) asm("YS__SAVERAM_BATTLE__get_partram");
extern u8 D_0032e020[] asm("D_0032e020");
void YS__MISSION__OptionEnd(s32 a0) asm("YS__MISSION__OptionEnd");
void YS__MISSION__OptionEnd(s32 a0) {
    switch (a0) {
    case 12:
        worldmap__Manager__exit();
        break;
    case 176:
    case 181:
    case 182:
    case 183:
    case 185:
    case 186:
    case 189:
    case 296:
    case 297:
    case 298:
        YS__PARTRAM__pop_weapon(YS__SAVERAM_BATTLE__get_partram(D_0032e020, 1), 2);
        break;
    }
}
} // n001d7380

