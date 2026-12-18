/*
 * System overview: the game font (YS::FONT).
 * What it does in the game: Init reads the font file and finds its texture and data entries in the
 *   archive; InitTexture loads the font texture file for the current language and uploads its three
 *   images to fixed spots in GS memory, then frees the load buffer; SetImage and get_width set the
 *   image and give character widths; gs_load_image_sync uploads an image and waits.
 * Globals: the font work at D_01c6cc60 / D_01c6cd20 and the file name strings near 0x36d740.
 * Connections: YS::MESSAGE text drawing uses this font.
 */
// Linked unit 0x1aaa08-0x1aaea8 (YS file 0x1a8618-0x1abad8, part).
#include "../common/types.h"
#include "../yasui/libys/areadata.h"  // BarEntry
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "tiny_auto80_solver_structs.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>
#include "../tozawa/menu_sound.hpp"

#ifndef QCOPY
#define QCOPY(d, s) asm volatile("lq $8, 0(%1)\n\tsq $8, 0(%0)" : : "r"(d), "r"(s) : "$8", "memory")
#endif

// 001aaa08 (from src/anon/batch_w1963.cpp)
namespace n001aaa08 {
struct W1963Res { u32 f0; u32 f4; u32 data; };
struct W1963Ent { u8 pad[0x13]; u8 b13; u8 pad2[8]; u32 d1c; };
extern W1963Ent D_01c6cc60[6] asm("D_01c6cc60");
extern u32 ys_font_sequence asm("ys_font_sequence");
extern u32 D_01c6cec4 asm("D_01c6cec4");
extern s32 D_00350a30 asm("D_00350a30");
extern char* msg_fontinfo_path_fmt asm("msg_fontinfo_path_fmt");
extern s32 region_data_language asm("region_data_language");
extern s8 str_tag_sys[8] asm("str_tag_sys");
extern s8 str_tag_evt[8] asm("str_tag_evt");
extern s8 str_tag_icon[8] asm("str_tag_icon");
void YS__FONT__InitTexture(void) asm("YS__FONT__InitTexture");
void sprintf(char*, const char*, ...) asm("sprintf");
void* YS__DATABUFF__ReadBar(void*) asm("YS__DATABUFF__ReadBar");
W1963Res* bar_find_nth(void*, s32, s32) asm("bar_find_nth");
W1963Res* bar_find_named(void*, s32, s32, s32) asm("bar_find_named");
s32 func_00105c30(void) asm("func_00105c30");
static inline u32 TAG(const s8* s) { return s[0] | (s[1] << 8) | (s[2] << 16) | (s[3] << 24); }
// Loads the game font: reads the font file, finds its texture and data entries in the
// bar and sets up the textures.
void YS__FONT__Init(void) asm("YS__FONT__Init");
void YS__FONT__Init(void)
{
    char buf[48];
    W1963Ent* e = D_01c6cc60;
    YS__FONT__InitTexture();
    s32 f = 0;
    sprintf(buf, msg_fontinfo_path_fmt, region_data_language);
    void* h = YS__DATABUFF__ReadBar(buf);
    u32 v = bar_find_named(h, 2, TAG(str_tag_sys), 0)->data;
    e[5].d1c = v;
    e[2].d1c = v;
    e[1].d1c = v;
    e[0].d1c = v;
    v = bar_find_named(h, 2, TAG(str_tag_evt), 0)->data;
    e[4].d1c = v;
    e[3].d1c = v;
    D_01c6cec4 = bar_find_named(h, 2, TAG(str_tag_icon), 0)->data;
    ys_font_sequence = bar_find_nth(h, 25, 0)->data;
    if (func_00105c30() == 1 || func_00105c30() == 8) f = 1;
    if ((u8)f == 0) {
        D_01c6cc60[5].b13 = 24;
        D_01c6cc60[2].b13 = 24;
        D_01c6cc60[1].b13 = 24;
        D_01c6cc60[0].b13 = 24;
        D_01c6cc60[4].b13 = 32;
        D_01c6cc60[3].b13 = 32;
        D_00350a30 = 32;
    }
}
} // n001aaa08

// 001aabd8 (from src/anon/batch_w96.cpp)
namespace n001aabd8 {
void sprintf(char*, const char*, ...) asm("sprintf");
u32 YS__CACHE_BUFF__FixAlloc(u32) asm("YS__CACHE_BUFF__FixAlloc");
void func_00168328(char*, u32) asm("func_00168328");
u8* bar_find_nth(u32, u32, u32) asm("bar_find_nth");
void gs_load_image_sync(u32, u32, u32, u32, u32, u32) asm("gs_load_image_sync");
void func_00170c00(u32) asm("func_00170c00");
extern const char* ys_font_texture_path_fmt asm("ys_font_texture_path_fmt");
extern u32 region_data_language asm("region_data_language");
// Loads the font texture file for the current language and uploads its three images to
// fixed spots in GS memory, then frees the load buffer.
void YS__FONT__InitTexture(void) asm("YS__FONT__InitTexture");
void YS__FONT__InitTexture(void) {
    char path[48];
    u32 h;
    u32 p;
    sprintf(path, ys_font_texture_path_fmt, region_data_language);
    h = YS__CACHE_BUFF__FixAlloc(0x80000);                   
    func_00168328(path, h);
    p = ((BarEntry*)bar_find_nth(h, 36, 0))->data;                         
    gs_load_image_sync(0, 8, 36, 512, 256, p);
    gs_load_image_sync(0, 8, 44, 512, 256, p + 0x10000);
    p = ((BarEntry*)bar_find_nth(h, 36, 1))->data;                         
    gs_load_image_sync(2048, 8, 36, 512, 512, p);
    gs_load_image_sync(2048, 8, 44, 512, 512, p + 0x20000);
    p = ((BarEntry*)bar_find_nth(h, 36, 2))->data;                         
    gs_load_image_sync(6144, 4, 27, 256, 160, p);
    gs_load_image_sync(16380, 1, 0, 16, 16, p + 0xa000);
    func_00170c00(h);
}
} // n001aabd8

