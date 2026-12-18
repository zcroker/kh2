/*
 * System overview: IOP module loading and game pad input (YS::PAD, YS::HARDPAD).
 * What it does in the game: at boot, reboots the IOP and loads the IRX driver modules from the disc
 *   or from memory (and can unload them); every frame, reads both controllers, applies the button map
 *   (with region-dependent button swaps), normalises the analog sticks, and keeps pressed, released
 *   and auto-repeat button states for the two logical pads the game reads.
 * Main functions: func_001672c8 / sif_load_module_from_path (module load), func_00167468 (unload),
 *   iop_reboot_and_load_modules; YS__PAD__clear, pad_update_button_state, pad_read_port,
 *   pad_remap_port, pad_update_logical, YS__HARDPAD__get_stick_value, pad_set_button_map,
 *   pad_unlock_all.
 * Globals: pad_ports and pad_ports_logical, str_cdrom0_root, ys_cd_callback_buffer.
 * Connections: the sceSif/sceCd/scePad libraries from the SDK.
 */
#include "../common/types.h"

// Pad and IOP module start-up (0x167358-0x168218): IRX loading from cdrom0:, the two DualShock2 pad
// slots (0x34d3c0, 384 B each) with their button-mapping filters (0x34d6c0, 96 B each), the
// mapping-table stack and the static init of both slot arrays. Incl. the never-written functions
// 0x167468 (load a file through the IOP), 0x167c10 / 0x168040 (slot "active" tests) and the
// getter 0x167fb8. Each function keeps the declarations of the source it was matched in
// (namespace pN); every symbol is bound by asm label.

extern "C" s32 strlen(const char*);
extern "C" s32 toupper(s32 c);

// ---- globals (.data 0x34d3c0) ----
void PadClear_g(void*, u64) asm("_Z14YS__PAD__clearjjjj");
void PadList_g(void*) asm("_Z13zero_one_wordPv");
inline void* operator new(unsigned int, void* p) { return p; }
struct PadQ { u8 b[16]; ~PadQ() {} } __attribute__((aligned(16)));
struct PadBase {
    u64 m[4];
    PadQ v[2];
    u32 x40;
    PadBase() { PadClear_g(this, 0); }
};
struct PadSlot : PadBase { u8 pad[384 - 80]; };
struct PadFilter : PadBase {
    u32 x44;
    u32 x48;
    u32 x4c;
    u8 pad50[16];
    PadFilter() { x44 = 0; PadList_g(&x48); x4c = 0; }
};
PadSlot pad_ports[2];
// Logical pad as pad_update_logical / pad_unlock see it (same layout as PadFilter).
struct PadPortView {
    u8 pad_0x0[0x48];
    s32 connected;   // 0x48 (p11::Pad::connected)
};
struct PadLogical {
    u64 btn;              // 0x0
    u8 pad_0x8[0x3c];
    PadPortView* port;    // 0x44 (PadFilter::x44)
    u32 flags;            // 0x48 (PadFilter::x48) bit 0 locked, bit 1 take the remapped buttons
};
typedef char check_PadPortView_connected[((u32)&((PadPortView*)0)->connected == 0x48) ? 1 : -1];
typedef char check_PadLogical_port[((u32)&((PadLogical*)0)->port == 0x44) ? 1 : -1];
typedef char check_PadLogical_flags[((u32)&((PadLogical*)0)->flags == 0x48) ? 1 : -1];
PadFilter pad_ports_logical[2];
s32 pad_button_map_depth = 0;

// ---- file statics (.bss 0x4f4250) ----
static u8 s_cdCbBuf[0x1000] asm("ys_cd_callback_buffer") __attribute__((used));
static s32 s_tableIdx asm("ys_pad_button_map_index") __attribute__((used));
static u32 s_tableStack[4] asm("pad_button_map_stack") __attribute__((used));
static f32 s_deadZone asm("ys_pad_stick_dead_zone") __attribute__((used, aligned(4)));
static f32 s_repeatDelay asm("ys_pad_repeat_delay") __attribute__((used, aligned(4)));
static f32 s_repeatRate asm("ys_pad_repeat_interval") __attribute__((used, aligned(4)));

// 001672c8: first function of this file (buffer alloc + SIF DMA + free), never written before
namespace p_1672c8 {
void* sceSifAllocIopHeap(u32) asm("sceSifAllocIopHeap");
s32 sifcmd_set_dma(void*, s32) asm("sifcmd_set_dma");
void sceSifLoadModuleBuffer(void*, u32, u32) asm("sceSifLoadModuleBuffer");
void sceSifFreeSysMemory(void*) asm("sceSifFreeSysMemory");
struct DmaT { u32 src; void* dst; u32 size; u32 attr; };
// Loads an IOP module from an EE memory buffer: copies it to IOP memory by DMA, loads
// it, then frees the copy.
void func_001672c8(u32 src, s32 n, u32 a, u32 b) asm("func_001672c8");
void func_001672c8(u32 src, s32 n, u32 a, u32 b) {
    u32 size = n << 4;
    void* buf = sceSifAllocIopHeap(size);
    DmaT d;
    d.src = src;
    d.dst = buf;
    d.size = size;
    d.attr = 0;
    sifcmd_set_dma(&d, 1);
    sceSifLoadModuleBuffer(buf, a, b);
    sceSifFreeSysMemory(buf);
}
}

