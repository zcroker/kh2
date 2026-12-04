#pragma once

#include "../common/types.h"

struct IntSlot {
    s32 value;
};

void TASK__kill(void* self) asm("TASK__kill");
void pppPartDrawEnd();
void ErrorRaise(void* self);
