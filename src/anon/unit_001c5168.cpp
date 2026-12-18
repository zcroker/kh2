/*
 * System overview: the start of the crowd spawner file.
 * What it does in the game: the two constructor copies of the EX760 crowd spawner run the base
 *   constructor and set the vtable; the spawner probably creates groups of crowd enemies or extras.
 * Main functions: func_001c5168 (C2 copy), YS__CROWD_M_EX760__CROWD_M_EX760 (C1).
 * Connections: the rest of the file is unit_001c5b90.cpp and unit_001c6c60.cpp.
 */
// 0x1c5168-0x1c51d8: C2 (gap, 0x1c5168) and C1 (0x1c51a0) constructors of the spawner group
// (base ctor 0x1db8f8, vtable 0x351cd8). The file starts here, after the previous file's
// _GLOBAL__D_ stub at 0x1c5148. The whole-asm spawner 0x1c51d8 (src/anon/batch_w3933.s) follows; the rest of the
// file is src/anon/unit_001c5b90.cpp and src/anon/unit_001c6c60.cpp.
#include "../common/types.h"

// ---- 001c5168 gap: C2 copy of the ctor 0x1c51a0 (same body)
namespace n001c5168 {
u32 YS__CROWDOBJ__CROWDOBJ_base(u32, u32, u32, u32) asm("_Z27YS__CROWDOBJ__CROWDOBJ_basejjjj");
extern u8 ys_crowd_m_ex760_vtable asm("ys_crowd_m_ex760_vtable");
// Crowd spawner constructor copy (EX760 kind): runs the base constructor and sets the
// vtable.
u32 func_001c5168(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001c5168");
u32 func_001c5168(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r15 = 0u, r16 = 0u;
    r6 = 0u;
    r7 = (u32)((s32)0u + (2000));
    r16 = r4;
    result = YS__CROWDOBJ__CROWDOBJ_base(r4, r5, r6, r7);
    r15 = (u32)&ys_crowd_m_ex760_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return result;
}
}  // namespace n001c5168

// ---- 001c51a0 from src/anon/tiny_jal_wrappers_reloc.cpp
namespace n001c51a0 {
u32 YS__CROWDOBJ__CROWDOBJ_base(u32, u32, u32, u32) asm("_Z27YS__CROWDOBJ__CROWDOBJ_basejjjj");
extern u8 ys_crowd_m_ex760_vtable asm("ys_crowd_m_ex760_vtable");
// Crowd spawner constructor (EX760 kind): runs the base constructor and sets the vtable.
u32 YS__CROWD_M_EX760__CROWD_M_EX760(u32 a0, u32 a1, u32 a2, u32 a3) asm("_Z32YS__CROWD_M_EX760__CROWD_M_EX760jjjj");
u32 YS__CROWD_M_EX760__CROWD_M_EX760(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, result = 0u, r15 = 0u, r16 = 0u;
    r6 = 0u;
    r7 = (u32)((s32)0u + (2000));
    r16 = r4;
    result = YS__CROWDOBJ__CROWDOBJ_base(r4, r5, r6, r7);
    r15 = (u32)&ys_crowd_m_ex760_vtable;
    *(u32*)((u32)r16 + (s32)(0)) = r15;
    return result;
}
}  // namespace n001c51a0