// 00167358 (src/anon/batch_w250.cpp)
namespace p0 {
extern char str_cdrom0_root[] asm("str_cdrom0_root");
char* strcpy(char*, const char*) asm("strcpy");
char* strcat(char*, const char*) asm("strcat");
s32 sceSifLoadModule(char*, u32, u32) asm("sceSifLoadModule");
// Loads an IOP module (IRX) from the disc, building an upper-case cdrom0 path with
// backslashes and retrying until it loads.
void sif_load_module_from_path(u32 a0, u32 a1, u32 a2, u32) asm("_Z25sif_load_module_from_pathjjjj");
void sif_load_module_from_path(u32 a0, u32 a1, u32 a2, u32) {
  char buf[256];
  strcpy(buf, str_cdrom0_root);
  strcat(buf, (const char*)a0);
  s32 n0 = strlen(str_cdrom0_root);  // strlen
  s32 n = strlen(buf);  // strlen
  for (s32 i = n0; i < n; i++) {
    char* p = &buf[i];
    if (*p == '/') *p = '\\';
    else *p = toupper(*p);
  }
  while (sceSifLoadModule(buf, a1, a2) < 0) {}
}
}  // namespace p0

// 00167448 (src/anon/tiny_wrappers_more.cpp)
namespace p1 {
u32 sif_load_module_from_path(u32, u32, u32, u32) asm("sif_load_module_from_path");
u32 iop_load_module(u32 a0, u32 a1, u32 a2, u32 a3) {
    return sif_load_module_from_path(a0, 0x00000000u, 0x00000000u, a3);
}
}  // namespace p1

// 00167468 (never written): read a file through the IOP file server.
namespace p2 {
s32 sceSifSearchModuleByName(const char*) asm("sceSifSearchModuleByName");
void sceSifStopModule(s32, u32, u32, void*) asm("sceSifStopModule");
void sceSifUnloadModule(s32) asm("sceSifUnloadModule");
// Stops and unloads the IOP module with the given name if it is loaded.
void func_00167468(const char* path, u32 a1, u32 a2) {
    u8 st[16];
    s32 fd = sceSifSearchModuleByName(path);
    if (fd >= 0) {
        sceSifStopModule(fd, a1, a2, st);
        sceSifUnloadModule(fd);
    }
}
}  // namespace p2

// 001674c8 (src/anon/batch_w8015.cpp)
namespace p3 {
void iop_load_module(const char*) asm("iop_load_module");
void sceCdInitEeCB(s32, void*, s32) asm("sceCdInitEeCB");
void sceCdInit(s32) asm("sceCdInit");
void cdvd_scmd34_call(s32) asm("cdvd_scmd34_call");
void sceSifInitRpc(s32) asm("sceSifInitRpc");
void sceFsReset() asm("sceFsReset");
s32 sceSifSyncIop() asm("sceSifSyncIop");
s32 sceSifRebootIop(const char*) asm("sceSifRebootIop");
extern u8 ys_cd_callback_buffer[] asm("ys_cd_callback_buffer");

// IRX module load list. The two pad2/ds2o.irx loads are a 2-iteration loop:
// gcc fully unrolls it and hoists only %hi of the string into s0.
void iop_reboot_and_load_modules(void) {
    sceSifInitRpc(0);
    sceFsReset();
    sceCdInit(0);
    cdvd_scmd34_call(2);
    while (sceSifRebootIop("cdrom0:\\IOPRP300.IMG") == 0) {}
    while (sceSifSyncIop() == 0) {}
    sceSifInitRpc(0);
    sceCdInit(0);
    sceCdInitEeCB(10, ys_cd_callback_buffer, 0x1000);
    cdvd_scmd34_call(2);
    iop_load_module("sio2man.irx");
    iop_load_module("sio2d.irx");
    iop_load_module("dbcman.irx");
    for (int i = 0; i < 2; i++) iop_load_module("pad2/ds2o.irx");
    iop_load_module("mcman.irx");
    iop_load_module("mcserv.irx");
    iop_load_module("libsd.irx");
    iop_load_module("libssl.irx");
}
}  // namespace p3

// 16 bytes: the float literals after it sit 8-aligned in retail.
extern "C" const char str_cdrom0_root[16] = "cdrom0:\\";

