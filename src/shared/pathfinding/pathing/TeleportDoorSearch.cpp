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
void BSPathingLocation_ctor(void* apThis);

Object* TeleportDoorSearch_ctor(Object* apThis)
{
	AStarSearch_ParentSpaceNode_TeleportLink_1_ctor(apThis);
	apThis->pVtable = TeleportDoorSearch_vftable;
	BSPathingLocation_ctor(&apThis->k170);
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
    AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(startKey, &StartNode, 0.0f, 1.0f);
    return AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator(apRetPath, &apRetPath->Doors, true);
}
}   // namespace ns_TeleportDoorSearch_BuildNodePath

// @f4 0x14077d090
namespace ns_TeleportDoorSearch_IsGoalNode {
// addr: 0x14077d090
// src: PC_PDB_2019 0x14077d090
// src: reasoned

struct WORLD_MAP_DATA {
    int iUsableWidth;
    int iUsableHeight;
};

// TESWorldSpace::GetWorldMapData
extern "C" WORLD_MAP_DATA* TESWorldSpace_GetWorldMapData(void* apWorldSpace);

struct ParentSpaceNode {
    bool bInterior;
    void* pSpace;
    void* pCell;
};

struct SearchNode {
    void* pVtbl;
    ParentSpaceNode Space;
};

struct TeleportDoorSearch {
    char pad0[0x1a0];
    ParentSpaceNode GoalNode;
    int eRestriction;
};

bool TeleportDoorSearch_IsGoalNode(TeleportDoorSearch* self, const SearchNode* apNode) {
    if (self->eRestriction == 3) {
        WORLD_MAP_DATA* pMap = apNode->Space.pSpace ? TESWorldSpace_GetWorldMapData(apNode->Space.pSpace) : 0;
        if (!apNode->Space.bInterior || !pMap || !pMap->iUsableWidth || !pMap->iUsableHeight) {
            return false;
        }
    } else if (apNode->Space.bInterior != self->GoalNode.bInterior || apNode->Space.pCell != self->GoalNode.pCell || apNode->Space.pSpace != self->GoalNode.pSpace) {
        return false;
    }
    return true;
}
}   // namespace ns_TeleportDoorSearch_IsGoalNode

// @f4 0x14077d200
namespace ns_TeleportDoorSearch_lambda_befa13b2_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TeleportDoorSearch_lambda_befa13b2_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TeleportDoorSearch_lambda_befa13b2_operator_call

// @f4 0x14077d280
namespace ns_TeleportDoorSearch_lambda_00050e13_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TeleportDoorSearch_lambda_00050e13_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TeleportDoorSearch_lambda_00050e13_operator_call

// @f4 0x14077d310
namespace ns_TeleportDoorSearch_lambda_dcfaddf6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TeleportDoorSearch_lambda_dcfaddf6_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_dcfaddf6_operator_call

// @f4 0x14077d330
namespace ns_TeleportDoorSearch_lambda_dcfaddf6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TeleportDoorSearch_lambda_dcfaddf6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_dcfaddf6_helper_func_cdecl

// @f4 0x14077d3c0
namespace ns_TeleportDoorSearch_lambda_2db1b179_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportDoorSearch_lambda_2db1b179_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_2db1b179_operator_call

// @f4 0x14077d410
namespace ns_TeleportDoorSearch_lambda_2db1b179_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportDoorSearch_lambda_2db1b179_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TeleportDoorSearch_lambda_2db1b179_helper_func_cdecl

// @f4 0x14077d490
namespace ns_BSPathfindingTemporary_PathingDoor_ctor {
extern "C" void PathingDoor_ctor(void* self, uint32_t val);
extern "C" void* BSPathfindingTemporary_PathingDoor_vftable;

struct BSPathfindingTemporary {
    void* vtable;
    volatile long refCount;
};

extern "C" BSPathfindingTemporary* BSPathfindingTemporary_PathingDoor_ctor(BSPathfindingTemporary* self, uint32_t* val_ptr)
{
    PathingDoor_ctor(self, *val_ptr);
    self->vtable = &BSPathfindingTemporary_PathingDoor_vftable;
    _InterlockedIncrement(&self->refCount);
    return self;
}
}   // namespace ns_BSPathfindingTemporary_PathingDoor_ctor

// @f4 0x14077d4e0
namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch {
// Fixed-size block pool handing out 0x58-byte list nodes.
struct NodeBlockPool;
void* BSTObjectArena_Reserve_ParentSpaceNode(NodeBlockPool* pool);

struct NodeKey
{
    void* first;
    void* second;
    void* third;
};

struct NodeLinks
{
    NodeLinks() {}
    void* parent;
    void* sibling;
    void* child;
};

struct PooledListNode
{
    PooledListNode(const NodeKey& k) : next(0), key(k), cost(0), estimate(0), owner(0), data(0) {}

    PooledListNode* next;   // 00
    NodeKey key;            // 08
    NodeLinks links;        // 20
    void* cost;             // 38
    void* estimate;         // 40
    void* owner;            // 48
    void* data;             // 50
};


// src: reasoned name; takes a node from the block pool and constructs it in place around the key.
PooledListNode* AllocatePooledListNode(NodeBlockPool* pool, const NodeKey& key)
{
    return new (BSTObjectArena_Reserve_ParentSpaceNode(pool)) PooledListNode(key);
}
}   // namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch

// @f4 0x14077d530
namespace ns_AllocateSufficient_ParentSpaceNode_BSTArrayHeapAllocator {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void AllocateSufficient_ParentSpaceNode_BSTArrayHeapAllocator(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    if ((value1 + static_cast<uint32_t>(arg2)) <= value2) {
        return;
    }
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    BSTArrayBase_SetAllocSize((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(arg2)), 0x18);
    return;
}
}   // namespace ns_AllocateSufficient_ParentSpaceNode_BSTArrayHeapAllocator

// @f4 0x14077d570
namespace ns_AllocateSufficient_TeleportLink_BSTArrayHeapAllocator {
// A heap-allocated array of 0x18-byte entries: the block and its capacity, then
// the element count of BSTArrayBase.
struct UnkEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t newCount, uint32_t itemSize);

// Grows the array when the requested number of extra entries does not fit.
void AllocateSufficient_TeleportLink_BSTArrayHeapAllocator(UnkEntryArray* array, uint32_t extra)
{
    if (array->size + extra > array->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor(array);
        BSTArrayBase_SetAllocSize(array, allocatorFunctor, array->capacity, array->size + extra, 0x18);
    }
}
}   // namespace ns_AllocateSufficient_TeleportLink_BSTArrayHeapAllocator

// @f4 0x14077d5b0
namespace ns_ArrayReverse_ParentSpaceNode_BSTArrayHeapAllocator {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

struct ParentSpaceNode
{
    char pad00[0x18];
};

namespace BSTArrayInternal
{
void SwapElements(void* first, void* second, void* temp, uint32_t itemSize);
}

// src: PC_PDB_2019 0x14077d5b0
template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator>& array, uint32_t start, uint32_t end)
{
    for (uint32_t front = start, back = end; front < back; ++front, --back)
    {
        char temp[sizeof(T)];
        BSTArrayInternal::SwapElements(&array[front], &array[back], temp, sizeof(T));
    }
}

template void ArrayReverse<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& array, uint32_t start, uint32_t end);
}   // namespace ns_ArrayReverse_ParentSpaceNode_BSTArrayHeapAllocator

// @f4 0x14077d610
namespace ns_ArrayReverse_TeleportLink_BSTArrayHeapAllocator {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

struct TeleportLink
{
    char data[0x18];
};

extern "C" void BSTArrayInternal_SwapElements(void* element1, void* element2, void* temp, unsigned int elemSize);

// ArrayReverse<TeleportLink,BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x14077d610
void ArrayReverse_TeleportLink_BSTArrayHeapAllocator(BSTArray<TeleportLink, BSTArrayHeapAllocator>* arArray, unsigned int auiStart, unsigned int auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    unsigned int v4 = auiStart;
    unsigned int v3 = auiEnd;

    do
    {
        char temp[0x18];
        BSTArrayInternal_SwapElements(
            (TeleportLink*)arArray->data + v4++,
            (TeleportLink*)arArray->data + v3--,
            temp,
            0x18u);
    } while (v4 < v3);
}
}   // namespace ns_ArrayReverse_TeleportLink_BSTArrayHeapAllocator

