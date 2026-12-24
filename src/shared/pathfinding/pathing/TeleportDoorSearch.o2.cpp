// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x14077c8a0
namespace ns_TeleportDoorSearch_ctor {
struct Member170
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x168];
	Member170 k170;
};
void AStarSearch_ParentSpaceNode_TeleportLink_1_ctor(Object* apThis);
extern void* TeleportDoorSearch_vftable[];
void BSPathingLocation_ctor_void(void* apThis);

Object* TeleportDoorSearch_ctor(Object* apThis)
{
	AStarSearch_ParentSpaceNode_TeleportLink_1_ctor(apThis);
	apThis->pVtable = TeleportDoorSearch_vftable;
	BSPathingLocation_ctor_void(&apThis->k170);
	return apThis;
}
}   // namespace ns_TeleportDoorSearch_ctor

// @f4 0x14077c8e0
namespace ns_TeleportDoorSearch_dtor {
struct Member170
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x168];
	Member170 k170;
};
extern void* TeleportDoorSearch_vftable[];
void BSPathingLocation_dtor(void* apThis);
void AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(Object* apThis);

void TeleportDoorSearch_dtor(Object* apThis)
{
	apThis->pVtable = TeleportDoorSearch_vftable;
	BSPathingLocation_dtor(&apThis->k170);
	AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(apThis);
}
}   // namespace ns_TeleportDoorSearch_dtor

// @f4 0x14077c920
namespace ns_TeleportDoorSearch_BuildNodePath {
// src: PC_PDB_2019 0x14077c920
// bool TeleportDoorSearch::BuildNodePath(const BSPathingLocation& arStartLocation,
//     const BSPathingLocation& arGoalLocation, TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions,
//     float afMaxDist, BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition)
// Seeds the A* search with the parent space (worldspace or interior cell) of the start location and runs it.

class TESWorldSpace;
class TESObjectCELL;

class PathingCell {
public:
    TESWorldSpace* GetWorldSpace() const;  // GetWorldSpace
    TESObjectCELL* GetCell() const;  // GetCell
};

class BSPathingLocation {
public:
    PathingCell* const& GetCell() const;                       // GetCell
    BSPathingLocation& BSPathingLocation_operator_assign(const BSPathingLocation& other);  // operator=

    NiPoint3 Location;          // 00
    uint8_t unknown0c[0x24];    // 0c
};

struct ParentSpaceNode {
    bool bIsWorld;              // 00
    TESWorldSpace* pWorld;      // 08
    TESObjectCELL* pCell;       // 10
};

struct ParentSpaceArray {
    uint8_t unknown00[0x18];
};

class TeleportPath {
public:
    ParentSpaceArray Spaces;    // 00
    ParentSpaceArray Doors;     // 18
    NiPoint3 Start;             // 30
    NiPoint3 End;               // 3c
    bool bWorldMapOnly;         // 48
};

class BSPathingLockData;

enum TELEPORT_DOOR_PATH_RESTRICTION {
    kRestrictionNone = 0,
    kRestrictionInteriorOnly = 2,
    kRestrictionStartOnly = 3
};

enum DOOR_LOCK_DISPOSITION {
    kDispositionDefault = 0
};

class TeleportDoorSearch {
public:
    void AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_u_int64_ParentSpaceNode_float_float(uint64_t key, ParentSpaceNode* node, float costSoFar, float heuristic);  // AddStartNode
    bool AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator(TeleportPath* path, ParentSpaceArray* doors, bool simplify);            // Search
    bool BuildNodePath(const BSPathingLocation& arStartLocation, const BSPathingLocation& arGoalLocation,
        TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
        BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition);

    uint8_t searchBase[0x158];                        // 000: AStarSearch<ParentSpaceNode, TeleportLink, 1>
    ParentSpaceNode StartNode;                        // 158
    BSPathingLocation StartLocation;                  // 170
    ParentSpaceNode GoalNode;                         // 1a0
    TELEPORT_DOOR_PATH_RESTRICTION Restrictions;      // 1b8
    float fMaxDist;                                   // 1bc
    BSPathingLockData* pLockData;                     // 1c0
    DOOR_LOCK_DISPOSITION DoorLockDisposition;        // 1c8
};

bool TeleportDoorSearch::BuildNodePath(const BSPathingLocation& arStartLocation, const BSPathingLocation& arGoalLocation,
    TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions, float afMaxDist,
    BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition) {
    if (!arStartLocation.GetCell() || !arGoalLocation.GetCell()) {
        return false;
    }
    StartLocation.BSPathingLocation_operator_assign(arStartLocation);

    uint32_t startKey;
    if (arStartLocation.GetCell()->GetWorldSpace()) {
        StartNode.pWorld = arStartLocation.GetCell()->GetWorldSpace();
        StartNode.bIsWorld = true;
        StartNode.pCell = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pWorld));
    } else if (arStartLocation.GetCell()->GetCell()) {
        StartNode.pCell = arStartLocation.GetCell()->GetCell();
        StartNode.bIsWorld = false;
        StartNode.pWorld = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pCell));
    } else {
        return false;
    }
    if (startKey == 0xffffffff) {
        return false;
    }

    Restrictions = aRestrictions;
    if (!StartNode.pCell && aRestrictions == kRestrictionInteriorOnly) {
        return false;
    }
    fMaxDist = afMaxDist;
    DoorLockDisposition = aDisposition;
    if (Restrictions != kRestrictionStartOnly) {
        if (arGoalLocation.GetCell()->GetWorldSpace()) {
            GoalNode.pWorld = arGoalLocation.GetCell()->GetWorldSpace();
            GoalNode.bIsWorld = true;
            GoalNode.pCell = 0;
        } else if (arGoalLocation.GetCell()->GetCell()) {
            GoalNode.pCell = arGoalLocation.GetCell()->GetCell();
            GoalNode.bIsWorld = false;
            GoalNode.pWorld = 0;
        }
    }

    pLockData = apLockData;
    apRetPath->Start = arStartLocation.Location;
    apRetPath->End = arGoalLocation.Location;
    AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_u_int64_ParentSpaceNode_float_float(startKey, &StartNode, 0.0f, 1.0f);
    return AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator(apRetPath, &apRetPath->Doors, true);
}
}   // namespace ns_TeleportDoorSearch_BuildNodePath
