// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <new>
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicyCharge.h"
#include "shared/MovementMessage.h"
#include "shared/CombatPathDestinationRef.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/BGSSaveGameBuffer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/BSPathingRequest.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicyRetreat.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "shared/CombatPathRequestMultiGoal.h"
#include "shared/CombatPathRequestFlight.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRequestOrbit.h"
#include "shared/CombatPathRequestStandard.h"
#include "enums/BSCRC32.h"
#include "NiPoint3.h"

// @f4 0x14121eb20  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

void CombatCoveredPath_ctor(char*);
void CombatPathRequestHover_ctor(char*);
extern char CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone()
{
    int value1 = MemoryManager_Instance_uiinitFence;
    if (value1 != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    char* result3 = static_cast<char*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x98, 0, false));
    if (result3 != 0) {
        CombatCoveredPath_ctor(result3);
        CombatPathRequestHover_ctor((result3 + 0x78));
        *reinterpret_cast<char**>(result3) = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone;
        return result3;
    }
    return result3;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121eb90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestLanding(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121ec70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {
extern uint8_t CombatPathT_vftable_55[];
extern uint8_t CombatPathT_vftable_56[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatCoveredPath_ctor(uint64_t);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void)

{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence));
  }
  uint64_t *destination1 = (uint64_t *)MemoryManager_Allocate(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),(uint64_t)(0xd0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != nullptr) {
    CombatCoveredPath_ctor((uint64_t)(destination1));
    destination1[0x19] = 0;
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((uint64_t)(destination1 + 0xf));
    *destination1 = (uint64_t)CombatPathT_vftable_55;
    destination1[0xf] = (uint64_t)CombatPathT_vftable_56;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121ed00  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestOrbit;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestOrbit(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121ed50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestRotatePath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestRotatePath(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121eda0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121edf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121ee40  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121ee90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationLocation;

class CombatPathRequestStraightPath;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatCoveredPath_CombatPathRequestStraightPath(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath

// @f4 0x14121eee0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

class CombatCoveredPath;
class CombatPathRequestWeightedMultiGoal;
struct GoalArrayStorage;
struct GoalArrayCount;

void CombatCoveredPath_ctor(CombatCoveredPath* path) throw();
void CombatPathRequestWeightedMultiGoal_ctor(CombatPathRequestWeightedMultiGoal* request) throw();
void BSTArrayHeapAllocator_ctor(GoalArrayStorage* storage) throw();
void BSTArrayBase_ctor(GoalArrayCount* count) throw();

class __declspec(novtable) CombatCoveredPath
{
public:
    CombatCoveredPath() throw() { CombatCoveredPath_ctor(this); }
    virtual ~CombatCoveredPath();

private:
    uint32_t m_uiRefCount;
    uint8_t coveredPathState[0x6c];
};

class CombatPathingRequest;
class CombatPathRequestWeightedMultiGoal
{
public:
    CombatPathRequestWeightedMultiGoal() throw() { CombatPathRequestWeightedMultiGoal_ctor(this); }

private:
    CombatPathingRequest* spRequest;
    void* CostArray_pBuffer;
    void* searchContext;
    void* result;
};

struct GoalArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;

    GoalArrayStorage() throw() { BSTArrayHeapAllocator_ctor(this); }
};

struct GoalArrayCount
{
    uint32_t iSize;

    GoalArrayCount() throw() { BSTArrayBase_ctor(this); }
};

class CombatPathDestinationLocations
{
    GoalArrayStorage storage;
    GoalArrayCount length;
};

template <class Request, class Destination>
struct CombatPathComponents
{
    Request request;
    Destination destination;
};

typedef CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal,
                    CombatPathDestinationLocations> WeightedCoveredPath;

WeightedCoveredPath* BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(WeightedCoveredPath), 0, false);
    return memory ? new (memory) WeightedCoveredPath : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations

// @f4 0x14121ef70  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {
extern uint8_t CombatPathT_vftable_64[];
extern uint8_t CombatPathT_vftable_65[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatCoveredPath_ctor(uint64_t);
void CombatPathRequestWeightedMultiGoal_ctor(uint64_t);
void CombatPathDestinationRefs_ctor_CombatPathUtilities_2(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void)

{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence));
  }
  uint64_t *destination1 = (uint64_t *)MemoryManager_Allocate(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),(uint64_t)(0xe8),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != nullptr) {
    CombatCoveredPath_ctor((uint64_t)(destination1));
    CombatPathRequestWeightedMultiGoal_ctor((uint64_t)(destination1 + 0x19));
    CombatPathDestinationRefs_ctor_CombatPathUtilities_2((uint64_t)(destination1 + 0xf));
    *destination1 = (uint64_t)CombatPathT_vftable_64;
    destination1[0xf] = (uint64_t)CombatPathT_vftable_65;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121f000  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationFollowActor;

class CombatPathingGoalPolicyFollow;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPathUtilities_17(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x110, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPathUtilities_17(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor

// @f4 0x14121f050  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone {
class MemoryManager;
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

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

extern const NiPoint3 NiPoint3_ZERO;
class CombatPathingGoalPolicy {
    CombatPathingRequest* pRequest;
public:
    CombatPathingGoalPolicy() : pRequest(0) {}
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
    NiPoint3 Location;
    float fMinDistance;
public:
    CombatPathingGoalPolicyRetreat() : Location(NiPoint3_ZERO), fMinDistance(0) {}
};
class CombatNavmeshSearch;
class CombatPathingSearchPolicyStandard {
public:
    CombatPathingSearchPolicyStandard()
        : pSearch(0), pRequest(0), bBackwardSearch(false), bLargeActor(false),
          bCanWalk(true), bCanSwim(false), bCanFloat(false) {}
    CombatNavmeshSearch* pSearch;
    CombatPathingRequest* pRequest;
    bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

class CombatPathDestinationNone {};

typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> RetreatPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<>
// src: PC_PDB_2019 0x14121f050
CombatObjectBase* BSTDerivedCreator<RetreatPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(RetreatPath), 0, false);
    return new (storage) RetreatPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone

// @f4 0x14121f140  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor

// @f4 0x14121f190  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x68, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation

// @f4 0x14121f1e0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestFlight;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef

// @f4 0x14121f230  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathRequestFlyingAttack;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack(void* memory);  // CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestFlyingAttack(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone

// @f4 0x14121f280  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestHover_CombatPathDestinationNone {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationNone;

class CombatPathRequestHover;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestHover(void* memory);  // CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestHover(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestHover_CombatPathDestinationNone

// @f4 0x14121f2d0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocation;

class CombatPathRequestLanding;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestLanding(void* memory);  // CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestLanding(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation

// @f4 0x14121f320  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void* memory);  // CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations

// @f4 0x14121f370  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs {

// A 0x98-byte object built in place by CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs.
struct CombatObjectBase
{
    uint8_t contents[0x98];
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void* memory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateObject(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates and constructs a managed object; returns null when the allocation fails.
CombatObjectBase* BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs()
{
    void* memory = AllocateObject(sizeof(CombatObjectBase));
    return memory ? CombatPathT_ctor_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(memory) : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs

// @f4 0x14121f3c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestOrbit(void* memory);  // CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestOrbit(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation

// @f4 0x14121f410  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern long NiRefObject_ms_uiObjects;

// The engine heap, set up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Four bounds that start at the lowest float.
struct CombatPathBounds {
    CombatPathBounds()
        : minX(-3.402823466e+38f), minY(-3.402823466e+38f), maxX(-3.402823466e+38f), maxY(-3.402823466e+38f)
    {
    }

    float minX;
    float minY;
    float maxX;
    float maxY;
};

extern NiPoint3 NiPoint3_ZERO;
extern float CombatPath_DEFAULT_RADIUS;

// src: RTTI (NiRefObject)
class NiRefObject {
public:
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }
    static void operator delete(void* block);

    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

// A counted reference to an engine object.  src: modding community (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer(T* object = 0) : object(object)
    {
        if (object) {
            _InterlockedIncrement((long*)&object->refCount);
        }
    }

    T* object;
};

// A time that starts unset.
struct CombatPathTimer {
    CombatPathTimer() : seconds(CombatPath_DEFAULT_RADIUS) {}

    float seconds;
};

// The first block of a combat path; only its first word is set up front.
struct CombatPathHeader {
    CombatPathHeader() : count(0) {}

    uint32_t count;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};

// src: RTTI (CombatPath)
class CombatPath : public NiRefObject {
public:
    CombatPath()
        : spPathController_m_pObject(0), Flags_Flags(0), unk40(0), unk48(NiPoint3_ZERO)
    {
    }
    virtual ~CombatPath();

    CombatPathHeader unk10;
    CombatPathBounds unk20;
    uint64_t spPathController_m_pObject;
    uint32_t Flags_Flags;
    uint64_t unk40;
    NiPoint3 unk48;
    NiPointer<NiRefObject> unk58;
    CombatPathTimer unk60;
};

// src: RTTI (CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>)
template <class Base, class Request, class Destination>
class CombatPathT : public Base {
public:
    CombatPathT() {}
    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation> RotateCombatPath;

RotateCombatPath* BSTDerivedCreator_Create_CombatPathRequestRotatePath()
{
    return new RotateCombatPath();
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation

// @f4 0x14121f4f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationActor;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x88, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor

// @f4 0x14121f540  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation {
// BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard,
// CombatPathDestinationLocation>, CombatObjectBase>::Create
// Virtual slot 1 of the creator the pack names from the executable's type
// information.  src: RTTI
//
// The created object is taken out of the memory manager's own block and built in
// place: the reference-counted root, then the path, then the specialised derived
// class.  A failed allocation yields nothing.

// Named by the creator's type: CombatObjectBase is the base it deals in, and the two
// arguments specialise the path.  Only the names are evidence here.

extern long NiRefObject_ms_uiObjects;  // live reference-counted objects

// Reference-counted root; every construction counts itself.
class NiRefObject
{
public:
    __forceinline NiRefObject()
    {
        referenceCount = 0;
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }

    virtual ~NiRefObject();

    uint32_t referenceCount;  // 0x08
};

// What the path's floats start at: data globals, so each one is read from memory
// rather than written as a literal of its own.
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float CombatPath_DEFAULT_RADIUS;

// The path's first words, built as an object of its own so its initialisation
// happens once the path answers as itself.  Only its first word is written while
// the object is built; the rest of the space is left as it was found.
class CombatPathHead
{
public:
    __forceinline CombatPathHead()
    {
        field10 = 0;
    }

    uint32_t field10;     // 0x00
    uint32_t gap04[3];    // 0x04  left alone while the object is built
};

// The path's four pattern words.  Nothing here says what the pattern means, only
// that these four are written first and all to the same value.
class AITimer
{
public:
    __forceinline AITimer()
    {
        field20[0] = 0xff7fffff;
        field20[1] = 0xff7fffff;
        field20[2] = 0xff7fffff;
        field20[3] = 0xff7fffff;
    }

    uint32_t field20[4];  // 0x00
};

// The path's cleared words, written after the pattern ones.
class CombatPathCleared
{
public:
    __forceinline CombatPathCleared()
    {
        field30 = 0;
        field38 = 0;
        field40 = 0;
    }

    uint64_t field30;     // 0x00
    uint32_t field38;     // 0x08
    uint64_t field40;     // 0x10  padded out to the floats
};

// The path's float fields and the space between them, read from the defaults the
// path starts with.  The last of them comes from elsewhere, so it is not part of
// the same set of reads.
class CombatPathFloats
{
public:
    __forceinline CombatPathFloats()
    {
        value48 = NiPoint3_ZERO;
        value4c = NiPoint3_ZERO_y;
        value50 = NiPoint3_ZERO_z;
        field58 = 0;
        value60 = CombatPath_DEFAULT_RADIUS;
    }

    float value48;        // 0x00
    float value4c;        // 0x04
    float value50;        // 0x08
    uint32_t gap0c;       // 0x0c
    uint64_t field58;     // 0x10
    float value60;        // 0x18
};

// The path being built: the reference-counted root, then the path's own fields in
// the groups the game initialises them in.
class CombatPath : public NiRefObject
{
public:
    __forceinline CombatPath()
        : NiRefObject()
    {
    }

    virtual ~CombatPath();

    CombatPathHead head;        // 0x10
    AITimer pattern;  // 0x20
    CombatPathCleared cleared;  // 0x30
    CombatPathFloats floats;    // 0x48
};

// The object this creator makes: a path specialised by a request and a destination.
template <class Path, class Request, class Destination>
class CombatPathT : public Path
{
public:
    __forceinline CombatPathT()
        : Path()
    {
    }

    virtual ~CombatPathT();
};

typedef CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>
    SpecialisedPath;

extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern uint32_t MemoryManager_Instance_uiinitFence;       // its readiness state

// Brings the memory manager up, once, and marks that state ready.
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual ~BSTDerivedCreator();

    // The object is handed out as itself: nothing here converts it to the base the
    // creator names, so the pointer the block came back as is the pointer returned.
    virtual Derived* Create();
};

template <>
SpecialisedPath* BSTDerivedCreator<SpecialisedPath, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Instance_cbuffer.Allocate(sizeof(SpecialisedPath), 0, false);

    SpecialisedPath* created;
    if (memory != 0) {
        created = new (memory) SpecialisedPath;
    } else {
        created = 0;
    }

    return created;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation

// @f4 0x14121f620  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationRef;

class CombatPathRequestStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void* memory);  // CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x80, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef

// @f4 0x14121f670  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation {
class MemoryManager;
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

class CombatObjectSaveLoadManager;
class BGSLoadGameBuffer;
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

template<class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};

class CombatPathController;

class AITimer {
    float fStartTime, fTargetTime;
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};

template<unsigned Bits, unsigned AgeShift> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
template<class T> class CombatFlagsT {
    T flags;
public:
    CombatFlagsT() : flags(0) {}
};
class CombatPath : public CombatObject {
public:
    virtual ~CombatPath();
    enum STATE : int;
    enum SPEED : int;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState, eLastState;
    SPEED eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathingRequestStandard;
template<class Request> class CombatPathRequest {
    NiPointer<Request> spRequest;
};
class CombatPathRequestStraightPath : public CombatPathRequest<CombatPathingRequestStandard> {};

extern float CombatPath_DEFAULT_RADIUS;
extern const NiPoint3 NiPoint3_ZERO;
class TESForm;
class BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
public:
    BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
};
class CombatPathDestinationLocation {
    BGSWorldLocation Destination;
    float fRadius;
public:
    CombatPathDestinationLocation() : fRadius(CombatPath_DEFAULT_RADIUS) {}
};
typedef CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation> StraightPath;

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x14121f670
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template CombatObjectBase* BSTDerivedCreator<StraightPath, CombatObjectBase>::Create() const;
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation

// @f4 0x14121f750  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatObjectBase;

class CombatPath;

class CombatPathDestinationLocations;

class CombatPathRequestWeightedMultiGoal;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x78, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal

// @f4 0x14121f7a0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathDestinationRefs;

class CombatPathRequestWeightedMultiGoal;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void* memory);  // CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs

// @f4 0x14121f7f0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyFollow;

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatPathUtilities_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1e8, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatPathUtilities_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow

// @f4 0x14121f840  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement_2(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x198, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorCloseMovement_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat

// @f4 0x14121f890  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatApproachTargetPathController {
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

// A pair of floats that start at the lowest float.  src: reasoned
struct AITimer {
    AITimer() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    CombatPathController* path;
};

// Moves a combat actor toward its target.  src: RTTI (vtable name); layout src: reasoned
class CombatApproachTargetPathController : public CombatPathController {
public:
    CombatApproachTargetPathController()
    {
    }
    ~CombatApproachTargetPathController();

    Counter state;
    uint8_t unknown1c[0x10];
    AITimer distance;
    Counter count;
};

// Allocates and constructs a new CombatApproachTargetPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatApproachTargetPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x38, 0, false);  // sizeof(CombatApproachTargetPathController)
    return memory ? new (memory) CombatApproachTargetPathController : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatApproachTargetPathController

// @f4 0x14121f920  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatFollowTargetPathController {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

extern long NiRefObject_ms_uiObjects;
void MemoryManager_UpdateInitState(void* manager, int* state);

// src: RTTI (vtable ??_7NiRefObject@@6B@)
class NiRefObject
{
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject() throw();

    uint32_t refCount;   // 0x08
};

// src: RTTI
class CombatObjectBase : public NiRefObject
{
public:
    CombatObjectBase() : v10(0) {}
    void* v10;
    virtual ~CombatObjectBase() throw();
};

struct Follow
{
    Follow() throw() : v18(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f), v28(0), v30(0) {}
    uint32_t v18;
    uint32_t pad1c;
    float minA;
    float minB;
    void* v28;
    uint32_t v30;
};

// src: RTTI (vtable ??_7CombatFollowTargetPathController@@6B@)
class CombatFollowTargetPathController : public CombatObjectBase
{
public:
    CombatFollowTargetPathController() {}
    virtual ~CombatFollowTargetPathController() throw();

    Follow f;
};

template <class Derived, class Base>
class BSTDerivedCreator
{
public:
    virtual Base* Create();
};

template <>
CombatObjectBase* BSTDerivedCreator<CombatFollowTargetPathController, CombatObjectBase>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x38, 0, false);
    return memory ? new (memory) CombatFollowTargetPathController() : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatFollowTargetPathController

// @f4 0x14121f9b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Create {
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

// Smooths the path of a combat actor.  src: RTTI (vtable name); layout src: reasoned
class CombatPathingTweener : public CombatObjectBase {
public:
    CombatPathingTweener()
    {
    }
    ~CombatPathingTweener();

    Counter state;
    uint8_t unknown14[0x1c];
};

// Allocates and constructs a new CombatPathingTweener.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatPathingTweener, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x30, 0, false);  // sizeof(CombatPathingTweener)
    return memory ? new (memory) CombatPathingTweener : 0;
}
}   // namespace ns_BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Create

