#include "../common/types.h"

// ---- 00124a40
namespace n00124a40 {
struct VObj;
typedef u8* (*GetFn)(VObj*);
typedef s32 (*CountFn)(VObj*);
struct VObj { void** vt; };
extern "C" {
void func_00124848(u8*, s32, u32);
void func_00124a40(u8* p);  // 0x00124a40: definition moved into src/anon/unit_00123990.cpp
}
}

// ---- 00135ad0
namespace n00135ad0 {
extern "C" {
s32 YS__OBJ__is_exist(u32);
struct List { u8 pad[12]; s32 count; u32 items[32]; };

// 00135ad0: moved to src/naka/libkn/obj_observer.cpp
}
}

// ---- 00140e30
namespace n00140e30 {
extern "C" {
void wtarget_00140e30(u32 a, u32 b, u32 c, u32 d) asm("_Z16wtarget_00140e30jjjj");
extern f32 D_004573f8[];
void dk__ObjCamera__setDefaultFovRoll(u8*);  // copy_float_220_to_48
void func_0013f608(u8*);
void func_0013fd78(u8*);
static inline f32 Get(s32 i)
{
    return D_004573f8[i];
}
void wtarget_00140e30(u32 a, u32 b, u32 c, u32 d);  // 0x00140e30: definition moved into src/anon/unit_0013fca8.cpp
}
}

// ---- 00149de0
namespace n00149de0 {
extern "C" {
extern u8 D_0032bae0;
s32 func_00242ea8(void);
s32 func_001051a0(u8*, u8*);
void func_001703a8(s32);
void worldmap__Manager__readPackEnable(void);
void worldmap__Manager__readPackDisable(void);
// 00149de0: moved to src/harata/libdk/area.cpp
}
}

// ---- 00151c70
namespace n00151c70 {
extern "C" {
struct VObj { void** vt; };
typedef void (*VFn)(void*);
struct Elem { void** vt; u8 pad[392]; u32 f396; u32 f400; u8 pad2[4]; };
struct Own { void** vt; u8 pad[44]; u8 sub[792]; Elem e[5]; };
s32 func_00139d78(void*);
void func_00139510(void*);
void func_001396b0(void*);
void func_0031a260(void*, s32);
void dk__MISSION_GAUGE__forceLeave(Own* p);  // 0x00151c70: definition moved into src/anon/unit_0014ecb8.cpp
}
}

// ---- 00155568
namespace n00155568 {
extern "C" {
u8* func_0013d7f0(void);
s32 func_0013dda0(s32);
void func_00138c10(u8*, s32);
u32 dk__GAUGE_FRIEND__getBaseSqNum(u8*);  // field24_state_code
u32 func_0023aa98(u8*);
void func_00138c40(u8*, s32, u32);
// 00155568: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_FRIEND__upDown(u8* p);
}
}

// ---- 001559e8
namespace n001559e8 {
extern "C" {
void func_00139598(u8*);
void func_001395a8(u8*);
s32 func_00155830(u32, f32*, f32*, f32*);
void YI__SEQUENCE__SetScaleY(u8*, f32);  // obj_set_float312_and_flags
void func_00138d30(u8*, f32);
void func_00138c68(u8*, s32, s32);
// 001559e8: moved to src/anon/unit_00153ea0.cpp
void dk__GAUGE_PLAYER__createBar(u8* p, u32 a, s32 idx);
}
}

// ---- 0016cab8
namespace n0016cab8 {
extern "C" {
struct VObj { void** vt; };
typedef void (*RelFn)(VObj*, u32);
struct Node { u8 pad[20]; u32 h20; u32 h24; u8 pad28[8]; u32 f36; Node* next; Node* child; u8 pad48[4]; u32 f52; };
extern VObj* D_004f6288;
extern u8 D_0034dbf8;
void stream_init_fields(Node*, u32, s32, s32);  // stream_init_fields
void func_001da558(Node*, void*, s32, s32);
void func_0016c7d8(Node*);
void vm_refcount_release(u32);
void func_0016ce90(Node*);
void YS__VM__dtor(Node* p);
static inline void Kill(Node* c)
{
    if (c) {
        YS__VM__dtor(c);
        func_0016c7d8(c);
    }
}
// 0016cab8: moved to src/anon/unit_0016c770.cpp
}
}

// ---- 0017e720
namespace n0017e720 {
extern "C" {
extern f32 D_0034ebb8;
extern f32 D_00349e10;
extern u8* D_00352130;
u32 func_001a8bd0(s32);
u32 func_001a8c10(u32, s32);
s32 func_0017e668(u32);
u8* YS__SHEET__AllocPart(u32, s32);  // state_dispatch_0_1_14
void YS__SHEET__add_hp(u8*, s32, s32, s32);
void YS__SHEET__Free(u8*);
// 0017e720: moved to src/yasui/libys/friend.cpp
}
}

// ---- 0017f178
namespace n0017f178 {
extern "C" {
struct Nd { u32 h; u32 f4; u32 f8; u8 p12[12]; u32 f24; u8 p28[120]; Nd* child; u8 p152[4]; Nd* next; u8 p160[80]; u32 f240; u8 p244[8]; u32 f252; u32 f256; };
s32 func_001a9798(u32);
u32 YS__MOTION__start_id(Nd*, u32);
s32 YS__MOTION__start_motion(Nd*, u32, f32, f32);
u32 func_0017eda8(Nd*, u32);
void func_00180800(Nd*, u32);
s32 func_0017f178(Nd* p, u32 a, f32 x, f32 y);
static inline Nd* Next(Nd* p, Nd* c)
{
    if (!c) return p->child;
    return c->next;
}
// 0017f178: moved to src/yasui/libys/motion.cpp
}
}

// ---- 00186a90
namespace n00186a90 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    u32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QWord Scale(const QWord& a, f32 k)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline f32 Normalize(QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct Ent { u8 pad[1164]; u8* tgt; u8 pad2[2768 - 1168]; QWord dir; f32 f2784; };
extern "C" {
void YS__BTLOBJ__set_hitback(Ent* p, QWord* v, f32 k) asm("_Z23YS__BTLOBJ__set_hitbackjjjj");
s32 YS__OBJ__can_hitback(Ent*);
// 00186a90: moved to src/anon/unit_00185d10.cpp
}
}

// ---- 0018ba28
namespace n0018ba28 {
extern "C" {
void func_0018c438(u8*);
void func_0018bfa0(u8*, u8*, f32);
void func_0018ba28(u8* a, u8* b);  // 0x0018ba28: definition moved into src/yasui/libys/npc.cpp
}
}

// ---- 0019aec0
namespace n0019aec0 {
extern "C" {
extern u8 D_0034f250;
s32 func_0019ac30(void*, u16);
void func_001956e8(void*, u16);
struct Rec { u8 pad[30]; u16 id; u8 pad2[16]; u8 lv; u8 pad3[15]; };
struct Def { u8 pad[72]; u8 kind; u8 pad2[63]; };
struct Tbl { u8 pad[4]; u16 count; u8 pad2[2]; Def d[1]; };
struct Own { u8 pad[8]; Tbl* tbl; u8 pad2[20]; u8 lv; u8 pad3[3]; Rec* recs; };
void YS__UNIT_GROUP__check_levelup(Own* p, s32 lv);  // 0x0019aec0: definition moved into src/anon/unit_00199688.cpp
}
}

// ---- 001a5c88
namespace n001a5c88 {
extern "C" void YS__VM__dtor(void*);
struct Node {
    ~Node() { YS__VM__dtor(this); }
    static void operator delete(void*) asm("func_0016c7d8");
};
extern "C" {
struct Obj { Node* node; u8 pad[4]; f32 f8; Obj* next; };
struct List { Obj* head; Obj* tail; };
extern List D_01c6cb20;
void func_001826c8(f32);
// 001a5c88: moved to src/yasui/libys/magic.cpp
}
}

