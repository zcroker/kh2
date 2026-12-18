/*
 * System overview: one helper of the sound library (ssl).
 * What it does in the game: ssl_get_iop_buffer returns the sound driver word set up earlier (after
 *   driver command 33), probably the address of the sound buffer in IOP memory.
 * Connections: the sound driver start-up code at 0x2b691c.
 */
// Linked unit (see linked_units.tsv); built with -G8 so the driver word is gp-relative.
#include "../common/types.h"

// 002b823c (was whole asm: src/anon/asm_002b823c.s)
// Returns the sound driver word kept at gp-7460 (set by 0x2b691c) after command 33.
extern s32 ssl_send_command(s32, ...);
extern s32 ssl_iop_buffer;
/* size note for the assembler: lets -G8 make the access gp-relative */
__asm__(".extern ssl_iop_buffer, 4");
s32 ssl_get_iop_buffer(void) asm("ssl_get_iop_buffer");
s32 ssl_get_iop_buffer(void) {
    ssl_send_command(1, 33);
    return ssl_iop_buffer;
}