// @f4 0x14121fa20  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFollow {

template <class TGoalPolicy, class TSearchPolicy>
class CombatPathingRequestGeneric
{
    unsigned char pad[0x144];
    volatile unsigned int Flags;

public:
    void* CreateBuilder(void* arg1);
};

void* CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(void* arg0, void* arg1);

void* CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::CreateBuilder(void* arspSolution)
{
    unsigned char bit = (this->Flags >> 1) & 1;
    if (bit)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(this, arspSolution);
    return CombatPathBuilderUtilities_CreateBuilder_CombatPathingGoalPolicyFollow(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyFollow

// @f4 0x14121fa30  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow {
// CombatPathBuilderT, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFollow;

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

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x250, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x258, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyFollow;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyFollow

// @f4 0x141220d80  bssystem/bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathMovementMessageEvent(void*, MovementMessage* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x141220da0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220dc0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_2(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220de0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_3(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e00  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_4(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e20  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_5(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e40  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestFlyingAttack(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e60  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestHover(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220e80  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestLanding(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ea0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_6(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ec0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_7(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220ee0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestOrbit(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f00  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestRotatePath(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f20  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_8(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f40  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_9(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f60  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_10(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220f80  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStraightPath(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fa0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_11(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fc0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatPathUtilities_12(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141220fe0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221000  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_2(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221020  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221040  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221060  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221080  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestFlyingAttack(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestHover(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestLanding(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412210e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathUtilities(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221100  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221120  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestOrbit(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221140  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestRotatePath(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221160  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221180  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathUtilities(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestStraightPath(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412211e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_3(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221200  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatPathUtilities_4(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221220  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFollow(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221240  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221260  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221280  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlight_CombatPathDestinationRef(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412212e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestHover_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221300  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestLanding_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221320  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestMultiGoal(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221340  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221360  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestOrbit_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221380  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestRotatePath(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412213e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221400  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestStraightPath(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221420  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathUtilities(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221440  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221460  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFollow_CombatPathDestinationFollowActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221480  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyRetreat_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlight_CombatPathDestinationActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlight_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412214e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlight_CombatPathDestinationRef(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221500  bssystem/bstcreatefactory.h:111
struct CleanupContext;
struct ManagedObject
{
    virtual ~ManagedObject();
};

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestFlyingAttack_CombatPathDestinationNone(CleanupContext*, ManagedObject* apCreatedObject)
{
    if (apCreatedObject)
    {
        delete apCreatedObject;
    }
}

// @f4 0x141221520  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestHover_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221540  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221560  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationLocations(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221580  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestOrbit_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestRotatePath_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412215e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStandard_CombatPathDestinationActor(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221600  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStandard_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221620  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStandard_CombatPathDestinationRef(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221640  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestStraightPath_CombatPathDestinationLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221660  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestWeightedMultiGoal(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221680  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationRefs(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1412216a0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyFollow(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1412216c0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyRetreat(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1412216e0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatApproachTargetPathController(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221700  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatFollowTargetPathController(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221720  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatPathingTweener_CombatObjectBase_Destroy(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221740  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple3_NiPoint3()
{
}

// @f4 0x141221750  game/ai/combat/CombatPathBuilder.inl:378
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool FinishSearch(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* spRequest;
    char unk178[0x50];
    int eState;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->spRequest->FinishSearch(self))
        self->eState = 2;
}

// @f4 0x141221780  game/ai/combat/CombatPathBuilder.inl:378
struct Virtual11
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
	virtual void F3();
	virtual void F4();
	virtual void F5();
	virtual void F6();
	virtual void F7();
	virtual void F8();
	virtual void F9();
	virtual bool FinishSearch(void* apArg);
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<Virtual11**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}

