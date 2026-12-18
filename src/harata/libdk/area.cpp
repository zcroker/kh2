/*
 * System overview: starting and ending an area's display systems.
 * What it does in the game: when a room is entered, reads its map file and starts everything the
 * room shows: the map, background objects, cameras, 2D layers, glow, pause, collision; on exit
 * it shuts them down again in order.
 * Main class: dk::Area (init, start, exit, finalizer, initMap, readData, setMapFile,
 * cacheBuffDestroy).
 * Connections: dk::MapFile (mapfile.cpp), dk::Map (map.cpp), dk::Field2DD (field2dd.cpp),
 * dk::Camera tasks, dk::Glow, dk::LAYER_* finalizers, dk::Layout, dk::Obj2D, dk::ObjEntry,
 * dk::ObjOcc, dk::BlindCollision, dk::COMMAND_DRAW, dk::Pause, YS::CACHE_BUFF, YS::MISSION
 * (2D missions). Called from the game-side area change (src/common/area.cpp).
 */
#include "area.hpp"
#include "mapfile.hpp"

// dk::Area (0x149be8-0x149fa8): reads the current area's map file and starts and ends the
// area's systems.

extern "C" {
extern u8 area_current;     // the current area (AREA; first byte is the world)
extern u8 area_last_arrived;     // the previous area
extern u32 dk_glow_panel_allocator;
void dk__Field2DD__read(void);
void dk__Field2DD__readCommand(void);
void dk__ObjEntry__setup(u32);
u32 func_001050c8(void);
void dk__Map__create(dk::MapFile*, u32, u32, u32);
void func_0013dd28(void);
void dk__Field2DD__initArea(void);
void func_00103bb0(s32);
void dk__Obj2D__init(u32);
void func_00153c60(void);
void dk__Pause__init(void);
void kn__VU1Draw__close(void);
void dk__Glow__createArea(void);
void func_00140ce8(void);
void dk__Camera__crossFadeInit(void);
void dk__Camera__createSingleCameraTask(void);
void dk__Camera__createEffectDestroyTask(void);
void dk__BlindCollision__init(void);
void func_0014f268(dk::MapFile*);
void dk__LAYER_MAP__init(dk::MapFile*);
void func_0014f208(void);
void func_0014f118(void);
void dk__COMMAND_DRAW__resetBGskip(void);
s32 func_001051a0(void*, void*);
s32 YS__MISSION__IsActivate2d(void);
void billboard_draw_place_from_map(void);
void dk__COMMAND_DRAW__setBGskip(void);
u32 dk__Glow__destroy(void);
s32 func_00242ea8(void);
void YS__CACHE_BUFF__RemoveByPriority(s32);
void worldmap__Manager__readPackEnable(void);
void worldmap__Manager__readPackDisable(void);
void dk__BlindCollision__exit(void);
void dk__Layout__exit(void);
void dk__LAYER_ETC__finalizer(void);
void dk__LAYER_MISSION__finalizer(void);
void dk__LAYER_MAP__finalizer(void);
void dk__LAYER_COMMON__finalizer(void);
void dk__Map__destroy(void);
void dk__ObjOcc__exit(void);
}

dk::MapFile D_00348d68;
#define s_mapFile D_00348d68

namespace dk {

void Area::setMapFile(char* name) {
    s_mapFile.setMapFile(name);
}

void Area::readData(void) {
    dk__Field2DD__read();
    dk__Field2DD__readCommand();
    s_mapFile.setMapFile();
    s_mapFile.readRequest();
}

// Sets up the map: object entries and the map model.
void Area::initMap(u32 a) {
    s_mapFile.init();
    dk__ObjEntry__setup(s_mapFile.getBopAddress());
    dk__Map__create(&s_mapFile, func_001050c8(), 1, a);
}

void Area::init(void) {
    func_0013dd28();
}

// Starts the area systems: 2D field and object init, pause, glow, camera tasks,
// collision and map layers.
void Area::start(void) {
    dk__Field2DD__initArea();
    func_00103bb0(-1);
    dk__Obj2D__init(func_001050c8());
    dk_glow_panel_allocator = func_001050c8();
    func_00153c60();
    dk__Pause__init();
    kn__VU1Draw__close();
    dk__Glow__createArea();
    func_00140ce8();
    dk__Camera__crossFadeInit();
    dk__Camera__createSingleCameraTask();
    dk__Camera__createEffectDestroyTask();
    dk__BlindCollision__init();
    func_0014f268(&s_mapFile);
    dk__LAYER_MAP__init(&s_mapFile);
    func_0014f208();
    func_0014f118();
    dk__COMMAND_DRAW__resetBGskip();
    if (func_001051a0(&area_current, &area_last_arrived) == 0 && YS__MISSION__IsActivate2d() != 0) {
        billboard_draw_place_from_map();
        dk__COMMAND_DRAW__setBGskip();
    }
}

void Area::exit(void) {
    dk__Glow__destroy();
    dk_glow_panel_allocator = 0;
}

// Frees area-specific resource caches (by priority) when leaving an area and
// enables or disables world map pack reading.
void Area::cacheBuffDestroy(AREA* a) {
    u8* p = (u8*)a;
    if (func_00242ea8()) return;
    if (!func_001051a0(&area_current, p)) YS__CACHE_BUFF__RemoveByPriority(1070);
    if (*p != area_current) {
        YS__CACHE_BUFF__RemoveByPriority(900);
        YS__CACHE_BUFF__RemoveByPriority(950);
        YS__CACHE_BUFF__RemoveByPriority(1080);
        YS__CACHE_BUFF__RemoveByPriority(1090);
    }
    worldmap__Manager__readPackEnable();
    if (area_current != 15) return;
    if (*p != area_current) {
        YS__CACHE_BUFF__RemoveByPriority(1040);
        YS__CACHE_BUFF__RemoveByPriority(1040);
        YS__CACHE_BUFF__RemoveByPriority(2500);
    } else {
        worldmap__Manager__readPackDisable();
    }
}

// Shuts down the room: blind collision, layouts, 2D layers, the map, collision objects,
// the map file and the cache buffer.
void Area::finalizer(AREA* a) {
    dk__BlindCollision__exit();
    dk__Layout__exit();
    dk__LAYER_ETC__finalizer();
    dk__LAYER_MISSION__finalizer();
    dk__LAYER_MAP__finalizer();
    dk__LAYER_COMMON__finalizer();
    dk__Map__destroy();
    dk__ObjOcc__exit();
    s_mapFile.exit();
    cacheBuffDestroy(a);
}

}  // namespace dk