// ---- 001b0250
namespace n001b0250 {
extern "C" {
struct Obj;
typedef u32 (*MkFn)(Obj*, s32, u32);
struct Obj { void** vt; u32 f4; s32 id; u32 f12; u32 h16; u32 f20; u32 h24; };
void func_001b0330(Obj*);
s32 YS__VOICE__is_play(Obj*);  // is_field16_set
u32 YS__OBJ__get_pos(u32);  // obj_get_attach_or_alt
s32 SOUND__isPlaySe(u32);
s32 YS__OBJ__is_exist(u32);
void SOUND__setPosSe(u32, u32);
void YS__VOICE__exec(Obj* o);  // 0x001b0250: definition moved into src/anon/unit_001ada38.cpp
}
}

// ---- 001b2618
namespace n001b2618 {
extern "C" {
struct Pt { f32 x, y, z; };
struct Src { u16 f0; u16 n; u8 pad[4]; Pt p[1]; };
Src* YS__UNIT__GetPath(void);
u8* func_001050d8(s32);
void func_001b2380(u8*, u16);
void func_001b2520(u8*, f32*);
// 001b2618: moved to src/anon/unit_001b1d20.cpp
}
}

// ---- 001bec68
namespace n001bec68 {
extern "C" {
void func_001bc778(u8*);
u8* func_00176b20(s32);
s32 YS__OBJ__is_exist(u8*);
u32 func_0016a070(u8*);
u32 YS__OBJPART__GetTargetCommand(u32);
void YS__COMMAND_MENU__add(u8*, u32, s32, s32);
void YS__FIELD_COMMAND__make(u8* p);  // 0x001bec68: definition moved into src/anon/unit_001bc568.cpp
}
}

