// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <atomic>
#include <cstdint>
#include "shared/BSPathfindingTemporary.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/BSPathingLockData.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/TESObjectCELL.h"
#include "types/WORLD_MAP_DATA.h"
#include "types/ParentSpaceNode.h"
#include "types/TeleportLink.h"
#include "BSPathingLocation.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "enums/BSPathing_TELEPORT_DOOR_PATH_RESTRICTION.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSTBTreePolicy_unsigned_int64_AStarNode_ParentSpaceNode.h"

// @f4 0x14077c8a0  shared/pathfinding/pathing/TeleportDoorSearch.cpp:32
namespace ns_TeleportDoorSearch_ctor {

struct TeleportDoorSearch
{
	void** pVtable;
	char pad08[0x168];
	BSPathingLocation StartLocation;
};
void AStarSearch_ParentSpaceNode_TeleportLink_1_ctor(TeleportDoorSearch* apThis);
extern void* TeleportDoorSearch_vftable[];
void BSPathingLocation_ctor(void* apThis);

TeleportDoorSearch* TeleportDoorSearch_ctor(TeleportDoorSearch* apThis)
{
	AStarSearch_ParentSpaceNode_TeleportLink_1_ctor(apThis);
	apThis->pVtable = TeleportDoorSearch_vftable;
	BSPathingLocation_ctor(&apThis->StartLocation);
	return apThis;
}
}   // namespace ns_TeleportDoorSearch_ctor

// @f4 0x14077c8e0  shared/pathfinding/pathing/TeleportDoorSearch.cpp:37
namespace ns_TeleportDoorSearch_dtor {

struct TeleportDoorSearch
{
	void** pVtable;
	char pad08[0x168];
	BSPathingLocation StartLocation;
};
extern void* TeleportDoorSearch_vftable[];
void BSPathingLocation_dtor(void* apThis);
void AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(TeleportDoorSearch* apThis);

void TeleportDoorSearch_dtor(TeleportDoorSearch* apThis)
{
	apThis->pVtable = TeleportDoorSearch_vftable;
	BSPathingLocation_dtor(&apThis->StartLocation);
	AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(apThis);
}
}   // namespace ns_TeleportDoorSearch_dtor

// @f4 0x14077c920  shared/pathfinding/pathing/TeleportDoorSearch.cpp:56
namespace ns_TeleportDoorSearch_BuildNodePath {
// src: PC_PDB_2019 0x14077c920
// bool TeleportDoorSearch::BuildNodePath(const BSPathingLocation& arStartLocation,
//     const BSPathingLocation& arGoalLocation, TeleportPath* apRetPath, TELEPORT_DOOR_PATH_RESTRICTION aRestrictions,
//     float afMaxDist, BSPathingLockData* apLockData, DOOR_LOCK_DISPOSITION aDisposition)
// Seeds the A* search with the parent space (worldspace or interior cell) of the start location and runs it.

class TESWorldSpace;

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
    bool bWorldSpace;              // 00
    TESWorldSpace* pWorldSpace;      // 08
    TESObjectCELL* pInteriorCell;       // 10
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


enum TELEPORT_DOOR_PATH_RESTRICTION {
    TELEPORT_DOOR_PATH_NONE = 0,
    TELEPORT_DOOR_PATH_INTERIORS_ONLY = 2
};

enum DOOR_LOCK_DISPOSITION {
    DOOR_LOCK_DISPOSITION_NORMAL = 0
};

class TeleportDoorSearch {
public:
    void AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(uint64_t key, ParentSpaceNode* node, float costSoFar, float heuristic);  // AddStartNode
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
        StartNode.pWorldSpace = arStartLocation.GetCell()->GetWorldSpace();
        StartNode.bWorldSpace = true;
        StartNode.pInteriorCell = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pWorldSpace));
    } else if (arStartLocation.GetCell()->GetCell()) {
        StartNode.pInteriorCell = arStartLocation.GetCell()->GetCell();
        StartNode.bWorldSpace = false;
        StartNode.pWorldSpace = 0;
        startKey = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(StartNode.pInteriorCell));
    } else {
        return false;
    }
    if (startKey == 0xffffffff) {
        return false;
    }

    Restrictions = aRestrictions;
    if (!StartNode.pInteriorCell && aRestrictions == TELEPORT_DOOR_PATH_INTERIORS_ONLY) {
        return false;
    }
    fMaxDist = afMaxDist;
    DoorLockDisposition = aDisposition;
    if (Restrictions != BSPathing_TELEPORT_DOOR_PATH_RESTRICTION::TELEPORT_DOOR_PATH_FIND_FIRST_WORLDSPACE) {
        if (arGoalLocation.GetCell()->GetWorldSpace()) {
            GoalNode.pWorldSpace = arGoalLocation.GetCell()->GetWorldSpace();
            GoalNode.bWorldSpace = true;
            GoalNode.pInteriorCell = 0;
        } else if (arGoalLocation.GetCell()->GetCell()) {
            GoalNode.pInteriorCell = arGoalLocation.GetCell()->GetCell();
            GoalNode.bWorldSpace = false;
            GoalNode.pWorldSpace = 0;
        }
    }

    pLockData = apLockData;
    apRetPath->Start = arStartLocation.Location;
    apRetPath->End = arGoalLocation.Location;
    AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(startKey, &StartNode, 0.0f, 1.0f);
    return AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator(apRetPath, &apRetPath->Doors, true);
}
}   // namespace ns_TeleportDoorSearch_BuildNodePath

// @f4 0x14077d090  shared/pathfinding/pathing/TeleportDoorSearch.cpp:281
namespace ns_TeleportDoorSearch_IsGoalNode {
// addr: 0x14077d090
// src: PC_PDB_2019 0x14077d090
// src: reasoned


// TESWorldSpace::GetWorldMapData
extern "C" WORLD_MAP_DATA* TESWorldSpace_GetWorldMapData(void* apWorldSpace);

class TESWorldSpace;
struct ParentSpaceNode {
    bool bWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pInteriorCell;
};

struct AStarNode_ParentSpaceNode_TeleportLink {
    void* pVtbl;
    ParentSpaceNode NodeData;
};

struct TeleportDoorSearch {
    char pad0[0x1a0];
    ParentSpaceNode GoalNode;
    int Restrictions;
};

bool TeleportDoorSearch_IsGoalNode(TeleportDoorSearch* self, const AStarNode_ParentSpaceNode_TeleportLink* apNode) {
    if (self->Restrictions == 3) {
        WORLD_MAP_DATA* pworlddata = apNode->NodeData.pWorldSpace ? TESWorldSpace_GetWorldMapData(apNode->NodeData.pWorldSpace) : 0;
        if (!apNode->NodeData.bWorldSpace || !pworlddata || !pworlddata->iUsableWidth || !pworlddata->iUsableHeight) {
            return false;
        }
    } else if (apNode->NodeData.bWorldSpace != self->GoalNode.bWorldSpace || apNode->NodeData.pInteriorCell != self->GoalNode.pInteriorCell || apNode->NodeData.pWorldSpace != self->GoalNode.pWorldSpace) {
        return false;
    }
    return true;
}
}   // namespace ns_TeleportDoorSearch_IsGoalNode

// @f4 0x14077d200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TeleportDoorSearch_lambda_befa13b2_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TeleportDoorSearch_lambda_befa13b2_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_TeleportDoorSearch_lambda_befa13b2_operator_call

// @f4 0x14077d280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TeleportDoorSearch_lambda_00050e13_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TeleportDoorSearch_lambda_00050e13_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_TeleportDoorSearch_lambda_00050e13_operator_call

// @f4 0x14077d310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportDoorSearch_lambda_dcfaddf6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TeleportDoorSearch_lambda_dcfaddf6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_dcfaddf6_operator_call

// @f4 0x14077d330  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TeleportDoorSearch_lambda_dcfaddf6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x14077d3c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportDoorSearch_lambda_2db1b179_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportDoorSearch_lambda_2db1b179_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_2db1b179_operator_call

// @f4 0x14077d410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportDoorSearch_lambda_2db1b179_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportDoorSearch_lambda_2db1b179_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_2db1b179_helper_func_cdecl