// @f4 0x1412217c0  bscore/BSTArray.inl:481
// src: PDB 1.10.155 name BSTArray::GetAt; description (ours): returns the address of the indexed entry using the observed byte stride.
const uint8_t* BSTArray_BSPathingStart_BSTArrayHeapAllocator_GetAt(const uint8_t* const* fields, uint32_t index) {
    return fields[0] + static_cast<size_t>(index) * 0x38;
}

// @f4 0x1412217d0  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFollow {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x1412217d0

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
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFollow

extern uint32_t CombatPathDestinationRef_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard;
extern uint32_t CombatPathRequestStandard_GetClassType_uiclassType;
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();
uint32_t CombatObjectBase_GenerateClassType(const char*);
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef |= 1;
        if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
            CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
            CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
        }
        uint32_t value = CombatPathRequestStandard_GetClassType_uiclassType;
        if ((CombatPathDestinationRef_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
            CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
        }
        uint32_t value2 = CombatPathDestinationRef_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef = CombatSharedPathT_CombatCoveredPath_GetClassType() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationRef;
}

extern unsigned int CombatObjectBase_GenerateClassType(const char* name);
extern unsigned int CombatCoveredPath_GetClassType_local_static_guard;
extern unsigned int CombatCoveredPath_GetClassType_uiclassType;
extern unsigned int CombatPathRequestStandard_GetClassType_local_static_guard;
extern unsigned int CombatPathRequestStandard_GetClassType_uiclassType;
extern unsigned int CombatPathDestinationActor_GetClassType_local_static_guard;
extern unsigned int CombatPathDestinationActor_GetClassType_uiclassType;
extern unsigned int CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
extern unsigned int CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
inline unsigned int FirstKey()
{
    if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
inline unsigned int SecondKey()
{
    if ((CombatPathRequestStandard_GetClassType_local_static_guard & 1) == 0) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
inline unsigned int ThirdKey()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}
unsigned int CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor |= 1;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestStandard_CombatPathDestinationActor;
}

// @f4 0x141224f20  game/ai/combat/CombatPath.h:641
namespace ns_CombatPathDestinationFollowActor_GetClassType {
extern uint32_t CombatPathDestinationFollowActor_GetClassType_local_static_guard, CombatPathDestinationFollowActor_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationFollowActor; caches the registered type ID.
uint32_t CombatPathDestinationFollowActor_GetClassType() {
    if (!(CombatPathDestinationFollowActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationFollowActor_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationFollowActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationFollowActor");
    }
    return CombatPathDestinationFollowActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationFollowActor_GetClassType

// @f4 0x141224f60  game/ai/combat/CombatPath.h:554
namespace ns_CombatPathDestinationLocations_GetClassType {
extern uint32_t CombatPathDestinationLocations_GetClassType_local_static_guard, CombatPathDestinationLocations_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationLocations; caches the registered type ID.
uint32_t CombatPathDestinationLocations_GetClassType() {
    if (!(CombatPathDestinationLocations_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocations_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationLocations_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocations");
    }
    return CombatPathDestinationLocations_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationLocations_GetClassType

// @f4 0x141224fa0  game/ai/combat/CombatPath.h:577
namespace ns_CombatPathDestinationRef_GetClassType {
extern uint32_t CombatPathDestinationRef_GetClassType_local_static_guard, CombatPathDestinationRef_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationRef; caches the registered type ID.
uint32_t CombatPathDestinationRef_GetClassType() {
    if (!(CombatPathDestinationRef_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRef_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationRef_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRef");
    }
    return CombatPathDestinationRef_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationRef_GetClassType

// @f4 0x141224fe0  game/ai/combat/CombatPath.h:598
namespace ns_CombatPathDestinationRefs_GetClassType {
extern uint32_t CombatPathDestinationRefs_GetClassType_local_static_guard, CombatPathDestinationRefs_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationRefs; caches the registered type ID.
uint32_t CombatPathDestinationRefs_GetClassType() {
    if (!(CombatPathDestinationRefs_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationRefs_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationRefs_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationRefs");
    }
    return CombatPathDestinationRefs_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationRefs_GetClassType

// @f4 0x141225020  game/ai/combat/CombatPath.h:391
namespace ns_CombatPathRequestFlight_GetClassType {
extern uint32_t CombatPathRequestFlight_GetClassType_local_static_guard, CombatPathRequestFlight_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlight; caches the registered type ID.
uint32_t CombatPathRequestFlight_GetClassType() {
    if (!(CombatPathRequestFlight_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlight_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlight_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlight");
    }
    return CombatPathRequestFlight_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestFlight_GetClassType

// @f4 0x141225060  game/ai/combat/CombatPath.h:460
namespace ns_CombatPathRequestFlyingAttack_GetClassType {
extern uint32_t CombatPathRequestFlyingAttack_GetClassType_local_static_guard, CombatPathRequestFlyingAttack_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestFlyingAttack; caches the registered type ID.
uint32_t CombatPathRequestFlyingAttack_GetClassType() {
    if (!(CombatPathRequestFlyingAttack_GetClassType_local_static_guard & 1)) {
        CombatPathRequestFlyingAttack_GetClassType_local_static_guard |= 1;
        return CombatPathRequestFlyingAttack_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestFlyingAttack");
    }
    return CombatPathRequestFlyingAttack_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestFlyingAttack_GetClassType

// @f4 0x1412250a0  game/ai/combat/CombatPath.h:442
namespace ns_CombatPathRequestHover_GetClassType {
extern uint32_t CombatPathRequestHover_GetClassType_local_static_guard, CombatPathRequestHover_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestHover; caches the registered type ID.
uint32_t CombatPathRequestHover_GetClassType() {
    if (!(CombatPathRequestHover_GetClassType_local_static_guard & 1)) {
        CombatPathRequestHover_GetClassType_local_static_guard |= 1;
        return CombatPathRequestHover_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestHover");
    }
    return CombatPathRequestHover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestHover_GetClassType

// @f4 0x1412250e0  game/ai/combat/CombatPath.h:422
namespace ns_CombatPathRequestLanding_GetClassType {
extern uint32_t CombatPathRequestLanding_GetClassType_local_static_guard, CombatPathRequestLanding_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestLanding; caches the registered type ID.
uint32_t CombatPathRequestLanding_GetClassType() {
    if (!(CombatPathRequestLanding_GetClassType_local_static_guard & 1)) {
        CombatPathRequestLanding_GetClassType_local_static_guard |= 1;
        return CombatPathRequestLanding_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestLanding");
    }
    return CombatPathRequestLanding_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestLanding_GetClassType

// @f4 0x141225120  game/ai/combat/CombatPath.h:340
extern uint32_t CombatPathRequestMultiGoal_GetClassType_local_static_guard, CombatPathRequestMultiGoal_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestMultiGoal; caches the registered type ID.
uint32_t CombatPathRequestMultiGoal_GetClassType() {
    if (!(CombatPathRequestMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestMultiGoal");
    }
    return CombatPathRequestMultiGoal_GetClassType_uiclassType;
}

// @f4 0x141225160  game/ai/combat/CombatPath.h:404
namespace ns_CombatPathRequestOrbit_GetClassType {
extern uint32_t CombatPathRequestOrbit_GetClassType_local_static_guard, CombatPathRequestOrbit_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestOrbit; caches the registered type ID.
uint32_t CombatPathRequestOrbit_GetClassType() {
    if (!(CombatPathRequestOrbit_GetClassType_local_static_guard & 1)) {
        CombatPathRequestOrbit_GetClassType_local_static_guard |= 1;
        return CombatPathRequestOrbit_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestOrbit");
    }
    return CombatPathRequestOrbit_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestOrbit_GetClassType

// @f4 0x1412251a0  game/ai/combat/CombatPath.h:332
namespace ns_CombatPathRequestStandard_GetClassType {
extern uint32_t CombatPathRequestStandard_GetClassType_local_static_guard, CombatPathRequestStandard_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStandard; caches the registered type ID.
uint32_t CombatPathRequestStandard_GetClassType() {
    if (!(CombatPathRequestStandard_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStandard_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStandard_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStandard");
    }
    return CombatPathRequestStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestStandard_GetClassType

// @f4 0x1412251e0  game/ai/combat/CombatPath.h:370
namespace ns_CombatPathRequestStraightPath_GetClassType {
extern uint32_t CombatPathRequestStraightPath_GetClassType_local_static_guard, CombatPathRequestStraightPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestStraightPath; caches the registered type ID.
uint32_t CombatPathRequestStraightPath_GetClassType() {
    if (!(CombatPathRequestStraightPath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestStraightPath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestStraightPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestStraightPath");
    }
    return CombatPathRequestStraightPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestStraightPath_GetClassType

// @f4 0x141225220  game/ai/combat/CombatPath.h:353
namespace ns_CombatPathRequestWeightedMultiGoal_GetClassType {
extern uint32_t CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard, CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestWeightedMultiGoal; caches the registered type ID.
uint32_t CombatPathRequestWeightedMultiGoal_GetClassType() {
    if (!(CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard & 1)) {
        CombatPathRequestWeightedMultiGoal_GetClassType_local_static_guard |= 1;
        return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestWeightedMultiGoal");
    }
    return CombatPathRequestWeightedMultiGoal_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathRequestWeightedMultiGoal_GetClassType

// @f4 0x141225260  game/ai/combat/CombatPathUtilities.h:223
namespace ns_CombatPathingGoalPolicyFollow_GetClassType {
extern unsigned int CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFollow", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFollow()
{
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFollow", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFollow_GetClassType

// @f4 0x1412252b0  game/ai/combat/CombatPathUtilities.h:255
namespace ns_CombatPathingTweener_GetClassType {
extern uint32_t CombatPathingTweener_GetClassType_local_static_guard, CombatPathingTweener_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathingTweener; caches the registered type ID.
uint32_t CombatPathingTweener_GetClassType() {
    if (!(CombatPathingTweener_GetClassType_local_static_guard & 1)) {
        CombatPathingTweener_GetClassType_local_static_guard |= 1;
        return CombatPathingTweener_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathingTweener");
    }
    return CombatPathingTweener_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingTweener_GetClassType

// @f4 0x141225320  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel {
// src: reasoned name - lazily resolved goal-policy type ID for a combat navmesh search.
// The search object embeds its follow goal policy at offset 0x1d0.
struct CombatNavmeshSearch
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t pBestNodeSoFar;
    uint64_t pLastSearchedNode;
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
    uint64_t spRequest_pPtr;
    uint64_t NodeArray_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t LinkArray_pBuffer;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t WaypointArray_pBuffer;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t pAlternateGoalNode;
    uint64_t unk1C8;
    void* followGoalPolicy; // +0x1d0
};

// Cached hash of "CombatPathingGoalPolicyFollow" and the one-time initialization flag.
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;

// String hash: stores the hash of name into out and returns the number of characters consumed.
extern uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const char* name, int caseMode, uint32_t seed);

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel(CombatNavmeshSearch* self, uint32_t policyId)
{
    uint32_t flags = CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
    uint32_t hash;
    if ((flags & 1u) == 0)
    {
        flags |= 1u;
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard = flags;
        uint32_t value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&value, "CombatPathingGoalPolicyFollow", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = value;
        hash = value;
    }
    else
    {
        hash = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
    }

    if (hash == policyId && self != nullptr)
        return &self->followGoalPolicy;
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyTunnel

// @f4 0x1412253a0  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFollow_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFollow_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFollow_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, "CombatPathingGoalPolicyFollow", BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFollow_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFollow_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestMultiGoal_CombatPathDestinationRefs();

void CombatPathT_GetClassType_CombatPath_CombatPathRequestLanding_CombatPathDestinationLocation();
