/*
 * System overview: the EE side of the sound driver ("ssl"), talking to the sound module on the IOP.
 * What it does in the game: SslInit binds the sound SIF RPC server and exchanges buffer addresses
 *   with the IOP; commands are copied into free 64-byte slots and DMAed to the IOP;
 *   ssl_wave_transfer, ssl_bgm_transfer and the SE loader check the 2-byte header ("WD", "BG",
 *   "Se") and send the data (printing a red error and hex dump on bad data); ssl_clear_bank and
 *   ssl_set_reverb_depth are simple commands.
 * Build: -O0 with the default -G8, so its small globals (ssl_iop_cmd_buf, ssl_iop_buffer, the
 *   escape strings) are $gp-relative.
 * Globals: ssl_cmd_slots, ssl_cmd_dma. Connections: the dk::BGM / dk::BGSE players.
 */
// Linked unit (see linked_units.tsv); one namespace per old matched source.
#include "../common/types.h"
#include "tiny_auto80_solver_structs.hpp"
#include <stdarg.h>

// 002b6678 (was src/anon/batch_w61_O0.cpp)
namespace n002b6678 {
void func_003058a0(u32) asm("func_003058a0");
struct E64 { u32 used; u8 pad[60]; };
extern E64 ssl_cmd_slots[512] asm("ssl_cmd_slots");
/*TARGET 002b6678*/
// Returns the index of the first free 64-byte slot, or -1.
s32 ssl_find_free_command_slot(void) asm("ssl_find_free_command_slot");
// Returns the index of the first free 64-byte slot, or -1.
s32 ssl_find_free_command_slot(void) {
    func_003058a0(0);
    for (s32 i = 0; i < 512; i++) {
        if (ssl_cmd_slots[i].used == 0) return i;
    }
    return -1;
}
}  // namespace n002b6678

// 002b6708, 002b691c (were whole asm: src/anon/asm_002b6708.s, asm_002b691c.s)
// Sound driver (SIF RPC) code, built -O0 with the default -G8: its two small globals (ssl_iop_cmd_buf, ssl_iop_buffer) are
// addressed from $gp (GPREL16 relocations, so they follow _gp and the data).
namespace n002b6708 {
extern "C" {
s32 ssl_find_free_command_slot(void);
void FlushCache(s32);
s32 sceSifDmaStat(s32);
void printf(const char*, ...);
s32 sceSifBindRpc(void*, u32, s32);
s32 sceSifCallRpc(void*, u32, u32, void*, s32, void*, s32, void*, void*);
}
u32 sceSifSetDma(void*, s32) asm("sifcmd_set_dma");
void w_002fde18(void*, u32, u32) asm("_Z6memsetjjjj");
struct DmaT { void* src; void* dst; s32 size; s32 attr; };
extern DmaT ssl_cmd_dma[] asm("ssl_cmd_dma");
extern s32 ssl_cmd_slots[] asm("ssl_cmd_slots");
extern s32 main_frame_counter[] asm("main_frame_counter");  // unsized: stays lui-addressed under -G8
struct RpcCd { u8 pad[0x24]; void* serve; };
extern RpcCd ssl_rpc_client asm("ssl_rpc_client");
struct SndBuf { s32 a; void* b; void* c; void* d; u8 pad[240]; };
extern SndBuf ssl_rpc_buf asm("ssl_rpc_buf");
extern u8 D_01e2a080[] asm("D_01e2a080");
extern u8 D_01e2a3c0[] asm("D_01e2a3c0");
extern s32 ssl_iop_cmd_buf asm("ssl_iop_cmd_buf");  // IOP command buffer address
extern s32 ssl_iop_buffer asm("ssl_iop_buffer");
/* size notes for the assembler: let -G8 make the accesses gp-relative */
__asm__(".extern ssl_iop_cmd_buf, 4");
__asm__(".extern ssl_iop_buffer, 4");

// Copies n int arguments into a free 64-byte command slot and DMAs it to the IOP; returns the slot.
s32 ssl_send_command(s32 n, ...) asm("ssl_send_command");
s32 ssl_send_command(s32 n, ...) {
    va_list ap;
    s32 i;
    s32 r;
    s32 id;
    id = ssl_find_free_command_slot();
    if (id < 0) return -1;
    va_start(ap, n);
    for (i = 0; i < n; i++) {
        ssl_cmd_slots[id * 16 + i] = va_arg(ap, s32);
    }
    ssl_cmd_slots[id * 16 + 15] = 1;
    (&ssl_cmd_dma[id])[0].src = &ssl_cmd_slots[id * 16];
    (&ssl_cmd_dma[id])[0].dst = (void*)(ssl_iop_cmd_buf + id * 64);
    (&ssl_cmd_dma[id])[0].size = 64;
    (&ssl_cmd_dma[id])[0].attr = 0;
    FlushCache(0);
    for (;;) {
        r = sceSifSetDma(&ssl_cmd_dma[id], 1);
        if (r == 0) {
            printf("\x1b[44m%06d:\x1b[0m", main_frame_counter[0]);
            printf("PlayList dma error = %d\n", r);
            continue;
        }
        break;
    }
    while (sceSifDmaStat(r) >= 0);
    return id;
}

// Binds the sound RPC server and exchanges the buffer addresses with the IOP.
s32 SslInit(u32 a0) asm("_Z7SslInitjjjj");
s32 SslInit(u32 a0) {
    s32 cnt;
    s32 r;
    w_002fde18(ssl_cmd_slots, 0, 0x8000);
    w_002fde18(&ssl_rpc_buf, 0, 256);
    while (1) {
        if (sceSifBindRpc(&ssl_rpc_client, 17, 0) < 0) {
            printf("\x1b[44m%06d:\x1b[0m", main_frame_counter[0]);
            printf("SslInit Bind Error\n");
            return -1;
        }
        if (ssl_rpc_client.serve != 0) break;
        cnt = 0x10000;
        while (--cnt != -1);
    }
    ssl_rpc_buf.a = a0;
    ssl_rpc_buf.b = D_01e2a080;
    ssl_rpc_buf.c = ssl_cmd_slots;
    ssl_rpc_buf.d = D_01e2a3c0;
    do {
        r = sceSifCallRpc(&ssl_rpc_client, 0, 0, &ssl_rpc_buf, 256, &ssl_rpc_buf, 256, 0, 0);
    } while (r != 0);
    ssl_iop_cmd_buf = ssl_rpc_buf.a;
    ssl_iop_buffer = (s32)ssl_rpc_buf.b;
    return 0;
}
}  // namespace n002b6708

