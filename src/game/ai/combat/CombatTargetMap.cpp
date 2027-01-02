// Functions of game/ai/combat/CombatTargetMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <math.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <type_traits>
#include <cstdint>
#include "shared/ArrayQuickSortFunctor.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingRequestBuilder.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatTargetLocationAngle.h"
#include "shared/ConstructedObject.h"
#include "shared/EntryManager.h"
#include "shared/Factory.h"
#include "shared/FactoryManager.h"
#include "shared/FactoryRegistry.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/LocationPoint.h"
#include "shared/ManagedObject.h"
#include "shared/NullPtr_.h"
#include "shared/ObjectRegistration.h"
#include "shared/OwnedObject.h"
#include "shared/OwnedRef.h"
#include "shared/Params.h"
#include "shared/PathSource.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/Range2_.h"
#include "shared/Range2_b.h"
#include "shared/RefCounted.h"
#include "shared/Registrant.h"
#include "shared/RemovedEntry.h"
#include "shared/Zero_.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/ScatterEntry.h"
#include "BSTArray_inst.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "Actor.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatSharedPathT.h"
#include "shared/IBSTCreator.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathBuilder.h"
#include "BSPointerHandle.h"
#include "shared/CombatPathRequestStandard.h"
#include "types/ScrapHeap.h"
#include "types/CombatTargetArc.h"
#include "types/CombatRayCastPath.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatPathingGoalPolicyLocation.h"
#include "types/CombatPathingGoalPolicyStandard.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "shared/HandleManager.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"
#include "types/CombatNavmeshSearch.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTArray_CombatTargetLocationData.h"
#include "layout/BSTScatterTableKernel_unsigned_int_CombatTargetReservation.h"
#include "layout/CombatMathUtilities_GenericShape.h"
#include "layout/CombatPathingGoalPolicyFindTargetLocation.h"
#include "layout/CombatTargetLocationSearch.h"
#include "layout/NiPointer_CombatTargetLocationSearch.h"
#include "BSTArray.inl"
#include "shared/BSTTuple.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

class CombatTargetReservation;

// @f4 0x141091de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetMap_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatTargetMap_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatTargetMap_lambda_3917b636_operator_call

// @f4 0x141091e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatTargetMap_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatTargetMap_lambda_4b841932_operator_call

// @f4 0x141091ec0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatTargetMap_lambda_b43050f7_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatTargetMap_lambda_b43050f7_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatTargetMap_lambda_b43050f7_operator_call

// @f4 0x141091f30  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatTargetMap_lambda_a0ee68b5_operator_call {
struct ConditionOperand
{
    uint16_t value;
    uint8_t kind;
    uint8_t flags;
};

struct ConditionContext
{
    const ConditionOperand* operand;
};

typedef bool (*CompareOperands)(const ConditionOperand*, const ConditionOperand*);
extern const CompareOperands* const* CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t CombatTargetMap_lambda_a0ee68b5_operator_call(const ConditionContext* context, const ConditionOperand* arShape)
{
    if (!(arShape->flags & 0x80))
    {
        const ConditionOperand* operand = context->operand;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->kind][operand->kind](arShape, operand);
        const bool expected = (arShape->flags & 1) != 0;
        if (result == expected)
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_a0ee68b5_operator_call

// @f4 0x141091fa0  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatTargetMap_lambda_7a4c49ee_operator_call {
typedef bool (*CombatTargetMap_lambda_7a4c49ee_operator_call_Test)(unsigned char* item, unsigned char* other);

extern CombatTargetMap_lambda_7a4c49ee_operator_call_Test** CombatMathUtilities_pCheckIntersectionFunctionArray;

int CombatTargetMap_lambda_7a4c49ee_operator_call(unsigned char** owner, layout::CombatMathUtilities_GenericShape* arShape)
{
    if (arShape->pBuffer[3] & 0x80)
    {
        unsigned char* other = *owner;
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->pBuffer[2]][other[2]](reinterpret_cast<unsigned char*>(arShape), other);
        if (result != (unsigned char)(arShape->pBuffer[3] & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_7a4c49ee_operator_call

// @f4 0x141092000  game/ai/combat/CombatTargetMap.cpp:61
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatTargetLocationAngle_SaveGame(Src* src, Dst* apSaveGameBuffer)
{
    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    float f = src->fAngle;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    f = src->fWidth;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    f = src->fStart;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    f = src->fEnd;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;
}

// @f4 0x1410920d0  game/ai/combat/CombatTargetMap.cpp:71
namespace ns_CombatTargetLocationAngle_LoadGame {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);

void CombatTargetLocationAngle_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x4, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x8, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0xc, 4, 4);
}
}   // namespace ns_CombatTargetLocationAngle_LoadGame

// @f4 0x141092150  game/ai/combat/CombatTargetMap.cpp:84
namespace ns_CombatTargetLocation_dtor {
struct CombatTargetLocation;

struct CombatTargetLocation
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern void* CombatTargetLocation_vftable[];
void CombatTargetMap_UnreserveTarget(unsigned __int64, CombatTargetLocation*);
void CombatObjectBase_dtor(CombatTargetLocation*);

void CombatTargetLocation_dtor(CombatTargetLocation* apThis)
{
	apThis->pVtable = CombatTargetLocation_vftable;
	CombatTargetMap_UnreserveTarget(BSTSingletonSDMBase_pinstanceS_CombatTargetMap, apThis);
	CombatObjectBase_dtor(apThis);
}
}   // namespace ns_CombatTargetLocation_dtor

// @f4 0x1410923d0  game/ai/combat/CombatTargetMap.cpp:136
namespace ns_CombatTargetLocation_LoadGame {
uint64_t BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
void CombatTargetLocationAngle_LoadGame(uint64_t, uint64_t);
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatTargetMap_ReserveTarget_CombatTargetLocation(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

void CombatTargetLocation_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, self + 0x10);
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, self + 0x14);
    CombatTargetLocationAngle_LoadGame(self + 0x18, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x28, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    const uint64_t value5 = BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
    CombatTargetMap_ReserveTarget_CombatTargetLocation(value5, self);
}
}   // namespace ns_CombatTargetLocation_LoadGame

// @f4 0x141092440  game/ai/combat/CombatTargetMap.cpp:41
namespace ns_CombatTargetLocation_GetObjectType {
extern uint32_t CombatTargetLocation_GetClassType_local_static_guard, CombatTargetLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t CombatTargetLocation_GetObjectType() {
    if (!(CombatTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatTargetLocation_GetClassType_local_static_guard |= 1;
        return CombatTargetLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocation");
    }
    return CombatTargetLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocation_GetObjectType

// @f4 0x1410925f0  game/ai/combat/CombatTargetMap.cpp:324
namespace ns_CombatTargetLocationSearch_FindGoal {
class CombatTargetLocationSearchResult;
class ScrapHeap;

// src: RTTI for BSTArrayBase::IAllocatorFunctor
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable;

// src: reasoned from the two navmesh virtual slots
class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t QNavmeshID() const;
};

// src: reasoned from the triangle key calculation
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// src: PC_PDB_2019 0x1410925f0
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// src: reasoned from the path node's location and parent link
struct CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation TriangleLocation;
    NiPoint3 EntryLocation;
    uint32_t uiFlags;
};

// src: reasoned from the navmesh triangle and edge indices
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t usEdge;
};

// src: PC_PDB_2019 0x1411e6a60
template <class Node, class Edge>
struct AStarNode {
    uint64_t uiKey;
    Node Data;
    Edge Link;
    float fCost;
    float fHeuristic;
    const AStarNode* pParentAStarNode;
};

// src: reasoned from the allocator and size subobjects
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
};

// src: reasoned from the search's node arena and map
template <class Node, class Edge, unsigned int Links>
class AStarSearch {
protected:
    typedef AStarNode<Node, Edge> PathNode;

    virtual ~AStarSearch();

    struct NodeArena {
        void* pActiveBlock;
        void* pFreeBlock;
        uint32_t uiBlockCount;
        uint32_t uiFreeCount;
    };

    struct NodeMap {
        void* pRoot;
        void* pFirstLeaf;
        NodeArena BranchArena;
        NodeArena LeafArena;
        uint32_t uiSize;
        uint32_t uiHeight;
    };

    NodeArena SearchNodes;
    NodeMap SearchNodeMap;
    BSTArray<const PathNode*> OpenListArray;
    BSTArray<const PathNode*> ClosedListArray;
    BSTArray<const PathNode*> GoalListArray;
    Node StartNode;
    Node GoalNode;
    const PathNode* pCurrentNode;
    const PathNode* pLastSearchedNode;
    const PathNode* pBestNode;
    const PathNode* pGoalNode;
    uint32_t uiExpandedNodeCount;
    uint32_t uiSearchLimit;
    const PathNode* pStartNode;
    const PathNode* pNextNode;
    BSTArray<Edge> LinkArray;
    float fBestCost;
    float fSearchCost;
};

// src: reasoned from the reference count and request start position
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();
    uint32_t uiRefCount;
    uint32_t uiFlags;
    NiPoint3 Start;
};

// src: PC_PDB_2019 0x1410925f0
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    const PathNode* GetLastSearchedNode() const { return pLastSearchedNode; }

    CombatPathBuilder* pBuilder;
    const CombatPathingRequest* spRequest;
    BSTArray<CombatNavmeshSearchNode> NodeArray;
    BSTArray<BSFastNavmeshEdgeHandle> LinkArray;
    BSTArray<CombatNavmeshSearchNode> WaypointArray;
    const PathNode* pAlternateGoalNode;
    uint32_t eState;
};

// src: reasoned from the cached triangle key and point
struct CombatTargetLocationData {
    uint32_t uiTriangleKey;
    NiPoint3 TargetLocation;
    float Angle_fEnd;
    NiPoint3 Location;
};

// src: reasoned from the polymorphic, reference-counted combat object
class CombatObject {
protected:
    virtual ~CombatObject();
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 0x1410925f0
class CombatTargetLocationSearch : public CombatObject {
public:
    enum STATE { kSearching };

    bool FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation, const CombatNavmeshSearch* apSearch);
    bool ReserveGoalLocation(uint32_t index);

    CombatTargetLocationSearchResult* pTargetLocationSearchResult;
    BSTArray<uint32_t> GoalTriangleKeyArray;
    BSTArray<CombatTargetLocationData> GoalLocationArray;
    uint32_t hActor;
    uint32_t hTarget;
    uint32_t uiTargetID;
    NiPoint3 TargetLocation;
    float fDistance;
    float fActorSize;
    STATE eState;
    uint32_t uiGoalLocationIndex;
    BSSpinLock ResultLock;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                  uint32_t itemSize);
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                  uint32_t capacity, uint32_t index, uint32_t itemSize);

// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : pHeap(nullptr), pData(nullptr), uiCapacity(0) {}
    void Deallocate();

    ScrapHeap* pHeap;
    void* pData;
    uint32_t uiCapacity;
};

// src: PC_PDB_2019 0x141097d80
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

typedef BSTTuple<float, uint32_t> LocationIndexDistance;

// src: reasoned from the distance-sorted scratch array
class LocationDistanceArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    explicit LocationDistanceArray(uint32_t count) {
        BSTArrayBase_ctor(this);
        BSTArrayBase_InitialReserve(this, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), count,
                      sizeof(LocationIndexDistance));
    }

    void Clear() {
        if (pData) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    uint32_t GetSize() const { return size; }

    LocationIndexDistance& operator[](uint32_t index) {
        return static_cast<LocationIndexDistance*>(pData)[index];
    }

    void Insert(uint32_t index, float distance, uint32_t locationIndex) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        const bool inserted = BSTArrayBase_InsertUninitialized(this, functor, pData, uiCapacity, index,
                                             sizeof(LocationIndexDistance));
        // Restore the base dispatch table when the allocator functor leaves scope.
        // The shared functor declaration has a trivial destructor.
        const void* baseVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        memcpy(&functor, &baseVtable, sizeof(baseVtable));
        if (inserted) {
            LocationIndexDistance* slot = static_cast<LocationIndexDistance*>(pData) + index;
            if (slot) {
                new (slot) LocationIndexDistance(distance, locationIndex);
            }
        }
    }
};

// src: PC_PDB_2019 0x141097c60
template <class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return left > right; }
};

// src: PC_PDB_2019 0x141097d80
namespace TupleUtils {
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& left, const BSTTuple<First, Second>& right) const {
        return left.first > right.first;
    }
};
}

// src: PC_PDB_2019 0x141097c60
template <class Array, class Value, class Compare>
inline uint32_t FindFirstGreaterEqualSorted(Array& array, Value& value, Compare& compare, bool* exact = nullptr) {
    const uint32_t count = array.GetSize();
    uint32_t index = UINT32_MAX;
    if (exact)
        *exact = false;
    if (count == 0) {
        index = 0;
    } else {
        int last = static_cast<int>(count) - 1;
        int first = 0;
        while (first <= last && index == UINT32_MAX) {
            const int middle = first + ((last - first) >> 1);
            const Value& element = array[middle];
            if (!compare(value, element)) {
                if (compare(element, value)) {
                    last = middle - 1;
                } else {
                    index = middle;
                    if (exact)
                        *exact = true;
                }
            } else {
                first = middle + 1;
            }
        }
        if (index == UINT32_MAX)
            index = first;
    }
    return index;
}

// src: PC_PDB_2019 0x1410925f0
bool CombatTargetLocationSearch::FindGoal(const BSFastNavmeshTriLocation& arTriangleLocation,
                                          const CombatNavmeshSearch* apSearch) {
    if (eState == ::CombatTargetLocationSearch::NONE) {
        uint32_t triangleKey = (arTriangleLocation.pNavMesh->QNavmeshID() << 16) |
                                     arTriangleLocation.usTriangle;
        bool exact;
        ArrayQuickSortFunctor<uint32_t> compareKeys;
        const uint32_t keyIndex = FindFirstGreaterEqualSorted(GoalTriangleKeyArray, triangleKey, compareKeys, &exact);
        if ((exact ? keyIndex : UINT32_MAX) != UINT32_MAX) {
            const auto* parent = apSearch->GetLastSearchedNode()->pParentAStarNode;
            const NiPoint3& origin = parent ? parent->Data.TriangleLocation.Location : apSearch->spRequest->Start;
            const float originX = origin.x;
            const float originY = origin.y;
            const float originZ = origin.z;

            LocationDistanceArray LocationIndexDistanceArray(GoalLocationArray.GetSize());
            for (uint32_t i = 0; i < GoalLocationArray.GetSize(); ++i) {
                if (GoalLocationArray[i].uiTriangleKey == triangleKey) {
                    const CombatTargetLocationData& location = GoalLocationArray[i];
                    const float dx = location.Location.x - originX;
                    const float dy = location.Location.y - originY;
                    const float dz = location.Location.z - originZ;
                    float distance = dx * dx;
                    distance += dy * dy;
                    distance += dz * dz;
                    LocationIndexDistance entry(distance, i);
                    TupleUtils::FirstObjectSortingFunctor<float, uint32_t> compareDistances;
                    const uint32_t position =
                        FindFirstGreaterEqualSorted(LocationIndexDistanceArray, entry, compareDistances);
                    if (position != UINT32_MAX)
                        LocationIndexDistanceArray.Insert(position, distance, i);
                }
            }

            for (uint32_t index = 0; index < LocationIndexDistanceArray.GetSize(); ++index) {
                if (ReserveGoalLocation(LocationIndexDistanceArray[index].second))
                    break;
            }
            LocationIndexDistanceArray.Clear();
        }
    }
    return eState != ::CombatTargetLocationSearch::NONE;
}
}   // namespace ns_CombatTargetLocationSearch_FindGoal

// @f4 0x141093470  game/ai/combat/CombatTargetMap.cpp:171
namespace ns_CombatTargetLocationSearch_ClearSearchResult {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct CombatTargetLocationSearch {
    uint8_t unk00[0x10];
    uint64_t pTargetLocationSearchResult;
    uint8_t unk18[0x58];
    BSSpinLock ResultLock;
    void ClearSearchResult();
};

void CombatTargetLocationSearch::ClearSearchResult() {
    LockGuard guard(&ResultLock);
    pTargetLocationSearchResult = 0;
}
}   // namespace ns_CombatTargetLocationSearch_ClearSearchResult

// @f4 0x1410934d0  game/ai/combat/CombatTargetMap.cpp:390
namespace ns_CombatTargetLocationSearch_CalculateActorSize {
// The larger of two scaled values of the object: Actor_GetRadius times the constant real_40000000 and the setting at
// fCombatTargetLocationRadiusSizeMult_uValue_str, or Actor_GetWidth times the setting at fCombatTargetLocationWidthSizeMult_uValue_str. Real names unknown.

extern float fCombatTargetLocationRadiusSizeMult_uValue_str;
extern float fCombatTargetLocationWidthSizeMult_uValue_str;

struct Object;
float Actor_GetRadius(Object* object);
float Actor_GetWidth(Object* object);

float CombatTargetLocationSearch_CalculateActorSize(Object* apActor)
{
    float firstScale = fCombatTargetLocationRadiusSizeMult_uValue_str;
    float fradiusSize = Actor_GetRadius(apActor) * 2.0f * firstScale;
    float secondScale = fCombatTargetLocationWidthSizeMult_uValue_str;
    float fwidthSize = Actor_GetWidth(apActor) * secondScale;
    return fradiusSize > fwidthSize ? fradiusSize : fwidthSize;
}
}   // namespace ns_CombatTargetLocationSearch_CalculateActorSize

// @f4 0x1410938e0  game/ai/combat/CombatTargetMap.cpp:435
namespace ns_CombatTargetLocationSearch_LoadGame {
class BGSLoadGameBuffer {
public:
  void LoadDataEndian(void *, unsigned, unsigned);
  unsigned LoadVariableSizedValue();
  bool LoadFormID(unsigned &);
  template <class T> void Read(T &value) { LoadDataEndian(&value, sizeof(T), sizeof(T)); }
  void Read(NiPoint3 &value) { LoadDataEndian(&value, sizeof(value), sizeof(float)); }
};
extern TESForm *TESForm_GetFormByNumericID(unsigned);
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  unsigned refCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class T, class H> class BSPointerHandle {
public:
  unsigned iBits;
  BSPointerHandle() : iBits(0) {}
  BSPointerHandle(unsigned v) : iBits(v) {}
  BSPointerHandle(const BSPointerHandle &v) : iBits(v.iBits) {}
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
};
extern unsigned BSUntypedPointerHandle_21_5_hNull;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class T> __forceinline BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> MakeHandle(T *p) {
  if (p && !(p->refCount & 0x3ff))
    return BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>(BSUntypedPointerHandle_21_5_hNull);
  return BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(p);
}

template <class T>
__forceinline void LoadHandle(BGSLoadGameBuffer *buf, BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &out) {
  unsigned formID = 0;
  buf->LoadFormID(formID);
  T *form = dynamic_cast<T *>(TESForm_GetFormByNumericID(formID));
  out = MakeHandle<T>(form);
}

class CombatObject : public NiRefObject {};
class CombatTargetLocationSearchResult : public CombatObject {};
extern CombatObject *CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer *);
struct CombatTargetLocationAngle {
  float fAngle, fWidth, fStart, fEnd;
  void LoadGame(BGSLoadGameBuffer *b) {
    b->Read(fAngle);
    b->Read(fWidth);
    b->Read(fStart);
    b->Read(fEnd);
  }
};
struct CombatTargetLocationData {
  unsigned uiTriangleKey;
  CombatTargetLocationAngle Angle;
  NiPoint3 Location;
};
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
  bool SetSize(unsigned count) {
    if (!count) {
      if (data)
        size = 0;
    } else if (count != size && count > capacity) {
      bool ok = !capacity ? Allocate(count, sizeof(T)) : Reallocate(count, size, 0, 0, sizeof(T));
      if (!ok)
        return false;
    }
    size = count;
    return true;
  }
};
template <> bool BSTArray<unsigned>::SetSize(unsigned);
class CombatTargetLocationSearch : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *);
  CombatTargetLocationSearchResult *pTargetLocationSearchResult;
  BSTArray<unsigned> GoalTriangleKeyArray;
  BSTArray<CombatTargetLocationData> GoalLocationArray;
  ActorHandle hActor, hTarget;
  unsigned uiTargetID;
  NiPoint3 TargetLocation;
  float fDistance, fActorSize;
  unsigned eState, uiGoalLocationIndex;
  BSSpinLock ResultLock;
};
// src: PC_PDB_2019 0x1410938e0
void CombatTargetLocationSearch::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  pTargetLocationSearchResult =
      static_cast<CombatTargetLocationSearchResult *>(CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer));
  unsigned saveGameArrayCount = apLoadGameBuffer->LoadVariableSizedValue();
  GoalTriangleKeyArray.SetSize(saveGameArrayCount);
  for (unsigned i = 0; i < saveGameArrayCount; ++i)
    apLoadGameBuffer->Read(GoalTriangleKeyArray[i]);
  unsigned locations = apLoadGameBuffer->LoadVariableSizedValue();
  GoalLocationArray.SetSize(locations);
  for (unsigned i = 0; i < locations; ++i) {
    CombatTargetLocationData &goalLocation = GoalLocationArray[i];
    apLoadGameBuffer->Read(goalLocation.uiTriangleKey);
    goalLocation.Angle.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->Read(goalLocation.Location);
  }
  LoadHandle(apLoadGameBuffer, hActor);
  LoadHandle(apLoadGameBuffer, hTarget);
  apLoadGameBuffer->LoadFormID(uiTargetID);
  apLoadGameBuffer->Read(TargetLocation);
  apLoadGameBuffer->Read(fDistance);
  apLoadGameBuffer->Read(fActorSize);
  apLoadGameBuffer->Read(eState);
  apLoadGameBuffer->Read(uiGoalLocationIndex);
}
}   // namespace ns_CombatTargetLocationSearch_LoadGame

// @f4 0x141093be0  game/ai/combat/CombatTargetMap.cpp:42
namespace ns_CombatTargetLocationSearch_GetObjectType {
extern uint32_t CombatTargetLocationSearch_GetClassType_local_static_guard, CombatTargetLocationSearch_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t CombatTargetLocationSearch_GetObjectType() {
    if (!(CombatTargetLocationSearch_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearch_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearch");
    }
    return CombatTargetLocationSearch_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearch_GetObjectType

// @f4 0x141093c20  game/ai/combat/CombatTargetMap.cpp:463
namespace ns_CombatTargetLocationSearchResult_ctor {
// NiRefObject vtable.  src: RTTI (??_7NiRefObject@@6B@)
extern "C" char NiRefObject_vftable[];

// CombatTargetLocationSearchResult vtable.  src: RTTI
extern "C" char CombatTargetLocationSearchResult_vftable[];

// The global live-object counter.  src: reasoned name
extern "C" volatile long NiRefObject_ms_uiObjects;

// The reference-counted argument.  src: PDB 1.10.155 (name)
struct CombatTargetLocationSearch {
    uint8_t m_pad000[8];
    volatile long m_uiRefCount;   // +0x08
    uint8_t m_pad00c[4];
    void* pTargetLocationSearchResult;          // +0x10
};

// The search result.  src: RTTI (CombatTargetLocationSearchResult)
struct CombatTargetLocationSearchResult {
    void* m_pVTable;         // +0x00
    uint32_t m_uiRefCount;     // +0x08
    uint32_t m_pad00c;
    CombatTargetLocationSearch* spTargetLocationSearch;   // +0x10
    uint64_t spTargetLocation;     // +0x18
};

// Constructs the search result.  src: RTTI (CombatTargetLocationSearchResult)
CombatTargetLocationSearchResult* CombatTargetLocationSearchResult_ctor(
    CombatTargetLocationSearchResult* self, CombatTargetLocationSearch* apSearch)
{
    void** pVTable = &self->m_pVTable;
    *pVTable = NiRefObject_vftable;
    self->m_uiRefCount = 0;
    _InterlockedIncrement(&NiRefObject_ms_uiObjects);

    *pVTable = CombatTargetLocationSearchResult_vftable;
    self->spTargetLocationSearch = apSearch;
    if (apSearch)
        _InterlockedIncrement(&apSearch->m_uiRefCount);

    uint64_t* pField18 = &self->spTargetLocation;
    *pField18 = 0;

    self->spTargetLocationSearch->pTargetLocationSearchResult = self;
    return self;
}
}   // namespace ns_CombatTargetLocationSearchResult_ctor

// @f4 0x141093c70  game/ai/combat/CombatTargetMap.cpp:469
namespace ns_CombatTargetLocationSearchResult_dtor {
// Keeps the decrement result in a local, as the engine's DecRefCount does.
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

// Reference-counted object released through virtual slot 1.
class NiRefObject
{
public:
    virtual void Destroy();
    virtual void DeleteThis();

    volatile long refCount;     // 0x08
};

// Smart pointer member: releases its object when destroyed.
template <class T>
struct RefPtr
{
    ~RefPtr() throw()
    {
        T* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }

    T* object;
};

class CombatTargetLocationSearchResult;

// The search the result belongs to: it points back at the result under its lock.
class CombatTargetLocationSearch : public NiRefObject
{
public:
    CombatTargetLocationSearchResult* result;   // 0x10
    char pad18[0x70 - 0x18];
    BSSpinLock lock;                            // 0x70
};

// Base class stand-in; its destructor is CombatObjectBase_dtor.
class Base_CombatObjectBase_dtor
{
public:
    virtual ~Base_CombatObjectBase_dtor() throw();

    void* data08;
};

// src: RTTI (class name)
class CombatTargetLocationSearchResult : public Base_CombatObjectBase_dtor
{
public:
    virtual ~CombatTargetLocationSearchResult() throw();

    RefPtr<CombatTargetLocationSearch> spTargetLocationSearch;     // 0x10
    RefPtr<NiRefObject> spTargetLocation;                       // 0x18
};

// Detaches the result from its search under the search's lock, then releases both references.
CombatTargetLocationSearchResult::~CombatTargetLocationSearchResult() throw()
{
    CombatTargetLocationSearch* owner = spTargetLocationSearch.object;
    BSAutoLock guard(&owner->lock);
    owner->result = 0;
}
}   // namespace ns_CombatTargetLocationSearchResult_dtor

// @f4 0x141093df0  game/ai/combat/CombatTargetMap.cpp:493
namespace ns_CombatTargetLocationSearchResult_SaveGame {
struct CombatTargetLocationSearchResult;

struct CombatTargetLocationSearchResult
{
	char pad00[0x10];
	unsigned __int64 spTargetLocationSearch;
	unsigned __int64 spTargetLocation;
};

void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);

void CombatTargetLocationSearchResult_SaveGame(const CombatTargetLocationSearchResult* apThis, unsigned __int64 apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spTargetLocationSearch);
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, apThis->spTargetLocation);
}
}   // namespace ns_CombatTargetLocationSearchResult_SaveGame

// @f4 0x141093e30  game/ai/combat/CombatTargetMap.cpp:501
namespace ns_CombatTargetLocationSearchResult_LoadGame {
class BGSLoadGameBuffer;
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

class CombatTargetLocationSearch;
class CombatTargetLocation;
struct CombatTargetLocationSearchResult {
    uint8_t unk00[0x10];
    void* spTargetLocationSearch;
    void* spTargetLocation;
};

struct RefCounted {
    volatile long refCount;
};

static inline void AssignRef(void** slot, void* obj)
{
    void* old = *slot;
    if (old == obj) {
        return;
    }
    if (obj != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(obj) + 8)->refCount);
    }
    *slot = obj;
    if (old != nullptr) {
        reinterpret_cast<NiRefObject*>(old)->DecRefCount();
    }
}

extern "C" void CombatTargetLocationSearchResult_LoadGame(CombatTargetLocationSearchResult* self, BGSLoadGameBuffer* apLoadGameBuffer)
{
    void* rbx = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spTargetLocationSearch, rbx);
    void* rsi = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    AssignRef(&self->spTargetLocation, rsi);
}
}   // namespace ns_CombatTargetLocationSearchResult_LoadGame

// @f4 0x141093ec0  game/ai/combat/CombatTargetMap.cpp:43
namespace ns_CombatTargetLocationSearchResult_GetObjectType {
extern uint32_t CombatTargetLocationSearchResult_GetClassType_local_static_guard, CombatTargetLocationSearchResult_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t CombatTargetLocationSearchResult_GetObjectType() {
    if (!(CombatTargetLocationSearchResult_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearchResult_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearchResult");
    }
    return CombatTargetLocationSearchResult_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearchResult_GetObjectType

// @f4 0x141093f00  game/ai/combat/CombatTargetMap.cpp:513
namespace ns_CombatTargetReservation_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The actors that reserved one combat target.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatTargetReservation {
public:
    CombatTargetReservation(uint32_t targetHandle);

    uint32_t uiTargetID;
    BSTArray ArcArray;
};

// src: modding community (Buffout 4 PDB)
CombatTargetReservation::CombatTargetReservation(uint32_t targetHandle) : uiTargetID(targetHandle)
{
}
}   // namespace ns_CombatTargetReservation_ctor

// @f4 0x141094960  game/ai/combat/CombatTargetMap.cpp:674
struct KeyedEntry {
    uint64_t unk00;
    uint64_t unk08;
    void* pTargetLocation;
};

struct KeyedArray {
    KeyedEntry* pBuffer;
    uint64_t unk08;
    uint32_t iSize;
};

void CombatTargetReservationUtilities_ClearReservation_BSTArray(KeyedArray* array, uint32_t index);

struct KeyedList {
    uint64_t unk00;
    KeyedArray ArcArray;
};

// Removes the entry for key; true when the list is then empty.
bool CombatTargetReservation_UnreserveTarget(KeyedList* list, void* key) {
    for (uint32_t i = 0; i < list->ArcArray.iSize; ++i) {
        if (list->ArcArray.pBuffer[i].pTargetLocation == key) {
            CombatTargetReservationUtilities_ClearReservation_BSTArray(&list->ArcArray, i);
            break;
        }
    }
    return list->ArcArray.iSize == 0;
}

// @f4 0x141094be0  game/ai/combat/CombatTargetMap.cpp:717
namespace ns_CombatTargetReservation_GetReservedAngle {

struct CombatTargetLocation  // src: PDB 1.10.155
{
    unsigned char pad[0x10];
    unsigned int uiTargetID;
};

struct CombatTargetArc : CombatTargetLocationAngle  // src: PDB 1.10.155
{
    CombatTargetLocation* pTargetLocation;
};

struct CombatTargetArcArray  // src: PDB 1.10.155 (BSTArray<CombatTargetArc,BSTArrayHeapAllocator>)
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatTargetReservation  // src: PDB 1.10.155
{
    unsigned int uiTargetID;
    CombatTargetArcArray ArcArray;
    char GetReservedAngle(layout::BSPointerHandle_Actor* ahActor, CombatTargetLocationAngle& arAngle);
};

// Returns the angle reserved for the given actor, if any.  // src: PDB 1.10.155
char CombatTargetReservation::GetReservedAngle(layout::BSPointerHandle_Actor* ahActor, CombatTargetLocationAngle& arAngle)
{
    unsigned int iSize = ArcArray.base.size;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        CombatTargetArc* pArc = (CombatTargetArc*)ArcArray.allocator.data + i;
        CombatTargetLocation* pTarget = pArc->pTargetLocation;
        if (pTarget != nullptr && pTarget->uiTargetID == ahActor->iBits)
        {
            CombatTargetLocationAngle angle = *pArc;
            arAngle = angle;
            return true;
        }
    }
    return false;
}
}   // namespace ns_CombatTargetReservation_GetReservedAngle

// @f4 0x141094ee0  game/ai/combat/CombatTargetMap.cpp:773
namespace ns_CombatTargetReservation_GetReservedTargetLocation {
template <uint32_t Bits, uint32_t Offset>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    uint32_t handle;
};

class CombatTargetLocation {
public:
    uint8_t pad0[0x10];
    uint32_t hOwner;
    int32_t uiTargetID;
    uint8_t pad18[0x20];
};

struct CombatTargetArc {
    uint8_t pad0[0x10];
    CombatTargetLocation* location;