// @f4 0x14077d490  bspathfinding/BSPathfind.h:88
namespace ns_BSPathfindingTemporary_PathingDoor_ctor {
extern "C" void PathingDoor_ctor(void* self, uint32_t val);
extern "C" void* BSPathfindingTemporary_PathingDoor_vftable;

extern "C" BSPathfindingTemporary* BSPathfindingTemporary_PathingDoor_ctor(BSPathfindingTemporary* self, uint32_t* aRhs)
{
    PathingDoor_ctor(self, *aRhs);
    self->vtable = &BSPathfindingTemporary_PathingDoor_vftable;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace ns_BSPathfindingTemporary_PathingDoor_ctor

// @f4 0x14077d4e0  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch {
// Fixed-size block pool handing out 0x58-byte list nodes.
struct NodeBlockPool;
void* BSTObjectArena_Reserve_ParentSpaceNode(NodeBlockPool* pool);

class TESWorldSpace;


struct AStarNode_ParentSpaceNode_TeleportLink
{
    AStarNode_ParentSpaceNode_TeleportLink(const ParentSpaceNode& k) : next(0), NodeData(k), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}

    AStarNode_ParentSpaceNode_TeleportLink* next;   // 00
    ParentSpaceNode NodeData;            // 08
    TeleportLink ParentLink;        // 20
    void* iKey;             // 38
    void* pParentAStarNode;         // 40
    void* ppPrevNode;            // 48
    void* pNextNode;             // 50
};


// src: reasoned name; takes a node from the block pool and constructs it in place around the key.
AStarNode_ParentSpaceNode_TeleportLink* AllocatePooledListNode(NodeBlockPool* pool, const ParentSpaceNode& arU0)
{
    return new (BSTObjectArena_Reserve_ParentSpaceNode(pool)) AStarNode_ParentSpaceNode_TeleportLink(arU0);
}
}   // namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch

// @f4 0x14077d530  bscore/bstarrayalg.h:162
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void AllocateSufficient_ParentSpaceNode_BSTArrayHeapAllocator(uint64_t arArray, uint64_t auiNumToAdd)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arArray + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arArray + 0x8);
    if ((value1 + static_cast<uint32_t>(auiNumToAdd)) <= value2) {
        return;
    }
    localState1.value2 = arArray;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    BSTArrayBase_SetAllocSize((arArray + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(auiNumToAdd)), 0x18);
    return;
}

// @f4 0x14077d570  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_TeleportLink_BSTArrayHeapAllocator {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void AllocateSufficient_TeleportLink_BSTArrayHeapAllocator(UnkEntryArray* arArray, uint32_t auiNumToAdd)
{
    if (arArray->size + auiNumToAdd > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(arArray);
        BSTArrayBase_SetAllocSize(arArray, allocatorFunctor, arArray->capacity, arArray->size + auiNumToAdd, 0x18);
    }
}
}   // namespace ns_AllocateSufficient_TeleportLink_BSTArrayHeapAllocator

// @f4 0x14077d5b0  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_ParentSpaceNode_BSTArrayHeapAllocator {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};


namespace BSTArrayInternal
{
void SwapElements(void* first, void* second, void* temp, uint32_t itemSize);
}

// src: PC_PDB_2019 0x14077d5b0
template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator>& arArray, uint32_t auiStart, uint32_t auiEnd)
{
    for (uint32_t i = auiStart, j = auiEnd; i < j; ++i, --j)
    {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&arArray[i], &arArray[j], temp, sizeof(T));
    }
}

template void ArrayReverse<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& array, uint32_t start, uint32_t end);
}   // namespace ns_ArrayReverse_ParentSpaceNode_BSTArrayHeapAllocator

// @f4 0x14077d610  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_TeleportLink_BSTArrayHeapAllocator {


extern "C" void BSTArrayInternal_SwapElements(void* element1, void* element2, void* temp, unsigned int elemSize);

// ArrayReverse<TeleportLink,BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x14077d610
void ArrayReverse_TeleportLink_BSTArrayHeapAllocator(BSTArray<TeleportLink, BSTArrayHeapAllocator>* arArray, unsigned int auiStart, unsigned int auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    unsigned int i = auiStart;
    unsigned int j = auiEnd;

    do
    {
        char temp[0x18];
        BSTArrayInternal_SwapElements(
            (TeleportLink*)arArray->data + i++,
            (TeleportLink*)arArray->data + j--,
            temp,
            0x18u);
    } while (i < j);
}
}   // namespace ns_ArrayReverse_TeleportLink_BSTArrayHeapAllocator

// @f4 0x14077d670  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_ParentSpaceNode {
extern void BSTBTreePolicy_ClearNode_ParentSpaceNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_ParentSpaceNode(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_ParentSpaceNode(self, base + 0x8, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x10); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_ParentSpaceNode

// @f4 0x14077d6d0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_ParentSpaceNode {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct BSTBTreePolicy_Node
{
	TreeEntry Entries[84];
	BSTBTreePolicy_Node* pNodes[85];   // children[0] doubles as the free-list link
	uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
	uint32_t uiActiveEntry;
	uint32_t uiAllocatedSize;
	uint64_t pRoot;
	BSTBTreePolicy_Node* pAvailNodes;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* node);

void BSTBTreePolicy_ClearNode_ParentSpaceNode(BSTBTreePolicy* pool, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
	BSTBTreePolicy_Node* pnode = *appNode;
	if (pnode)
	{
		uint32_t uientry = pnode->uiUsedEntries;
		if (uientry)
		{
			BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
			do
			{
				BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, ppcurr, arFunctor, abFreeMemory);
				++ppcurr;
			} while (--uientry);
			BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, ppcurr, arFunctor, abFreeMemory);
		}
		if (abFreeMemory)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, pnode);
			pool->uiAllocatedSize -= 84;
		}
		else
		{
			pnode->pNodes[0] = pool->pAvailNodes;
			pnode->uiUsedEntries = 0;
			pool->pAvailNodes = pnode;
		}
	}
	*appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_ParentSpaceNode

// @f4 0x14077d910  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    uint8_t pad0[0x50];
    unsigned char m50;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    float m0;
    uint8_t pad4[0x44];
    Object4* m48;
    Object5* m50;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x48];
    void* m48;
};

struct Object6
{
    void* rHeap;
};

struct Object7
{
    void* m0;
    uint8_t pad8[0x30];
    void* m38;
    void* m40;
    void* m48;
    void* m50;
};

extern "C" unsigned char BSTBTreePolicy_GetAtImpl_ParentSpaceNode(void*, void*, void*, void*);
extern "C" Object7* BSTObjectArena_Reserve_ParentSpaceNode(void*);
extern "C" void* BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(void*, void*, void*);

int AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper(Object* aiKey, void* afCost, float arHelper, Object6* arpRetNode, Object2* apArg5)
{
    int result = 0;
    if (BSTBTreePolicy_GetAtImpl_ParentSpaceNode(&aiKey->m50, &afCost, apArg5, arpRetNode) != 0)
    {
        Object3* node = apArg5->m0;
        if (arHelper >= node->m0)
        {
            result = 2;
        }
        else
        {
            if (node->m48 != 0)
            {
                node->m48->m0 = node->m50;
            }
            if (node->m50 != 0)
            {
                node->m50->m48 = node->m48;
            }
            node->m48 = 0;
            node->m50 = 0;
            apArg5->m0->m0 = arHelper;
            result = result + 1;
        }
    }
    else
    {
        Object7* newNode = BSTObjectArena_Reserve_ParentSpaceNode(arpRetNode->rHeap);
        result = 0;
        if (newNode != 0)
        {
            newNode->m0 = 0;
            newNode->m38 = 0;
            newNode->m40 = 0;
            newNode->m48 = 0;
            newNode->m50 = 0;
        }
        else
        {
            newNode = 0;
        }
        apArg5->m0 = (Object3*)newNode;
        newNode->m38 = afCost;
        apArg5->m0->m0 = arHelper;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(&aiKey->m50, &afCost, apArg5);
    }
    return result;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper

// @f4 0x14077da00  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_ParentSpaceNode {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class TESWorldSpace;

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};


// The door that leads from one parent space to the next.  src: PC_PDB_2019 TeleportLink
struct TeleportLink {
    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

// A node of the search.  src: PC_PDB_2019 AStarNode<ParentSpaceNode,TeleportLink>
struct AStarNode_ParentSpaceNode_TeleportLink {
    float fCost;
    float fHeuristic;
    ParentSpaceNode NodeData;
    TeleportLink ParentLink;
    uint64_t iKey;
    AStarNode_ParentSpaceNode_TeleportLink* pParentAStarNode;
    AStarNode_ParentSpaceNode_TeleportLink** ppPrevNode;
    AStarNode_ParentSpaceNode_TeleportLink* pNextNode;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t newCapacity = size + count;
        if (newCapacity > capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, capacity, newCapacity, sizeof(T));
        }
    }

    void Push(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

typedef Unknown_Array<ParentSpaceNode> Unknown_NodeArray;
typedef Unknown_Array<TeleportLink> Unknown_LinkArray;

// The out-of-line add and the reversals of the two arrays.  src: f4decomp_symbols.json
uint32_t BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Add(Unknown_NodeArray* array, const ParentSpaceNode& item);
void Reverse_ParentSpaceNode_BSTArrayHeapAllocator(Unknown_NodeArray& array);
void Reverse_TeleportLink_BSTArrayHeapAllocator(Unknown_LinkArray& array);

// The A* search over parent spaces.  src: PC_PDB_2019 AStarSearch<ParentSpaceNode,TeleportLink,1>
class Unknown_Search {
public:
    void AStarSearch_GetPathToNode_ParentSpaceNode(const AStarNode_ParentSpaceNode_TeleportLink* apFinalNode, Unknown_NodeArray& arReturnArray, Unknown_LinkArray& arReturnLinkArray);
};

// Walks back from the final node to the start and returns the parent spaces passed through and the doors taken, in
// order from the start.
// src: PC_PDB_2019 0x14077da00
void Unknown_Search::AStarSearch_GetPathToNode_ParentSpaceNode(const AStarNode_ParentSpaceNode_TeleportLink* apFinalNode, Unknown_NodeArray& arReturnArray, Unknown_LinkArray& arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray.Clear();
        arReturnLinkArray.Clear();
        arReturnArray.Reserve(32);
        arReturnLinkArray.Reserve(32);
        const AStarNode_ParentSpaceNode_TeleportLink* pcurrent = apFinalNode;
        while (pcurrent->pParentAStarNode) {
            arReturnArray.Push(pcurrent->NodeData);
            arReturnLinkArray.Push(pcurrent->ParentLink);
            pcurrent = pcurrent->pParentAStarNode;
        }
        BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Add(&arReturnArray, pcurrent->NodeData);
        Reverse_ParentSpaceNode_BSTArrayHeapAllocator(arReturnArray);
        Reverse_TeleportLink_BSTArrayHeapAllocator(arReturnLinkArray);
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_ParentSpaceNode

// @f4 0x14077dbe0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch {
// src: reasoned names from the tree layout and insertion behavior.
struct AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry
{
    uintptr_t First;
    uintptr_t Second;
};

struct BSTBTreePolicy_Node
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    unsigned int uiUsedEntries;

    void BSTBTreePolicy_ShiftRight_ParentSpaceNode(unsigned int index, unsigned int count);
    void BSTBTreePolicy_MoveToNode_ParentSpaceNode(unsigned int destination, BSTBTreePolicy_Node* source, unsigned int start,
                       unsigned int count);
};

struct BSTBTreePolicy_EntryAccum
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry Entry;
    BSTBTreePolicy_Node* pNode;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(BSTBTreePolicy_Node* node, unsigned int index);
};

struct BSTBTreePolicy_PreviousValueInvokedDetect
{
    BSTBTreePolicy_Node* rHandler;
    unsigned int uiUniqueKey;
};

struct BTree
{
    BSTBTreePolicy_Node* BSTBTreePolicy_NewNode_ParentSpaceNode();

    bool InsertIntoNode(BSTBTreePolicy_Node* node, unsigned int& splitPending, BSTBTreePolicy_EntryAccum& split,
                        const uintptr_t& key, const uintptr_t& value, BSTBTreePolicy_PreviousValueInvokedDetect& position,
                        bool insertOnly);
};

// src: reasoned name from the recursive insert and node split.
bool BTree::InsertIntoNode(BSTBTreePolicy_Node* apNode, unsigned int& aruiHeightModified, BSTBTreePolicy_EntryAccum& arAccum,
                           const uintptr_t& arKey, const uintptr_t& arValue, BSTBTreePolicy_PreviousValueInvokedDetect& arPreviousValue,
                           bool abRequireUnique)
{
    unsigned int copied = 0;
    const unsigned int uiused = apNode->uiUsedEntries;
    unsigned int uileft = 0;
    unsigned int uiright = uiused;
    while (uileft < uiright)
    {
        const unsigned int middle = (uiright + uileft) / 2;
        if (arKey <= apNode->Entries[middle].First)
            uiright = middle;
        else
            uileft = middle + 1;
    }

    if (uiright < uiused && apNode->Entries[uiright].First == arKey)
    {
        arPreviousValue.uiUniqueKey = 0;
        if (!abRequireUnique)
        {
            apNode->Entries[uiright].Second = arValue;
            return true;
        }
        return false;
    }

    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    BSTBTreePolicy_Node* pnextNode = apNode->pNodes[uiright];
    if (pnextNode)
    {
        const bool inserted = InsertIntoNode(pnextNode, aruiHeightModified, accum, arKey, arValue, arPreviousValue,
                                             abRequireUnique);
        if (aruiHeightModified == 0)
            return inserted;
    }
    else
    {
        accum.Entry.First = arKey;
        accum.Entry.Second = arValue;
        aruiHeightModified = 1;
    }

    if (uiused < 84)
    {
        apNode->BSTBTreePolicy_ShiftRight_ParentSpaceNode(uiright, uiused);
        new (&apNode->Entries[uiright]) AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry(accum.Entry);
        apNode->pNodes[uiright + 1] = accum.pNode;
        apNode->uiUsedEntries = uiused + 1;
        aruiHeightModified = 0;
        return true;
    }

    BSTBTreePolicy_Node* pnewNode = BSTBTreePolicy_NewNode_ParentSpaceNode();
    if (uiright < 42)
    {
        arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(apNode, 41);
        apNode->BSTBTreePolicy_ShiftRight_ParentSpaceNode(uiright, 41);
        new (&apNode->Entries[uiright]) AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry(accum.Entry);
        apNode->pNodes[uiright + 1] = accum.pNode;
        memcpy_s(pnewNode->Entries, 42 * sizeof(AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry), &apNode->Entries[42],
                 42 * sizeof(AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry));
        memcpy_s(&pnewNode->pNodes[1], 42 * sizeof(BSTBTreePolicy_Node*), &apNode->pNodes[43],
                 42 * sizeof(BSTBTreePolicy_Node*));
    }
    else
    {
        uiright -= 42;
        if (uiright != 0)
        {
            arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(apNode, 42);
            const unsigned int destination = uiright - 1;
            pnewNode->BSTBTreePolicy_MoveToNode_ParentSpaceNode(0, apNode, 43, destination);
            new (&pnewNode->Entries[destination]) AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry(accum.Entry);
            pnewNode->pNodes[destination + 1] = accum.pNode;
            copied = uiright;
        }
        else
        {
            arAccum = accum;
        }

        if (copied < 42)
            pnewNode->BSTBTreePolicy_MoveToNode_ParentSpaceNode(copied, apNode, copied + 42, 42 - copied);
    }

    apNode->uiUsedEntries = 42;
    pnewNode->uiUsedEntries = 42;
    pnewNode->pNodes[0] = arAccum.pNode;
    arAccum.pNode = pnewNode;
    return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch

// @f4 0x14077df10  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2 {
// A 0x800-byte pool block: the link to the previous block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct BSTBTreePolicy_Node {
    void* first;              // 0x000
    void* second;             // 0x008
    uint8_t pad010[0x530];    // 0x010
    BSTBTreePolicy_Node* previous;      // 0x540
    void* third;              // 0x548
    uint8_t pad550[0x298];    // 0x550
    uint32_t uiUsedEntries;           // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct BSTBTreePolicy {
    uint32_t uiActiveEntry;   // 0x00
    uint32_t uiAllocatedSize;   // 0x04
    BSTBTreePolicy_Node* pRoot;   // 0x08
    BSTBTreePolicy_Node* pAvailNodes;    // 0x10
};

// The three words a stored entry contributes.  src: reasoned name
struct BSTBTreePolicy_EntryAccum {
    void* Entry_First;   // 0x00
    void* Entry_Second;  // 0x08
    void* pNode;   // 0x10
};

// The value handed to the block walker together with the number of entries it
// actually inserted.  src: reasoned name
struct BSTBTreePolicy_PreviousValueInvokedDetect {
    void* rHandler;      // 0x00
    uint32_t uiUniqueKey;   // 0x08
};

// Builds the next pool block on demand.  src: reasoned name
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* self, uint32_t size);

// Walks the current block, inserting the entry when it fits.  src: reasoned name
extern "C" bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(BSTBTreePolicy* self, BSTBTreePolicy_Node* block, int32_t* inserted,
                              BSTBTreePolicy_EntryAccum* entry, void* a3, void* a4, BSTBTreePolicy_PreviousValueInvokedDetect* params,
                              bool a6);

// Adds an entry to the pool's current block, starting a new block when the walk
// fills the old one.  src: reasoned name
bool Pool_AddEntry(BSTBTreePolicy* self, BSTBTreePolicy_Node** arpNode, void* arKey, void* arValue,
                   void* arPreviousValue, bool abRequireUnique)
{
    BSTBTreePolicy_Node* pnode = *arpNode;

    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = NULL;
    int32_t uiheightModified = 0;

    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;

    bool bresult = BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(self, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);

    if (uiheightModified != 0) {
        BSTBTreePolicy_Node* block;
        if (self->pAvailNodes != NULL) {
            block = self->pAvailNodes;
            self->pAvailNodes = block->previous;
        } else {
            block = (BSTBTreePolicy_Node*)BSTObjectArenaHeapAlloc_Allocate(self, 0x800);
            self->uiAllocatedSize += 0x54;
        }

        block->uiUsedEntries = 1;
        block->previous = pnode;
        block->first = accum.Entry_First;
        block->second = accum.Entry_Second;
        block->third = accum.pNode;
        *arpNode = block;
    }

    self->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2

// @f4 0x14077e000  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode {
// A 0x800-byte pool block: the link to the next free block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct BSTBTreePolicy_Node
{
    uint8_t Entries[0x540];  // 0x000
    BSTBTreePolicy_Node* m_pNext;         // 0x540
    uint8_t m_auGap548[0x2a0];  // 0x548
    uint32_t uiUsedEntries;         // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;  // 0x00
    uint32_t uiAllocatedSize;  // 0x04
    BSTBTreePolicy_Node* pRoot;   // 0x08
    BSTBTreePolicy_Node* pAvailNodes;    // 0x10
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* self, uint32_t aSize);
extern "C" bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(BSTBTreePolicy* self, BSTBTreePolicy_Node** apBlock, void* a2, void* a3, void* a4, bool a5);

// Makes sure the pool has a current block (taking one from the free list or
// allocating a fresh one), then runs the block operation.  src: reasoned name
bool Pool_Begin(BSTBTreePolicy* self, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!self->pRoot)
    {
        BSTBTreePolicy_Node* block = self->pAvailNodes;
        if (block)
        {
            self->pAvailNodes = block->m_pNext;
        }
        else
        {
            block = (BSTBTreePolicy_Node*)BSTObjectArenaHeapAlloc_Allocate(self, 0x800);
            self->uiAllocatedSize += 0x54;
        }
        block->uiUsedEntries = 0;
        self->pRoot = block;
        block->m_pNext = 0;
    }
    return BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(self, &self->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode

// @f4 0x14077e0b0  bscore/bstarrayalg.inl:415
namespace ns_Reverse_ParentSpaceNode_BSTArrayHeapAllocator {
struct Element
{
    uint8_t unknown000[0x18];
};

struct BSTArray_ParentSpaceNode
{
    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_ParentSpaceNode_BSTArrayHeapAllocator(BSTArray_ParentSpaceNode* arArray)
{
    uint32_t count = arArray->iSize;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        BSTArrayInternal_SwapElements(&arArray->pBuffer[low], &arArray->pBuffer[high], &result, sizeof(Element));
    }
}
}   // namespace ns_Reverse_ParentSpaceNode_BSTArrayHeapAllocator

// @f4 0x14077e110  bscore/bstarrayalg.inl:415
namespace ns_Reverse_TeleportLink_BSTArrayHeapAllocator {
struct Element
{
    uint8_t unknown000[0x18];
};

struct BSTArray_TeleportLink
{
    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_TeleportLink_BSTArrayHeapAllocator(BSTArray_TeleportLink* arArray)
{
    uint32_t count = arArray->iSize;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        BSTArrayInternal_SwapElements(&arArray->pBuffer[low], &arArray->pBuffer[high], &result, sizeof(Element));
    }
}
}   // namespace ns_Reverse_TeleportLink_BSTArrayHeapAllocator

// @f4 0x14077e170  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_ParentSpaceNode {
struct AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BSTBTreePolicy_Node
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_MapEntry Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x14077e170
bool BSTBTreePolicy_Node::Search(const unsigned __int64& arKey, unsigned __int64** arFunctor)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BSTBTreePolicy_Node* pnode = this;
    unsigned int count;
    unsigned int uileft;
    unsigned int uiright;
    unsigned int uiindex;
    unsigned __int64 searchKey;

    do
    {
        count = pnode->uiUsedEntries;
        uileft = 0;
        uiright = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                uiindex = (uileft + uiright) >> 1;
                if (searchKey <= pnode->Entries[uiindex].First)
                    uiright = uiindex;
                else
                    uileft = uiindex + 1;
            } while (uileft < uiright);

            if (uiright < count && pnode->Entries[uiright].First == searchKey)
            {
                **arFunctor = pnode->Entries[uiright].Second;
                return true;
            }
        }
        pnode = pnode->pNodes[uiright];
    } while (pnode != nullptr);

    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_ParentSpaceNode

// @f4 0x14077e210  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator {
extern "C" {
bool BSPathManagerUtils_QIsTaskletThread();
__int64 BSPrecisionTimer_GetTimer();
bool AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(void* aThis);
bool AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep(void* aThis);
void AStarSearch_GetPathToNode_ParentSpaceNode(void* aThis, void* aNode, void* aReturnArray, void* aReturnLinkArray);
}

// Layout from the 1.10.155 type definitions of AStarSearch<ParentSpaceNode,TeleportLink,1>.
// src: PDB 1.10.155
struct AStarSearch_ParentSpaceNode_TeleportLink_1 {
    char pad0[0x110];
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    char pad120[8];
    __int64 iStartTime;
    __int64 iTargetTime;
    char pad138[0x18];
    bool bIsRunningInTasklet;
};

// Searches the teleport-link graph, returning the best path found when the search ends before reaching the goal.
bool AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator(AStarSearch_ParentSpaceNode_TeleportLink_1* aThis, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    aThis->bIsRunningInTasklet = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(aThis);

    bool bretValue = abReturnBestPathIfFailed;
    void* pBestNodeSoFar;

    while (aThis->pLastSearchedNode != nullptr
        && (aThis->iTargetTime == 0
            || (__int64)(BSPrecisionTimer_GetTimer() - aThis->iStartTime) <= aThis->iTargetTime))
    {
        if (!AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep(aThis))
            continue;
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        if (pBestNodeSoFar != nullptr)
        {
            bretValue = true;
            goto checkPath;
        }
        break;
    }

    if (bretValue)
    {
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        bretValue = false;
        goto checkPath;
    }
    return false;

checkPath:
    if (pBestNodeSoFar != nullptr && aThis->pLastSearchedNode == nullptr)
        AStarSearch_GetPathToNode_ParentSpaceNode(aThis, pBestNodeSoFar, aReturnArray, aReturnLinkArray);
    return bretValue;

    return false;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator

// @f4 0x14077e2f0  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch

// @f4 0x14077e390  bspathfinding/astarqueue.h:77
extern "C" {
    void memset_2(void* dest, void* src, size_t count);
}

void* AStarQueue_ParentSpaceNode_TeleportLink_ctor(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;

    memset_2((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}

// @f4 0x14077e3c0  bspathfinding/astarsearch.h:281
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_ctor {
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };


// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[4];
    void* storage;
    BSTArrayBase_ctor_ arr;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* SearchTimer_iStartTime;                           // 0x128
    void* SearchTimer_iTargetTime;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x150
};

// src: PC_PDB_2019 0x14077e3c0
template <>
AStarSearch<ParentSpaceNode, TeleportLink, 1>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), SearchTimer_iStartTime(0), SearchTimer_iTargetTime(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_ctor

// @f4 0x14077e4a0  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_ParentSpaceNode(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}

// @f4 0x14077e4d0  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_ParentSpaceNode {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTBTree_ctor_ParentSpaceNode(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_ParentSpaceNode

// @f4 0x14077e530  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_ParentSpaceNode {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    void* pRoot;
    void* pAvailNodes;
};

BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* object, uint32_t size);

