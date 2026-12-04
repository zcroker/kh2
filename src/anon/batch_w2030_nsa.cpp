#include "../common/types.h"
// Built with -fno-strict-aliasing (_nsa).

struct W2030Pair { s32 a; s32 b; inline void Clear() { b = 0; a = 0; } };
struct W2030Q { s32 v; };
struct W2030P {
    u8 pad0[0x64];
    s32* r;            // 0x64
    W2030Q q;          // 0x68
    u8 pad6c[0x74 - 0x6c];
    s32 a;             // 0x74
    f32 f;             // 0x78
    u8 pad7c[0x85 - 0x7c];
    u8 b;              // 0x85
};

extern "C" {

extern W2030Pair D_01e2a5e8;
extern W2030Pair D_01e2a5f0;
extern s32 D_0032b91c;
void TRANSFER__sendTask(void);
void TASK_MANAGER__create_thread(s32, s32, s32, void (*)(void), s32);
s32* Ti__MapPathOpt__get_course_info(W2030Q*, s32);

// 002bacc0: moved to src/anon/unit_002bac78.cpp

void Ti__MG_ALEscape__player_control_ok(W2030P* p, s32 a);  // 0x002e0fa0: definition moved into src/anon/unit_002de3c8.cpp

}
