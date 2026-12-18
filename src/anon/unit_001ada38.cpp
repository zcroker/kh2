/*
 * System overview: game over, character voices and the disc file index (IDX).
 * What it does in the game: runs the game over sequence (including the Mickey rescue check and
 * Reraise/continue), loads and plays character voice banks through the IOP, finds files in the
 * disc's IDX file tables (by CRC of the name, with a separate Gummi table) and reads them, and
 * runs HP/MP recovery and local settings.
 * Main classes/functions: YS::GAMEOVER (setup/exec/check_mickey/get_motion/Reraise/IsExec/Abort);
 * YS::VOICE (request/exec/is_play/stop/ReadEntryId/GetBank/GetPartyNum); YS::VOICE_IOP::play;
 * idx_load/idx_load_gumi/idx_read_file/idx_table_find/idx_name_crc32/idx_name_crc16/
 * idx_get_file_length; YS::RECOV::Exec; YS::LOCALSET (SysInit/select).
 * Connections: YS::FILE (src/yasui/libys/file.cpp) for reads, YS::SHEET (max drive); ends with
 * the file's static initialiser and _GLOBAL__I_ stub.
 */
// Linked unit 0x1ada38-0x1b0448 (YS game-over flow, voice loading, gumi/IDX helpers, static init + I stub).
// Gap functions written here: 0x1aec50 (C2 copy of 0x1aedf8), 0x1af190 (D2 copy of 0x1af210), 0x1af398,
// 0x1af638, 0x1af6f0, 0x1afdd0, 0x1b0390. .rodata 0x36d7a8-0x36d960 including strings read through .data tables.
#include "../common/types.h"
#include <stdarg.h>
#include "../kn/fvector.hpp"
#include "tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "unit_001ada38_structs.hpp"

// ---- 001ada38 from src/anon/batch_wcx2.cpp
// shared by the functions below (was copied into each namespace)
struct VecD;
struct VecD { f32 x, y, z, w; ~VecD() {} } __attribute__((aligned(16)));

namespace n001ada38 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
void LIGHTSET__init(void* p) asm("LIGHTSET__init");
struct PoolI {
    u8 d[112];
    PoolI() { LIGHTSET__init(this); }
    ~PoolI() {}
} __attribute__((aligned(16)));
extern u64 D_0032f050 asm("D_0032f050");
extern u8 save_data[] asm("save_data");
extern u32 ys_status_flags asm("ys_status_flags");
void func_001c9770() asm("func_001c9770");
void sheet_apply_max_drive() asm("sheet_apply_max_drive");
s32 func_001a1658_x8414(s32, s32) asm("YS__SHEET__AllocPart");
void sheet_max_mp_and_add_hp(s32, s32) asm("sheet_max_mp_and_add_hp");
void func_001a17c8_x8416(s32) asm("YS__SHEET__Free");
// Recovery of kind `n` (probably save points and events): depending on `n` calls func_001c9770
// (probably the HP/MP refill) and/or fills the drive gauge, some kinds only when a flag in
// D_0032f050 is set. Kinds 4, 5, 6 and 11 stop there; the others also apply the recovery to party
// slots 1-15.
void YS__RECOV__Exec(s32 n) asm("YS__RECOV__Exec");
void YS__RECOV__Exec(s32 n) {
    s32 i;
    if (n == 0) return;
    switch (n) {
    case 1:
        if (!(D_0032f050 & 0xffff00000000ULL)) break;
    case 2: case 12:
        func_001c9770();
    case 10:
        sheet_apply_max_drive();
        break;
    case 5:
        ys_status_flags |= 0x40000;
    case 4:
        if (!(D_0032f050 & 0xffff00000000ULL)) return;
    case 6:
        func_001c9770();
        sheet_apply_max_drive();
        return;
    case 11:
        if (save_data[13604] == 6) {
            save_data[13604] = 0;
            func_001c9770();
        }
        return;
    }
    for (i = 1; i < 16; i++) {
        s32 o = func_001a1658_x8414(i, -1);
        sheet_max_mp_and_add_hp(n, o);
        func_001a17c8_x8416(o);
    }
}
}  // namespace n001ada38

// ---- 001adb80 from src/anon/batch_w8002_nsa.cpp
namespace n001adb80 {
struct S1adb80 { s32 a; s32 b; };
u8 ys_max_mp_1adb80(void*, bool) asm("_ZN2YS5SHEET6max_mpEb");
u8 func_001a1910_u8(void*, s32, s32) asm("YS__SHEET___add_hp");
// Calls ys_max_mp_1adb80 on the sheet, then func_001a1910 with its field b (probably refills MP
// and then HP).
u8 sheet_max_mp_and_add_hp(void* a0, S1adb80* a1) asm("sheet_max_mp_and_add_hp");
u8 sheet_max_mp_and_add_hp(void* a0, S1adb80* a1) {
    ys_max_mp_1adb80(a1, 0);
    s32 b = a1->b;
    return func_001a1910_u8(a1, b, 0);
}
}  // namespace n001adb80

// ---- 001adbc0 from src/anon/batch_w33.cpp
namespace n001adbc0 {
struct St32 { u8 pad[13604]; u8 a; u8 b; };
extern St32 save_data asm("save_data");
void* func_001a15d0(s32, s32) asm("func_001a15d0");
void YS__SHEET__max_drive(void*) asm("YS__SHEET__max_drive");
void YS__SHEET__Free(void*) asm("YS__SHEET__Free");
// Fills the saved drive gauge to full using a temporary stat sheet.
void sheet_apply_max_drive(void) asm("sheet_apply_max_drive");
void sheet_apply_max_drive(void) {
    save_data.a = 0;
    save_data.b = 0;
    void* v = func_001a15d0(1, -1);
    YS__SHEET__max_drive(v);
    YS__SHEET__Free(v);
}
}  // namespace n001adbc0

// ---- 001adc08 from src/anon/tiny_auto80_queue.cpp
namespace n001adc08 {
// 16-byte table entry; the table's first word is the entry count.
struct Ent { u32 field_0; u32 field_4; u32 field_8; u32 off; };
// Adds an offset to every entry of a counted offset table (pointer fix-up).
void add_offset_to_entries(u32* table, u32* a1, u32* offset) asm("_Z21add_offset_to_entriesPjS_S_");
void add_offset_to_entries(u32* table, u32* a1, u32* offset) {
    (void)a1;
    s32 i = 0;
    if ((s32)table[0] <= 0) {
        return;
    }
    Ent* p = (Ent*)table;
    do {
        p->off = p->off + offset[0];
        i += 1;
        p++;
    } while (i < (s32)table[0]);
}
}  // namespace n001adc08

// ---- 001adc48 from src/anon/batch_w1786_nsa.cpp
namespace n001adc48 {
struct W1786Q4 { u8 pad[8]; s32 x; };
struct W1786S350 { void (*fn)(s32, u32, s32); W1786Q4* p; s32 a; u32 b; s32 c; };
void FlushCache(s32) asm("FlushCache");
s32 sceCdGetError() asm("sceCdGetError");
extern W1786S350 cd_idx_read_req asm("cd_idx_read_req");
// Disc read done callback: calls the waiting request's callback with 0 or -1 (on a disc
// error) and moves its read position forward.
void cd_read_done_callback(s32 x) asm("cd_read_done_callback");
void cd_read_done_callback(s32 x) {
    if (x == 1 && cd_idx_read_req.fn) {
        FlushCache(0);
        if (sceCdGetError()) {
            cd_idx_read_req.c = -1;
            cd_idx_read_req.fn(cd_idx_read_req.a, cd_idx_read_req.b, -1);
            cd_idx_read_req.fn = 0;
        } else {
            cd_idx_read_req.c = 0;
            cd_idx_read_req.fn(cd_idx_read_req.a, cd_idx_read_req.b, 0);
            cd_idx_read_req.fn = 0;
            cd_idx_read_req.p->x += (cd_idx_read_req.b + 0x7ff) >> 11;
        }
    }
}
}  // namespace n001adc48

// ---- .rodata 0x36d7e0-0x36d858: strings of this file (some read only through .data tables)
extern const char R_0036d7e0[16] asm("str_kh2_idx_path") = "\\KH2.IDX;1";
extern const char R_0036d7f0[16] asm("str_kh2_img_path") = "\\KH2.IMG;1";
extern const char R_0036d800[16] asm("str_ovl_idx_path") = "\\OVL.IDX;1";
extern const char R_0036d810[16] asm("str_ovl_img_path") = "\\OVL.IMG;1";
extern const char R_0036d820[16] asm("str_idx_name_fmt") = "000%s.idx";
extern const char R_0036d830[16] asm("str_000gumi_idx") = "000gumi.idx";
extern const char R_0036d840[8] asm("str_ext_vas") = "vas";
extern const char R_0036d848[8] asm("str_ext_pss") = "pss";
extern const char* const R_0036d850[2] asm("ys_stream_ext_table") = { R_0036d840, R_0036d848 };

// ---- 001adcf8 from src/anon/batch_w8002_g.cpp
namespace n001adcf8 {
struct Info1ad { s32 a; s32 size; };
struct Ent1ad { s32 v; u8 pad[40]; };
void cd_read_done_callback() asm("cd_read_done_callback");
void add_offset_to_entries(void*, s32, void*) asm("add_offset_to_entries");
s32 func_00105ee8(s32) asm("func_00105ee8");
void YS__FILE__ReadBack(void*, u32, void (*)(void*, s32, void*), void*) asm("YS__FILE__ReadBack");
void cd_read_retry(s32, u32, void*) asm("cd_read_retry");
void cd_search_file_retry(Info1ad*, s32) asm("cd_search_file_retry");
void sceCdCallback(void (*)()) asm("sceCdCallback");
void sprintf(char*, const char*, s32) asm("sprintf");
extern s32 kh2_idx_path asm("kh2_idx_path");
extern s32 kh2_img_path asm("kh2_img_path");
extern s32 ovl_idx_path asm("ovl_idx_path");
extern s32 ovl_img_path asm("ovl_img_path");
extern char str_idx_name_fmt[] asm("str_idx_name_fmt");
extern Ent1ad ys_idx_stream_slots[4] asm("ys_idx_stream_slots");
extern s32* D_01c6cfb0 asm("D_01c6cfb0");
extern s32* D_01c6cfb4 asm("D_01c6cfb4");
extern u32 ys_gumi_idx_table asm("ys_gumi_idx_table");
extern s32 D_01c6cfc0[] asm("D_01c6cfc0");
extern u8 D_01c94000[] asm("D_01c94000");
// Loads the disc file index (IDX): finds and reads the index file from the disc with
// retries and fixes up the entry offsets.
void idx_load(s32 arg0) asm("idx_load");
void idx_load(s32 arg0) {
    union { Info1ad info; char buf[48]; } u;
    if (arg0 == -1) {
        s32 sz;
        u32 n;
        sceCdCallback(cd_read_done_callback);
        cd_search_file_retry(&u.info, ovl_idx_path);
        D_01c6cfb0 = D_01c6cfc0;
        n = (u32)(u.info.size + 0x7ff) >> 11;
        cd_read_retry(u.info.a, n, D_01c6cfb0);
        sz = u.info.size;
        cd_search_file_retry(&u.info, ovl_img_path);
        add_offset_to_entries(D_01c6cfb0, sz, &u.info);
        D_01c6cfb4 = (s32*)(((u32)D_01c6cfb0 + *D_01c6cfb0 * 16 + 0x43) & ~0x3f);
        cd_search_file_retry(&u.info, kh2_idx_path);
        n = (u32)(u.info.size + 0x7ff) >> 11;
        cd_read_retry(u.info.a, n, D_01c6cfb4);
        sz = u.info.size;
        cd_search_file_retry((Info1ad*)D_01c94000, kh2_img_path);
        add_offset_to_entries(D_01c6cfb4, sz, D_01c94000);
        for (s32 i = 0; i < 4; i++) ys_idx_stream_slots[i].v = 0;
        ys_gumi_idx_table = 0;
    } else {
        sprintf(u.buf, str_idx_name_fmt, func_00105ee8(arg0));
        ys_gumi_idx_table = ((u32)D_01c6cfb4 + *D_01c6cfb4 * 16 + 0x43) & ~0x3f;
        YS__FILE__ReadBack(u.buf, ys_gumi_idx_table, add_offset_to_entries, D_01c94000);
    }
}
}  // namespace n001adcf8

// ---- 001adea8 from src/anon/auto80_199_queue.cpp
namespace n001adea8 {
extern u32* D_01c6cfb4 asm("D_01c6cfb4");
extern u32 ys_gumi_idx_table asm("ys_gumi_idx_table");
// Loads the group index file (000gumi.idx) into memory after the main index.
void idx_load_gumi() asm("_Z13idx_load_gumiv");
void idx_load_gumi() {
    u32* p = D_01c6cfb4;
    u32 n = p[0];
    u32 v = ((u32)p + (n << 4) + 67) & (u32)-64;
    ys_gumi_idx_table = v;
    return YS__FILE__ReadBack((u32)str_000gumi_idx, v, (u32)D_001adc08, (u32)D_01c94000);
}
}  // namespace n001adea8

// ---- 001adf00 from src/anon/batch_w100.cpp
namespace n001adf00 {
struct Ent17 { u32 f0; union { u32 flags; struct { u16 lo; u16 h6; }; }; u32 id; u32 dst; };
extern u8 ys_idx_cd_read_mode[] asm("ys_idx_cd_read_mode");
extern u32 idx_cd_error asm("idx_cd_error");
Ent17* idx_find_entry(u32) asm("idx_find_entry");
s32 sceCdDiskReady(s32) asm("sceCdDiskReady");
s32 sceCdRead(u32, s32, u32, u8*) asm("sceCdRead");
void cd_sync_wait(void) asm("cd_sync_wait");
void cd_break_and_sync(void) asm("cd_break_and_sync");
void to_306698_arg10(void) asm("to_306698_arg10");
u32 sceCdGetError(void) asm("sceCdGetError");
void func_003058a0(s32) asm("func_003058a0");
void lz_decompress_backward(u32, u32, s32) asm("lz_decompress_backward");
// Reads file `key` from the disc using the IDX table, retrying on read errors;
// compressed files are decompressed to their destination. Returns the destination
// address or 0 if not found.
u32 idx_read_file(u32 key, u32 buf) asm("idx_read_file");
u32 idx_read_file(u32 key, u32 buf) {
    Ent17* e = idx_find_entry(key);
    if (!e) return 0;
    for (;;) {
        if (sceCdDiskReady(1) != 2 || sceCdRead(e->id, (e->h6 & 0x3fff) + 1, buf, ys_idx_cd_read_mode) != 1) {
            to_306698_arg10();
            continue;
        }
        cd_sync_wait();
        if (!(idx_cd_error = sceCdGetError())) break;
        cd_break_and_sync();
    }
    if (e->flags & 0x40000000) {
        func_003058a0(0);
        lz_decompress_backward(buf, e->dst, ((e->h6 & 0x3fff) << 11) + 2048);
    }
    return e->dst;
}
}  // namespace n001adf00

// ---- 001ae010 from src/anon/batch_w56.cpp
namespace n001ae010 {
struct P1ae { const char* a[2]; };
extern P1ae ys_stream_ext_table asm("ys_stream_ext_table");
char* strrchr(const char*, s32) asm("strrchr");
s32 strcmp(const char*, const char*) asm("strcmp");
// Returns 1 when a file name has one of the two stream file extensions.
s32 filename_is_stream(const char* s) asm("filename_is_stream");
s32 filename_is_stream(const char* s)
{
    P1ae t = ys_stream_ext_table;
    char* e = strrchr(s, '.');
    if (e) {
        e++;
        for (s32 i = 0; i < 2; i++)
            if (strcmp(e, t.a[i]) == 0) return 1;
    }
    return 0;
}
}  // namespace n001ae010

// ---- 001ae0a0 from src/anon/batch_wcx2.cpp
namespace n001ae0a0 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
extern u8 ys_idx_cd_stream_read_mode[] asm("ys_idx_cd_stream_read_mode");
extern u8 ys_idx_cd_read_mode[] asm("ys_idx_cd_read_mode");
extern s32 idx_cd_error asm("idx_cd_error");
U1ada38IdxEntry* idx_find_entry(u32) asm("idx_find_entry");
s32 filename_is_stream(u32) asm("filename_is_stream");
s32 sceCdDiskReady(s32) asm("sceCdDiskReady");
s32 sceCdRead(u32, u32, u32, u8*) asm("sceCdRead");
void cd_sync_wait(void) asm("cd_sync_wait");
void cd_break_and_sync(void) asm("cd_break_and_sync");
void to_306698_arg10(void) asm("to_306698_arg10");
s32 sceCdGetError(void) asm("sceCdGetError");
// Reads `sectorCount` sectors of disc file `fileId` from `sectorOfs` into `buf`,
// retrying on errors until it works. Returns the byte count, or 0 if the file is not in
// the index.
u32 idx_read_sectors(u32 fileId, u32 buf, u32 sectorOfs, u16 sectorCount) asm("idx_read_sectors");
u32 idx_read_sectors(u32 fileId, u32 buf, u32 sectorOfs, u16 sectorCount)
{
    U1ada38IdxEntry* h = idx_find_entry(fileId);
    if (!h) return 0;
    u8* tbl = filename_is_stream(fileId) ? ys_idx_cd_stream_read_mode : ys_idx_cd_read_mode;
    for (;;) {
        if (sceCdDiskReady(1) != 2 || sceCdRead(h->sector + sectorOfs, sectorCount, buf, tbl) != 1) {
            to_306698_arg10();
        } else {
            cd_sync_wait();
            if ((idx_cd_error = sceCdGetError()) == 0) return sectorCount << 11;
            cd_break_and_sync();
        }
    }
}
}  // namespace n001ae0a0

// ---- 001ae1b0 from src/anon/tiny_auto80_queue.cpp
namespace n001ae1b0 {
u32 idx_find_entry(...) asm("idx_find_entry");
// Returns the length of a file from the index, or 0 if not found.
u32 idx_get_file_length(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z19idx_get_file_lengthjjjjjjjj");
u32 idx_get_file_length(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())idx_find_entry)();
    r15 = 0u;
    if (r2 != 0u) {
        r15 = *(u32*)((u32)r2 + (s32)(12));
    }
    r2 = r15;
    return r2;
}
}  // namespace n001ae1b0

// ---- 001ae1e0 from src/anon/tiny_auto80_queue.cpp
namespace n001ae1e0 {
u32 idx_find_entry(...) asm("idx_find_entry");
// Returns the block (start sector) of a file from the index, or 0 if not found.
u32 idx_get_file_block(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) asm("_Z18idx_get_file_blockjjjjjjjj");
u32 idx_get_file_block(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r8 = a4, r9 = a5, r10 = a6, r11 = a7, r2, r15;
    r2 = ((u32(*)())idx_find_entry)();
    r15 = 0u;
    if (r2 != 0u) {
        r15 = *(u32*)((u32)r2 + (s32)(8));
    }
    r2 = r15;
    return r2;
}
}  // namespace n001ae1e0

// ---- 001ae210 from src/anon/batch_w37.cpp
namespace n001ae210 {
// Computes a CRC-32 (MSB-first, polynomial 0x04C11DB7) of a file name for the index
// lookup.
u32 idx_name_crc32(const s8* s) asm("idx_name_crc32");
u32 idx_name_crc32(const s8* s) {
    u32 c = 0xffffffff;
    s32 ch;
    while ((ch = *s++) != 0) {
        c ^= ch << 24;
        for (s32 i = 7; i >= 0; i--) {
            if (c & 0x80000000) c = (c << 1) ^ 0x04c11db7;
            else c <<= 1;
        }
    }
    return ~c;
}
}  // namespace n001ae210

// ---- 001ae270 from src/anon/batch_w58.cpp
namespace n001ae270 {
u32 strlen(const char*) asm("strlen");
// CRC-16 (CCITT polynomial 0x1021) of a name string, read from the last character
// backwards, used to look up entries by name.
u16 idx_name_crc16(const char* s) asm("idx_name_crc16");
u16 idx_name_crc16(const char* s) {
    u16 crc = 0xffff;
    u32 n = strlen(s);
    const s8* p = (const s8*)s + n - 1;
    for (u32 i = 0; i < n; i++) {
        crc ^= *p-- << 8;
        for (s32 j = 7; j >= 0; j--) {
            if (crc & 0x8000) crc = (crc << 1) ^ 0x1021;
            else crc = crc << 1;
        }
    }
    crc = ~crc;
    return crc;
}
}  // namespace n001ae270

// ---- 001ae308 from src/anon/batch_wcx2.cpp
namespace n001ae308 {
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct Vec4 { f32 x, y, z, w; } __attribute__((aligned(16)));
struct VA14;
struct VA14 {
    f32 x, y, z, w;
    VA14& operator=(const VA14& s) { if (this != &s) QCOPY(this, &s); return *this; }
} __attribute__((aligned(16)));
static inline VA14 operator-(const VecD& a, const VecD& b)
{
    VA14 r;
    asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                 : : "r"(&a), "r"(&b), "r"(&r) : "memory");
    return r;
}
struct VB36 {
    f32 x, y, z, w;
    VB36& operator=(const VB36& s) { if (this != &s) QCOPY(this, &s); return *this; }
    VB36 operator-(const Vec4& b) const
    {
        VB36 r;
        asm volatile(".set noreorder\n\tlqc2 $vf1, 0(%0)\n\tlqc2 $vf2, 0(%1)\n\tvsub.xyzw $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%2)\n\t.set reorder"
                     : : "r"(this), "r"(&b), "r"(&r) : "memory");
        return r;
    }
} __attribute__((aligned(16)));
struct Ent13 { u32 key; union { s32 v; u16 sub; }; u32 a, b; };
struct Tbl13 { s32 n; Ent13 e[1]; };
u32 idx_name_crc32(u32) asm("idx_name_crc32");
u16 idx_name_crc16(u32) asm("idx_name_crc16");
// Finds the entry for file name `name` in a disc file index table by its CRC32 and CRC16
// hashes. Returns the entry or 0.
Ent13* idx_table_find(Tbl13* t, u32 name) asm("idx_table_find");
Ent13* idx_table_find(Tbl13* t, u32 name)
{
    if (!t) return 0;
    u32 key = idx_name_crc32(name);
    s32 n = t->n;
    if (n <= 0) return 0;
    s32 lo = 0, hi = n - 1;
    Ent13* e;
    do {
        s32 mid = (lo + hi) / 2;
        e = &t->e[mid];
        if (e->key == key) break;
        if (e->key < key) lo = mid + 1;
        else hi = mid - 1;
    } while (hi - lo >= 0);
    if (e->key != key) e = 0;
    if (!e || e->v >= 0) return e;
    u16 sub = idx_name_crc16(name);
    if (e != &t->e[0]) {
        while (e[-1].key == key) e--;
    }
    while (e->key == key && e->sub != sub) e++;
    if (e->key != key || e->sub != sub) e = 0;
    return e;
}
}  // namespace n001ae308

// ---- 001ae460 from src/anon/auto80_199_queue.cpp
namespace n001ae460 {
extern u32 D_01c6cfb0 asm("D_01c6cfb0");
extern u32 D_01c6cfb4 asm("D_01c6cfb4");
extern u32 ys_gumi_idx_table asm("ys_gumi_idx_table");
// Finds a file entry by id in the three file index tables (first match wins).
u32 idx_find_entry(u32 fileIdArg) asm("_Z14idx_find_entryj");
u32 idx_find_entry(u32 fileIdArg) {
    u32 fileId = fileIdArg;
    u32 result = idx_table_find(D_01c6cfb0, fileId);
    if (result == 0) {
        result = idx_table_find(D_01c6cfb4, fileId);
        if (result == 0) {
            result = idx_table_find(ys_gumi_idx_table, fileId);
        }
    }
    return result;
}
}  // namespace n001ae460

// ---- 001ae4b8 from src/anon/batch_w1664.cpp
namespace n001ae4b8 {
void func_001ae4b8(void) asm("func_001ae4b8");
void func_001ae4b8(void) {}
}  // namespace n001ae4b8

// ---- 001ae4c0 from src/anon/batch_w79.cpp
namespace n001ae4c0 {
void cd_read_retry(u32, u32, void*) asm("cd_read_retry");
s32 sceCdDiskReady(s32) asm("sceCdDiskReady");
s32 sceCdRead(u32, u32, void*, void*) asm("sceCdRead");
void to_306698_arg10(void) asm("to_306698_arg10");
void cd_sync_wait(void) asm("cd_sync_wait");
s32 sceCdGetError(void) asm("sceCdGetError");
void cd_break_and_sync(void) asm("cd_break_and_sync");
extern u8 ys_idx_cd_read_mode[] asm("ys_idx_cd_read_mode");
extern s32 idx_cd_error asm("idx_cd_error");
// Reads sectors from the disc, retrying on every error until the read succeeds.
void cd_read_retry(u32 a, u32 b, void* c) asm("cd_read_retry");
void cd_read_retry(u32 a, u32 b, void* c) {
    for (;;) {
        if (sceCdDiskReady(1) != 2 || sceCdRead(a, b, c, ys_idx_cd_read_mode) != 1) {
            to_306698_arg10();
            continue;
        }
        cd_sync_wait();
        if ((idx_cd_error = sceCdGetError()) == 0) break;
        cd_break_and_sync();
    }
}
}  // namespace n001ae4c0

// ---- 001ae590 from src/anon/auto80_199_queue.cpp
namespace n001ae590 {
extern u32 idx_cd_error asm("idx_cd_error");
// Searches the disc for a file, retrying every frame until the disc is ready and the
// search works; the last disc error is kept in idx_cd_error.
void cd_search_file_retry(u32 fileInfoArg, u32 nameArg) asm("_Z20cd_search_file_retryjj");
void cd_search_file_retry(u32 fileInfoArg, u32 nameArg) {
    u32 name = nameArg;
    u32 fileInfo = fileInfoArg;
    const u32 diskReady = 2;
    const u32 searchOk = 1;

    while (1) {
        if (sceCdDiskReady(1) == diskReady) {
            if (cdvd_search_file_layer0(fileInfo, name) == searchOk) {
                return;
            }
            idx_cd_error = sceCdGetError();
        }
        bd_gs_sync_v();
    }
}
}  // namespace n001ae590

// ---- 001ae620 from src/anon/batch_w21.cpp
namespace n001ae620 {
s32 sceCdSync(s32) asm("sceCdSync");
void to_306698_arg10(void) asm("to_306698_arg10");
void cd_sync_wait(void) asm("cd_sync_wait");
void cd_sync_wait(void) {
    while (sceCdSync(1)) to_306698_arg10();
}
}  // namespace n001ae620

// ---- 001ae650 from src/anon/batch_w7.cpp
namespace n001ae650 {
void sceCdBreak(void) asm("sceCdBreak");
void sceCdSync(u32) asm("sceCdSync");
void sceCdDiskReady(u32) asm("sceCdDiskReady");
// Stops any disc read and waits for the drive to be ready.
void cd_break_and_sync(void) asm("cd_break_and_sync");
void cd_break_and_sync(void) {
    sceCdBreak();
    sceCdSync(0);
    sceCdDiskReady(0);
}
}  // namespace n001ae650

// ---- 001ae678 from src/anon/tiny.cpp
namespace n001ae678 {
void DelayThread(s32) asm("_Z11DelayThreadi");
void to_306698_arg10(BD_VALUE* bd) asm("_Z15to_306698_arg10P8BD_VALUE");
void to_306698_arg10(BD_VALUE* bd) { DelayThread(10); }
}  // namespace n001ae678

// ---- 001ae690 from src/anon/tiny.cpp
namespace n001ae690 {
void sceGsSyncV(s32) asm("_Z10sceGsSyncVi");
void bd_gs_sync_v(BD_VALUE* bd) asm("_Z12bd_gs_sync_vP8BD_VALUE");
void bd_gs_sync_v(BD_VALUE* bd) { sceGsSyncV(0); }
}  // namespace n001ae690

// ---- 001ae6a8 from src/anon/batch_w1805_nsa.cpp
namespace n001ae6a8 {
namespace w1805_a {
struct B;
struct A { s32 x; s32 y; B* b; s32 z; };
struct B { A* a; s32 p; s32 q; s32 r; u8 pad[28]; };
struct R { u8 pad[8]; s32 m8; s32 m12; };
}
extern w1805_a::A D_0034d800[] asm("D_0034d800");
extern w1805_a::B ys_idx_stream_slots[] asm("ys_idx_stream_slots");
w1805_a::R* idx_find_entry() asm("idx_find_entry");
// Opens an IDX stream: takes a free stream slot and a free buffer slot, links them, and
// sets their size and start sector from the file's IDX entry. Returns the stream.
w1805_a::A* idx_stream_open() asm("idx_stream_open");
w1805_a::A* idx_stream_open() {
    using namespace w1805_a;
    int i;
    for (i = 0; i < 4; i++) if (!D_0034d800[i].b) break;
    int j;
    for (j = 0; j < 4; j++) if (!ys_idx_stream_slots[j].a) break;
    R* r = idx_find_entry();
    A* a = &D_0034d800[i];
    B* b = &ys_idx_stream_slots[j];
    a->x = 0;
    a->y = b->r = r->m12;
    a->b = b;
    a->z = 0;
    b->a = a;
    b->p = b->q = r->m8;
    return a;
}
}  // namespace n001ae6a8

// ---- 001ae788 from src/anon/batch_w1670.cpp
namespace n001ae788 {
struct E2c_1c6cf00 { s32 a; u8 pad[0x28]; };
extern E2c_1c6cf00 ys_idx_stream_slots[4] asm("ys_idx_stream_slots");
// Closes a file stream and frees its slot.
void idx_stream_close(U1ada38CdFile* p) asm("idx_stream_close");
void idx_stream_close(U1ada38CdFile* p) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (ys_idx_stream_slots[i].a == (s32)p) break;
    }
    ys_idx_stream_slots[i].a = 0;
    p->entry = 0;
}
}  // namespace n001ae788

// ---- 001ae7d0 from src/anon/batch_w92.cpp
namespace n001ae7d0 {
inline void* operator new(unsigned int, void* p) { return p; }
typedef U1ada38CdFile S1ae;
s32 sceCdDiskReady(s32) asm("sceCdDiskReady");
s32 sceCdRead(u32, u32, u8*, void*) asm("sceCdRead");
void to_306698_arg10(void) asm("to_306698_arg10");
void cd_sync_wait(void) asm("cd_sync_wait");
s32 sceCdGetError(void) asm("sceCdGetError");
void cd_break_and_sync(void) asm("cd_break_and_sync");
extern u8 ys_idx_cd_stream_read_mode asm("ys_idx_cd_stream_read_mode");
extern s32 idx_cd_error asm("idx_cd_error");
// Reads `size` bytes from an IDX stream into `buf` with a blocking CD read (retrying on
// errors) and advances the stream's sector and position. Returns `size`.
u32 idx_read_sync(S1ae* s, u8* buf, u32 size) asm("idx_read_sync");
u32 idx_read_sync(S1ae* s, u8* buf, u32 size) {
    u32 n = (size + 2047) >> 11;
    u32* sec = &s->entry->sector;
    for (;;) {
        if (sceCdDiskReady(1) != 2 || sceCdRead(*sec, n, buf, &ys_idx_cd_stream_read_mode) != 1) {
            to_306698_arg10();
            continue;
        }
        cd_sync_wait();
        idx_cd_error = sceCdGetError();
        if (!idx_cd_error) break;
        cd_break_and_sync();
    }
    s->pos += n << 11;
    *sec += n;
    return size;
}
}  // namespace n001ae7d0

// ---- 001ae8d8 from src/anon/batch_wcx.cpp
namespace n001ae8d8 {
struct Rd { u32 a; u32 obj; u32 buf; u32 size; u32 e; };
extern Rd cd_idx_read_req asm("cd_idx_read_req");
extern u8 ys_idx_cd_stream_read_mode[] asm("ys_idx_cd_stream_read_mode");
s32 sceCdDiskReady(s32) asm("sceCdDiskReady");
s32 sceCdRead(u32, u32, u32, u8*) asm("sceCdRead");
void to_306698_arg10(void) asm("to_306698_arg10");
// Starts an async CD read of `size` bytes from a file's sector into `buf`, retrying
// until the drive accepts the request.
void idx_read_async(U1ada38CdFile* p, u32 buf, u32 size, u32 a, u32 e) asm("idx_read_async");
void idx_read_async(U1ada38CdFile* p, u32 buf, u32 size, u32 a, u32 e)
{
    u32* f = &p->entry->sector;
    cd_idx_read_req.a = a;
    cd_idx_read_req.obj = (u32)p->entry;
    cd_idx_read_req.size = size;
    cd_idx_read_req.buf = buf;
    cd_idx_read_req.e = e;
    u32 n = (size + 2047) >> 11;
    for (;;) {
        if (sceCdDiskReady(1) == 2 && sceCdRead(*f, n, buf, ys_idx_cd_stream_read_mode) == 1) break;
        to_306698_arg10();
    }
}
}  // namespace n001ae8d8