// @f4 0x14077d670
namespace ns_BSTBTreePolicy_ClearEachImpl_ParentSpaceNode {
extern void BSTBTreePolicy_ClearNode_ParentSpaceNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_ParentSpaceNode(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_ParentSpaceNode(self, base + 0x8, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_ParentSpaceNode

// @f4 0x14077d6d0
namespace ns_BSTBTreePolicy_ClearNode_ParentSpaceNode {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct TreeNode
{
	TreeEntry entries[84];
	TreeNode* children[85];   // children[0] doubles as the free-list link
	uint32_t count;
};

struct TreePool
{
	uint32_t unk00;
	uint32_t unk04;
	uint64_t unk08;
	TreeNode* freeList;
};

void BSTObjectArenaHeapAlloc_Deallocate(TreePool* pool, TreeNode* node);

void BSTBTreePolicy_ClearNode_ParentSpaceNode(TreePool* pool, TreeNode** nodePtr, void* context, bool release)
{
	TreeNode* node = *nodePtr;
	if (node)
	{
		uint32_t count = node->count;
		if (count)
		{
			TreeNode** child = node->children;
			do
			{
				BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, child, context, release);
				++child;
			} while (--count);
			BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, child, context, release);
		}
		if (release)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, node);
			pool->unk04 -= 84;
		}
		else
		{
			node->children[0] = pool->freeList;
			node->count = 0;
			pool->freeList = node;
		}
	}
	*nodePtr = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_ParentSpaceNode

// @f4 0x14077d910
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
    void* m0;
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
        Object7* newNode = BSTObjectArena_Reserve_ParentSpaceNode(arpRetNode->m0);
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

// @f4 0x14077da00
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
class TESObjectCELL;
class TESObjectREFR;

// A point in space.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// A worldspace or an interior cell the search passes through.  src: PC_PDB_2019 ParentSpaceNode
struct ParentSpaceNode {
    bool bWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pInteriorCell;
};

// The door that leads from one parent space to the next.  src: PC_PDB_2019 TeleportLink
struct TeleportLink {
    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

// A node of the search.  src: PC_PDB_2019 AStarNode<ParentSpaceNode,TeleportLink>
struct Unknown_Node {
    float fCost;
    float fHeuristic;
    ParentSpaceNode NodeData;
    TeleportLink ParentLink;
    uint64_t iKey;
    Unknown_Node* pParentAStarNode;
    Unknown_Node** ppPrevNode;
    Unknown_Node* pNextNode;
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
    void AStarSearch_GetPathToNode_ParentSpaceNode(const Unknown_Node* apFinalNode, Unknown_NodeArray& arReturnArray, Unknown_LinkArray& arReturnLinkArray);
};

// Walks back from the final node to the start and returns the parent spaces passed through and the doors taken, in
// order from the start.
// src: PC_PDB_2019 0x14077da00
void Unknown_Search::AStarSearch_GetPathToNode_ParentSpaceNode(const Unknown_Node* apFinalNode, Unknown_NodeArray& arReturnArray, Unknown_LinkArray& arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray.Clear();
        arReturnLinkArray.Clear();
        arReturnArray.Reserve(32);
        arReturnLinkArray.Reserve(32);
        const Unknown_Node* node = apFinalNode;
        while (node->pParentAStarNode) {
            arReturnArray.Push(node->NodeData);
            arReturnLinkArray.Push(node->ParentLink);
            node = node->pParentAStarNode;
        }
        BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Add(&arReturnArray, node->NodeData);
        Reverse_ParentSpaceNode_BSTArrayHeapAllocator(arReturnArray);
        Reverse_TeleportLink_BSTArrayHeapAllocator(arReturnLinkArray);
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_ParentSpaceNode

// @f4 0x14077dbe0
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch {
// src: reasoned names from the tree layout and insertion behavior.
struct BTreeEntry
{
    uintptr_t key;
    uintptr_t value;
};

struct BTreeNode
{
    BTreeEntry entries[84];
    BTreeNode* children[85];
    unsigned int count;

    void BSTBTreePolicy_ShiftRight_ParentSpaceNode(unsigned int index, unsigned int count);
    void BSTBTreePolicy_MoveToNode_ParentSpaceNode(unsigned int destination, BTreeNode* source, unsigned int start,
                       unsigned int count);
};

struct BTreeSplit
{
    BTreeEntry entry;
    BTreeNode* right;

    void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(BTreeNode* node, unsigned int index);
};

struct BTreePosition
{
    BTreeNode* node;
    unsigned int index;
};

struct BTree
{
    BTreeNode* BSTBTreePolicy_NewNode_ParentSpaceNode();

    bool InsertIntoNode(BTreeNode* node, unsigned int& splitPending, BTreeSplit& split,
                        const uintptr_t& key, const uintptr_t& value, BTreePosition& position,
                        bool insertOnly);
};

// src: reasoned name from the recursive insert and node split.
bool BTree::InsertIntoNode(BTreeNode* node, unsigned int& splitPending, BTreeSplit& split,
                           const uintptr_t& key, const uintptr_t& value, BTreePosition& position,
                           bool insertOnly)
{
    unsigned int copied = 0;
    const unsigned int count = node->count;
    unsigned int first = 0;
    unsigned int index = count;
    while (first < index)
    {
        const unsigned int middle = (index + first) / 2;
        if (key <= node->entries[middle].key)
            index = middle;
        else
            first = middle + 1;
    }

    if (index < count && node->entries[index].key == key)
    {
        position.index = 0;
        if (!insertOnly)
        {
            node->entries[index].value = value;
            return true;
        }
        return false;
    }

    BTreeSplit promoted;
    promoted.right = 0;
    BTreeNode* child = node->children[index];
    if (child)
    {
        const bool inserted = InsertIntoNode(child, splitPending, promoted, key, value, position,
                                             insertOnly);
        if (splitPending == 0)
            return inserted;
    }
    else
    {
        promoted.entry.key = key;
        promoted.entry.value = value;
        splitPending = 1;
    }

    if (count < 84)
    {
        node->BSTBTreePolicy_ShiftRight_ParentSpaceNode(index, count);
        new (&node->entries[index]) BTreeEntry(promoted.entry);
        node->children[index + 1] = promoted.right;
        node->count = count + 1;
        splitPending = 0;
        return true;
    }

    BTreeNode* right = BSTBTreePolicy_NewNode_ParentSpaceNode();
    if (index < 42)
    {
        split.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(node, 41);
        node->BSTBTreePolicy_ShiftRight_ParentSpaceNode(index, 41);
        new (&node->entries[index]) BTreeEntry(promoted.entry);
        node->children[index + 1] = promoted.right;
        memcpy_s(right->entries, 42 * sizeof(BTreeEntry), &node->entries[42],
                 42 * sizeof(BTreeEntry));
        memcpy_s(&right->children[1], 42 * sizeof(BTreeNode*), &node->children[43],
                 42 * sizeof(BTreeNode*));
    }
    else
    {
        index -= 42;
        if (index != 0)
        {
            split.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(node, 42);
            const unsigned int destination = index - 1;
            right->BSTBTreePolicy_MoveToNode_ParentSpaceNode(0, node, 43, destination);
            new (&right->entries[destination]) BTreeEntry(promoted.entry);
            right->children[destination + 1] = promoted.right;
            copied = index;
        }
        else
        {
            split = promoted;
        }

        if (copied < 42)
            right->BSTBTreePolicy_MoveToNode_ParentSpaceNode(copied, node, copied + 42, 42 - copied);
    }

    node->count = 42;
    right->count = 42;
    right->children[0] = split.right;
    split.right = right;
    return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch

// @f4 0x14077df10
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2 {
// A 0x800-byte pool block: the link to the previous block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct PoolBlock {
    void* first;              // 0x000
    void* second;             // 0x008
    uint8_t pad010[0x530];    // 0x010
    PoolBlock* previous;      // 0x540
    void* third;              // 0x548
    uint8_t pad550[0x298];    // 0x550
    uint32_t state;           // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct Pool {
    uint32_t field00;   // 0x00
    uint32_t field04;   // 0x04
    PoolBlock* block;   // 0x08
    PoolBlock* free;    // 0x10
};

// The three words a stored entry contributes.  src: reasoned name
struct Entry {
    void* first;   // 0x00
    void* second;  // 0x08
    void* third;   // 0x10
};

// The value handed to the block walker together with the number of entries it
// actually inserted.  src: reasoned name
struct AddParams {
    void* value;      // 0x00
    uint32_t count;   // 0x08
};

// Builds the next pool block on demand.  src: reasoned name
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* self, uint32_t size);

// Walks the current block, inserting the entry when it fits.  src: reasoned name
extern "C" bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(Pool* self, PoolBlock* block, int32_t* inserted,
                              Entry* entry, void* a3, void* a4, AddParams* params,
                              bool a6);

// Adds an entry to the pool's current block, starting a new block when the walk
// fills the old one.  src: reasoned name
bool Pool_AddEntry(Pool* self, PoolBlock** apBlock, void* a3, void* a4,
                   void* a5, bool a6)
{
    PoolBlock* current = *apBlock;

    Entry entry;
    entry.third = NULL;
    int32_t inserted = 0;

    AddParams params;
    params.value = a5;
    params.count = 1;

    bool ok = BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(self, current, &inserted, &entry, a3, a4, &params, a6);

    if (inserted != 0) {
        PoolBlock* block;
        if (self->free != NULL) {
            block = self->free;
            self->free = block->previous;
        } else {
            block = (PoolBlock*)BSTObjectArenaHeapAlloc_Allocate(self, 0x800);
            self->field04 += 0x54;
        }

        block->state = 1;
        block->previous = current;
        block->first = entry.first;
        block->second = entry.second;
        block->third = entry.third;
        *apBlock = block;
    }

    self->field00 += params.count;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2

// @f4 0x14077e000
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode {
// A 0x800-byte pool block: the link to the next free block at +0x540 and a
// state word at +0x7e8.  src: reasoned name
struct PoolBlock
{
    uint8_t m_auGap000[0x540];  // 0x000
    PoolBlock* m_pNext;         // 0x540
    uint8_t m_auGap548[0x2a0];  // 0x548
    uint32_t m_uiState;         // 0x7e8
};

// The pool that owns the current block and the free list.  src: reasoned name
struct Pool
{
    uint32_t m_uiField00;  // 0x00
    uint32_t m_uiField04;  // 0x04
    PoolBlock* m_pBlock;   // 0x08
    PoolBlock* m_pFree;    // 0x10
};

extern "C" void* BSTObjectArenaHeapAlloc_Allocate(Pool* self, uint32_t aSize);
extern "C" bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(Pool* self, PoolBlock** apBlock, void* a2, void* a3, void* a4, bool a5);

// Makes sure the pool has a current block (taking one from the free list or
// allocating a fresh one), then runs the block operation.  src: reasoned name
bool Pool_Begin(Pool* self, void* a2, void* a3, void* a4, bool a5)
{
    if (!self->m_pBlock)
    {
        PoolBlock* block = self->m_pFree;
        if (block)
        {
            self->m_pFree = block->m_pNext;
        }
        else
        {
            block = (PoolBlock*)BSTObjectArenaHeapAlloc_Allocate(self, 0x800);
            self->m_uiField04 += 0x54;
        }
        block->m_uiState = 0;
        self->m_pBlock = block;
        block->m_pNext = 0;
    }
    return BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(self, &self->m_pBlock, a2, a3, a4, a5);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode

// @f4 0x14077e0b0
namespace ns_Reverse_ParentSpaceNode_BSTArrayHeapAllocator {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_ParentSpaceNode_BSTArrayHeapAllocator(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        BSTArrayInternal_SwapElements(&object->elements[low], &object->elements[high], &result, sizeof(Element));
    }
}
}   // namespace ns_Reverse_ParentSpaceNode_BSTArrayHeapAllocator

// @f4 0x14077e110
namespace ns_Reverse_TeleportLink_BSTArrayHeapAllocator {
struct Element
{
    uint8_t unknown000[0x18];
};

struct Object
{
    Element* elements;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void BSTArrayInternal_SwapElements(Element* first, Element* second, Element* result, uint32_t size);

void Reverse_TeleportLink_BSTArrayHeapAllocator(Object* object)
{
    uint32_t count = object->count;
    if (count <= 1)
        return;
    Element result;
    uint32_t low = 0;
    uint32_t high = count - 1;
    for (; low < high; ++low, --high)
    {
        BSTArrayInternal_SwapElements(&object->elements[low], &object->elements[high], &result, sizeof(Element));
    }
}
}   // namespace ns_Reverse_TeleportLink_BSTArrayHeapAllocator

// @f4 0x14077e170
namespace ns_BSTBTreePolicy_Search_ParentSpaceNode {
struct BTreeEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BTreeNode
{
    BTreeEntry Entries[84];
    BTreeNode* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x14077e170
bool BTreeNode::Search(const unsigned __int64& arKey, unsigned __int64** out)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BTreeNode* node = this;
    unsigned int count;
    unsigned int low;
    unsigned int high;
    unsigned int middle;
    unsigned __int64 searchKey;

    do
    {
        count = node->uiUsedEntries;
        low = 0;
        high = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                middle = (low + high) >> 1;
                if (searchKey <= node->Entries[middle].First)
                    high = middle;
                else
                    low = middle + 1;
            } while (low < high);

            if (high < count && node->Entries[high].First == searchKey)
            {
                **out = node->Entries[high].Second;
                return true;
            }
        }
        node = node->pNodes[high];
    } while (node != nullptr);

    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_ParentSpaceNode

// @f4 0x14077e210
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
struct AStarSearchTeleport {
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
bool AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator(AStarSearchTeleport* aThis, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    aThis->bIsRunningInTasklet = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(aThis);

    bool bResult = abReturnBestPathIfFailed;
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
            bResult = true;
            goto checkPath;
        }
        break;
    }

    if (bResult)
    {
        pBestNodeSoFar = aThis->pBestNodeSoFar;
        bResult = false;
        goto checkPath;
    }
    goto returnFalse;

checkPath:
    if (pBestNodeSoFar != nullptr && aThis->pLastSearchedNode == nullptr)
        AStarSearch_GetPathToNode_ParentSpaceNode(aThis, pBestNodeSoFar, aReturnArray, aReturnLinkArray);
    return bResult;

returnFalse:
    return false;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_Search_BSTArrayHeapAllocator

// @f4 0x14077e2f0
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_ParentSpaceNode(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch

// @f4 0x14077e390
namespace ns_AStarQueue_ParentSpaceNode_TeleportLink_ctor {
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
}   // namespace ns_AStarQueue_ParentSpaceNode_TeleportLink_ctor

// @f4 0x14077e3c0
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_ctor {
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };
struct ParentSpaceNode;
struct TeleportLink;

class BSTObjectArenaHeapAlloc
{
public:
    void* Allocate(uint32_t size) const;
};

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
    void* timer0;                           // 0x128
    void* timer1;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x150
};

// src: PC_PDB_2019 0x14077e3c0
template <>
AStarSearch<ParentSpaceNode, TeleportLink, 1>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), timer0(0), timer1(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_ctor

// @f4 0x14077e4a0
namespace ns_BSTArray_ctor_ParentSpaceNode {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_ParentSpaceNode(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_ParentSpaceNode

// @f4 0x14077e4d0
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

// @f4 0x14077e530
namespace ns_BSTBTreePolicy_ctor_ParentSpaceNode {
struct Allocated
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Object
{
    uint32_t unknown000;
    uint32_t unknown004;
    void* unknown008;
    void* unknown010;
};

Allocated* BSTObjectArenaHeapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_ParentSpaceNode(Object* object)
{
    object->unknown000 = 0;
    object->unknown008 = nullptr;
    object->unknown010 = nullptr;
    object->unknown004 = 0x54;
    Allocated* allocated = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    allocated->unknown7e8 = 0;
    allocated->unknown540 = 0;
    object->unknown008 = allocated;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_ParentSpaceNode

// @f4 0x14077e580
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

// @f4 0x14077e600
namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_ctor

// @f4 0x14077e740
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_dtor {
struct Object
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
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
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint32_t flags;
    uint32_t unk134;
    void* data;
    uint32_t count;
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

// @f4 0x14077e7d0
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

// @f4 0x14077e820
namespace ns_BSTBTreePolicy_dtor_ParentSpaceNode {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Block
{
    Item items[84];
    Block* links[85];
    uint32_t count;
};

struct Pool
{
    uint32_t used;
    uint32_t capacity;
    Block* current;
    Block* freeBlocks;
};

void BSTBTreePolicy_ClearNode_ParentSpaceNode(Pool* pool, Block** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(Pool* pool, Block* block);

void BSTBTreePolicy_dtor_ParentSpaceNode(Pool* pool)
{
    Block* block = pool->current;
    if (block)
    {
        uint32_t count = block->count;
        if (count)
        {
            uint32_t out;
            Block** link = block->links;
            uint32_t i = count;
            do
            {
                BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode_ParentSpaceNode(pool, link, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, block);
        pool->capacity -= 84;
    }
    pool->current = 0;
    Block** head = &pool->freeBlocks;
    Block* next = *head;
    while (next)
    {
        Block* doomed = next;
        next = next->links[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->used = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_ParentSpaceNode

// @f4 0x14077e8e0
namespace ns_BSTObjectArena_dtor_ParentSpaceNode {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10;
};

struct Block {
    Slot slots[512];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_dtor_ParentSpaceNode();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_dtor_ParentSpaceNode() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_ParentSpaceNode

// @f4 0x14077e9e0
namespace ns_BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor {
// Small-array teardown: when it has storage (inline or on the heap) it releases the heap storage and zeroes the size,
// then runs the array base cleanup on the size field.

struct SmallArrayBase
{
	static void BSTArrayBase_dtor(SmallArrayBase* a_base);

	uint32_t size;  // 00
};

struct SmallArray
{
	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor();

	uint32_t capacity;    // 00 (top bit: data is stored inline)
	uint32_t unk04;       // 04
	void* heapData;       // 08
	SmallArrayBase base;  // 10
};

void SmallArray::BSTSmallArray_AStarNode_ParentSpaceNode_TeleportLink_1_dtor()
{
	void* data = (capacity & 0x80000000) ? (void*)&heapData : heapData;
	if (data) {
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		base.size = 0;
	}
	SmallArrayBase::BSTArrayBase_dtor(&base);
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
namespace ns_BSPathfindingTemporary_PathingDoor_scalar_deleting_dtor {
extern "C" void* BSPathfindingTemporary_PathingDoor_vftable;
extern "C" void PathingDoor_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct BSPathfindingTemporary {
    void* vtable;
    volatile long refCount;
};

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
}   // namespace ns_BSPathfindingTemporary_PathingDoor_scalar_deleting_dtor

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

// @f4 0x14077ec90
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
uint32_t BSTArray_Add_ParentSpaceNode(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ParentSpaceNode

// @f4 0x14077ed10
namespace ns_AStarQueue_ParentSpaceNode_TeleportLink_AddNode {
// src: reasoned (a queued item: start plus duration gives its due time)
struct Item
{
    float            start;    // 0x00
    float            duration; // 0x04
    uint8_t          unk08[0x40];
    Item** prevLink; // 0x48, the link that points at this item
    Item*  next;     // 0x50
};

// src: reasoned (a time-bucketed queue)
struct Queue
{
    void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(Item* item);

    float           span;        // 0x00
    uint32_t        unk04;
    Item* buckets[20]; // 0x08
};

// Inserts the item into its time bucket, keeping each bucket sorted by due time.
void Queue::AStarQueue_ParentSpaceNode_TeleportLink_AddNode(Item* item)
{
    float due = item->duration + item->start;
    uint32_t index;
    if (due >= span)
        index = 19;
    else
        index = (uint32_t)(due * 19.0f / span);
    Item** link = &buckets[index];
    while (*link)
    {
        Item* current = *link;
        if (current->duration + current->start >= due)
            break;
        link = &current->next;
    }
    if (*link)
        (*link)->prevLink = &item->next;
    item->next = *link;
    item->prevLink = link;
    *link = item;
}
}   // namespace ns_AStarQueue_ParentSpaceNode_TeleportLink_AddNode

// @f4 0x14077ed90
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode {
struct Slot {
	uint32_t pad0;
	float value;
};

struct Key {
	void* table;
	void* key;
};

struct Index {
	void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(Slot* slot);
};

struct Table {
	char pad0[0x10];
	char entries[0x58];
	Index index;

	int AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(void* a, float f, Key* k, Slot** out);
	Slot* AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode(void* a, void* b, float c, float d);
};

Slot* Table::AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode(void* a, void* b, float c, float d)
{
	Slot* slot = 0;
	Key k;
	k.table = entries;
	k.key = b;
	switch (AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(a, c, &k, &slot)) {
	case 0:
		slot->value = d;
		index.AStarQueue_ParentSpaceNode_TeleportLink_AddNode(slot);
		return slot;
	case 1:
		return slot;
	case 2:
		return 0;
	}
	return 0;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddNode

// @f4 0x14077ee10
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch {
void AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(void* a, void* b, void* c, float start, float end);

// Reasoned: AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2 starting from 0.
void AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch(void* a, void* b, void* c, float end)
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(a, b, c, 0.0f, end);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch

// @f4 0x14077ee30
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
    void* pHeap;
    const void* pNodeData;
};

struct LocalAStarSearch {
    char pad0[0x10];
    char kNodeHeap[0x58];
    char kQueue[0xb8];
    AStarNode* pStartNode;
};

enum CREATE_ASTARNODE_RESULT { CAR_CREATED = 0, CAR_EXISTING = 1, CAR_FAILED = 2 };

extern "C" CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(LocalAStarSearch*, unsigned long long, float, const CopyConstructNodeHelper&, AStarNode*&);
extern "C" void AStarQueue_ParentSpaceNode_TeleportLink_AddNode(void*, AStarNode*);

AStarNode* AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2(LocalAStarSearch* self, unsigned long long aiKey, const void* aNodeData, float afCost, float afHeuristic)
{
    AStarNode* pNode = 0;
    CopyConstructNodeHelper kHelper;
    kHelper.pHeap = self->kNodeHeap;
    kHelper.pNodeData = aNodeData;
    AStarNode* pResult;
    switch (AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(self, aiKey, afCost, kHelper, pNode)) {
    case CAR_CREATED:
        pNode->fHeuristic = afHeuristic;
        AStarQueue_ParentSpaceNode_TeleportLink_AddNode(self->kQueue, pNode);
        pResult = pNode;
        break;
    case CAR_EXISTING:
        pResult = pNode;
        break;
    case CAR_FAILED:
        pResult = 0;
        break;
    default:
        pResult = 0;
        break;
    }
    if (!self->pStartNode) {
        self->pStartNode = pResult;
    }
    return pResult;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_AddStartNode_TeleportDoorSearch_2

// @f4 0x14077eec0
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

// @f4 0x14077ef00
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct SourceTable
{
    Record unknown000[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode(Dest* object, SourceTable* source, uint32_t index)
{
    memcpy_s(object, 16, &source->unknown000[index], 16);
    object->unknown010 = source->unknown540[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ParentSpaceNode

// @f4 0x14077ef50
namespace ns_BSTObjectArena_Allocate_AStarNode_ParentSpaceNode_TeleportLink_TeleportDoorSearch_2 {
// src: PC_PDB_2019 0x14077ef50

struct ParentSpaceNode
{
    char m_kUnknown[24];
};

struct TeleportLink
{
    char m_kUnknown[24];
};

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

struct BSTObjectArenaHeapAlloc
{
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

// @f4 0x14077ef90
namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch {
struct SourcePointerTriple {
  void *first;
  void *second;
  void *third;
};
struct AllocatedTripleNode {
  void *next;
  void *first;
  void *second;
  void *third;
  uintptr_t unknown20;
  uintptr_t unknown28;
  uintptr_t unknown30;
  void *state38;
  void *state40;
  void *state48;
  void *state50;
  AllocatedTripleNode(const SourcePointerTriple &source)
      : next(0), first(source.first), second(source.second),
        third(source.third), state38(0), state40(0), state48(0), state50(0) {}
};
extern AllocatedTripleNode *BSTObjectArena_Reserve_ParentSpaceNode(void *owner);
// src: reasoned — initializes a newly allocated node from three source
// pointers.
AllocatedTripleNode *
CreateNodeFromPointerTriple(void *owner, const SourcePointerTriple *source) {
  AllocatedTripleNode *node = BSTObjectArena_Reserve_ParentSpaceNode(owner);
  return new (node) AllocatedTripleNode(*source);
}
}   // namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch

// @f4 0x14077efe0
namespace ns_AStarNodeHeap_ParentSpaceNode_TeleportLink_512_AllocateNode_TeleportDoorSearch_2 {
// src: PC_PDB_2019 0x14077efe0

struct ParentSpaceNode
{
    char m_kUnknown[24];
};

struct TeleportLink
{
    char m_kUnknown[24];
};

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

struct BSTObjectArenaHeapAlloc
{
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
    Item* pNew = (Item*)Reserve();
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

// @f4 0x14077f020
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath {
extern "C" void AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(void* self);
extern "C" bool AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep(void* self);
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath_Struct
{
    uint8_t unk000[0x110];
    void* unk110;
    void* unk118;
    uint8_t unk120[0x8];
    void* unk128;
    void* unk130;
};

extern "C" void* AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath(AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath_Struct* self)
{
    AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(self);
    for (;;)
    {
        if (self->unk118 == nullptr)
            break;
        if (self->unk130 != nullptr)
        {
            int64_t diff = BSPrecisionTimer_GetTimer() - (int64_t)self->unk128;
            if (diff > (int64_t)self->unk130)
                break;
        }
        if (!AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStep(self))
            continue;
        return self->unk110;
    }
    return nullptr;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildNodePath

// @f4 0x14077f080
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x48];
    void* prev;
    AStarNode* next;
};

struct LocalAStarSearch {
    char pad00[0x70];
    AStarNode* buckets[20];
    AStarNode* current;
    AStarNode* start;
};

void AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart(LocalAStarSearch* self) {
    if (self->start) return;
    AStarNode* e = 0;
    AStarNode** p = self->buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->next) {
                (*p)->next->prev = p;
                *p = (*p)->next;
            } else {
                *p = 0;
            }
            e->prev = 0;
            e->next = 0;
            break;
        }
    }
    self->start = e;
    self->current = e;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_BuildPathStart

// @f4 0x14077f2c0
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct {
    uint8_t unk000[0x128];
    uint64_t unk128;
    uint64_t unk130;
};

extern "C" bool AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer(AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer_Struct* self)
{
    if (self->unk130 != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->unk128) > static_cast<int64_t>(self->unk130)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_CheckSearchTimer

// @f4 0x14077f300
namespace ns_BSTArray_Clear_ParentSpaceNode {
// BSTArray_Clear_ParentSpaceNode: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray {
    void BSTArray_Clear_ParentSpaceNode(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_Clear_ParentSpaceNode(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ParentSpaceNode

// @f4 0x14077f340
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Clear {
struct ParentSpaceNode;  // ParentSpaceNode

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void ParentSpaceNodeArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Clear

// @f4 0x14077f370
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Clear {
struct TeleportLink;  // TeleportLink

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TeleportLinkArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Clear

// @f4 0x14077f3a0
namespace ns_BSTObjectArena_Clear_ParentSpaceNode {
struct QueueElem {
    uint64_t payload[11];
};

struct QueuePage {
    QueueElem items[512];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool freeAll) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 512) {
            q->ReleaseHeadPage(freeAll);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(freeAll);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (freeAll) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ParentSpaceNode

// @f4 0x14077f4d0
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

// @f4 0x14077f510
namespace ns_BSTBTreePolicy_ClearImpl_ParentSpaceNode {
extern void BSTBTreePolicy_ClearNode_ParentSpaceNode(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_ParentSpaceNode(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_ParentSpaceNode(self, base + 0x8, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_ParentSpaceNode

// @f4 0x14077f570
namespace ns_CopyConstructNodeHelper_ParentSpaceNode_TeleportLink_Create {
struct F4Pair570
{
    void *first;
    void *second;
};

struct F4Triple570
{
    void *a00;
    void *a08;
    void *a10;
};

struct F4Node570
{
    void *n00;
    void *n08;
    void *n10;
    void *n18;
    void *n20;
    void *n28;
    void *n30;
    void *n38;
    void *n40;
    void *n48;
    void *n50;
};

void *BSTObjectArena_Reserve_ParentSpaceNode(void *p);

F4Node570 *CopyConstructNodeHelper_ParentSpaceNode_TeleportLink_Create(F4Pair570 *self)
{
    F4Triple570 *src = (F4Triple570 *)self->second;
    F4Node570 *node = (F4Node570 *)BSTObjectArena_Reserve_ParentSpaceNode(self->first);
    void *zero = 0;
    if (node != 0)
    {
        node->n00 = zero;
        node->n08 = src->a00;
        node->n10 = src->a08;
        void *t = src->a10;
        node->n38 = zero;
        node->n40 = zero;
        node->n48 = zero;
        node->n50 = zero;
        node->n18 = t;
    }
    else
    {
        node = (F4Node570 *)zero;
    }
    return node;
}
}   // namespace ns_CopyConstructNodeHelper_ParentSpaceNode_TeleportLink_Create

// @f4 0x14077f5d0
namespace ns_DefaultConstructNodeHelper_ParentSpaceNode_TeleportLink_Create {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TeleportNode {
    TeleportNode() : location(0), parent(0), next(0), cost(0), heuristic(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x30];
    void* parent;  // src: reasoned
    void* next;  // src: reasoned
    uint64_t cost;  // src: reasoned
    uint64_t heuristic;  // src: reasoned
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
}   // namespace ns_DefaultConstructNodeHelper_ParentSpaceNode_TeleportLink_Create

// @f4 0x14077f610
namespace ns_BSTBTreePolicy_DeleteNode_ParentSpaceNode {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_ParentSpaceNode(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apArg2 + 0x7e8)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_ParentSpaceNode

// @f4 0x14077f690
namespace ns_BSTBTreePolicy_GetAtImpl_ParentSpaceNode {
// Look up a key in the teleport-door B-tree and return its associated search node.
// src: PDB 1.10.155 - BSTBTreePolicy<unsigned __int64, AStarNode<ParentSpaceNode,TeleportLink>*, AStarSearch<ParentSpaceNode,TeleportLink,1>::MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>::GetAtImpl

struct TeleportSearchNode;

struct TeleportBTreeNode
{
    struct Entry
    {
        unsigned __int64 First;
        TeleportSearchNode* Second;
    };

    Entry Entries[84];
    TeleportBTreeNode* pNodes[85];
    unsigned int uiUsedEntries;
};

struct TeleportBTree
{
    void* reserved0;
    TeleportBTreeNode* pRoot;
};

char BSTBTreePolicy_GetAtImpl_ParentSpaceNode(TeleportBTree* pTree, unsigned __int64* arKey, TeleportSearchNode** arValue)
{
    TeleportBTreeNode* pRoot = pTree->pRoot;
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

// @f4 0x14077f790
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch(Entry* object, void* source, void* count, void* context)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_DefaultConstructNodeHelper(object, source, count, results, context);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch

// @f4 0x14077f7c0
namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch_2 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch_2(Entry* object, void* source, void* count, void* context, void* result)
{
    void* results[2];
    results[0] = &object->unknown010;
    results[1] = context;
    AStarSearch_GetOrCreateAStarNode_ParentSpaceNode_TeleportLink_1_CopyConstructNodeHelper(object, source, count, results, result);
}
}   // namespace ns_AStarSearch_ParentSpaceNode_TeleportLink_1_GetOrCreateAStarNode_TeleportDoorSearch_2

// @f4 0x14077f800
namespace ns_BSTBTreePolicy_MoveToNode_ParentSpaceNode {
// BSTBTreePolicy_MoveToNode_ParentSpaceNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_ParentSpaceNode(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_ParentSpaceNode

// @f4 0x14077f8a0
namespace ns_BSTBTreePolicy_NewNode_ParentSpaceNode {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode_ParentSpaceNode(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace ns_BSTBTreePolicy_NewNode_ParentSpaceNode

// @f4 0x14077fa70
namespace ns_BSTObjectArena_RemoveHeadPage_ParentSpaceNode {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct Block {
    char data[0xb000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
};
void BSTObjectArena_RemoveHeadPage_ParentSpaceNode(Queue* q, bool freeBlk) {
    Block* h = q->head;
    Block* next = h->next;
    if (h == q->tail) {
        q->tailLink = &q->head;
        q->cur = 0;
        q->first = 0;
        q->tail = 0;
    } else {
        q->first = (char*)next;
    }
    if (freeBlk) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->head = next;
    } else {
        h->next = q->freeList;
        q->freeList = q->head;
        q->head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ParentSpaceNode

// @f4 0x14077fb20
namespace ns_BSTObjectArena_Reserve_ParentSpaceNode {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0xb000];
    Block* next;
};
struct Queue {
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_ParentSpaceNode(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0xb000) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaHeapAlloc_Allocate(q, 0xb008);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x58;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_ParentSpaceNode

// @f4 0x14077fbe0
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2 {
struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct TreeNode {
    TreeKey keys[84];
    TreeNode* children[85];
    uint32_t keyCount;
};

struct TreeSplit {
    TreeKey key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaHeapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const TreeKey& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            capacity += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(Tree* tree, const TreeKey& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch(tree, oldRoot, splitNeeded, split, key, value, position, false);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2

// @f4 0x14077fda0
namespace ns_BSTBTreePolicy_ShiftRight_ParentSpaceNode {
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_ParentSpaceNode(void* owner, unsigned int first, unsigned int last)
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

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_ParentSpaceNode

// @f4 0x14077fe20
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_Swap

// @f4 0x14077fe60
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_TeleportLink_BSTArrayHeapAllocator_Swap(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_Swap

// @f4 0x14077fea0
namespace ns_BSTArrayInternal_SwapItems_ParentSpaceNode_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_ParentSpaceNode_24_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_ParentSpaceNode_24_Swap

// @f4 0x14077fec0
namespace ns_BSTArrayInternal_SwapItems_TeleportLink_24_Swap {
void BSTArrayInternal_SwapElements(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void BSTArrayInternal_SwapItems_TeleportLink_24_Swap(void* apA, void* apB)
{
	char acBuffer[24];
	BSTArrayInternal_SwapElements(apA, apB, acBuffer, 24);
}
}   // namespace ns_BSTArrayInternal_SwapItems_TeleportLink_24_Swap

// @f4 0x142a65b90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TeleportDoorSearch {
extern unsigned char EmptyIdentifierSC_TeleportDoorSearch[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TeleportDoorSearch()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TeleportDoorSearch, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TeleportDoorSearch

// @f4 0x142bbe270
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TeleportDoorSearch {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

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
