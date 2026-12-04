/* found by decomp-permuter (nightly.py) */
extern "C" {


typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef float f32;
union BD_VALUE
{
  s32 i;
  f32 f;
  void *p;
  u32 u;
};
inline u8 *inline_fn(void *arg0)
{
  return (u8 *) arg0;
}

void obj_set_clamped_index(void *p, s32 n);  // 0x001d2110: definition moved into src/anon/unit_001d14e0.cpp

}
