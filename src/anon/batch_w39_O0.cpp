#include "../common/types.h"

extern "C" {

// --- 002b788c (built without optimisation)
int ssl_send_command(int, int, int, int, int, int, int, int);
int ssl_voice_play(int a, int b, int c, int d) asm("_Z14ssl_voice_playPv");
int ssl_voice_play(int a, int b, int c, int d);  // 0x002b788c: definition moved into src/anon/unit_002b6f28.cpp

}  // extern "C"
