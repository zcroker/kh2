#include "../common/types.h"
extern "C" {
struct Area {
    u8 world;
    u8 area;
    u8 entrance;
    u8 pad3;
    u16 layout;
    u16 event;
    u16 btl;
};
struct Jumper {
    u32 f0;
    Area dest;
    u8 pad14[18];
    u32 f32;
    u8 pad36[12];
};
extern Area D_0032bae0;
extern Area D_003a7b08;
extern u8 D_003a7b00;
extern u32 D_0032bb1c;
extern u32 D_0032b968[];
extern s32 D_0034ecd0;
extern s32 D_0034ecd4;
void func_00104cc0(void);
void func_0019ef70(Jumper*);
static inline void Area_init(Area* a, u32 v)
{
    a->world = v;
    a->area = v;
    a->entrance = v;
    a->layout = v;
    a->event = v;
    a->btl = v;
}
void YS__JUMPER__exec(Jumper*, s32);
void dk__Vsync__initGameSpeed(void);
void func_00109140(void);
void YS__AreaInit(void*);
s32 func_00105310(Area*, Jumper*);
void set_table_word(s32, u32);
void AREA__CreateAllocator(s32, s32);
void ryj__PAX__Init(u32, u32, u32);
s32 YS__TREASURE__IsInfoEmpty(void);
s32 YS__TREASURE__GetInfoNum(Jumper*);
void func_001382b8(s32);
void func_00102448(void*, s32);
void TASK_MANAGER__killTasks(u32, s32, s32);
void ryj__PAX__Ensure(void);
void func_001053c0(void);
void func_00182d80(void);
void AREA__setCurrent(Area*);
s32 func_002283b0(void);
void SOUND__areaInit(s32);
void func_00149ca0(void);
void dk__BGSE__areaRead(void*);
void dk__BGM__areaInit(void);
void func_00169148(void*);
void dk__Monochrome__init(void);
void func_00149c08(void);
s32 func_0013a9f8(void);
void ryj__PAX__ReadRequest(s32);
void YS__AreaReadRequest(void);
void func_00170888(void*);
void dk__BGSE__playBackGroundSe(void);
void dk__BGM__areaRead(void*);
s32 dk__JumpEffect__outIsExist(void);
void func_00102c18(s32, s32, void (*)(void));

// 00104a48: moved to src/common/area.cpp
}
