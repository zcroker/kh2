/*
 * The pppDrawMdlLoopZ particle program (an oscillator for model effects): its work area and its
 * parameter record with the two start positions and the values added to speed and acceleration.
 * Used by unit_001f0868.cpp.
 */
#pragma once
#include "../common/types.h"
#include <stddef.h>

// pppDrawMdlLoopZ: work area (at the particle object's work + offs[2]) and its parameter record.
struct PppLoopZWork {
    u32 on;        // 0x00 parameter record pointer once initialised (0 = not yet)
    f32 pos;       // 0x04
    f32 vel;       // 0x08
    f32 acc;       // 0x0c
    f32 pos2;      // 0x10
    f32 vel2;      // 0x14
    f32 acc2;      // 0x18
};
struct PppLoopZParam {
    u32 id;        // 0x00 compared with the particle object's id
    u32 field_4;   // 0x04
    f32 pos;       // 0x08 start value of PppLoopZWork::pos
    f32 a;         // 0x0c added to vel
    f32 b;         // 0x10 added to acc
    f32 pos2;      // 0x14 start value of PppLoopZWork::pos2
    f32 c;         // 0x18 added to vel2
    f32 d;         // 0x1c added to acc2
};
typedef char check_PppLoopZWork_acc2[(offsetof(PppLoopZWork, acc2) == 0x18) ? 1 : -1];
typedef char check_PppLoopZParam_pos[(offsetof(PppLoopZParam, pos) == 0x8) ? 1 : -1];
typedef char check_PppLoopZParam_pos2[(offsetof(PppLoopZParam, pos2) == 0x14) ? 1 : -1];
typedef char check_PppLoopZParam_d[(offsetof(PppLoopZParam, d) == 0x1c) ? 1 : -1];