BSTBTreePolicy* BSTBTreePolicy_ctor_ParentSpaceNode(BSTBTreePolicy* object)
{
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    object->uiAllocatedSize = 0x54;
    BSTBTreePolicy_Node* pnode = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    pnode->uiUsedEntries = 0;
    pnode->unknown540 = 0;
    object->pRoot = pnode;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_ParentSpaceNode

// @f4 0x14077e580  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_ParentSpaceNode {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTHashMapBase_ctor_ParentSpaceNode(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_ParentSpaceNode

// @f4 0x14077e600  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_ctor

// @f4 0x14077e740  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_dtor {
struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pBestNodeSoFar;
    uint64_t pLastSearchedNode;
    uint64_t pStartAStarNode;
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
    uint32_t flags;
    uint32_t unk134;
    void* data;
    uint32_t ConnectedNodes_iSize;
    uint32_t unk13c;
};

extern uint8_t AStarSearch_ParentSpaceNode_TeleportLink_1_vftable;

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
void BSTArrayBase_dtor(void* array);
void BSTBTreePolicy_dtor_ParentSpaceNode(void* object);
void BSTObjectArena_dtor_ParentSpaceNode(void* object);

void AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(Object* search)
{
    search->vtable = &AStarSearch_ParentSpaceNode_TeleportLink_1_vftable;

    char* inner = (char*)search + 0x138;
    uint32_t flags = *(uint32_t*)inner;

    void* data;
    if ((flags & 0x80000000) != 0)
    {
        data = inner + 8;
    }
    else
    {
        data = *(void**)(inner + 8);
    }

    if (data != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(inner);
        *(uint32_t*)(inner + 0x10) = 0;
    }

    BSTArrayBase_dtor(inner + 0x10);
    BSTBTreePolicy_dtor_ParentSpaceNode((char*)search + 0x50);
    BSTObjectArena_dtor_ParentSpaceNode((char*)search + 0x10);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_dtor

// @f4 0x14077e7d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ParentSpaceNode {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_dtor_ParentSpaceNode();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_dtor_ParentSpaceNode()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_ParentSpaceNode

// @f4 0x14077e820  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_ParentSpaceNode {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTBTreePolicy_Node
{
    Item Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

void BSTBTreePolicy_ClearNode_ParentSpaceNode(BSTBTreePolicy* pool, BSTBTreePolicy_Node** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* block);

void BSTBTreePolicy_dtor_ParentSpaceNode(BSTBTreePolicy* pool)
{
    BSTBTreePolicy_Node* block = pool->pRoot;
    if (block)
    {
        uint32_t count = block->uiUsedEntries;
        if (count)
        {
            uint32_t out;
            BSTBTreePolicy_Node** link = block->pNodes;
            uint32_t i = count;
            do
            {
                BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, link, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, block);
        pool->uiAllocatedSize -= 84;
    }
    pool->pRoot = 0;
    BSTBTreePolicy_Node** head = &pool->pAvailNodes;
    BSTBTreePolicy_Node* next = *head;
    while (next)
    {
        BSTBTreePolicy_Node* doomed = next;
        next = next->pNodes[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_ParentSpaceNode

// @f4 0x14077e8e0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_ParentSpaceNode {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

struct BSTObjectArena_Page {
    Slot cBuffer[512];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    Slot* pCurrAddPos;
    Slot* pCurrHeadPos;
    uint32_t Size;

    void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_Page* blk);
    void BSTObjectArena_dtor_ParentSpaceNode();
};

// src: reasoned name (BlockQueue destructor)
void BSTObjectArena::BSTObjectArena_dtor_ParentSpaceNode() {
    while (Size != 0) {
        ++pCurrHeadPos;
        Slot* end = reinterpret_cast<Slot*>(&pHead->pNext);
        if (pCurrHeadPos >= end) {
            BSTObjectArena_Page* next = *reinterpret_cast<BSTObjectArena_Page**>(end);
            if (pHead == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = next->cBuffer;
            }
            BSTObjectArenaHeapAlloc_Deallocate(pHead);
            pHead = next;
        }
        --Size;
    }
    while (pHead) {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaHeapAlloc_Deallocate(pHead);
        pHead = next;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    while (pAvail) {
        BSTObjectArena_Page* next = pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_ParentSpaceNode

// @f4 0x14077e9e0
namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor {
// Small-array teardown: when it has storage (inline or on the heap) it releases the heap storage and zeroes the size,
// then runs the array base cleanup on the size field.

struct BSTArrayBase
{
	static void BSTArrayBase_dtor(BSTArrayBase* a_base);

	uint32_t iSize;  // 00
};

struct SmallArray
{
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor();

	uint32_t capacity;    // 00 (top bit: data is stored inline)
	uint32_t unk04;       // 04
	void* heapData;       // 08
	BSTArrayBase base;  // 10
};

void SmallArray::BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor()
{
	void* data = (capacity & 0x80000000) ? (void*)&heapData : heapData;
	if (data) {
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		base.iSize = 0;
	}
	BSTArrayBase::BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor

// @f4 0x14077eae0
namespace ns_AStarNode_ParentSpaceNode_TeleportLink_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_ParentSpaceNode_TeleportLink_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AStarNode_ParentSpaceNode_TeleportLink_scalar_deleting_dtor

// @f4 0x14077eb30
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarSearch_ParentSpaceNode_TeleportLink_1_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_scalar_deleting_dtor

// @f4 0x14077eb90
extern "C" void* BSPathfindingTemporary_PathingDoor_vftable;
extern "C" void PathingDoor_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

extern "C" BSPathfindingTemporary* BSPathfindingTemporary_PathingDoor_scalar_deleting_dtor(BSPathfindingTemporary* self, uint32_t flags)
{
    self->vtable = &BSPathfindingTemporary_PathingDoor_vftable;
    _InterlockedDecrement(&self->refCount);
    PathingDoor_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}

// @f4 0x14077ec00
namespace ns_TeleportDoorSearch_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t TeleportDoorSearch_vftable[];
void BSPathingLocation_dtor(void* ptr);
void AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* TeleportDoorSearch_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = TeleportDoorSearch_vftable;
    BSPathingLocation_dtor(reinterpret_cast<uint8_t*>(self) + 368);
    AStarSearch_ParentSpaceNode_TeleportLink_1_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_TeleportDoorSearch_scalar_deleting_dtor

// @f4 0x14077ec90  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_ParentSpaceNode {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_ParentSpaceNode(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t iindex = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (iindex != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + iindex) void*(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_ParentSpaceNode

// @f4 0x14077ed10  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_ParentSpaceNode_TeleportLink_AddNode {
// src: reasoned (a queued item: start plus duration gives its due time)
struct AStarNode_ParentSpaceNode_TeleportLink
{
    float            fCost;    // 0x00
    float            fHeuristic; // 0x04
    uint8_t          unk08[0x40];
    AStarNode_ParentSpaceNode_TeleportLink** ppPrevNode; // 0x48, the link that points at this item
    AStarNode_ParentSpaceNode_TeleportLink*  pNextNode;     // 0x50
};

// src: reasoned (a time-bucketed queue)
struct AStarQueue_ParentSpaceNode_TeleportLink
{
    void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(AStarNode_ParentSpaceNode_TeleportLink* item);

    float           fMaxFitness;        // 0x00
    uint32_t        unk04;
    AStarNode_ParentSpaceNode_TeleportLink* Buckets[20]; // 0x08
};

// Inserts the item into its time bucket, keeping each bucket sorted by due time.
void AStarQueue_ParentSpaceNode_TeleportLink::AStarQueue_ParentSpaceNode_TeleportLink_AddNode(AStarNode_ParentSpaceNode_TeleportLink* apNode)
{
    float due = apNode->fHeuristic + apNode->fCost;
    uint32_t ibucket;
    if (due >= fMaxFitness)
        ibucket = 19;
    else
        ibucket = (uint32_t)(due * 19.0f / fMaxFitness);
    AStarNode_ParentSpaceNode_TeleportLink** link = &Buckets[ibucket];
    while (*link)
    {
        AStarNode_ParentSpaceNode_TeleportLink* current = *link;
        if (current->fHeuristic + current->fCost >= due)
            break;
        link = &current->pNextNode;
    }
    if (*link)
        (*link)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *link;
    apNode->ppPrevNode = link;
    *link = apNode;
}
}   // namespace ns_AStarQueue_ParentSpaceNode_TeleportLink_AddNode

// @f4 0x14077ed90  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode {
struct AStarNode_ParentSpaceNode_TeleportLink {
	uint32_t pad0;
	float fHeuristic;
};

struct CopyConstructNodeHelper_ParentSpaceNode_TeleportLink {
	void* rHeap;
	void* rNodeData;
};

struct Index {
	void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(AStarNode_ParentSpaceNode_TeleportLink* slot);
};

struct Table {
	char pad0[0x10];
	char entries[0x58];
	Index index;

	int AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(void* a, float f, CopyConstructNodeHelper_ParentSpaceNode_TeleportLink* k, AStarNode_ParentSpaceNode_TeleportLink** out);
	AStarNode_ParentSpaceNode_TeleportLink* AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode(void* a, void* b, float c, float d);
};

AStarNode_ParentSpaceNode_TeleportLink* Table::AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode(void* aiKey, void* aNodeData, float afCost, float afHeuristic)
{
	AStarNode_ParentSpaceNode_TeleportLink* pastarNode = 0;
	CopyConstructNodeHelper_ParentSpaceNode_TeleportLink k;
	k.rHeap = entries;
	k.rNodeData = aNodeData;
	switch (AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(aiKey, afCost, &k, &pastarNode)) {
	case ASTAR_CREATED_NEW_NODE:
		pastarNode->fHeuristic = afHeuristic;
		index.AStarQueue_ParentSpaceNode_TeleportLink_AddNode(pastarNode);
		return pastarNode;
	case ASTAR_MUST_SET_LINKDATA:
		return pastarNode;
	case ASTAR_OLD_COST_IS_BETTER:
		return 0;
	}
	return 0;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode

// @f4 0x14077ee10  bspathfinding/astarsearch.h:312
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch {
void AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(void* a, void* b, void* c, float start, float end);

// Reasoned: AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2 starting from 0.
void AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch(void* a, void* aiKey, void* aNodeData, float afHeuristic)
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(a, aiKey, aNodeData, 0.0f, afHeuristic);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch

// @f4 0x14077ee30  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2 {
// addr: 0x14077ee30
// src: PC_PDB_2019 0x14077ee30
// src: reasoned layout
// AStarSearch<ParentSpaceNode,TeleportLink,1>::AddStartNode

struct AStarNode {
    float fCost;
    float fHeuristic;
};

struct CopyConstructNodeHelper {
    void* rHeap;
    const void* rNodeData;
};

struct AStarSearch_ParentSpaceNode_TeleportLink_1 {
    char pad0[0x10];
    char kNodeHeap[0x58];
    char kQueue[0xb8];
    AStarNode* pStartAStarNode;
};

enum CREATE_ASTARNODE_RESULT { CAR_CREATED = 0, CAR_FAILED = 2 };

extern "C" CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(AStarSearch_ParentSpaceNode_TeleportLink_1*, unsigned long long, float, const CopyConstructNodeHelper&, AStarNode*&);
extern "C" void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(void*, AStarNode*);

AStarNode* AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(AStarSearch_ParentSpaceNode_TeleportLink_1* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode* pNode = 0;
    CopyConstructNodeHelper kHelper;
    kHelper.rHeap = self->kNodeHeap;
    kHelper.rNodeData = aNodeData;
    AStarNode* pResult;
    switch (AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(self, aiKey, afCost, kHelper, pNode)) {
    case CAR_CREATED:
        pNode->fHeuristic = afHeuristic;
        AStarQueue_ParentSpaceNode_TeleportLink_AddNode(self->kQueue, pNode);
        pResult = pNode;
        break;
    case ASTAR_MUST_SET_LINKDATA:
        pResult = pNode;
        break;
    case ASTAR_OLD_COST_IS_BETTER:
        pResult = 0;
        break;
    default:
        pResult = 0;
        break;
    }
    if (!self->pStartAStarNode) {
        self->pStartAStarNode = pResult;
    }
    return pResult;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2

// @f4 0x14077eec0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ParentSpaceNode {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_AddUninitialized_ParentSpaceNode(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_ParentSpaceNode

// @f4 0x14077ef00  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t pNode;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct BSTBTreePolicy_Node
{
    Record Entries[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(Dest* object, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->Entries[auiIndex], 16);
    object->pNode = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode

// @f4 0x14077ef50  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch_2 {
// src: PC_PDB_2019 0x14077ef50



template <class Data, class Link>
class AStarNode
{
public:
    AStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }

    float fCost;                  // +0x00
    float fHeuristic;             // +0x04
    Data NodeData;                // +0x08
    Link ParentLink;              // +0x20
    unsigned __int64 iKey;        // +0x38
    AStarNode* pParentAStarNode;  // +0x40
    AStarNode** ppPrevNode;       // +0x48
    AStarNode* pNextNode;         // +0x50
};


// Fixed-size arena of preallocated nodes.
template <class Item, class Alloc, unsigned int BlockSize>
class BSTObjectArena : public Alloc
{
public:
    struct Page;

    Item* Allocate();

    Page* pHead;           // +0x00
    Page** ppTail;         // +0x08
    Page* pCurr;           // +0x10
    Page* pAvail;          // +0x18
    char* pCurrAddPos;     // +0x20
    char* pCurrHeadPos;    // +0x28
    unsigned int Size;     // +0x30

private:
    void* Reserve();
};

template <class Item, class Alloc, unsigned int BlockSize>
Item* BSTObjectArena<Item, Alloc, BlockSize>::Allocate()
{
    Item* pNew = (Item*)Reserve();
    if (pNew)
    {
        new (pNew) Item;
        return pNew;
    }
    return 0;
}

// The shipped translation unit allocates its A* nodes through this arena.
AStarNode<ParentSpaceNode, TeleportLink>* AllocAStarNode(
    BSTObjectArena<AStarNode<ParentSpaceNode, TeleportLink>, BSTObjectArenaHeapAlloc, 512>& rArena)
{
    return rArena.Allocate();
}
}   // namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch_2

// @f4 0x14077ef90  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch {
struct ParentSpaceNode {
  void *first;
  void *pWorldSpace;
  void *pInteriorCell;
};
struct AStarNode_ParentSpaceNode_TeleportLink {
  void *next;
  void *first;
  void *NodeData_pWorldSpace;
  void *NodeData_pInteriorCell;
  uintptr_t ParentLink_pDoor;
  uintptr_t unknown28;
  uintptr_t unknown30;
  uint64_t  iKey;
  void *pParentAStarNode;
  void *ppPrevNode;
  void *pNextNode;
  AStarNode_ParentSpaceNode_TeleportLink(const ParentSpaceNode &source)
      : next(0), first(source.first), NodeData_pWorldSpace(source.pWorldSpace),
        NodeData_pInteriorCell(source.pInteriorCell), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
extern AStarNode_ParentSpaceNode_TeleportLink *BSTObjectArena_Reserve_ParentSpaceNode(void *owner);
// src: reasoned — initializes a newly allocated node from three source
// pointers.
AStarNode_ParentSpaceNode_TeleportLink *
CreateNodeFromPointerTriple(void *owner, const ParentSpaceNode *arNodeData) {
  AStarNode_ParentSpaceNode_TeleportLink *node = BSTObjectArena_Reserve_ParentSpaceNode(owner);
  return new (node) AStarNode_ParentSpaceNode_TeleportLink(*arNodeData);
}
}   // namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch

// @f4 0x14077efe0  bspathfinding/astarnodeheap.h:93
namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch_2 {
// src: PC_PDB_2019 0x14077efe0



template <class Data, class Link>
class AStarNode
{
public:
    AStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }

    float fCost;                  // +0x00
    float fHeuristic;             // +0x04
    Data NodeData;                // +0x08
    Link ParentLink;              // +0x20
    unsigned __int64 iKey;        // +0x38
    AStarNode* pParentAStarNode;  // +0x40
    AStarNode** ppPrevNode;       // +0x48
    AStarNode* pNextNode;         // +0x50
};


template <class Item, class Alloc, unsigned int BlockSize>
class AStarNodeHeap;

// Fixed-size arena of preallocated objects.
template <class Item, class Alloc, unsigned int BlockSize>
class BSTObjectArena : public Alloc
{
    template <class, class, unsigned int> friend class AStarNodeHeap;

public:
    struct Page;

    Item* Allocate();

    Page* pHead;           // +0x00
    Page** ppTail;         // +0x08
    Page* pCurr;           // +0x10
    Page* pAvail;          // +0x18
    char* pCurrAddPos;     // +0x20
    char* pCurrHeadPos;    // +0x28
    unsigned int Size;     // +0x30

private:
    void* Reserve();
};

template <class Item, class Alloc, unsigned int BlockSize>
Item* BSTObjectArena<Item, Alloc, BlockSize>::Allocate()
{
    Item* pNew = Reserve();
    if (pNew)
        return new (pNew) Item;
    return 0;
}

// The A* search's node pool.
template <class Data, class Link, unsigned int BlockSize>
class AStarNodeHeap
{
public:
    AStarNode<Data, Link>* AllocateNode();

    BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, BlockSize> Arena;   // +0x00
};

template <class Data, class Link, unsigned int BlockSize>
AStarNode<Data, Link>* AStarNodeHeap<Data, Link, BlockSize>::AllocateNode()
{
    AStarNode<Data, Link>* pNew = (AStarNode<Data, Link>*)Arena.Reserve();
    if (pNew)
        return new (pNew) AStarNode<Data, Link>;
    return 0;
}

// The engine reaches both entry points; keeping them used emits their bodies.
AStarNode<ParentSpaceNode, TeleportLink>* AllocFromHeap(AStarNodeHeap<ParentSpaceNode, TeleportLink, 512>& rHeap)
{
    return rHeap.AllocateNode();
}
}   // namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch_2

// @f4 0x14077f020  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath {
extern "C" void AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(void* self);
extern "C" bool AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep(void* self);
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1
{
    uint8_t unk000[0x110];
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    uint8_t unk120[0x8];
    void* SearchTimer_iStartTime;
    void* SearchTimer_iTargetTime;
};

extern "C" void* AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath(AStarSearch_ParentSpaceNode_TeleportLink_1* self)
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(self);
    for (;;)
    {
        if (self->pLastSearchedNode == nullptr)
            break;
        if (self->SearchTimer_iTargetTime != nullptr)
        {
            int64_t diff = BSPrecisionTimer_GetTimer() - (int64_t)self->SearchTimer_iStartTime;
            if (diff > (int64_t)self->SearchTimer_iTargetTime)
                break;
        }
        if (!AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep(self))
            continue;
        return self->pBestNodeSoFar;
    }
    return nullptr;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath

// @f4 0x14077f080  bspathfinding/astarsearch.h:502
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x48];
    void* ppPrevNode;
    AStarNode* pNextNode;
};

struct AStarSearch_ParentSpaceNode_TeleportLink_1 {
    char pad00[0x70];
    AStarNode* SearchQueue_Buckets[20];
    AStarNode* pBestNodeSoFar;
    AStarNode* pLastSearchedNode;
};

void AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(AStarSearch_ParentSpaceNode_TeleportLink_1* self) {
    if (self->pLastSearchedNode) return;
    AStarNode* e = 0;
    AStarNode** p = self->SearchQueue_Buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->pNextNode) {
                (*p)->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            e->ppPrevNode = 0;
            e->pNextNode = 0;
            break;
        }
    }
    self->pLastSearchedNode = e;
    self->pBestNodeSoFar = e;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart

// @f4 0x14077f2c0  bspathfinding/astarsearch.h:237
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1 {
    uint8_t unk000[0x128];
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
};

extern "C" bool AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer(AStarSearch_ParentSpaceNode_TeleportLink_1* self)
{
    if (self->SearchTimer_iTargetTime != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->SearchTimer_iStartTime) > static_cast<int64_t>(self->SearchTimer_iTargetTime)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer

// @f4 0x14077f300  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ParentSpaceNode {
// BSTArray_Clear_ParentSpaceNode: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct BSTArray {
    void BSTArray_Clear_ParentSpaceNode(bool a_freeMemory);

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 10
};

void BSTArray::BSTArray_Clear_ParentSpaceNode(bool abFreeMemory)
{
    if (ExtendedBuffer.Data()) {
        if (abFreeMemory) {
            ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ParentSpaceNode

// @f4 0x14077f340  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Clear {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ParentSpaceNodeArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Clear

// @f4 0x14077f370  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Clear {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TeleportLinkArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Clear

// @f4 0x14077f3a0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_ParentSpaceNode {
struct QueueElem {
    uint64_t payload[11];
};

struct BSTObjectArena_Page {
    QueueElem cBuffer[512];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    QueueElem* pCurrAddPos;
    QueueElem* pCurrHeadPos;
    uint32_t Size;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, BSTObjectArena_Page* page);

inline void BSTObjectArena::ReleaseHeadPage(bool freeMem) {
    BSTObjectArena_Page* next = pHead->pNext;
    if (pHead == pCurr) {
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        ppTail = &pHead;
        pCurr = 0;
    } else {
        pCurrHeadPos = next->cBuffer;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
    } else {
        pHead->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(BSTObjectArena* q, bool abFreeMemory) {
    while (q->Size != 0) {
        ++q->pCurrHeadPos;
        if (q->pCurrHeadPos >= q->pHead->cBuffer + 512) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->Size;
    }
    while (q->pHead != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->pCurr = 0;
    q->pCurrAddPos = 0;
    q->pCurrHeadPos = 0;
    q->ppTail = &q->pHead;
    if (abFreeMemory) {
        while (q->pAvail != 0) {
            BSTObjectArena_Page* pnext = q->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->pAvail);
            q->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ParentSpaceNode

// @f4 0x14077f4d0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_ParentSpaceNode {
extern "C" void BSTObjectArena_RemoveHeadPage_ParentSpaceNode(void* self);

struct BSTObjectArena_ClearFront_ParentSpaceNode_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_ParentSpaceNode(BSTObjectArena_ClearFront_ParentSpaceNode_Struct* self)
{
    uint64_t limit = self->unk00 + 0xB000;
    self->unk28 += 0x58;
    if (self->unk28 >= limit) {
        BSTObjectArena_RemoveHeadPage_ParentSpaceNode(self);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_ClearFront_ParentSpaceNode

// @f4 0x14077f510  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_ParentSpaceNode {
extern void BSTBTreePolicy_ClearNode_ParentSpaceNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_ParentSpaceNode(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_ParentSpaceNode(self, base + 0x8, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_ParentSpaceNode

// @f4 0x14077f570  bspathfinding/astarsearch.h:695
namespace ns_CopyConstructNodeHelper_ParentSpaceNode_TeleportLink_Create {
struct CopyConstructNodeHelper_ParentSpaceNode_TeleportLink
{
    void *rHeap;
    void *rNodeData;
};

struct F4Triple570
{
    void *a00;
    void *a08;
    void *a10;
};

struct AStarNode_ParentSpaceNode_TeleportLink
{
    void *n00;
    void *n08;
    void *NodeData_pWorldSpace;
    void *NodeData_pInteriorCell;
    void *ParentLink_pDoor;
    void *n28;
    void *n30;
    void *iKey;
    void *pParentAStarNode;
    void *ppPrevNode;
    void *pNextNode;
};

void *BSTObjectArena_Reserve_ParentSpaceNode(void *p);

AStarNode_ParentSpaceNode_TeleportLink *CopyConstructNodeHelper_ParentSpaceNode_TeleportLink_Create(CopyConstructNodeHelper_ParentSpaceNode_TeleportLink *self)
{
    F4Triple570 *src = (F4Triple570 *)self->rNodeData;
    AStarNode_ParentSpaceNode_TeleportLink *node = (AStarNode_ParentSpaceNode_TeleportLink *)BSTObjectArena_Reserve_ParentSpaceNode(self->rHeap);
    void *zero = 0;
    if (node != 0)
    {
        node->n00 = zero;
        node->n08 = src->a00;
        node->NodeData_pWorldSpace = src->a08;
        void *t = src->a10;
        node->iKey = zero;
        node->pParentAStarNode = zero;
        node->ppPrevNode = zero;
        node->pNextNode = zero;
        node->NodeData_pInteriorCell = t;
    }
    else
    {
        node = (AStarNode_ParentSpaceNode_TeleportLink *)zero;
    }
    return node;
}
}   // namespace ns_CopyConstructNodeHelper_ParentSpaceNode_TeleportLink_Create

// @f4 0x14077f5d0  bspathfinding/astarsearch.h:666
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TeleportNode {
    TeleportNode() : location(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x30];
    void* iKey;  // src: reasoned
    void* pParentAStarNode;  // src: reasoned
    uint64_t ppPrevNode;  // src: reasoned
    uint64_t pNextNode;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TeleportNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_ParentSpaceNode();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class TeleportNodeHelper {
public:
    TeleportNode* Create();

    TeleportNodeArena* arena;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
TeleportNode* TeleportNodeHelper::Create()
{
    void* memory = arena->BSTObjectArena_Reserve_ParentSpaceNode();
    return memory ? new (memory) TeleportNode : 0;
}

// @f4 0x14077f610  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_ParentSpaceNode {
struct Node { char pad00[0x540]; Node* pNodes[85]; unsigned int uiUsedEntries; };   // the members used here

void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_ParentSpaceNode(layout::BSTBTreePolicy_unsigned_int64_AStarNode_ParentSpaceNode* apArg1, Node* apNode, uint8_t abFreeMemory)
{
    layout::BSTBTreePolicy_unsigned_int64_AStarNode_ParentSpaceNode* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        obj->uiAllocatedSize -= 0x54;
    }
    else
    {
        void* value = obj->pAvailNodes;
        apNode->uiUsedEntries = 0;
        apNode->pNodes[0] = reinterpret_cast<Node*>(value);
        obj->pAvailNodes = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_ParentSpaceNode

// @f4 0x14077f690  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_ParentSpaceNode {
// Look up a key in the teleport-door B-tree and return its associated search node.
// src: PDB 1.10.155 - BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode,TeleportLink>*, AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl

struct TeleportSearchNode;

struct BSTBTreePolicy_Node
{
    struct Entry
    {
        unsigned __int64 First;
        TeleportSearchNode* Second;
    };

    Entry Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    unsigned int uiUsedEntries;
};

struct BSTBTreePolicy
{
    void* reserved0;
    BSTBTreePolicy_Node* pRoot;
};

char BSTBTreePolicy_GetAtImpl_ParentSpaceNode(BSTBTreePolicy* pTree, unsigned __int64* arKey, TeleportSearchNode** arValue)
{
    BSTBTreePolicy_Node* pRoot = pTree->pRoot;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (nullptr != pRoot)
    {
        bool found = false;
        for (; 1; ) {
            unsigned long uiUsedEntries = pRoot->uiUsedEntries;
            unsigned long low = 0;
            unsigned int high = uiUsedEntries;
            if (uiUsedEntries != 0)
            {
                unsigned __int64 key = *arKey;
                do
                {
                    unsigned int mid = (high + low) >> 1;
                    if (key <= pRoot->Entries[mid].First)
                        high = mid;
                    else
                        low = mid + 1;
                } while (low < high);

                if (high < uiUsedEntries)
                {
                    if (pRoot->Entries[high].First == key)
                    {
                        *arValue = pRoot->Entries[high].Second;
                        found = true;
                        break;
                    }
                }
            }
            pRoot = pRoot->pNodes[high];
            if (pRoot == nullptr)
                break;
        }
        return found;
    }
    return 0;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_ParentSpaceNode

// @f4 0x14077f790  bspathfinding/astarsearch.h:719
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch(Entry* object, void* aiKey, void* afCost, void* arpRetNode)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper(object, aiKey, afCost, results, arpRetNode);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch

// @f4 0x14077f7c0  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch_2 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch_2(Entry* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    void* constructNodeHelper[2];
    constructNodeHelper[0] = &object->unknown010;
    constructNodeHelper[1] = arNodeData;
    AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(object, aiKey, afCost, constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch_2

// @f4 0x14077f800  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_ParentSpaceNode {
// BSTBTreePolicy_MoveToNode_ParentSpaceNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct BSTBTreePolicy_Node
{
    Slot Entries[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_ParentSpaceNode(BSTBTreePolicy_Node* apDestNode, uint32_t auiDestIndex, const BSTBTreePolicy_Node* apSourceNode, uint32_t auiSourceIndex,
                   uint32_t auiCount)
{
    if (auiCount)
    {
        memcpy_s(&apDestNode->Entries[auiDestIndex], auiCount * sizeof(Slot), &apSourceNode->Entries[auiSourceIndex],
                 auiCount * sizeof(Slot));
        memcpy_s(&apDestNode->values[auiDestIndex], auiCount * sizeof(uint64_t), &apSourceNode->values[auiSourceIndex],
                 auiCount * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_ParentSpaceNode

// @f4 0x14077f8a0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_ParentSpaceNode {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x540];
    BSTBTreePolicy_Node* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint8_t unknown000[4];
    uint32_t uiAllocatedSize;
    uint8_t unknown008[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

extern BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* container, uint32_t size);

BSTBTreePolicy_Node* BSTBTreePolicy_NewNode_ParentSpaceNode(BSTBTreePolicy* container)
{
    BSTBTreePolicy_Node* presult = container->pAvailNodes;
    if (presult != NULL)
    {
        container->pAvailNodes = presult->unknown540;
    }
    else
    {
        BSTBTreePolicy_Node* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->uiAllocatedSize += 0x54;
        presult = allocated;
    }
    presult->unknown540 = NULL;
    presult->uiUsedEntries = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_ParentSpaceNode

// @f4 0x14077fa70  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ParentSpaceNode {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0xb000];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_RemoveHeadPage_ParentSpaceNode(BSTObjectArena* q, bool abFreeMemory) {
    BSTObjectArena_Page* h = q->pHead;
    BSTObjectArena_Page* pnext = h->pNext;
    if (h == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->pHead = pnext;
    } else {
        h->pNext = q->pAvail;
        q->pAvail = q->pHead;
        q->pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ParentSpaceNode

// @f4 0x14077fb20  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_ParentSpaceNode {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0xb000];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_ParentSpaceNode(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0xb000) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0xb008);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x58;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_ParentSpaceNode

// @f4 0x14077fbe0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2 {
struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct BSTBTreePolicy_Node {
    TreeKey Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy_EntryAccum {
    TreeKey Entry;
    BSTBTreePolicy_Node* pNode;
    BSTBTreePolicy_EntryAccum() : pNode(0) {}
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint8_t* rHandler;
    uint32_t uiUniqueKey;
    BSTBTreePolicy_PreviousValueInvokedDetect(uint8_t* where) : rHandler(where), uiUniqueKey(1) {}
};

struct BSTBTreePolicy;
void* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, uint32_t& splitNeeded,
                   BSTBTreePolicy_EntryAccum& split, const TreeKey& key, const uint64_t& value,
                   BSTBTreePolicy_PreviousValueInvokedDetect& position, bool replace);

struct BSTBTreePolicy {
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    BSTBTreePolicy_Node* AllocNode() {
        BSTBTreePolicy_Node* node = pAvailNodes;
        if (node) {
            pAvailNodes = node->pNodes[0];
        } else {
            node = (BSTBTreePolicy_Node*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            uiAllocatedSize += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(BSTBTreePolicy* tree, const TreeKey& arKey, const uint64_t& arValue) {
    if (tree->pRoot == 0) {
        BSTBTreePolicy_Node* first = tree->AllocNode();
        first->uiUsedEntries = 0;
        tree->pRoot = first;
        first->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* oldRoot = tree->pRoot;
    BSTBTreePolicy_EntryAccum split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    BSTBTreePolicy_PreviousValueInvokedDetect position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
    if (splitNeeded) {
        BSTBTreePolicy_Node* newRoot = tree->AllocNode();
        newRoot->uiUsedEntries = 1;
        newRoot->pNodes[0] = oldRoot;
        newRoot->Entries[0] = split.Entry;
        newRoot->pNodes[1] = split.pNode;
        tree->pRoot = newRoot;
    }
    tree->uiActiveEntry += position.uiUniqueKey;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2

// @f4 0x14077fda0  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_ParentSpaceNode {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_ParentSpaceNode(void* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(apNode);
    unsigned int count = auiEnd - auiStart;
    if (count != 0) {
        memmove_s(table->entries + auiStart + 1, count * sizeof(SlotEntry), table->entries + auiStart, count * sizeof(SlotEntry));
        memmove_s(table->refs + auiStart + 1, count * sizeof(void*), table->refs + auiStart, count * sizeof(void*));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_ParentSpaceNode

// @f4 0x14077fe20  bscore/BSTArray.inl:1300
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct BSTArray_ParentSpaceNode
{
    Entry* pBuffer;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Swap(BSTArray_ParentSpaceNode* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->pBuffer[aiIndex1], &object->pBuffer[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Swap

// @f4 0x14077fe60  bscore/BSTArray.inl:1300
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct BSTArray_TeleportLink
{
    Entry* pBuffer;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_TeleportLink_BSTArrayHeapAllocator_Swap(BSTArray_TeleportLink* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->pBuffer[aiIndex1], &object->pBuffer[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Swap

// @f4 0x14077fea0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_ParentSpaceNode_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_ParentSpaceNode_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ParentSpaceNode_24_Swap

// @f4 0x14077fec0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_TeleportLink_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_TeleportLink_24_Swap(void* apItem1, void* apItem2)
{
	char tempBuffer[24];
	BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_TeleportLink_24_Swap

// @f4 0x142a65b90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TeleportDoorSearch[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TeleportDoorSearch()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TeleportDoorSearch, 0);
}

// @f4 0x142bbe270
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportDoorSearch {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportDoorSearch
