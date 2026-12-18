/*
 * System overview: voice control commands of the sound driver ("ssl"), EE side.
 * What it does in the game: stops all voices or one sound bank voice, sets the volume of a playing
 *   voice (returns -1 if not found), fades a VSB voice, and sends lookup-based commands
 *   (ssl_cmd41/42/53/54) through ssl_send_command; small helpers count matching entries.
 * Globals: ssl_cmd_slots. Connections: the driver core in unit_002b6678.cpp.
 */
// Linked unit (see linked_units.tsv); one namespace per old matched source.
#include "../common/types.h"
#include "../tozawa/cmenu_top.hpp"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 002b95e8 (was src/anon/batch_w88_O0.cpp)
namespace n002b95e8 {
s32 vsb_find_voice(u32, u32, u32*, u16*) asm("vsb_find_voice");
s32 ssl_send_command(u32, u32, s32, u32, u32, u32, u32, u32) asm("ssl_send_command");
/*TARGET 002b95e8*/
// Look up an entry; on success forward it to ssl_send_command (flag bit 0 forces 16383).
s32 vsb_voice_play(u32 a, u32 b, u32 c, u32 d) asm("vsb_voice_play");
// Look up an entry; on success forward it to ssl_send_command (flag bit 0 forces 16383).
s32 vsb_voice_play(u32 a, u32 b, u32 c, u32 d) {
    s32 r;
    u32 x;
    u16 fl;
    r = vsb_find_voice(a, b, &x, &fl);
    if (r < 0) return -1;
    if (fl & 1) c = 16383;
    return ssl_send_command(7, 25, r, x, c, d, 1, 1);
}
}  // namespace n002b95e8

// 002b96a4 (was src/anon/batch_w64_O0.cpp)
namespace n002b96a4 {
s32 vsb_find_voice(u32, u32, u32*, u32*) asm("vsb_find_voice");
s32 ssl_send_command(s32, s32, s32) asm("ssl_send_command");
// Stops a sound bank voice.
/*TARGET 002b96a4*/
s32 vsb_voice_stop(u32 a, u32 b) asm("vsb_voice_stop");
s32 vsb_voice_stop(u32 a, u32 b) {
    s32 r;
    u32 x;
    u32 y;
    r = vsb_find_voice(a, b, &x, &y);
    if (r < 0) return -1;
    return ssl_send_command(2, 26, r);
}
}  // namespace n002b96a4

// 002b9728 (was src/anon/batch_wcx_O0.cpp)
namespace n002b9728 {
s32 vsb_find_voice(u32, u32, u32*, u16*) asm("vsb_find_voice");
s32 ssl_send_command(s32, s32, s32, s32, u32) asm("ssl_send_command");
// Sets the volume of a playing voice (full when it is flagged); returns -1 if the voice
// is not found.
/*TARGET 002b9728*/
s32 vsb_voice_set_volume(u32 a, u32 b, s32 c, u32 d) asm("vsb_voice_set_volume");
s32 vsb_voice_set_volume(u32 a, u32 b, s32 c, u32 d)
{
    s32 r;
    u32 x;
    u16 f;
    r = vsb_find_voice(a, b, &x, &f);
    if (r < 0) return -1;
    if (f & 1) c = 16383;
    return ssl_send_command(4, 27, r, c, d);
}
}  // namespace n002b9728

// 002b97d8 (was src/anon/batch_w50_O0.cpp)
namespace n002b97d8 {
s32 vsb_find_voice(s32, s32, s32*, s32*) asm("vsb_find_voice");
s32 ssl_send_command(s32, s32, s32, s32, s32) asm("ssl_send_command");
// Fades a VSB voice: finds it and sends the fade command to the sound driver; -1 when not found.
/*TARGET 002b97d8*/
s32 vsb_voice_fade(s32 a, s32 b, s32 c, s32 d) asm("vsb_voice_fade");
s32 vsb_voice_fade(s32 a, s32 b, s32 c, s32 d) {
    s32 r;
    s32 x, y;
    r = vsb_find_voice(a, b, &x, &y);
    if (r < 0) return -1;
    return ssl_send_command(4, 28, r, c, d);
}
}  // namespace n002b97d8