// 001675b0 (src/anon/batch_w39.cpp)
namespace p4 {
void pad_set_repeat_timing(f32, f32, f32) asm("pad_set_repeat_timing");
void pad_init_ports(void) asm("pad_init_ports");
void pad_init_logical(void) asm("pad_init_logical");
void pad_alarm_update(void) asm("pad_alarm_update");
extern u32 D_0032b91c asm("D_0032b91c");
void func_00102788(u32, u32, u32, void (*)(void)) asm("func_00102788");
// Pad start-up: sets key repeat timing, sets up the ports and logical pads, then starts the pad update alarm.
void pad_system_init(void) {
    pad_set_repeat_timing(60.0f, 30.0f, 4.0f);
    pad_init_ports();
    pad_init_logical();
    func_00102788(D_0032b91c, 0, 0x1adb0, pad_alarm_update);
}
}  // namespace p4

// 00167618 (src/anon/tiny_jal_tail_wrappers.cpp)
namespace p5 {
u32 pad_read_all_ports() asm("pad_read_all_ports");
u32 pad_update_logical_all() asm("pad_update_logical_all");
u32 pad_alarm_update(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u;
    r2 = pad_read_all_ports();
    return pad_update_logical_all();
}
}  // namespace p5

// 00167638 (src/anon/batch_w3.cpp)
namespace p6 {
extern f32 ys_pad_stick_dead_zone asm("ys_pad_stick_dead_zone");
extern f32 ys_pad_repeat_delay asm("ys_pad_repeat_delay");
extern f32 ys_pad_repeat_interval asm("ys_pad_repeat_interval");
// Sets the pad key repeat timing.
void pad_set_repeat_timing(f32 x, f32 y, f32 z) {
    ys_pad_stick_dead_zone = x;
    ys_pad_repeat_delay = y;
    ys_pad_repeat_interval = z;
}
}  // namespace p6

// 00167658 (src/anon/batch_w28.cpp)
namespace p7 {
// Clears a pad: masks its button words, zeroes its stick values and counters.
void YS__PAD__clear(u32, u64, u32, u32) asm("_Z14YS__PAD__clearjjjj");
void YS__PAD__clear(u32 a, u64 m, u32, u32) {
    u64* p = (u64*)a;
    p[0] &= m;
    p[1] &= m;
    p[2] &= m;
    p[3] &= m;
    ((PadBase*)a)->x40 = 0;
    asm volatile("vsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)" : : "r"(a + 32) : "memory");
    asm volatile(".set noreorder\n\tvsub.xyzw $vf1, $vf0, $vf0\n\tsqc2 $vf1, 0(%0)\n\t.set reorder" : : "r"(a + 48) : "memory");
}
}  // namespace p7

// 001676b0 (src/anon/sweep_001676b0_nsa.cpp)
namespace p8 {
extern f32 dk_vsync_func_frame_time asm("dk_vsync_func_frame_time");
extern f32 ys_pad_repeat_delay asm("ys_pad_repeat_delay");
extern f32 ys_pad_repeat_interval asm("ys_pad_repeat_interval");
typedef struct S2 { s64 cur, trg, rel, rep; u8 pad[0x20]; f32 t; } S2;
// Updates pad button state: pressed, released and auto-repeat with initial and repeat
// delays.
void pad_update_button_state(S2* p, s64 v) {
    s64 x;
    p->rep = 0;
    x = p->cur ^ v;
    p->cur = v;
    p->trg = x & v;
    p->rel = x & ~v;
    if (p->trg) { p->t = ys_pad_repeat_delay; p->rep = p->trg; return; }
    if (v) {
        p->t -= dk_vsync_func_frame_time;
        if (p->t <= 0.0f) { p->t = ys_pad_repeat_interval; p->rep = v; }
    }
}
}  // namespace p8

// 00167728 (src/anon/tiny_jal_wrappers_reloc.cpp)
namespace p9 {
u32 scePad2CreateSocket(u32, u32, u32, u32) asm("scePad2CreateSocket");
extern u8 D_0034d7b0 asm("D_0034d7b0");
// Opens pad port `a1`: clears the pad state and creates its pad socket.
u32 pad_port_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    *(u8*)((u32)r4 + (s32)(69)) = (u8)0u;
    r15 = (u32)&D_0034d7b0;
    *(u8*)((u32)r4 + (s32)(68)) = (u8)0u;
    r14 = (u32)(r5 << 5);
    *(u32*)((u32)r4 + (s32)(72)) = 0u;
    r16 = r4;
    r14 = (u32)(r14 + r15);
    r5 = (u32)((s32)r4 + (128));
    r4 = r14;
    r2 = scePad2CreateSocket(r4, r5, r6, r7);
    *(u32*)((u32)r16 + (s32)(76)) = r2;
    return r2;
}
}  // namespace p9