// 002b6ab8 (was src/anon/batch_w200_O0.cpp)
namespace n002b6ab8 {
/*TARGET 002b6ab8*/
u32 func_002b6ab8() asm("func_002b6ab8");
u32 func_002b6ab8() { return 0; }
}  // namespace n002b6ab8

// 002b6adc (was src/anon/batch_w210_O0.cpp)
namespace n002b6adc {
u32 ssl_send_command(u32, u32, u32, u32) asm("ssl_send_command");
/*TARGET 002b6adc*/
u32 ssl_clear_bank(u32 a, u32 b) asm("ssl_clear_bank");
u32 ssl_clear_bank(u32 a, u32 b) { return ssl_send_command(3, 6, b, a); }
}  // namespace n002b6adc

// 002b6b24 (was src/anon/batch_w37_O0.cpp)
namespace n002b6b24 {
s32 ssl_send_command(s32, s32, u32, u32, u32, u32, u32) asm("ssl_send_command");
/*TARGET 002b6b24*/
s32 ssl_cmd7(u32 a, u32 b, u32 c, u32 d, u32 e) asm("ssl_cmd7");
s32 ssl_cmd7(u32 a, u32 b, u32 c, u32 d, u32 e) {
    return ssl_send_command(6, 7, a, b, c, d, e);
}
}  // namespace n002b6b24

// 002b6b84 (was src/anon/batch_w208_O0.cpp)
namespace n002b6b84 {
extern void* ssl_send_command(int, int, void*) asm("ssl_send_command");
void* ssl_set_reverb_depth(void*) asm("_Z20ssl_set_reverb_depthPv");
/*TARGET 002b6b84*/
void* ssl_set_reverb_depth(void* a) asm("_Z20ssl_set_reverb_depthPv");
void* ssl_set_reverb_depth(void* a) { return ssl_send_command(2, 8, a); }
}  // namespace n002b6b84

