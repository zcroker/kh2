/*
 * System overview: Probably standalone helpers: ssl_get_iop_buffer.
 * Functions: ssl_get_iop_buffer.
 * Uses: ssl_send_command.
 */
// Linked unit (see linked_units.tsv); built with -G8 so the driver word is gp-relative.
#include "../common/types.h"

// 002b823c (was whole asm: src/anon/asm_002b823c.s)
// Returns the sound driver word kept at gp-7460 (set by 0x2b691c) after command 33.
extern s32 ssl_send_command(s32, ...);
extern s32 D_00378adc;
/* size note for the assembler: lets -G8 make the access gp-relative */
__asm__(".extern D_00378adc, 4");
s32 ssl_get_iop_buffer(void) asm("ssl_get_iop_buffer");
s32 ssl_get_iop_buffer(void) {
    ssl_send_command(1, 33);
    return D_00378adc;
}
