#include "../common/types.h"
void func_00226030(void*);
extern "C" {
void func_00102448(void*, s32);
void YS__FILE__ReadBack(char*, s32, void (*)(void*), void*);
s32 func_001688b8(void);
s32 func_001688c8(char*);
s32 func_00227870(char*, void*, s32);
void func_002278e0(void*);
void* sa__EVENT__get_free_read_wk(void);
void SOUND__setSeEventBank(s32, s32, s32, s32);
void sound_wait_transfer(void*);
s32 func_002fee78(char*, const char*, ...);
void strlen(char*);
extern s32 D_0035e35c;
extern char D_00371340[];
extern char D_00371350[];
extern char D_00371358[];
}
struct W2045_Ent { s32 type; u8 pad[16]; s32 h; u8 pad2[24]; char name[32]; };
struct W2045_Arg { u8 pad[6]; s16 a; s16 b; };
extern "C" {
// ---- 0x232a48 ----
void sa__EVENT__read_se_data(W2045_Arg* p, void* q);  // 0x00232a48: definition moved into src/anon/unit_00231500.cpp
}
