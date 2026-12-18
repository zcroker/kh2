/*
 * System overview: start-up of the billboard system (dk::BILLBOARD), the 2D markers drawn over
 *   targets in the field.
 * What it does in the game: dk::BILLBOARD::init allocates the marker list and target objects from
 *   the 2D heap, choosing the big target sprite only when the map file has the needed data.
 * Globals: dk_obj2d_heap and the vtables of the guide, "disable reason" and place markers.
 * Connections: mapfile_get_bar24_data / mapfile_get_bar25_data (map file parts that decide the
 *   marker type), dk::Sprite.
 */
// dk__BILLBOARD__init: allocates the target-system objects through the heap allocator (a 0x24 list, a 0x1b8 object,
// then a 0x340 or 0x24 object depending on mapfile_get_bar24_data / mapfile_get_bar25_data).
typedef unsigned char u8; typedef unsigned int u32; typedef int s32; typedef short s16; typedef float f32;
namespace n0015af48 {
struct Heap { virtual void* Alloc(u32 size, void* ra); };
struct Sys { u8 pad[20]; Heap* heap; };
extern Sys* dk_obj2d_heap asm("dk_obj2d_heap");
extern u8 dk_obj2d_vtable[] asm("dk_obj2d_vtable");
extern u8 dk_sprite_vtable[] asm("dk_sprite_vtable");
extern u8 dk_billboard_guide_vtable[] asm("dk_billboard_guide_vtable");
extern u8 dk_billboard_disable_reason_vtable[] asm("dk_billboard_disable_reason_vtable");
extern u8 dk_billboard_place_m_vtable[] asm("dk_billboard_place_m_vtable");
extern u8 dk_billboard_place_vtable[] asm("dk_billboard_place_vtable");
void func_0031a838(void*) asm("func_0031a838");
void func_00239700(void*) asm("func_00239700");
void func_002361a0(void*) asm("func_002361a0");
s32 mapfile_get_bar24_data(u32) asm("mapfile_get_bar24_data");
s32 mapfile_get_bar25_data(u32) asm("mapfile_get_bar25_data");
struct MenuObj {
    static void* operator new(u32 size) { return dk_obj2d_heap->heap->Alloc(size, 0); }
    static void* operator new(u32, void* p) { return p; }
    static void* operator new(u32 size, Sys** ps) { return (*ps)->heap->Alloc(size, 0); }
};
struct List : MenuObj { void* vt; u8 pad4[8]; s32 f12; u8 pad16[20]; List() { f12 = 0; vt = dk_billboard_guide_vtable; } };
struct Task : MenuObj { void* vt; u8 pad4[8]; u8 f12[12]; Task(u8* tv) { vt = tv; func_0031a838(f12); } };
struct SeqTask : Task { u8 seq[384]; SeqTask(u8* tv) : Task(tv) { vt = dk_sprite_vtable; func_00239700(seq); } };
struct Target : SeqTask { s32 f408; u8 pad[28]; Target(u8* tv) : SeqTask(tv) { f408 = 0; vt = dk_billboard_disable_reason_vtable; } };
struct Sub416 { u8 b[416]; Sub416() { func_002361a0(this); } };
struct TargetB : SeqTask { u8 pad408[8]; u8 sub[416]; TargetB(u8* tv) : SeqTask(tv) { vt = dk_billboard_place_vtable; func_002361a0(sub); } };
struct TargetS : Task { u8 pad[12]; TargetS(u8* tv) : Task(tv) { vt = dk_billboard_place_m_vtable; } };
extern u32 dk_billboard_mapfile asm("dk_billboard_mapfile");
extern s32 dk_billboard_disable_reason_count asm("dk_billboard_disable_reason_count");
extern List* D_0034aaa0 asm("D_0034aaa0");
extern Target* dk_billboard_disable_reason asm("dk_billboard_disable_reason");
extern TargetB* dk_billboard_place asm("dk_billboard_place");
extern TargetS* D_0034aaa8 asm("D_0034aaa8");
// Billboard (target marker) system init: allocates the list and target objects, choosing
// the big target sprite when the map file has the needed data.
void dk__BILLBOARD__init(u32 a0, u32, u32, u32) asm("dk__BILLBOARD__init");
void dk__BILLBOARD__init(u32 a0, u32, u32, u32) {
    dk_billboard_mapfile = a0;
    dk_billboard_disable_reason_count = 0;
    D_0034aaa0 = new List;
    u8* tv = dk_obj2d_vtable;
    u8* tv2;
    Target* t9 = new Target(tv2 = tv);
    dk_billboard_disable_reason = t9;
    s32 i; for (i = 0; i != 1; i++) {
        s32 a = mapfile_get_bar24_data(a0);
        s32 b = mapfile_get_bar25_data(a0);
        if (!a || !b) D_0034aaa8 = new TargetS(tv2);
        else { TargetB* t = new TargetB(tv2); dk_billboard_place = t; }
    }
}
}
