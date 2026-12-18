/*
 * System overview: in-game text (message files, lookup and layout).
 * What it does in the game: holds the three loaded message files (.bar) that contain every line
 * of dialogue and menu text, finds a message by id, walks the text with its control codes
 * (page breaks, colours, numbers), measures pages and lines in the game font, and formats text
 * (sprintf-style, number substitution).
 * Main class: YS::MESSAGE (Read, Init, copy, dup, get_size), with MSGFILE, MsgFont, MsgStyle and
 * MsgSize helpers. Key functions: YS__MESSAGE__SysInit/Exit/Set/GetFilename, each/next page,
 * is_control_code, get_short, count_lines, measure_line/_get_page_size, Sprintf,
 * format_six_numbers, YS__MESSAGE__STYLE__reset/get_h_scale, YS__STOP_TABLE__Get.
 * Connections: YS::DATABUFF (ReadBar loads the files), YS::FONT (glyph and space widths),
 * bsearch over the message table. Used by windows, menus and event text (probably YS::WINDOW).
 */
// YS::MESSAGE (0x191f20-0x193038): the 3 loaded message files (.bar), message lookup by id,
// walking the message text (control codes), text measuring, formatting with the game font
// codes, and the text style.
#include "../../common/types.h"
#include <stdarg.h>

namespace YS {
class MESSAGE {
public:
    u8 c;
    static void Read(int id, int arg);
    static void Init(int id, int slot);
    int get_size() const;
    int copy(char* out) const;
    int dup(char* out) const;
};
}  // namespace YS

// One loaded message file: the file and its message table.
struct MSGFILE {
    void* file;
    u8* data;
    MSGFILE() { file = 0; data = 0; }
};

struct MsgFont {
    u8 pad0[0x11];
    u8 height;          // 0x11
    u8 pad1[2];
    s32 x14;            // 0x14
};
// Text style: scale, width ratio, colour.
class MsgStyle {
public:
    s32 f0;
    f32 scale;          // 0x04
    f32 width;          // 0x08
    u32 color;          // 0x0c
    s32 f10;            // 0x10
    f32 base;           // 0x14
    MsgStyle();
};
struct MsgSize {
    union {
        s32 w;          // 0x00
        u8 b;           // (keeps loads/stores ordered like the original)
    };
    u32 h;              // 0x04
};

static MSGFILE s_files[3];

extern "C" {
u8* bsearch(u32, void*, u32, u32, void*);  // bsearch
extern u8 D_0031eec8;
struct Prop4 { u32 f0, f4, val; };
Prop4* bar_find_nth(void*, u32, u32);  // entry_array_find_nth
void YS__FONT__SetImage(u32);
s32 battle_report_counter_get(s32, s32);
char* func_00105ee8(void);
s32 sprintf(char*, const char*, ...);
extern s32 region_data_language;
void func_00170518(char*, s32, s32);
u32 func_001708f8(char*, s32);
void func_00170950(void*);
void* YS__DATABUFF__ReadBar(const char*);
s32 YS__FONT__get_width(MsgFont*, s32);       // glyph width
s32 get_byte_from_global(u8);
s32 YS__FONT__get_space_width(MsgFont*);
u32 __fixunssfsi(f32);
void* memcpy(void*, const void*, u32);
s32 vsprintf(char*, const char*, va_list);

struct StopTableHdr { u32 f_0; u32 count; };  // then count 8-byte entries
// Finds a stop table entry for a key, or null.
u8* YS__STOP_TABLE__Get(u8* p, u32 key) {
    u32* entry = (u32*)bsearch(key & 0xffff7fff, p + 8, ((StopTableHdr*)p)->count, 8, &D_0031eec8);
    if (entry == 0) return 0;
    return p + entry[1];
}

static inline bool has4(Prop4* p) { return p && p->val; }

// Stores a message file in slot idx and finds its data parts.
void YS__MESSAGE__Set(s32 idx, void* obj) {
    MSGFILE* s = &s_files[idx];
    s->file = obj;
    Prop4* p = bar_find_nth(obj, 2, 0);
    if (has4(p)) s->data = (u8*)p->val; else s->data = 0;
    p = bar_find_nth(obj, 24, 0);
    if (has4(p)) YS__FONT__SetImage(p->val);
}

// Clears one message file slot.
void message_file_clear(s32 idx) {
    MSGFILE* s = &s_files[idx];
    s->file = 0;
    s->data = 0;
}

void YS__MESSAGE__format_six_numbers(u8* msg);
}