// 00167778 (src/anon/batch_w8019.cpp)
namespace p10 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QWord {
    union { u32 v[4]; f32 f[4]; };
    QWord() {}
    QWord(const QWord& o) { QCOPY(this, &o); }
    QWord& operator=(const QWord& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
static inline f32 Normalize(QWord* v)
{
    f32 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tvmul.xyz $vf2, $vf1, $vf1\n\tvaddy.x $vf2, $vf2, $vf2y\n\tvaddz.x $vf2, $vf2, $vf2z\n\tvsqrt Q, $vf2x\n\tvwaitq\n\tcfc2.ni $8, $vi22\n\tvaddq.x $vf2, $vf0, Q\n\tmtc1 $8, %0\n\tvnop\n\tvdiv Q, $vf0w, $vf2x\n\tvwaitq\n\tvmulq.xyz $vf1, $vf1, Q\n\tsqc2 $vf1, 0(%1)"
                 : "=f"(r) : "r"(v) : "$8", "memory");
    return r;
}
extern f32 ys_pad_stick_dead_zone asm("ys_pad_stick_dead_zone");
// Reads an analog stick value from the hardware pad input `in`, normalised (with dead
// zone). Returns the value.
u32 YS__HARDPAD__get_stick_value(u8* self, u8* in) {
    QWord* out = (QWord*)(self + 0x20);
    u32 mask = 0;
    for (s32 i = 0; i < 2; i++) {
        QWord v;
        for (s32 j = 0; j < 2; j++) {
            *(f32*)((u8*)&v + (j << 2)) = in[i * 2 + j + 2] - 127.5f;
            if (*(f32*)((u8*)&v + (j << 2)) > 0.0f) {
                *(f32*)((u8*)&v + (j << 2)) -= ys_pad_stick_dead_zone;
                if (*(f32*)((u8*)&v + (j << 2)) < 0.0f) *(f32*)((u8*)&v + (j << 2)) = 0.0f;
                else { u32 nm = ((j + 1) << (i * 4 + 16)) | mask; mask = nm; }
            } else {
                *(f32*)((u8*)&v + (j << 2)) += ys_pad_stick_dead_zone;
                if (*(f32*)((u8*)&v + (j << 2)) > 0.0f) *(u32*)((u8*)&v + (j << 2)) = 0;
                else { u32 nm = ((j + 1) << (i * 4 + 18)) | mask; mask = nm; }
            }
            *(f32*)((u8*)&v + (j << 2)) /= 127.5f - ys_pad_stick_dead_zone;
        }
        v.v[2] = 0;
        f32 len = Normalize(&v);
        if (len > 1.0f) len = 1.0f;
        v.f[3] = len;
        *out = v;
        out++;
    }
    return mask;
}
#undef QCOPY
}  // namespace p10

