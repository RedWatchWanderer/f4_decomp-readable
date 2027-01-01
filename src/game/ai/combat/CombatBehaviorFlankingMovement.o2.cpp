// Functions of game/ai/combat/CombatBehaviorFlankingMovement in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>
#include <cstdint>
#include <windows.h>
#include <emmintrin.h>
#include "shared/AStarNode.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BehaviorThread.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/CombatPathingGoalPolicyFlankDistant.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatSharedPathT.h"
#include "NiPointer.h"
#include "shared/CombatTargetLocationSearch.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorContextFlankingMovement.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatPathingGoalPolicyLocation.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BSPathingLOSMap.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "types/BSPathingSolution.h"
#include "types/CombatPathingGoalPolicyStandard.h"
#include "types/CombatPathingGoalPolicyDistract.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "enums/BSCRC32.h"
#include "enums/BSContainer.h"
#include "types/CombatPath.h"
#include "types/CombatNavmeshSearch.h"
#include "shared/CombatBehaviorStack.h"
#include "types/CombatBehaviorThread.h"
#include "layout/BSFastNavmeshTriLocation.h"
#include "layout/BSTSmartPointer_CombatPathingRequest.h"
#include "layout/CombatFlagsT_int.h"
#include "layout/CombatFlankingSearchData.h"
#include "layout/CombatNavmeshSearch.h"
#include "layout/CombatPathingGoalPolicyDistract.h"
#include "layout/CombatPathingRequestGeneric_CombatPathingGoalPolicyDistract.h"
#include "layout/NiPointer_CombatFlankingSearchData.h"

// @f4 0x14112aff0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t pScrapHeap;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x14112b050  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t pScrapHeap;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x14112b0b0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t pScrapHeap;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x14112b110  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
};

struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data);
    }
    Element* end() const
    {
        return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size;
    }
};

struct Container {
    uint64_t pScrapHeap;
    ElementArray elements;
};

struct Handler {
    virtual void slot_0();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddStartNode(Element* element, float value);
};

// Calls a virtual function on the handler for every element of the container.
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard

// @f4 0x14112b990  game/ai/combat/CombatTunnelPath.inl:85
namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyDistract {
struct HandleValueOwner {
    uint8_t unk00[0x58];
    float value;   // 58
};

float CombatPathingSearchPolicyFlank_CalculateCost(HandleValueOwner* owner, void* a, void* b, BSFastNavmeshEdgeHandle* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x58 value for the 0xFFFF index, else CombatPathingSearchPolicyFlank_CalculateCost.
float CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyDistract(HandleValueOwner* owner, void* arStartLocation, void* arEndLocation, BSFastNavmeshEdgeHandle* arConnection)
{
    if (arConnection->usTriangle == 0xFFFF) {
        return owner->value;
    }
    return CombatPathingSearchPolicyFlank_CalculateCost(owner, arStartLocation, arEndLocation, arConnection);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyDistract

// @f4 0x14112b9b0  game/ai/combat/CombatTunnelPath.inl:85
namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyFlank {
struct HandleValueOwner {
    uint8_t unk00[0x58];
    float value;   // 58
};

float CombatPathingSearchPolicyFlank_CalculateCost(HandleValueOwner* owner, void* a, void* b, BSFastNavmeshEdgeHandle* key);   // the value for a real index

// src: the function's name is not known. Returns the owner's +0x58 value for the 0xFFFF index, else CombatPathingSearchPolicyFlank_CalculateCost.
float CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyFlank(HandleValueOwner* owner, void* arStartLocation, void* arEndLocation, BSFastNavmeshEdgeHandle* arConnection)
{
    if (arConnection->usTriangle == 0xFFFF) {
        return owner->value;
    }
    return CombatPathingSearchPolicyFlank_CalculateCost(owner, arStartLocation, arEndLocation, arConnection);
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CalculateCost_CombatPathingSearchPolicyFlank

// @f4 0x14112b9d0  game/ai/combat/CombatUtilities.h:215
float CombatUtilities_CalculateMeleeDistanceSquared(uint64_t, uint64_t);

uint64_t CombatUtilities_CheckMeleeDistance(uint64_t arg1, uint64_t apAttacker, uint64_t apTarget)
{
    const float callResult1 = CombatUtilities_CalculateMeleeDistanceSquared(apAttacker, apTarget);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    *reinterpret_cast<float*>(arg1) = callResult1;
    return arg1;
}

// @f4 0x14112bf20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyDistract;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement

// @f4 0x14112bf70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement_2 {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlank;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_4(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1a8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement_2

// @f4 0x14112bfc0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement_3 {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_6(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement_3

// @f4 0x14112c010  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlankingMovement {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathingGoalPolicyDistract;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_8(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x168, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_8(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlankingMovement

// @f4 0x14112c060  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathingGoalPolicyFlank;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_10(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x170, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_10(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14112c0b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlankingMovement_2 {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_12(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x100, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_12(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlankingMovement_2

// @f4 0x14112c100  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyDistract;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_14(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x148, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_14(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x14112c150  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlank;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_16(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_16(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14112c1a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_18(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_18(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112c1f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathingGoalPolicyDistract;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_20(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_20(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x14112c240  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathingGoalPolicyFlank;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_22(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_22(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14112c290  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorFlankingMovement_24(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorFlankingMovement_24(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112c2e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyDistract {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyDistract;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f0, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyDistract

// @f4 0x14112c330  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlank {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFlank;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_4(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1f8, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorFlankingMovement_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlank

// @f4 0x14112c380  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlankDistant {
extern uint8_t CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlankDistant[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatPathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathingGoalPolicyFlankDistant(void)

{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence));
  }
  uint64_t *destination1 = (uint64_t *)MemoryManager_Allocate(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),(uint64_t)(0x1a8),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != nullptr) {
    CombatPathingRequest_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFlankDistant;
    destination1[0x2d] = 0;
    destination1[0x32] = 0;
    destination1[0x33] = 0;
    *(uint8_t *)((int64_t)destination1 + 0x1a4) = 0;
    *(uint32_t *)(destination1 + 0x34) = 0x10000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112c410  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

extern volatile long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    __forceinline NiRefObject() : refCount(0) {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t refCount;
};

class CombatFlankingSearchData : public NiRefObject {
public:
    virtual ~CombatFlankingSearchData();

    uint8_t unk10[0x50];
};

// Allocates a new flanking search record.
CombatFlankingSearchData* BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Create() {
    return new CombatFlankingSearchData();
}
}   // namespace ns_BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Create

// @f4 0x14112c480  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyDistract {
class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int Flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyDistract(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->Flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyDistract(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyDistract(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyDistract

// @f4 0x14112c490  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlank {
struct Object {
    uint8_t pad0[0x144];
    uint32_t field;
};

extern "C" uint8_t CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlank(Object* obj);

extern "C" uint8_t CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlank(Object* obj)
{
    uint8_t flag = (uint8_t)((obj->field >> 1) & 1);
    if (flag == 2)
    {
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlank(obj);
    }
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlank(obj);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlank

// @f4 0x14112c4a0  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlankDistant {
class CombatPathingSearchPolicyCharge
{
};

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int Flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlankDistant(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->Flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlankDistant(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFlankDistant(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112c4b0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyDistract {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyDistract;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct CombatPathBuilderT
{
    void* vtbl;
    CombatPathingRequest* spRequest;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyDistract(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x258, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x260, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyDistract;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyDistract

// @f4 0x14112c5c0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlankDistant {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern void* CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFlankDistant;

struct CombatPathingRequest
{
    uint8_t pad[0x144];
    int32_t Flags;
};

struct CombatPathBuilderT
{
    void* vtable;
    CombatPathingRequest* spRequest;
};

struct CombatNavmeshSearch
{
    void* vtable;
};

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool aligned);
void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, void* tail);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard(void* memory, CombatPathBuilderT* builder, void* tail);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlankDistant(CombatPathBuilderT* builder)
{
    switch ((builder->spRequest->Flags >> 30) & 3)
    {
    case 0:
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x210, 0, false);
        if (memory)
        {
            return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard(memory, builder, &builder->spRequest);
        }
        return 0;
    }
    case 1:
    case 2:
    case 3:
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        CombatNavmeshSearch* tunnel = static_cast<CombatNavmeshSearch*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false));
        if (tunnel)
        {
            CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(tunnel, builder, &builder->spRequest);
            tunnel->vtable = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFlankDistant;
            return tunnel;
        }
        return 0;
    }
    default:
        return 0;
    }
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112c6d0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlank {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFlank;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct CombatPathingRequest
{
    char pad[0x144];
    int Flags;
};

struct CombatPathBuilderT
{
    void* vtbl;
    CombatPathingRequest* spRequest;
};

struct CombatNavmeshSearch
{
    void* vtbl;
};

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlank(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x260, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x268, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFlank;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFlank

// @f4 0x14112e020  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextFlankingMovement()
{
}

// @f4 0x14112e030  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e050  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement_2(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e070  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorFlankingMovement_3(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e090  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlankingMovement(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorFlankingMovement_2(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e0f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e110  bssystem/bstcreatefactory.h:111
struct FactoryContext;

struct FactoryProduct
{
    virtual ~FactoryProduct();
};

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank(FactoryContext* context, FactoryProduct* apCreatedObject)
{
    delete apCreatedObject;
}

// @f4 0x14112e130  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e150  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyDistract(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e170  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlank(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e190  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFlankDistant(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e1b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyDistract(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e1d0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlank(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e1f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFlankDistant(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x14112e210  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatFlankingSearchData_CombatObjectBase_Destroy(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14112e230  game/ai/combat/CombatBehaviorContext.h:54
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Enter()
{
}

// @f4 0x14112e240  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextFlankingMovement {
typedef uint64_t code_t(...);

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextFlankingMovement(int64_t self,int64_t apThread)
{
  int64_t l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  int64_t *pl2 = *(int64_t **)(l1 + 0x128);
  int64_t *pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  char c3 = (char)((**(code_t **)(self + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextFlankingMovement

// @f4 0x14112e3a0  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float_Enter {
struct CombatBehaviorThread;
struct CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float;

struct CombatBehaviorThread
{
    void* Stack_pBuffer; // +0x0
    uint8_t pad8[0x4];
    int Stack_uiSize; // +0xc
    uint8_t pad10[0x110];
    int uiStackPosition; // +0x120
};

struct CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float
{
    uint8_t pad0[0x28];
    float Data1; // +0x28
};

void* CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, int);
void CombatBehaviorMovementIdle_Enter(void*);
void* CombatBehaviorWatchTarget_ctor(void*, float, float, int);

void CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float_Enter(CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float* apArg1, CombatBehaviorThread* apThread)
{
    int value = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, apThread->Stack_uiSize + 0x10);
    int value3 = apThread->Stack_uiSize;
    apThread->Stack_uiSize = value;
    if (((uint8_t*)apThread->Stack_pBuffer + ((unsigned __int64)(unsigned int)value3)) != 0)
    {
        CombatBehaviorWatchTarget_ctor((uint8_t*)apThread->Stack_pBuffer + ((unsigned __int64)(unsigned int)value3), apArg1->Data1, 3.402823466e+38f, 0);
    }
    CombatBehaviorMovementIdle_Enter((uint8_t*)apThread->Stack_pBuffer + ((unsigned __int64)(unsigned int)apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorWatchTarget_float_Enter

// @f4 0x14112e410  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChase_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = uiSize + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = uiSize;
        uiSize = newSize;
        return new (pBuffer + offset) T;
    }

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t uiStackPosition;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }
};

// class key unknown (no RTTI)
class CombatBehaviorChase {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
    };

    // CombatBehaviorChase::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChase>::Enter(CombatBehaviorThread* apThread)
{
    apThread->Stack.Allocate<CombatBehaviorChase::Context>();
    apThread->GetObject<CombatBehaviorChase>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChase_Enter

// @f4 0x14112e470  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter {
// The behavior object stored in the frame (CombatBehaviorDistract): state, then two timers.
struct Behavior {
    Behavior()
    {
        startTime = -3.402823466e+38f;
        endTime = -3.402823466e+38f;
        target = NULL;
        state = 0;
        data = 0;
    }

    void* target;      // 00
    uint64_t state;    // 08
    uint64_t data;     // 10
    float startTime;   // 18
    float endTime;     // 1C
};

// A combat behavior thread: its object stack, top and current frame.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    char pad008[4];
    uint32_t Stack_uiSize;          // 00C
    char pad010[0x110];
    uint32_t uiStackPosition;  // 120
};
// Make sure the stack holds `size` bytes.
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* thread, uint32_t size);
// Run the behavior in the current frame.
void CombatBehaviorDistract_Enter(void* behavior);

// Stand-in for CombatBehaviorTreeNodeObject<CombatBehaviorDistract>.
struct BehaviorNode {
    void CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter(CombatBehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObject<CombatBehaviorDistract>, virtual function slot 2: push a new
// CombatBehaviorDistract frame and run the current frame's behavior.
void BehaviorNode::CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter(CombatBehaviorThread* apThread)
{
    uint32_t newTop = apThread->Stack_uiSize + sizeof(Behavior);
    CombatBehaviorStack_CheckBuffer(apThread, newTop);
    uint32_t oldTop = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newTop;
    new (apThread->Stack_pBuffer + oldTop) Behavior;
    CombatBehaviorDistract_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDistract_Enter

// @f4 0x14112e4d0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlank_Enter {
// Grows the array's byte size.  src: reasoned name
extern "C" void CombatBehaviorStack_CheckBuffer(void* aArray, unsigned int aNewSize);

// Handles the element stored at the fixed offset.  src: reasoned name
extern "C" void CombatBehaviorFlank_Enter(void* aElement);

// The growable array: data pointer, byte size and a second offset.
// src: reasoned name
struct CombatBehaviorThread
{
    void* Stack_pBuffer;              // +0x000
    char pad8[0x04];
    unsigned int Stack_uiSize;      // +0x00C
    char pad10[0x110];
    unsigned int uiStackPosition;  // +0x120
};

// Appends a zeroed 0x20-byte element and hands the fixed one to the handler.
// src: reasoned name
void CombatBehaviorTreeNodeObject_CombatBehaviorFlank_Enter(void* aUnused, CombatBehaviorThread* apThread)
{
    unsigned int oldSize = apThread->Stack_uiSize;
    unsigned int newSize = oldSize + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);

    unsigned int offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;

    void* slot = (char*)apThread->Stack_pBuffer + offset;
    if (slot)
    {
        ((void**)slot)[0] = NULL;
        ((void**)slot)[1] = NULL;
        ((void**)slot)[2] = NULL;
        ((void**)slot)[3] = NULL;
    }

    return CombatBehaviorFlank_Enter((char*)apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlank_Enter

// @f4 0x14112e530  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlankDistant_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFlankDistant_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorFlankDistant_Enter(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
    }
    CombatBehaviorFlankDistant_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFlankDistant_Enter

// @f4 0x14112e580  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStalk_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = uiSize + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = uiSize;
        uiSize = newSize;
        return new (pBuffer + offset) T;
    }

    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t uiStackPosition;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }
};

// class key unknown (no RTTI)
class CombatBehaviorStalk {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
            value00 = 0;
            value10 = 0;
        }

        uint64_t value00;
        float value08;
        float value0C;
        uint64_t value10;
    };

    // CombatBehaviorStalk::Enter  // src: modding community (Buffout 4 PDB)
    void Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorStalk>::Enter(CombatBehaviorThread* apThread)
{
    apThread->Stack.Allocate<CombatBehaviorStalk::Context>();
    apThread->GetObject<CombatBehaviorStalk>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorStalk_Enter

// @f4 0x14112e5e0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFlankingMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->pBuffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = uiSize + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(pBuffer + uiSize);
        uiSize = newSize;
        *slot = value;
    }

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack Stack;
    uint8_t pad010[0x108];
    uint32_t StackFrameArray_iSize;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    CombatBehaviorTreeNode* pCurrentNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t eStatus;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextFlankingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextFlankingMovement {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->Stack.Push(apThread->ContextPtr);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->Stack, apThread->StackFrameArray_iSize - 1 };
    apThread->ContextPtr = newContext;
    void* node = apThread->pCurrentNode;
    CombatBehaviorContextFlankingMovement* context = apContextPtr.Get<CombatBehaviorContextFlankingMovement>();
    context->Enter();
    if (node == apThread->pCurrentNode) {
        context->Update();
        if (apThread->eStatus != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextFlankingMovement

// @f4 0x14112e670  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextFlankingMovement {
struct CombatBehaviorThread
{
    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t ContextPtr_pThread;
    uint64_t second130;
};

struct StackEntry
{
    uint64_t first;
    uint64_t second;
};

struct CombatStaticBlackboardMemberArray
{
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    unsigned int uiMemberSize;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement() throw();
extern "C" void CombatBehaviorContextFlankingMovement_dtor(void*) throw();

template <class T>
class CombatBehaviorTreeCreateContextNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x14112e670
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextFlankingMovement>::Exit(CombatBehaviorThread* apThread) const
{
    uint32_t old = apThread->Stack_uiSize;
    const StackEntry* pOld = (const StackEntry*)(apThread->Stack_pBuffer + (old - 16));
    uint64_t first = pOld->first;
    uint64_t second = pOld->second;
    apThread->Stack_uiSize = old - 16;

    CombatStaticBlackboardMemberArray* pSingleton = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement();
    uint32_t size = 8 + ((pSingleton->uiMemberSize + 3) & 0xfffffffcu);
    CombatBehaviorContextFlankingMovement_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - size));
    apThread->Stack_uiSize -= (size + 3) & 0xfffffffcu;
    uint64_t& rFirst = apThread->ContextPtr_pThread;
    uint64_t& rSecond = apThread->second130;
    rFirst = first;
    rSecond = second;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextFlankingMovement

// @f4 0x14112e6f0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Exit {
// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

void CombatBehaviorChase_dtor(void* element);   // destroys a 32-byte element

// src: RTTI (vtable slot 3); the function's name is not known. Pops the stack's last 32-byte element: destroys it
// and shrinks the size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorChase_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x20));
    apThread->Stack_uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Exit

// @f4 0x14112e720  game/ai/combat/CombatBehaviorTreeNode.inl:25
extern void CombatBehaviorStack_Deallocate_CombatBehaviorDistract(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Exit(void*, void* value)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorDistract(value);
}

// @f4 0x14112e730  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Exit {
// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

void CombatBehaviorFlank_dtor(void* element);   // destroys a 32-byte element

// src: RTTI (vtable slot 3); the function's name is not known. Pops the stack's last 32-byte element: destroys it
// and shrinks the size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorFlank_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x20));
    apThread->Stack_uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Exit

// @f4 0x14112e760  game/ai/combat/CombatBehaviorTreeNode.inl:25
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

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Exit(void*, ObjectList* list) {
    RefObject** slot = reinterpret_cast<RefObject**>(list->Stack_pBuffer + (list->Stack_uiSize - 16));
    RefObject* second = slot[1];
    if (second)
        second->DecRef();
    RefObject* first = slot[0];
    if (first)
        first->DecRef();
    list->Stack_uiSize -= 16;
}

// @f4 0x14112e7c0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct NiRefObject
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct Entry
{
    NiRefObject* first;        // 0x00
    void* pad08;
    NiRefObject* second;       // 0x10
};

struct CombatBehaviorThread
{
    Entry* Stack_pBuffer;      // 0x00
    char pad08[4];
    uint32_t Stack_uiSize;             // 0x0c
};

static inline void Release(NiRefObject* p)
{
    if (p && AtomicDecrement(&p->refCount) == 0)
        p->DeleteThis();
}

struct Node
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit(CombatBehaviorThread* stack);
};

void Node::CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit(CombatBehaviorThread* apThread)
{
    Entry* entry = (Entry*)((char*)apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x18));
    Release(entry->second);
    Release(entry->first);
    apThread->Stack_uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Exit

// @f4 0x14112e820  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Exit {

// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
};

// A combat behavior object: plain data, then one counted reference.  src: RTTI (name); layout src: reasoned (0x10
// bytes, the reference at +8)
class CombatBehaviorWatchTarget {
public:
    uint64_t data;
    NiPointer<NiRefObject> target;
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the node: destroys its behavior object on top of the thread's stack.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorWatchTarget>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->Stack;
    reinterpret_cast<CombatBehaviorWatchTarget*>(stack.pBuffer + (stack.uiSize - static_cast<uint32_t>(sizeof(CombatBehaviorWatchTarget))))->~CombatBehaviorWatchTarget();
    stack.uiSize -= sizeof(CombatBehaviorWatchTarget);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Exit

// @f4 0x14112e860  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Fail {
struct ReadRecord
{
    uint32_t type;
    uint32_t size;
    uint32_t offset;
    uint32_t flags;
};

struct BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16
{
    uint32_t capacityAndMode;
    union
    {
        ReadRecord* heap;
        ReadRecord local[16];
    };
    uint32_t iSize;

    const ReadRecord& Back() const
    {
        const uint32_t index = iSize - 1;
        const ReadRecord* records = (capacityAndMode & 0x80000000) ? local : heap;
        return records[index];
    }
};

struct CombatBehaviorThread
{
    const uint8_t* Stack_pBuffer;
    size_t dataSize;
    BSTSmallArray_BSTTuple_CombatBehaviorTreeNode_unsigned_int_16 StackFrameArray;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(CombatBehaviorThread* context);
void CombatBehaviorThread_Abort(CombatBehaviorThread* context);
void CombatBehaviorThread_SetFailed(CombatBehaviorThread* context, bool closing);

void CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Fail(const uint8_t* record)
{
    CombatBehaviorThread* context = CombatBehaviorController_pCurrentThread;
    if (context->Stack_pBuffer + context->StackFrameArray.Back().offset == record)
    {
        CombatBehaviorThread_SetFailed(context, true);
        return CombatBehaviorThread_Ascend(context);
    }
    return CombatBehaviorThread_Abort(context);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextFlankingMovement_Fail

// @f4 0x14112e8d0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFlankingMovement {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFlankingMovement(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextFlankingMovement

// @f4 0x14112e950  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT;

struct VTableObject
{
    virtual void unknown000();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool FinishSearch(CombatNavmeshSearchT* mainObject);
};

struct CombatPathingRequest
{
    uint8_t unknown000[0x3b];
    uint8_t Start_Location_uiClientData;
    uint8_t unknown03c[0x4];
    float Start_Tangent;
};

struct CombatNavmeshSearch
{
    uint8_t unknown000[0x170];
    CombatPathingRequest* spRequest;
};

struct CombatNavmeshSearchT
{
    uint8_t unknown000[0x170];
    VTableObject* spRequest;
    uint8_t unknown178[0x50];
    uint32_t eState;
    uint8_t unknown1cc[0x34];
    CombatNavmeshSearch* pSearch;

    void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel();
};

void CombatNavmeshSearchT::CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel()
{
    if (!spRequest->FinishSearch(this))
        eState = 2;
    CombatPathingRequest* field = pSearch->spRequest;
    field->Start_Location_uiClientData &= 0xfc;
    field->Start_Tangent = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x14112e9a0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
struct CombatNavmeshSearchT;

struct VTableObject
{
    virtual void unknown000();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool FinishSearch(CombatNavmeshSearchT* mainObject);
};

struct CombatPathingRequest
{
    uint8_t unknown000[0x3b];
    uint8_t Start_Location_uiClientData;
    uint8_t unknown03c[0x4];
    float Start_Tangent;
};

struct CombatNavmeshSearch
{
    uint8_t unknown000[0x170];
    CombatPathingRequest* spRequest;
};

struct CombatNavmeshSearchT
{
    uint8_t unknown000[0x170];
    VTableObject* spRequest;
    uint8_t unknown178[0x50];
    uint32_t eState;
    uint8_t unknown1cc[0x34];
    CombatNavmeshSearch* pSearch;

    void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract();
};

void CombatNavmeshSearchT::CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract()
{
    if (!spRequest->FinishSearch(this))
        eState = 2;
    CombatPathingRequest* field = pSearch->spRequest;
    field->Start_Location_uiClientData &= 0xfc;
    field->Start_Tangent = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x14112e9f0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
class CombatNavmeshSearchT;

class CombatPathingRequest
{
public:
    virtual void unknown000();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool FinishSearch(CombatNavmeshSearchT* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t Start_Location_uiClientData;
    uint8_t unknown03c[4];
    float Start_Tangent;
};

struct CombatNavmeshSearch
{
    uint8_t unknown000[0x170];
    StateObject* spRequest;
};

class CombatNavmeshSearchT
{
public:
    void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel();

    uint8_t unknown000[0x170];
    CombatPathingRequest* spRequest;
    uint8_t unknown178[0x50];
    int eState;
    uint8_t unknown1cc[0x3c];
    CombatNavmeshSearch* pSearch;
};

void CombatNavmeshSearchT::CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel()
{
    if (!spRequest->FinishSearch(this))
        eState = 2;
    StateObject* state = pSearch->spRequest;
    state->Start_Location_uiClientData &= 0xfc;
    state->Start_Tangent = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x14112ea40  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
class CombatNavmeshSearchT;

class CombatPathingRequest
{
public:
    virtual void unknown000();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool FinishSearch(CombatNavmeshSearchT* object);
};

struct StateObject
{
    uint8_t unknown000[0x3b];
    uint8_t Start_Location_uiClientData;
    uint8_t unknown03c[4];
    float Start_Tangent;
};

struct CombatNavmeshSearch
{
    uint8_t unknown000[0x170];
    StateObject* spRequest;
};

class CombatNavmeshSearchT
{
public:
    void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank();

    uint8_t unknown000[0x170];
    CombatPathingRequest* spRequest;
    uint8_t unknown178[0x50];
    int eState;
    uint8_t unknown1cc[0x3c];
    CombatNavmeshSearch* pSearch;
};

void CombatNavmeshSearchT::CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank()
{
    if (!spRequest->FinishSearch(this))
        eState = 2;
    StateObject* state = pSearch->spRequest;
    state->Start_Location_uiClientData &= 0xfc;
    state->Start_Tangent = 3.402823466e+38f;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x14112ea90  game/ai/combat/CombatPathBuilder.inl:378
// src: PDB 1.10.155 name CombatNavmeshSearchT::FinishSearch.
struct CombatPathObject;

// Abstract goal policy consulted by a combat path object.
struct PathGoalPolicy {
    virtual bool check0() = 0;
    virtual bool check1() = 0;
    virtual bool check2() = 0;
    virtual bool check3() = 0;
    virtual bool check4() = 0;
    virtual bool check5() = 0;
    virtual bool check6() = 0;
    virtual bool check7() = 0;
    virtual bool check8() = 0;
    virtual bool check9() = 0;
    virtual bool FinishSearch(CombatPathObject* path) = 0;
};

// Stand-in layout for the combat path object.
struct CombatPathObject {
    int field00, field04, uiRefCount, field0c;
    int field10, field14, field18, field1c;
    int field20, field24, field28, field2c;
    int field30, field34, field38, field3c;
    int NodeHeap_Arena_Size, field44, field48, field4c;
    int AStarNodeMap_uiActiveEntry, AStarNodeMap_uiAllocatedSize, field58, field5c;
    int field60, field64, SearchQueue_fMaxFitness, field6c;
    int field70, field74, field78, field7c;
    int field80, field84, field88, field8c;
    int field90, field94, field98, field9c;
    int fielda0, fielda4, fielda8, fieldac;
    int fieldb0, fieldb4, fieldb8, fieldbc;
    int fieldc0, fieldc4, fieldc8, fieldcc;
    int fieldd0, fieldd4, fieldd8, fielddc;
    int fielde0, fielde4, fielde8, fieldec;
    int fieldf0, fieldf4, fieldf8, fieldfc;
    int field100, field104, field108, field10c;
    int field110, field114, field118, field11c;
    int field120, field124, field128, field12c;
    int field130, field134, field138, field13c;
    int field140, field144, field148, field14c;
    int field150, field154, ConnectedNodes_iSize, field15c;
    int field160, field164, field168, field16c;
    PathGoalPolicy* spRequest;
    int field178, field17c, NodeArray_iAllocSize, field184;
    int NodeArray_iSize, field18c, field190, field194;
    int LinkArray_iAllocSize, field19c, LinkArray_iSize, field1a4;
    int field1a8, field1ac, WaypointArray_iAllocSize, field1b4;
    int WaypointArray_iSize, field1bc, field1c0, field1c4;
    int eState;
};

// Ask the goal policy to advance the path; mark the path failed if it declines.
void CombatNavmeshSearchT_FinishSearch(CombatPathObject* self) {
    if (!self->spRequest->FinishSearch(self)) {
        self->eState = 2;
    }
}

// @f4 0x14112eac0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearchT* self)
{
    if (!self->spRequest->FinishSearch(self))
        self->eState = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard

// @f4 0x14112eb40  game/ai/combat/CombatBlackboard.inl:714
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorContextFlankingMovement(void* value)
{
    return value;
}

// @f4 0x14112eb50  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyDistract {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyDistract(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyDistract(layout::CombatPathingRequestGeneric_CombatPathingGoalPolicyDistract* self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(static_cast<uint32_t>(self->Flags.Flags))) || ((*reinterpret_cast<uint8_t*>(&self->Flags.Flags) & 1) == 0)) {
        if ((!bit_1(static_cast<uint32_t>(self->Flags.Flags))) || ((*reinterpret_cast<uint8_t*>(&self->Flags.Flags) & 1) != 0)) {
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
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyDistract

// @f4 0x14112ec30  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlank {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x14112ec30

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* result, const char* name, int caseMode, int startValue);

extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiFirstClassType, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiLastClassType, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiNoneClassType, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlank

// @f4 0x14112ed10  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlankDistant {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlankDistant(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlankDistant(uint8_t *self)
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
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFlankDistant

// @f4 0x14112ee20  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextFlankingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlankingMovement;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextFlankingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlankingMovement & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlankingMovement |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextFlankingMovement

// @f4 0x14112ee80  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChase;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChase & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChase |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType

// @f4 0x14112eee0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDistract;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDistract & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDistract |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetClassType

// @f4 0x14112ef40  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlank;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlank & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlank |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType

// @f4 0x14112efa0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlankDistant;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlankDistant & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlankDistant |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetClassType

// @f4 0x14112f000  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStalk;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStalk & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStalk |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType

// @f4 0x14112f060  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWatchTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWatchTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWatchTarget |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetClassType

// @f4 0x14112fe10  game/ai/combat/CombatBehaviorFlankingMovement.cpp:244
namespace ns_CombatFlankingSearchData_GetClassType {
// The registered class id and the one-time initialization guard.
extern uint32_t CombatFlankingSearchData_GetClassType_uiclassType;
extern uint32_t CombatFlankingSearchData_GetClassType_local_static_guard;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetClassType()
{
    if ((CombatFlankingSearchData_GetClassType_local_static_guard & 1) == 0)
    {
        CombatFlankingSearchData_GetClassType_local_static_guard |= 1;
        CombatFlankingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return CombatFlankingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatFlankingSearchData_GetClassType

// @f4 0x14112fe50  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1236
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

uint32_t CombatPathingGoalPolicyDistract_GetClassType()
{
    if (!(CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t policyHash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyHash, "CombatPathingGoalPolicyDistract", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = policyHash;
        return policyHash;
    }
    return CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
}

// @f4 0x14112fea0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:339
namespace ns_CombatPathingGoalPolicyFlank_GetClassType {
extern unsigned int CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFlank", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFlank()
{
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFlank", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFlank_GetClassType

// @f4 0x14112fef0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1094

extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* name, uint32_t encoding, uint32_t seed);

uint32_t CombatPathingGoalPolicyFlankDistant::GetClassType()
{
    const uint32_t guard = CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
    if (!(guard & 1))
    {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard = guard | 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyFlankDistant", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = hash;
        return hash;
    }
    return CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}

// @f4 0x14112ff40  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1290
namespace ns_CombatPathingSearchPolicyDistract_GetClassType {
extern unsigned int CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;
extern unsigned int CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingSearchPolicyDistract", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingSearchPolicyDistract()
{
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingSearchPolicyDistract", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = crc;
    }
    return CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyDistract_GetClassType

// @f4 0x14112ff90  game/ai/combat/CombatBehaviorFlankingMovement.cpp:419
namespace ns_CombatPathingSearchPolicyFlank_GetClassType {
extern unsigned int CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
extern unsigned int CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingSearchPolicyFlank", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingSearchPolicyFlank()
{
    if (!(CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1))
    {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingSearchPolicyFlank", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = crc;
    }
    return CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyFlank_GetClassType

// @f4 0x141130030  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextFlankingMovement {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextFlankingMovement

// @f4 0x141130080  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1231
// src: PDB 1.10.155 name CombatPathingGoalPolicyDistract::GetGoalLocation; description (ours): copies three fields from the referenced object into the output.
bool CombatPathingGoalPolicyDistract_GetGoalLocation(const uint32_t* const* fields, uint32_t* arGoalLocation) {
    const uint32_t* values = fields[5];
    arGoalLocation[0] = values[13];
    arGoalLocation[1] = values[14];
    arGoalLocation[2] = values[15];
    return true;
}

// @f4 0x1411300a0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1088
// Always false (a trivial override).
bool CombatPathingGoalPolicyFlankDistant_GetGoalLocation()
{
    return false;
}

// @f4 0x1411300b0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
struct DistractGoalInterface;

struct CombatPathingGoalPolicyDistract
{
    unsigned char pathRequestState[0x1d0];
    unsigned char distractInterface;
};

extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

DistractGoalInterface* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(CombatPathingGoalPolicyDistract* request, uint32_t requestedType)
{
    uint32_t distractType;
    if ((CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyDistract", BSCRC32::FORCE_CASE_NONE, 0);
        distractType = hash;
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = distractType;
    }
    else
    {
        distractType = CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
    }

    if (distractType == requestedType && request)
        return reinterpret_cast<DistractGoalInterface*>(&request->distractInterface);
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x141130130  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyDistract", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyDistract_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyDistract_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1411301b0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFlank", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x141130230  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFlank", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFlank_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlank_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1411302b0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFlankDistant", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x141130330  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFlankDistant_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFlankDistant", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFlankDistant_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1411303b0  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFlankingMovement {
struct CombatStaticBlackboardMemberArray
{
    uint8_t pad0[0x18];
    int uiMemberSize;
};

CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFlankingMovement()
{
    CombatStaticBlackboardMemberArray* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement();
    return obj->uiMemberSize;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextFlankingMovement

// @f4 0x141133120  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextFlankingMovement {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextFlankingMovement()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextFlankingMovement

// @f4 0x141133200  game/ai/combat/CombatBehaviorFlankingMovement.cpp:243
namespace ns_CombatFlankingSearchData_GetObjectType {
// The registered class id and the one-time initialization guard.
extern uint32_t CombatFlankingSearchData_GetClassType_uiclassType;
extern uint32_t CombatFlankingSearchData_GetClassType_local_static_guard;

// Registers a form class name and returns its class id.
uint32_t CombatObjectBase_GenerateClassType(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t CombatFlankingSearchData_GetObjectType()
{
    if ((CombatFlankingSearchData_GetClassType_local_static_guard & 1) == 0)
    {
        CombatFlankingSearchData_GetClassType_local_static_guard |= 1;
        CombatFlankingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatFlankingSearch");
    }
    return CombatFlankingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatFlankingSearchData_GetObjectType

extern int CombatPathDestinationActor_GetClassType_local_static_guard;
extern int CombatPathDestinationActor_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyDistract();

// @f4 0x141133f00  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, uint32_t arg3, uint32_t arg4);

struct Policy;

struct CombatNavmeshSearchT {
    uint8_t unk000[0x200];
    Policy * policy;
};

// The distract search policy part of the object when the type id names it, otherwise nothing.
Policy* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* owner, uint32_t typeId)
{
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingSearchPolicyDistract", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = id;
    }
    if (CombatPathingSearchPolicyDistract_GetClassType_uiclassType == typeId && owner)
        return reinterpret_cast<Policy*>(&owner->policy);
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x141133f80  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyDistract_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyDistract_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingSearchPolicyDistract", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyDistract_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyDistract_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 512;
    }
    return nullptr;
}

// @f4 0x141134000  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
struct FlankSearchInterface;

struct CombatPathingSearchPolicyFlank
{
    unsigned char pathRequestState[0x208];
    unsigned char flankInterface;
};

extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, uint32_t seed, uint32_t flags);

FlankSearchInterface* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel(CombatPathingSearchPolicyFlank* request, uint32_t requestedType)
{
    uint32_t flankType;
    if ((CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingSearchPolicyFlank", BSCRC32::FORCE_CASE_NONE, 0);
        flankType = hash;
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = flankType;
    }
    else
    {
        flankType = CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
    }

    if (flankType == requestedType && request)
        return reinterpret_cast<FlankSearchInterface*>(&request->flankInterface);
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x141134080  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyFlank_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyFlank_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingSearchPolicyFlank", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyFlank_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyFlank_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 520;
    }
    return nullptr;
}

// @f4 0x141134100  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}

// @f4 0x141134180  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 504;
    }
    return nullptr;
}

// @f4 0x141134200  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextFlankingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlankingMovement;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextFlankingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlankingMovement & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextFlankingMovement |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextFlankingMovement;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextFlankingMovement

// @f4 0x141134260  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChase;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChase & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChase |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChase);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_GetType

// @f4 0x1411342c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDistract;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDistract & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDistract |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDistract;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_GetType

// @f4 0x141134320  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlank;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlank & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlank |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlank);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_GetType

// @f4 0x141134380  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlankDistant;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlankDistant & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlankDistant |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlankDistant;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_GetType

// @f4 0x1411343e0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStalk;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStalk & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorStalk |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorStalk);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_GetType

// @f4 0x141134440  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWatchTarget;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWatchTarget & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWatchTarget |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWatchTarget;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_GetType

// @f4 0x141134530  game/ai/combat/CombatBehaviorFlankingMovement.cpp:348
namespace ns_CombatPathingGoalPolicyFlank_IsGoal {
extern "C" bool CombatPathingGoalPolicyFindTargetLocation_IsGoal(void* self);

class CombatNavmeshSearch;
class CombatFlankingSearchData;
struct CombatPathingGoalPolicyFlank {
    void* pSearch;
    uint8_t unk08[0x20];
    CombatTargetLocationSearch* spTargetLocationSearch;
    void* spSearchData;
};

struct Cls_aux {
    uint8_t unk00[0x68];
    uint32_t field68;
};

struct Cls_vt {
    uint8_t unk00[0x118];
    void* ptr118;
};

struct Cls_118 {
    uint8_t unk00[0x48];
    uint32_t field48;
};

struct Cls_58 {
    uint8_t unk00[0x58];
    uint32_t field58;
};

extern "C" uint32_t CombatPathingGoalPolicyFlank_IsGoal(CombatPathingGoalPolicyFlank* self)
{
    uint32_t eresult = CombatPathingGoalPolicy::NONE;
    void* p = self->spTargetLocationSearch;
    if (p != nullptr) {
        if (static_cast<Cls_aux*>(p)->field68 == 3) {
            eresult = CombatPathingGoalPolicy::GOAL;
        }
    } else {
        eresult = CombatPathingGoalPolicyFindTargetLocation_IsGoal(self) ? CombatPathingGoalPolicy::GOAL : CombatPathingGoalPolicy::NONE;
    }
    if (eresult == CombatPathingGoalPolicy::GOAL) {
        Cls_vt* vt = static_cast<Cls_vt*>(self->pSearch);
        Cls_58* r = static_cast<Cls_58*>(self->spSearchData);
        Cls_118* q = static_cast<Cls_118*>(vt->ptr118);
        uint32_t v = q->field48 & 0xF;
        r->field58 = v;
    }
    return eresult;
}
}   // namespace ns_CombatPathingGoalPolicyFlank_IsGoal

// @f4 0x141134590  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1107
namespace ns_CombatPathingGoalPolicyFlankDistant_IsGoal {

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Position;
    uint32_t iLocationState;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

class CombatPathingGoalPolicyFlankDistant : public CombatPathingGoalPolicy
{
public:
    NiPoint3 StartLocation;
    NiPoint3 GoalLocation;
    float fFlankDistance;
    bool IsGoal(const CombatNavmeshSearchNode& arNode);
};

// src: PC_PDB_2019 0x141134590
bool CombatPathingGoalPolicyFlankDistant::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    NiPoint3 delta;
    delta.x = arNode.Position.x - GoalLocation.x;
    delta.y = arNode.Position.y - GoalLocation.y;
    delta.z = arNode.Position.z - GoalLocation.z;
    float distanceSq = delta.x * delta.x;
    distanceSq += delta.y * delta.y;
    distanceSq += delta.z * delta.z;
    bool bresult = false;
    __assume(distanceSq == distanceSq);
    if (distanceSq > fFlankDistance * fFlankDistance)
    {
        NiPoint3 startVec;
        startVec.x = StartLocation.x - GoalLocation.x;
        startVec.z = StartLocation.z - GoalLocation.z;
        startVec.y = StartLocation.y - GoalLocation.y;
        delta.y *= startVec.y;
        delta.x *= startVec.x;
        delta.z *= startVec.z;
        if (!(delta.y + delta.x + delta.z >= 0.0f))
            bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatPathingGoalPolicyFlankDistant_IsGoal

// @f4 0x141134760  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatTargetLocationSearch
{
public:
    char pad0[0x68];
    int eState;   // 68
};

class CombatFlankingSearchData
{
public:
    char pad0[0x58];
    unsigned int uiDirection;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->eState == ::CombatTargetLocationSearch::SUCCESS)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiDirection = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatTargetLocationSearch* pFlankTarget;   // 28
    CombatFlankingSearchData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x141134820  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatTargetLocationSearch
{
public:
    char pad0[0x68];
    int eState;   // 68
};

class CombatFlankingSearchData
{
public:
    char pad0[0x58];
    unsigned int uiDirection;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->eState == ::CombatTargetLocationSearch::SUCCESS)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiDirection = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatTargetLocationSearch* pFlankTarget;   // 28
    CombatFlankingSearchData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x1411348e0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
extern "C" uint8_t CombatPathingGoalPolicyFlankDistant_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct CombatNavmeshSearchT {
    uint8_t unk000[0x1c0];
    void* pAlternateGoalNode;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, void* apNode)
{
    uint32_t eresult = CombatPathingGoalPolicyFlankDistant_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (eresult == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (eresult == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return eresult == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x141134950  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlankDistant {
extern "C" uint8_t CombatPathingGoalPolicyFlankDistant_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct CombatNavmeshSearchT {
    uint8_t unk000[0x1c0];
    void* pAlternateGoalNode;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearchT* self, void* apNode)
{
    uint32_t eresult = CombatPathingGoalPolicyFlankDistant_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (eresult == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (eresult == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return eresult == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyFlankDistant

// @f4 0x141134ad0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorChase_LoadGame(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
    }
    CombatBehaviorChase_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_LoadGame

// @f4 0x141134bb0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFlank_LoadGame(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
    }
    CombatBehaviorFlank_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_LoadGame

// @f4 0x141134cf0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_LoadGame {
struct CombatBehaviorThread
{
    char* Stack_pBuffer;             // 0x00
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;          // 0x0c
    char pad[0x110];
    uint32_t uiStackPosition;   // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size) throw();
void CombatBehaviorWatchTarget_ctor(void* obj, float a, float b, uint32_t c) throw();
void CombatBehaviorWatchTarget_LoadGame(void* obj, void* arg) throw();

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_LoadGame(void* self, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t end = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, end);
    uint32_t start = apThread->Stack_uiSize;
    apThread->Stack_uiSize = end;
    void* obj = apThread->Stack_pBuffer + start;
    if (obj) {
        CombatBehaviorWatchTarget_ctor(obj, 0.25f, FLT_MAX, 0);
    }
    CombatBehaviorWatchTarget_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_LoadGame

struct BGSLoadGameBuffer;

// @f4 0x141136580  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlankingMovement {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlankingMovement(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlankingMovement(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* memberArray = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = memberArray->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(memberArray->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* pmember;
        if (index != 0xffffffff)
            pmember = *(void**)((char*)memberArray->data + (uint64_t)index*8);
        else
            pmember = nullptr;

        uint32_t uisaveGameSubBufferSize = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t uisaveGameBufferPosition = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (pmember) {
            void** vt = *(void***)pmember;
            uintptr_t off = *(uint32_t*)((char*)pmember + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(pmember, apLoadGameBuffer, off);
        }
        uint32_t total = uisaveGameBufferPosition + uisaveGameSubBufferSize;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextFlankingMovement

// @f4 0x1411367e0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlankingMovement;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFlankingMovement;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    unsigned int witness = BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlankingMovement;
    if (witness != 2) {
        witness = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlankingMovement, 1, 0);
        if (witness == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                witness = BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlankingMovement;
            } while (witness == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFlankingMovement & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextFlankingMovement |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement);
    }
    if (witness == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextFlankingMovement = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextFlankingMovement;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement

// @f4 0x141136fa0  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextFlankingMovement {
struct Object
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[0x118];
    uint32_t uiStackPosition;
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlankingMovement(void* entry, void* target);
void CombatObjectT_Save_CombatObject(void* target, void* value);

void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextFlankingMovement(Object* object, Object* apThread, void* apSaveGameBuffer)
{
    void* entry = apThread->Stack_pBuffer + apThread->uiStackPosition;
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlankingMovement(entry, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *(void**)entry);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextFlankingMovement

// @f4 0x141136fe0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_SaveGame {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t uiStackPosition;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }
};

// class key unknown (no RTTI)
class CombatBehaviorChase {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    CombatObject* combatObject10;
    CombatObject* combatObject18;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorChase's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChase>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorChase* object = apThread->GetObject<CombatBehaviorChase>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject18);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject08);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject10);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_SaveGame

// @f4 0x141137030  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* ptr);
extern "C" void AITimer_SaveGame(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x120];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_SaveGame(Cls* self, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = apThread->Stack.pBuffer;
    uint8_t* p = base + apThread->uiStackPosition;
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p + 8));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p + 0x10));
    AITimer_SaveGame(p + 0x18, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_SaveGame

// @f4 0x141137080  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* ptr);

struct Cls {
    uint8_t unk00[0x120];
    uint32_t offset;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_SaveGame(Cls* self, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = apThread->Stack.pBuffer;
    uint8_t* p = base + apThread->uiStackPosition;
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p + 8));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p + 0x10));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(p + 0x18));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_SaveGame

// @f4 0x1411370d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_SaveGame {
// src: reasoned layout from this function: the behavior stack (byte data; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;          // 00
    uint8_t unk08[0x118];
    uint32_t uiStackPosition;         // 120
};

// src: reasoned layout from this function: the current frame (two values saved in turn)
struct FrameSaveEntry {
    void* first;    // 00
    void* second;   // 08
};

class BGSSaveFormBuffer;
void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* stream, void* first);    // saves the frame's first value
void CombatObjectT_Save_CombatObject(BGSSaveFormBuffer* stream, void* second);   // saves the frame's second value

// src: the function's name is not known. Saves the current frame's two values to the stream in its third argument.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_SaveGame(void* owner, CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    FrameSaveEntry* entry = reinterpret_cast<FrameSaveEntry*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->first);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, entry->second);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_SaveGame

// @f4 0x141137110  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_SaveGame(void* self, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    uint32_t offset = apThread->uiStackPosition;
    uint8_t* obj = apThread->Stack.pBuffer + offset;
    AITimer_SaveGame(obj + 8, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(obj));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(obj + 0x10));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_SaveGame

// @f4 0x141137160  game/ai/combat/CombatBehaviorTreeNode.inl:59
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
void CombatBehaviorWatchTarget_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorWatchTarget_SaveGame(static_cast<char*>(source->Stack_pBuffer) + source->uiStackPosition, arg);
}

// @f4 0x141137fd0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlankingMovement {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*SaveObject)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlankingMovement(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* memberArray = BSTSingletonImplicit_QInstance_CombatBehaviorContextFlankingMovement(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, memberArray->base.size);
    for (uint32_t i = 0; i < memberArray->base.size; ++i) {
        Entry* pmember = memberArray->begin()[i];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&pmember->field_08), 0);
        uint32_t isizePosition = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t iposition1 = apSaveGameBuffer->iBufferPosition;
        pmember->vtable->SaveObject(pmember, apSaveGameBuffer, pmember->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - iposition1, isizePosition);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextFlankingMovement

// @f4 0x141138090  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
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

struct CombatFlankingSearchData {
    uint8_t unk00[0x34];
    NiPoint3 ChosenLocation; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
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
    const T& Back() const { return data[size - 1]; }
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

extern int32_t BSTArray_ForEach_lambda_65d78d84(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_65d78d84(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_65d78d84(spSearchArea->Shapes, fn) != BSContainer::Continue) {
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
        STATE_SEARCHING = 0,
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

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    CombatFlankingSearchData* pTarget;
    DistractHelper* pHelper;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138090
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyDistract> >::Search()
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
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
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
                NiPoint3 goalLocation = this->pTarget->ChosenLocation;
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->FinishSearch(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x141138350  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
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

struct CombatFlankingSearchData {
    uint8_t unk00[0x34];
    NiPoint3 ChosenLocation; // +0x34
};
struct DistractStateData {
    uint8_t unk00[0x3b];
    uint8_t ucFlags;   // +0x3b
    uint32_t unk3c;    // +0x3c
    float fDist;       // +0x40
};
struct DistractHelper {
    uint8_t unk00[0x170];
    DistractStateData* pState; // +0x170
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

extern int32_t BSTArray_ForEach_lambda_65d78d84(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_65d78d84(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_65d78d84(spSearchArea->Shapes, fn) != BSContainer::Continue) {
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
        STATE_SEARCHING = 0,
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

class CombatPathingGoalPolicyDistract {
public:
    uint8_t unk00[0x28];
    CombatFlankingSearchData* pTarget;
    DistractHelper* pHelper;
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138350
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyDistract, CombatPathingSearchPolicyDistract >::Search()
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
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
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
                NiPoint3 goalLocation = this->pTarget->ChosenLocation;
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->FinishSearch(this)) {
            eState = STATE_FAILED;
        }
        DistractStateData* pState = this->pHelper->pState;
        pState->ucFlags &= 0xfc;
        pState->fDist = 3.402823466e+38f;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x141138c30  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class BSNavmesh;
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

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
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

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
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
        STATE_SEARCHING = 0,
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

class CombatPathingGoalPolicyFlankDistant {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141138c30
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = eresult;
    }

    if (eState != STATE_SEARCHING && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x141138da0  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class BSNavmesh;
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

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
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

extern int32_t BSTArray_ForEach_lambda_2ebd2f63(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_2ebd2f63(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_lambda_2ebd2f63(spSearchArea->Shapes, fn) != 1) {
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
        STATE_SEARCHING = 0,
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

class CombatPathingGoalPolicyFlankDistant {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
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

// src: PC_PDB_2019 0x141138da0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFlankDistant, CombatPathingSearchPolicyStandard >::Search()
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
                eresult = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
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
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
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
        }
        eState = eresult;
    }

    if (eState != STATE_SEARCHING && !spRequest->FinishSearch(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyStandard

// @f4 0x141139700  game/ai/combat/CombatTunnelPath.inl:20
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyDistract_Setup {
struct CombatPathingSearchPolicyTunnel   // the members used here
{
    layout::CombatNavmeshSearch* pSearch;   // 0x00
    char pad08[0x10];
    layout::NiPointer_CombatFlankingSearchData spSearchData;   // 0x18
    char pad20[0x38];
    float fTunnelCost;   // 0x58
    bool bTunneled;   // 0x5c
};

// src: PC_PDB_2019 0x141139700 (declaration types; members are read and written at byte offsets)

extern float fCombatFlankingGoalAngleNear_uValue_str;
float CombatTunnelPathController_CalculateTunnelCost(uint8_t*);
void CombatFlankingSearchData_Setup(uint8_t*, uint8_t*, uint8_t*);
void CombatPathingSearchPolicyFlank_Setup(uint8_t*, uint8_t*);

void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyDistract_Setup(CombatPathingSearchPolicyTunnel* self, uint8_t* apSearch)
{
    CombatPathingSearchPolicyFlank_Setup(reinterpret_cast<uint8_t*>(self), apSearch);
    CombatFlankingSearchData_Setup((uint8_t*)self->spSearchData.m_pObject, (uint8_t*)(reinterpret_cast<uint64_t>(self->pSearch->pBuilder) + (uint64_t)0x18), (uint8_t*)(reinterpret_cast<uint64_t>(self->pSearch->spRequest.pPtr) + (uint64_t)0x58));
    CombatPathingSearchPolicyFlank_Setup(reinterpret_cast<uint8_t*>(self), apSearch);
    self->spSearchData.m_pObject->fGoalAngle = fCombatFlankingGoalAngleNear_uValue_str;
    layout::CombatNavmeshSearch* t0 = self->pSearch;
    CombatPathingRequest* t1 = t0->spRequest.pPtr;
    float calculateTunnelCost = CombatTunnelPathController_CalculateTunnelCost((uint8_t*)t1);
    self->bTunneled = false;
    self->fTunnelCost = calculateTunnelCost;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyDistract_Setup

// @f4 0x141139780  game/ai/combat/CombatTunnelPath.inl:20
namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyFlank_Setup {
void CombatPathingSearchPolicyFlank_Setup();
float CombatTunnelPathController_CalculateTunnelCost(void* object);

class CombatPathingRequest;
struct CombatNavmeshSearch
{
    uint8_t unknown000[0x170];
    CombatPathingRequest* spRequest;
};

struct Object
{
    CombatNavmeshSearch* nested;
    uint8_t unknown008[0x50];
    float value058;
    uint8_t flag05c;
};

void CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyFlank_Setup(Object* object)
{
    CombatPathingSearchPolicyFlank_Setup();
    void* target = object->nested->spRequest;
    float result = CombatTunnelPathController_CalculateTunnelCost(target);
    object->flag05c = 0;
    object->value058 = result;
}
}   // namespace ns_CombatPathingSearchPolicyTunnel_CombatPathingSearchPolicyFlank_Setup

// @f4 0x1411397c0  game/ai/combat/CombatBehaviorFlankingMovement.cpp:1282
namespace ns_CombatPathingSearchPolicyDistract_Setup {
extern "C" void CombatPathingSearchPolicyFlank_Setup(void* self, void* arg);
extern "C" void CombatFlankingSearchData_Setup(void* a, void* b, void* c);
extern "C" float fCombatFlankingGoalAngleNear_uValue_str;

class CombatNavmeshSearch;
class CombatFlankingSearchData;
struct CombatPathingSearchPolicyDistract {
    CombatNavmeshSearch* pSearch;
    uint64_t pRequest;
    uint64_t unk10;
    CombatFlankingSearchData* spSearchData;
};

extern "C" void CombatPathingSearchPolicyDistract_Setup(CombatPathingSearchPolicyDistract* self, CombatNavmeshSearch* apSearch)
{
    CombatPathingSearchPolicyFlank_Setup(self, apSearch);
    void* v0 = self->pSearch;
    void* v18 = self->spSearchData;
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x170);
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(v0) + 0x168);
    rdx = reinterpret_cast<uint8_t*>(rdx) + 0x18;
    r8 = reinterpret_cast<uint8_t*>(r8) + 0x58;
    CombatFlankingSearchData_Setup(v18, rdx, r8);
    CombatPathingSearchPolicyFlank_Setup(self, apSearch);
    void* rax = self->spSearchData;
    *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rax) + 0x44) = fCombatFlankingGoalAngleNear_uValue_str;
}
}   // namespace ns_CombatPathingSearchPolicyDistract_Setup

void* CombatPathDestinationLocation_SetupRequest(void*, void*);

// @f4 0x1411399d0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyDistract {
extern "C" bool CombatPathingRequest_SetupSearch(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyDistract(void* sink);
extern "C" void CombatPathingGoalPolicyDistract_operator_assign(void* self, void* arg);
extern "C" void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyDistract(void* sink);
extern "C" void CombatPathingSearchPolicyFlank_operator_assign(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x168];
    uint8_t unk168[0x30];
    uint8_t unk198[0x8];
};

extern "C" bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyDistract(Cls* self, void* apSearch)
{
    bool bresult = CombatPathingRequest_SetupSearch(self, apSearch);
    if (bresult) {
        void* pgoalPolicy = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyDistract(apSearch);
        if (pgoalPolicy != nullptr) {
            CombatPathingGoalPolicyDistract_operator_assign(pgoalPolicy, &self->unk168);
        }
        void* psearchPolicy = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyDistract(apSearch);
        if (psearchPolicy != nullptr) {
            CombatPathingSearchPolicyFlank_operator_assign(psearchPolicy, &self->unk198);
        }
    }
    return bresult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyDistract

// @f4 0x141139a40  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlank {
// Layout of the combat pathing request: only the policy subobjects this method touches are named.
// src: RTTI, ?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyFlank@@VCombatPathingSearchPolicyFlank
struct CombatPathingRequest {
    char reserved[0x168];
    void* goalPolicy;   // +0x168
    char reserved2[0x30];
    void* searchPolicy; // +0x1a0
};

bool CombatPathingRequest_SetupSearch(void* a1, void* a2);
void* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlank(void* a1);
void CombatPathingGoalPolicyFlank_operator_assign(void* a1, void* a2);
void* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyFlank(void* a1);
void CombatPathingSearchPolicyFlank_operator_assign(void* a1, void* a2);

bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlank(void* self, void* apSearch)
{
    CombatPathingRequest* request = (CombatPathingRequest*)self;
    const bool bresult = CombatPathingRequest_SetupSearch(self, apSearch);
    if (bresult) {
        void* pgoalPolicy = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlank(apSearch);
        if (pgoalPolicy) {
            CombatPathingGoalPolicyFlank_operator_assign(pgoalPolicy, &request->goalPolicy);
        }
        void* psearchPolicy = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyFlank(apSearch);
        if (psearchPolicy) {
            CombatPathingSearchPolicyFlank_operator_assign(psearchPolicy, &request->searchPolicy);
        }
    }
    return bresult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlank

// @f4 0x141139ab0  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlankDistant {
// src: reasoned name unknown; kept as the placeholder.

// Four packed values of the goal policy.
struct GoalValues {
    GoalValues& operator=(const GoalValues& arOther)
    {
        uiA = arOther.uiA;
        uiB = arOther.uiB;
        uiC = arOther.uiC;
        uiD = arOther.uiD;
        return *this;
    }
    uint32_t uiA;
    uint32_t uiB;
    uint32_t uiC;
    uint32_t uiD;
};

// The settings of the flank-distant goal policy.
struct CombatPathingGoalPolicyFlankDistant {
    CombatPathingGoalPolicyFlankDistant& operator=(const CombatPathingGoalPolicyFlankDistant& arOther)
    {
        uiTarget = arOther.uiTarget;
        uiX = arOther.uiX;
        uiY = arOther.uiY;
        uiZ = arOther.uiZ;
        Values = arOther.Values;
        return *this;
    }

    uint64_t uiTarget;
    uint32_t uiX;
    uint32_t uiY;
    uint32_t uiZ;
    GoalValues Values;
};

class CombatNavmeshSearch {
public:
    template <class T>
    T* GetSearchPolicy();
};

template <>
CombatPathingSearchPolicyStandard* CombatNavmeshSearch::GetSearchPolicy<CombatPathingSearchPolicyStandard>();

struct CombatPathingRequestGeneric;

bool CombatPathingRequest_SetupSearch(CombatPathingRequestGeneric* apRequest, CombatNavmeshSearch* apSearch);
CombatPathingGoalPolicyFlankDistant* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearch* apSearch);

// A pathing request that carries its goal and search policy settings.
struct CombatPathingRequestGeneric {
    uint8_t unk000[0x168];
    CombatPathingGoalPolicyFlankDistant GoalData;
    CombatPathingSearchPolicyStandard SearchData;

    bool CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearch* apSearch);
};

// Sets the search up, then copies this request's policy settings into the search's policies.
bool CombatPathingRequestGeneric::CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearch* apSearch)
{
    bool bresult = CombatPathingRequest_SetupSearch(this, apSearch);
    if (bresult) {
        if (CombatPathingGoalPolicyFlankDistant* pGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFlankDistant(apSearch))
            *pGoal = GoalData;
        if (CombatPathingSearchPolicyStandard* pSearch = apSearch->GetSearchPolicy<CombatPathingSearchPolicyStandard>())
            *pSearch = SearchData;
    }
    return bresult;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFlankDistant

// @f4 0x141139ee0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyTunnel

// @f4 0x141139f30  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyDistract_CombatPathingSearchPolicyDistract

// @f4 0x141139f80  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel {
struct CombatNavmeshSearchT;

class CombatPathingRequest {
public:
    virtual void Unknown00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual bool StartSearch(CombatNavmeshSearchT* path);
};

struct CombatNavmeshSearchT {
    bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel();

    uint64_t unk00;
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
    void* pLastSearchedNode;
    uint64_t pStartAStarNode;
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t pBuilder;
    CombatPathingRequest* spRequest;
};

// Whether the path is done: it already has a result, or its policy says so.
bool CombatNavmeshSearchT::CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel()
{
    bool bresult = pLastSearchedNode != 0;
    if (!bresult) {
        if (spRequest->StartSearch(this)) {
            bresult = true;
        }
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyTunnel

// @f4 0x141139fd0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlank_CombatPathingSearchPolicyFlank

// @f4 0x14113a020  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlankDistant_CombatPathingSearchPolicyTunnel

// @f4 0x14113a070  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlankDistant {
struct CombatPathingRequest {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool StartSearch(void* parent);
};
struct CombatNavmeshSearchT {
    uint64_t pad0[0x118 / 8];
    void* pLastSearchedNode;
    uint64_t pad1[(0x170 - 0x120) / 8];
    CombatPathingRequest* spRequest;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlankDistant(CombatNavmeshSearchT* self) {
    bool bresult = (self->pLastSearchedNode != 0);
    if (!bresult && self->spRequest->StartSearch(self)) {
        bresult = true;
    }
    return bresult;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFlankDistant

// @f4 0x14113a0d0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChase_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update(BehaviorThread* apThread)
{
    CombatBehaviorChase_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChase_Update

// @f4 0x14113a0e0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDistract_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update(BehaviorThread* apThread)
{
    CombatBehaviorDistract_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDistract_Update

// @f4 0x14113a0f0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlank_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update(BehaviorThread* apThread)
{
    CombatBehaviorFlank_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlank_Update

// @f4 0x14113a100  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFlankDistant_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update(BehaviorThread* apThread)
{
    CombatBehaviorFlankDistant_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlankDistant_Update

// @f4 0x14113a110  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorStalk_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update(BehaviorThread* apThread)
{
    CombatBehaviorStalk_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorStalk_Update

// @f4 0x14113a120  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorIdle_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update(BehaviorThread* apThread)
{
    CombatBehaviorIdle_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWatchTarget_Update

// @f4 0x14113a130  game/ai/combat/CombatBehaviorTreeNode.inl:271
// src: PDB 1.10.155 name CombatBehaviorTreeCreateContextNode::UpdateContext.
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextFlankingMovement_UpdateContext() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
