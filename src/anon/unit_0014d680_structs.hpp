/*
 * The draw buffer object used at boot to set up the GS draw environment and frame buffers (480
 * bytes): frame buffer base, width, height, pixel format and the draw environment packet sent to
 * the GS. Used by unit_0014d680.cpp.
 */
// Draw buffer object used by the drawbuf_* functions in unit_0014d680.cpp (480 bytes).
// Names are by use where clear, otherwise by offset.
#ifndef UNIT_0014D680_STRUCTS_HPP
#define UNIT_0014D680_STRUCTS_HPP
#include "../common/types.h"
#include <stddef.h>

#define U14D680_CHECK(T, f, off) typedef char check_##T##_##f[(offsetof(T, f) == (off)) ? 1 : -1]
#define U14D680_SIZE(T, n) typedef char check_size_##T[(sizeof(T) == (n)) ? 1 : -1]

struct DrawBuf {
    u32 fbp;            // 0x00 frame buffer base pointer (GS)
    u16 w;              // 0x04 width in pixels
    u16 h;              // 0x06 height in pixels
    u16 psm;            // 0x08 GS pixel storage mode
    u8 pad_a[6];
    u8 env_pk[0x80];    // 0x10, draw-environment packet (sent by drawbuf_send)
    u8 clear_pk[0x28];  // 0x90, clear packet (sent when clear_on == 1)
    u64 clear_color;       // 0xb8, built from clear_r/g/b by drawbuf_send
    u8 pad_c0[0x110];
    u32 zbp;            // 0x1d0 Z buffer base pointer (GS)
    u16 zpsm;           // 0x1d4 Z buffer pixel storage mode
    u8 clear_r;         // 0x1d6 clear colour red (0..255)
    u8 clear_g;         // 0x1d7 clear colour green (0..255)
    u8 clear_b;         // 0x1d8 clear colour blue (0..255)
    u8 clear_on;        // 0x1d9, 1 = build and send the clear packet
    u8 pad_1da[6];
};
U14D680_CHECK(DrawBuf, env_pk, 0x10);
U14D680_CHECK(DrawBuf, clear_pk, 0x90);
U14D680_CHECK(DrawBuf, clear_color, 0xb8);
U14D680_CHECK(DrawBuf, zbp, 0x1d0);
U14D680_CHECK(DrawBuf, zpsm, 0x1d4);
U14D680_CHECK(DrawBuf, clear_r, 0x1d6);
U14D680_CHECK(DrawBuf, clear_on, 0x1d9);
U14D680_SIZE(DrawBuf, 480);

#endif