// Button-mapping tables (.rodata 0x36b628): {required buttons, result bits} pairs, zero-terminated.
extern "C" const u64 ys_pad_button_map_tables[] = {
    0xf09ull, 0x1ull,
    0x8ull, 0x2ull,
    0x1000000ull, 0x4ull,
    0x2000000ull, 0x8ull,
    0x10ull, 0x10ull,
    0x800000ull, 0x10ull,
    0x40ull, 0x20ull,
    0x200000ull, 0x20ull,
    0x80ull, 0x40ull,
    0x400000ull, 0x40ull,
    0x20ull, 0x80ull,
    0x100000ull, 0x80ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036b6f8[] = {
    0x2000000ull, 0x100ull,
    0x8000ull, 0x200ull,
    0x1000ull, 0x400ull,
    0x1ull, 0x400000ull,
    0x10ull, 0x4000ull,
    0x40ull, 0x8000ull,
    0x80ull, 0x10000ull,
    0x20ull, 0x10000000ull,
    0x400ull, 0x800000ull,
    0x2000ull, 0x1000000ull,
    0x1000ull, 0x2000000ull,
    0x8000ull, 0x4000000ull,
    0x4000ull, 0x8000000ull,
    0x800ull, 0x800ull,
    0x400ull, 0x400000000ull,
    0x100ull, 0x400000000ull,
    0x800ull, 0x800000000ull,
    0x200ull, 0x800000000ull,
    0x200ull, 0x100000000ull,
    0x40200ull, 0x1000000000ull,
    0x10200ull, 0x2000000000ull,
    0x4080000ull, 0x40000ull,
    0x4020000ull, 0x80000ull,
    0x4040000ull, 0x100000ull,
    0x4010000ull, 0x200000ull,
    0x4080000ull, 0x20000000ull,
    0x4020000ull, 0x40000000ull,
    0x4000004ull, 0x20000ull,
    0x8080000ull, 0x4000ull,
    0x8020000ull, 0x8000ull,
    0x8040000ull, 0x10000ull,
    0x8010000ull, 0x10000000ull,
    0x8000004ull, 0x200000000ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036b918[] = {
    0x1000000ull, 0x100ull,
    0x1000000ull, 0x200ull,
    0x2000000ull, 0x400ull,
    0x8000ull, 0x800ull,
    0x1000ull, 0x1000ull,
    0x200ull, 0x2000ull,
    0x100ull, 0x4000ull,
    0x400ull, 0x8000ull,
    0x800ull, 0x10000ull,
    0x20000ull, 0x20000ull,
    0x40000ull, 0x8000ull,
    0x10000ull, 0x10000ull,
    0x1ull, 0x40000ull,
    0x10ull, 0x80000ull,
    0x40ull, 0x100000ull,
    0x80ull, 0x200000ull,
    0x20ull, 0x400000ull,
    0x1000ull, 0x8000000ull,
    0x10ull, 0x10000000ull,
    0x800000ull, 0x10000000ull,
    0x40ull, 0x20000000ull,
    0x200000ull, 0x20000000ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036ba88[] = {
    0x800ull, 0x100ull,
    0x400ull, 0x200ull,
    0x1000ull, 0x400ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036bac8[] = {
    0x10ull, 0x100ull,
    0x40ull, 0x200ull,
    0x80ull, 0x400ull,
    0x20ull, 0x800ull,
    0x800ull, 0x2000ull,
    0x400ull, 0x1000ull,
    0x8000ull, 0x4000ull,
    0x1ull, 0x8000ull,
    0x1000ull, 0x10000ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036bb68[] = {
    0x10ull, 0x100ull,
    0x40ull, 0x200ull,
    0x80ull, 0x400ull,
    0x20ull, 0x800ull,
    0x800000ull, 0x1000ull,
    0x200000ull, 0x2000ull,
    0x400000ull, 0x4000ull,
    0x100000ull, 0x8000ull,
    0x80000ull, 0x10000ull,
    0x20000ull, 0x20000ull,
    0x40000ull, 0x40000ull,
    0x10000ull, 0x80000ull,
    0x800ull, 0x100000ull,
    0x200ull, 0x200000ull,
    0x4ull, 0x400000ull,
    0x1000ull, 0x800000ull,
    0x8ull, 0x1000000ull,
    0x8000ull, 0x2000000ull,
    0x400ull, 0x4000000ull,
    0x1000ull, 0x8000000ull,
    0x400ull, 0x10000000ull,
    0x100ull, 0x20000000ull,
    0x2ull, 0x40000000ull,
    0x800ull, 0x80000000ull,
    0x8000ull, 0x100000000ull,
    0x1000ull, 0x200000000ull,
    0x1ull, 0x400000000ull,
    0x1ull, 0x800000000ull,
    0x800ull, 0x1000000000ull,
    0x400ull, 0x2000000000ull,
    0x800ull, 0x4000000000ull,
    0x400ull, 0x8000000000ull,
    0x800ull, 0x10000000000ull,
    0x400ull, 0x20000000000ull,
    0x1000ull, 0x40000000000ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036bda8[] = {
    0x10ull, 0x100ull,
    0x40ull, 0x200ull,
    0x80ull, 0x400ull,
    0x20ull, 0x800ull,
    0x8ull, 0x2000ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036be08[] = {
    0x8ull, 0x100ull,
    0x1000ull, 0x200ull,
    0x8ull, 0x400ull,
    0x8000ull, 0x800ull,
    0x1000ull, 0x1000ull,
    0x1ull, 0x2000ull,
    0x800ull, 0x4000ull,
    0x400ull, 0x8000ull,
    0x200ull, 0x10000ull,
    0x100ull, 0x20000ull,
    0x10000ull, 0x40000ull,
    0x40000ull, 0x80000ull,
    0x1000ull, 0x100000000ull,
    0x8000ull, 0x200000000ull,
    0x0ull, 0x0ull,
};
extern "C" const u64 D_0036bef8[] = {
    0x800ull, 0x100ull,
    0x400ull, 0x200ull,
    0x8000ull, 0x400ull,
    0x4000ull, 0x800ull,
    0x0ull, 0x0ull,
};

// Mapping-table set per index (.data 0x34d788), current extra table, dbc socket params and send tag.
const u64* ys_pad_button_map_sets[9] = {
    0, D_0036b6f8, D_0036b918, D_0036ba88, D_0036bac8, D_0036bb68, D_0036bda8, D_0036be08, D_0036bef8,
};
const u64* pad_extra_button_map = 0;
u32 D_0034d7b0[2][8] = { { 2, 0, 0, 0, 0, 0, 0, 0 }, { 2, 1, 0, 0, 0, 0, 0, 0 } };
u32 D_0034d7f0[4] = { 3, 0, 0, 0 };

// 001678f0 (src/anon/batch_w112.cpp)
namespace p11 {
struct Pad {
    u64 btn;
    u8 pad[60];
    union { struct { u8 b68, b69; } c; struct __attribute__((packed)) { u16 lo : 7, act : 2, hi : 7; } f; } __attribute__((packed)) u;
    u8 pad2[2];
    s32 connected;
    s32 port;
    s32 valid;
    u8 info[2];
    u8 mode;
};
s32 scePad2GetState(s32) asm("scePad2GetState");
s32 scePad2GetButtonProfile(s32, u8*) asm("scePad2GetButtonProfile");
s32 scePad2Read(s32, u8*) asm("scePad2Read");
s32 func_00105c30(void) asm("func_00105c30");
s32 func_00242bd0(void) asm("func_00242bd0");
s32 func_00242a00(void) asm("func_00242a00");
u64 YS__HARDPAD__get_stick_value(Pad*, u8*) asm("YS__HARDPAD__get_stick_value");
void sif_send_tag(Pad*, u32) asm("sif_send_tag");
void pad_update_button_state(Pad*, u64) asm("pad_update_button_state");
void YS__PAD__clear(Pad*, u32) asm("YS__PAD__clear");
static inline bool IsJp(s32 st) { return func_00105c30() == st || func_00105c30() == 8; }
// Pad read: maps raw buttons (with region-dependent swaps) into the 64-bit button word.
void pad_read_port(Pad* p) {
    u8 buf[256];
    u8 ok = 0;
    u64 btn = 0;
    s32 st = scePad2GetState(p->port);
    p->valid = st != 0;
    if (st == 1) {
        if (p->connected == 0 && scePad2GetButtonProfile(p->port, p->info) < 0) goto done;
        if (scePad2Read(p->port, buf) >= 0) {
            u32 a;
            btn = (buf[0] | (buf[1] << 8)) ^ 0xffff;
            if (IsJp(st)) {
                if (btn & 0x2000) btn |= 0x1000000;
                if (btn & 0x4000) btn |= 0x2000000;
            } else {
                if (btn & 0x4000) btn |= 0x1000000;
                if (btn & 0x2000) btn |= 0x2000000;
            }
            st = func_00242bd0();
            if (btn & 0x100) { if ((st ^ 1) != 0) btn |= 0x4000000; else btn |= 0x8000000; }
            else { if (st != 0) btn |= 0x4000000; else btn |= 0x8000000; }
            if ((p->mode & 0xf) == 15 && p->connected == 1) btn |= YS__HARDPAD__get_stick_value(p, buf);
            a = 0;
            if (func_00242a00()) { /* 2-bit field straddling bytes 68/69 */ u32 hi = p->u.c.b69; u32 lo = (u32)(s32)(s8)p->u.c.b68 >> 31; a = lo | (hi << 1); }
            sif_send_tag(p, a);
            ok = 1;
        }
    }
done:
    if (ok == 1) {
        if (p->connected != 1) p->btn = btn;
        pad_update_button_state(p, btn);
    } else YS__PAD__clear(p, 0);
    p->connected = ok;
    p->u.c.b69 = 0;
    p->u.c.b68 = 0;
}
}  // namespace p11

// 00167ad0 (src/anon/tiny_auto80_queue.cpp)
namespace p12 {
u32 sceVibSetActParam(...) asm("sceVibSetActParam");
extern u8 D_0034d7f0 asm("D_0034d7f0");
// Sends a vibration (rumble) setting to the pad on the port stored in `a0`.
u32 sif_send_tag(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // sif_send_tag
    u32 p0 = a1;
    return sceVibSetActParam(
        *(u32*)((u32)a0 + (s32)(76)),
        (u32)((s32)0u + (1)),
        (u32)&D_0034d7f0,
        (u32)((s32)0u + (2)),
        (u32)&p0,
        a5,
        a6,
        a7
    );
}
}  // namespace p12

// 00167b08 (src/anon/batch_w24.cpp)
namespace p13 {
void sif_send_tag(u8*, u32) asm("sif_send_tag");
extern u8 pad_ports[] asm("pad_ports");
void pad_ports_send_tag_all(u32, u32, u32, u32) asm("_Z22pad_ports_send_tag_alljjjj");
void pad_ports_send_tag_all(u32 a, u32, u32, u32) {
    for (u8* p = pad_ports; (s32)p < (s32)(pad_ports + 768); p += 384)
        sif_send_tag(p, a);
}
}  // namespace p13

// 00167b60 (src/anon/batch_w18.cpp)
namespace p14 {
extern u8 pad_ports[] asm("pad_ports");
u8 pad_read_port(void*) asm("pad_read_port");
u8 pad_read_all_ports(void) {
    pad_read_port(pad_ports);
    return pad_read_port(pad_ports + 384);
}
}  // namespace p14

// 00167b98 (src/anon/batch_w25.cpp)
namespace p15 {
struct S384 { u8 d[384]; };
extern S384 pad_ports[] asm("pad_ports");
void sceDbcInit(void) asm("sceDbcInit");
void slots_reset(u32) asm("slots_reset");
void pad_port_init(S384*, s32) asm("pad_port_init");
// Starts the DualShock library, resets the pad slots and sets up both controller ports.
void pad_init_ports(void) {
    s32 i;
    sceDbcInit();
    slots_reset(0);
    for (i = 0; i < 2; i++) pad_port_init(&pad_ports[i], i);
}
}  // namespace p15

// 00167bf0 (src/anon/tiny_auto80_solver.cpp)
namespace p16 {
extern u8 pad_ports asm("pad_ports");
// Returns the data of pad port `a0`.
u32 entry384_get(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {  // entry384_get
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((s32)0u + (384));
    r4 = (u32)(r4 * r14);
    r15 = (u32)&pad_ports;
    r4 = (u32)(r4 + r15);
    r2 = r4;
    return r2;
}
}  // namespace p16

// 00167c10 (never written): is pad slot i active.
namespace p17 {
struct Slot { u8 pad[80]; u32 x50; u8 pad2[384 - 84]; };
extern Slot pad_ports[] asm("pad_ports");
u32 func_00167c10(s32 i) {
    return pad_ports[i].x50 != 0;
}
}  // namespace p17

// 00167c30 (src/anon/batch_w39.cpp)
namespace p18 {
struct S167a { u8 pad[68]; void* p; u8 pad2[24]; };
struct S167b { u8 pad[384]; };
extern S167a pad_ports_logical[] asm("pad_ports_logical");
extern S167b pad_ports[] asm("pad_ports");
extern s32 ys_pad_button_map_index asm("ys_pad_button_map_index");
extern u32 pad_button_map_depth asm("pad_button_map_depth");
void pad_set_button_map(int) asm("pad_set_button_map");
// Links each logical pad to its real port, resets the pad state and loads the default button map.
void pad_init_logical(void) {
    for (int i = 0; i < 2; i++) pad_ports_logical[i].p = &pad_ports[i];
    ys_pad_button_map_index = -1;
    pad_button_map_depth = 0;
    pad_set_button_map(0);
}
}  // namespace p18

// 00167c90 (src/anon/tiny_auto80_queue.cpp)
namespace p19 {
// Maps raw pad buttons to game buttons with a mapping table (all bits of each mask must
// be held).
u64 pad_map_buttons(u32 a0, u32 a1) {  // flag_test_table
    u64 t5 = *(u64*)((u32)*(u32*)((u32)a0 + (s32)(68)) + (s32)(0));
    u64 result = 0ull;
    u64 t6 = *(u64*)((u32)a1 + (s32)(0));
    while (t6 != 0ull) {
        if ((t5 & t6) == t6) result |= *(u64*)((u32)a1 + (s32)(8));
        a1 += 16;
        u64 t7 = *(u64*)((u32)a1 + (s32)(0));
        if (t7 == 0ull) break;
        t6 = t7;
    }
    return result;
}
}  // namespace p19

// 00167cd0 (src/anon/batch_w59.cpp)
namespace p20 {
// 128-bit copy (lq/sq through t0).
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
// 16-byte aligned vector; assignment copies a quadword unless self-assigned.
struct Vec4 {
    f32 x, y, z, w;
    Vec4& operator=(const Vec4& o) {
        if (this != &o) QCOPY(this, &o);
        return *this;
    }
} __attribute__((aligned(16)));
u32 pad_map_buttons(u8*, void*) asm("pad_map_buttons");
extern u8 ys_pad_button_map_tables[] asm("ys_pad_button_map_tables");
extern void* pad_extra_button_map asm("pad_extra_button_map");
// Reads a pad: maps its buttons through the button map tables and copies its stick values.
u32 pad_remap_port(u8* p) {
    u32 r = pad_map_buttons(p, ys_pad_button_map_tables);
    if (pad_extra_button_map) r |= pad_map_buttons(p, pad_extra_button_map);
    *(Vec4*)(p + 32) = *(Vec4*)(*(u8**)(p + 68) + 32);
    *(Vec4*)(p + 48) = *(Vec4*)(*(u8**)(p + 68) + 48);
    return r;
}
#undef QCOPY
}  // namespace p20

// 00167d68 (src/anon/batch_w60.cpp)
namespace p21 {
void YS__PAD__clear(void*, s32) asm("YS__PAD__clear");
u64 pad_remap_port(void*) asm("pad_remap_port");
void pad_update_button_state(void*, u64) asm("pad_update_button_state");
struct Flags167 { u32 a : 1; u32 b : 1; };
static inline bool flagA167(u8* p) { return ((Flags167*)(p + 72))->a; }
// Updates one logical pad: clears it when disabled, otherwise reads the remapped
// buttons, updates pressed/held state and tracks whether the physical port is still
// connected.
void pad_update_logical(u8* p) {
    if (flagA167(p)) {
        YS__PAD__clear(p, 0);
    } else {
        u64 v = pad_remap_port(p);
        if (((PadLogical*)p)->flags & 2) *(u64*)p = v;
        pad_update_button_state(p, v);
        if (((PadLogical*)p)->port->connected == 1) {
            ((PadLogical*)p)->flags &= ~2;
            return;
        }
    }
    ((PadLogical*)p)->flags |= 2;
}
}  // namespace p21

// 00167e00 (src/anon/tiny_wrappers_more.cpp)
namespace p22 {
u32 YS__PAD__clear(u32, u32, u32, u32) asm("YS__PAD__clear");
u32 pad_lock(u32 a0, u32 a1, u32 a2, u32 a3) {
    *(u32*)((u32)(a0) + 72u) = (u32)(((u32)(((u32)(*(u32*)((u32)(a0) + 72u)))) | 0x1u));
    return YS__PAD__clear(a0, 0x00000000u, a2, a3);
}
}  // namespace p22

// 00167e28 (src/anon/batch_w31.cpp)
namespace p23 {
void YS__PAD__clear(void*, int) asm("YS__PAD__clear");
u64 pad_remap_port(void*) asm("pad_remap_port");
// Unlocks a pad: clears its lock flag and inputs and maps it back to its port.
void pad_unlock(u8* p) {
    ((PadLogical*)p)->flags &= ~1;
    YS__PAD__clear(p, 0);
    *(u64*)p = pad_remap_port(p);
}
}  // namespace p23

// 00167e70 (src/anon/batch_w19.cpp)
namespace p24 {
u8 pad_update_logical(void*) asm("pad_update_logical");
extern u8 pad_ports_logical[] asm("pad_ports_logical");
u32 pad_update_logical_all(void) {
    pad_update_logical(pad_ports_logical);
    return pad_update_logical(pad_ports_logical + 96);
}
}  // namespace p24

// 00167ea8 (src/anon/batch_w20.cpp)
namespace p25 {
u8 pad_lock(void*) asm("pad_lock");
extern u8 pad_ports_logical[] asm("pad_ports_logical");
s32 pad_lock_all(void) {
    pad_lock(pad_ports_logical);
    return pad_lock(pad_ports_logical + 96);
}
}  // namespace p25

// 00167ee0 (src/anon/batch_w21.cpp)
namespace p26 {
void pad_unlock(void*) asm("pad_unlock");
extern u8 pad_ports_logical[] asm("pad_ports_logical");
// Run pad_unlock on both 96-byte entries of pad_ports_logical.
void pad_unlock_all(void) {
    u8* p = pad_ports_logical;
    for (s32 i = 0; i < 2; i++) {
        pad_unlock(p);
        p += 96;
    }
}
}  // namespace p26

// 00167f18 (src/anon/tiny_auto80_solver.cpp)
namespace p27 {
extern u8 pad_ports_logical asm("pad_ports_logical");
// Returns the logical pad port data for pad `a0`.
u32 func_00167f18(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r14, r15;
    r14 = (u32)((s32)0u + (96));
    r4 = (u32)(r4 * r14);
    r15 = (u32)&pad_ports_logical;
    r4 = (u32)(r4 + r15);
    r2 = r4;
    return r2;
}
}  // namespace p27

// 00167f38 (src/anon/batch_w63.cpp)
namespace p28 {
void YS__PAD__clear(void*, s32) asm("YS__PAD__clear");
extern u32 ys_pad_button_map_sets[] asm("ys_pad_button_map_sets");
extern u32 pad_extra_button_map asm("pad_extra_button_map");
extern u8 pad_ports_logical[] asm("pad_ports_logical");
extern s32 ys_pad_button_map_index asm("ys_pad_button_map_index");
// Switches the pad button map to layout `idx` and clears both logical pads.
void pad_set_button_map(s32 idx) {
    pad_extra_button_map = ys_pad_button_map_sets[idx];
    u8* p = pad_ports_logical;
    u8* end = p + 192;
    do {
        YS__PAD__clear(p, 255);
        p += 96;
    } while ((s32)p < (s32)end);
    ys_pad_button_map_index = idx;
}
}  // namespace p28

// 00167fb8 (never written): current mapping-table index.
namespace p29 {
extern s32 ys_pad_button_map_index asm("ys_pad_button_map_index");
s32 func_00167fb8(void) {
    return ys_pad_button_map_index;
}
}  // namespace p29

// 00167fc8 (src/anon/batch_w17.cpp)
namespace p30 {
extern u32 ys_pad_button_map_index asm("ys_pad_button_map_index");
extern u32 pad_button_map_stack[] asm("pad_button_map_stack");
extern s32 pad_button_map_depth asm("pad_button_map_depth");
void pad_set_button_map(void) asm("pad_set_button_map");
void pad_push_button_map(void) {
    pad_button_map_stack[pad_button_map_depth++] = ys_pad_button_map_index;
    pad_set_button_map();
}
}  // namespace p30

// 00168008 (src/anon/batch_w22.cpp)
namespace p31 {
extern s32 pad_button_map_depth asm("pad_button_map_depth");
extern u32 pad_button_map_stack[] asm("pad_button_map_stack");
void pad_set_button_map(u32) asm("pad_set_button_map");
void pad_pop_button_map(void) {
    pad_set_button_map(pad_button_map_stack[--pad_button_map_depth]);
}
}  // namespace p31

// 00168040 (never written): is the slot behind filter i active.
namespace p32 {
struct Slot { u8 pad[80]; u32 x50; };
struct Filter { u8 pad[68]; Slot* slot; u8 pad2[96 - 72]; };
extern Filter pad_ports_logical[] asm("pad_ports_logical");
u32 func_00168040(s32 i) {
    return pad_ports_logical[i].slot->x50 != 0;
}
}  // namespace p32

// 00168068 / 001681d8 / 001681f8: static init and I/D stubs of pad_ports / pad_ports_logical, made by gcc.
