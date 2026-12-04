#include "../common/types.h"

typedef s64 (*Func4)(s64, s64, s64, s64);

s64 glue_close(s64 param0, s64 param1, s64 param2, s64 param3);  // 0x00305d08: definition moved into src/sdk/glue.c

s64 glue_lseek(s64 param0, s64 param1, s64 param2, s64 param3);  // 0x00305d18: definition moved into src/sdk/glue.c

typedef s64 (*Func4)(s64, s64, s64, s64);

s64 glue_isatty(s64 param0, s64 param1, s64 param2, s64 param3);  // 0x00305dd0: definition moved into src/sdk/glue.c

s32 _Unwind_GetLanguageSpecificData(void* self);  // 0x00317120: definition moved into src/libgcc/unwind-dw2.c

s32 _Unwind_GetIP(void* self);  // 0x003191e8: definition moved into src/libgcc/unwind-dw2.c

void func_0031a060(void* self);  // 0x0031a060: definition moved into src/anon/unit_003197d0.cpp

void func_0031a830(void* self);  // 0x0031a830: definition moved into src/anon/unit_003197d0.cpp

void func_0031cc28(void* self);  // 0x0031cc28: definition moved into src/anon/unit_0031b9e0.cpp

void func_0031e2b8(void* self);  // 0x0031e2b8: definition moved into src/anon/unit_0031e268.cpp

void func_0031e2c0(void* self);  // 0x0031e2c0: definition moved into src/anon/unit_0031e268.cpp

void func_00324710(void* self);  // 0x00324710: definition moved into src/anon/unit_00324380.cpp
