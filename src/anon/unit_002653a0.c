/*
 * System overview: part of the camp menu "Status" page (Tz::CmStat).
 * What it does in the game: Tz::CmStat::CreateTopList builds the page's top list: it gets the list
 *   buffer, creates the fade and the cursor, and places one entry per line from the layout
 *   parameters.
 * Connections: the other camp menu (Tz) pages and the 2D sprite and layout code.
 */
#include "../common/types.h"
u8* w1967_GetListBuffer(void) asm("_ZN2Tz5CmTop13GetListBufferEv");
s32 w1967_call4(void*) asm("_Z22dk_obj2d_is_registeredjjjj");
void w1967_CreateFade(void*, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz5Pause16CreateFadeObjectEz");
void w1967_CurCreate(void*, s32, s32, s32, s32, s32, s32, s32, s32) asm("_ZN2Tz10MenuCursor6CreateEz");
s32 w1967_GetParamEx(void*) asm("_ZN2YI8SEQUENCE10GetParamExEv");
s32 w1967_GetParamCr(void*) asm("_ZN2YI8SEQUENCE10GetParamCrEv");
s32 w1967_GetParamX(void*) asm("_ZN2YI8SEQUENCE9GetParamXEv");
s32 w1967_GetParamY(void*) asm("_ZN2YI8SEQUENCE9GetParamYEv");
void w1967_setNum(void*, s32) asm("_ZN2dk6Sprite6setNumEi");
void w1967_Attach(void*, void*) asm("_ZN2Tz10MenuCursor12AttachSpriteEz");
void w1967_getParentSeqAlpha(void*) asm("_ZN2dk5Obj2D21getParentSeqAlphaOnlyEv");
void w1967_getSeqXYOff(void*) asm("_ZN2dk5Obj2D17getSeqPraramXYOffEv");
void w1967_resetSeqAlpha(void*) asm("_ZN2dk5Obj2D17resetSeqAlphaOnlyEv");
s32 w1967_GetFontColor(s32) asm("_ZN2Tz5CmTop18GetFontColorSeqNumEi");
void w1967_setOffsetPos(void*, s32, s32) asm("_ZN2dk6Sprite12setOffsetPosEii");
extern s32 camp_menu_lay_unit_seq;
extern s32 camp_menu_lay_unit_image;
extern s32 D_0035ef6c;
extern s32 camp_menu_lay;
extern s32 cm_stat_work;
extern s16 D_00373500;

typedef struct CampStatEntV { u8 p0[24712]; s32 f_6088; u8 p608c[20]; s32 f_60a0; } CampStatEntV;
// Builds the top list of the camp menu Status page: gets the list buffer, creates the
// fade and the cursor, and places one entry per line from the layout parameters.
void Tz__CmStat__CreateTopList(void) {
    u8* base = w1967_GetListBuffer();
    s32 i;
    s16 c;
    u8* p;
    w1967_call4(base);
    w1967_CreateFade(base, 30013, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, 140, 141, 0);
    c = D_00373500;
    p = base;
    for (i = 0; i < 20; i++, p += 436) {
        s32 x, y;
        w1967_CurCreate(p + 13840, 30014, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, c, -1, -1, 0);
        w1967_GetParamEx(p + 13864);
        w1967_GetParamCr(p + 13864);
        x = w1967_GetParamX(p + 13864);
        y = w1967_GetParamY(p + 13864);
        w1967_setNum(p + 13840, D_0035ef6c);
        w1967_Attach(p + 13840, base);
        w1967_getParentSeqAlpha(p + 13840);
        w1967_getSeqXYOff(p + 13840);
        w1967_resetSeqAlpha(p + 13840);
        w1967_CurCreate(p + 24304, 30015, camp_menu_lay_unit_image, camp_menu_lay_unit_seq, camp_menu_lay, w1967_GetFontColor(2), -1, -1, 0);
        w1967_Attach(p + 24304, p + 13840);
        w1967_getSeqXYOff(p + 24304);
        w1967_resetSeqAlpha(p + 24304);
        ((CampStatEntV*)p)->f_60a0 = 1;
        w1967_setOffsetPos(p + 24304, x, y);
        ((CampStatEntV*)p)->f_6088 = cm_stat_work + i * 32 + 1316;
    }
}

