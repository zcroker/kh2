/*
 * System overview: the minigame records list of Jiminy's Journal.
 * What it does in the game: Tz::JmMiniGame::UpdateList refreshes the list rows: world name,
 *   minigame name (or "???") and the best score or time, with the "new" marks.
 * Globals: jm_mini_game_grid (872-byte row layout), jiminy_list_sel, jiminy_scroll_bar and the two
 *   format strings in .rodata. Flags -G0 -g -fno-strict-aliasing.
 */
// Linked unit 0x002a8330-0x002a8748: list page setup (was whole asm in src/anon/batch_w3880.s).
// Flags: -G0 -g -fno-strict-aliasing. .rodata@00374c18: the two format strings.
// Notes: (1) the format pointer is a local set before the v[] reads, so the %hi of the string lives 6 insns and
// loop.c hoists it (rematerialised by reload in t6); (2) RowOff() does the same for %hi(jm_mini_game_grid) at the loop head;
// (3) w reused for the Tz__JmNewInfo__isMiniGameNew result at the tail (raises its global-alloc priority: o in s1, a in s2).
#include "../common/types.h"
extern "C" {
struct LEnt { s16 a; s16 b; };
struct LList { s32 n; LEnt e[1]; };
struct It { u16 h0; u16 name; u16 h4; u16 id; };
struct Dat { u8 kind; u8 pad[3]; u32 v; };
// One 872-byte row of the list layout at jm_mini_game_grid (set up by func_00138c10).
struct JmRow {
    u8 pad_0x0[0x198];
    s32 text;         // 0x198 message string of the row (DkSpriteMessage text)
    u8 pad_0x19c[0x368 - 0x19c];
};
typedef char check_JmRow_field_198[((u32)&((JmRow*)0)->text == 0x198) ? 1 : -1];
typedef char check_JmRow_size[(sizeof(JmRow) == 872) ? 1 : -1];
extern u32 jiminy_list_sel;
extern u32 jiminy_scroll_bar;
extern u8* jm_mini_game_grid;
extern LList* jm_mini_game_work;
extern const s32 jm_mini_game_mark_seq_new;
extern s32 jm_mini_game_mark_seq_hist;
u8* func_002766d0(void);
s32 func_0028b038(u32);
void Tz__ScrollBar__SetPos(u32, s32);
void memset(void*, s32, s32);
void func_00138c10(u8*, s32);
s32 Tz__JmWorldSel__GetId2WorldName(s32, s32);
s32 func_002954e0(s32);
s32 YS__MESSAGE__Get(s32);
s32 Tz__MenuUtil__MakeQuestionStr(s32, u8*, s32);
It* jmminigame_get_entry(s32);
Dat* func_001d56c8(u16);
s32 Tz__JmMiniGame__isPlay(u16);
void func_00192c90(s32, u8*);
s32 func_00192c40(s32, u8*);
void dk__Clock__vCountToHMSMS(u32, s32*, s32*, s32*, s32*);
s32 YS__MESSAGE__Sprintf(u8*, const void*, ...);
s32 func_00105c30(void);
s32 func_00192b30(s32);
s32 Tz__JmNewInfo__isMiniGameNew(s32);
s32 Tz__JmNewInfo__isMiniGameHist(s32);
// Row offset in the 872-byte row table. The inline call keeps %hi(jm_mini_game_grid) live long enough
// (loop.c counts the inline block notes) for loop.c to hoist it; reload then rematerialises it.
static inline s32 RowOff(s32 i) { return i * 872; }
// Refreshes the Journal minigame records list: world name, minigame name (or
// "???") and the best score or time per row.
/*TARGET 002a8330*/
void Tz__JmMiniGame__UpdateList(void) asm("Tz__JmMiniGame__UpdateList");
void Tz__JmMiniGame__UpdateList(void)
{
    s32 i;
    s32 t;
    s32 w;
    u8* base = func_002766d0();
    s32 top = func_0028b038(jiminy_list_sel);
    Tz__ScrollBar__SetPos(jiminy_scroll_bar, top);
    memset(jm_mini_game_grid + 8720, 0, 320);
    memset(base + 0x110a0, 0, 640);
    for (i = 0; i < 10; i++) {
        u8* p = jm_mini_game_grid + i * 872;
        func_00138c10(p, 2);
        ((JmRow*)p)->text = 0;
        func_00138c10(base + i * 408 + 0xa998, 2);
    }
    s32 n = jm_mini_game_work->n;
    if (n >= 11) n = 10;
    for (i = 0; i < n; i++) {
        s32 k = top + i;
        s32 a = jm_mini_game_work->e[k].a;
        s32 b = jm_mini_game_work->e[k].b;
        u8* o = jm_mini_game_grid + RowOff(i);
        u8* buf = base + i * 64 + 0x110a0;
#define it ((It*)a)
        if (b < 0) {
            func_00138c10(o, 102);
            t = Tz__JmWorldSel__GetId2WorldName(a, 1);
            if (func_002954e0(a)) ((JmRow*)o)->text = YS__MESSAGE__Get(t);
            else ((JmRow*)o)->text = Tz__MenuUtil__MakeQuestionStr(t, buf, 64);
            continue;
        }
        a = (s32)jmminigame_get_entry(b);
        Dat* d = func_001d56c8(it->id);
        func_00138c10(o, 108);
        t = it->name;
        if (!Tz__JmMiniGame__isPlay(it->id)) ((JmRow*)o)->text = Tz__MenuUtil__MakeQuestionStr(t, buf, 64);
        else ((JmRow*)o)->text = YS__MESSAGE__Get(t);
        buf = jm_mini_game_grid + i * 32 + 8720;
        if (d->kind < 2) {
            func_00192c90(YS__MESSAGE__Get(19313), buf);
            if (!d->kind) continue;
        } else if (d->kind == 4) {
            w = func_00192c40(YS__MESSAGE__Get(it->h4), buf);
            s32 v[4];
            dk__Clock__vCountToHMSMS(d->v, &v[0], &v[1], &v[2], &v[3]);
            const char* fmt = "%02d'%02d\"%02d";
            s32 x = v[1], y = v[2], z = v[3];
            YS__MESSAGE__Sprintf(buf + w, fmt, x, y, z);
        } else {
            t = 0;
            if (func_00105c30() == 1 || func_00105c30() == 8) t = 1;
            if ((u8)t) {
                w = func_00192b30(YS__MESSAGE__Sprintf(buf, "%d", d->v));
                t = 19328;
                if (d->kind != 2) t = it->h4;
                func_00192c90(YS__MESSAGE__Get(t), buf + w);
            } else if (d->kind == 2) {
                w = func_00192c40(YS__MESSAGE__Get(19328), buf);
                YS__MESSAGE__Sprintf(buf + w, "%d", d->v);
            } else {
                w = func_00192b30(YS__MESSAGE__Sprintf(buf, "%d", d->v));
                func_00192c90(YS__MESSAGE__Get(it->h4), buf + w);
            }
        }
        w = Tz__JmNewInfo__isMiniGameNew(jm_mini_game_work->e[k].b);
        if (w) {
            if (Tz__JmNewInfo__isMiniGameHist(jm_mini_game_work->e[k].b)) t = jm_mini_game_mark_seq_hist;
            else t = jm_mini_game_mark_seq_new;
            func_00138c10(base + i * 408 + 0xa998, t);
        }
    }
}
#undef it
}

extern "C" const s32 jm_mini_game_mark_seq_new = 0x39;