// 002b986c (was src/anon/batch_w83_O0.cpp)
namespace n002b986c {
struct Ent64 { s32 hdr[2]; u8 pad[56]; };
extern Ent64 ssl_cmd_slots[512] asm("ssl_cmd_slots");
s32 vsb_find_voice(s32, s32, s32*, s32*) asm("vsb_find_voice");
void func_003058a0(s32) asm("func_003058a0");
/*TARGET 002b986c*/
// Count type-25 entries whose id matches the looked-up handle.
s32 vsb_voice_pending_count(s32 a, s32 b) asm("vsb_voice_pending_count");
// Count type-25 entries whose id matches the looked-up handle.
s32 vsb_voice_pending_count(s32 a, s32 b) {
    s32 i;
    s32 cnt = 0;
    s32 r;
    s32 x;
    s32 y;
    r = vsb_find_voice(a, b, &x, &y);
    if (r < 0) return 0;
    func_003058a0(0);
    for (i = 0; i < 512; i++) {
        if (ssl_cmd_slots[i].hdr[0] == 25 && ssl_cmd_slots[i].hdr[1] == r) cnt++;
    }
    return cnt;
}
}  // namespace n002b986c

// 002b9968 (was src/anon/batch_w205_O0.cpp)
namespace n002b9968 {
void* ssl_send_command(s32, s32) asm("ssl_send_command");
/*TARGET 002b9968*/
void* ssl_all_voice_stop() asm("ssl_all_voice_stop");
void* ssl_all_voice_stop() { return ssl_send_command(1, 24); }
}  // namespace n002b9968

// 002b99a0 (was src/anon/batch_w200_O0.cpp)
namespace n002b99a0 {
extern u32 D_01e2a3c0 asm("D_01e2a3c0");
u32 ssl_get_1e2a3c0() asm("_Z15ssl_get_1e2a3c0jjjj");
/*TARGET 002b99a0*/
u32 ssl_get_1e2a3c0() asm("_Z15ssl_get_1e2a3c0jjjj");
u32 ssl_get_1e2a3c0() { return D_01e2a3c0; }
}  // namespace n002b99a0

// 002b99c8 (was src/anon/batch_w205_O0.cpp)
namespace n002b99c8 {
void* ssl_send_command(s32, s32) asm("ssl_send_command");
/*TARGET 002b99c8*/
void* ssl_cmd41() asm("ssl_cmd41");
void* ssl_cmd41() { return ssl_send_command(1, 41); }
}  // namespace n002b99c8

// 002b9a00 (was src/anon/batch_w205_O0.cpp)
namespace n002b9a00 {
void* ssl_send_command(s32, s32) asm("ssl_send_command");
/*TARGET 002b9a00*/
void* ssl_cmd42() asm("ssl_cmd42");
void* ssl_cmd42() { return ssl_send_command(1, 42); }
}  // namespace n002b9a00

// 002b9a38 (was src/anon/batch_w207_O0.cpp)
namespace n002b9a38 {
u32 ssl_send_command(u32, u32, u32) asm("ssl_send_command");
/*TARGET 002b9a38*/
u32 ssl_cmd53(u32 a) asm("ssl_cmd53");
u32 ssl_cmd53(u32 a) { return ssl_send_command(2, 53, a); }
}  // namespace n002b9a38

// 002b9a78 (was src/anon/batch_w207_O0.cpp)
namespace n002b9a78 {
u32 ssl_send_command(u32, u32, u32) asm("ssl_send_command");
/*TARGET 002b9a78*/
u32 ssl_cmd54(u32 a) asm("ssl_cmd54");
u32 ssl_cmd54(u32 a) { return ssl_send_command(2, 54, a); }
}  // namespace n002b9a78

