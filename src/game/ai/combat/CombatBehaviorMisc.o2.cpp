// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <type_traits>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "shared/AStarNode.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BehaviorThread.h"
#include "shared/CombatBehaviorBranch.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/RefCounted.h"
#include "shared/SetEntry.h"
#include "shared/SetTable.h"
#include "shared/CombatObjectBase.h"
#include "shared/FixedString.h"
#include "ActorState.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BSPathingSolution.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatUnreachableTarget.h"
#include "BSFixedString.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/CombatBehaviorTreeNode.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"
#include "types/CombatNavmeshSearch.h"
#include "shared/CombatBehaviorStack.h"
#include "types/CombatBehaviorThread.h"
#include "layout/BSPathingSolution.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSTScatterTableKernel_BSPointerHandle_Actor_AITimeStamp.h"
#include "layout/BSTSmartPointer_BSPathingSolution.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "layout/CombatNavmeshSearch.h"
#include "layout/CombatPathBuilder.h"
#include "layout/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "BSTArray.inl"

// @f4 0x14117c390  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorFlankDistant)
// Virtual function slot 3: release the two refcounted pointers of the last
// sixteen-byte element of a byte buffer and drop that element.

struct RefObject {
    virtual void slot0();
    virtual void Release();  // vtable slot 1
    long refCount;           // +0x8
    void DecRef() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            Release();
    }
};

struct ObjectList {
    uint8_t* Stack_pBuffer;      // +0x0
    uint32_t Stack_uiBufferSize;  // +0x8
    uint32_t Stack_uiSize;  // +0xc
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Exit(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->Stack_pBuffer + (list->Stack_uiSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->Stack_uiSize -= 16;
}

// @f4 0x14117c3f0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
    virtual bool unk00();
    virtual bool GetType();
    virtual bool CopyTo();
    virtual bool Write();
    virtual bool Read();
    virtual bool CheckValid();
    virtual bool PrintDebugText();
    virtual bool UpdateRequest();
    virtual bool SetupSearch();
    virtual bool StartSearch();
    virtual bool FinishSearch(void* owner);
};

struct CombatNavmeshSearchT
{
    char unk00[0x170];
    CombatPathingRequest* spRequest;
    char unk178[0x50];
    int eState;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self)
{
    if (!self->spRequest->FinishSearch(self))
        self->eState = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14117c420  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x14117c450  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x14117c480  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual void StartSearch();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x14117c4d0  bscore/BSTArray.inl:481
template const CombatUnreachableTarget& BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator>::GetAt(unsigned int) const;

// @f4 0x14117c4e0  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_Actor_AITimeStamp {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp(void*, const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >&, AITimeStamp&);

void BSTHashMapBase_GetAt_Actor_AITimeStamp(Object* apArg1, const BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >& aKey, AITimeStamp& aValue)
{
    BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp(&apArg1->m8, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_AITimeStamp

// @f4 0x14117c4f0  bscore/BSTScatterTable.h:301
struct HashEntry1581f0 {
    uint32_t Key;
    uint32_t Value;
    HashEntry1581f0* pNext;
};

struct HashTable1581f0 {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry1581f0* pTerminator;
};

HashEntry1581f0* BSTScatterTableKernel_GetAt_Actor_AITimeStamp(HashTable1581f0* table, HashEntry1581f0* buckets, uint32_t hash, layout::BSPointerHandle_Actor* key)
{
    HashEntry1581f0* found = 0;
    if (buckets != 0) {
        HashEntry1581f0* pentry = &buckets[(table->uiSize - 1) & hash];
        if (pentry != 0 && pentry->pNext != 0) {
            uint32_t wanted = key->iBits;
            do {
                if (pentry->Key == wanted) {
                    found = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != 0 && pentry != table->pTerminator);
        }
    }
    return found;
}

// @f4 0x14117c540  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp(const void* table, const uint32_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *aKey) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *aValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor_AITimeStamp

// @f4 0x14117c5d0  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindValidLocation();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindValidLocation(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindValidLocation();
}

// @f4 0x14117c5e0  game/ai/combat/combatpathingrequestgeneric.h:62
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyReturnToCombatArea(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyReturnToCombatArea(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || ((self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || ((self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
                BSCRC32::GenerateCRC(*&home_18, (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
            BSCRC32::GenerateCRC(*&home_10, (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        BSCRC32::GenerateCRC(*&home_8, (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}

// @f4 0x14117c6c0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatState {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatState;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatState();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatState()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatState & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatState |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatState, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatState);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatState;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatState

// @f4 0x14117c720  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatUnreachableTargetAddedEvent {

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent();

void BSFixedString_ctor_char(BSFixedString* object, const char* name);
void atexit_atonexit(void (*function)());

BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatUnreachableTargetAddedEvent()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatUnreachableTargetAddedEvent

// @f4 0x14117c780  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCheckUnreachableTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCheckUnreachableTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCheckUnreachableTarget

// @f4 0x14117c7e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocation

// @f4 0x14117c840  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationLargeActor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationLargeActor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationLargeActor

// @f4 0x14117c8a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationOnNavmesh {
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh[];
extern unsigned CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh();

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::GetClassType // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationOnNavmesh()
{
    unsigned guard = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh;
    if ((guard & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh = guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x14117c900  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorReturnToCombatArea {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorReturnToCombatArea()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorReturnToCombatArea

extern uint32_t CombatPathT_local_static_guard_12;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
uint32_t CombatSharedPathT_CombatPath_GetClassType();
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea()
{
    if ((CombatPathT_local_static_guard_12 & 1) == 0) {
        CombatPathT_local_static_guard_12 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyReturnToCombatArea;
}

// @f4 0x14117d240  game/ai/combat/CombatBehaviorMisc.h:266
namespace ns_CombatDisableActionController_GetClassType {
extern uint32_t CombatDisableActionController_GetClassType_local_static_guard, CombatDisableActionController_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatDisableActionController; caches the registered type ID.
uint32_t CombatDisableActionController_GetClassType() {
    if (!(CombatDisableActionController_GetClassType_local_static_guard & 1)) {
        CombatDisableActionController_GetClassType_local_static_guard |= 1;
        return CombatDisableActionController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatDisableActionController");
    }
    return CombatDisableActionController_GetClassType_uiclassType;
}
}   // namespace ns_CombatDisableActionController_GetClassType

// @f4 0x14117d280  game/ai/combat/CombatBehaviorMisc.cpp:769
namespace ns_CombatPathingGoalPolicyFindValidLocation_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindValidLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindValidLocation()
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindValidLocation_GetClassType

// @f4 0x14117d2d0  game/ai/combat/CombatBehaviorMisc.cpp:607
namespace ns_CombatPathingGoalPolicyReturnToCombatArea_GetClassType {
extern unsigned int CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyReturnToCombatArea", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyReturnToCombatArea()
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyReturnToCombatArea_GetClassType

// @f4 0x14117d360  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct NavmeshSearch;

struct CombatPathingGoalPolicy {
    NavmeshSearch* pSearch;
};

struct NavmeshSearch {
    std::aligned_storage<0x1d0, 8>::type searchState;
    CombatPathingGoalPolicy goalPolicy;
};

extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t seed, uint32_t flags);

inline uint32_t FindValidLocationId()
{
    const uint32_t guard = CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
    if (!(guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard = guard | 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;
}

CombatPathingGoalPolicy* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation(NavmeshSearch* search, uint32_t auiType)
{
    if (FindValidLocationId() == auiType && search)
        return &search->goalPolicy;
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14117d3e0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindValidLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindValidLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyFindValidLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x14117d460  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x14117d4e0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy {
    uint32_t unk00;
};

struct CombatPathRequest : CombatPathRequestData, CombatPathingGoalPolicy {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyReturnToCombatArea_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x14117d560  bscore/BSTScatterTable.h:236
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* pNext;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_Actor_AITimeStamp(HashTable* table, HashEntry* apTable)
{
    HashEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            HashEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}

void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindValidLocation();

// @f4 0x14117edd0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_AITimeStamp {
// BSTScatterTableKernel_GetOccupied_AITimeStamp: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t unk00;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_AITimeStamp(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_AITimeStamp

extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// @f4 0x14117f670  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
// The cached id and its one-time-init state.  src: reasoned name
extern "C" int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" unsigned int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

// Resolves a named policy id.  src: reasoned name
void BSCRC32_GenerateCRC_char_ForceCaseMode(int* aOut, const char* aName, unsigned int aFlags, unsigned int aMode);

// Returns the policy record at +0x1E8 when the id matches.
// src: reasoned name
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(void* aObject, int aId)
{
    int id;
    if ((CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        int value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&value, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = value;
        id = value;
    }
    else
    {
        id = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (id == aId && aObject != NULL)
        return (char*)aObject + 0x1E8;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x14117f6f0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
// Cached policy type IDs for the combat pathing templates. Bit 0 of the flags
// word marks that the search-policy ID has been resolved.  src: RTTI owner
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;   // flags: bit 1 -> search policy ID resolved
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;        // cached CombatPathingSearchPolicyStandard ID

// Resolves a named pathing policy type into its runtime ID.  src: callee list
void BSCRC32_GenerateCRC_char_ForceCaseMode(int* outId, const char* policyName, int unused1, int unused2);

// Virtual slot 9 of CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation,
// CombatPathingSearchPolicyStandard> (src: RTTI in the pack).  Returns the
// embedded search-policy object when its type ID matches the requested ID.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(void* thisPtr, int requestedId)
{
    int policyId;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1u)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1u;
        int resolved = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&resolved, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = resolved;
        policyId = resolved;
    } else {
        policyId = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }

    if (policyId != requestedId || !thisPtr)
        return nullptr;

    return (char*)thisPtr + 0x1e8;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x14117f770  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x14117f7f0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x210];
    uint8_t unknown210;
};

extern int CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyStandard", 0, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown210;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x14117f870  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatState {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatState;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatState();

void* CombatBehaviorTreeConditionalNode_GetType_CombatState()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatState & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatState |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatState, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatState);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatState;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatState

// @f4 0x14117f8d0  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatUnreachableTargetAddedEvent()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatUnreachableTargetAddedEvent |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
}

// @f4 0x14117f930  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCheckUnreachableTarget {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCheckUnreachableTarget()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCheckUnreachableTarget |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorCheckUnreachableTarget

// @f4 0x14117f990  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocation |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_GetType

// @f4 0x14117f9f0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationLargeActor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationLargeActor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationLargeActor |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationLargeActor

// @f4 0x14117fa50  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationOnNavmesh {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationOnNavmesh()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindValidLocationOnNavmesh |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x14117fab0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorReturnToCombatArea {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorReturnToCombatArea()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReturnToCombatArea |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorReturnToCombatArea

// @f4 0x14117fb30  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(layout::BSTScatterTableKernel_BSPointerHandle_Actor_AITimeStamp* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x14117fb50  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(layout::BSTScatterTableKernel_BSPointerHandle_Actor_AITimeStamp* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x14117fb70  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_AITimeStamp(layout::BSTScatterTableKernel_BSPointerHandle_Actor_AITimeStamp* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}

// @f4 0x14117ff00  game/ai/combat/CombatBehaviorMisc.cpp:738
namespace ns_CombatBehaviorTreeFindValidLocation_Initialize {
struct CombatBehaviorTreeFindValidLocation;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(CombatBehaviorTreeFindValidLocation*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}

struct ActorReference { virtual ~ActorReference(); };
typedef bool (Actor::*ActorTest)() const;
struct ActorExpression { ActorTest test; };
struct ConstantNode : TreeNode { TreeNode* child; int value; };
struct ActorNode : TreeNode { TreeNode* child; ActorExpression expression; };
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationOnNavmesh;
extern const char CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationLargeActor;
extern const char CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorFindValidLocation_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_ConditionalChildSelector;

void CombatBehaviorTreeFindValidLocation_Initialize(CombatBehaviorTreeFindValidLocation* tree)
{
    ActorExpression largeActor = { &Actor::IsOnInvalidTriangle };
    ActorExpression generalActor = { &Actor::IsOnWaterTriangle };
    TreeNode* navmesh;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationOnNavmesh;
        navmesh = storage;
    } else {
        navmesh = 0;
    }
    ConstantNode* navmeshValue;
    if (ConstantNode* storage = AllocateNode<ConstantNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeValueNodeT_unsigned_int_int_vftable;
        storage->child = navmesh;
        storage->value = 1;
        navmeshValue = storage;
    } else {
        navmeshValue = 0;
    }
    FixedString navmeshText;
    BSFixedString_operator_assign_2(&navmesh->name, BSFixedString_ctor_char(&navmeshText, "Find Valid Navmesh Location"));
    BSFixedString_dtor(&navmeshText);
    char navmeshLabel[260];
    FormatTextBuffer(navmeshLabel, sizeof(navmeshLabel), "ValueNode - %s", "Find Valid Navmesh Location");
    TreeBranch navmeshBranch;
    CombatBehaviorTree_AddNode(&navmeshBranch, navmeshLabel, navmeshValue);
    TreeNode* large;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFindValidLocationLargeActor;
        large = storage;
    } else {
        large = 0;
    }
    ActorNode* largeValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = large;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
        storage->expression = largeActor;
        largeValue = storage;
    } else {
        largeValue = 0;
    }
    FixedString largeText;
    BSFixedString_operator_assign_2(&large->name, BSFixedString_ctor_char(&largeText, "Find Valid Large Actor Location"));
    BSFixedString_dtor(&largeText);
    char largeLabel[260];
    FormatTextBuffer(largeLabel, sizeof(largeLabel), "ValueNode - %s", "Find Valid Large Actor Location");
    TreeBranch largeBranch;
    CombatBehaviorTree_AddNode(&largeBranch, largeLabel, largeValue);
    TreeNode* general;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorFindValidLocation_vftable;
        general = storage;
    } else {
        general = 0;
    }
    ActorNode* generalValue;
    if (ActorNode* storage = AllocateNode<ActorNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->child = general;
        storage->dispatch = &CombatBehaviorTreeValueNodeT_vftable_Actor_bool;
        storage->expression = generalActor;
        generalValue = storage;
    } else {
        generalValue = 0;
    }
    FixedString generalText;
    BSFixedString_operator_assign_2(&general->name, BSFixedString_ctor_char(&generalText, "Find Valid Location"));
    BSFixedString_dtor(&generalText);
    char generalLabel[260];
    FormatTextBuffer(generalLabel, sizeof(generalLabel), "ValueNode - %s", "Find Valid Location");
    TreeBranch generalBranch;
    CombatBehaviorTree_AddNode(&generalBranch, generalLabel, generalValue);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_ConditionalChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeBranch* branches = CombatBehaviorTree_TreeBuilder_operator_comma(&generalBranch, &largeBranch);
    branches = CombatBehaviorTree_TreeBuilder_operator_comma(branches, &navmeshBranch);
    TreeBranch selectorBranch;
    TreeBranch* root = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch, "Find Valid Location Selector", selector), branches);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(root));
    selectorBranch.Release();
    generalBranch.Release();
    largeBranch.Release();
    navmeshBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeFindValidLocation_Initialize

// @f4 0x1411803c0  game/ai/combat/CombatBehaviorMisc.cpp:579
namespace ns_CombatBehaviorTreeReturnToCombatArea_Initialize {
class CombatBehaviorTreeReturnToCombatArea;
struct CombatBehaviorTreeNodeObject {
    void* vtable;
};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct LocalArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void* CombatBehaviorTreeNodeObject_CombatBehaviorReturnToCombatArea_vftable[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNodeObject* object);
void* CombatBehaviorTree_AddNode(LocalArray* array, const char* name, CombatBehaviorTreeNodeObject* object);
void* CombatBehaviorTree_TreeBuilder_GetNode(void* element);
void CombatBehaviorTree_CreateTree(void* target, void* element);

void CombatBehaviorTreeReturnToCombatArea_Initialize(CombatBehaviorTreeReturnToCombatArea* target)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNodeObject* object =
        (CombatBehaviorTreeNodeObject*)((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x28, 0, false);
    if (object) {
        CombatBehaviorTreeNode_ctor(object);
        object->vtable = CombatBehaviorTreeNodeObject_CombatBehaviorReturnToCombatArea_vftable;
    } else {
        object = 0;
    }

    LocalArray array;
    void* element = CombatBehaviorTree_AddNode(&array, "Return To Combat Area", object);
    void* result = CombatBehaviorTree_TreeBuilder_GetNode(element);
    CombatBehaviorTree_CreateTree(target, result);
    array.Destroy();
}
}   // namespace ns_CombatBehaviorTreeReturnToCombatArea_Initialize

// @f4 0x1411804a0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    uint64_t unk00;
    CombatNavmeshSearchNode unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct CombatNavmeshSearchT
{
    uint8_t pad[0x1c0];
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pAlternateGoalNode;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyFindValidLocation_IsGoal(SearchState* state, CombatNavmeshSearchNode* payload);
void CombatNavmeshSearch_AddWaypoint(CombatNavmeshSearchT* self, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* node);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(CombatNavmeshSearchT* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* apNode)
{
    uint32_t eresult = CombatPathingGoalPolicyFindValidLocation_IsGoal(&self->unk1D0, &apNode->unk08);
    if (eresult == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (eresult == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return eresult == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141180510  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    const void* dispatch;
    CombatNavmeshSearchNode NodeData;
};

struct CombatNavmeshSearchT;

struct NavmeshGoalPolicy
{
    CombatNavmeshSearchT* pSearch;
};

struct CombatNavmeshSearchT
{
    uint8_t searchState[0x1c0];
    const AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pAlternateGoalNode;
    uintptr_t searchFlags;
    NavmeshGoalPolicy goalPolicy;

    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(const AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle& visit);
};

uint8_t CombatPathingGoalPolicyFindValidLocation_IsGoal(NavmeshGoalPolicy* policy, const CombatNavmeshSearchNode& candidate);
void CombatNavmeshSearch_AddWaypoint(CombatNavmeshSearchT* search, const AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle& visit);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(CombatNavmeshSearchT* search);

bool CombatNavmeshSearchT::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(const AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle& apNode)
{
    enum CandidateResult { Accepted = 1, Deferred = 2, UpdateSearch = 5 };
    const unsigned eresult = CombatPathingGoalPolicyFindValidLocation_IsGoal(&goalPolicy, apNode.NodeData);
    if (eresult == UpdateSearch)
    {
        CombatNavmeshSearch_AddWaypoint(this, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    }
    else if (eresult == Deferred)
    {
        pAlternateGoalNode = &apNode;
    }
    return eresult == Accepted;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x141180580  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct SearchNode;

// Goal policy of the search (return to the combat area); classifies a node's location.
struct GoalPolicy {
    uint8_t CombatPathingGoalPolicyReturnToCombatArea_IsGoal(const void* location);
};

// Navmesh search node: the location starts at +0x08.
struct SearchNode {
    void* unk00;
    uint8_t NodeData[0x28];
};

// Combat navmesh search: the found node at +0x1c0, the goal policy at +0x1d0.
struct CombatNavmeshSearchT {
    void CombatNavmeshSearch_AddWaypoint(SearchNode* node);
    void AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(SearchNode* node);

    uint8_t unk00[0x1c0];
    SearchNode* pAlternateGoalNode;
    void* unk1c8;
    GoalPolicy goal;
};

bool CombatNavmeshSearchT::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(SearchNode* apNode)
{
    int eresult = goal.CombatPathingGoalPolicyReturnToCombatArea_IsGoal(apNode->NodeData);
    if (eresult == 5) {
        CombatNavmeshSearch_AddWaypoint(apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    } else if (eresult == 2) {
        pAlternateGoalNode = apNode;
    }
    return eresult == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411805f0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct CombatPathingNodeLocation
{
    uint32_t unk00;
};

struct CombatPathingSearchNode
{
    void* unk00;
    CombatPathingNodeLocation location;
};

class CombatPathingGoalPolicyReturnToCombatArea
{
public:
    uint8_t CombatPathingGoalPolicyReturnToCombatArea_IsGoal(const CombatPathingNodeLocation* location);
};

class CombatPathingSearchPolicyStandard;

class CombatNavmeshSearch
{
public:
    void CombatNavmeshSearch_AddWaypoint(CombatPathingSearchNode* node);
    void AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch
{
public:
    bool IsGoalNode(CombatPathingSearchNode* node);
};

// Tests the node against the goal policy at +0x1d0: 5 finishes the search at this node, 2 records it as the goal.
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::IsGoalNode(
    CombatPathingSearchNode* apNode)
{
    CombatPathingGoalPolicyReturnToCombatArea* goalPolicy =
        reinterpret_cast<CombatPathingGoalPolicyReturnToCombatArea*>(reinterpret_cast<uint8_t*>(this) + 0x1d0);
    int eresult = goalPolicy->CombatPathingGoalPolicyReturnToCombatArea_IsGoal(&apNode->location);
    if (eresult == 5)
    {
        CombatNavmeshSearch_AddWaypoint(apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode();
    }
    else if (eresult == 2)
    {
        *reinterpret_cast<CombatPathingSearchNode**>(reinterpret_cast<uint8_t*>(this) + 0x1c0) = apNode;
    }
    return eresult == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x141180660  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatUnreachableTargetAddedEvent {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorEventSink_ctor_CombatBehaviorWaitForEvent_CombatUnreachableTargetAddedEvent(uint8_t* field);
void CombatFlagsT_int_LoadGame(void* destination, void* source);

struct Element
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002[2];
    uint32_t unknown004;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatUnreachableTargetAddedEvent(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorWaitForEvent_CombatUnreachableTargetAddedEvent(&element->unknown001);
        element->unknown004 = 3;
    }
    CombatFlagsT_int_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition + 4, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatUnreachableTargetAddedEvent

// @f4 0x1411806d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCheckUnreachableTarget {
struct CombatBehaviorThread;
struct Blob1;
struct Blob2;

struct CombatBehaviorThread
{
	unsigned __int64 Stack_pBuffer;
	char pad08[0x4];
	unsigned int Stack_uiSize;
	char pad10[0x110];
	unsigned int uiStackPosition;
};

struct Member1_Blob1
{
	char data[0x1];
};

struct Member2_Blob1
{
	char data[0x12];
};

#pragma pack(push, 1)
struct Blob1
{
	char pad00[0x1];
	Member1_Blob1 k1;
	Member2_Blob1 k2;
	unsigned __int64 u14;
	unsigned int u1c;
	char* p20;
	char pad28[0x8];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned int u40;
	unsigned int u44;
	unsigned int u48;
};
#pragma pack(pop)

extern char BSTScatterTableKernel_deadbeef_AITimeStamp[];
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorEventSink_ctor_CombatBehaviorCheckUnreachableTarget_CombatUnreachableTargetAddedEvent(void*);
void CombatBehaviorEventSink_ctor_CombatAreaChangedEvent(void*);
void CombatBehaviorCheckUnreachableTarget_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCheckUnreachableTarget(void*, CombatBehaviorThread* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->Stack_uiSize + 0x50;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->Stack_uiSize;
	apThread->Stack_uiSize = v0;
	Blob1* v2 = (Blob1*)(apThread->Stack_pBuffer + (unsigned __int64)v1);
	if (v2)
	{
	CombatBehaviorEventSink_ctor_CombatBehaviorCheckUnreachableTarget_CombatUnreachableTargetAddedEvent(&v2->k1);
	CombatBehaviorEventSink_ctor_CombatAreaChangedEvent(&v2->k2);
	v2->u14 = 0;
	v2->u1c = 0;
	v2->u30 = 0;
	v2->p20 = BSTScatterTableKernel_deadbeef_AITimeStamp;
	v2->u38 = 0;
	v2->u40 = 0xff7fffff;
	v2->u44 = 0xff7fffff;
	v2->u48 = 0;
	}
	CombatBehaviorCheckUnreachableTarget_LoadGame((Blob2*)(apThread->Stack_pBuffer + (unsigned __int64)apThread->uiStackPosition), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorCheckUnreachableTarget

// @f4 0x141180770  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocation {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocation(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->Stack_uiSize;
    obj->Stack_uiSize = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->Stack_pBuffer) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->Stack_pBuffer) + obj->uiStackPosition;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocation

// @f4 0x1411807f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationLargeActor {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationLargeActor(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->Stack_uiSize;
    obj->Stack_uiSize = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->Stack_pBuffer) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->Stack_pBuffer) + obj->uiStackPosition;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationLargeActor

// @f4 0x141180870  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationOnNavmesh {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationOnNavmesh(Cls* self, Cls* obj, void* apLoadGameBuffer)
{
    uint32_t ebx = obj->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->Stack_uiSize;
    obj->Stack_uiSize = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->Stack_pBuffer) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->Stack_pBuffer) + obj->uiStackPosition;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141181870  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Actor_AITimeStamp()
{
}

// @f4 0x141181880  game/ai/combat/CombatBehaviorFlowControl.inl:392
namespace ns_CombatBehaviorWaitForEventBase_ProcessEvent {
// The combat behavior thread that runs the current actor's behavior tree.  src: PC_PDB_2019 (CombatBehaviorThread)
class CombatBehaviorThread {
public:
    void Resume();  // src: PC_PDB_2019 0x1410c7de0
};

// The behavior thread of the current OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Combat behavior flags.  src: PC_PDB_2019 (CombatFlagsT<int>)
struct CombatFlagsT_int {
    bool IsSet(int flag) const { return ((static_cast<uint32_t>(Flags) >> flag) & 1) != 0; }
    void Clear(int flag) { Flags &= ~(1 << flag); }

    int Flags;
};

class CombatUnreachableTargetAddedEvent;

// A behavior branch that waits for an event and resumes the behavior thread when it arrives.
// src: PC_PDB_2019 (CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, ...>)
class CombatBehaviorWaitForEventBase {
public:
    void CombatBehaviorWaitForEventBase_ProcessEvent(const CombatUnreachableTargetAddedEvent& event);

    uint32_t unk00;
    CombatFlagsT_int Flags;
};

// ProcessEvent: if the branch is waiting, stops waiting and resumes the behavior thread.
// src: PC_PDB_2019 0x141181880
void CombatBehaviorWaitForEventBase::CombatBehaviorWaitForEventBase_ProcessEvent(const CombatUnreachableTargetAddedEvent&)
{
    if (Flags.IsSet(2)) {
        Flags.Clear(2);
        CombatBehaviorController_pCurrentThread->Resume();
    }
}
}   // namespace ns_CombatBehaviorWaitForEventBase_ProcessEvent

// @f4 0x1411818c0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT {
    uint8_t pad0[0x118];
    void* pLastSearchedNode;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* obj)
{
    return obj->pLastSearchedNode;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411818d0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc {
struct CombatNavmeshSearchT {
    uint8_t pad0[0x118];
    void* pLastSearchedNode;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc(CombatNavmeshSearchT* obj)
{
    return obj->pLastSearchedNode;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc

// @f4 0x1411818e0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT {
    uint8_t pad0[0x118];
    void* pLastSearchedNode;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* obj)
{
    return obj->pLastSearchedNode;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411818f0  game/ai/combat/CombatPathBuilder.h:372
namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc {
struct CombatNavmeshSearchT {
    uint8_t pad0[0x118];
    void* pLastSearchedNode;
};

void* CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc(CombatNavmeshSearchT* obj)
{
    return obj->pLastSearchedNode;
}
}   // namespace ns_CombatNavmeshSearchT_QCurrentNode_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc

// @f4 0x141181900  game/ai/combat/CombatBehaviorFlowControl.h:354
namespace ns_CombatBehaviorWaitForEventBase_QFlag {
struct CombatBehaviorWaitForEventBase
{
    unsigned int unk00;
    unsigned int Flags;
};
bool CombatBehaviorWaitForEventBase_QFlag(const CombatBehaviorWaitForEventBase* record, unsigned int aFlags)
{
    return (record->Flags & aFlags) != 0;
}
}   // namespace ns_CombatBehaviorWaitForEventBase_QFlag

// @f4 0x141181910  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct Object
{
    char pad[0x1d0];
    char member;        // 0x1d0
};

void* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(Object* object)
{
    return object ? &object->member : 0;
}
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141181920  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc(Obj* self) { return self ? (self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyFindValidLocation_CombatBehaviorMisc

// @f4 0x141181930  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x141181940  game/ai/combat/CombatPathBuilder.h:366
namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc(Obj* self) { return self ? (self + 0x1d0) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatBehaviorMisc

// @f4 0x141181970  shared/misc/handletypes.h:117
// Copies the 32-bit value pointed to by src into the 32-bit value pointed to
// by dst and returns dst.
void* HandleDetail_AsKeyStorage_QKey_AITimeStamp(const void* src, void* dst)
{
    *static_cast<int*>(dst) = *static_cast<const int*>(src);
    return dst;
}

// @f4 0x141181980  bscore/BSTScatterTable.h:77
// BSTScatterTableEntry_QKey_AITimeStamp: copies the 32-bit value the first pointer refers to into the
// one the second pointer refers to, and returns the destination pointer.
int *BSTScatterTableEntry_QKey_AITimeStamp(int *pSrc, int *pDst)
{
    *pDst = *pSrc;
    return pDst;
}

// @f4 0x141181990  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (self + 0x1e8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411819a0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(Obj* self) { return self ? (self + 0x1e8) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411819b0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(Obj* self) { return self ? (self + 0x210) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411819c0  game/ai/combat/CombatPathBuilder.h:367
namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct Obj {
    char m_pad[1];
};
Obj* CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(Obj* self) { return self ? (self + 0x210) : 0; }
}   // namespace ns_CombatNavmeshSearchT_QSearchPolicy_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x1411819f0  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_AITimeStamp {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_AITimeStamp(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_AITimeStamp

// @f4 0x141181a00  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_AITimeStamp {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_AITimeStamp(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_AITimeStamp

// @f4 0x141181a10  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_AITimeStamp {
extern char BSTScatterTableKernel_deadbeef_AITimeStamp;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_AITimeStamp() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_AITimeStamp() const
{
    return &BSTScatterTableKernel_deadbeef_AITimeStamp;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_AITimeStamp

// @f4 0x141181a20  game/ai/combat/CombatState.h:170

// src: reasoned layout from this function: an array (its data first)
struct CombatState {
    CombatUnreachableTarget* UnreachableTargetArray_pBuffer;   // 00
    CombatUnreachableTarget* QUnreachableTarget(uint32_t index);
};

// src: PDB 1.10.155 (name). Returns the address of the element at the index.
CombatUnreachableTarget* CombatState::QUnreachableTarget(uint32_t index)
{
    return &UnreachableTargetArray_pBuffer[index];
}

// @f4 0x141181a30  game/ai/combat/CombatState.h:169
struct UnknownRecord
{
    int unk00;
    int unk04;
    int UnreachableTargetArray_iAllocSize;
    int unk0c;
    int UnreachableTargetArray_iSize;
};
int CombatState_QUnreachableTargetCount(const UnknownRecord* record)
{
    return record->UnreachableTargetArray_iSize;
}

// @f4 0x141181a40  shared/misc/handletypes.h:118
namespace ns_HandleDetail_AsKeyStorage_QValue_AITimeStamp {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x4];
};

void* HandleDetail_AsKeyStorage_QValue_AITimeStamp(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_HandleDetail_AsKeyStorage_QValue_AITimeStamp

// @f4 0x141181a50  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_AITimeStamp {
struct UnkObject {
    uint32_t Key;
    unsigned char Value[0x4];
};

void* BSTScatterTableEntry_QValue_AITimeStamp(UnkObject* self) {
    return self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_AITimeStamp

// @f4 0x141181e00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_Actor_AITimeStamp {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_Actor_AITimeStamp
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(Table_BSTScatterTableBase_Rehash_Actor_AITimeStamp* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_Actor_AITimeStamp(Table_BSTScatterTableBase_Rehash_Actor_AITimeStamp* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Actor_AITimeStamp

// @f4 0x141181f50  game/ai/combat/CombatState.h:171
// A 40-byte array element.
struct ArrayEntry40
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// A BSTArray of 40-byte elements: the heap block, then the count.
struct ArrayEntry40Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	void CombatState_RemoveUnreachableTarget(uint32_t a_index);
};

// Removes the element at a_index, moving the ones after it down.
void ArrayEntry40Array::CombatState_RemoveUnreachableTarget(uint32_t a_index)
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, a_index, a_index + 1, base.size - a_index - 1, sizeof(ArrayEntry40));
		--base.size;
	}
}

// @f4 0x141181fa0  game/ai/combat/CombatBehaviorTreeNode.inl:59
struct FrameValueStack {
    uint8_t* Stack_pBuffer;          // 00
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;         // 120
};

class FrameValueArgument;
void CombatFlagsT_int_SaveGame(void* value, FrameValueArgument* argument);   // works on the frame's value at +4

// src: the function's name is not known. Passes the current frame's +4 value and the third argument to CombatFlagsT_int_SaveGame.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatUnreachableTargetAddedEvent(void* owner, FrameValueStack* stack, FrameValueArgument* argument)
{
    CombatFlagsT_int_SaveGame(stack->Stack_pBuffer + (static_cast<uint64_t>(stack->uiStackPosition) + 4), argument);
}

// @f4 0x141181fc0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* Stack_pBuffer;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t uiStackPosition;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorCheckUnreachableTarget_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorCheckUnreachableTarget(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorCheckUnreachableTarget_SaveGame(static_cast<char*>(source->Stack_pBuffer) + source->uiStackPosition, arg);
}

// @f4 0x141181fe0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocation {
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocation(void* apUnused, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(reinterpret_cast<char*>(apThread->Stack.pBuffer) + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocation

// @f4 0x141182000  game/ai/combat/CombatBehaviorTreeNode.inl:59
void CombatObjectT_Save_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationLargeActor(void* apUnused, CombatBehaviorThread* apThis, void* apArg)
{
	CombatObjectT_Save_CombatObject(apArg, *reinterpret_cast<void**>(reinterpret_cast<char*>(apThis->Stack.pBuffer) + apThis->uiStackPosition));
}

// @f4 0x141182020  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh {
struct CombatBehaviorThread
{
	char* Stack_pBuffer;          // 00
	void* unk008;
	void* unk010;
	void* StackFrameArray_ExtendedBuffer_Core_Buffer;
	void* unk020;
	void* unk028;
	void* unk030;
	void* unk038;
	void* unk040;
	void* unk048;
	void* unk050;
	void* unk058;
	void* unk060;
	void* unk068;
	void* unk070;
	void* unk078;
	void* unk080;
	void* unk088;
	void* unk090;
	void* unk098;
	void* unk0A0;
	void* unk0A8;
	void* unk0B0;
	void* unk0B8;
	void* unk0C0;
	void* unk0C8;
	void* unk0D0;
	void* unk0D8;
	void* unk0E0;
	void* unk0E8;
	void* unk0F0;
	void* unk0F8;
	void* unk100;
	void* unk108;
	void* unk110;
	void* unk118;
	unsigned int uiStackPosition; // 120: byte offset of the value inside m_data
};

void* CombatObjectT_Save_CombatObject(void* a_target, void* a_value);

struct ValueHandler
{
	void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh(CombatBehaviorThread* a_block, void* a_target);
};

void ValueHandler::CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh(CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(apThread->Stack_pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141182040  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorReturnToCombatArea {
struct SavedObject;
struct BGSSaveFormBuffer;
struct RecordSerializer;

struct SavedObjectPair {
    SavedObject* first;
    SavedObject* second;
};

struct CombatBehaviorThread {
    const uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    std::aligned_storage<0x110, 8>::type StackFrameArray;
    uint32_t uiStackPosition;
};

void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* buffer, const SavedObject* object);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorReturnToCombatArea(RecordSerializer*, const CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    const auto* pair = reinterpret_cast<const SavedObjectPair*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pair->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, pair->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorReturnToCombatArea

// @f4 0x141182990  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavMesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavMesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool StartSearch(CombatNavmeshSearch* search);   // +0x48
    virtual bool FinishSearch(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float ActorAttributes_fRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, ActorAttributes_fRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != BSContainer::Continue) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182990
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE eresult = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->StartSearch(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                eresult = STATE_SUCCESS;
            } else {
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : NONE;
                if (eresult == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = STATE_SUCCESS;
                }
            }
            if (eresult == ::CombatNavmeshSearch::FINISHED && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    eresult = STATE_FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141182c40  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavMesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavMesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool StartSearch(CombatNavmeshSearch* search);   // +0x48
    virtual bool FinishSearch(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float ActorAttributes_fRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, ActorAttributes_fRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != BSContainer::Continue) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindValidLocation {
public:
    uint8_t unk00[0x8];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182c40
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE eresult = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->StartSearch(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                eresult = STATE_SUCCESS;
            } else {
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : NONE;
                if (eresult == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = STATE_SUCCESS;
                }
            }
            if (eresult == ::CombatNavmeshSearch::FINISHED && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    eresult = STATE_FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141182ef0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavMesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavMesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool StartSearch(CombatNavmeshSearch* search);   // +0x48
    virtual bool FinishSearch(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float ActorAttributes_fRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, ActorAttributes_fRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != BSContainer::Continue) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141182ef0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE eresult = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->StartSearch(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                eresult = STATE_SUCCESS;
            } else {
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : NONE;
                if (eresult == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = STATE_SUCCESS;
                }
            }
            if (eresult == ::CombatNavmeshSearch::FINISHED && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    eresult = STATE_FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411831a0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavMesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavMesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_40b3a849(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_40b3a849(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool StartSearch(CombatNavmeshSearch* search);   // +0x48
    virtual bool FinishSearch(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float ActorAttributes_fRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, ActorAttributes_fRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_40b3a849(spSearchArea->Shapes, fn) != BSContainer::Continue) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        NONE = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyReturnToCombatArea {
public:
    uint8_t unk00[0x30];
    NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411831a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE eresult = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->StartSearch(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                eresult = STATE_SUCCESS;
            } else {
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : NONE;
                if (eresult == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    eresult = STATE_SUCCESS;
                }
            }
            if (eresult == ::CombatNavmeshSearch::FINISHED && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->GoalLocation;
                if (NodeArray.size == 1) {
                    NodeArray.Add(NodeArray[0]);
                }
                CombatPathingRequest* req = spRequest;
                float radius = pBuilder->GetActorRadius();
                if (req->CheckSearchArea(goalLocation) &&
                    !req->CheckLocationBlocked(goalLocation, radius)) {
                    NodeArray[NodeArray.size - 1].Location = goalLocation;
                } else {
                    eresult = STATE_FAILED;
                }
            }
        }
        eState = eresult;
    }

    if (eState != NONE && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x141183900  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2 {
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!phead->next) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
    SetEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = phead->next;
        phead->next = freeEntry;
    } else {
        while (pcoll->next != phead) {
            pcoll = pcoll->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->next = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2

// @f4 0x141183a90  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_Actor_AITimeStamp(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_Actor_AITimeStamp(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatBehaviorMisc_2

// @f4 0x141183bc0  game/ai/combat/CombatState.h:174
namespace ns_CombatState_SetUnreachableTarget {
struct CombatState;
struct Actor;
struct BGSWorldLocation;

void CombatState_ModifyUnreachableTargetDistance(CombatState* state, Actor* target, const BGSWorldLocation* location,
                  float distance, bool add);

void CombatState_SetUnreachableTarget(CombatState* state, Actor* apTarget, const BGSWorldLocation& arTargetWorldLoc, float afDistance)
{
    CombatState_ModifyUnreachableTargetDistance(state, apTarget, &arTargetWorldLoc, afDistance, false);
}
}   // namespace ns_CombatState_SetUnreachableTarget

// @f4 0x141183c00  game/ai/combat/CombatBehaviorMisc.cpp:605
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, CombatPathingRequest*);

void CombatPathingGoalPolicyReturnToCombatArea_Setup(layout::CombatPathingGoalPolicyReturnToCombatArea* self, layout::CombatNavmeshSearch* apSearch)
{
    self->pSearch = reinterpret_cast<CombatNavmeshSearch*>(apSearch);
    CombatPathingRequest* value2 = apSearch->spRequest.pPtr;
    CombatPathingGoalPolicyLocation_SetupGoal(reinterpret_cast<uint64_t>(self), value2);
    layout::CombatNavmeshSearch* value4 = reinterpret_cast<layout::CombatNavmeshSearch*>(self->pSearch);
    layout::CombatPathBuilder* value5 = reinterpret_cast<layout::CombatPathBuilder*>(value4->pBuilder);
    layout::BSPathingSolution* value6 = value5->spSolution.pPtr;
    value6->bRequestGoalUnused = true;
}

// @f4 0x141183d60  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindValidLocation {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct CombatPathingGoalPolicyFindValidLocation {
    uint64_t pSearch;
    NiPoint3 GoalLocation;
    bool ucTraversalFlags;
};

extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" CombatPathingGoalPolicyFindValidLocation* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation(CombatNavmeshSearch* search);
extern "C" CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct CombatPathingRequestGeneric {
    uint8_t unk00[0x168];
    CombatPathingGoalPolicyFindValidLocation GoalData;
    CombatPathingSearchPolicyStandard SearchData;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool CombatPathingRequestGeneric::SetupSearch(CombatNavmeshSearch* apSearch) {
    bool bresult = CombatPathingRequest_SetupSearch(this, apSearch);
    if (bresult) {
        CombatPathingGoalPolicyFindValidLocation* pgoalPolicy = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindValidLocation(apSearch);
        if (pgoalPolicy) {
            *pgoalPolicy = GoalData;
        }
        CombatPathingSearchPolicyStandard* psearchPolicy = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (psearchPolicy) {
            *psearchPolicy = SearchData;
        }
    }
    return bresult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindValidLocation

// @f4 0x141183e10  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyReturnToCombatArea {

struct CombatPathingRequestGeneric {
    uint8_t unk000[0x168];
    uint8_t unk168[0x40];
    CombatPathingSearchPolicyStandard SearchData;
};

bool CombatPathingRequest_SetupSearch(CombatPathingRequestGeneric* owner, void* target);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea(void* target);
void CombatPathingGoalPolicyReturnToCombatArea_operator_assign(void* object, void* data);
CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(void* target);

bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyReturnToCombatArea(CombatPathingRequestGeneric* owner, void* apSearch)
{
    bool bresult = CombatPathingRequest_SetupSearch(owner, apSearch);
    if (bresult)
    {
        void* pgoalPolicy = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyReturnToCombatArea(apSearch);
        if (pgoalPolicy)
            CombatPathingGoalPolicyReturnToCombatArea_operator_assign(pgoalPolicy, owner->unk168);
        CombatPathingSearchPolicyStandard* psearchPolicy = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (psearchPolicy)
            *psearchPolicy = owner->SearchData;
    }
    return bresult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyReturnToCombatArea

// @f4 0x1411840d0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual bool StartSearch(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel(char* apThis)
{
	bool bresult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bresult && (*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->StartSearch(apThis))
		bresult = true;
	return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyTunnel

// @f4 0x141184120  game/ai/combat/CombatPathBuilder.inl:361
class OrCheckOwner;

// src: reasoned name. The checker asked when the owner has no target (virtual slot 9).
class OrCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool StartSearch(OrCheckOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. An owner with a target at +0x118 and a checker at +0x170.
class OrCheckOwner {
public:
    char unk000[0x118];
    void* pLastSearchedNode;              // 118
    char unk120[0x50];
    OrCheckChecker* spRequest;   // 170
};

// src: reasoned name (one instance of a template). Whether the owner has a target or its checker says yes.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindValidLocation_CombatPathingSearchPolicyStandard(OrCheckOwner* owner)
{
    bool bresult = owner->pLastSearchedNode != 0;
    if (!bresult && owner->spRequest->StartSearch(owner)) {
        bresult = true;
    }
    return bresult;
}

// @f4 0x141184170  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual bool StartSearch(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel(char* apThis)
{
	bool bresult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bresult && (*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->StartSearch(apThis))
		bresult = true;
	return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyTunnel

// @f4 0x1411841c0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest
{
	virtual void F0();
	virtual void GetType();
	virtual void CopyTo();
	virtual void Write();
	virtual void Read();
	virtual void CheckValid();
	virtual void PrintDebugText();
	virtual void UpdateRequest();
	virtual void SetupSearch();
	virtual bool StartSearch(void* apArg);
};

bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard(char* apThis)
{
	bool bresult = *reinterpret_cast<void**>(apThis + 0x118) != 0;
	if (!bresult && (*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->StartSearch(apThis))
		bresult = true;
	return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyReturnToCombatArea_CombatPathingSearchPolicyStandard

// @f4 0x141184210  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent(BehaviorThread* apThread)
{
    CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatUnreachableTargetAddedEvent

// @f4 0x141184220  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCheckUnreachableTarget_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget(BehaviorThread* apThread)
{
    CombatBehaviorCheckUnreachableTarget_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorCheckUnreachableTarget

// @f4 0x141184230  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindValidLocation_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update(BehaviorThread* apThread)
{
    CombatBehaviorFindValidLocation_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindValidLocation_Update

// @f4 0x141184240  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationLargeActor {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorFindValidLocation_Update(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationLargeActor(int, CombatBehaviorThread* apThread) { CombatBehaviorFindValidLocation_Update(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationLargeActor

// @f4 0x141184250  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationOnNavmesh {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorFindValidLocation_Update(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationOnNavmesh(int, CombatBehaviorThread* apThread) { CombatBehaviorFindValidLocation_Update(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141184260  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorReturnToCombatArea_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update(BehaviorThread* apThread)
{
    CombatBehaviorReturnToCombatArea_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReturnToCombatArea_Update

// @f4 0x141184270  game/ai/combat/CombatBehaviorFlowControl.inl:368
namespace ns_CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent {
class CombatUnreachableTargetAddedEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int eStatus;
    uint32_t eState;
    uint32_t Flags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return eStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x141184270
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pthread = CombatBehaviorController_pCurrentThread;
    if (pthread->GetAscendingUpdate()) {
        const bool bfailed = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bfailed && Flags.Get1()) || (!bfailed && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pthread->Flags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const>, CombatUnreachableTargetAddedEvent const>::Update();
}   // namespace ns_CombatBehaviorWaitForEventBase_Update_CombatUnreachableTargetAddedEvent

// @f4 0x1411844a0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatState {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatState(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatState(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatState

// @f4 0x1411844b0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatUnreachableTargetAddedEvent {
class CombatUnreachableTargetAddedEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatUnreachableTargetAddedEvent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<const CombatUnreachableTargetAddedEvent>>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatUnreachableTargetAddedEvent

// @f4 0x1411844c0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorCheckUnreachableTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorCheckUnreachableTarget(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}

// @f4 0x1411844d0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocation {
class CombatBehaviorFindValidLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocation(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocation

// @f4 0x1411844e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationLargeActor {
class CombatBehaviorFindValidLocationLargeActor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationLargeActor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationLargeActor

// @f4 0x1411844f0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationOnNavmesh {
class CombatBehaviorFindValidLocationOnNavmesh;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationOnNavmesh(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x141184500  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorReturnToCombatArea {
class CombatBehaviorReturnToCombatArea;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorReturnToCombatArea(CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorReturnToCombatArea

// @f4 0x142abe7c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc

// @f4 0x142abe7f0  bsmain/bspointerhandlemanager.h:614
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void BSReadWriteLock_ctor(void *object);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorMisc() { BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock); }

// @f4 0x142abe800  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc

// @f4 0x142abe810  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc

// @f4 0x142abe820  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc

// @f4 0x142abe830  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatAreaChangedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatAreaChangedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatAreaChangedEvent_uiEventID_CombatBehaviorMisc

// @f4 0x142abe850  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatBehaviorMisc

// @f4 0x142abe870  game/ai/combat/CombatBehaviorMisc.cpp:288
namespace ns_init_CheckUnreachableTargetTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeCheckUnreachableTarget {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeCheckUnreachableTarget CheckUnreachableTargetTree;
// vtable of CombatBehaviorTreeCheckUnreachableTarget (src: RTTI)
extern const void* const CombatBehaviorTreeCheckUnreachableTarget_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_CheckUnreachableTargetTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "CheckUnreachableTarget": dynamic initializer of the global CombatBehaviorTreeCheckUnreachableTarget
void InitCombatBehaviorTreeCheckUnreachableTarget()
{
    CombatBehaviorTree_ctor(&CheckUnreachableTargetTree, "CheckUnreachableTarget");
    CheckUnreachableTargetTree.vtable = CombatBehaviorTreeCheckUnreachableTarget_vftable;
    atexit_atonexit(atexit_CheckUnreachableTargetTree);
}
}   // namespace ns_init_CheckUnreachableTargetTree

// @f4 0x142abe8b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float DEG_15_CombatBehaviorMisc;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorMisc()
{
    DEG_15_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorMisc

// @f4 0x142abe8d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorMisc {
extern float DEG_TO_RAD_CombatBehaviorMisc;
extern float DEG_1_CombatBehaviorMisc;

void init_DEG_1_CombatBehaviorMisc()
{
    DEG_1_CombatBehaviorMisc = DEG_TO_RAD_CombatBehaviorMisc;
}
}   // namespace ns_init_DEG_1_CombatBehaviorMisc

// @f4 0x142abe8f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorMisc[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorMisc()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorMisc, 0);
}

// @f4 0x142abe900  game/ai/combat/CombatBehaviorMisc.cpp:748
namespace ns_init_FindValidLocationTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeFindValidLocation {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeFindValidLocation FindValidLocationTree;
// vtable of CombatBehaviorTreeFindValidLocation (src: RTTI)
extern const void* const CombatBehaviorTreeFindValidLocation_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_FindValidLocationTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "FindValidLocation": dynamic initializer of the global CombatBehaviorTreeFindValidLocation
void InitCombatBehaviorTreeFindValidLocation()
{
    CombatBehaviorTree_ctor(&FindValidLocationTree, "FindValidLocation");
    FindValidLocationTree.vtable = CombatBehaviorTreeFindValidLocation_vftable;
    atexit_atonexit(atexit_FindValidLocationTree);
}
}   // namespace ns_init_FindValidLocationTree

// @f4 0x142abe940  game/ai/combat/CombatBehaviorMisc.cpp:582
namespace ns_init_ReturnToCombatAreaTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeReturnToCombatArea {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeReturnToCombatArea ReturnToCombatAreaTree;
// vtable of CombatBehaviorTreeReturnToCombatArea (src: RTTI)
extern const void* const CombatBehaviorTreeReturnToCombatArea_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ReturnToCombatAreaTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ReturnToCombatArea": dynamic initializer of the global CombatBehaviorTreeReturnToCombatArea
void InitCombatBehaviorTreeReturnToCombatArea()
{
    CombatBehaviorTree_ctor(&ReturnToCombatAreaTree, "ReturnToCombatArea");
    ReturnToCombatAreaTree.vtable = CombatBehaviorTreeReturnToCombatArea_vftable;
    atexit_atonexit(atexit_ReturnToCombatAreaTree);
}
}   // namespace ns_init_ReturnToCombatAreaTree

// @f4 0x142abe980  game/ai/combat/CombatBehaviorMisc.cpp:778
namespace ns_init_autoRegisterCombatPathingRequestFindValidLocation {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindValidLocation(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindValidLocation(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindValidLocation(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindValidLocation();

extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindValidLocation_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_61;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_62;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindValidLocation_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_63;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_64;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_65;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindValidLocation() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindValidLocation(&autoRegisterCombatPathingRequestFindValidLocation, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindValidLocation(&autoRegisterCombatPathingRequestFindValidLocation_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindValidLocation());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindValidLocation(&autoRegisterCombatPathingRequestFindValidLocation_at_10);
    autoRegisterCombatPathingRequestFindValidLocation.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_61;
    autoRegisterCombatPathingRequestFindValidLocation_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_62;
    autoRegisterCombatPathingRequestFindValidLocation_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindValidLocation_CombatPath;
    autoRegisterCombatPathingRequestFindValidLocation_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_63;
    autoRegisterCombatPathingRequestFindValidLocation_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_64;
    autoRegisterCombatPathingRequestFindValidLocation_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_65;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindValidLocation);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindValidLocation

// @f4 0x142abea20  game/ai/combat/CombatBehaviorMisc.cpp:616
namespace ns_init_autoRegisterCombatPathingRequestReturnToCombatArea {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyReturnToCombatArea(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyReturnToCombatArea(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyReturnToCombatArea(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestReturnToCombatArea();

extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_8;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_10;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_18;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_20;
extern StaticSlot autoRegisterCombatPathingRequestReturnToCombatArea_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_55;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_56;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_57;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_58;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_59;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_60;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestReturnToCombatArea() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyReturnToCombatArea(&autoRegisterCombatPathingRequestReturnToCombatArea, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyReturnToCombatArea(&autoRegisterCombatPathingRequestReturnToCombatArea_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyReturnToCombatArea());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyReturnToCombatArea(&autoRegisterCombatPathingRequestReturnToCombatArea_at_10);
    autoRegisterCombatPathingRequestReturnToCombatArea.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_55;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_56;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_57;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_58;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_59;
    autoRegisterCombatPathingRequestReturnToCombatArea_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_60;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestReturnToCombatArea);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestReturnToCombatArea

// @f4 0x142abeac0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc {
extern float fHk2BSScaleSC_CombatBehaviorMisc;
extern float fBS2HkScaleSC_CombatBehaviorMisc;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc()
{
    fBS2HkScaleSC_CombatBehaviorMisc = 1.0f / fHk2BSScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorMisc

// @f4 0x142abeae0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc {
extern float DEG_15_CombatBehaviorMisc;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorMisc;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorMisc = DEG_15_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorMisc

// @f4 0x142abeb00  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatBehaviorMisc;
extern float fSmallAngleS_CombatBehaviorMisc;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorMisc()
{
    fSmallAngleS_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc;
}

// @f4 0x142abeb20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc {
extern float DEG_1_CombatBehaviorMisc;
extern float fSmallAngleSpeedS_CombatBehaviorMisc;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc()
{
    fSmallAngleSpeedS_CombatBehaviorMisc = DEG_1_CombatBehaviorMisc;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorMisc

// @f4 0x142abeb40  game/ai/combat/CombatBehaviorMisc.cpp:951
namespace ns_init_registerCombatDisableActionController {
struct GlobalObject;
extern GlobalObject registerCombatDisableActionController;
void AutoRegisterCombatObject_CombatDisableActionController_ctor(GlobalObject* object);
void atexit_registerCombatDisableActionController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
void init_registerCombatDisableActionController()
{
    AutoRegisterCombatObject_CombatDisableActionController_ctor(&registerCombatDisableActionController);
    atexit_atonexit(atexit_registerCombatDisableActionController);
}
}   // namespace ns_init_registerCombatDisableActionController

// @f4 0x142abeb60  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc {
extern float fBS2HkScaleSC_CombatBehaviorMisc;
extern float vBS2HkScaleSC_CombatBehaviorMisc;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorMisc;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorMisc;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc()
{
	vBS2HkScaleSC_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorMisc = fBS2HkScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorMisc

// @f4 0x142abeb90  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc {
extern float fHk2BSScaleSC_CombatBehaviorMisc;
extern float vHk2BSScaleSC_CombatBehaviorMisc;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorMisc;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorMisc;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc()
{
	vHk2BSScaleSC_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorMisc = fHk2BSScaleSC_CombatBehaviorMisc;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorMisc

// @f4 0x142becb70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorMisc

// @f4 0x142becbd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorMisc

// @f4 0x142becbe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorMisc

// @f4 0x142becbf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorMisc

// @f4 0x142becc00
namespace ns_atexit_CheckUnreachableTargetTree {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CheckUnreachableTargetTree'

extern char CheckUnreachableTargetTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_CheckUnreachableTargetTree() { CombatBehaviorTree_dtor(&CheckUnreachableTargetTree); }
}   // namespace ns_atexit_CheckUnreachableTargetTree

// @f4 0x142becc10
namespace ns_atexit_FindValidLocationTree {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'FindValidLocationTree'

extern char FindValidLocationTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_FindValidLocationTree() { CombatBehaviorTree_dtor(&FindValidLocationTree); }
}   // namespace ns_atexit_FindValidLocationTree

// @f4 0x142becc20
namespace ns_atexit_ReturnToCombatAreaTree {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ReturnToCombatAreaTree'

extern char ReturnToCombatAreaTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ReturnToCombatAreaTree() { CombatBehaviorTree_dtor(&ReturnToCombatAreaTree); }
}   // namespace ns_atexit_ReturnToCombatAreaTree

// @f4 0x142becc30
namespace ns_atexit_autoRegisterCombatPathingRequestFindValidLocation {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestFindValidLocation;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestFindValidLocation()
{
    autoRegisterCombatPathingRequestFindValidLocation.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFindValidLocation

// @f4 0x142becc70
namespace ns_atexit_autoRegisterCombatPathingRequestReturnToCombatArea {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<BSPathingRequest> creator0;
    IPathBuilderFactoryBase creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
    IBSTCreator<CombatObjectBase> creator5;
};
extern CreatorRegistrations autoRegisterCombatPathingRequestReturnToCombatArea;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_autoRegisterCombatPathingRequestReturnToCombatArea()
{
    autoRegisterCombatPathingRequestReturnToCombatArea.~CreatorRegistrations();
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestReturnToCombatArea

// @f4 0x142beccb0
namespace ns_atexit_registerCombatDisableActionController {

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
};
extern CreatorRegistrations registerCombatDisableActionController;

// Exit-time destructor of the registrations: the last one is destroyed first.
void atexit_registerCombatDisableActionController()
{
    registerCombatDisableActionController.~CreatorRegistrations();
}
}   // namespace ns_atexit_registerCombatDisableActionController

// @f4 0x142beccc0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatState {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<Co...'

extern char CombatBehaviorTreeConditionalNode_type_CombatState;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatState() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatState); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatState

// @f4 0x142beccd0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatUnreachableTargetAddedEvent const > >::GetClassType...'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatUnreachableTargetAddedEvent

// @f4 0x142becce0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorCheckUnreachableTarget>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCheckUnreachableTarget

// @f4 0x142beccf0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocation>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocation

// @f4 0x142becd00
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationLargeActor>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationLargeActor); }

// @f4 0x142becd10
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindValidLocationOnNavmesh>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindValidLocationOnNavmesh

// @f4 0x142becd20
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'CombatBehaviorTreeNodeObjectBase<CombatBehaviorReturnToCombatArea>::GetClassType::type'

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReturnToCombatArea
