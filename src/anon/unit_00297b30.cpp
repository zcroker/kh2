/*
 * System overview: Jiminy's Journal photo album and story pages (Tz::JmAlbum, Tz::JmStory).
 * What it does in the game: JmAlbum::Init allocates the album work and layout file and resets the
 *   selection; Exit frees them; LeaveAll and FadeOutAll leave and fade the page; JmStory's
 *   UpdateNewMark shows or hides the "new" mark of each story entry from the story new and history
 *   flags.
 * Connections: the other Journal pages in the 0x29f000-0x2b4000 unit files.
 */
// Linked unit 0x00297b30-0x00297e68 (Tz Jiminy journal: story list).
#include "../common/types.h"
#include "auto80_199_queue_decls.hpp"
#include "auto80_199_queue_structs.hpp"
#include "../harata/libdk/ft4.hpp"
#include "../harata/libdk/sprite.hpp"
#include "../harata/libdk/treasure_info.hpp"
#include "../tozawa/cmenu_top.hpp"
#include "../tozawa/help_gra.hpp"
#include "../tozawa/jiminy.hpp"
#include "../tozawa/cmenu_slbase.hpp"
#include "../tozawa/jm_report.hpp"
#include "../tozawa/jm_story.hpp"
#include "../kn/fvector.hpp"
#include "./tiny_auto80_queue_structs.hpp"
#include "../yasui/libys/areadata.hpp"
#include "../yasui/libys/progress.hpp"
#include <stdarg.h>

// 00297b30 (was src/anon/perm_00297b30.cpp)
namespace n00297b30 {
typedef unsigned short u16;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
struct Ent
{
  s16 a;
  u16 id;
  s16 b;
  s16 n;
};
struct Hdr
{
  s16 count;
  s16 pad[3];
  Ent e[1];
};
s32 func_002766d0(void) asm("func_002766d0");
void func_00138c10(s32, s32) asm("func_00138c10");
s32 func_0028b040(s32) asm("func_0028b040");
s8 *func_00276568(void) asm("func_00276568");
void Tz__JmNewInfo__SetStoryFlg(s32, s32) asm("Tz__JmNewInfo__SetStoryFlg");
s32 Tz__JmNewInfo__isStoryNew(s32, s32) asm("Tz__JmNewInfo__isStoryNew");
s32 Tz__JmNewInfo__isStoryHist(s32, s32) asm("Tz__JmNewInfo__isStoryHist");
extern s32 jiminy_list_sel asm("jiminy_list_sel");
extern Hdr *jm_story_work asm("jm_story_work");
extern s32 jm_story_mark_seq_new asm("jm_story_mark_seq_new");
extern s32 jm_story_mark_seq_hist asm("jm_story_mark_seq_hist");
// Updates the new marks on the Journal story list: for each entry checks the story new
// and history flags and shows or hides its mark.
/*TARGET 00297b30*/
void Tz__JmStory__UpdateNewMark(void) asm("Tz__JmStory__UpdateNewMark");
void Tz__JmStory__UpdateNewMark(void)
{
  s32 base = func_002766d0();
  s32 i;
  s32 acc;
  s32 v;
  s32 off;
  s32 sel;
  s32 c;
  s32 new_var;
  for (i = 0; i < 10; i++)
  {
    func_00138c10((base + (i * 0x198)) + 0xa998, 2);
  }

  sel = 0;
  v = func_0028b040(jiminy_list_sel);
  new_var = (acc = 0);
  off = v;
  for (i = 0, new_var; i < jm_story_work->count; i++)
  {
    if ((v == acc) || (v < (acc + jm_story_work->e[i].n)))
    {
      off = acc - v;
      sel = i;
      break;
    }
    acc += jm_story_work->e[i].n;
  }

  c = *func_00276568();
  for (i = sel; i < jm_story_work->count; i++)
  {
    if (off >= 0)
    {
      u16 id = jm_story_work->e[i].id;
      if (off == 0)
      {
        Tz__JmNewInfo__SetStoryFlg(c, id);
      }
      if (Tz__JmNewInfo__isStoryNew(c, id))
      {
        func_00138c10((base + (off * 0x198)) + 0xa998, (Tz__JmNewInfo__isStoryHist(c, id)) ? (jm_story_mark_seq_hist) : (jm_story_mark_seq_new));
      }
    }
    off += jm_story_work->e[i].n;
    if (off >= 10)
    {
      break;
    }
  }

}
}  // namespace n00297b30

// 00297cf8 (was src/anon/batch_w1590_g.cpp)
namespace n00297cf8 {
u32 func_00103570(void) asm("func_00103570");
void* func_001063c0(s32, u32) asm("func_001063c0");
void func_0023f800(void*) asm("func_0023f800");
extern void* jm_album_id_list asm("jm_album_id_list");
extern void* jm_album_layfile asm("jm_album_layfile");
extern s8 D_0035f5a0 asm("D_0035f5a0");
extern s8 jm_album_load_index asm("jm_album_load_index");
extern s8 jm_album_file_requested asm("jm_album_file_requested");
extern s8 jm_album_gra_load_requested asm("jm_album_gra_load_requested");
// Journal photo album setup: allocates its work data and layout file and resets the
// selection.
/*TARGET 00297cf8*/
void Tz__JmAlbum__Init(void) asm("Tz__JmAlbum__Init");
void Tz__JmAlbum__Init(void) {
    void* p;
    jm_album_id_list = func_001063c0(0x14, func_00103570());
    p = func_001063c0(0x1c, func_00103570());
    func_0023f800(p);
    jm_album_layfile = p;
    D_0035f5a0 = -1;
    jm_album_load_index = -1;
    jm_album_gra_load_requested = 0;
    jm_album_file_requested = 0;
}
}  // namespace n00297cf8

// 00297d78 (was src/anon/auto80_199_queue.cpp)
namespace n00297d78 {
struct VtblV { u32 f_0; u32 f_4; };
// Journal album shutdown: frees its buffer and layout file and resets its state.
/*TARGET 00297d78*/
void Tz__JmAlbum__Exit(void) asm("_Z17Tz__JmAlbum__Exitv");
void Tz__JmAlbum__Exit(void) {
    if (jm_album_id_list != 0) {
        func_00106420(jm_album_id_list);
        jm_album_id_list = 0;
    }
    if (jm_album_layfile != 0) {
        u32 p = jm_album_layfile;
        ((void (*)(u32))(((VtblV*)*(u32*)p)->f_4))(p);
        jm_album_layfile = 0;
    }
    D_0035f5a0 = -1;
    jm_album_load_index = -1;
    jm_album_gra_load_requested = 0;
    jm_album_file_requested = 0;
}
}  // namespace n00297d78

// 00297df8 (was src/anon/misc_2.cpp)
namespace n00297df8 {
/*TARGET 00297df8*/
void Tz__JmAlbum__FadeOutAll(void* self) asm("_Z23Tz__JmAlbum__FadeOutAllPv");
void Tz__JmAlbum__FadeOutAll(void* self) {}
}  // namespace n00297df8

// 00297e00 (was src/anon/auto80_199_queue.cpp)
namespace n00297e00 {
// Leaves the Journal album page (in modes 4-5) and its frame unless staying in it.
/*TARGET 00297e00*/
void Tz__JmAlbum__LeaveAll(u32 a0) asm("_Z21Tz__JmAlbum__LeaveAllj");
void Tz__JmAlbum__LeaveAll(u32 a0) {
    u32 s0 = a0;
    u32 v0 = func_00287bc0();
    v0 -= 4;
    if (v0 >= 2) {
        return;
    }
    func_00298f90();
    func_00274ac8();
    if ((u32)(s0 - 4) < 2) {
        return;
    }
    func_0028f7e8(0);
}
}  // namespace n00297e00

