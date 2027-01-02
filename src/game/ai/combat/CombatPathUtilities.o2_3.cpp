// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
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
#include "shared/MovementMessage.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "enums/BSCRC32.h"
#include "NiPoint3.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/CombatPathDestinationNone.h"
#include "combat/CombatCoverSearch.h"
#include "combat/PathingRequestFlyHover.h"
#include "CombatPathT.h"
#include "BSTCreateFactory.inl"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/PathingRequestFlyLand.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/PathingRequestFlyOrbit.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "types/BSPathingSolution.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathingGoalPolicyRetreat.h"
#include "combat/CombatPathRequestFlight.h"
#include "combat/PathingRequestFly.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/PathingRequestFlyAction.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"

// @f4 0x14121eb20  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::Create() const;

// @f4 0x14121eb90  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121ec70  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Create() const;

// @f4 0x14121ed00  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121ed50  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121eda0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14121edf0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121ee40  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>::Create() const;

// @f4 0x14121ee90  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121eee0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestWeightedMultiGoal_CombatPathDestinationLocations {
template<class Path, class Request, class Destination> class CombatPathT : public Path, public Request, public Destination {
public:
    virtual ~CombatPathT();
};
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
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Create() const;

// @f4 0x14121f000  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>, CombatObjectBase>::Create() const;

// @f4 0x14121f050  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>::Create() const;

// @f4 0x14121f140  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14121f190  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121f1e0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>, CombatObjectBase>::Create() const;

// @f4 0x14121f230  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>, CombatObjectBase>::Create() const;

// @f4 0x14121f280  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>, CombatObjectBase>::Create() const;

// @f4 0x14121f2d0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121f320  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Create() const;

// @f4 0x14121f370  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Create() const;

// @f4 0x14121f3c0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121f410  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121f4f0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>, CombatObjectBase>::Create() const;

// @f4 0x14121f540  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121f620  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>, CombatObjectBase>::Create() const;

// @f4 0x14121f670  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>, CombatObjectBase>::Create() const;

// @f4 0x14121f750  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>, CombatObjectBase>::Create() const;

// @f4 0x14121f7a0  bssystem/bstcreatefactory.h:110
template CombatObjectBase* BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>, CombatObjectBase>::Create() const;

// @f4 0x14121f7f0  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;

// @f4 0x14121f840  bssystem/bstcreatefactory.h:110
template BSPathingRequest* BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, BSPathingRequest>::Create() const;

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

#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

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

#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x141221740  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple3_NiPoint3()
{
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