    bool IsReservedBy(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
        return location && location->hOwner == ahActor.handle;
    }
};

class CombatTargetReservation {
public:
    uint32_t uiTargetID;
    int32_t pad04;
    BSTArray<CombatTargetArc, BSTArrayHeapAllocator> ArcArray;

    CombatTargetLocation* GetReservedTargetLocation(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};

// src: PC_PDB_2019 0x141094ee0
CombatTargetLocation* CombatTargetReservation::GetReservedTargetLocation(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    uint32_t foundIndex = 0xFFFFFFFFu;
    for (unsigned int i = 0; i < ArcArray.size && 0xFFFFFFFFu == foundIndex; ++i) {
        CombatTargetArc* arcs = static_cast<CombatTargetArc*>(ArcArray.data);
        if (arcs[i].IsReservedBy(ahActor)) {
            foundIndex = i;
        }
    }
    return foundIndex < 0xFFFFFFFFu ? static_cast<CombatTargetArc*>(ArcArray.data)[foundIndex].location : nullptr;
}
}   // namespace ns_CombatTargetReservation_GetReservedTargetLocation

// @f4 0x1410952d0  game/ai/combat/CombatTargetMap.cpp:879
namespace ns_CombatTargetMap_ctor {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern char BSTScatterTableKernel_deadbeef_CombatTargetReservation[];

// BSSpinLock constructed out of line (BSReadWriteLock_ctor).
struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock
{
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

#pragma pack(push, 1)
struct CombatTargetMap
{
    CombatTargetMap* CombatTargetMap_ctor();

    char pad00[0x14];
    uint64_t a14;           // 0x14
    uint32_t ReservationMap_uiLastFree;           // 0x1c
    const void* ReservationMap_pTerminator;      // 0x20
    char pad28[8];
    uint64_t ReservationMap_pTable;           // 0x30
    BSSpinLock_BSReadWriteLock_ctor Lock;  // 0x38
};
#pragma pack(pop)

CombatTargetMap* CombatTargetMap::CombatTargetMap_ctor()
{
    BSTSingletonSDMBase_pinstanceS_CombatTargetMap = this;
    a14 = 0;
    ReservationMap_uiLastFree = 0;
    ReservationMap_pTerminator = BSTScatterTableKernel_deadbeef_CombatTargetReservation;
    ReservationMap_pTable = 0;
    Lock.BSSpinLock_BSReadWriteLock_ctor::BSSpinLock_BSReadWriteLock_ctor();
    return this;
}
}   // namespace ns_CombatTargetMap_ctor

// @f4 0x141095320  game/ai/combat/CombatTargetMap.cpp:884
namespace ns_CombatTargetMap_dtor {
// src: reasoned layout from this function: the owner (the list at +0x10)
struct CombatTargetMap {
    uint8_t unk00[0x10];
    uint8_t list[8];   // 10
};

void BSTScatterTableBase_KillTable_CombatTargetReservation_BSContainer(void* list, void** removed, void* extra);   // takes from the list
void BSTScatterTableBase_dtor_CombatTargetReservation(void* list);                                // then finishes it
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;                                     // cleared afterwards

// src: the function's name is not known. Runs BSTScatterTableBase_KillTable_CombatTargetReservation_BSContainer (into a local) and BSTScatterTableBase_dtor_CombatTargetReservation on the +0x10 list, then clears
// BSTSingletonSDMBase_pinstanceS_CombatTargetMap.
void CombatTargetMap_dtor(CombatTargetMap* owner)
{
    void* list = owner->list;
    void* removed;
    BSTScatterTableBase_KillTable_CombatTargetReservation_BSContainer(list, &removed, 0);
    BSTScatterTableBase_dtor_CombatTargetReservation(list);
    BSTSingletonSDMBase_pinstanceS_CombatTargetMap = 0;
}
}   // namespace ns_CombatTargetMap_dtor

// @f4 0x141095a70  game/ai/combat/CombatTargetMap.cpp:997
namespace ns_CombatTargetMap_GetReservedAngle {

template <uint32_t Bits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) {
        this->handle = rhs.handle;
    }
};

class CombatTargetReservation {
public:
    bool GetReservedAngle(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& auiCRC, uint32_t auiData, uint32_t auiInit);
}

struct BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr {
    uint32_t Key;
    CombatTargetReservation* Value;
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* pNext;
};

struct BSTHashMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint64_t unk10;
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* pTable;

    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* Find(uint32_t key) const {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!pTable) {
            return 0;
        }
        BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* entry = &pTable[hash & (uiSize - 1)];
        if (!entry || !entry->pNext) {
            return 0;
        }
        do {
            if (entry->Key == key) {
                return entry;
            }
            entry = entry->pNext;
        } while (entry && entry != pTerminator);
        return 0;
    }
};

class CombatTargetMap {
public:
    uint64_t unk00;
    BSTHashMap ReservationMap;
    mutable BSReadWriteLock Lock;

    bool GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const;
};

struct BSAutoReadLock {
    BSReadWriteLock* pLock;
    void Enter(BSReadWriteLock& lock) { pLock = &lock; pLock->LockForRead(); }
    void Leave() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x141095a70
bool CombatTargetMap::GetReservedAngle(unsigned int auiTargetID, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor, CombatTargetLocationAngle& arAngle) const {
    BSAutoReadLock autoLock;
    autoLock.Enter(Lock);

    bool result;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, auiTargetID, 0);
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* found = 0;
    if (ReservationMap.pTable) {
        BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* entry = &ReservationMap.pTable[hash & (ReservationMap.uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == auiTargetID) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != ReservationMap.pTerminator);
        }
    }
    CombatTargetReservation* preservation = 0;
    if (found) {
        preservation = found->Value;
    }
    if (preservation) {
        result = preservation->GetReservedAngle(ahActor, arAngle);
    } else {
        result = false;
    }

    autoLock.Leave();
    return result;
}
}   // namespace ns_CombatTargetMap_GetReservedAngle

// @f4 0x141095ce0  game/ai/combat/CombatTargetMap.cpp:1031
namespace ns_CombatTargetMap_GetReservedTargetLocation {
// addr: 0x141095ce0
// src: public symbol PC_PDB_2019 0x141095ce0
// CombatTargetMap::GetReservedTargetLocation(auiTargetID, ahActor)

class CombatTargetLocation;
class LocalCombatTargetReservation;
class BSReadWriteLock;

template <int ID, int Version>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& other) throw() { iHandle = other.iHandle; }
};

// BSReadWriteLock::LockForRead, UnlockRead, BSCRC32::GenerateCRC
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self) throw();
extern void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t value, uint32_t seed) throw();
// CombatTargetReservation::GetReservedTargetLocation
extern CombatTargetLocation* CombatTargetReservation_GetReservedTargetLocation(const LocalCombatTargetReservation* self, BSPointerHandle<Actor> ahActor) throw();

class BSReadWriteLock
{
public:
    void LockForRead() throw() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() throw() { BSReadWriteLock_UnlockRead(this); }

    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw() { if (lock) lock->UnlockRead(); }
    BSReadWriteLock* lock;
};

struct BSTTuple
{
    uint32_t key;                                   // 0x00
    LocalCombatTargetReservation* value;       // 0x08
};

struct BSTScatterTableEntry : public BSTTuple
{
    BSTScatterTableEntry* pNext;           // 0x10
};

struct BSTScatterTableIterator
{
    BSTScatterTableIterator(BSTScatterTableEntry* e) throw() : entry(e) {}
    bool operator!=(const BSTScatterTableIterator& rhs) const throw() { return entry != rhs.entry; }
    BSTScatterTableEntry* operator->() const throw() { return entry; }
    BSTScatterTableEntry* entry;
};

class CombatTargetMap
{
public:
    BSTScatterTableEntry* FindEntry(unsigned int key, uint32_t hash) const throw()
    {
        if (!ReservationMap_pTable)
            return 0;
        BSTScatterTableEntry* entry = &ReservationMap_pTable[hash & (ReservationMap_uiSize - 1)];
        if (!entry || !entry->pNext)
            return 0;
        do
        {
            if (entry->key == key)
                return entry;
            entry = entry->pNext;
        } while (entry && entry != ReservationMap_pTerminator);
        return 0;
    }

    CombatTargetLocation* CombatTargetMap_GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor) const;

    char pad00[0x14];
    uint32_t ReservationMap_uiSize;                              // 0x14
    char pad18[8];
    BSTScatterTableEntry* ReservationMap_pTerminator;       // 0x20
    char pad28[8];
    BSTScatterTableEntry* ReservationMap_pTable;        // 0x30
    BSReadWriteLock Lock;                 // 0x38
};

CombatTargetLocation* CombatTargetMap::CombatTargetMap_GetReservedTargetLocation(unsigned int auiTargetID, BSPointerHandle<Actor> ahActor) const
{
    BSAutoReadLock guard(const_cast<BSReadWriteLock*>(&Lock));
    uint32_t hash;
    BSCRC32_GenerateCRC_2(hash, auiTargetID, 0);
    BSTScatterTableIterator it(FindEntry(auiTargetID, hash));
    if (it != BSTScatterTableIterator(0) && it->value)
        return CombatTargetReservation_GetReservedTargetLocation(it->value, ahActor);
    return 0;
}
}   // namespace ns_CombatTargetMap_GetReservedTargetLocation

// @f4 0x141096280  game/ai/combat/CombatTargetMap.cpp:1184
namespace ns_CombatPathingGoalPolicyFindTargetLocation_IsGoal {
struct CombatPathingGoalPolicyFindTargetLocation;
struct CombatNavmeshSearchNode;

struct CombatPathingGoalPolicyFindTargetLocation
{
	unsigned __int64 pSearch;
	unsigned __int64 Goal_pNavMesh;
	unsigned short Goal_usTriangle;
	char pad12[0x16];
	unsigned __int64 spTargetLocationSearch;
    unsigned char IsGoal(CombatNavmeshSearchNode* apArg1);
};

struct CombatNavmeshSearchNode
{
	unsigned __int64 pNavMesh;
	unsigned short usTriangle;
};

unsigned char CombatTargetLocationSearch_FindGoal(unsigned __int64, CombatNavmeshSearchNode*, unsigned __int64);

unsigned char CombatPathingGoalPolicyFindTargetLocation::IsGoal(CombatNavmeshSearchNode* arNode)
{
	unsigned __int64 u282 = spTargetLocationSearch;
	if (u282)
	{
	return CombatTargetLocationSearch_FindGoal(u282, arNode, pSearch);
	}
	if (arNode->pNavMesh == Goal_pNavMesh)
	{
	unsigned short u102 = Goal_usTriangle;
	if (arNode->usTriangle == u102)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_IsGoal

// @f4 0x1410962c0  game/ai/combat/CombatTargetMap.cpp:1199
uint8_t CombatPathingGoalPolicyFindTargetLocation_GetGoalLocation(layout::CombatPathingGoalPolicyFindTargetLocation* self, uint64_t arGoalLocation)
{
    layout::CombatTargetLocationSearch* value1 = reinterpret_cast<layout::CombatTargetLocationSearch*>(self->spTargetLocationSearch.m_pObject);
    if (value1 != 0) {
        const uint32_t value2 = value1->uiGoalLocationIndex;
        const uint64_t value3 = reinterpret_cast<uint64_t>(value1->GoalLocationArray.pBuffer);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x14);
        *reinterpret_cast<uint32_t*>(arGoalLocation) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x18);
        *reinterpret_cast<uint32_t*>(arGoalLocation + 0x4) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>((static_cast<uint64_t>(value2) << 5) + value3 + 0x1c);
        *reinterpret_cast<uint32_t*>(arGoalLocation + 0x8) = value8;
        return 1;
    }
    const uint32_t value2 = *reinterpret_cast<uint32_t*>(&self->Goal.Location.x);
    *reinterpret_cast<uint32_t*>(arGoalLocation) = value2;
    const uint32_t value4 = *reinterpret_cast<uint32_t*>(&self->Goal.Location.y);
    *reinterpret_cast<uint32_t*>(arGoalLocation + 0x4) = value4;
    const uint32_t value6 = *reinterpret_cast<uint32_t*>(&self->Goal.Location.z);
    *reinterpret_cast<uint32_t*>(arGoalLocation + 0x8) = value6;
    return 1;
}

// @f4 0x141096310  game/ai/combat/CombatTargetMap.cpp:1214
namespace ns_CombatPathingGoalPolicyFindTargetLocation_SaveGame {
struct CombatPathingGoalPolicyFindTargetLocation {
    char m_pad_0[0x28];
    CombatTargetLocationSearch* spTargetLocationSearch;
    void SaveGame(unsigned __int64 a);
};

extern "C" void CombatObjectT_Save_CombatObject(unsigned __int64, void*);
void CombatPathingGoalPolicyFindTargetLocation::SaveGame(unsigned __int64 apSaveGameBuffer) { CombatObjectT_Save_CombatObject(apSaveGameBuffer, spTargetLocationSearch); }
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_SaveGame

// @f4 0x141096330  game/ai/combat/CombatTargetMap.cpp:1221
namespace ns_CombatPathingGoalPolicyFindTargetLocation_LoadGame {
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

void CombatPathingGoalPolicyFindTargetLocation_LoadGame(layout::CombatPathingGoalPolicyFindTargetLocation* self, uint64_t apLoadGameBuffer)
{
    const uint64_t callResult121 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    CombatTargetLocationSearch* value171 = self->spTargetLocationSearch.m_pObject;
    if (reinterpret_cast<uint64_t>(value171) == callResult121) {
        return;
    } else {
        if (callResult121 != 0) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult121)->value);
        }
        self->spTargetLocationSearch.m_pObject = reinterpret_cast<CombatTargetLocationSearch*>(callResult121);
        if (value171 == 0) {
            return;
        } else {
            const uint32_t atomicValue441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value171)->value));
            if (atomicValue441 != 0) {
                return;
            } else {
                const uint64_t value501 = *reinterpret_cast<const uint64_t*>(value171);
                reinterpret_cast<NiRefObject*>(value171)->DeleteThis();
                return;
            }
        }
    }
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_LoadGame

// @f4 0x1410964f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetMap_lambda_a681f73b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetMap_lambda_a681f73b_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_CombatTargetMap_lambda_a681f73b_operator_call

// @f4 0x141096570  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatTargetMap_lambda_01f09b00_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatTargetMap_lambda_01f09b00_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_CombatTargetMap_lambda_01f09b00_operator_call

// @f4 0x141096600  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_45b89d20_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatTargetMap_lambda_45b89d20_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTargetMap_lambda_45b89d20_operator_call

// @f4 0x141096620  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_45b89d20_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool CombatTargetMap_lambda_45b89d20_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatTargetMap_lambda_45b89d20_helper_func_cdecl

// @f4 0x141096670  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_648ee4cc_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatTargetMap_lambda_648ee4cc_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_CombatTargetMap_lambda_648ee4cc_operator_call

// @f4 0x1410966c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatTargetMap_lambda_648ee4cc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatTargetMap_lambda_648ee4cc_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatTargetMap_lambda_648ee4cc_helper_func_cdecl

// @f4 0x141096730  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatTargetMap_lambda_0151eece_operator_call {
struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct LocalReference {
    uint64_t field00; uint64_t SourceFiles; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) CombatHandlePtr_Actor {
    LocalReference* spObject;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t* handle, LocalReference** reference);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference* reference, const void* points);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, LocalReference* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3(reference, PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096730
int CombatTargetMap_lambda_0151eece_operator_call(Filter* self, const layout::BSPointerHandle_Actor* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = ahPartner->iBits;
    CombatHandlePtr_Actor sppartner;
    sppartner.spObject = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, &sppartner.spObject);

    LocalReference* reference = sppartner.spObject;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_0151eece_operator_call

// @f4 0x141096800  game/ai/combat/CombatSharedPath.inl:260
namespace ns_CombatTargetMap_lambda_ce0e782e_operator_call {
struct LocalReference;
struct Reference;

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

struct ReferenceCopy {
    uint64_t field00; uint64_t SourceFiles; uint64_t unk10; uint64_t unk18;
    NiRefObject handleRef;
};

struct Params {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter {
    Params* params;
};

struct __declspec(align(16)) CombatHandlePtr_Actor {
    ReferenceCopy* spObject;
};
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*,LocalReference**);
float CombatUtilities_CalculateDistanceSquared_NiPoint3(LocalReference*,const void*);

static inline const void* PointsOrNull(const PathSource* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius(const Filter* self, ReferenceCopy* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared_NiPoint3((LocalReference*)(reference), PointsOrNull(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x141096800
int CombatTargetMap_lambda_ce0e782e_operator_call(Filter* self, const layout::BSPointerHandle_Actor* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = ahPartner->iBits;
    CombatHandlePtr_Actor sppartner;
    sppartner.spObject = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&target, (LocalReference**)((Reference**)&sppartner.spObject));

    ReferenceCopy* reference = sppartner.spObject;
    if (!reference || IsBeyondRadius(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return BSContainer::Continue;
}
}   // namespace ns_CombatTargetMap_lambda_ce0e782e_operator_call

// @f4 0x141096960  bscore/BSTArray.inl:665
namespace ns_BSTArray_Add_CombatTargetLocationData {
struct CombatTargetLocationAngle {
    float fAngle;
    float fWidth;
};

struct CombatTargetLocationData {
    unsigned int uiTriangleKey;
    CombatTargetLocationAngle angle;
    uint32_t Angle_fStart;
    uint32_t Angle_fEnd;
    NiPoint3 Location;
};

struct BSTArray_CombatTargetLocationData {
    CombatTargetLocationData* pBuffer;
    uint32_t iAllocSize;
};

struct Array {
    union {
        BSTArrayHeapAllocator allocator;
        BSTArray_CombatTargetLocationData typed;
    };
    BSTArrayBase base;
};

struct AllocatorStorage {
    void* unk00;
    BSTArrayHeapAllocator* allocator;
};

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];

void CombatTargetLocationAngle_ctor(CombatTargetLocationAngle* angle, float first, float second);

// src: PC_PDB_2019 0x141096960
uint32_t BSTArray_Add_CombatTargetLocationData(Array* array, unsigned int aP0, float aP1, float aP2, const NiPoint3* aP3)
{
    AllocatorStorage allocator;
    void* derivedVtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    allocator.allocator = &array->allocator;
    allocator.unk00 = derivedVtable;

    uint32_t iindex = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&allocator),
        (&array->allocator.capacity)[0],
        sizeof(CombatTargetLocationData));

    void* baseVtable = &BSTArrayBase_IAllocatorFunctor_vftable;
    allocator.unk00 = baseVtable;

    if (iindex != (uint32_t)-1) {
        float pointX = aP3->x;
        float pointY = aP3->y;
        float pointZ = aP3->z;
        uint32_t slot = iindex;
        CombatTargetLocationData* item = array->typed.pBuffer + slot;
        if (item != 0) {
            item->uiTriangleKey = aP0;
            CombatTargetLocationAngle_ctor(&item->angle, aP1, aP2);
            (&item->Location.x)[0] = pointX;
            (&item->Location.y)[0] = pointY;
            (&item->Location.z)[0] = pointZ;
        }
    }

    return iindex;
}
}   // namespace ns_BSTArray_Add_CombatTargetLocationData

// @f4 0x141096a70  bscore/BSTArray.inl:641
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Add_float_float {
class BSScrapArrayAllocator;
uint64_t BSTArray_ConstructItems_CombatTargetLocationAngle(uint64_t, uint32_t, uint32_t, float, float);

uint32_t BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Add_float_float(uint64_t self, float aP0, float aP1)
{
    const uint32_t value251 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocatorFunctor1(reinterpret_cast<BSScrapArrayAllocator*>(self));
    const uint32_t iindex = reinterpret_cast<BSTArrayBase*>((self + 0x18))->AddUninitialized(allocatorFunctor1, value251, static_cast<uint32_t>(16));
    if (iindex != 0xffffffffu) {
        BSTArray_ConstructItems_CombatTargetLocationAngle(self, iindex, 1, aP0, aP1);
    }
    return iindex;
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Add_float_float

// @f4 0x141096fa0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_0151eece {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_0151eece(HandleList &list, const ProximityVisitor<0x40> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_0151eece

// @f4 0x1410971b0  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_lambda_ce0e782e {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared_NiPoint3(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared_NiPoint3(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_lambda_ce0e782e(HandleList &list, const ProximityVisitor<0x78> &aFunctor,
                   bool abRemoveFast) {
  VisitAction action = Continue;
  HandleIterator curr(list, 0u);
  while (curr != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = aFunctor(*curr.entry, remove);
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        curr = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(curr.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        curr = HandleIterator(list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_ce0e782e

// @f4 0x1410973c0  bscore/BSTScatterTable.h:606
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int, const unsigned int&, BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x141097490  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatTargetMap {
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<float, unsigned int> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141097490
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* ploc = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_CombatTargetMap

// @f4 0x141097680  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatTargetLocationAngle {
// addr: 0x141097680
// src: reasoned layout from PC_PDB_2019 0x141097680, BSTArray ConstructItems of CombatTargetLocationAngle

extern const float DEG_360_CombatTargetMap;

struct CombatTargetLocationAngle
{
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;
};

struct BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator
{
    void* pScrapHeap;
    CombatTargetLocationAngle* pBuffer;
};

void BSTArray_ConstructItems_CombatTargetLocationAngle(BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator* self, unsigned int aiStartIndex, unsigned int aiCount, float aP0, float aP1)
{
    CombatTargetLocationAngle* ploc = self->pBuffer + aiStartIndex;
    if (aiCount == 0)
        return;
    const float fPeriod = DEG_360_CombatTargetMap;
    for (unsigned int i = 0; i != aiCount; ++i, ++ploc)
    {
        if (ploc)
        {
            ploc->fAngle = aP0;
            ploc->fWidth = aP1;
            float r = fmodf(aP0 - aP1 * 0.5f, fPeriod);
            if (!(r >= 0.0f))
                r += fPeriod;
            ploc->fStart = r;
            r = fmodf(aP1 * 0.5f + aP0, fPeriod);
            if (!(r >= 0.0f))
                r += fPeriod;
            ploc->fEnd = r;
        }
    }
}
}   // namespace ns_BSTArray_ConstructItems_CombatTargetLocationAngle

// @f4 0x141097780  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap {
class CombatTargetArc
{
public:
    void* pTarget;
    float fData[4];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x141097780
template <>
template <>
bool BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::CopyTo<CombatTargetArc, BSScrapArrayAllocator>(BSTArray<CombatTargetArc, BSScrapArrayAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatTargetArc)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap

// @f4 0x1410978e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap_2 {

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1410978e0
template <>
template <>
bool BSTArray<CombatTargetArc, BSScrapArrayAllocator>::CopyTo<CombatTargetArc, BSTArrayHeapAllocator>(BSTArray<CombatTargetArc, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatTargetArc)))
        {
            uint32_t uiIndex = 0;
            const uint32_t originalSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatTargetArc_BSScrapArrayAllocator_CombatTargetMap_2

// @f4 0x141097b30  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_ab4ca9c6 {
struct SearchEntry {
    char field_00[8];
    unsigned short key;
    char field_0a[14];
};

struct SearchKey {
    unsigned short key;
};

struct SearchArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    SearchEntry* entries() { return static_cast<SearchEntry*>(allocator.data); }
};

// Linear search of an array from a start index for the first entry whose key matches; -1 if none.
int Find_lambda_ab4ca9c6(SearchArray* arArray, SearchKey* arValue, unsigned int aiStartIndex)
{
    int found = -1;
    for (unsigned int index = aiStartIndex; index < arArray->base.size && found == -1; ++index) {
        if (arArray->entries()[index].key == arValue->key)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_lambda_ab4ca9c6

// @f4 0x141097b80  bscore/bstarrayalg.h:197
namespace ns_Find_CombatTargetArc {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

// A 32-bit handle to an actor.  src: modding community
class BSPointerHandle_Actor {
public:
    BSPointerHandle_Actor(const BSPointerHandle_Actor& other) : iBits(other.iBits) {}
    bool operator==(const BSPointerHandle_Actor& other) const { return iBits == other.iBits; }

    uint32_t iBits;
};

struct CombatTarget {
    uint8_t unk00[0x10];
    BSPointerHandle_Actor targetHandle;
};

// src: RTTI (template argument)
struct CombatTargetArc {
    uint8_t unk00[0x10];
    CombatTarget* target;
};

struct MatchesTargetFunctor {
    bool operator()(const CombatTargetArc& arc, BSPointerHandle_Actor handle) const {
        return arc.target && arc.target->targetHandle == handle;
    }
};

template <class T, class F, class V>
uint32_t Find(const BSTArray<T>& arArray, const V& arValue, uint32_t aiStartIndex, const F& arFunctor) {
    uint32_t result = static_cast<uint32_t>(-1);
    for (uint32_t i = aiStartIndex; i < arArray.size && result == static_cast<uint32_t>(-1); ++i) {
        if (arFunctor(arArray[i], arValue)) {
            result = i;
        }
    }
    return result;
}

// src: RTTI (Find<CombatTargetArc, lambda, BSTArrayHeapAllocator, BSPointerHandle<Actor>>)
uint32_t Find_CombatTargetArc(const BSTArray<CombatTargetArc>& arArray, const BSPointerHandle_Actor& arValue, uint32_t aiStartIndex,
                       const MatchesTargetFunctor& arFunctor) {
    return Find(arArray, arValue, aiStartIndex, arFunctor);
}
}   // namespace ns_Find_CombatTargetArc

// @f4 0x141097be0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_uint {

// BSTArray<uint32_t, BSTArrayHeapAllocator>
template <>
class BSTArray<uint32_t, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Orders two items for a sort or a sorted search: 1 when a comes after b, -1 when before, else 0.
// src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayQuickSortFunctor {
    int32_t operator()(const T& a, const T& b) const
    {
        if (a > b) {
            return 1;
        }
        if (b > a) {
            return -1;
        }
        return 0;
    }
};

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<uint32_t, ArrayQuickSortFunctor<uint32_t>, BSTArrayHeapAllocator, uint32_t>(BSTArray<uint32_t, BSTArrayHeapAllocator>& array, uint32_t& key, ArrayQuickSortFunctor<uint32_t>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            uint32_t& item = static_cast<uint32_t*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_uint

// @f4 0x141097c60  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor_bool {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141097c60
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef unsigned int SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor_bool

// @f4 0x141097d00  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_CombatTargetMap {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<float, uint32_t>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<float, uint32_t>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<float, uint32_t>, TupleUtils::FirstObjectSortingFunctor<float, uint32_t>, BSScrapArrayAllocator, BSTTuple<float, uint32_t>>(BSTArray<BSTTuple<float, uint32_t>, BSScrapArrayAllocator>& array, BSTTuple<float, uint32_t>& key, TupleUtils::FirstObjectSortingFunctor<float, uint32_t>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<float, uint32_t>& item = static_cast<BSTTuple<float, uint32_t>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_CombatTargetMap

// @f4 0x141097d80  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x141097d80
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

typedef BSTTuple<float, unsigned int> FloatTuple;

template unsigned int FindFirstGreaterEqualSorted<FloatTuple, TupleUtils::FirstObjectSortingFunctor<float, unsigned int>, BSScrapArrayAllocator, FloatTuple>(
    const BSTArray<FloatTuple, BSScrapArrayAllocator>&, const FloatTuple&, const TupleUtils::FirstObjectSortingFunctor<float, unsigned int>&, bool&);
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils_FirstObjectSortingFunctor_BSScrapArrayAllocator_bool

// @f4 0x141097e20  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_7a4c49ee {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_7a4c49ee2d70286ddc6d5994f45b445b_: stops at the first flagged shape whose test result differs from its inverted bit (its type has no name in C++).
struct ShapeTest7a4c49ee2d70286ddc6d5994f45b445b {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (!shape.disabled) {
            return BSContainer::Continue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit == shape.inverted) {
            return BSContainer::Continue;
        }
        return BSContainer::Stop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_7a4c49ee2d70286ddc6d5994f45b445b_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_7a4c49ee(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_7a4c49ee<ShapeTest7a4c49ee2d70286ddc6d5994f45b445b>(ShapeTest7a4c49ee2d70286ddc6d5994f45b445b& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7a4c49ee

// @f4 0x141097ef0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_a0ee68b5 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace CombatMathUtilities {

// A shape the combat code tests against: a type and flags, then the shape data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (0xA0 bytes, type at +2, flags at +3)
struct GenericShape {
    uint8_t pad00[2];
    uint8_t type;
    uint8_t inverted : 1;  // src: reasoned (the test passes when the result differs from this bit)
    uint8_t flagBits : 6;
    uint8_t disabled : 1;  // src: reasoned (skipped shapes have the top bit set)
    uint8_t pad04[0x9C];
};

// Tests one shape against another (one function for each pair of shape types).  src: reasoned
typedef bool (*ShapeTestFunction)(const GenericShape& a, const GenericShape& b);

}

// The shape test functions, indexed by the two shape types.  src: reasoned (a table of tables)
extern CombatMathUtilities::ShapeTestFunction** CombatMathUtilities_pCheckIntersectionFunctionArray;

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

template <class T, class Allocator>
class BSTArray;

// _lambda_a0ee68b5986b4cc3303fca2722f3fbfd_: stops at the first tested shape whose test result equals its inverted bit (its type has no name in C++).
struct ShapeTesta0ee68b5986b4cc3303fca2722f3fbfd {
    const CombatMathUtilities::GenericShape& other;

    BSContainer::ForEachResult operator()(const CombatMathUtilities::GenericShape& shape) const
    {
        if (shape.disabled) {
            return BSContainer::Continue;
        }
        bool hit = CombatMathUtilities_pCheckIntersectionFunctionArray[shape.type][other.type](shape, other);
        if (hit != shape.inverted) {
            return BSContainer::Continue;
        }
        return BSContainer::Stop;
    }
};

// BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320>>
template <>
class BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> > : public BSTSmallArrayHeapAllocator<320> {
public:
    typedef CombatMathUtilities::GenericShape* iterator;

    iterator begin() { return size == 0 ? 0 : static_cast<iterator>(GetData()); }
    iterator end() { return size == 0 ? 0 : static_cast<iterator>(GetData()) + size; }

    // BSTArray<GenericShape, BSTSmallArrayHeapAllocator<320>>::ForEach<_lambda_a0ee68b5986b4cc3303fca2722f3fbfd_>
    // src: modding community (Buffout 4 PDB)
    template <class Functor>
    BSContainer::ForEachResult BSTArray_ForEach_lambda_a0ee68b5(Functor& functor);

    uint32_t size;
};

// Calls functor on each shape until it asks to stop.
template <>
BSContainer::ForEachResult BSTArray<CombatMathUtilities::GenericShape, BSTSmallArrayHeapAllocator<320> >::BSTArray_ForEach_lambda_a0ee68b5<ShapeTesta0ee68b5986b4cc3303fca2722f3fbfd>(ShapeTesta0ee68b5986b4cc3303fca2722f3fbfd& functor)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    iterator it = begin();
    iterator last = end();
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a0ee68b5

// @f4 0x141097fc0  bscore/BSTArray.h:712
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858 {
struct Element
{
    uint8_t unknown000[0x18];
};

class Visitor
{
public:
    uint32_t CombatTargetMap_lambda_cbda6858_operator_call(Element* element);
};

class BSTArray_CombatTargetArc
{
public:
    uint32_t BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858(Visitor* visitor);

    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_CombatTargetArc::BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = iSize == 0 ? 0 : pBuffer;
    Element* end = iSize == 0 ? 0 : pBuffer + iSize;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CombatTargetMap_lambda_cbda6858_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858

// @f4 0x141098070  game/ai/combat/CombatTargetMap.cpp:1044
namespace ns_CombatTargetMap_ForEachTargetArc_lambda_cbda6858 {
// src: PC_PDB_2019 0x141098070

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed);
}

struct BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr {
    unsigned int Key;
    unsigned int pad;
    void* Value;
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* pNext;
};

struct CombatTargetMap {
    char pad00[0x14];
    unsigned int ReservationMap_uiSize;
    char pad18[0x08];
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* ReservationMap_pTerminator;
    char pad28[0x08];
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* ReservationMap_pTable;
    BSReadWriteLock Lock;
};

extern "C" void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858(void* arcs, void const* functor);

struct WLock { BSReadWriteLock* p; };

struct Result { BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* e; bool ok; };
static inline void CallArcs(Result const& r, void const* f) {
    if (r.ok) BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ForEach_lambda_cbda6858((char*)r.e->Value + 8, f);
}

extern "C" void CombatTargetMap_ForEachTargetArc_lambda_cbda6858(CombatTargetMap* self, unsigned int auiTargetID, void const* arFunctor)
{
    WLock lr = { &self->Lock };
    lr.p->LockForRead();
    unsigned int crc;
    BSCRC32::GenerateCRC(crc, auiTargetID, 0);
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* found = 0;
    BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* tbl = self->ReservationMap_pTable;
    if (tbl) {
        BSTScatterTableEntry_unsigned_int_CombatTargetReservation_ptr* e = tbl + ((unsigned __int64)(self->ReservationMap_uiSize - 1) & (unsigned __int64)crc);
        if (e && e->pNext != found) {
            do {
                if (e->Key == auiTargetID) { found = e; break; }
                e = e->pNext;
                if (!e) break;
                if (e == self->ReservationMap_pTerminator) break;
            } while (e);
        }
    }
    Result r = { found, found != 0 };
    CallArcs(r, arFunctor);
    if (lr.p) lr.p->UnlockRead();
}
}   // namespace ns_CombatTargetMap_ForEachTargetArc_lambda_cbda6858

// @f4 0x141098130  bscore/BSTScatterTable.h:342
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int, const unsigned int&, CombatTargetReservation*&) const;

// @f4 0x141098250  game/ai/combat/CombatPathBuilder.h:325
namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation {
class CombatNavmeshSearch
{
public:
    virtual void Unknown00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode();
    virtual void AddStartNodes();
    virtual void AddNode();
    virtual void AddGoalNode();
    virtual void Search();
    virtual bool GetGoalPolicy(uint32_t typeID);
};

extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* typeID, const char* name, void* arg3, void* arg4);

// src: STRING "CombatPathingGoalPolicyFindTargetLocation": hands the class's lazily registered type id to the sink
void WriteCombatPathingGoalPolicyFindTargetLocationType(CombatNavmeshSearch* sink)
{
    uint32_t typeID;
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        typeID = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeID, "CombatPathingGoalPolicyFindTargetLocation", nullptr, nullptr);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = typeID;
    }
    sink->GetGoalPolicy(CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType);
}
}   // namespace ns_CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x1410982c0  bscore/BSTScatterTable.h:962
class CombatTargetReservation;
template void BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::KillTable(void (&)(const unsigned int&, CombatTargetReservation* const&), bool);

// @f4 0x1410984b0  game/ai/combat/CombatObject.h:46
namespace ns_CombatObjectT_Load_CombatObject_CombatTargetLocationSearchResult {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

unsigned __int64 CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager();

void CombatObjectT_Load_CombatObject_CombatTargetLocationSearchResult(void*, Arg1* arpCombatObject)
{
	unsigned __int64 combatObjectSaveLoadManager = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager();
	unsigned __int64 v0 = combatObjectSaveLoadManager;
	arpCombatObject->u0 = v0;
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatTargetLocationSearchResult

// @f4 0x1410984d0  bscore/BSTScatterTable.h:438
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int, const unsigned int&, CombatTargetReservation* const&, BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x141098640  bscore/BSTScatterTable.h:1058
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::SetAtImpl(const unsigned int&, CombatTargetReservation* const&, BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1410986d0  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_uint_ArrayQuickSortFunctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
// SortedFind<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int> in the 2019 PC symbols; placeholder name kept (template: SortedFind<unsigned int,ArrayQuickSortFunctor<unsigned int>,BSTArrayHeapAllocator,unsigned int>)
unsigned int SortedFind_uint_ArrayQuickSortFunctor(const RefArray& arArray, const RefHandle& arValue,
    const ArrayQuickSortFunctor<unsigned int>& arFunctor)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_uint_ArrayQuickSortFunctor

// @f4 0x141098760  bscore/bstarrayalg.inl:381
namespace ns_SortedFind_unsigned_int_BSTArrayHeapAllocator {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RefHandle
{
    uint32_t handle;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const RefHandle& operator[](uint32_t index) const { return ((const RefHandle*)data)[index]; }
};

static inline int CompareHandle(const RefHandle& a, const RefHandle& b)
{
    if (a.handle > b.handle)
        return 1;
    if (b.handle > a.handle)
        return -1;
    return 0;
}

// src: PC_PDB_2019 0x141260df0
// SortedFind<unsigned int,BSTArrayHeapAllocator> in the 2019 PC symbols; placeholder name kept (template: SortedFind<unsigned int,BSTArrayHeapAllocator>)
unsigned int SortedFind_unsigned_int_BSTArrayHeapAllocator(const RefArray& arArray, const RefHandle& arValue)
{
    int high = (int)arArray.size;
    unsigned int foundIndex = 0xFFFFFFFFu;
    bool found = false;
    int low = 0;

    if (high == 0)
    {
        foundIndex = (unsigned int)low;
    }
    else
    {
        --high;
        while (low <= high && foundIndex == 0xFFFFFFFFu)
        {
            int mid = low + ((high - low) >> 1);
            int cmp = CompareHandle(arValue, arArray[(unsigned int)mid]);
            if (cmp < 0)
            {
                high = mid - 1;
            }
            else if (cmp > 0)
            {
                low = mid + 1;
            }
            else
            {
                foundIndex = (unsigned int)mid;
                found = true;
            }
        }
        if (foundIndex == 0xFFFFFFFFu)
        {
            foundIndex = (unsigned int)low;
        }
    }

    return found ? foundIndex : 0xFFFFFFFFu;
}
}   // namespace ns_SortedFind_unsigned_int_BSTArrayHeapAllocator

// @f4 0x1410987f0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_uint_ArrayQuickSortFunctor {
class SortedArray;

extern int32_t FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor(const SortedArray* entries, const uint32_t& entry,
    const ArrayQuickSortFunctor<unsigned int>&);
extern void BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const uint32_t& entry);

int32_t SortedInsert_uint_ArrayQuickSortFunctor(SortedArray* arArray, const uint32_t& arValue, const ArrayQuickSortFunctor<unsigned int>& arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_uint_ArrayQuickSortFunctor(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_uint_ArrayQuickSortFunctor

// @f4 0x1410988d0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_float_uint_FirstObjectSortingFunctor {
int FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils(void* object, void* value);
void BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert(void* object, int index, void* value);

int SortedInsert_float_uint_FirstObjectSortingFunctor(void* arArray, void* arValue)
{
    int index = FindFirstGreaterEqualSorted_BSTTuple_float_uint_TupleUtils(arArray, arValue);
    if (index != -1)
        BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_Insert(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_float_uint_FirstObjectSortingFunctor

// @f4 0x141098920  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_8;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_4;

uint32_t CombatPathT_GetClassType_CombatTargetMap();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(ObjectRegistration* object)
{
    bool inserted;
    uint32_t hash;

    uint32_t id = CombatPathT_GetClassType_CombatTargetMap();
    ObjectRegistration* owner = object;
    uint32_t key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatCoveredPath_4;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x1410989e0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_7;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_4;

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(ObjectRegistration* object)
{
    bool inserted;
    uint32_t hash;

    uint32_t id = CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    ObjectRegistration* owner = object;
    uint32_t key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatSharedPathT_7;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatSharedPathT_CombatPath_4;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x141098aa0  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_4;
extern char AutoRegisterCombatObject_vftable;

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap(ObjectRegistration* object)
{
    bool inserted;
    uint32_t hash;

    uint32_t id = CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    ObjectRegistration* owner = object;
    uint32_t key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatCoveredPath_4;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x141098b60  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
extern char AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_3;
extern char AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric;

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
FactoryRegistry* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(FactoryManager* manager);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(FactoryManager* manager, void* table, uint32_t hash, uint32_t* key,
                   ObjectRegistration** owner, bool* inserted);

// Registers the object with the factory manager, retrying until the registration is accepted.
ObjectRegistration* AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(ObjectRegistration* object)
{
    bool inserted;
    uint32_t hash;

    uint32_t id = CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation();
    ObjectRegistration* owner = object;
    uint32_t key = id;
    object->vtable = &AutoRegisterFactory_vftable_BSTDerivedCreator_CombatPathT_CombatPath_3;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->table, bucket, &key, &owner, &inserted))
    {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_vftable_CombatPathT_CombatPath_CombatPathRequestGeneric;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141098c20  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetLocation_ctor {
struct Manager {
    char field_0000[0x3018];
    void* pTable;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetLocation;
extern char AutoRegisterCombatObject_CombatTargetLocation_vftable;
extern unsigned int CombatTargetLocation_GetClassType_uiclassType;
extern unsigned int CombatTargetLocation_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetLocation_ctor(Registrant* object)
{
    if ((CombatTargetLocation_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetLocation_GetClassType_local_static_guard |= 1;
        CombatTargetLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocation");
    }
    unsigned int handle;
    unsigned int id = CombatTargetLocation_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetLocation;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->pTable, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetLocation_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocation_ctor

// @f4 0x141098d10  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_ctor {
struct Manager {
    char field_0000[0x3018];
    void* pTable;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetLocationSearch;
extern char AutoRegisterCombatObject_CombatTargetLocationSearch_vftable;
extern unsigned int CombatTargetLocationSearch_GetClassType_uiclassType;
extern unsigned int CombatTargetLocationSearch_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetLocationSearch_ctor(Registrant* object)
{
    if ((CombatTargetLocationSearch_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetLocationSearch_GetClassType_local_static_guard |= 1;
        CombatTargetLocationSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearch");
    }
    unsigned int handle;
    unsigned int id = CombatTargetLocationSearch_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetLocationSearch;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->pTable, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetLocationSearch_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_ctor

// @f4 0x141098e00  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor {
struct Manager {
    char field_0000[0x3018];
    void* pTable;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatTargetLocationSearchResult;
extern char AutoRegisterCombatObject_CombatTargetLocationSearchResult_vftable;
extern unsigned int CombatTargetLocationSearchResult_GetClassType_uiclassType;
extern unsigned int CombatTargetLocationSearchResult_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor(Registrant* object)
{
    if ((CombatTargetLocationSearchResult_GetClassType_local_static_guard & 1) == 0) {
        CombatTargetLocationSearchResult_GetClassType_local_static_guard |= 1;
        CombatTargetLocationSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearchResult");
    }
    unsigned int handle;
    unsigned int id = CombatTargetLocationSearchResult_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatTargetLocationSearchResult;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->pTable, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatTargetLocationSearchResult_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearchResult_ctor

// @f4 0x141098ef0  game/ai/combat/combatpathingrequestgeneric.h:98
namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation {
extern int CombatPathingRequestGeneric_GetClassType();
extern void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(void* subobject, int value);
extern void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(void* subobject, int value);
extern void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(void* subobject);

extern char AutoRegisterCombatPathingRequestGeneric_vftable_17;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_18;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_19;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_20;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_21;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_22;

struct MultiBaseObject {
    void* vtable0;
    void* vtable1;
    void* vtable2;
    void* vtable3;
    void* vtable4;
    void* vtable5;
};

// Constructor of an object with several base sub-objects, each with its own vtable.
MultiBaseObject* AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation(MultiBaseObject* object)
{
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(&object->vtable0, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindTargetLocation(&object->vtable1, CombatPathingRequestGeneric_GetClassType());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(&object->vtable2);
    object->vtable0 = &AutoRegisterCombatPathingRequestGeneric_vftable_17;
    object->vtable1 = &AutoRegisterCombatPathingRequestGeneric_vftable_18;
    object->vtable2 = &AutoRegisterCombatPathingRequestGeneric_vftable_19;
    object->vtable3 = &AutoRegisterCombatPathingRequestGeneric_vftable_20;
    object->vtable4 = &AutoRegisterCombatPathingRequestGeneric_vftable_21;
    object->vtable5 = &AutoRegisterCombatPathingRequestGeneric_vftable_22;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141098f80
namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation {
struct Part {
    void* vtable;
};

struct Request {
    Part part_00;
    Part part_08;
    Part part_10;
    Part part_18;
};

extern char AutoRegisterCombatPathingRequestGenericPath_vftable_13;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_14;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_15;
extern char AutoRegisterCombatPathingRequestGenericPath_vftable_16;

void AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(Part* part);
void AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(Part* part);

// Constructs the four sub-objects, then installs their vtables.
Request* AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation(Request* object)
{
    AutoRegisterCombatObject_ctor_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(&object->part_00);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatCoveredPath_CombatTargetMap(&object->part_08);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap(&object->part_10);
    AutoRegisterCombatObject_ctor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap(&object->part_18);
    object->part_00.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_13;
    object->part_08.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_14;
    object->part_10.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_15;
    object->part_18.vtable = &AutoRegisterCombatPathingRequestGenericPath_vftable_16;
    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099500  bspathfinding/BSPathfind.h:553
template <class T0, class T1>
class CombatPathingRequestGeneric;
class CombatPathingRequestBuilder;

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1410995c0  bspathfinding/bstpathingfactory.h:127
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation {
extern const uint8_t AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindTargetLocation;

struct FactoryManager {
    uint8_t field_0[0x618];
    void* pTable;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation(Factory* factory, uint32_t aiIdentifier)
{
    bool inserted;
    uint32_t hash;

    Factory* owner = factory;
    uint32_t key = aiIdentifier;
    factory->vtable = &AutoRegisterFactory_vftable_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->pTable, bucket, &aiIdentifier, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_CombatPathingGoalPolicyFindTargetLocation;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x141099680  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<float,uint>>: a BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>.
class BSTTupleFloatUintScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatUintScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatUintScrapArray* BSTTupleFloatUintScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(BSTTuple<float,uint>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_ctor

// @f4 0x1410996f0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CombatTargetArc_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_CombatTargetArc_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_CombatTargetArc_ctor

// @f4 0x141099720  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CombatTargetLocationAngle_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_CombatTargetLocationAngle_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_CombatTargetLocationAngle_ctor

// @f4 0x141099750  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
class BSTTupleFloatUintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleFloatUintScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleFloatUintScrapBSTArray* BSTTupleFloatUintScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(BSTTuple<float,uint>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_ctor

// @f4 0x1410997c0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410997e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor {
// Constructs the element count of a BSTArray (sets it to zero).
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

// Stand-in: two pointers and a count, followed by an array count block at +0x18.
struct BSTArray_CombatTargetArc_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase unk18;

    BSTArray_CombatTargetArc_BSScrapArrayAllocator* BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor();
};

BSTArray_CombatTargetArc_BSScrapArrayAllocator* BSTArray_CombatTargetArc_BSScrapArrayAllocator::BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor()
{
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    BSTArrayBase_ctor(&unk18);
    return this;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_ctor

// @f4 0x141099810  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatTargetArc_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141099830  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_ctor

// @f4 0x14109a0f0  game/ai/combat/CombatTargetMap.h:183
namespace ns_CombatTargetArc_ctor {
void CombatTargetLocationAngle_ctor(CombatTargetArc* apThis, float, float);

CombatTargetArc* CombatTargetArc_ctor(CombatTargetArc* apThis, float afAngle, float afWidth)
{
	CombatTargetLocationAngle_ctor(apThis, afAngle, afWidth);
	apThis->pTargetLocation = 0;
	return apThis;
}
}   // namespace ns_CombatTargetArc_ctor

// @f4 0x14109a1f0  game/ai/combat/CombatTargetMap.h:33
namespace ns_CombatTargetLocationAngle_ctor {
// src: PC_PDB_2019 0x14109a1f0 (CombatTargetLocationAngle::CombatTargetLocationAngle, Game/AI/Combat/CombatTargetMap.cpp)

extern const float DEG_360_CombatTargetMap;   // DEG_360

// src: PC_PDB_2019 (CombatTargetLocationAngle)
class CombatTargetLocationAngle
{
public:
    CombatTargetLocationAngle(float afAngle, float afWidth);

    static float NormalizeAngle(float afAngle, float afFull)
    {
        float fResult = fmodf(afAngle, afFull);
        if (!(fResult >= 0.0f))
            fResult += afFull;
        return fResult;
    }

    float fAngle;   // 00
    float fWidth;   // 04
    float fStart;   // 08
    float fEnd;     // 0c
};

CombatTargetLocationAngle::CombatTargetLocationAngle(float afAngle, float afWidth)
{
    float fFull = DEG_360_CombatTargetMap;
    fAngle = afAngle;
    fWidth = afWidth;
    float fHalfWidth = afWidth * 0.5f;
    fStart = NormalizeAngle(afAngle - fHalfWidth, fFull);
    fEnd = NormalizeAngle(afAngle + fHalfWidth, fFull);
}
}   // namespace ns_CombatTargetLocationAngle_ctor

// @f4 0x14109a2a0  game/ai/combat/CombatTargetMap.h:88
// Angular range: centre, width and the wrapped start/end angles.
struct AngleRange
{
    float fAngle;
    float fWidth;
    float fStart;
    float fEnd;

    AngleRange* CombatTargetLocationAngle_ctor(float centerAngle, float widthAngle);
};

struct RangeEntry
{
    uint32_t uiTriangleKey;
    AngleRange Angle;
    NiPoint3 point;

    RangeEntry* CombatTargetLocationData_ctor(uint32_t auiTriangleKey, float afAngle, float afWidth, const NiPoint3& arLocation);
};

RangeEntry* RangeEntry::CombatTargetLocationData_ctor(uint32_t auiTriangleKey, float afAngle, float afWidth, const NiPoint3& arLocation)
{
    uiTriangleKey = auiTriangleKey;
    Angle.CombatTargetLocationAngle_ctor(afAngle, afWidth);
    point.x = arLocation.x;
    point.y = arLocation.y;
    point.z = arLocation.z;
    return this;
}

// @f4 0x14109a2f0  game/ai/combat/CombatTargetMap.h:99
namespace ns_CombatTargetLocationSearch_ctor_CombatTargetMap {
extern volatile long NiRefObject_ms_uiObjects;   // live NiRefObject count

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;        // 0x08
};

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

// src: RTTI (vtable ??_7CombatTargetLocationSearch@@6B@)
class CombatTargetLocationSearchResult;
class CombatTargetLocationSearch : public NiRefObject
{
public:
    CombatTargetLocationSearch();
    virtual ~CombatTargetLocationSearch();

    CombatTargetLocationSearchResult* pad10;                            // 0x10
    LocalBSTArray<void*> GoalTriangleKeyArray;       // 0x18
    LocalBSTArray<void*> GoalLocationArray;       // 0x30
    void* v48;                              // 0x48
    char pad50[0x70 - 0x50];
    union
    {
        struct { volatile uint32_t a; volatile uint32_t b; } p;
        volatile uint64_t w;
    } ResultLock;                                  // 0x70
};

CombatTargetLocationSearch::CombatTargetLocationSearch()
{
    v48 = 0;
    ResultLock.p.a = 0;
    ResultLock.p.b = 0;
    (void)ResultLock.w;
}
}   // namespace ns_CombatTargetLocationSearch_ctor_CombatTargetMap

// @f4 0x14109a580
namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_dtor {
struct BSTTupleFloatUint;  // BSTTuple<float,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<float,uint>, BSScrapArrayAllocator>
struct BSTTupleFloatUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_float_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleFloatUintArrayScrap::BSScrapArray_BSTTuple_float_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_unsigned_int_dtor

// @f4 0x14109a5b0
namespace ns_BSScrapArray_CombatTargetArc_dtor {
struct CombatTargetArc;  // CombatTargetArc
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatTargetArc, BSScrapArrayAllocator>
struct CombatTargetArcArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_CombatTargetArc_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetArcArrayScrap::BSScrapArray_CombatTargetArc_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_CombatTargetArc_dtor

// @f4 0x14109a5e0
namespace ns_BSScrapArray_CombatTargetLocationAngle_dtor {
struct CombatTargetLocationAngle;  // CombatTargetLocationAngle
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>
struct CombatTargetLocationAngleArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_CombatTargetLocationAngle_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CombatTargetLocationAngleArrayScrap::BSScrapArray_CombatTargetLocationAngle_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_CombatTargetLocationAngle_dtor

// @f4 0x14109a610  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_BSTTuple_float_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x14109a640  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor {
struct CombatTargetLocationData;  // CombatTargetLocationData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetLocationData, BSTArrayHeapAllocator>
struct CombatTargetLocationDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetLocationDataArray::BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_dtor

// @f4 0x14109a680  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_CombatTargetArc_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_dtor

// @f4 0x14109a6b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor {
struct CombatTargetArc;  // CombatTargetArc
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTargetArc, BSTArrayHeapAllocator>
struct CombatTargetArcArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetArcArray::BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_dtor

// @f4 0x14109a6f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_dtor {
void BSScrapArrayAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* base);

// src: REASONED; Releases the small array storage and base.
void BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_dtor(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*reinterpret_cast<void**>(bytes + 8)) {
        BSScrapArrayAllocator_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x18)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x18);
}
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_dtor

// @f4 0x14109a7f0  bscore/BSTScatterTable.h:1024
class CombatTargetReservation;
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::~BSTScatterTableBase();

// @f4 0x14109a930
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
struct CombatTargetLocationSearch {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatNavmeshSearchT {
    uint8_t pad[0x1F8];
    CombatTargetLocationSearch* spTargetLocationSearch;
};

void CombatNavmeshSearch_dtor(CombatNavmeshSearchT* owner);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* owner) {
    CombatTargetLocationSearch* obj = owner->spTargetLocationSearch;
    if (obj && _InterlockedDecrement(&obj->m_uiRefCount) == 0)
        obj->DeleteThis();
    CombatNavmeshSearch_dtor(owner);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109a960
namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation {
struct Owner;

struct CombatTargetLocationSearch {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatNavmeshSearchT {
    uint8_t pad[0x1F8];
    CombatTargetLocationSearch* spTargetLocationSearch;
};
void CombatNavmeshSearch_dtor(Owner*);

void CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatNavmeshSearchT* owner) {
    CombatTargetLocationSearch* obj = owner->spTargetLocationSearch;
    if (obj && _InterlockedDecrement(&obj->m_uiRefCount) == 0)
        obj->DeleteThis();
    CombatNavmeshSearch_dtor((Owner*)owner);
}
}   // namespace ns_CombatNavmeshSearchT_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109a990
namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindTargetLocation {
struct Owner;
struct LocalOwner;

struct CombatTargetLocationSearch {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct CombatNavmeshSearchTunnel {
    uint8_t pad[0x1F8];
    CombatTargetLocationSearch* spTargetLocationSearch;
};
void CombatNavmeshSearch_dtor(Owner*);

void CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatNavmeshSearchTunnel* owner) {
    CombatTargetLocationSearch* obj = owner->spTargetLocationSearch;
    if (obj && _InterlockedDecrement(&obj->m_uiRefCount) == 0)
        obj->DeleteThis();
    CombatNavmeshSearch_dtor((Owner*)(owner));
}
}   // namespace ns_CombatNavmeshSearchTunnel_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109a9c0
namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation {
class Base_CombatPathBuilder_dtor
{
public:
    ~Base_CombatPathBuilder_dtor() throw();

    char storage[0x80];
};

class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();

    char storage[0x40];
};

class CombatRayCastPath
{
public:
    ~CombatRayCastPath() throw();

    char storage[0x88];
};

class CombatPathBuilderT : public Base_CombatPathBuilder_dtor
{
public:
    void CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation();

    BSPathingLocation member;        // 0x80
    CombatRayCastPath RayCastPathArray[2];  // 0xc0
};

void CombatPathBuilderT::CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation()
{
    CombatRayCastPath* p = RayCastPathArray + 2;
    for (int i = 1; i >= 0; --i)
    {
        --p;
        p->~CombatRayCastPath();
    }
    member.~BSPathingLocation();
    this->Base_CombatPathBuilder_dtor::~Base_CombatPathBuilder_dtor();
}
}   // namespace ns_CombatPathBuilderT_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109aa40
namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object that deletes itself through its first virtual (the deleting destructor, flag 1 = free
// the memory) when the count at +8 reaches zero.
class CombatPathingRequest
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

// The part of a combat path request generic over the FindTargetLocation goal policy that this teardown touches: the
// reference-counted pointer at +0 and the goal's at +0x30.
struct CombatPathRequestGeneric
{
	NiPointer<CombatPathingRequest> m_request;  // 0
	uint64_t GoalData_pSearch;  // 8
	uint64_t GoalData_Goal_pNavMesh;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	NiPointer<NiRefObject>      GoalData_spTargetLocationSearch;     // 30

	void CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation();
};

// The teardown written out: the goal pointer is released first, then the request's pointer (members in reverse order).
void CombatPathRequestGeneric::CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation()
{
	GoalData_spTargetLocationSearch.Release();
	m_request.Release();
}
}   // namespace ns_CombatPathRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109ac90
namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct CombatPathingRequestGeneric
{
	char pad00[0x190];
	NiRefObject* GoalData_spTargetLocationSearch;
};
void CombatPathingRequest_dtor(CombatPathingRequestGeneric* apThis);

void CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatPathingRequestGeneric* apThis)
{
	if (NiRefObject* p190 = apThis->GoalData_spTargetLocationSearch)
	{
		if (_InterlockedDecrement(&p190->m_uiRefCount) == 0)
			p190->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
}
}   // namespace ns_CombatPathingRequestGeneric_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109acc0
namespace ns_CombatTargetLocationSearch_dtor {
struct Array
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

struct CombatTargetLocationSearch
{
    char pad00[0x18];
    Array GoalTriangleKeyArray;              // 0x18
    Array GoalLocationArray;             // 0x30
};

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)
void CombatObjectBase_dtor(CombatTargetLocationSearch* object);           // base destructor

// Destroys the two arrays (last first), then the base part.
void CombatTargetLocationSearch_dtor(CombatTargetLocationSearch* object)
{
    Array* items = &object->GoalLocationArray;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    items = &object->GoalTriangleKeyArray;
    if (items->allocator.data)
    {
        items->allocator.Deallocate();
        items->base.size = 0;
    }
    BSTArrayBase_dtor(&items->base);
    BSTArrayHeapAllocator_dtor(&items->allocator);
    CombatObjectBase_dtor(object);
}
}   // namespace ns_CombatTargetLocationSearch_dtor

// @f4 0x14109ad40
namespace ns_CombatTargetReservation_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray on the game heap.
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct CombatTargetReservation
{
    void* unk00;
    HeapArray ArcArray;  // 0x08

    void CombatTargetReservation_dtor();
};

// Destroys the array: frees the block, empties the count, then destroys the base and the allocator.
void CombatTargetReservation::CombatTargetReservation_dtor()
{
    HeapArray& array = ArcArray;
    if (array.data)
    {
        array.Deallocate();
        array.size = 0;
    }
    BSTArrayBase_dtor(&array);
    BSTArrayHeapAllocator_dtor(&array);
}
}   // namespace ns_CombatTargetReservation_dtor

// @f4 0x14109ad80  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatTargetLocation_operator_assign_CombatTargetMap(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->DeleteThis();
        }
    }
    return destination;
}

// @f4 0x14109aec0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_CombatTargetReservation {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray: the shared heap block followed by the element count; frees its block on destruction.
struct GenericArray
{
    ~GenericArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10
};

// Map value: a key and the list stored under it.
struct ListEntry
{
    void* key;
    GenericArray ArcArray;  // 0x08
};

// Visitor: destroys and frees each list entry; always continues.
uint32_t BSContainer_HashMapDeleter_operator_call_CombatTargetReservation(void* context, void* key, ListEntry* apItem)
{
    if (apItem)
    {
        apItem->~ListEntry();
        GameHeapFree(apItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_CombatTargetReservation

// @f4 0x14109afb0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t flags);

// Interface for factories that create objects of one type.
template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
    }

    IBSTCreator* AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(uint32_t flags);
};

// Destroys the creator and frees its memory when requested.
template <>
IBSTCreator<CombatObjectBase>* IBSTCreator<CombatObjectBase>::AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b000
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b050
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b0a0
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@@@)
template <>
class AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>> : public AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b0f0
namespace ns_AutoRegisterCombatObject_CombatTargetLocation_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocation@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetLocation@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetLocation> : public AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetLocation>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetLocation>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetLocation>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocation_scalar_deleting_dtor

// @f4 0x14109b140
namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetLocationSearch@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetLocationSearch> : public AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetLocationSearch>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetLocationSearch>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetLocationSearch>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatTargetLocationSearch_scalar_deleting_dtor

// @f4 0x14109b190
namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearchResult@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatTargetLocationSearchResult@@@@)
template <>
class AutoRegisterCombatObject<CombatTargetLocationSearchResult> : public AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatTargetLocationSearchResult>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatTargetLocationSearchResult>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatTargetLocationSearchResult>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109b1e0
namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
// Stand-in for the request object this constructor initializes.  It carries a
// run of virtual-table pointers, one per base interface.  src: RTTI/args.
class BSNavmeshInfo;
struct CombatPathingRequest {
    void* bspCreator;      // +0x00  creator for BSPathingRequest
    void* pathBuilder;     // +0x08  path builder factory
    void* combatCreator0;  // +0x10  creator for CombatObjectBase
    void* combatCreator1;  // +0x18  creator for CombatObjectBase
    void* combatCreator2;  // +0x20  creator for CombatObjectBase
    void* combatCreator3;  // +0x28  creator for CombatObjectBase
};

extern "C" {
extern void* IBSTCreator_CombatObjectBase_vftable;  // creator vtable for CombatObjectBase
extern void* IPathBuilderFactoryBase_vftable;  // path builder factory vtable
extern void* IBSTCreator_BSPathingRequest_vftable;  // creator vtable for BSPathingRequest
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* flag);
void MemoryManager_Deallocate(void* pool, CombatPathingRequest* request, int zero);
}

// Constructor for the generic combat-pathing request registrar (slot 0).
CombatPathingRequest* AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatPathingRequest* self, int registerNow)
{
    self->combatCreator3 = &IBSTCreator_CombatObjectBase_vftable;
    self->combatCreator2 = &IBSTCreator_CombatObjectBase_vftable;
    self->combatCreator1 = &IBSTCreator_CombatObjectBase_vftable;
    self->combatCreator0 = &IBSTCreator_CombatObjectBase_vftable;
    self->pathBuilder = &IPathBuilderFactoryBase_vftable;
    self->bspCreator = &IBSTCreator_BSPathingRequest_vftable;

    if (registerNow & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b260
namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_CombatObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct MultiBaseObject {
    void* baseVtable0;
    void* baseVtable1;
    void* baseVtable2;
    void* baseVtable3;
};

// Resets the vtable pointers of the four bases to the base vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(MultiBaseObject* object, uint32_t flags)
{
    object->baseVtable3 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable2 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable1 = &IBSTCreator_CombatObjectBase_vftable;
    object->baseVtable0 = &IBSTCreator_CombatObjectBase_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_AutoRegisterCombatPathingRequestGenericPath_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b2c0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b310
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b360
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b3b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b400
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b450
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocation@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetLocation, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocation

// @f4 0x14109b4a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearch@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetLocationSearch, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearch

// @f4 0x14109b4f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatTargetLocationSearchResult@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatTargetLocationSearchResult, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109b540
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatTargetMap

// @f4 0x14109b590
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b5e0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b630
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b680
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BSTDerivedCreator_CombatPathingRequestGeneric_CombatTargetMap

// @f4 0x14109b6d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocation

// @f4 0x14109b720
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearch

// @f4 0x14109b770
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109b7c0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class AutoRegisterPathBuilderFactory;

template <class T0, class T1> class CombatPathingRequestGeneric;

// src: RTTI (.?AV?$AutoRegisterPathBuilderFactory@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathingRequestBuilder@@@@)
template <>
class AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder> : public CombatPathingRequestBuilder {
public:
    virtual ~AutoRegisterPathBuilderFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>* object, unsigned int flags)
{
    object->AutoRegisterPathBuilderFactory<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathingRequestBuilder>::~AutoRegisterPathBuilderFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b810
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1, int T2> struct AutoRegisterSmartPtrDerivedPathingType;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@V?$BSTSmartPointerPathingFactoryManager@VBSPathingRequest@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> : public AutoRegisterFactory<BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterSmartPtrDerivedPathingType@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@$0EA@@@)
template <>
struct AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64> : public AutoRegisterCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>> {
public:
    virtual ~AutoRegisterSmartPtrDerivedPathingType() {}
};

// src: RTTI (slot 0 of AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>* object, unsigned int flags)
{
    object->AutoRegisterSmartPtrDerivedPathingType<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest, 64>::~AutoRegisterSmartPtrDerivedPathingType();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b860
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b8b0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109b900
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109b950
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathT_CombatPath_CombatTargetMap

// @f4 0x14109b9a0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSPathingRequest;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathingRequestGeneric;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VBSPathingRequest@@@@)
template <>
struct IBSTCreator<BSPathingRequest> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@V?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VBSPathingRequest@@@@)
template <>
struct BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest> : public IBSTCreator<BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, BSPathingRequest>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatPathingRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109b9f0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocation;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocation@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocation, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocation

// @f4 0x14109ba40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearch;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearch@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetLocationSearch, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearch

// @f4 0x14109ba90
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatTargetLocationSearchResult;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatTargetLocationSearchResult@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_CombatTargetLocationSearchResult

// @f4 0x14109bae0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatTargetReservation {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_CombatTargetReservation(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatTargetReservation

// @f4 0x14109bb30
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct CombatNavmeshSearchT
{
	char pad00[0x1f8];
	NiRefObject* spTargetLocationSearch;
};
void CombatNavmeshSearch_dtor(CombatNavmeshSearchT* apThis);

CombatNavmeshSearchT* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1f8 = apThis->spTargetLocationSearch)
	{
		if (_InterlockedDecrement(&p1f8->m_uiRefCount) == 0)
			p1f8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14109bbb0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct CombatNavmeshSearchT
{
	char pad00[0x1f8];
	NiRefObject* spTargetLocationSearch;
};
void CombatNavmeshSearch_dtor(CombatNavmeshSearchT* apThis);

CombatNavmeshSearchT* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1f8 = apThis->spTargetLocationSearch)
	{
		if (_InterlockedDecrement(&p1f8->m_uiRefCount) == 0)
			p1f8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation_CombatPathingSearchPolicyStandard

// @f4 0x14109bc30
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct CombatNavmeshSearchTunnel
{
	char pad00[0x1f8];
	NiRefObject* spTargetLocationSearch;
};
void CombatNavmeshSearch_dtor(CombatNavmeshSearchTunnel* apThis);

CombatNavmeshSearchTunnel* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatNavmeshSearchTunnel* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1f8 = apThis->spTargetLocationSearch)
	{
		if (_InterlockedDecrement(&p1f8->m_uiRefCount) == 0)
			p1f8->DeleteThis();
	}
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bcb0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
// CombatPathBuilderT<CombatPathBuilderStandard,CombatPathingGoalPolicyFindTargetLocation,CombatPathingSearchPolicyStandard>::`scalar deleting destructor'  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;        // MemoryManager init fence  // src: PDB 1.10.155

extern void CombatRayCastPath_dtor(void* path);                                      // CombatRayCastPath::~CombatRayCastPath
extern void BSPathingLocation_dtor(void* location);                                  // BSPathingLocation::~BSPathingLocation
extern void CombatPathBuilder_dtor(void* builder);                                   // CombatPathBuilder::~CombatPathBuilder
extern void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);          // MemoryManager::UpdateInitState
extern void MemoryManager_Deallocate(unsigned char* buffer, void* block, bool release); // MemoryManager::Deallocate

// CombatPathBuilderT layout: base at 0x00, GoalLocation at 0x80, two ray paths at 0xc0.  // src: PDB 1.10.155
struct CombatPathBuilderT {
    char base[0x80];
    char goalLocation[0x40];
    CombatRayCastPath RayCastPathArray[2];
};

CombatPathBuilderT* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatPathBuilderT* self, int flags)
{
    CombatRayCastPath* ray = &self->RayCastPathArray[2];
    for (int i = 1; i >= 0; --i)
        CombatRayCastPath_dtor(--ray);
    BSPathingLocation_dtor(&self->goalLocation);
    CombatPathBuilder_dtor(self);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bd60
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatTargetMap

// @f4 0x14109bdc0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatTargetMap {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatTargetMap

// @f4 0x14109be20
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109be80
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationActor;

class CombatPathingGoalPolicyFindTargetLocation;

class CombatPathingSearchPolicyStandard;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s destructor

// src: RTTI (slot 0 of CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>'s vtable, .?AV?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindTargetLocation@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationActor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>* object, unsigned int flags)
{
    CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyFindTargetLocation_CombatPathDestinationActor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bee0
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct CombatPathingRequestGeneric
{
	char pad00[0x190];
	NiRefObject* GoalData_spTargetLocationSearch;
};
void CombatPathingRequest_dtor(CombatPathingRequestGeneric* apThis);

CombatPathingRequestGeneric* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation(CombatPathingRequestGeneric* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p190 = apThis->GoalData_spTargetLocationSearch)
	{
		if (_InterlockedDecrement(&p190->m_uiRefCount) == 0)
			p190->DeleteThis();
	}
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyFindTargetLocation

// @f4 0x14109bf60
namespace ns_CombatTargetLocation_scalar_deleting_dtor {
struct CombatTargetLocation;

struct CombatTargetLocation
{
    void* m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char CombatTargetLocation_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
void* CombatObjectBase_dtor(void*);
void* CombatTargetMap_UnreserveTarget(void*, CombatTargetLocation*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatTargetLocation_scalar_deleting_dtor(CombatTargetLocation* apArg1, int apArg2)
{
    apArg1->m0 = CombatTargetLocation_vftable;
    CombatTargetMap_UnreserveTarget(BSTSingletonSDMBase_pinstanceS_CombatTargetMap, apArg1);
    CombatObjectBase_dtor(apArg1);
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
}   // namespace ns_CombatTargetLocation_scalar_deleting_dtor

// @f4 0x14109bfe0
namespace ns_CombatTargetLocationSearch_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatTargetLocationSearch;

void CombatTargetLocationSearch_dtor(CombatTargetLocationSearch* object);  // CombatTargetLocationSearch's destructor

// src: RTTI (slot 0 of CombatTargetLocationSearch's vtable, .?AVCombatTargetLocationSearch@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatTargetLocationSearch* object, unsigned int flags)
{
    CombatTargetLocationSearch_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatTargetLocationSearch_scalar_deleting_dtor

// @f4 0x14109c040
namespace ns_CombatTargetLocationSearchResult_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatTargetLocationSearchResult;

void CombatTargetLocationSearchResult_dtor(CombatTargetLocationSearchResult* object);  // CombatTargetLocationSearchResult's destructor

// src: RTTI (slot 0 of CombatTargetLocationSearchResult's vtable, .?AVCombatTargetLocationSearchResult@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatTargetLocationSearchResult* object, unsigned int flags)
{
    CombatTargetLocationSearchResult_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatTargetLocationSearchResult_scalar_deleting_dtor

// @f4 0x14109c0a0
namespace ns_CombatTargetReservation_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* CombatTargetReservation_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> ArcArray;    // 0x08
};

void* Holder::CombatTargetReservation_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_CombatTargetReservation_scalar_deleting_dtor

// @f4 0x14109c140  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap
template unsigned int BSTArray<ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap::CombatTargetArc, BSScrapArrayAllocator>::Add(ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap::CombatTargetArc&&);

// @f4 0x14109c1b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap_2 {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap_2
template unsigned int BSTArray<ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap_2::CombatTargetArc, BSScrapArrayAllocator>::Add(const ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Add_CombatTargetMap_2::CombatTargetArc&);

// @f4 0x14109c230  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap
template unsigned int BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap::CombatTargetArc, BSTArrayHeapAllocator>::Add(ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap::CombatTargetArc&&);

// @f4 0x14109c2a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap_2 {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap_2
template unsigned int BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap_2::CombatTargetArc, BSTArrayHeapAllocator>::Add(const ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Add_CombatTargetMap_2::CombatTargetArc&);

// @f4 0x14109ce30  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_AddUninitialized {
struct CombatTargetLocationData {
    uint64_t f[4];   // size 0x20
};
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_AddUninitialized::CombatTargetLocationData, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x14109ce70  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_AddUninitialized {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_AddUninitialized::CombatTargetArc, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x14109ceb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_AddUninitialized {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_AddUninitialized::CombatTargetArc, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x14109cef0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_CombatTargetLocationAngle {
struct CombatTargetLocationAngle {
    uint64_t f[2];   // size 0x10
};
}   // namespace ns_BSTArray_AddUninitialized_CombatTargetLocationAngle
template unsigned int BSTArray<ns_BSTArray_AddUninitialized_CombatTargetLocationAngle::CombatTargetLocationAngle, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x14109cf30  bscore/BSTScatterTable.h:1665
class CombatTargetReservation;
template BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14109d2e0  game/ai/combat/CombatTargetMap.h:40
namespace ns_CombatTargetLocationAngle_CheckAngle_CombatTargetMap {
struct CombatTargetLocationAngle
{
    float fAngle;
    float fWidth;
    bool CheckAngle(const CombatTargetLocationAngle& second) const;
};

extern "C" float GetAngleDelta_BGSProcedureActivate(float a, float b);

bool CombatTargetLocationAngle::CheckAngle(const CombatTargetLocationAngle& arAngle) const
{
    float center = GetAngleDelta_BGSProcedureActivate(fAngle, arAngle.fAngle);
    float halfWidth = (center < 0.0f ? -center : center) * 2.0f;
    float edge = fWidth - halfWidth;
    return edge > arAngle.fWidth;
}
}   // namespace ns_CombatTargetLocationAngle_CheckAngle_CombatTargetMap

// @f4 0x14109d330  game/ai/combat/CombatTargetMap.h:42
namespace ns_CombatTargetLocationAngle_CheckAngle_float_CombatTargetMap {
// The float interpolation helper.  src: traced callee
extern "C" float GetAngleDelta_BGSProcedureActivate(float f0, float a, float b);

// The 0.5f scale.  src: literal

// The interpolation object.  src: PDB 1.10.155 (name)
struct CombatTargetLocationAngle {
    float fAngle;   // +0x00
    float fWidth;   // +0x04
    bool CheckAngle(float a, float b);
};

// The magnitude of a float.  src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// Compares the interpolated value against a scaled tolerance.  src: PDB 1.10.155 (name)
bool CombatTargetLocationAngle::CheckAngle(float afAngle, float afAngleMult)
{
    float v = GetAngleDelta_BGSProcedureActivate(fAngle, afAngle, afAngleMult);
    float t = afAngleMult * fWidth * 0.5f;
    return t > Abs(v);
}
}   // namespace ns_CombatTargetLocationAngle_CheckAngle_float_CombatTargetMap

// @f4 0x14109d380  bscore/BSTArray.inl:1188
template void BSTArray<BSTTuple<float,unsigned int>, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x14109d3b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_Clear {
struct CombatTargetLocationData {
    uint64_t f[4];   // size 0x20
};
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_Clear
template void BSTArray<ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_Clear::CombatTargetLocationData, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x14109d3e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear
template void BSTArray<ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_Clear::CombatTargetArc, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x14109d410  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Clear {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Clear
template void BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Clear::CombatTargetArc, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x14109d440  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear {
struct CombatTargetLocationAngle {
    uint64_t f[2];   // size 0x10
};
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear
template void BSTArray<ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_Clear::CombatTargetLocationAngle, BSScrapArrayAllocator>::Clear(bool);

// @f4 0x14109d5b0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
void BSTArray_ConstructDefaultItems_CombatTargetLocationData()
{
}

// @f4 0x14109d5c0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);

// @f4 0x14109d5d0  bscore/BSTArray.inl:1313
// Does nothing (an empty override or callback).
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);

// @f4 0x14109d5e0  bscore/BSTScatterTable.h:209
class CombatTargetReservation;
template void BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::ConstructEntry(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, const unsigned int&, CombatTargetReservation* const&);

// @f4 0x14109d8a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatTargetLocation_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned refCount;
};

class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

class CombatTargetLocation : public CombatObjectBase {
public:
    virtual ~CombatTargetLocation();
private:
    struct Location {
        unsigned targetHandle;
        unsigned char locationData[0x24];
        Location() : targetHandle(0) {}
    } location;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14109d8a0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<CombatTargetLocation, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_CombatTargetLocation_CombatObjectBase_Create

// @f4 0x14109d960  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatTargetLocationSearchResult {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The location a combat target search found.  src: RTTI (vtable name); layout src: reasoned
class CombatTargetLocationSearchResult : public CombatObjectBase {
public:
    CombatTargetLocationSearchResult()
    {
    }
    ~CombatTargetLocationSearchResult();

    NiPointer<void> location;
    NiPointer<void> data;
};

// Allocates and constructs a new CombatTargetLocationSearchResult.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTargetLocationSearchResult, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(CombatTargetLocationSearchResult)
    return memory ? new (memory) CombatTargetLocationSearchResult : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatTargetLocationSearchResult

// @f4 0x14109e340  bscore/BSTScatterTable.h:1666
class CombatTargetReservation;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage>*) const;

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14109e480  bscore/BSTScatterTable.h:211
class CombatTargetReservation;
template void BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::DestructEntry(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*);

// @f4 0x14109e490  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<BSTTuple<float,unsigned int>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x14109e4a0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14109e4b0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x14109e4c0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x14109e4d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
template void BSTArray<CombatTargetLocationAngle, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);

// @f4 0x14109e550  bscore/bsthashmap.h:211
class CombatTargetReservation;
template bool BSTHashMap<unsigned int, CombatTargetReservation*>::MapBase::GetAt(const unsigned int&, CombatTargetReservation*&) const;

// @f4 0x14109e560  bscore/BSTScatterTable.h:301
class CombatTargetReservation;
template const BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::GetAt(const BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int, const unsigned int&) const;

// @f4 0x14109e5c0  bscore/BSTScatterTable.h:1133
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::GetAtImpl(const unsigned int&, CombatTargetReservation*&) const;

extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t val, uint32_t seed);
extern "C" uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation;
extern "C" uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation;
static __forceinline uint32_t GetPolicy1() {
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&v, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = v;
    }
    return CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
}
static __forceinline uint32_t GetPolicy2() {
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t v = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&v, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = v;
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}
static __forceinline uint32_t CalcStrCrc(const char* s) {
    uint32_t h = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&h, s, BSCRC32::FORCE_CASE_NONE, 0);
    return h;
}
static __forceinline uint32_t CalcPairHash(uint64_t x) {
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, x, 0);
    return h;
}
uint32_t CombatPathingRequestGeneric_GetClassType() {
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindTargetLocation |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1() << 32) | GetPolicy2();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation = CalcStrCrc("CombatPathingRequestGeneric") ^ CalcPairHash(comb);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindTargetLocation;
}

// @f4 0x14109eba0  game/ai/combat/CombatTargetMap.h:270
namespace ns_CombatPathingGoalPolicyFindTargetLocation_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindTargetLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindTargetLocation()
{
    if (!(CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindTargetLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindTargetLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindTargetLocation_GetClassType

// @f4 0x14109ebf0  game/ai/combat/CombatTargetMap.h:74
namespace ns_CombatTargetLocation_GetClassType {
extern uint32_t CombatTargetLocation_GetClassType_local_static_guard, CombatTargetLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocation; caches the registered type ID.
uint32_t CombatTargetLocation_GetClassType() {
    if (!(CombatTargetLocation_GetClassType_local_static_guard & 1)) {
        CombatTargetLocation_GetClassType_local_static_guard |= 1;
        return CombatTargetLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocation");
    }
    return CombatTargetLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocation_GetClassType

// @f4 0x14109ec30  game/ai/combat/CombatTargetMap.h:134
namespace ns_CombatTargetLocationSearch_GetClassType {
extern uint32_t CombatTargetLocationSearch_GetClassType_local_static_guard, CombatTargetLocationSearch_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearch; caches the registered type ID.
uint32_t CombatTargetLocationSearch_GetClassType() {
    if (!(CombatTargetLocationSearch_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearch_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearch_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearch");
    }
    return CombatTargetLocationSearch_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearch_GetClassType

// @f4 0x14109ec70  game/ai/combat/CombatTargetMap.h:170
namespace ns_CombatTargetLocationSearchResult_GetClassType {
extern uint32_t CombatTargetLocationSearchResult_GetClassType_local_static_guard, CombatTargetLocationSearchResult_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatTargetLocationSearchResult; caches the registered type ID.
uint32_t CombatTargetLocationSearchResult_GetClassType() {
    if (!(CombatTargetLocationSearchResult_GetClassType_local_static_guard & 1)) {
        CombatTargetLocationSearchResult_GetClassType_local_static_guard |= 1;
        return CombatTargetLocationSearchResult_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatTargetLocationSearchResult");
    }
    return CombatTargetLocationSearchResult_GetClassType_uiclassType;
}
}   // namespace ns_CombatTargetLocationSearchResult_GetClassType

// @f4 0x14109edb0  bscore/BSTScatterTable.h:236
class CombatTargetReservation;
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*);

extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

// @f4 0x14109ff80  bscore/BSTScatterTable.h:217
class CombatTargetReservation;
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::HashToEntry(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int);

// @f4 0x14109ffa0  bscore/BSTScatterTable.h:215
class CombatTargetReservation;
template const BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::HashToEntry(const BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int) const;

// @f4 0x14109ffc0  bscore/BSTScatterTable.h:213
class CombatTargetReservation;
template unsigned int BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::HashToIndex(unsigned int) const;

// @f4 0x14109ffd0  bscore/BSTArray.inl:1486
template bool BSTArray<BSTTuple<float,unsigned int>, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x1410a0030  bscore/BSTArray.inl:745
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert(BSTArrayInt* array, uint32_t aiIndex, const int* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool bres = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, aiIndex, sizeof(int));
    if (bres) {
        new (&array->Items()[aiIndex]) int(*aValue);
    }
    return bres;
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_Insert

// @f4 0x1410a00a0  bscore/BSTArray.inl:745
template bool BSTArray<BSTTuple<float,unsigned int>, BSScrapArrayAllocator>::Insert(unsigned int, const BSTTuple<float,unsigned int>&);

// @f4 0x1410a0120  bscore/BSTArray.inl:763
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert
template bool BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert::CombatTargetArc, BSTArrayHeapAllocator>::Insert(unsigned int, ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_Insert::CombatTargetArc&&);

// @f4 0x1410a01b0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1410a01f0  bscore/BSTArray.inl:1024
template bool BSTArray<BSTTuple<float,unsigned int>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);

// @f4 0x1410a0230  bscore/BSTArray.inl:1024
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized
template bool BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_InsertUninitialized::CombatTargetArc, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);

// @f4 0x1410a0c00  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1410a0c30  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_MoveItems {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_MoveItems
template void BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_MoveItems::CombatTargetArc, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1410a0c60  bscore/BSTScatterTable.h:148
class CombatTargetReservation;
template void BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::NoOpFunctor(const unsigned int&, CombatTargetReservation* const&);

// @f4 0x1410a0c70  game/ai/combat/CombatPathingRequest.h:122
namespace ns_CombatPathingRequest_QActor {
// CombatPathingRequest_QActor: returns the 32-bit handle at +0x140 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatPathingRequest {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t Start_Location_pNavMesh;  // 20
    uint64_t Start_Location_pNavMeshes;  // 28
    uint64_t Start_Location_spCell;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t Goal_Location_pNavMesh;  // 68
    uint64_t Goal_Location_pNavMeshes;  // 70
    uint64_t Goal_Location_spCell;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t Restrictions_spAvoidNodeArray;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t ActorAttributes_spLockData;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t ActorAvoidanceParameters_Actors_ExtendedBuffer_Core_Buffer;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t spDefaultParameters;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t OptionalStartArray_pBuffer;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint32_t hActor;  // 140

    Handle CombatPathingRequest_QActor();
};

Handle CombatPathingRequest::CombatPathingRequest_QActor()
{
    return Handle(hActor);
}
}   // namespace ns_CombatPathingRequest_QActor

// @f4 0x1410a0c80  bscore/BSTArray.inl:367
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_QAllocSize {
struct BSTArray_CombatTargetArc_BSScrapArrayAllocator
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int uiAllocSize;
};
int BSTArray_CombatTargetArc_BSScrapArrayAllocator_QAllocSize(const BSTArray_CombatTargetArc_BSScrapArrayAllocator* record)
{
    return record->uiAllocSize;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_QAllocSize

// @f4 0x1410a0c90  bscore/BSTArray.inl:367
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_QAllocSize {
struct BSTArray_CombatTargetArc
{
    int unk00;
    int unk04;
    int iAllocSize;
};
int BSTArray_CombatTargetArc_BSTArrayHeapAllocator_QAllocSize(const BSTArray_CombatTargetArc* record)
{
    return record->iAllocSize;
}
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_QAllocSize

// @f4 0x1410a0ca0  game/ai/combat/CombatTargetMap.h:65
namespace ns_CombatTargetLocation_QAngle {
struct CombatTargetLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    unsigned char Angle[0x10];
    void* QAngle();
};

void* CombatTargetLocation::QAngle() {
    return Angle;
}
}   // namespace ns_CombatTargetLocation_QAngle

// @f4 0x1410a0cb0  game/ai/combat/CombatTargetMap.h:35
namespace ns_CombatTargetLocationAngle_QAngle {
struct CombatTargetLocationAngle {
    float fAngle;
    float QAngle();
};

float CombatTargetLocationAngle::QAngle() {
    return fAngle;
}
}   // namespace ns_CombatTargetLocationAngle_QAngle

// @f4 0x1410a0cc0  game/ai/combat/CombatTargetMap.h:117
namespace ns_CombatTargetLocationSearch_QCenter {
struct CombatTargetLocationSearch {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTargetLocationSearchResult;
    uint64_t GoalTriangleKeyArray_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t GoalLocationArray_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint32_t uiTargetID;
    unsigned char TargetLocation[0xc];
    void* QCenter();
};

void* CombatTargetLocationSearch::QCenter() {
    return TargetLocation;
}
}   // namespace ns_CombatTargetLocationSearch_QCenter

// @f4 0x1410a0cf0  game/ai/combat/CombatTargetMap.h:38
namespace ns_CombatTargetLocationAngle_QEnd {
struct CombatTargetLocationAngle {
    void* f000; float fStart;
    float fEnd;
    float QEnd();
};

// src: reasoned - float accessor at offset 0xc
float CombatTargetLocationAngle::QEnd()
{
    return fEnd;
}
}   // namespace ns_CombatTargetLocationAngle_QEnd

// @f4 0x1410a0d00  game/ai/combat/CombatTargetMap.h:187
bool CombatTargetArc_QFree(const CombatTargetArc* object) {
  const CombatTargetArc* bytes = object;
  return bytes->pTargetLocation == nullptr;
}

// @f4 0x1410a0d40  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_QInstance {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

void* BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_QInstance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
}
}   // namespace ns_BSTSingletonSDM_CombatTargetMap_BSTSingletonSDMOpStaticBuffer_QInstance

// @f4 0x1410a0d50  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_CombatTargetMap {
extern void* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;

void* BSTSingletonSDMBase_QInstance_CombatTargetMap()
{
    return BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_CombatTargetMap

// @f4 0x1410a0d60  bscore/BSTScatterTable.h:1615
class CombatTargetReservation;
template const unsigned int& BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation*>::QKey() const;

// @f4 0x1410a0d70  bscore/BSTScatterTable.h:77
class CombatTargetReservation;
template const unsigned int& BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1410a0d80  game/ai/combat/CombatTargetMap.h:63
namespace ns_CombatTargetLocation_QLocationOffset {
struct CombatTargetLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    unsigned char LocationOffset[0xc];
    void* QLocationOffset();
};

void* CombatTargetLocation::QLocationOffset() {
    return LocationOffset;
}
}   // namespace ns_CombatTargetLocation_QLocationOffset

// @f4 0x1410a0d90  game/ai/combat/CombatTargetMap.h:62
namespace ns_CombatTargetLocation_QOwner {
struct CombatTargetLocation {
    void* f00;
    void* f08;
    int hOwner;
};

// src: reasoned — copies the field at 0x10 through an out pointer
int* CombatTargetLocation_QOwner(CombatTargetLocation* self, int* out)
{
    *out = self->hOwner;
    return out;
}
}   // namespace ns_CombatTargetLocation_QOwner

// @f4 0x1410a0da0  game/ai/combat/CombatTargetMap.h:124
namespace ns_CombatTargetLocationSearch_QResultLock {
struct CombatTargetLocationSearch {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTargetLocationSearchResult;
    uint64_t GoalTriangleKeyArray_pBuffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t GoalLocationArray_pBuffer;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    unsigned char ResultLock[0x8];
    void* QResultLock();
};

void* CombatTargetLocationSearch::QResultLock() {
    return ResultLock;
}
}   // namespace ns_CombatTargetLocationSearch_QResultLock

// @f4 0x1410a0de0  game/ai/combat/CombatTargetMap.h:37
// The object whose float at 8 is read.
struct ShortFloatHolder
{
    uint64_t unk00;
    float fStart;
};

float CombatTargetLocationAngle_QStart(ShortFloatHolder* self)
{
    return self->fStart;
}

// @f4 0x1410a0df0  game/ai/combat/CombatTargetMap.h:61
namespace ns_CombatTargetLocation_QTargetID {
struct CombatTargetLocation
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int hOwner;
    int uiTargetID;
    int QTargetID() const;
};
int CombatTargetLocation::QTargetID() const
{
    return uiTargetID;
}
}   // namespace ns_CombatTargetLocation_QTargetID

// @f4 0x1410a0e00  game/ai/combat/CombatTargetMap.h:118
namespace ns_CombatTargetLocationSearch_QTargetID {
struct CombatTargetLocationSearch
{
    int unk00;
    int unk04;
    int m_uiRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int GoalTriangleKeyArray_iAllocSize;
    int unk24;
    int GoalTriangleKeyArray_iSize;
    int unk2c;
    int unk30;
    int unk34;
    int GoalLocationArray_iAllocSize;
    int unk3c;
    int GoalLocationArray_iSize;
    int unk44;
    int hActor;
    int hTarget;
    int uiTargetID;
    int QTargetID() const;
};
int CombatTargetLocationSearch::QTargetID() const
{
    return uiTargetID;
}
}   // namespace ns_CombatTargetLocationSearch_QTargetID

// @f4 0x1410a0e10  game/ai/combat/CombatTargetMap.h:186
namespace ns_CombatTargetArc_QTargetLocation {
class CombatTargetLocation;
struct CombatTargetArc {
    uint64_t unk00;
    uint64_t unk08;
    CombatTargetLocation* pTargetLocation;
    CombatTargetLocation* QTargetLocation();
};

CombatTargetLocation* CombatTargetArc::QTargetLocation() {
    return pTargetLocation;
}
}   // namespace ns_CombatTargetArc_QTargetLocation

// @f4 0x1410a0e20  bscore/BSTScatterTable.h:163
class CombatTargetReservation;
template BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry* BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::QTerminatorAddr();

// @f4 0x1410a0e30  bscore/BSTScatterTable.h:1616
class CombatTargetReservation;
template CombatTargetReservation* const& BSTScatterTableDefaultKVStorage<unsigned int, CombatTargetReservation*>::QValue() const;

// @f4 0x1410a0e40  bscore/BSTScatterTable.h:78
class CombatTargetReservation;
template CombatTargetReservation* const& BSTScatterTableEntry<unsigned int, CombatTargetReservation*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1410a0e50  game/ai/combat/CombatTargetMap.h:36
struct C {
    unsigned char pad00;
    unsigned char pad01;
    unsigned char pad02;
    unsigned char pad03;
    float fWidth;
};

float CombatTargetLocationAngle_QWidth(C* self)
{
    return self->fWidth;
}

// @f4 0x1410a1030  bscore/BSTScatterTable.h:916
class CombatTargetReservation;
template void BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::Rehash();

// @f4 0x1410a1160  bscore/BSTArray.inl:1040
template void BSTArray<CombatTargetArc, BSScrapArrayAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x1410a11d0  bscore/BSTArray.inl:1040
template void BSTArray<CombatTargetArc, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x1410a1230  bscore/bsthashmap.h:238
class CombatTargetReservation;
template bool BSTHashMap<unsigned int, CombatTargetReservation*>::MapBase::Remove(const unsigned int&);

// @f4 0x1410a1280  bscore/BSTScatterTable.h:691
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::Remove(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int, const unsigned int&);

// @f4 0x1410a12a0  bscore/BSTScatterTable.h:1159
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::RemoveImpl(const unsigned int&);

// @f4 0x1410a1fb0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize
template bool BSTArray<ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetAllocSize::CombatTargetArc, BSScrapArrayAllocator>::SetAllocSize(unsigned int);

// @f4 0x1410a1ff0  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize
template bool BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetAllocSize::CombatTargetArc, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x1410a2030  bscore/BSTArray.inl:451
namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize {
struct CombatTargetLocationAngle {
    uint64_t f[2];   // size 0x10
};
}   // namespace ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize
template bool BSTArray<ns_BSTArray_CombatTargetLocationAngle_BSScrapArrayAllocator_SetAllocSize::CombatTargetLocationAngle, BSScrapArrayAllocator>::SetAllocSize(unsigned int);

// @f4 0x1410a2080  bscore/BSTScatterTable.h:370
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableKernel::SetAt(BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*, unsigned int, BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableEntry*);

// @f4 0x1410a21d0  bscore/BSTScatterTable.h:1077
class CombatTargetReservation;
template bool BSTDefaultScatterTable<unsigned int, CombatTargetReservation*>::TableBase::SetAtImpl(const unsigned int&, CombatTargetReservation* const&);

// @f4 0x1410a22d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_SetSize {
struct CombatTargetLocationData {
    uint64_t f[4];   // size 0x20
};
}   // namespace ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_SetSize
template bool BSTArray<ns_BSTArray_CombatTargetLocationData_BSTArrayHeapAllocator_SetSize::CombatTargetLocationData, BSTArrayHeapAllocator>::SetSize(unsigned int);

// @f4 0x1410a2360  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetSize {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetSize
template bool BSTArray<ns_BSTArray_CombatTargetArc_BSScrapArrayAllocator_SetSize::CombatTargetArc, BSScrapArrayAllocator>::SetSize(unsigned int);

// @f4 0x1410a23f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetSize {
struct CombatTargetArc {
    uint64_t f[3];   // size 0x18
};
}   // namespace ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetSize
template bool BSTArray<ns_BSTArray_CombatTargetArc_BSTArrayHeapAllocator_SetSize::CombatTargetArc, BSTArrayHeapAllocator>::SetSize(unsigned int);

// @f4 0x142aba9c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatTargetMap
