// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14076b340
namespace ns_Pathing_FindFirstDoorToGoal {
struct Point {
    float x, y, z;
    float distance(const Point& other) const {
        float dx = x-other.x, dy = y-other.y, dz = z-other.z;
        return sqrtf((dy*dy+dx*dx)+dz*dz);
    }
};
struct MeshInfo;
struct PathLocation {
    Point position; MeshInfo* mesh; void* world; void* cell; unsigned short triangle, flags;
};
struct Door { char referenceData[0xd0]; Point position; };
struct NavLink;
struct ObjectHandle { unsigned value; };
struct AttachedData { virtual ~AttachedData(); volatile long references; };
struct DoorStep { Door* door; void* cell; void* context; };
template<class T> struct ScrapArray {
    void* heap; T* data; unsigned capacity, flags, count;
};
struct Route { ScrapArray<void*> steps; ScrapArray<NavLink*> links; };
struct DoorResults {
    void* visited; unsigned visitedCapacity, visitedFlags, visitedCount;
    DoorStep* doors; unsigned capacity, flags, count; void* lastLocation[3]; bool partial;
};
struct TeleportDoorSearch {
    char traversal[0x158]; void* origin[3]; PathLocation destination;
    unsigned char useTarget; void* target[2]; unsigned flags; float cost;
    void* context; unsigned mode;
};
struct BSNavmeshInfoSearch {
    char traversal[0x210]; void* start; Point end;
    void* endMesh; void* filter; unsigned mode; unsigned char flags[4];
};
struct RouteManager;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
bool BSPathingLocation_ResolveNavMeshInfo_void(const PathLocation*);
void BSScrapNavmeshInfoPath_ctor(Route*);
void BSTArray_dtor_TESScriptFunctions(ScrapArray<NavLink*>*);
void BSScrapArrayAllocator_Deallocate(ScrapArray<void*>*);
void BSTArrayBase_dtor(unsigned*);
bool BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths(RouteManager*, unsigned, const Point*, MeshInfo*, const Point*, MeshInfo*, Route*, unsigned);
float BSPathing_ComputeApproxPathLengthFromInfoSearchResults(RouteManager*, const PathLocation*, const PathLocation*, const Route*);
ObjectHandle* PathingDoor_QDoor(NavLink*, ObjectHandle*);
void TeleportDoorSearch_ctor(TeleportDoorSearch*);
void TeleportDoorSearch_dtor(TeleportDoorSearch*);
void TeleportPath_ctor_void(DoorResults*);
void TeleportPath_dtor(DoorResults*);
bool TeleportDoorSearch_BuildNodePath(TeleportDoorSearch*, const PathLocation*, const PathLocation*, DoorResults*, unsigned, float, void*, unsigned);
ObjectHandle* TESObjectREFR_GetHandle(Door*, ObjectHandle*);
void BSNavmeshInfoSearch_ctor(BSNavmeshInfoSearch*);
void BSNavmeshInfoSearch_dtor(BSNavmeshInfoSearch*);
void Pathing_GetPathingCell_Pathfind(RouteManager*, Door*, AttachedData**);
void BSPathingLocation_ctor_BSPathingLocation_2(PathLocation*, const Point*, AttachedData**);
void BSPathingLocation_dtor(PathLocation*);
bool BSNavmeshInfoSearch_Pathfind(BSNavmeshInfoSearch*, unsigned, const Point*, MeshInfo*, const Point*, MeshInfo*, Route*, unsigned, bool);
const Point* TESObjectREFR_GetLinkedDoorTeleportPosition(Door*);
void* TESObjectREFR_GetTeleport(Door*);
const Point* DoorTeleportData_GetTeleportPosition(void*);

static inline void clearRoute(Route& route) {
    BSTArray_dtor_TESScriptFunctions(&route.links);
    if (route.steps.data) {
        BSScrapArrayAllocator_Deallocate(&route.steps);
        route.steps.count = 0;
    }
    BSTArrayBase_dtor(&route.steps.count);
}

// Finds the next door on a route and optionally measures the distance to the destination.
bool Pathing_FindFirstDoorToGoal(RouteManager* manager, const PathLocation* start, const PathLocation* end, void* context,
                   ObjectHandle* outHandle, unsigned mode, float* distance) {
    outHandle->value = BSUntypedPointerHandle_21_5_hNull;
    bool found = false, searchDoors = true;
    if (BSPathingLocation_ResolveNavMeshInfo_void(start) && BSPathingLocation_ResolveNavMeshInfo_void(end)) {
        Route route;
        BSScrapNavmeshInfoPath_ctor(&route);
        MeshInfo* goalMesh = end->mesh;
        MeshInfo* startMesh = start->mesh;
        if (BSPathing_BuildNavmeshInfoPathUsingPrecomputedPaths(manager, 0, &start->position, startMesh, &end->position, goalMesh, &route, mode)) {
            searchDoors = false;
            if (distance) *distance = BSPathing_ComputeApproxPathLengthFromInfoSearchResults(manager, start, end, &route);
            if (route.links.count) {
                for (unsigned i = 0; i < route.links.count; ++i) {
                    if (route.links.data[i]) {
                        ObjectHandle handle;
                        *outHandle = *PathingDoor_QDoor(route.links.data[i], &handle);
                        found = true;
                    }
                }
            }
        }
        clearRoute(route);
    }
    if (searchDoors) {
        TeleportDoorSearch finder;
        TeleportDoorSearch_ctor(&finder);
        DoorResults result;
        TeleportPath_ctor_void(&result);
        if (TeleportDoorSearch_BuildNodePath(&finder, start, end, &result, 0, 0.0f, context, mode)) {
            if (result.count) {
                Door* first = result.doors[0].door;
                ObjectHandle handle;
                *outHandle = *TESObjectREFR_GetHandle(first, &handle);
                found = true;
                if (distance) {
                    Point position = start->position;
                    float total = 0;
                    unsigned index = 0;
                    BSNavmeshInfoSearch search;
                    BSNavmeshInfoSearch_ctor(&search);
                    Route route;
                    BSScrapNavmeshInfoPath_ctor(&route);
                    AttachedData* attached = 0;
                    Pathing_GetPathingCell_Pathfind(manager, first, &attached);
                    PathLocation atDoor;
                    BSPathingLocation_ctor_BSPathingLocation_2(&atDoor, &first->position, &attached);
                    AttachedData* held = attached;
                    if (held && !_InterlockedDecrement(&held->references))
                        delete held;
                    if (BSPathingLocation_ResolveNavMeshInfo_void(&atDoor) &&
                       BSNavmeshInfoSearch_Pathfind(&search, 0, &start->position, start->mesh, &atDoor.position, atDoor.mesh, &route, mode, false)) {
                        total = BSPathing_ComputeApproxPathLengthFromInfoSearchResults(manager, start, &atDoor, &route);
                        position = *TESObjectREFR_GetLinkedDoorTeleportPosition(first);
                        index = 1;
                    }
                    for (; index < result.count; ++index) {
                        Door* door = result.doors[index].door;
                        total += door->position.distance(position);
                        position = *DoorTeleportData_GetTeleportPosition(TESObjectREFR_GetTeleport(door));
                    }
                    *distance = end->position.distance(position)+total;
                    BSPathingLocation_dtor(&atDoor);
                    clearRoute(route);
                    BSNavmeshInfoSearch_dtor(&search);
                }
            } else if (distance) *distance = start->position.distance(end->position);
        }
        TeleportPath_dtor(&result);
        TeleportDoorSearch_dtor(&finder);
    }
    return found;
}
}   // namespace ns_Pathing_FindFirstDoorToGoal