// 001aad28 (from src/anon/auto80_199_queue.cpp)
namespace n001aad28 {
// Uploads an image to GS video memory and waits until the transfer is done.
void gs_load_image_sync(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, u32 a5) asm("gs_load_image_sync");
void gs_load_image_sync(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, u32 a5) {
    u8 stack_70[96];
    sceGsSetDefLoadImage(stack_70, (u32)a0, (u32)a1, (u32)a2, 0, 0, (u32)a3, (u32)a4);
    func_003058a0(0);
    sceGsExecLoadImage(stack_70, a5);
    sceGsSyncPath(0, 0);
}
} // n001aad28

// 001aadb0 (from src/anon/batch_w18.cpp)
namespace n001aadb0 {
extern u8 D_01c6cd20[] asm("D_01c6cd20");
void YI__IMAGE__Init(void*, u32) asm("YI__IMAGE__Init");
void YI__IMAGE__InitLoadImage(void*) asm("YI__IMAGE__InitLoadImage");
void YS__FONT__SetImage(u32 a) asm("YS__FONT__SetImage");
void YS__FONT__SetImage(u32 a) {
    YI__IMAGE__Init(D_01c6cd20, a);
    YI__IMAGE__InitLoadImage(D_01c6cd20);                            
}
} // n001aadb0

// 001aade8 (gap: twin of 0x001aae28)
// shared by the functions below (was copied into each namespace)
struct S1aae28;
struct S1aae28 { u32 a, b, c, d; u8 e, f, g, h; u32 j; u32 i; };

namespace n001aade8 {
void func_001aade8(S1aae28* s, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 j, u32 i) asm("func_001aade8");
void func_001aade8(S1aae28* s, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 j, u32 i) {                        
    s->a = a;
    s->b = b;
    s->c = c;
    s->d = d;
    s->e = e;
    s->f = f;
    s->g = g;
    s->h = h;
    s->j = j;
    s->i = i;
}
} // n001aade8

// 001aae28 (from src/anon/batch_w22.cpp)
namespace n001aae28 {
void _ZN2YS4FONTC1Ejjjjjjjjjj(S1aae28* s, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 j, u32 i) asm("_ZN2YS4FONTC1Ejjjjjjjjjj");
void _ZN2YS4FONTC1Ejjjjjjjjjj(S1aae28* s, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 j, u32 i) {                        
    s->a = a;
    s->b = b;
    s->c = c;
    s->d = d;
    s->e = e;
    s->f = f;
    s->g = g;
    s->h = h;
    s->j = j;
    s->i = i;
}
} // n001aae28

// 001aae68 (from src/anon/tiny.cpp)
namespace n001aae68 {
extern u32 D_01c6cc60 asm("D_01c6cc60");
u32 func_001aae68(u32 a0, u32 a1, u32 a2, u32 a3) asm("func_001aae68");
u32 func_001aae68(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a1;
    (void)a2;
    (void)a3;
    return (u32)&D_01c6cc60 + ((u32)a0 << 5);
}
} // n001aae68

// 001aae80 (from src/anon/tiny_leaf.cpp)
namespace n001aae80 {
u32 YS__FONT__get_width(u32 a0, u32 a1, u32 a2, u32 a3) asm("YS__FONT__get_width");
u32 YS__FONT__get_width(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r15 = 0u;
    r15 = *(u32*)((u32)r4 + (s32)(28));
    r15 = (u32)(r15 + r5);
    r2 = (u32)(*(u8*)((u32)r15 + (s32)(0)));
    return r2;
}
} // n001aae80

// 001aae90 (from src/anon/tiny_leaf.cpp)
namespace n001aae90 {
extern u32 D_01c6cec4 asm("D_01c6cec4");
u32 get_byte_from_global(u32 a0, u32 a1, u32 a2, u32 a3) asm("get_byte_from_global");
u32 get_byte_from_global(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r4 = a0, r5 = a1, r6 = a2, r7 = a3, r2 = 0u, r14 = 0u, r15 = 0u;
    r15 = D_01c6cec4;
    r15 = (u32)(r15 + r4);
    r2 = (u32)(*(u8*)((u32)r15 + (s32)(0)));
    return r2;
}
} // n001aae90