struct NoTail { ~NoTail() {} };
// Returns the message text for id `id` from the three message files, with a fallback
// message when not found.
void YS__MESSAGE__Get(u32 id, u32, u32, u32) asm("_Z16YS__MESSAGE__Getjjjj");
void YS__MESSAGE__Get(u32 id, u32, u32, u32)
{
    NoTail g;
    u8* stop_entry = 0;
    for (s32 i = 0; i < 3; i++) {
        u8* o = s_files[i].data;
        if (o && (stop_entry = YS__STOP_TABLE__Get(o, id))) break;
    }
    if (!stop_entry) stop_entry = YS__STOP_TABLE__Get(s_files[1].data, 0x8adc);
    if (id - 19136 < 3) YS__MESSAGE__format_six_numbers(stop_entry);
}

extern "C" {
char* YS__MESSAGE__Sprintf(char* buf, const char* fmt, ...);
char* message_format(u8* s, char* out, s32 unused, ...);

static char s_text[256];
static char s_num[6][8];

// Formats a message with six battle report counters (3 rows of 2).
void YS__MESSAGE__format_six_numbers(u8* msg) {
    s32 i, j, k = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            YS__MESSAGE__Sprintf(s_num[k], "%d", battle_report_counter_get(i, j));
            k++;
        }
    }
    char (*p)[8] = s_num;
    message_format(msg, s_text, 256, p[0], p[1], p[2], p[3], p[4], p[5]);
}

static char s_path[40];

static inline const char* nm(s32 a) {
    switch (a) {
    case 101: return "jm";
    case 100: return "gumi";
    case 102: return "title";
    }
    return func_00105ee8();
}
static inline void mk(const char* s, char* out) { sprintf(out, "msg/%s/%s.bar", region_data_language, s); }
char* YS__MESSAGE__GetFilename(s32 a) {
    mk(nm(a), s_path);
    return s_path;
}
}

namespace YS {

void MESSAGE::Read(int id, int arg) {
    func_00170518(YS__MESSAGE__GetFilename(id), arg, 0);
}

void MESSAGE::Init(int id, int slot) {
    YS__MESSAGE__Set(slot, (void*)func_001708f8(YS__MESSAGE__GetFilename(id), -1));
}

}  // namespace YS

extern "C" {
// Unloads the message file in the given slot, if loaded.
void YS__MESSAGE__Exit(s32 i) {
    void* p = s_files[i].file;
    if (p) {
        func_00170950(p);
        message_file_clear(i);
    }
}

// Clears the three message slots and loads the system message file (sys.bar) for the game's language.
void YS__MESSAGE__SysInit(void) {
    char buf[48];
    for (s32 i = 0; i < 3; i++) s_files[i].file = 0;
    sprintf(buf, "msg/%s/sys.bar", region_data_language);
    YS__MESSAGE__Set(1, YS__DATABUFF__ReadBar(buf));
}

static const u8 s_codelen[32] = {
    0, 1, 1, 1, 2, 7, 2, 5, 4, 2, 2, 2, 2, 1, 2, 6,
    1, 5, 3, 5, 3, 3, 2, 3, 0, 2, 2, 2, 2, 2, 2, 2,
};

// Advance past one message token (control codes < 0x20 have table lengths).
u8* YS__MESSAGE__each(u8* p) {
    u8 c = *p;
    if (c >= 32) {
        p++;
    } else {
        if (c == 0) return 0;
        p += s_codelen[c];
    }
    return p;
}

s32 YS__MESSAGE__is_control_code(u8* p, s32 i);

// Returns the start of the next page of a message (after the next page break code), or
// 0.
u8* message_next_page(u8* p) {
    if (p == 0) return 0;
    while (1) {
        if (YS__MESSAGE__is_control_code(p, 0)) {
            if (*p == 16) return YS__MESSAGE__each(p);
        }
        u8* next = YS__MESSAGE__each(p);
        if (next == 0) return 0;
        p = next;
    }
}

s32 YS__MESSAGE__is_control_code(u8* p, s32 i) {
    return p[i] < 25;
}

// Decodes the text code at p[i]: plain codes >= 32, two-byte codes 25..31 + next byte, else -1.
s32 message_decode_char(u8* p, s32 i) {
    u32 c = p[i];
    s32 char_code = c - 32;
    if (c < 32) {
        if ((u8)(c - 25) < 7) {
            i++;
            return ((c - 25) << 8) + p[i] + 0xe0;
        }
        return -1;
    }
    return char_code;
}

s32 YS__MESSAGE__get_short(u8* p, s32 i) {
    s32 j = i + 1;
    return (s16)(p[i] | p[j] << 8);
}

// Counts the pages of a message (page break control codes plus one).
s32 message_count_pages(u8* p) {
    s32 n = 1;
    while (p != 0) {
        if (YS__MESSAGE__is_control_code(p, 0)) {
            if (*p == 0x10) n++;
        }
        p = YS__MESSAGE__each(p);
    }
    return n;
}

void YS__MESSAGE__STYLE__reset(MsgStyle*);
f32 YS__MESSAGE__STYLE__get_h_scale(MsgStyle*);
}

