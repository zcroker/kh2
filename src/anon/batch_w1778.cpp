#include "../common/types.h"

struct W1778Obj;
struct W1778ObjVt { void* f[16]; s32 (*isOk)(W1778Obj*); };
struct W1778Obj { W1778ObjVt* vt; };

extern "C" {
extern W1778Obj* D_0034e948;
extern s32 D_01d48cb0;
extern u8 D_00351eb8[];
s32 YS__OBJ__is_exist(W1778Obj*);
void YS__LIMIT__exec(s32, s32);
bool YS__MUTEX__is_lock(void*, s32);
void YS__LIMIT_TABLE__CheckRead(void);

void YS__LIMIT__ExecTask(void);  // 0x001b4340: definition moved into src/anon/unit_001b2780.cpp
}