// 002b6bc4 (was src/anon/batch_w206_O0.cpp)
namespace n002b6bc4 {
s32 ssl_send_command(s32, s32, s32) asm("ssl_send_command");
/*TARGET 002b6bc4*/
s32 ssl_set_output_mode(s32 a) asm("ssl_set_output_mode");
s32 ssl_set_output_mode(s32 a) { return ssl_send_command(2, 9, a); }
}  // namespace n002b6bc4

// 002b6c04 (was src/anon/batch_w208_O0.cpp)
namespace n002b6c04 {
extern void* ssl_send_command(int, int, void*) asm("ssl_send_command");
/*TARGET 002b6c04*/
void* ssl_cmd10(void* a) asm("ssl_cmd10");
void* ssl_cmd10(void* a) { return ssl_send_command(2, 10, a); }
}  // namespace n002b6c04

// 002b6c44, 002b6d34, 002b6e24 (were whole asm: src/anon/asm_002b6c44.s, asm_002b6d34.s, asm_002b6e24.s)
// Wave/BGM/SE data loaders: check the 2-byte header, else print an error with a hex dump.
// The two short strings "\x1b[41m" (ssl_esc_red) and "\x1b[0m" (ssl_esc_reset) are small data, read from $gp.
namespace n002b6c44 {
extern "C" void printf(const char*, ...);
extern s32 main_frame_counter[] asm("main_frame_counter");  // unsized: stays lui-addressed under -G8
s32 ssl_send_command(s32, ...) asm("ssl_send_command");
void hex_dump(char*, s32) asm("hex_dump");
void ssl_clear_bank(s32, u32) asm("ssl_clear_bank");
void w_002b7078(u32) asm("_Z12ssl_bgm_stopjjjj");
void ssl_se_stop(u32, s32, s32) asm("ssl_se_stop");
extern char ssl_esc_red[6] asm("ssl_esc_red");
extern char ssl_esc_reset[5] asm("ssl_esc_reset");
__asm__(".extern ssl_esc_red, 6");
__asm__(".extern ssl_esc_reset, 5");
struct Hd { char a; char b; };

#define DATA_ERROR(msg, s) \
    { \
        printf("\x1b[44m%06d:\x1b[0m", main_frame_counter[0]); \
        printf(msg); \
        printf(ssl_esc_red); \
        hex_dump((char*)(s), 8); \
        printf(ssl_esc_reset); \
    }

// Sends wave data to the sound IOP after checking its "WD" header; returns 0 on bad
// data.
s32 ssl_wave_transfer(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z17ssl_wave_transferjjjj");
s32 ssl_wave_transfer(u32 a0, u32 a1, u32 a2, u32 a3) {
    char* s;
    s = (char*)a1;
    if (((Hd*)s)->a != 'W' || ((Hd*)s)->b != 'D') {
        DATA_ERROR("sound wave data error !!\n", a1)
        return 0;
    } else {
        ssl_clear_bank(0, a0);
        return ssl_send_command(5, 11, a0, a1, a2, a3);
    }
}

// Sends background music data to the sound IOP after checking its "BG" header; returns 0
// on bad data.
s32 ssl_bgm_transfer(u32 a0, u32 a1, u32 a2) asm("_Z16ssl_bgm_transferPv");
s32 ssl_bgm_transfer(u32 a0, u32 a1, u32 a2) {
    char* s;
    s = (char*)a1;
    if (((Hd*)s)->a != 'B' || ((Hd*)s)->b != 'G') {
        DATA_ERROR("sound bgm data error !!\n", a1)
        return 0;
    } else {
        w_002b7078(a0);
        ssl_clear_bank(1, a0);
        return ssl_send_command(4, 12, a0, a1, a2);
    }
}

// Sends sound effect bank data to the IOP after checking its "Se" header: stops and
// clears the bank first.
s32 ssl_se_transfer(s32 a0, u32 a1, u32 a2) asm("ssl_se_transfer");
s32 ssl_se_transfer(s32 a0, u32 a1, u32 a2) {
    char* s;
    s = (char*)a1;
    if (((Hd*)s)->a != 'S' || ((Hd*)s)->b != 'e') {
        DATA_ERROR("sound se data error !!\n", a1)
        return 0;
    } else {
        if (a0 >= 0) ssl_se_stop(a0, -1, -1);
        ssl_clear_bank(2, a0);
        return ssl_send_command(4, 13, a0, a1, a2);
    }
}
#undef DATA_ERROR
}  // namespace n002b6c44