// Measures one page of message text starting at `p` with the given font and
// style: sums glyph widths, line heights and scale changes from control codes,
// and writes the size to `out`. Returns the pointer to the next page.
u8* message_measure_page(u8* p, MsgFont* font, MsgStyle* st, MsgSize* out) asm("_Z20message_measure_pagePv");
u8* message_measure_page(u8* p, MsgFont* font, MsgStyle* st, MsgSize* out) {
    out->w = 0;
    s32 prev = -1;
    s32 stop = 0;
    s32 adv;
    out->h = (s32)((f32)font->height * st->scale);
    while (p != 0 && *p != 0x10 && !stop) {
        if (YS__MESSAGE__is_control_code(p, 0)) {
            switch (*p) {
            case 1:
                adv = (s32)((f32)YS__FONT__get_space_width(font) * YS__MESSAGE__STYLE__get_h_scale(st) + 0.5f);
                out->w += adv;
                break;
            case 2:
                stop = 1;
                break;
            case 3:
                YS__MESSAGE__STYLE__reset(st);
                break;
            case 9: {
                out->w += get_byte_from_global(p[1]);
                u32 h = __fixunssfsi((f32)font->height * st->scale);
                out->h = h < out->h ? out->h : h;
                break;
            }
            case 10:
                st->scale = (f32)p[1] / (f32)font->height;
                break;
            case 11:
                st->width = (f32)p[1] / 100.0f;
                break;
            case 12:
                st->color = p[1];
                break;
            case 21:
                out->w += 32;
                break;
            case 22: {
                out->w += 32;
                u32 h = __fixunssfsi((f32)font->height * st->scale);
                out->h = h < out->h ? out->h : h;
                break;
            }
            }
        } else {
            s32 c = message_decode_char(p, 0);
            u32 w = YS__FONT__get_width(font, c);
            if (c == 0x46 && prev == c) {
                w -= 2;
            } else {
                prev = c;
            }
            f32 fw = (f32)w;
            f32 sw = fw * YS__MESSAGE__STYLE__get_h_scale(st);
            u32 h = (s32)((f32)font->height * st->scale);
            adv = (s32)(sw + 0.5f);
            out->w += adv;
            out->h = h < out->h ? out->h : h;
        }
        p = YS__MESSAGE__each(p);
    }
    return p;
}

extern "C" {
u8* to_192528(u8* p, MsgFont* font, MsgStyle* st, MsgSize* out) {
    return message_measure_page(p, font, st, out);
}

void YS__MESSAGE___get_page_size(u8* p, MsgFont* font, MsgStyle st, MsgSize* out) {
    to_192528(p, font, &st, out);
}

struct R192868 { u32 max; s32 sum; };

// The original returns nothing here, but the caller below uses v0 (the last line pointer).
void message_measure_line(u8* n, MsgFont* a, MsgStyle* b, R192868* out)
{
    R192868 tmp;
    s32 k;
    s32 k2;
    tmp.max = 0;
    tmp.sum = 0;
    out->max = 0;
    out->sum = 0;
    while (n != 0) {
        n = to_192528(n, a, b, (MsgSize*)&tmp);
        out->max = (tmp.max < out->max) ? (out->max) : (tmp.max);
        k = b->color + a->x14;
        out->sum = (out->sum + tmp.sum) + k;
        if (n == 0) break;
        if ((*n) == 16) {
            if (a) {
                YS__MESSAGE__each(n);
                break;
            } else {
                YS__MESSAGE__each(n);
                break;
            }
        }
    }
    k2 = a->x14 + b->color;
    out->sum -= k2;
}

void YS__MESSAGE__measure_line(u8* p, MsgFont* font, MsgStyle st, R192868* out) {
    message_measure_line(p, font, &st, out);
}

struct P2 { u32 x, y; };
typedef u8* (*LineFn)(u8*, MsgFont*, MsgStyle*, R192868*);
// Measures a text block line by line with the given font and style; writes the largest width and
// height reported by the line measurer, each rounded up to even.
void message_measure_text(u8* text, MsgFont* font, MsgStyle c, P2* out_size) {
    P2 l;
    l.x = 0; l.y = 0;
    out_size->x = 0; out_size->y = 0;
    while (text) {
        text = ((LineFn)message_measure_line)(text, font, &c, (R192868*)&l);
        out_size->x = l.x < out_size->x ? out_size->x : l.x;
        out_size->y = l.y < out_size->y ? out_size->y : l.y;
    }
    out_size->x = (out_size->x + 1) & ~1;
    out_size->y = (out_size->y + 1) & ~1;
}

// Counts the characters in a message line up to the next line break or end code.
s32 YS__MESSAGE__get_line_length(u8* p) {
    s32 n = 0;
    for (; p; p = YS__MESSAGE__each(p)) {
        if (YS__MESSAGE__is_control_code(p, 0)) {
            switch (*p) {
            case 16: return n;
            case 2: return n;
            case 9: n++; break;
            }
        } else n++;
    }
    return n;
}
}

namespace YS {
// Returns the size in bytes of a message string by walking its codes to the end.
int MESSAGE::get_size() const {
    u8* cur = (u8*)this;
    u8* s = (u8*)this;
    int n = 0;
    if (cur) {
        do {
            n = cur - s;
            cur = YS__MESSAGE__each(cur);
        } while (cur);
    }
    return n;
}
}  // namespace YS

extern "C" {
// Counts the lines in message `n` (line breaks are control code 2), not counting a break
// right before the end. Returns the line count.
s32 YS__MESSAGE__count_lines(u8* n) {
    s32 depth = 1;
    if (n) {
        do {
            s32 prev = depth;
            if (YS__MESSAGE__is_control_code(n, 0)) {
                if (*n == 2) depth++;
                else if (*n == 0) return depth;
            }
            n = YS__MESSAGE__each(n);
            if (prev != depth) {
                if (!n || (YS__MESSAGE__is_control_code(n, 0) && *n == 0)) depth--;
            }
        } while (n);
    }
    return depth;
}
}

namespace YS {
// Copies the message into a buffer and returns its size.
int MESSAGE::copy(char* out) const {
    int n = get_size();
    memcpy(out, this, n);
    return n;
}

// Copies the message into a buffer with a closing zero; returns the size with the zero.
int MESSAGE::dup(char* out) const {
    int n = copy(out);
    out[n] = 0;
    return n + 1;
}
}  // namespace YS

extern "C" {
// sprintf for message text: formats with vsprintf into `buf` and probably
// converts the result into the game's message character encoding. Returns `buf`.
char* YS__MESSAGE__Sprintf(char* buf, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    s32 n = vsprintf(buf, fmt, ap);
    s32 i;
    for (i = 0; i < n; i++) {
        s8 c = buf[i];
        if ((u32)(c - '0') < 10) c = c - 15;
        else if ((u32)(c - 'A') < 26) c = c - 19;
        else switch (c) {
        case ' ': c = 1; break;
        case '!': c = 72; break;
        case '"': c = 97; break;
        case '%': c = 74; break;
        case '\'': c = 87; break;
        case '*': c = 45; break;
        case '+': c = 43; break;
        case '-': c = 44; break;
        case '.': c = 79; break;
        case '/': c = 75; break;
        case ':': c = 82; break;
        case '?': c = 73; break;
        default: c = 127; break;
        }
        buf[i] = c;
    }
    buf[n] = 0;
    return buf;
}

// Converts n 16-bit character codes to message text.
u8* func_00192de8(const u16* s, s32 n, u8* out) {
    u8* p = out;
    for (s32 i = 0; i < n; i++) {
        u16 c = *s++;
        if (c == 0) *p = 1;
        else if (c < 224) *p = c + 32;
        else {
            c -= 224;
            *p++ = (c >> 8) + 25;
            *p = c;
        }
        p++;
    }
    *p = 0;
    return out;
}

// Expands '\r' markers in a message with formatted varargs.
char* message_format(u8* s, char* out, s32 unused, ...) {
    va_list ap;
    va_start(ap, unused);
    u8* start = s;
    char* ret = out;
    if (s) {
        do {
            if (YS__MESSAGE__is_control_code(s, 0)) {
                u8 c = *s;
                s32 n;
                if (c != 0) {
                    if (c == 13) {
                        n = s - start;
                        if (n > 0) {
                            memcpy(out, start, n);
                            out += n;
                        }
                        out += ((YS::MESSAGE*)va_arg(ap, s32))->copy(out);
                        start = s + 1;
                    }
                } else {
                    n = s - start + 1;
                    memcpy(out, start, n);
                    out += n;
                }
            }
        } while ((s = YS__MESSAGE__each(s)) != 0);
    }
    va_end(ap);
    return ret;
}
}

// Message style constructor: no colour, scale and widths 1.
MsgStyle::MsgStyle() {
    color = 0;
    scale = 1.0f;
    width = 1.0f;
    base = 1.0f;
}

extern "C" {
void YS__MESSAGE__STYLE__reset(MsgStyle* st) {
    st->scale = st->base;
    st->width = 1.0f;
}

f32 YS__MESSAGE__STYLE__get_h_scale(MsgStyle* st) {
    return st->scale * st->width;
}
}