// ---- 001ae990 from src/anon/tiny.cpp
namespace n001ae990 {
u32 cd_get_last_error(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17cd_get_last_errorjjjj");
extern u32 idx_cd_error asm("idx_cd_error");
u32 cd_get_last_error(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return idx_cd_error;
}
}  // namespace n001ae990

// ---- 001ae9a0 from src/anon/batch_w218.cpp
namespace n001ae9a0 {
void YS__ENEMY__ENEMY_base(void*) asm("YS__ENEMY__ENEMY_base");
extern u8 D_00350ce0[] asm("D_00350ce0");
// Enemy-derived object constructor: builds the enemy base, sets its vtable, flag 0x400, a range of
// 2000 (field 0x104 of the attach block) and flags 0x8404.
void ctarget_001ae9a0(U1ada38Obj* p) asm("_Z16ctarget_001ae9a0jjjj");
void ctarget_001ae9a0(U1ada38Obj* p) {
    YS__ENEMY__ENEMY_base(p);
    p->vt = (u32)D_00350ce0;
    p->flags_588 |= 0x400;
    U1ada38ObjSub670* q = (U1ada38ObjSub670*)&p->attach_node;
    q->field_108 = 0;
    q->field_104 = 2000.0f;
    p->flags_abc |= 0x8404;
}
}  // namespace n001ae9a0

// ---- 001aea00 from src/anon/batch_w39.cpp
namespace n001aea00 {
extern void* D_00350ce0[] asm("D_00350ce0");
void YS__ENEMY__ENEMY_base(U1ada38Obj*) asm("YS__ENEMY__ENEMY_base");
// Enemy constructor for one unnamed enemy kind: runs the enemy base constructor, sets its vtable,
// flags (0x400 and 0x8404) and two attach-node defaults.
void func_001aea00(U1ada38Obj* p) asm("func_001aea00");
void func_001aea00(U1ada38Obj* p) {
    YS__ENEMY__ENEMY_base(p);
    p->vt = (u32)D_00350ce0;
    p->flags_588 |= 0x400;
    U1ada38ObjSub670* m = (U1ada38ObjSub670*)&p->attach_node;
    m->field_108 = 0;
    m->field_104 = 2000.0f;
    p->flags_abc |= 0x8404;
}
}  // namespace n001aea00

// ---- 001aea60 from src/anon/auto80_199_queue.cpp
namespace n001aea60 {
extern u32 D_00350cc8 asm("D_00350cc8");
extern u32 D_00350ccc asm("D_00350ccc");
extern u32 D_00350cd0 asm("D_00350cd0");
struct Pax { u32 field_0; u32 field_4; };
// Enemy death handler that probably leads to the game over: runs the normal enemy death, stores
// the object and its id, starts its pax effect (field 4 set to 3) and calls signal 4 with the id.
u32 func_001aea60(u32 objArg) asm("_Z13func_001aea60j");
u32 func_001aea60(u32 objArg) {
    u32 obj = objArg;
    YS__ENEMY___OVR__dead(obj);

    D_00350cc8 = obj;

    u32 v0 = func_0016a020(obj);
    D_00350cd0 = v0;

    v0 = YS__OBJ__start_pax(obj, 0, 1, 0, 0);
    D_00350ccc = v0;
    if (v0 != 0) {
        ((Pax*)v0)->field_4 = 3;
    }

    v0 = func_0016a020(obj);
    return YS__SIGNAL__Call(4, v0);
}
}  // namespace n001aea60

// ---- 001aeae0 from src/anon/batch_w3.cpp
namespace n001aeae0 {
extern u32 D_00350cc8 asm("D_00350cc8");
extern u32 D_00350cd0 asm("D_00350cd0");
extern u32 D_00350ccc asm("D_00350ccc");
// Clears the enemy death effect globals.
void enemy_dead_pax_globals_clear() asm("enemy_dead_pax_globals_clear");
void enemy_dead_pax_globals_clear() {
    D_00350cc8 = 0;
    D_00350cd0 = 0;
    D_00350ccc = 0;
}
}  // namespace n001aeae0

// ---- 001aeb00 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001aeb00 {
u32 func_001ae9a0(u32, u32, u32, u32) asm("_Z13func_001ae9a0jjjj");
extern u8 D_00350d68 asm("D_00350d68");
// Constructor (second copy): runs the func_001ae9a0 base constructor, sets vtable D_00350d68 and
// flag 0x2 at offset 2748.
u32 func_001aeb00(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001aeb00jjjj");
u32 func_001aeb00(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = func_001ae9a0(r4, r5, r6, r7);
    r14 = *(u32*)((u32)r16 + (s32)(2748));
    r15 = (u32)&D_00350d68;
    r14 = (u32)(r14 | 0x0002u);
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)((u32)r16 + (s32)(2748)) = r14;
    return r2;
}
}  // namespace n001aeb00

// ---- 001aeb40 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001aeb40 {
u32 func_001ae9a0(u32, u32, u32, u32) asm("_Z13func_001ae9a0jjjj");
extern u8 D_00350d68 asm("D_00350d68");
// Constructor: runs the base constructor func_001ae9a0, then sets the vtable to D_00350d68 and
// flag bit 2 at offset 2748. Returns the base constructor's result.
u32 func_001aeb40(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z13func_001aeb40jjjj");
u32 func_001aeb40(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u, r16 = 0u;
    r16 = r4;
    r2 = func_001ae9a0(r4, r5, r6, r7);
    r14 = *(u32*)((u32)r16 + (s32)(2748));
    r15 = (u32)&D_00350d68;
    r14 = (u32)(r14 | 0x0002u);
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    *(u32*)((u32)r16 + (s32)(2748)) = r14;
    return r2;
}
}  // namespace n001aeb40

// ---- 001aeb80 from src/anon/batch_w45.cpp
namespace n001aeb80 {
u32 YS__DATABUFF__ReadBar(u32) asm("YS__DATABUFF__ReadBar");
BarEntry* bar_find_nth(u32, u32, s32) asm("bar_find_nth");
extern u32 ys_soundinfo_file_name asm("ys_soundinfo_file_name");
extern u32 ys_localset_tables[] asm("ys_localset_tables");
// Loads the local set table and stores its 19 entries.
void YS__LOCALSET__SysInit(void) asm("YS__LOCALSET__SysInit");
void YS__LOCALSET__SysInit(void) {
    u32 v = YS__DATABUFF__ReadBar(ys_soundinfo_file_name);
    for (s32 i = 0; i < 19; i++) {
        ys_localset_tables[i] = bar_find_nth(v, 2, i)->data;
    }
}
}  // namespace n001aeb80

// ---- 001aebf0 from src/anon/batch_w30.cpp
namespace n001aebf0 {
extern s32* ys_localset_tables[] asm("ys_localset_tables");
extern void* ys_localset_current asm("ys_localset_current");
// Selects a local set entry, or none if the index is too large.
void YS__LOCALSET__select(u8* a) asm("YS__LOCALSET__select");
void YS__LOCALSET__select(u8* a) {
    s32* t = ys_localset_tables[a[0]];
    if (a[1] >= *t) ys_localset_current = 0;
    else ys_localset_current = (u8*)t + a[1] * 24 + 4;
}
}  // namespace n001aebf0

// ---- 001aec40 from src/anon/tiny.cpp
namespace n001aec40 {
extern u32 ys_localset_current asm("ys_localset_current");
u32 get_global_1c9408c(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18get_global_1c9408cjjjj");
u32 get_global_1c9408c(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)(ys_localset_current);
}
}  // namespace n001aec40

// ---- 001aedf8 from src/anon/batch_w3734_nsa.cpp
namespace n001aedf8 {
typedef YsGameOverSub Sub;
struct Word { s32 v; };
struct Byte { u8 v; };
#define CLEAR_WORD(base, off) (((Word*)((u8*)(base) + (off)))->v = 0)
#define CLEAR_BYTE(base, off) (((Byte*)((u8*)(base) + (off)))->v = 0)
typedef TASK Tmr;
typedef YsGameOver Mgr;
extern Mgr* ys_gameover_instance asm("ys_gameover_instance");
extern u32 ys_status_flags asm("ys_status_flags");
extern u8 ys_mutex_2[] asm("ys_mutex_2");
s32 mission_info_flag_bit9(void) asm("mission_info_flag_bit9");
void YS__GAMEOVER__check_mickey(Mgr*) asm("YS__GAMEOVER__check_mickey");
void func_001c8d80(void*, s32) asm("func_001c8d80");
void YS__GAMEOVER__setup(Mgr*) asm("YS__GAMEOVER__setup");
void dk__BGM__GameOver(void) asm("dk__BGM__GameOver");
void func_002ba2e8(s32, s32) asm("func_002ba2e8");
s32 func_00195328(s32) asm("func_00195328");
void* func_001050d8(s32) asm("func_001050d8");
void YS__EVENT__EVENT(void*, s32, s32) asm("YS__EVENT__EVENT");
void YS__EVENT__set_camera_target(void*, s32) asm("YS__EVENT__set_camera_target");
void YS__EVENT__start(void*) asm("YS__EVENT__start");
void func_00138480(s32) asm("func_00138480");
Tmr* func_00102c18(s32, s32, void*) asm("func_00102c18");
void func_001af398(void) asm("func_001af398");
void func_001af3e0(void) asm("func_001af3e0");
// 0x001aec50: unwritten C2/D2 copy, same body
void func_001aec50(Mgr* m, s32 arg1, s32 mode) asm("func_001aec50");
void func_001aec50(Mgr* m, s32 arg1, s32 mode) {
    m->mode = mode;
    m->field_04 = 0;
    m->state = 0;
    m->mickey_rescue = 0;
    {
        Sub* p = &m->s1;
        Sub* q = &m->s2;
        m->s1.a = 0;
        p->b = 0;
        q->a = 0;
        CLEAR_BYTE(m, 28); CLEAR_WORD(m, 32); CLEAR_WORD(m, 36); CLEAR_WORD(m, 40);
        p->g = 0;
        q->b = 0;
        CLEAR_BYTE(m, 56); CLEAR_WORD(m, 60); CLEAR_WORD(m, 64); CLEAR_WORD(m, 68);
        q->g = 0;
    }
    ys_gameover_instance = m;
    if (m->mode == 0) {
        if (mission_info_flag_bit9()) YS__GAMEOVER__check_mickey(m);
    }
    ys_status_flags |= 2;
    if (m->mode != 2) {
        func_001c8d80(ys_mutex_2, 1);
        YS__GAMEOVER__setup(m);
    }
    dk__BGM__GameOver();
    switch (m->mode) {
    case 0: case 2: case 3:
        func_002ba2e8(19, 0);
        break;
    case 1:
        func_002ba2e8(51, 0);
        break;
    }
    if (arg1 != 0) {
        s32 r = func_00195328(0);
        void* o = func_001050d8(0xb0);
        YS__EVENT__EVENT(o, 15, r);
        YS__EVENT__set_camera_target(o, arg1);
        YS__EVENT__start(o);
    }
    func_00138480(2);
    m->task = func_00102c18(1, 15000, (void*)func_001af398);
    m->task->finalizer_p = (void*)func_001af3e0;
}

// Constructor of the game over object: clears its work, checks for the Mickey rescue,
// sets up the sequence, plays the game over music and creates its event. `mode` probably
// picks the kind of game over.
void YS__GAMEOVER__GAMEOVER(Mgr* m, s32 arg1, s32 mode) asm("YS__GAMEOVER__GAMEOVER");
void YS__GAMEOVER__GAMEOVER(Mgr* m, s32 arg1, s32 mode) {
    m->mode = mode;
    m->field_04 = 0;
    m->state = 0;
    m->mickey_rescue = 0;
    {
        Sub* p = &m->s1;
        Sub* q = &m->s2;
        m->s1.a = 0;
        p->b = 0;
        q->a = 0;
        CLEAR_BYTE(m, 28); CLEAR_WORD(m, 32); CLEAR_WORD(m, 36); CLEAR_WORD(m, 40);
        p->g = 0;
        q->b = 0;
        CLEAR_BYTE(m, 56); CLEAR_WORD(m, 60); CLEAR_WORD(m, 64); CLEAR_WORD(m, 68);
        q->g = 0;
    }
    ys_gameover_instance = m;
    if (m->mode == 0) {
        if (mission_info_flag_bit9()) YS__GAMEOVER__check_mickey(m);
    }
    ys_status_flags |= 2;
    if (m->mode != 2) {
        func_001c8d80(ys_mutex_2, 1);
        YS__GAMEOVER__setup(m);
    }
    dk__BGM__GameOver();
    switch (m->mode) {
    case 0: case 2: case 3:
        func_002ba2e8(19, 0);
        break;
    case 1:
        func_002ba2e8(51, 0);
        break;
    }
    if (arg1 != 0) {
        s32 r = func_00195328(0);
        void* o = func_001050d8(0xb0);
        YS__EVENT__EVENT(o, 15, r);
        YS__EVENT__set_camera_target(o, arg1);
        YS__EVENT__start(o);
    }
    func_00138480(2);
    m->task = func_00102c18(1, 15000, (void*)func_001af398);
    m->task->finalizer_p = (void*)func_001af3e0;
}
}  // namespace n001aedf8

// ---- .rodata 0x36d860-0x36d884: file names read through .data (0x350de8)
extern const char R_0036d860[16] asm("str_12soundinfo_bar") = "12soundinfo.bar";
extern const char R_0036d870[20] asm("str_obj_gameover_mset") = "obj/GAMEOVER.mset";

// ---- 001aefa0 from src/anon/batch_w257.cpp
namespace n001aefa0 {
#define QCOPY257(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
struct QV257 {
    f32 x, y, z, w;
    QV257() {}
    QV257(const QV257& o) { QCOPY257(this, &o); }
} __attribute__((aligned(16)));
static inline QV257 operator*(const QV257& a, f32 k) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tmfc1 $8, %2\n\tqmtc2 $8, $vf2\n\tvmulx.wxyz $vf1, $vf1, $vf2x\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "f"(k) : "$8", "memory");
    return r;
}
static inline QV257 operator+(const QV257& a, const QV257& b) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvadd.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
static inline QV257 operator-(const QV257& a, const QV257& b) {
    QV257 r;
    asm volatile("lqc2 $vf1, 0(%1)\n\tlqc2 $vf2, 0(%2)\n\tvsub.wxyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, 0(%0)" : : "r"(&r), "r"(&a), "r"(&b) : "memory");
    return r;
}
extern U1ada38Param* ys_pref_player asm("ys_pref_player");
struct S32bb { u8 pad[0x3db0]; u16 h; };
extern S32bb save_data asm("save_data");
extern u32 rand_state asm("rand_state");
u8* func_0017df58(s32) asm("func_0017df58");
s32 YS__OBJ__is_exist(u8*) asm("YS__OBJ__is_exist");
s32 YS__FRIEND__can_sacrifice_leave(u8*) asm("YS__FRIEND__can_sacrifice_leave");
f32 func_002f8b30(f32, f32) asm("func_002f8b30");
#define MAX257(a, b) ((a) > (b) ? (a) : (b))
// Game over: when every present party member can sacrifice-leave, rolls a random chance (from
// player prefs and a save counter) and sets mickey_rescue when it passes (probably Mickey's rescue).
void YS__GAMEOVER__check_mickey(YsGameOver* gameOver) asm("YS__GAMEOVER__check_mickey");
void YS__GAMEOVER__check_mickey(YsGameOver* gameOver) {
    for (s32 i = 0; i < 2; i++) {
        u8* p = func_0017df58(i);
        if (YS__OBJ__is_exist(p)) {
            if (!YS__FRIEND__can_sacrifice_leave(p)) return;
        }
    }
    f32 m = MAX257(func_002f8b30(ys_pref_player->field_d8, (f32)save_data.h), ys_pref_player->field_dc);
    rand_state *= 0x10dcd;
    if ((f32)rand_state * 2.3283064365386963e-10f < m) gameOver->mickey_rescue = 1;
}
}  // namespace n001aefa0

// ---- 001af0c0 from src/anon/batch_w76.cpp
namespace n001af0c0 {
extern u32 ys_player asm("ys_player");
void func_001af638(void) asm("func_001af638");
void func_001af6f0(void) asm("func_001af6f0");
void func_001bb468(YsGameOver*) asm("func_001bb468");
u32 request_pool_block64(s32) asm("request_pool_block64");
s32 YS__PLAYER__is_changing(U1ada38Obj*) asm("YS__PLAYER__is_changing");
u32 func_001d1438(s32) asm("func_001d1438");
u32 func_0016a020(U1ada38Obj*) asm("func_0016a020");
static inline bool Is12(U1ada38Obj* p) { return p->field_b50 == 12; }
// Sets up the game over sequence: picks the handler, requests the needed pool block
// (mode 3 uses block 33), and stores the player's form or motion state.
void YS__GAMEOVER__setup(YsGameOver* o) asm("YS__GAMEOVER__setup");
void YS__GAMEOVER__setup(YsGameOver* o)
{
    if (o->mickey_rescue == 0) func_001bb468(o);
    else o->s1.g = (void*)func_001af638;
    if (o->mode == 3) {
        o->pool_block = request_pool_block64(33);
    } else {
        o->pool_block = request_pool_block64(1);
        o->s2.g = (void*)func_001af6f0;
    }
    U1ada38Obj* p = (U1ada38Obj*)ys_player;
    if (p) {
        u32 v;
        if (YS__PLAYER__is_changing(p) || Is12(p)) v = func_001d1438(0);
        else v = func_0016a020(p) | 0x20000000;
        o->s2.a = v;
    } else {
        o->s2.a = 0;
    }
}
}  // namespace n001af0c0

// ---- 001af210 from src/anon/auto80_199_queue.cpp
namespace n001af210 {
extern u32 ys_gameover_instance asm("ys_gameover_instance");
// 0x001af190: unwritten C2/D2 copy, same body
void func_001af190(YsGameOver* gameOverAddr) asm("func_001af190");
void func_001af190(YsGameOver* gameOverAddr) {
    YsGameOver* gameOver = gameOverAddr;
    u32 field04 = (u32)gameOver->field_04;
    if (field04 != 0) {
        func_00170950(field04);
        func_00170320(5000);
    }

    u32 statusFlags = ys_status_flags;
    statusFlags &= (u32)-3;
    ys_status_flags = statusFlags;

    u32 mode = (u32)gameOver->mode;
    if (mode != 2) {
        func_001c8d98((u32)&ys_mutex_2, 1);
    }

    func_001384a0(2);
    ys_gameover_instance = 0;
}

// Ends the game over: frees its file, clears the game over status bit, unless mode 2
// does a restart step, restores the display state and clears the game over instance.
void func_001af210(u32 gameOverAddr) asm("_Z13func_001af210j");
void func_001af210(u32 gameOverAddr) {
    YsGameOver* gameOver = (YsGameOver*)gameOverAddr;
    u32 field04 = (u32)gameOver->field_04;
    if (field04 != 0) {
        func_00170950(field04);
        func_00170320(5000);
    }

    u32 statusFlags = ys_status_flags;
    statusFlags &= (u32)-3;
    ys_status_flags = statusFlags;

    u32 mode = (u32)gameOver->mode;
    if (mode != 2) {
        func_001c8d98((u32)&ys_mutex_2, 1);
    }

    func_001384a0(2);
    ys_gameover_instance = 0;
}
}  // namespace n001af210

// ---- 001af290 from src/anon/auto80_199_queue.cpp
namespace n001af290 {
extern u32 ys_gameover_instance asm("ys_gameover_instance");
// Creates the game over sequence if it is not already running.
void gameover_create(u32 paramArg) asm("_Z15gameover_createj");
void gameover_create(u32 paramArg) {
    u32 param = paramArg;
    if (ys_gameover_instance != 0) {
        return;
    }
    u32 gameOverMem = func_001050d8(80);
    return YS__GAMEOVER__GAMEOVER(gameOverMem, param, 0);
}
}  // namespace n001af290

// ---- 001af2e8 from src/anon/tiny_auto80_queue.cpp
namespace n001af2e8 {
void YS__GAMEOVER__GAMEOVER(...) asm("YS__GAMEOVER__GAMEOVER");
u32 func_001050d8(...) asm("func_001050d8");
void gameover_create_mode1() asm("_Z21gameover_create_mode1v");
extern u32 ys_gameover_instance asm("ys_gameover_instance");
// Creates the game over object (mode 1) if there is none.
void gameover_create_mode1() {
    if (ys_gameover_instance != 0) {
        return;
    }
    u32 p = func_001050d8(80);
    YS__GAMEOVER__GAMEOVER(p, 0, 1);
}
}  // namespace n001af2e8

// ---- 001af328 from src/anon/batch_w22.cpp
namespace n001af328 {
void* func_001050d8(u32) asm("func_001050d8");
void YS__GAMEOVER__GAMEOVER(void*, u32, u32) asm("YS__GAMEOVER__GAMEOVER");
void gameover_create_mode2(u32 a) asm("gameover_create_mode2");
void gameover_create_mode2(u32 a) {
    YS__GAMEOVER__GAMEOVER(func_001050d8(80), a, 2);
}
}  // namespace n001af328

// ---- 001af360 from src/anon/batch_w23.cpp
namespace n001af360 {
void* func_001050d8(u32) asm("func_001050d8");
void YS__GAMEOVER__GAMEOVER(void*, void*, s32) asm("YS__GAMEOVER__GAMEOVER");
void gameover_create_mode3(void* a) asm("gameover_create_mode3");
void gameover_create_mode3(void* a) {
    YS__GAMEOVER__GAMEOVER(func_001050d8(80), a, 3);
}
}  // namespace n001af360

// ---- 001af398 (gap: GAMEOVER task step callback)
namespace n001af398 {
extern u8* ys_gameover_instance asm("ys_gameover_instance");
s32 YS__GAMEOVER__exec(u8*) asm("YS__GAMEOVER__exec");
void TASK__kill(void*) asm("TASK__kill");
void func_001af398(void* t) asm("func_001af398");
void func_001af398(void* t) {
    if (YS__GAMEOVER__exec(ys_gameover_instance)) return;
    TASK__kill(t);
}
}  // namespace n001af398

// ---- 001af3e0 from src/anon/tiny_auto80_queue.cpp
namespace n001af3e0 {
u32 func_00105110(...) asm("func_00105110");
u32 func_001af210(...) asm("func_001af210");
void func_001af3e0(u32 a0) asm("_Z13func_001af3e0j");
extern u32 ys_gameover_instance asm("ys_gameover_instance");
// Destroys the game over manager instance if one exists: shuts it down, then frees it.
void func_001af3e0(u32 a0) {
    u32 r4 = a0, r16;
    r16 = ys_gameover_instance;
    r4 = r16;
    if (r16 != 0u) {
    u32 (*fp_call4_001af210)(u32) = (u32(*)(u32))func_001af210;
        ((void(*)(u32))fp_call4_001af210)(r4);
        r4 = r16;
    u32 (*fp_call4_00105110)(u32) = (u32(*)(u32))func_00105110;
        ((void(*)(u32))fp_call4_00105110)(r4);
    }
}
}  // namespace n001af3e0

// ---- 001af420 from src/anon/batch_w2024_g.cpp
namespace n001af420 {
struct W2024d_St { s32 mode; s32 f4; s32 step; u8 flag; u8 pad[3]; s32 f10; u8 f14[0x1c]; u8 f30[4]; };
struct W2024d_Pl { u8 pad[0xfc]; s32 fc; };
extern s32 ys_player asm("ys_player");
extern u8 D_00351eb8[] asm("D_00351eb8");
extern u8 ys_mutex_1[] asm("ys_mutex_1");
void func_002bc788(void) asm("func_002bc788");
s32 func_00197920(void) asm("func_00197920");
W2024d_Pl* func_0014ac08(void) asm("func_0014ac08");
void func_002bc798(void) asm("func_002bc798");
void YS__OBJ__set_ground_pos(s32) asm("YS__OBJ__set_ground_pos");
void YS__GAMEOVER__Reraise(void) asm("YS__GAMEOVER__Reraise");
void YS__PRIZE__ClearAll(void) asm("YS__PRIZE__ClearAll");
void func_00197738(void) asm("func_00197738");
void YS__SUMMON__start_end_thread(void) asm("YS__SUMMON__start_end_thread");
s32 YS__MUTEX__is_lock(void*, s32) asm("YS__MUTEX__is_lock");
s32 YS__CACHE_BUFF__IsFlushing(void) asm("YS__CACHE_BUFF__IsFlushing");
void func_001c8d80(void*, s32) asm("func_001c8d80");
void YS__SACRIFICE__start_for_friends(f32) asm("YS__SACRIFICE__start_for_friends");
void YS__MICKEY__ReadRequest(void) asm("YS__MICKEY__ReadRequest");
void func_001af8d8(W2024d_St*) asm("func_001af8d8");
void func_00170888(s32) asm("func_00170888");
s32 YS__SACRIFICE__IsExec(void) asm("YS__SACRIFICE__IsExec");
s32 request_pool_block64(s32) asm("request_pool_block64");
void Tz__CampMenu__StartSelector(s32, void*) asm("Tz__CampMenu__StartSelector");
void gameover_load_motion(W2024d_St*) asm("gameover_load_motion");
void dk__BGM__Continue(void) asm("dk__BGM__Continue");
void YS__MICKEY__Start(void) asm("YS__MICKEY__Start");
// Per-frame game over sequence: keeps the player on the ground, checks for revival
// (Mickey rescue or a reraise), clears prizes, waits for loads and steps through its
// states. Returns nonzero while running.
s32 YS__GAMEOVER__exec(W2024d_St* self) asm("YS__GAMEOVER__exec");
s32 YS__GAMEOVER__exec(W2024d_St* self) {
    switch (self->step) {
    case 1:
        func_002bc788();
        self->step++;
    case 2:
        if (func_00197920() != 0) break;
        if ((func_0014ac08()->fc ^ 4) != 0) break;
        func_002bc798();
        if (self->mode != 1) YS__OBJ__set_ground_pos(ys_player);
        if (self->mode == 2) {
            YS__GAMEOVER__Reraise();
            return 0;
        }
        if (self->flag) {
            YS__PRIZE__ClearAll();
        } else {
            func_00197738();
            YS__SUMMON__start_end_thread();
        }
        self->step++;
        break;
    case 0:
    case 3:
        self->step++;
        break;
    case 4:
        if (YS__MUTEX__is_lock(D_00351eb8, 0) != 0) break;
        if (YS__MUTEX__is_lock(ys_mutex_1, 0) != 0) break;
        if (YS__CACHE_BUFF__IsFlushing() != 0) break;
        func_001c8d80(D_00351eb8, 0);
        if (self->flag) {
            YS__SACRIFICE__start_for_friends(0.0f);
            YS__MICKEY__ReadRequest();
        } else {
            func_001af8d8(self);
        }
        func_00170888(0);
        self->step++;
        break;
    case 5:
        if (self->flag) {
            if (YS__SACRIFICE__IsExec() != 0) break;
            Tz__CampMenu__StartSelector(request_pool_block64(10), self->f14);
        } else {
            if (YS__CACHE_BUFF__IsFlushing() != 0) break;
            gameover_load_motion(self);
            Tz__CampMenu__StartSelector(self->f10, self->f30);
        }
        self->step++;
        break;
    case 7:
        dk__BGM__Continue();
        YS__MICKEY__Start();
        return 0;
    case 8:
        return 0;
    }
    return 1;
}
}  // namespace n001af420

// ---- 001af638 (gap: GAMEOVER callbacks)
namespace n001af638 {
extern YsGameOver* ys_gameover_instance asm("ys_gameover_instance");
void* func_0014ac08(void) asm("func_0014ac08");
void func_0014aa58(void*, s32, s32) asm("func_0014aa58");
void dbuf_clear_image_buffer(void) asm("dbuf_clear_image_buffer");
void func_001af8d8(YsGameOver*) asm("func_001af8d8");
void func_00170888(s32) asm("func_00170888");
void gameover_load_motion(YsGameOver*) asm("gameover_load_motion");
void func_00253480(s32, YsGameOverSub*) asm("func_00253480");
// Game over load callback: event 9 waits for the file and sets state 7; event 8 resets
// volume and image buffer, sets up the menu and starts its layout, then stores the event
// as state.
void func_001af638(s32 ev, s32 arg) asm("func_001af638");
void func_001af638(s32 ev, s32 arg) {
    switch (ev) {
    case 9:
        func_00170888(arg);
        ys_gameover_instance->state = 7;
        break;
    case 8:
        func_0014aa58(func_0014ac08(), 0, 0);
        dbuf_clear_image_buffer();
        func_001af8d8(ys_gameover_instance);
        func_00170888(arg);
        gameover_load_motion(ys_gameover_instance);
        func_00253480(ys_gameover_instance->pool_block, &ys_gameover_instance->s2);
        ys_gameover_instance->state = ev;
        break;
    }
}

struct Ids1af6f0 { u16 x, y, z; };
struct Loc1af6f0 {
    u8 a, b, c, pad;
    Ids1af6f0 ids;
    Loc1af6f0() { Fill(0xffff); }
    void Fill(s32 v) { a = v; b = v; c = v; ids.x = v; ids.y = v; ids.z = v; }
};
void dk__BGM__resetFlags(void) asm("dk__BGM__resetFlags");
Loc1af6f0 copy_map_jump_info(void) asm("copy_map_jump_info");
void AREA__MapJump(Loc1af6f0*, s32, s32, s32, s32) asm("AREA__MapJump");
// Game over choice handler: on "continue" resets music and jumps back to the saved map
// point.
void func_001af6f0(s32 ev) asm("func_001af6f0");
void func_001af6f0(s32 ev) {
    Loc1af6f0 l;
    switch (ev) {
    case 1:
        break;
    case 2:
        dk__BGM__resetFlags();
        l = copy_map_jump_info();
        AREA__MapJump(&l, 0x80000001, 1, 1, 0);
        break;
    }
}
}  // namespace n001af638

// ---- 001af778 from src/anon/batch_w33.cpp
namespace n001af778 {
extern void* ys_gameover_mset_name asm("ys_gameover_mset_name");
void* func_001708f8(void*, s32) asm("func_001708f8");
void* YS__GAMEOVER__get_motion(void*, void*) asm("YS__GAMEOVER__get_motion");
struct Obj1af { u8 pad[4]; void* a; u8 pad2[40]; void* b; void* c; };
void gameover_load_motion(Obj1af* o) asm("gameover_load_motion");
void gameover_load_motion(Obj1af* o) {
    o->a = func_001708f8(ys_gameover_mset_name, -1);
    o->c = YS__GAMEOVER__get_motion(o, o->b);
}
}  // namespace n001af778

// ---- 001af7c0 from src/anon/batch_w8008.cpp
namespace n001af7c0 {
struct W8008Ent { u8 pad[8]; s32 f8; };
struct W8008Arg { s32 type; void* f4; };
struct W8008CD { u8 pad[7]; u8 num; };
static inline bool w8008_ok(W8008Ent* e) { return e && e->f8; }
extern char D_0036d8b0[] asm("D_0036d8b0");
W8008CD* w8008_GetCharaData(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
s32 w8008_sprintf(char*, const char*, u32) asm("_Z7sprintfjjjj");
W8008Ent* bar_find_nth(void*, s32, s32) asm("bar_find_nth");
W8008Ent* bar_find_named(s32, s32, s32, s32) asm("bar_find_named");
// Returns the game over motion for character `id`: picks the motion archive by type,
// finds the entry named from the character number, and returns its motion data (0 if
// missing).
s32 YS__GAMEOVER__get_motion(W8008Arg* a, u32 id) asm("YS__GAMEOVER__get_motion");
s32 YS__GAMEOVER__get_motion(W8008Arg* a, u32 id)
{
    W8008CD* cd = w8008_GetCharaData(id);
    s32 k = 0;
    switch (a->type) {
    case 0: k = 0xfc; break;
    case 1: case 3: k = 0xfd; break;
    }
    W8008Ent* e = bar_find_nth(a->f4, -1, k);
    if (!w8008_ok(e)) return 0;
    char buf[16];
    const char* fmt = D_0036d8b0;
    u8 num = cd->num;
    s32 h = e->f8;
    w8008_sprintf(buf, fmt, num);
    e = bar_find_named(h, -1, buf[0] | (buf[1] << 8) | (buf[2] << 16) | (buf[3] << 24), 2);
    if (!w8008_ok(e)) return 0;
    return bar_find_nth((void*)e->f8, 9, 0)->f8;
}
}  // namespace n001af7c0

// ---- 001af8d8 from src/anon/auto80_199_queue.cpp
namespace n001af8d8 {
extern u32 ys_gameover_mset_name asm("ys_gameover_mset_name");
// Game over: loads the game over files and the object entry needed for the continue
// scene.
u32 func_001af8d8(u32 gameOverAddr) asm("_Z13func_001af8d8j");
u32 func_001af8d8(u32 gameOverAddr) {
    YsGameOver* gameOver = (YsGameOver*)gameOverAddr;
    func_00170320(5000);
    u32 result = func_00170518(ys_gameover_mset_name, 5000, 0);

    u32 objEntry = (u32)gameOver->s2.a;
    if (objEntry != 0) {
        return YS__OBJENTRY__ReadRequest(objEntry, (u32)-1, 30);
    }
    return result;
}
}  // namespace n001af8d8

// ---- 001af938 from src/anon/batch_w1578_g.cpp
namespace n001af938 {
void* W1578_AREA_Alloc(u32) asm("_ZN4AREA5AllocEj");
void* W1578_JmInfo_GetCharaData(u32) asm("_ZN2Tz6JmInfo12GetCharaDataEj");
void W1578_YS_SUMMON_LeaveTink(void) asm("_ZN2YS6SUMMON9LeaveTinkEv");
s32 YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
f32 W1578_ObjCamera_getObjBackDirection(u32) asm("_ZN2dk9ObjCamera19getObjBackDirectionEv");
void YS__SUMMON__SUMMON(f32, u8*, void*, s32) asm("YS__SUMMON__SUMMON");
void W1578_YS_ACT_push(u8*, char*) asm("_ZN2YS3ACT4pushEPc");
void dk__BGM__Continue(void) asm("dk__BGM__Continue");
extern u32 ys_player asm("ys_player");
extern u32 ys_status_flags asm("ys_status_flags");
extern char str_act_reraise[] asm("str_act_reraise");
// Game over rescue: makes Mickey (or the rescue summon) appear near Sora to revive him.
void YS__GAMEOVER__Reraise(void) asm("YS__GAMEOVER__Reraise");
void YS__GAMEOVER__Reraise(void) {
    W1578_YS_SUMMON_LeaveTink();
    u32 obj = ys_player;
    u8* p = (u8*)W1578_AREA_Alloc(0xd00);
    void* cd = W1578_JmInfo_GetCharaData(0x4f4);
    s32 r = YS__OBJ__get_pos(obj);
    YS__SUMMON__SUMMON(W1578_ObjCamera_getObjBackDirection(obj), p, cd, r);
    W1578_YS_ACT_push(p + 0x300, str_act_reraise);
    ys_status_flags &= ~2;
    dk__BGM__Continue();
}
}  // namespace n001af938

// ---- 001af9e8 from src/anon/tiny.cpp
namespace n001af9e8 {
extern u32 ys_gameover_instance asm("ys_gameover_instance");
u32 YS__GAMEOVER__IsExec(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__GAMEOVER__IsExecjjjj");
u32 YS__GAMEOVER__IsExec(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0;
    (void)a1;
    (void)a2;
    (void)a3;
    return (ys_gameover_instance != 0);
}
}  // namespace n001af9e8

// ---- 001af9f8 from src/anon/tiny_auto80_queue.cpp
namespace n001af9f8 {
void to_1025f8(...) asm("to_1025f8");
void YS__GAMEOVER__Abort() asm("_Z19YS__GAMEOVER__Abortv");
extern u32 ys_gameover_instance asm("ys_gameover_instance");
extern u32 field_task_manager asm("field_task_manager");
// Aborts the game over sequence if it is running.
void YS__GAMEOVER__Abort() {
    YsGameOver* p = (YsGameOver*)ys_gameover_instance;
    if (p == 0) {
        return;
    }
    u32 handle = (u32)p->task;
    to_1025f8(field_task_manager, handle);
}
}  // namespace n001af9f8

// ---- 001afa30 from src/anon/tiny_wrappers_imp.cpp
namespace n001afa30 {
extern u32 sys_vtbl asm("sys_vtbl");
u32 sys_table_vtbl_reset_slots(u32, u32, u32, u32) asm("_Z26sys_table_vtbl_reset_slotsjjjj");
// Sets the vibration table and resets its slots.
u32 sys_table_set_vtbl(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18sys_table_set_vtbljjjj");
u32 sys_table_set_vtbl(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r15 = 0u;
    sys_vtbl = r4;
    return sys_table_vtbl_reset_slots(r4, r5, r6, r7);
}
}  // namespace n001afa30

// ---- 001afa50 from src/anon/batch_w19.cpp
namespace n001afa50 {
struct Trio { s32 a, b, c; };
extern Trio ys_voice_bank_slots[3] asm("ys_voice_bank_slots");
// Clears the 3 voice table slots.
void sys_table_vtbl_reset_slots(u32, u32, u32, u32) asm("_Z26sys_table_vtbl_reset_slotsjjjj");
void sys_table_vtbl_reset_slots(u32, u32, u32, u32) {
    Trio* p;
    for (p = ys_voice_bank_slots; (s32)p < (s32)(ys_voice_bank_slots + 3); p++) {
        p->a = 0;
        p->b = -1;
        p->c = -1;
    }
}
}  // namespace n001afa50

// ---- 001afa88 from src/anon/auto80_199_queue.cpp
namespace n001afa88 {
extern u32 ys_voice_read_end asm("ys_voice_read_end");
// Waits until no other task is reading a voice, then takes the voice read lock.
void voice_wait_acquire(u32 ownerArg) asm("_Z18voice_wait_acquirej");
void voice_wait_acquire(u32 ownerArg) {
    u32 owner = ownerArg;
    if (ys_voice_read_end != 0) {
        do {
            func_00102448(owner, 0);
        } while (ys_voice_read_end != 0);
    }
    ys_voice_read_end = owner;
}
}  // namespace n001afa88

// ---- 001afae0 from src/anon/tiny.cpp
namespace n001afae0 {
void YS__VOICE__ReadEnd(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z18YS__VOICE__ReadEndjjjj");
extern u32 ys_voice_read_end asm("ys_voice_read_end");
void YS__VOICE__ReadEnd(u32 a0, u32 a1, u32 a2, u32 a3) {
    ys_voice_read_end = 0;

}
}  // namespace n001afae0

// ---- 001afaf0 from src/anon/auto80_199_queue.cpp
namespace n001afaf0 {
void voice_wait_acquire(u32 a0) asm("_Z18voice_wait_acquirej");
// Loads the three game over voice entries (566-568) into a temporary buffer after
// clearing the voice flags, then finishes the voice read.
void func_001afaf0(u32 owner) asm("_Z13func_001afaf0j");
void func_001afaf0(u32 owner) {
    voice_wait_acquire(owner);

    u32* p = (u32*)(D_01c90000 + 16528);
    u32* end = (u32*)(D_01c90000 + 16564);
    do {
        *p &= (u32)-2;
        p = (u32*)((u8*)p + 12);
    } while ((s32)(u32)p < (s32)(u32)end);

    u32 buf = YS__CACHE_BUFF__FixAlloc(0x00080000);
    YS__VOICE__ReadEntryId(566, buf);
    YS__VOICE__ReadEntryId(567, buf);
    YS__VOICE__ReadEntryId(568, buf);
    func_00170c00(buf);
    return YS__VOICE__ReadEnd();
}
}  // namespace n001afaf0

// ---- 001afb80 from src/anon/auto80_199_queue.cpp
namespace n001afb80 {
void voice_wait_acquire(u32 a0) asm("_Z18voice_wait_acquirej");
// Loads voice entry `entryId` of voice bank `bankKey` into `buf`: waits for the voice
// loader, clears the bank's ready flag, reads the entry and finishes the read.
void func_001afb80(u32 owner, u32 bufArg, u32 bankKeyArg, u32 entryIdArg) asm("_Z13func_001afb80jjjj");
void func_001afb80(u32 owner, u32 bufArg, u32 bankKeyArg, u32 entryIdArg) {
    u32 bankKey = bankKeyArg;
    u32 buf = bufArg;
    u32 entryId = entryIdArg;

    voice_wait_acquire(owner);

    s32 idx = YS__VOICE__GetBank(bankKey);
    if (idx >= 0) {
        u32* p = (u32*)(D_01c90000 + 16528 + idx * 12);
        *p &= (u32)-2;
    }

    YS__VOICE__ReadEntryId(entryId, buf);
    return YS__VOICE__ReadEnd();
}
}  // namespace n001afb80

// ---- 001afc00 from src/anon/batch_w2394_nsa.cpp
namespace n001afc00 {
struct VT { u8 pad[76]; u16 id; };
struct VO { u8 pad[48]; u16 sub; };
struct Slot { u32 flags; u32 id; u32 sub; };
extern Slot ys_voice_bank_slots[3] asm("ys_voice_bank_slots");
extern char* region_data_language asm("region_data_language");
extern char str_voice_folder_us[] asm("str_voice_folder_us");
extern char str_voice_battle_vsb_fmt[] asm("str_voice_battle_vsb_fmt");
extern u8 area_current asm("area_current");
extern u32 D_00350e00[] asm("D_00350e00");
extern U1ada38VoiceWait* ys_voice_read_end asm("ys_voice_read_end");
VT* func_0016e920(u32) asm("func_0016e920");
VO* YS__AREAINFO__Get(s32, s32) asm("YS__AREAINFO__Get");
s32 func_00105c30(void) asm("func_00105c30");
u32 func_00105ee8(u8) asm("func_00105ee8");
void sprintf(char*, const char*, ...) asm("sprintf");
void YS__FILE__ReadBack(char*, void*, void (*)(void), s32) asm("YS__FILE__ReadBack");
void func_001afdd0(void) asm("func_001afdd0");
void func_00102448(U1ada38VoiceWait*, s32) asm("func_00102448");
static inline bool same(Slot* e, u32 id, u32 sub) { return e->id == id && e->sub == sub; }
// Loads the battle voice bank of voice set `a` for the current area into one of three slots
// (buffer `b`): if already loaded just marks that slot used, otherwise builds the file name, reads
// it and waits for the read to finish.
void YS__VOICE__ReadEntryId(u32 a, void* b) asm("YS__VOICE__ReadEntryId");
void YS__VOICE__ReadEntryId(u32 a, void* b)
{
    char buf[48];
    if ((a == 0)) return;
    VT* v = func_0016e920(a);
    if ((v == 0)) return;
    u32 id = v->id;
    if ((id - 1 >= 15)) return;
    u32 sub = YS__AREAINFO__Get(-1, -1)->sub;
    s32 i;
    for (i = 0; i < 3; i++) {
        if (same(&ys_voice_bank_slots[i], id, sub)) {
            ys_voice_bank_slots[i].flags |= 1;
            return;
        }
    }
    for (i = 0; i < 3; i++) {
        if ((ys_voice_bank_slots[i].flags & 1) == 0) break;
    }
    char* lang = region_data_language;
    ys_voice_bank_slots[i].flags |= 1;
    ys_voice_bank_slots[i].id = id;
    ys_voice_bank_slots[i].sub = sub;
    if (func_00105c30() == 8) lang = str_voice_folder_us;
    sprintf(buf, str_voice_battle_vsb_fmt, lang, func_00105ee8(area_current), sub, D_00350e00[id]);
    YS__FILE__ReadBack(buf, b, func_001afdd0, i);
    ys_voice_read_end->pending = 1;
    while (ys_voice_read_end->pending) func_00102448(ys_voice_read_end, 0);
}
}  // namespace n001afc00

// ---- 001afdd0 (gap: load-done callback passed by 0x1afc00)
namespace n001afdd0 {
void func_001afe18_cb(s32, s32, s32) asm("voice_wait_clear_pending");
void func_001afe18_cb1(s32) asm("voice_wait_clear_pending");
void sound_request_iop_voice_transfer(s32, s32, s32, void (*)(s32, s32, s32), s32) asm("sound_request_iop_voice_transfer");
void func_001afdd0(s32 a, s32 b, s32 c) asm("func_001afdd0");
void func_001afdd0(s32 a, s32 b, s32 c) {
    if (b) sound_request_iop_voice_transfer(c, a, b, func_001afe18_cb, 0);
    else func_001afe18_cb1(0);
}
}  // namespace n001afdd0

// ---- 001afe18 from src/anon/batch_w1667.cpp
namespace n001afe18 {
extern U1ada38VoiceWait* ys_voice_read_end asm("ys_voice_read_end");
void voice_wait_clear_pending(void) asm("voice_wait_clear_pending");
void voice_wait_clear_pending(void) {
    U1ada38VoiceWait* p = ys_voice_read_end;
    if (p) p->pending = 0;
}
}  // namespace n001afe18

// ---- 001afe30 from src/anon/batch_w11.cpp
namespace n001afe30 {
struct E1af { u32 a; s32 key; u32 c; };
extern E1af ys_voice_bank_slots[3] asm("ys_voice_bank_slots");
// Returns which of the 3 voice banks holds the given voice key, or -1.
s32 YS__VOICE__GetBank(s32 key) asm("YS__VOICE__GetBank");
s32 YS__VOICE__GetBank(s32 key) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (ys_voice_bank_slots[i].key == key) return i;
    }
    return -1;
}
}  // namespace n001afe30

// ---- 001afe70 from src/anon/batch_w39.cpp
namespace n001afe70 {
u8* YS__VOICE__GetTableNum(u32, u32, u32) asm("YS__VOICE__GetTableNum");
int voice_table_pick_random(u8*, u32, u32) asm("voice_table_pick_random");
// Picks a voice from the voice table; returns -1 if there is none.
int voice_table_pick(u32 a, u32 b, u32 c, u32* out) asm("voice_table_pick");
int voice_table_pick(u32 a, u32 b, u32 c, u32* out) {
    u8* r = YS__VOICE__GetTableNum(a, b, c);
    if (!r) return -1;
    *out = r[2];
    return voice_table_pick_random(r, a, c);
}
}  // namespace n001afe70

// ---- 001afee8 from src/anon/batch_wcx.cpp
namespace n001afee8 {
s32 func_00181500(s32) asm("func_00181500");
// Returns the party voice slot for a pair of characters, or -1 (depends on story flags).
s32 YS__VOICE__GetPartyNum(s32 a, s32 b) asm("YS__VOICE__GetPartyNum");
s32 YS__VOICE__GetPartyNum(s32 a, s32 b)
{
    if (a == b) return -1;
    if (!func_00181500(6220) && !func_00181500(6156) && !func_00181500(6190)) {
        if (a == 5 || b == 5) return -1;
    }
    if ((u32)(b - 1) >= 15) return -1;
    if ((u32)(b - 1) < 3) return b - 1;
    return b == 15 ? 4 : 3;
}
}  // namespace n001afee8

// ---- 001aff90 from src/anon/batch_w1749.cpp
namespace n001aff90 {
struct E14 { u8 a; u8 b; u8 pad[12]; };
struct Tbl { s32 x; s32 n; E14 e[1]; };
extern Tbl* sys_vtbl asm("sys_vtbl");
// Finds a voice table entry by its two keys.
E14* YS__VOICE__GetTableNum(s32 a, s32 b) asm("YS__VOICE__GetTableNum");
E14* YS__VOICE__GetTableNum(s32 a, s32 b)
{
    E14* e = sys_vtbl->e;
    for (s32 i = 0; i < sys_vtbl->n; i++, e++) {
        if (e->a == a && e->b == b) return e;
    }
    return 0;
}
}  // namespace n001aff90

// ---- 001affe0 from src/anon/batch_w273.cpp
namespace n001affe0 {
typedef unsigned long long u64_273 __attribute__((mode(DI)));
struct Ent273 { s8 id; s8 w; };
struct Tbl273 { u8 pad[4]; Ent273 e[5]; };
extern u32 rand_state asm("rand_state");
u64_273 __udivdi3(u64_273, u64_273) asm("__udivdi3");
s32 voice_resolve_speaker(void*, s32, s32, s32) asm("voice_resolve_speaker");
static inline u32 rnd273(void) {
  rand_state = rand_state * 0x10dcd;
  return rand_state;
}
// Picks a random voice entry from voice table `t` for speakers `a1`/`a2`. Returns the
// entry index.
s32 voice_table_pick_random(Tbl273* t, s32 a1, s32 a2) asm("voice_table_pick_random");
s32 voice_table_pick_random(Tbl273* t, s32 a1, s32 a2) {
  s32 out[5];
  s32 cnt = 0;
  s32 i = 0;
  s32 pct = __udivdi3(rnd273(), 0x28f5c29);
  u8* e = (u8*)t;
  s32* o = out;
  for (; i < 5; i++, e += 2) {
    s32 r = voice_resolve_speaker(t, a1, (s8)e[4], a2);
    if (r >= 0) {
      if ((s8)e[5] > 0) {
        pct -= (s8)e[5];
        if (pct < 0) return r;
      } else {
        *o++ = r;
        cnt++;
      }
    }
  }
  if (cnt > 0) {
    u32 s = rnd273();
    u64_273 d = __udivdi3((u64_273)(u32)(cnt - 1) + 0x100000000ULL, (u32)cnt);
    return out[(s32)__udivdi3(s, d)];
  }
  return -1;
}
}  // namespace n001affe0

// ---- 001b0148 from src/anon/batch_w12.cpp
namespace n001b0148 {
s32 YS__VOICE__GetPartyNum(s32, s32) asm("YS__VOICE__GetPartyNum");
// Resolves a voice speaker id: -3 means a party member, other negatives give -1.
s32 voice_resolve_speaker(s32 x, s32 a, s32 v, s32 b) asm("voice_resolve_speaker");
s32 voice_resolve_speaker(s32 x, s32 a, s32 v, s32 b) {
    if (v < 0) {
        if (v == -3) return YS__VOICE__GetPartyNum(a, b);
        return -1;
    }
    return v;
}
}  // namespace n001b0148

// ---- 001b0188 from src/anon/tiny_auto80_fptr4.cpp
namespace n001b0188 {
u32 YS__VOICE__dtor_base(u32, u32, u32, u32) asm("_Z20YS__VOICE__dtor_basejjjj");
u32 YS__VOICE__stop(u32, u32, u32, u32) asm("_Z15YS__VOICE__stopjjjj");
extern u8 ys_voice_vtable asm("ys_voice_vtable");
// Voice destructor body: puts back the voice vtable and stops the voice.
u32 YS__VOICE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z20YS__VOICE__dtor_basejjjj");
u32 YS__VOICE__dtor_base(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_voice_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_001b0330)(u32, u32, u32, u32) = YS__VOICE__stop;
    r2 = fp_call4_001b0330(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001b0188

// ---- 001b01b0 from src/anon/tiny_auto80_fptr4.cpp
namespace n001b01b0 {
u32 YS__VOICE__stop(u32, u32, u32, u32) asm("_Z15YS__VOICE__stopjjjj");
extern u8 ys_voice_vtable asm("ys_voice_vtable");
// Voice destructor body: puts back the voice vtable and stops the voice.
u32 YS__VOICE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z15YS__VOICE__dtorjjjj");
u32 YS__VOICE__dtor(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2, r15;
    r15 = (u32)&ys_voice_vtable;
    *(u32*)((u32)r4 + (s32)(0)) = r15;
    u32 (*fp_call4_001b0330)(u32, u32, u32, u32) = YS__VOICE__stop;
    r2 = fp_call4_001b0330(r4, r5, r6, r7);
    return r2;
}
}  // namespace n001b01b0

// ---- 001b01d8 from src/anon/batch_w11.cpp
namespace n001b01d8 {
extern u32 ys_voice_vtable asm("ys_voice_vtable");
void YS__VOICE__stop(void*) asm("YS__VOICE__stop");
void func_00106420(void*) asm("func_00106420");
// Voice destructor: stops the voice and frees itself.
void YS__VOICE__deletingDtor(void** p) asm("YS__VOICE__deletingDtor");
void YS__VOICE__deletingDtor(void** p) {
    *p = &ys_voice_vtable;
    YS__VOICE__stop(p);
    func_00106420(p);
}
}  // namespace n001b01d8

// ---- 001b0210 from src/anon/batch_w13.cpp
namespace n001b0210 {
// Requests a voice clip if nothing is playing or the new one has at least the same priority.
void YS__VOICE__request(YsVoice* p, s32 a1, s32 a2, s32 a3) asm("YS__VOICE__request");
void YS__VOICE__request(YsVoice* p, s32 request_id, s32 request_priority, s32 a3) {
    if ((p->request_id < 0 && p->field_10 == 0) || request_priority >= p->request_priority) {
        p->request_id = request_id;
        p->request_priority = request_priority;
        p->field_18 = a3;
    }
}
}  // namespace n001b0210

// ---- 001b0250 from src/anon/batch_w77.cpp
namespace n001b0250 {
struct Obj;
typedef u32 (*MkFn)(Obj*, s32, u32);
struct Obj { void** vt; u32 f4; s32 id; u32 f12; u32 h16; u32 f20; u32 h24; };
void YS__VOICE__stop(Obj*) asm("YS__VOICE__stop");
s32 YS__VOICE__is_play(Obj*) asm("YS__VOICE__is_play");
u32 YS__OBJ__get_pos(u32) asm("YS__OBJ__get_pos");
s32 SOUND__isPlaySe(u32) asm("SOUND__isPlaySe");
s32 YS__OBJ__is_exist(u32) asm("YS__OBJ__is_exist");
void SOUND__setPosSe(u32, u32) asm("SOUND__setPosSe");
// Voice per-frame update: plays a requested voice at its owner's position, or keeps a
// playing voice following its owner; clears it when it stops or the owner is gone.
void YS__VOICE__exec(Obj* o) asm("YS__VOICE__exec");
void YS__VOICE__exec(Obj* o)
{
    s32 id = o->id;
    if (id >= 0) {
        YS__VOICE__stop(o);
        o->h16 = ((MkFn)o->vt[2])(o, id, YS__OBJ__get_pos(o->h24));
        return;
    }
    if (!YS__VOICE__is_play(o)) return;
    if (SOUND__isPlaySe(o->h16)) {
        if (o->h24 && YS__OBJ__is_exist(o->h24)) {
            SOUND__setPosSe(o->h16, YS__OBJ__get_pos(o->h24));
            return;
        }
        o->h24 = 0;
    } else {
        o->h16 = 0;
        o->h24 = 0;
    }
}
}  // namespace n001b0250

// ---- 001b0320 from src/anon/tiny.cpp
namespace n001b0320 {
u32 YS__VOICE__is_play(u32 voice, u32 a1, u32 a2, u32 a3) asm("_Z18YS__VOICE__is_playjjjj");
u32 YS__VOICE__is_play(u32 voice, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (*(u32*)((u32)voice + (16)) != 0);
}
}  // namespace n001b0320

// ---- 001b0330 from src/anon/batch_w18.cpp
namespace n001b0330 {
u32 YS__VOICE__is_play(u32, u32, u32, u32) asm("YS__VOICE__is_play");
void SOUND__destroySe(u32, u32) asm("SOUND__destroySe");
// Stops a voice if it is playing and clears its sound handle and id.
void YS__VOICE__stop(u32 voice, u32 a1, u32 a2, u32 a3) asm("_Z15YS__VOICE__stopjjjj");
void YS__VOICE__stop(u32 voice, u32 a1, u32 a2, u32 a3) {
    u32* p = (u32*)voice;
    if (YS__VOICE__is_play(voice, a1, a2, a3)) {
        SOUND__destroySe(p[4], 0);
        p[4] = 0;
    }
    p[2] = (u32)-1;
}
}  // namespace n001b0330

// ---- 001b0370 from src/anon/tiny_wrappers_more.cpp
namespace n001b0370 {
u32 SOUND__createIopVoice(u32, u32, u32, u32) asm("_Z21SOUND__createIopVoicejjjj");
u32 YS__VOICE_IOP__play(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z19YS__VOICE_IOP__playjjjj");
u32 YS__VOICE_IOP__play(u32 a0, u32 a1, u32 a2, u32 a3) {
    return SOUND__createIopVoice(((u32)(*(u32*)((u32)(a0) + 28u))), a1, a2, ((u32)(*(u32*)((u32)(a0) + 20u))));
}
}  // namespace n001b0370

// ---- 001b0390 (gap: wrapper like 0x1b0370)
namespace n001b0390 {
u32 func_002bc688(u32, u32, u32, u32) asm("func_002bc688");
u32 func_001b0390(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001b0390");
u32 func_001b0390(u32 a0, u32 a1, u32 a2, u32 a3) {
    return func_002bc688(((u32)(*(u32*)((u32)(a0) + 28u))), a1, a2, ((u32)(*(u32*)((u32)(a0) + 20u))));
}
}  // namespace n001b0390

// ---- 001b03b0 from src/anon/auto80_199_queue.cpp
namespace n001b03b0 {
// Static init for the IOP voice banks: clears both slots.
void YS__VOICE_IOP__static_init_destruct(s32 initFlag, s32 priority) asm("_Z35YS__VOICE_IOP__static_init_destructii");
void YS__VOICE_IOP__static_init_destruct(s32 initFlag, s32 priority) {
    if ((u32)priority == 0xffffu && initFlag == 1) {
        u32* slot = (u32*)(D_01c90000 + 16528);
        s32 remaining = 2;
        const s32 endMark = -1;
        do {
            slot[0] = 0;
            remaining -= 1;
            func_0031cc28((u32)slot);
            slot[1] = (u32)-1;
            slot[2] = (u32)-1;
            slot = (u32*)((u8*)slot + 12);
        } while (remaining != endMark);
    }
}
}  // namespace n001b03b0

// ---- 001b0428 from src/anon/tiny_wrappers_more.cpp
namespace n001b0428 {
u32 YS__VOICE_IOP__static_init_destruct(u32, u32, u32, u32) asm("_Z35YS__VOICE_IOP__static_init_destructjjjj");
u32 unit_001ada38__static_init(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z26unit_001ada38__static_initjjjj");
u32 unit_001ada38__static_init(u32 a0, u32 a1, u32 a2, u32 a3) {
    return YS__VOICE_IOP__static_init_destruct(0x00000001u, 0x0000ffffu, a2, a3);
}
}  // namespace n001b0428

// ---- .rodata 0x36d8b0-0x36d960: formats and voice folder names (0x350e04 table)
extern const char R_0036d8b0[8] asm("D_0036d8b0") = "%03d0";
extern const char R_0036d8b8[8] asm("str_act_reraise") = "reraise";
extern const char R_0036d8c0[8] asm("str_voice_folder_sora") = "sora";
extern const char R_0036d8c8[8] asm("str_voice_folder_donald") = "donald";
extern const char R_0036d8d0[8] asm("str_voice_folder_goofy") = "goofy";
extern const char R_0036d8d8[8] asm("str_voice_folder_micky") = "micky";
extern const char R_0036d8e0[8] asm("str_voice_folder_auron") = "auron";
extern const char R_0036d8e8[8] asm("str_voice_folder_mulan") = "mulan";
extern const char R_0036d8f0[8] asm("str_voice_folder_aladdin") = "aladdin";
extern const char R_0036d8f8[8] asm("str_voice_folder_sparrow") = "sparrow";
extern const char R_0036d900[8] asm("str_voice_folder_beast") = "beast";
extern const char R_0036d908[8] asm("str_voice_folder_jack") = "jack";
extern const char R_0036d910[8] asm("str_voice_folder_simba") = "simba";
extern const char R_0036d918[8] asm("str_voice_folder_tron") = "tron";
extern const char R_0036d920[8] asm("str_voice_folder_riku") = "riku";
extern const char R_0036d928[8] asm("str_voice_folder_roxas") = "roxas";
extern const char R_0036d930[8] asm("str_voice_folder_pin") = "pin";
extern const char R_0036d938[8] asm("str_voice_folder_us") = "us";
extern const char R_0036d940[32] asm("str_voice_battle_vsb_fmt") = "voice/%s/battle/%s%d_%s.vsb";