// ---- 001c1fe0
namespace n001c1fe0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    u32 v[4];
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline QWord Scale(const QWord& a, f32 k)
{
    QWord r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline void ScaleIn(QWord* a, f32 k)
{
    asm volatile("lqc2 $vf1, 0(%0)\n\tmfc1 $8, %1\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(a), "f"(k) : "$8", "memory");
}
static inline QWord Sub(const QWord& a, const QWord& b)
{
    QWord r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline f32 Normalize(QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
struct VObj { void** vt; };
typedef QWord (*PosFn)(VObj*);
extern "C" {
QWord YS__OBJ__get_center_pos(u8*);
void func_0016aef0(u8*, QWord*);
// 001c1fe0: moved to src/anon/unit_001c0638.cpp
void YS__ACTION_TORNADO__SetDir(u8* p);
}
}

// ---- 001d4ae0
namespace n001d4ae0 {
extern "C" {
extern char D_0036e4a0[];
extern char D_0036e4b0[];
extern char D_0036e4c0[];
void func_00190878(u8*, u32, s32);
void YS__COMMAND_MENU__make_by_table(u32, const char*, s32, u8*);
s32 YS__SPECIAL_COMMAND__make_skateboard_menu(u8* a, u8* b, u32 c);  // 0x001d4ae0: definition moved into src/anon/unit_001d3c08.cpp
}
}

// ---- 001fbb98
namespace n001fbb98 {
extern "C" {
extern u8* D_01d9e6e0;
extern u8 D_00354be0;
void sceVu0CopyVector(u8*, void*);  // memcpy16
void func_001fbab8(u8*, s32, s32);
void pppKeLnsFlsTDraw(u8* a, u8* col, u8* c);  // 0x001fbb98: definition moved into src/anon/unit_001fb350.cpp
}
}

// ---- 00201bb0
namespace n00201bb0 {
extern "C" {
extern u8* D_01d9e6e8;
extern u8 D_01d9e6f0;
void sceVu0ApplyMatrix(f32*, void*, f32*);
void func_00201bb0(u8* p, f32* v1, f32* v2);  // 0x00201bb0: definition moved into src/anon/unit_00201bb0.cpp
}
}

// ---- 00202c20
namespace n00202c20 {
extern "C" {
void func_00202c20(u8* p, s32* x, s32* w, s32* y, s32* h);  // 0x00202c20: definition moved into src/anon/unit_002029a0.cpp
}
}

// ---- 00226978
namespace n00226978 {
extern "C" {
extern u8 D_0035de14;
extern u8 D_0035de15;
extern u32 D_0035de80;
extern u32 D_0035de84;
extern u32 D_0035de88;
extern u8 D_0035de0c;
extern u32 D_0035db10;
extern u32 D_0035db14;
extern u32 D_0035db18;
extern u32 D_0035de30;
extern u32 D_0035de34;
extern u32 D_0035de38;
extern u32 D_0035de3c;
struct St { u32 a, b, c, d, e, f; f32 g; u32 h, i, j; };
extern St D_0035db20;
extern u8 D_0035de44;
extern f32 D_0035de48;
extern u32 D_0035de40;
void func_00227108(s32);
void func_00226968(void);
void func_00226ee8(s32);
void func_00226f90(void);
void func_00226fa8(void);
void sa__EVENT__Init(void);
void func_00226978(void);  // 0x00226978: definition moved into src/anon/unit_00224780.cpp
}
}

// ---- 00227b00
namespace n00227b00 {
extern "C" {
struct Ent { u32 type; s32 state; u8 pad[24]; char name[16]; char sub[16]; u8 pad2[20]; };
extern Ent* D_0035dcf0;
s32 strcmp(const char*, const char*);  // strcmp
Ent* sa__EVENT__get_read_wk_by_name_sub(const char* name, u32 type, const char* sub);  // 0x00227b00: definition moved into src/anon/unit_00224780.cpp
}
}

// ---- 0024d6c8
namespace n0024d6c8 {
extern "C" {
extern u32 D_0035edcc;
extern u32 D_0035edd0;
extern u32 D_0035edd4;
extern u32 D_0035edd8;
extern u32 D_0035eddc;
s32 func_00287bc0(void);
void Tz__MenuBase__SaveMode(void);  // copy_globals_3words
s32 func_00287db0(void);
s32 func_0028acc8(u32);
s32 func_00139d78(u32);
void MENU__pauseExit(void);
void ttpt_ctrl_sel(void);
void Tz__TTPT__CtrlTop(void);
s32 Tz__TTPT__Control(void);  // 0x0024d6c8: definition moved into src/anon/unit_0024cda8.cpp
}
}

// ---- 0028b520
namespace n0028b520 {
extern "C" {
void func_0028d980(u8*, u32, u32, u32, u32, u32, s32, u32, s32);
void Tz__LaySeqMess__SetLayNum(u8*, u32);
void Tz__LaySeqMess__SetSeqNum(u8*, u32);
u8* func_0023f1b0(u32);
u32 YI__LAYOUT__SearchSequence(u8*, s32, s32);
void func_0028dd28(u8*, u32);
void Tz__LaySeqMess__create(u8* p, u32 a, u32 b, u32 c, u32 id, u32 x, u32 y, u32 z, u32 w);  // 0x0028b520: definition moved into src/anon/unit_00288b00.cpp
}
}

// ---- 00293cb8
namespace n00293cb8 {
extern "C" {
extern const char* D_0035f508[];
extern const char* D_0035f500;
extern const char* D_0035f504;
void func_00253b30(char*, const char*);
void strcat(char*, const char*);
void Tz__JMData__MakeFname(char* buf, s32 k, const char* s);  // 0x00293cb8: definition moved into src/anon/unit_00292e60.cpp
}
}

// ---- 002969e0
namespace n002969e0 {
extern "C" {
extern u32 D_0035f58c;
extern u8 D_0035f590;
void func_0023f900(u32);
s32 func_00292630(void);
s8* func_00276568(void);
s32 func_00287bc0(void);
u32 Tz__JmWorldSel__GetId2Info(s32);
s32 func_002941d8(u32);
u32 get_global_36f598(void);  // get_global_36f598
u32 get_global_36f594(void);  // get_global_36f594
u32 func_00293db8(s32, u32);
void func_0023fa08(u32, u32);
void Tz__JmReport__FileAlloc(void);  // 0x002969e0: definition moved into src/anon/unit_00295d28.cpp
}
}

// ---- 0029daa0
namespace n0029daa0 {
extern "C" {
extern u8* D_0035f5b0;
extern u32 D_0035f200;
s32 func_00139d78(u8*);
s32 func_0028b040(u32);
s32 func_0028afa8(u32);
void func_00139570(u8*);
void func_00139580(u8*);
void Tz__JmDic__ChkScrollMark(void);  // 0x0029daa0: definition moved into src/anon/unit_0029d008.cpp
}
}

// ---- 002aad58
namespace n002aad58 {
extern "C" {
struct Flags { u8 pad[148]; u32 bits[8]; };
extern Flags* D_0035f610;
Flags* func_002a9d68(void);
static inline s32 TestBit(u32* bits, u32 i)
{
    return bits[i >> 5] & (1 << (i & 31));
}
s32 Tz__JmNewInfo__isQuestHist(s32 n);  // 0x002aad58: definition moved into src/anon/unit_002a99c8.cpp
}
}

// ---- 002b1af0
namespace n002b1af0 {
extern "C" {
extern u8* D_0035f634;
extern s32 D_0035f3d4;
extern u32 D_0035f14c;
extern u32 D_0035f148;
extern u32 D_0035f210;
extern u8* D_0035f638;
u32 func_002766d0(void);
void func_0028d980(u8*, s32, u32, u32, u32, s32, s32, s32, s32);
void func_00139620(u8*);
void func_0028dcc0(u8*, u32);
u32 func_00192048(s32);
u16* Tz__JmPuzzle__GetImageInfo(s32);  // list_entry_by_index_checked
u32 func_001a37e8(u16, s32);
void func_00192e50(u32, u8*, s32, u32);
void func_002b1af0(void);  // 0x002b1af0: definition moved into src/anon/unit_002b0950.cpp
}
}

// ---- 002bed48
namespace n002bed48 {
extern "C" {
extern u8 D_00361980[];
void menu__Widget__ctor(u8*);  // obj_ctor_3637e0
u8* func_001050d8(s32);
void func_001ad0f8(u8*, u32, s32);
void func_001ad330(u8*, u32);
void worldmap__MessageWidget__MessageWidget(u8* p, s32 kind, u32 c);  // 0x002bed48: definition moved into src/anon/unit_002bebd0.cpp
}
}

// ---- 002bf098
namespace n002bf098 {
extern "C" {
extern u8 D_00363880[];
extern u8 D_003619a8[];
extern u8* D_00361998;
extern u8 D_002bf308;
u32 func_001050c8(void);
void menu__Widget__ctor(u8*);  // obj_ctor_3637e0
void YI__IMAGE_FREEZE__IMAGE_FREEZE(u8*);  // obj_ctor_36eac8
void YI__LAYOUT__LAYOUT(u8*);  // obj_ctor_36eae8
u32 worldmap__Manager__get2ldFile(void);
u32 func_001708f8(u32, s32);
u8* bar_find_nth(u32, s32, s32);  // entry_array_find_nth
void func_002ef1f8(u8*, u32, u32);
void func_00102c18(s32, s32, void*);
void worldmap__RootWindow__RootWindow(u8* p);  // 0x002bf098: definition moved into src/anon/unit_002bebd0.cpp
}
}

// ---- 002c3280
namespace n002c3280 {
extern "C" void func_00288b00(void*);
struct Obj {
    ~Obj() { func_00288b00(this); }
    static void operator delete(void*) asm("Tz__Select__Free");
};
struct Self;
typedef void (*DelFn)(Self*);
struct Self { void** vt; };
extern "C" {
void func_00170950(u32);
void func_002c5f60(void);
u32 func_002c6218(void);
void worldmap__CameraManager__remove(u32, s32);
void dk__WM_EXIT__jumpField(u8*);
void pad_set_button_map(s32);
s32 func_002c5120(u8*);
void func_001384a0(s32);
void func_0014f2b0(void);
void dk__WM_LANDING__destroy(u8* p);  // 0x002c3280: definition moved into src/anon/unit_002c2228.cpp
}
}
