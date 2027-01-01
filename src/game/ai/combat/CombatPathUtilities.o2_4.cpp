// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/BSPathingRequest.h"
#include "shared/Vector3.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRequestStraightPath.h"
#include "shared/CombatPathDestinationLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatPathingGoalPolicyFollow.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/CombatPathDestinationFollowActor.h"
#include "types/CombatPathRequestWeightedMultiGoal.h"
#include "types/CombatPathDestinationRefs.h"
#include "enums/BSCRC32.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "NiPoint3.h"
#include "BSTArray.inl"
#include "TESObjectREFR.h"
#include "shared/BSTTuple.h"
#include "BSScrapArray.h"

void CombatSharedPathT_CombatPath_GetClassType();

extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// @f4 0x14122ae50  game/ai/combat/CombatMathUtilities.h:44
namespace ns_CombatMathUtilities_LineSegment_GetPosition {
struct CombatMathUtilities_LineSegment {
    Vector3 Start;   // +0x00
    Vector3 Vector;  // +0x0c
    float fSquaredLength;         // +0x18

    float Distance(const Vector3& p) const;
};

// src: reasoned name - signed distance from a point to the plane
float CombatMathUtilities_LineSegment::Distance(const Vector3& arLocation) const {
    Vector3 diff = { arLocation.x - Start.x, arLocation.y - Start.y, arLocation.z - Start.z };
    return (diff.y * Vector.y + diff.x * Vector.x + diff.z * Vector.z) / fSquaredLength;
}
}   // namespace ns_CombatMathUtilities_LineSegment_GetPosition

// @f4 0x14122ae90  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequestFly {
__int64 GetPtr_PathingRequestFly(const __int64* aPtr)
{
    return *aPtr;
}
}   // namespace ns_GetPtr_PathingRequestFly

// @f4 0x14122aea0  bssystem/BSTSmartPointer.h:74
__int64 GetPtr_PathingRequestFlyAction(const __int64* aPtr)
{
    return *aPtr;
}

// @f4 0x14122aeb0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequestFlyHover {
__int64 GetPtr_PathingRequestFlyHover(const __int64* aPtr)
{
    return *aPtr;
}
}   // namespace ns_GetPtr_PathingRequestFlyHover

// @f4 0x14122aec0  bssystem/BSTSmartPointer.h:74
__int64 GetPtr_PathingRequestFlyLand(const __int64* aPtr)
{
    return *aPtr;
}

// @f4 0x14122aed0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequestFlyOrbit {
__int64 GetPtr_PathingRequestFlyOrbit(const __int64* aPtr)
{
    return *aPtr;
}
}   // namespace ns_GetPtr_PathingRequestFlyOrbit

void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFollow();

extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// @f4 0x14122c380  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
// Hash a string into `hash` (BSCRC32 of a C string).
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch {
    char pad000[0x238];
    char pSearch[8];  // 238

    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch::CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(uint32_t typeId)
{
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && this != NULL)
    {
        return pSearch;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14122c400  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
// The function-local static type id of "CombatPathingSearchPolicyStandard" and its guard bits.
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
// Hash a string into `hash` (BSCRC32 of a C string).
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

// Stand-in for CombatNavmeshSearchT<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyTunnel<...Standard>>.
struct NavmeshSearch {
    char pad000[0x238];
    char pSearch[8];  // 238

    void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(uint32_t typeId);
};

// src: RTTI - CombatNavmeshSearchT<...>, virtual function slot 9: the CombatPathingSearchPolicyStandard part when
// asked for its type id, else null.
void* NavmeshSearch::CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(uint32_t typeId)
{
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = hash;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && this != NULL)
    {
        return pSearch;
    }
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard

// @f4 0x14122c490  bscore/BSTArray.inl:1486
template bool BSTArray<BSTTuple3<unsigned int,float,NiPoint3>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);

// @f4 0x14122c4d0  bscore/BSTArray.inl:1486
template bool BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,float>, BSTArrayHeapAllocator>::InitialReserve(unsigned int);

// @f4 0x14122c510  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSWorldLocation {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BGSWorldLocation(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BGSWorldLocation(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_InitialReserve_BGSWorldLocation

// @f4 0x14122c550  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_BSTTuple3 {
struct BSTTuple3_unsigned_int_float_NiPoint3
{
    BSTTuple3_unsigned_int_float_NiPoint3(const BSTTuple3_unsigned_int_float_NiPoint3& other) : First(other.First), Second(other.Second), Third_x(other.Third_x), Third_y(other.Third_y), Third_z(other.Third_z) {}

    uint32_t First;
    float Second;
    float Third_x;
    float Third_y;
    float Third_z;
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_BSTTuple3(Array* array, uint32_t aiIndex, const BSTTuple3_unsigned_int_float_NiPoint3* aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t capacity = array->capacity;
    bool bres = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, capacity, aiIndex, sizeof(BSTTuple3_unsigned_int_float_NiPoint3));
    if (bres)
        new (&((BSTTuple3_unsigned_int_float_NiPoint3*)array->data)[aiIndex]) BSTTuple3_unsigned_int_float_NiPoint3(*aValue);
    return bres;
}
}   // namespace ns_BSTArray_Insert_BSTTuple3

// @f4 0x14122c5f0  bscore/BSTArray.inl:745
namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert {
struct ScratchHeap;
struct Entry
{
    uint32_t id;
    uint32_t flags;
    uint32_t first;
    uint32_t count;

    Entry(const Entry& source)
        : id(source.id), flags(source.flags), first(source.first), count(source.count)
    {
    }
};

class BSScrapArrayAllocator
{
public:
    ScratchHeap* heap;
    Entry* entries;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

struct ScrapArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* count, ScrapAllocatorFunctor* allocator, Entry* entries,
                   uint32_t capacity, uint32_t position, uint32_t elementSize);

bool BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert(ScrapArray* array, uint32_t aiIndex, const Entry& aValue)
{
    ScrapAllocatorFunctor allocator(array);
    const bool bres = BSTArrayBase_InsertUninitialized(&array->count, &allocator, array->entries, array->capacity, aiIndex, sizeof(Entry));
    if (bres)
        new (array->entries + aiIndex) Entry(aValue);
    return bres;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_float_BSScrapArrayAllocator_Insert

// @f4 0x14122c680  bscore/BSTArray.inl:1024
template bool BSTArray<BSTTuple3<unsigned int,float,NiPoint3>, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);

// @f4 0x14122c6c0  bscore/BSTArray.inl:1024
template bool BSTArray<BSTTuple<NiPoint3,float>, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);

// @f4 0x14122c700  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
extern "C" int CombatPathingGoalPolicyFollow_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct CombatNavmeshSearchT {
    uint8_t unk000[0x1c0];
    void* pAlternateGoalNode;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, void* apNode)
{
    int result = CombatPathingGoalPolicyFollow_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x14122c770  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard {
extern "C" int CombatPathingGoalPolicyFollow_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct CombatNavmeshSearchT {
    uint8_t unk000[0x1c0];
    void* pAlternateGoalNode;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* self, void* apNode)
{
    int result = CombatPathingGoalPolicyFollow_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard
