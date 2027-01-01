// Functions of game/ai/combat/CombatBehaviorSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <type_traits>
#include <windows.h>
#include <emmintrin.h>
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/CombatPathRefObject.h"
#include "shared/CombatPathT.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/OpGreaterThan.h"
#include "shared/PopStackObject.h"
#include "shared/RefCounted.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "Actor.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "NiPointer.h"
#include "shared/CombatPathingGoalPolicySearchWander.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatCoveredPath.h"
#include "shared/CombatSharedPathT.h"
#include "shared/CombatPathRequestGeneric.h"
#include "shared/CombatPathDestinationLocation.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/CombatPathingGoalPolicySearch.h"
#include "shared/BGSSaveGameBuffer.h"
#include "BSPointerHandle.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingSolution.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "fields/CombatBehaviorThread.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BSPathingLOSMap.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatPathingGoalPolicyLocation.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextSearch.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatController.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatRayCastPath.h"
#include "types/CombatPathingGoalPolicyInvestigateLocation.h"
#include "shared/CombatPathRequestRotatePath.h"
#include "enums/BSCRC32.h"
#include "layout/CombatBehaviorStack.h"
#include "layout/CombatBehaviorThread.h"

// @f4 0x1411a6ed0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextSearch;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextSearch@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextSearch

// @f4 0x1411a6f30
namespace ns_CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_CombatBehaviorContextSearch {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_CombatBehaviorContextSearch(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_scalar_deleting_dtor_CombatBehaviorContextSearch

// @f4 0x1411a6f90
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFunc2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFunc2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorFunc2

// @f4 0x1411a6ff0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearch {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearch(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a7050
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchCenter {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchCenter(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchCenter

// @f4 0x1411a70b0
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchInvestigateFromCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateFromCover;

class GameSettingCollection;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorTreeNodeObject1;

template <class T> class SettingT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object);  // CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject1@VCombatBehaviorSearchInvestigateFromCover@@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAV?$SettingT@VGameSettingCollection@@@@@ZPEAV1@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject1<CombatBehaviorSearchInvestigateFromCover, CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(SettingT<GameSettingCollection>*), SettingT<GameSettingCollection>*>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411a7110
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchLocation(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchLocation

// @f4 0x1411a7170
namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchWander {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchWander(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject1_scalar_deleting_dtor_CombatBehaviorSearchWander

// @f4 0x1411a71d0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSearchInvestigateDoor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSearchInvestigateDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411a7230
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSearchTakeCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorSearchTakeCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorSearchTakeCover

// @f4 0x1411a7290
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearch {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearch@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a72f0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchCenter {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchCenter@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchCenter

// @f4 0x1411a7350
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchInvestigateDoor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchInvestigateDoor@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411a73b0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchInvestigateFromCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchInvestigateFromCover@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411a7410
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchLocation {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSearchLocation@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchLocation

// @f4 0x1411a7470
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchTakeCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchTakeCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchTakeCover

// @f4 0x1411a74d0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchWander {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchWander(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSearchWander

// @f4 0x1411a7530
namespace ns_CombatBehaviorTreeNodeUpdateFunction_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextSearch;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeUpdateFunction;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>* object);  // CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeNodeUpdateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextSearch@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeUpdateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, bool (CombatBehaviorContextSearch::*)()>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeUpdateFunction_scalar_deleting_dtor

// @f4 0x1411a7590
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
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
	char pad00[0x1d8];
	NiRefObject* spCoverSearch;
};
void CombatNavmeshSearch_dtor(CombatNavmeshSearchT* apThis);

CombatNavmeshSearchT* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->spCoverSearch)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411a7610
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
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
	char pad00[0x1d8];
	NiRefObject* spCoverSearch;
};
void CombatNavmeshSearch_dtor(CombatNavmeshSearchT* apThis);

CombatNavmeshSearchT* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p1d8 = apThis->spCoverSearch)
	{
		if (_InterlockedDecrement(&p1d8->m_uiRefCount) == 0)
			p1d8->DeleteThis();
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
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411a7690
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void CombatPathingGoalPolicySearch_dtor(void* apThis);
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearch_dtor(&apThis->k1d0);
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411a7700
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
// The sub-object destroyed before the owning object.  Original: CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::scalar deleting destructor. src: reasoned name
struct OwnedPart {
    char data[0x100];
};

// An engine object with an owned part at +0x1d0.  src: reasoned name
struct Composite {
    char pad00[0x1d0];  // +0x000
    OwnedPart part;     // +0x1d0
};

extern "C" void CombatPathingGoalPolicySearch_dtor(OwnedPart* part);
extern "C" void CombatNavmeshSearch_dtor(Composite* self);
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Destroys the owned part and the object, then returns the block to the
// engine heap when the low flag bit is set.  src: reasoned name
extern "C" void* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(Composite* self, unsigned int flags)
{
    CombatPathingGoalPolicySearch_dtor(&self->part);
    CombatNavmeshSearch_dtor(self);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411a7770
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void CombatPathingGoalPolicySearchWander_dtor(void* apThis);
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearchWander_dtor(&apThis->k1d0);
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411a77e0
namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void CombatPathingGoalPolicySearchWander_dtor(void* apThis);
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearchWander_dtor(&apThis->k1d0);
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411a7850
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
// The engine memory manager with its one-time-init state.  Original: CombatNavmeshSearchTunnel<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::scalar delet.... src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// Tears down the search tunnel's own members.  src: reasoned name
extern "C" void CombatNavmeshSearch_dtor(void* self);

// A reference-counted engine object.  src: PDB 1.10.155 (name)
struct CombatCoverSearch
{
    virtual ~CombatCoverSearch();
    virtual void DeleteThis();
    long m_uiRefCount;   // 0x08
};

// The navmesh search tunnel object.  src: RTTI
// (?$CombatNavmeshSearchTunnel@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@)
struct CombatNavmeshSearchTunnel
{
    uint8_t m_auGap000[0x1d8];
    CombatCoverSearch* spCoverSearch;   // 0x1d8
};

// src: reasoned name — destroys the tunnel and frees it when requested.
void* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(CombatNavmeshSearchTunnel* self, unsigned int flags)
{
    CombatCoverSearch* ref = self->spCoverSearch;
    if (ref != NULL)
    {
        long count = _InterlockedDecrement(&ref->m_uiRefCount);
        if (count == 0)
            ref->DeleteThis();
    }

    CombatNavmeshSearch_dtor(self);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a78d0
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void CombatPathingGoalPolicySearch_dtor(void* apThis);
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicySearch(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearch_dtor(&apThis->k1d0);
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a7940
namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member1d0
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x1d0];
	Member1d0 k1d0;
};
void CombatPathingGoalPolicySearchWander_dtor(void* apThis);
void CombatNavmeshSearch_dtor(Object* apThis);

Object* CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearchWander_dtor(&apThis->k1d0);
	CombatNavmeshSearch_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatNavmeshSearchTunnel_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a79b0
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatRayCastPath
{
	char data[0x8];
};

struct CombatPathBuilderT
{
	char pad00[0x80];
	CombatRayCastPath k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(CombatPathBuilderT* apThis);

CombatPathBuilderT* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(CombatPathBuilderT* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a7a20
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatRayCastPath
{
	char data[0x8];
};

struct CombatPathBuilderT
{
	char pad00[0x80];
	CombatRayCastPath k80;
};
void CombatRayCastPath_dtor(void* apThis);
void CombatPathBuilder_dtor(CombatPathBuilderT* apThis);

CombatPathBuilderT* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearch(CombatPathBuilderT* apThis, unsigned int auiFlags)
{
	CombatRayCastPath_dtor(&apThis->k80);
	CombatPathBuilder_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a7a90
namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct CombatPathBuilder {
    uint8_t builderState[0x80];
};

struct CombatPathBuilderT : CombatPathBuilder {
    CombatRayCastPath RayCastPath;

    CombatPathBuilderT* CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(uint32_t flags);
};

void CombatRayCastPath_dtor(CombatRayCastPath* search);
void CombatPathBuilder_dtor(CombatPathBuilder* builder);

CombatPathBuilderT* CombatPathBuilderT::CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(uint32_t flags)
{
    CombatRayCastPath_dtor(&RayCastPath);
    CombatPathBuilder_dtor(this);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatPathBuilderT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a7b00
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch {
struct MemoryManager;
struct Object;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeObject(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

Object* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch(Object* object, uint32_t deletionFlags)
{
    CombatPathT_dtor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(object);
    if (deletionFlags & 1)
        FreeObject(object);
    return object;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch

// @f4 0x1411a7b60
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_2 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0xb8];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatCoveredPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicySearch_dtor(void* request);
void CombatSharedPathT_CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_SharedPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicySearch_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_2

// @f4 0x1411a7c00
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_3 {
// src: RTTI (class keys of the CombatPathT instantiation)

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    long uiRefCount;  // 08
};

struct PathTail
{
    uint64_t pSearch;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);
void CombatPath_Fail(void* path);
void CombatPathingGoalPolicySearchWander_dtor(PathTail* tail);
void CombatSharedPathT_CombatCoveredPath_dtor(void* path);

template <class SharedPath, class Request, class Destination>
class CombatPathT
{
public:
    virtual ~CombatPathT()
    {
        if (eState >= 1 && eState <= 4) {
            CombatPath_Fail(this);
        }
        CombatPathingGoalPolicySearchWander_dtor(&tail);
        CombatPathingRequest* data = pathData;
        if (data && _InterlockedDecrement(&data->uiRefCount) == 0) {
            delete data;
        }
        CombatSharedPathT_CombatCoveredPath_dtor(this);
    }

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    uint32_t m_uiRefCount;                  // 08
    uint32_t unk0C;                  // 0C
    uint32_t hActor;                  // 10
    uint32_t eState;                  // 14
    uint64_t unk18;                  // 18
    uint64_t RetryTimer;                  // 20
    uint64_t WaitTimer;                  // 28
    uint64_t spPathController;                  // 30
    uint64_t unk38;                  // 38
    uint64_t unk40;                  // 40
    uint64_t unk48;                  // 48
    uint64_t unk50;                  // 50
    uint64_t unk58;                  // 58
    uint64_t unk60;                  // 60
    uint64_t unk68;                  // 68
    uint64_t unk70;                  // 70
    uint64_t unk78;                  // 78
    uint64_t unk80;                  // 80
    uint64_t unk88;                  // 88
    uint64_t unk90;                  // 90
    uint64_t unk98;                  // 98
    uint64_t unkA0;                  // A0
    uint64_t unkA8;                  // A8
    uint64_t unkB0;                  // B0
    uint64_t unkB8;                  // B8
    uint64_t unkC0;                  // C0
    uint64_t unkC8;                  // C8
    CombatPathingRequest* pathData;    // D0
    PathTail tail;                   // D8
};

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>,
                           CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>,
                           CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_3

// @f4 0x1411a7ca0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatBehaviorSearch(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_4

// @f4 0x1411a7d00
namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicySearch_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicySearch_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a7da0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_5 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x80];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@V?$CombatSharedPathT@VCombatPath@@@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicySearchWander_dtor(void* request);
void CombatSharedPathT_CombatPath_dtor_CombatPath(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_SharedPathT_Path_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicySearchWander_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatSharedPathT_CombatPath_dtor_CombatPath(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatBehaviorSearch_5

// @f4 0x1411a7e40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a7ea0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x60];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicySearch_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicySearch_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a7f40
namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x60];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearchWander@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicySearchWander_dtor(void* request);
void CombatCoveredPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_CoveredPath_RequestGeneric_GoalPolicySearchWander_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicySearchWander_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatCoveredPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a7fe0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyInvestigateLocation_CombatPathDestinationLocation(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void* apArg1, int apArg2)
{
    CombatPathT_dtor_CombatPath_CombatPathingGoalPolicyInvestigateLocation_CombatPathDestinationLocation(apArg1, apArg2);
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
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a8040
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>.  src: RTTI
struct CombatPathT {
    const void* const* vtable;
    char unknown08[0x0c];
    uint32_t eState;
    char unknown18[0x28];
    CombatPathRefObject* spRequest;
    char GoalData_pSearch[8];
};

// src: RTTI vtable ??_7?$CombatPathT@VCombatPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicySearch@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@@@6B@
extern const void* const CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch[];
void CombatPath_Fail(CombatPathT* path);
void CombatPathingGoalPolicySearch_dtor(void* request);
void CombatPath_dtor(CombatPathT* path);

// src: RTTI (scalar deleting destructor, vtable slot 0 of the CombatPathT above)
CombatPathT* CombatPathT_Path_RequestGeneric_GoalPolicySearch_SearchPolicyStandard_DestinationNone_ScalarDeletingDestructor(CombatPathT* path, uint32_t flags)
{
    path->vtable = CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch;
    if (path->eState - 1 <= 3)
        CombatPath_Fail(path);
    CombatPathingGoalPolicySearch_dtor(path->GoalData_pSearch);
    CombatPathRefObject* shared = path->spRequest;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0)
        delete shared;
    CombatPath_dtor(path);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, path, 0);
    }
    return path;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411a80e0
namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {
// CombatPathT<CombatPath,CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>,CombatPathDestinationNone>::`scalar deleting destructor'  // src: PDB 1.10.155
// Tears down the combat path object and, when asked to, frees it through the memory manager.

struct CombatPathingRequest
{
    void** __vftable;       // +0x00
    long uiRefCount;          // +0x08 (BSIntrusiveRefCounted)
};

struct CombatPathT
{
    void* __vftable;        // +0x00
    char pad_0x08[0x0C];    // +0x08
    unsigned int eState;    // +0x14
    char pad_0x18[0x28];    // +0x18
    CombatPathingRequest* spRequest; // +0x40
    char GoalData[1];       // +0x48 (CombatPathingGoalPolicySearchWander, size unknown)
};

extern void* CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;           // vtable
extern unsigned char MemoryManager_Instance_cbuffer[]; // memory manager initialization buffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // memory manager initialization fence

void __fastcall CombatPath_Fail(CombatPathT* self);                          // CombatPath::Fail
void __fastcall CombatPathingGoalPolicySearchWander_dtor(void* goalData);                             // CombatPathingGoalPolicySearchWander::~...
void __fastcall CombatPath_dtor(CombatPathT* self);                         // CombatPath::~CombatPath
void __fastcall MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned); // MemoryManager::Deallocate
void __fastcall MemoryManager_UpdateInitState(void* buffer, unsigned int* fence);         // MemoryManager::UpdateInitState

CombatPathT* CombatPathT_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(CombatPathT* self, int flags)
{
    self->__vftable = &CombatPathT_vftable_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander;

    if ((self->eState - 1) <= 3)
        CombatPath_Fail(self);

    CombatPathingGoalPolicySearchWander_dtor(self->GoalData);

    CombatPathingRequest* pRequest = self->spRequest;
    if (pRequest != nullptr && _InterlockedDecrement(&pRequest->uiRefCount) == 0)
        ((void(__fastcall*)(CombatPathingRequest*, int))pRequest->__vftable[0])(pRequest, 1);

    CombatPath_dtor(self);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CombatPathT_scalar_deleting_dtor_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411a8180
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation {
// The engine memory manager with its one-time-init state.  Original: CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::scalar del.... src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// A reference-counted engine object.  src: PDB 1.10.155 (name)
struct CombatCoverSearch
{
    virtual ~CombatCoverSearch();
    virtual void DeleteThis();
    long m_uiRefCount;   // 0x08
};

// The pathing request object.  src: RTTI
// (?$CombatPathingRequestGeneric@VCombatPathingGoalPolicyInvestigateLocation@@VCombatPathingSearchPolicyStandard@@)
struct CombatPathingRequestGeneric
{
    uint8_t    m_auGap000[0x170];
    CombatCoverSearch* GoalData_spCoverSearch;   // 0x170
};

// Tears down the request's search data.  src: reasoned name
extern "C" void CombatPathingRequest_dtor(void* self);

// src: reasoned name — destroys the request and frees it when requested.
void* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation(CombatPathingRequestGeneric* self, unsigned int flags)
{
    CombatCoverSearch* ref = self->GoalData_spCoverSearch;
    if (ref != NULL)
    {
        long count = _InterlockedDecrement(&ref->m_uiRefCount);
        if (count == 0)
            ref->DeleteThis();
    }

    CombatPathingRequest_dtor(self);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a8200
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearch {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatPathingGoalPolicySearch
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicySearch k168;
};
void CombatPathingGoalPolicySearch_dtor(void* apThis);
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearch(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearch_dtor(&apThis->k168);
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearch

// @f4 0x1411a8270
namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct CombatPathingGoalPolicySearchWander
{
	char pSearch[0x8];
};

struct Object
{
	char pad00[0x168];
	CombatPathingGoalPolicySearchWander k168;
};
void CombatPathingGoalPolicySearchWander_dtor(void* apThis);
void CombatPathingRequest_dtor(Object* apThis);

Object* CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander(Object* apThis, unsigned int auiFlags)
{
	CombatPathingGoalPolicySearchWander_dtor(&apThis->k168);
	CombatPathingRequest_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatPathingRequestGeneric_scalar_deleting_dtor_CombatPathingGoalPolicySearchWander

// @f4 0x1411a82e0
namespace ns_CombatBehaviorContextSearch_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextSearch_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextSearch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextSearch_scalar_deleting_dtor

// @f4 0x1411a8340
namespace ns_CombatBehaviorSearch_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatPath {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct CombatBehaviorSearch {
    CombatPath* spPath;
};

// Releases the held object, then frees the holder when the low flag bit is set.
CombatBehaviorSearch* CombatBehaviorSearch_scalar_deleting_dtor(CombatBehaviorSearch* holder, uint32_t flags)
{
    CombatPath* object = holder->spPath;
    if (object) {
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_CombatBehaviorSearch_scalar_deleting_dtor

// @f4 0x1411a83b0
namespace ns_CombatBehaviorSearchCenter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;                 // memory manager initialisation state
extern uint8_t MemoryManager_Instance_cbuffer[];           // memory manager
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

// A heap block holding one counted reference.
struct CombatBehaviorSearchCenter {
    NiRefObject* spPath;
};

// Original: CombatBehaviorSearchCenter::scalar deleting destructor. src: reasoned name (scalar deleting destructor: drops the held reference, then frees the block when asked)
CombatBehaviorSearchCenter* ReferenceHolder_ScalarDeletingDestructor(CombatBehaviorSearchCenter* holder,
                                                                            uint32_t flags)
{
    NiRefObject* object = holder->spPath;
    if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, holder, 0);
    }
    return holder;
}
}   // namespace ns_CombatBehaviorSearchCenter_scalar_deleting_dtor

// @f4 0x1411a8420
namespace ns_CombatBehaviorSearchInvestigateDoor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatPath {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct CombatBehaviorSearchInvestigateDoor {
    CombatPath* spPath;
};

// Releases the held object, then frees the holder when the low flag bit is set.
CombatBehaviorSearchInvestigateDoor* CombatBehaviorSearchInvestigateDoor_scalar_deleting_dtor(CombatBehaviorSearchInvestigateDoor* holder, uint32_t flags)
{
    CombatPath* object = holder->spPath;
    if (object) {
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_CombatBehaviorSearchInvestigateDoor_scalar_deleting_dtor

// @f4 0x1411a8490
namespace ns_CombatBehaviorSearchInvestigateFromCover_scalar_deleting_dtor {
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

struct CombatBehaviorSearchInvestigateFromCover
{
	char pad00[0x8];
	NiRefObject* spAimController;
};

CombatBehaviorSearchInvestigateFromCover* CombatBehaviorSearchInvestigateFromCover_scalar_deleting_dtor(CombatBehaviorSearchInvestigateFromCover* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p8 = apThis->spAimController)
	{
		if (_InterlockedDecrement(&p8->m_uiRefCount) == 0)
			p8->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_CombatBehaviorSearchInvestigateFromCover_scalar_deleting_dtor

// @f4 0x1411a8500
namespace ns_CombatBehaviorSearchLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorSearchLocation_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorSearchLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorSearchLocation_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorSearchLocation_scalar_deleting_dtor

// @f4 0x1411a8560
namespace ns_CombatBehaviorSearchTakeCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorSearchTakeCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorSearchTakeCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorSearchTakeCover_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorSearchTakeCover_scalar_deleting_dtor

// @f4 0x1411a85c0
namespace ns_CombatBehaviorSearchWander_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct CombatPath {
    virtual void Destroy();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;
};

struct CombatBehaviorSearchWander {
    CombatPath* spPath;
};

// Releases the held object, then frees the holder when the low flag bit is set.
CombatBehaviorSearchWander* CombatBehaviorSearchWander_scalar_deleting_dtor(CombatBehaviorSearchWander* holder, uint32_t flags)
{
    CombatPath* object = holder->spPath;
    if (object) {
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, 0);
    }

    return holder;
}
}   // namespace ns_CombatBehaviorSearchWander_scalar_deleting_dtor

// @f4 0x1411a8630
namespace ns_CombatSearchLockData_scalar_deleting_dtor {
struct CombatSearchLockData;
struct MemoryManager;

extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void PathingLockData_dtor(CombatSearchLockData* object);
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initializationState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// src: RTTI CombatSearchLockData; reasoned scalar deleting destructor name.
CombatSearchLockData* DeleteCombatSearchLockData(CombatSearchLockData* object,
                                               uint32_t flags) {
    PathingLockData_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatSearchLockData_scalar_deleting_dtor

// @f4 0x1411a8690  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_Abort {
// Per-thread state with a pending mode and its parent's state.  src: PDB 1.10.155 (name)
struct CombatBehaviorThread {
    void ClearAborted() { Flags &= ~8u; }
    char unknown000[0x148];
    int32_t eStatus;
    char unknown14c[4];
    uint32_t Flags;
    char unknown154[0xc];
    CombatBehaviorThread* pParentThread;

    bool IsPending() const { return (Flags >> 3) & 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
struct CombatBehaviorAccessors
{
    static CombatBehaviorThread* GetThread() { return CombatBehaviorController_pCurrentThread; }
};

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_CombatBehaviorContextSearch_Abort();
    void CombatBehaviorContext_CombatBehaviorContextSearch_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextSearch_Abort()
{
    CombatBehaviorThread* pthread = CombatBehaviorAccessors::GetThread();
    if (pthread->eStatus == 2 && pthread->IsPending() && (!pthread->pParentThread || pthread->pParentThread->eStatus != 2)) {
        pthread->eStatus = 0;
        pthread->ClearAborted();
    }
    CombatBehaviorContext_CombatBehaviorContextSearch_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_Abort

// @f4 0x1411a8700  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Abort {
struct CombatBehaviorThread {
    unsigned __int64 Stack_pBuffer;
    char m_pad_0x8[0x118];
    unsigned uiStackPosition;
};

extern "C" void CombatBehaviorContext_CombatBehaviorContextSearch_Abort(unsigned __int64, CombatBehaviorThread*);
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Abort(int, CombatBehaviorThread* apThread) { CombatBehaviorContext_CombatBehaviorContextSearch_Abort(apThread->uiStackPosition + apThread->Stack_pBuffer, apThread); }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Abort

// @f4 0x1411a8710  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearch;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Abort

// @f4 0x1411a8740  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchCenter;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchCenter>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Abort

// @f4 0x1411a8770  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorSearchInvestigateDoor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateDoor;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411a87a0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorSearchInvestigateFromCover {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchInvestigateFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411a87d0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchLocation;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchLocation>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Abort

// @f4 0x1411a8800  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchTakeCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Abort

// @f4 0x1411a8830  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSearchWander;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchWander>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Abort

// @f4 0x1411a8860  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyInvestigateLocation {
extern "C" long _InterlockedIncrement(long volatile*);
struct CombatPathingRequestGeneric {
    char m_pad_0x0[0x8];
    long uiRefCount;
};

CombatPathingRequestGeneric* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyInvestigateLocation(CombatPathingRequestGeneric* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411a8870  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicySearch {
extern "C" long _InterlockedIncrement(long volatile*);
struct CombatPathingRequestGeneric {
    char m_pad_0x0[0x8];
    long uiRefCount;
};

CombatPathingRequestGeneric* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicySearch(CombatPathingRequestGeneric* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicySearch

// @f4 0x1411a8880  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicySearchWander {
extern "C" long _InterlockedIncrement(long volatile*);
struct CombatPathingRequestGeneric {
    char m_pad_0x0[0x8];
    long uiRefCount;
};

CombatPathingRequestGeneric* BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicySearchWander(CombatPathingRequestGeneric* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Acquire_CombatPathingGoalPolicySearchWander

// @f4 0x1411a8890  bssystem/BSTSmartPointer.h:416
namespace ns_BSTSmartPointerIntrusiveRefCount_CombatSearchLockData_Acquire {
extern "C" long _InterlockedIncrement(long volatile*);
struct CombatSearchLockData {
    char m_pad_0x0[0x8];
    long uiRefCount;
};

CombatSearchLockData* BSTSmartPointerIntrusiveRefCount_CombatSearchLockData_Acquire(CombatSearchLockData* apPtr) { if (apPtr) _InterlockedIncrement(&apPtr->uiRefCount); return apPtr; }
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_CombatSearchLockData_Acquire

// @f4 0x1411aa920  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {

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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}

}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411aa980  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {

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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}

}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411aa9e0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {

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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}

}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411aaa40  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {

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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}

}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411aaaa0  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
// 32-byte search node handed to the visitor.
struct SearchNode
{
    uint8_t nodeData[0x20];
};

// Node list (BSTArray<SearchNode> layout).
struct BSScrapArray_BSFastNavmeshTriLocation
{
    void* pScrapHeap;
    SearchNode* pBuffer;   // 0x08
    uint32_t uiAllocSize;  // 0x10
    uint32_t pad14;
    uint32_t iSize;      // 0x18

    SearchNode* begin() const { return iSize == 0 ? 0 : pBuffer; }
    SearchNode* end() const { return iSize == 0 ? 0 : pBuffer + iSize; }
};

// Navmesh search; slot 3 adds one node with a starting cost.
class CombatNavmeshSearch
{
public:
    virtual void Slot00();
    virtual void GetNodeConnections();
    virtual void IsGoalNode();
    virtual void AddNode(const SearchNode& node, float cost);

    void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(const BSScrapArray_BSFastNavmeshTriLocation& nodes);
};

// Adds every node in the list at zero cost.
void CombatNavmeshSearch::CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(const BSScrapArray_BSFastNavmeshTriLocation& arStartNodeArray)
{
    SearchNode* it = arStartNodeArray.begin();
    SearchNode* last = arStartNodeArray.end();
    for (; it != last; ++it)
        AddNode(*it, 0.0f);
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411aab00  game/ai/combat/CombatPathBuilder.inl:229
namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {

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
void CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(Handler* handler, Container* arStartNodeArray)
{
    for (Element& element : arStartNodeArray->elements)
        handler->AddStartNode(&element, 0.0f);
}

}   // namespace ns_CombatNavmeshSearchT_AddStartNodes_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411ab380  game/ai/combat/CombatBehaviorSearch.h:49
namespace ns_CombatBehaviorContextSearch_CheckForNewSearchLocation {
extern NiPoint3 NiPoint3_ZERO;

class TESForm;
class CombatSearchLocation
{
public:
    CombatSearchLocation() : WorldLoc_Point(NiPoint3_ZERO), WorldLoc_pSpace(0), hActor(0), fTimeStamp(-3.402823466e+38F), Flags(0) {}
    NiPoint3 WorldLoc_Point;
    uint32_t pad0c;
    TESForm* WorldLoc_pSpace;
    uint32_t hActor;
    uint32_t pad1c;
    float fTimeStamp;
    uint32_t pad24;
    uint32_t Flags;
    uint32_t pad2c;
};

class CombatBehaviorContextSearch
{
public:
    bool CheckForNewSearchLocation();
    bool FindSearchLocation(CombatSearchLocation& arLocation);
};

// src: PC_PDB_2019 0x1411ab380
bool CombatBehaviorContextSearch::CheckForNewSearchLocation()
{
    CombatSearchLocation searchLocation;
    return FindSearchLocation(searchLocation);
}
}   // namespace ns_CombatBehaviorContextSearch_CheckForNewSearchLocation

// @f4 0x1411ab4e0  game/ai/combat/CombatPath.h:295
namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicySearch {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void* CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_4(void* mem);
}

struct CombatPathingRequest {
    virtual ~CombatPathingRequest();
    virtual void GetType();
    virtual void CopyTo(CombatPathingRequest* other);
    long uiRefCount;
};

struct CombatPathRequest {
    CombatPathingRequest* spRequest;
    CombatPathingRequest* Assign(CombatPathingRequest* rhs) {
        CombatPathingRequest* old = spRequest;
        if (rhs != old) {
            if (rhs) _InterlockedIncrement(&rhs->uiRefCount);
            spRequest = rhs;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                delete old;
            }
        }
        return spRequest;
    }
};

// Allocates a child object of size 0x1d0, attaches it, and updates the pointer.
// src: reasoned name
CombatPathingRequest* AttachNewChild(CombatPathRequest* self) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x1d0, 0, false);
    CombatPathingRequest* pnewRequest = mem ? (CombatPathingRequest*)CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_4(mem) : 0;
    self->spRequest->CopyTo(pnewRequest);
    return self->Assign(pnewRequest);
}
}   // namespace ns_CombatPathRequest_CloneRequest_CombatPathingGoalPolicySearch

// @f4 0x1411ab870  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyInvestigateLocation;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x150, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411ab8c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2 {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_2(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_2(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2

// @f4 0x1411ab910  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3 {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_4(void* memory);  // CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x120, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3

// @f4 0x1411ab960  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathingGoalPolicyInvestigateLocation;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_6(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x118, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch

// @f4 0x1411ab9b0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_8(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x108, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_8(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411aba00  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2 {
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

class CombatPathingGoalPolicySearchWander;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

template <class T> class CombatSharedPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(void* memory);  // CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2

// @f4 0x1411aba50  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatBehaviorSearch {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPathingGoalPolicyInvestigateLocation;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_10(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xf8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_10(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatBehaviorSearch

// @f4 0x1411abaa0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCoveredPath;

class CombatObjectBase;

class CombatPathDestinationNone;

class CombatPathingGoalPolicySearch;

class CombatPathingSearchPolicyStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, class T1> class CombatPathRequestGeneric;

template <class T0, class T1, class T2> class CombatPathT;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_12(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xe8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_12(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x1411abaf0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_14(void* memory);  // CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc8, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_14(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411abb40  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

class CombatPathingGoalPolicyInvestigateLocation;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_16(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_16(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411abb90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatPath;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatPathT_ctor_CombatBehaviorSearch_18(void* memory);  // CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xb0, 0, false);
    if (memory) {
        return CombatPathT_ctor_CombatBehaviorSearch_18(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone

// @f4 0x1411abbe0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char * apInstanceBuffer, unsigned int * apuiInitFence);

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
template<class T, class Manager, class Save, class Load>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {};

struct AITimer {
    float fStartTime;
    float fTargetTime;
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
};
template<class T>
class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(nullptr) {}
};
template<unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(0) {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* ptr;
public:
    BSTSmartPointer() : ptr(nullptr) {}
};
class CombatPathController;
class CombatPath : public CombatObject {
    ActorHandle hActor;
    unsigned eState, eLastState, eSpeed;
    AITimer RetryTimer, WaitTimer;
    NiPointer<CombatPathController> spPathController;
    unsigned Flags;
public:
    CombatPath() : Flags(0) {}
};

class CombatPathingRequest;
class BSPathingLOSMap;
class CombatPathingGoalPolicySearchWander {
    CombatPathingRequest* pRequest;
    ActorHandle hActor;
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;
    NiPoint3 WanderLocation;
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;
public:
    CombatPathingGoalPolicySearchWander()
        : pRequest(0) {}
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

template<class Goal, class Search>
class CombatPathRequestGeneric {
    BSTSmartPointer<CombatPathingRequest> spRequest;
    Goal GoalData;
    Search SearchData;

};

typedef CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone> SearchWanderPath;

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
// src: PC_PDB_2019 0x1411abbe0
CombatObjectBase* BSTDerivedCreator<SearchWanderPath, CombatObjectBase>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Allocate(sizeof(SearchWanderPath), 0, false);
    return new (storage) SearchWanderPath;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone

// @f4 0x1411abca0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation {
extern uint8_t CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyInvestigateLocation[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
void CombatPathingRequest_ctor(uint64_t);

uint64_t * BSTDerivedCreator_Create_CombatPathingGoalPolicyInvestigateLocation(void)

{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence));
  }
  uint64_t *destination1 = (uint64_t *)MemoryManager_Allocate(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer),(uint64_t)(0x1c0),(uint64_t)(0),(uint64_t)(0));
  if (destination1 != nullptr) {
    CombatPathingRequest_ctor((uint64_t)(destination1));
    *destination1 = (uint64_t)CombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyInvestigateLocation;
    destination1[0x2d] = 0;
    destination1[0x2e] = 0;
    destination1[0x2f] = 0;
    destination1[0x35] = 0;
    destination1[0x36] = 0;
    *(uint8_t *)((int64_t)destination1 + 0x1bc) = 0;
    *(uint32_t *)(destination1 + 0x37) = 0x10000;
    return destination1;
  }
  return (uint64_t *)0x0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411abd40  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_4(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1d0, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_4(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch

// @f4 0x1411abd90  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

template <class T0, class T1> class CombatPathingRequestGeneric;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
BSPathingRequest* CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_6(void* memory);  // CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>'s constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, BSPathingRequest>'s vtable, shared by the factory classes built on it). Makes a new CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard> on the
// engine heap for this creator.
BSPathingRequest* Create(BSTDerivedCreator<CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>, BSPathingRequest>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x1b0, 0, false);
    if (memory) {
        return CombatPathingRequestGeneric_ctor_CombatBehaviorSearch_6(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander

// @f4 0x1411abde0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatSearchLockData_BSPathingLockData_Create {
struct BSPathingLockData;

struct BSPathingLockData
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* CombatSearchLockData_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingLockData_ctor(BSPathingLockData*);

BSPathingLockData* BSTDerivedCreator_CombatSearchLockData_BSPathingLockData_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	BSPathingLockData* r1 = static_cast<BSPathingLockData*>(MemoryManager_Instance_cbuffer.Allocate(0x48, 0, false));
	if (r1)
	{
	PathingLockData_ctor(r1);
	r1->pVtable = CombatSearchLockData_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_CombatSearchLockData_BSPathingLockData_Create

// @f4 0x1411abe50  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyInvestigateLocation {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicyInvestigateLocation;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric
{
public:
    virtual ~CombatPathingRequestGeneric();
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& arspSolution);

    unsigned char m_pad_0008[0x144 - 0x08];                 // +0x08
    unsigned int uiFlags;                                   // +0x144

    bool UseStandardGoal() const { return (uiFlags >> 1) & 1; }
    bool FinishedBuilding() const { return (uiFlags & 1) != 0; }
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
                                     CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities
{
template <class RequestType, class GoalPolicy, class SearchPolicy>
CombatPathBuilder* CreateBuilder(RequestType* apRequest, const PathingSolutionPtr& arspSolution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_2(Request* apRequest, const PathingSolutionPtr& arspSolution);

// src: RTTI (CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
//        CombatPathingSearchPolicyStandard>, virtual function slot 15)
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
                                               CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    bool bStandard = UseStandardGoal();
    if (bStandard && !FinishedBuilding())
        bStandard = false;
    if (bStandard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_2(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicyInvestigateLocation,
                                                     CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411abe70  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicySearch {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicySearch;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatBehaviorSearch(Request* request, const PathingSolutionPtr& solution);

struct CombatFlagsT_int {
    unsigned int Flags;
    bool useStandardGoal() const { return (Flags >> 1) & 1; }
    bool finishedBuilding() const { return (Flags & 1) != 0; }
};

// src: inferred from request vftable slot 15 and its policy-specific builder helper
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const CombatFlagsT_int& flags = *reinterpret_cast<const CombatFlagsT_int*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch_CombatBehaviorSearch(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicySearch

// @f4 0x1411abe90  game/ai/combat/combatpathingrequestgeneric.h:63
namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicySearchWander {
class CombatPathBuilder;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCountPolicy> class BSTSmartPointer;
typedef BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> PathingSolutionPtr;

class CombatPathingGoalPolicySearchWander;
class CombatPathingSearchPolicyStandard;

template <class GoalPolicy, class SearchPolicy> class CombatPathingRequestGeneric {
public:
    virtual CombatPathBuilder* CreateBuilder(const PathingSolutionPtr& solution);
};

typedef CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard> Request;

namespace CombatPathBuilderUtilities {
    template <class RequestType, class GoalPolicy, class SearchPolicy>
    CombatPathBuilder* CreateBuilder(RequestType* request, const PathingSolutionPtr& solution);
}

extern "C" CombatPathBuilder* CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_4(Request* request, const PathingSolutionPtr& solution);

struct CombatFlagsT_int {
    unsigned int Flags;
    bool useStandardGoal() const { return (Flags >> 1) & 1; }
    bool finishedBuilding() const { return (Flags & 1) != 0; }
};

// src: PC_PDB_2019 0x1411abe90
template <>
CombatPathBuilder* CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>::CreateBuilder(
    const PathingSolutionPtr& arspSolution)
{
    const CombatFlagsT_int& flags = *reinterpret_cast<const CombatFlagsT_int*>(reinterpret_cast<const char*>(this) + 0x144);
    bool standard = flags.useStandardGoal();
    if (standard && !flags.finishedBuilding())
        standard = false;
    if (standard)
        return CombatPathBuilderUtilities_CreateBuilder_CombatBehaviorSearch_4(this, arspSolution);
    return CombatPathBuilderUtilities::CreateBuilder<Request, CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>(this, arspSolution);
}
}   // namespace ns_CombatPathingRequestGeneric_CreateBuilder_CombatPathingGoalPolicySearchWander

// @f4 0x1411abeb0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyInvestigateLocation {
// CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicyInvestigateLocation,
// CombatPathingSearchPolicyStandard>, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyInvestigateLocation;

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

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyInvestigateLocation(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x228, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x230, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicyInvestigateLocation;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411abfc0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicySearch {
// CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearch,
// CombatPathingSearchPolicyStandard>, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearch;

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

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicySearch(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x238, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x240, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearch;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicySearch

// @f4 0x1411ac0d0  game/ai/combat/CombatPathBuilder.inl:162
namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicySearchWander {
// CombatPathBuilderT<CombatPathBuilderOpen, CombatPathingGoalPolicySearchWander,
// CombatPathingSearchPolicyStandard>, virtual slot 6: makes the navmesh search for this
// builder. Mode 0 makes the plain search; modes 1-3 make the tunnel search.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
// vtable of CombatNavmeshSearchTunnel<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard>
extern char CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearchWander;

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

void CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);
CombatNavmeshSearch* CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(void* memory, CombatPathBuilderT* builder, CombatPathingRequest** owner);

CombatNavmeshSearch* CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicySearchWander(CombatPathBuilderT* self)
{
    switch ((self->spRequest->Flags >> 30) & 3)
    {
    case 0:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x218, 0, false);
            if (memory)
                return CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(memory, self, &self->spRequest);
            return 0;
        }
    case 1:
    case 2:
    case 3:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            CombatNavmeshSearch* search = (CombatNavmeshSearch*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x220, 0, false);
            if (search)
            {
                CombatNavmeshSearchT_ctor_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(search, self, &self->spRequest);
                search->vtbl = &CombatNavmeshSearchTunnel_vftable_CombatPathingGoalPolicySearchWander;
                return search;
            }
            return 0;
        }
    }
    return 0;
}
}   // namespace ns_CombatPathBuilderT_CreateNavmeshSearch_CombatPathingGoalPolicySearchWander

// @f4 0x1411ad9e0  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextSearch()
{
}

// @f4 0x1411ad9f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada10  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_2(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada30  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorSearch_3(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada50  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada70  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_2(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411ada90  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorSearch_3(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adab0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatBehaviorSearch(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adad0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatCoveredPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adaf0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicySearchWander(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb10  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb30  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicySearch_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb50  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicySearchWander_CombatPathDestinationNone(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411adb70  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyInvestigateLocation(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411adb90  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicySearch(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411adbb0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicySearchWander(void*, BSPathingRequest* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1411adbd0  bssystem/bstcreatefactory.h:111
#pragma push_macro("BSPathingLockData_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingLockData_DESTRUCTOR_DECLARED
#define BSPathingLockData_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatSearchLockData_BSPathingLockData_Destroy(void*, BSPathingLockData* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("BSPathingLockData_DESTRUCTOR_DECLARED")

// @f4 0x1411adbf0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextSearch {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class E> class CombatBehaviorTreeConditionalNode : public CombatBehaviorTreeNode {
public:
    E Condition;
    bool bFail;
    virtual void Enter(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1411adbf0
template<>
void CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextSearch, unsigned int (CombatBehaviorContextSearch::*)() const>, unsigned int, OpGreaterThan > > >::Enter(CombatBehaviorThread* apThread) const {
    if ((CurrentBehaviorContext<CombatBehaviorContextSearch>()->*Condition.Expression.Operand1.Function)() > Condition.Expression.Operand2) {
        apThread->Descend(0);
    } else {
        if (bFail)
            apThread->eStatus = ::CombatBehaviorThread::FAILED;
        apThread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextSearch

// @f4 0x1411adc90  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_Actor_ActorState {
extern "C" void* CombatBehaviorController_GetCurrentAttacker(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int flag);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct CombatBehaviorTreeConditionalNode {
    uint8_t unk00[0x28];
    bool (*Condition)(void*);
    uint8_t bFail;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_Actor_ActorState(CombatBehaviorTreeConditionalNode* self, CombatBehaviorThread* apThread)
{
    void* rax = CombatBehaviorController_GetCurrentAttacker(self);
    void* rcx;
    if (rax != nullptr) {
        rcx = reinterpret_cast<uint8_t*>(rax) + 0x128;
    } else {
        rcx = nullptr;
    }
    if (self->Condition(rcx)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (self->bFail != 0) {
        apThread->eStatus = CombatBehaviorThread::FAILED;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_Actor_ActorState

// @f4 0x1411add00  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatGroup {
extern "C" void* CombatBehaviorController_GetCurrentCombatGroup(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void CombatBehaviorThread_Descend_uint(void* self, int value);
extern "C" void CombatBehaviorThread_Ascend(void* self);

struct CombatBehaviorTreeConditionalNode {
    uint8_t unk00[0x28];
    bool (*Condition_Value_Value1_Function)(void*, void*);
    uint8_t unk30[8];
    uint8_t bFail;
};

extern "C" void CombatBehaviorTreeConditionalNode_Enter_CombatGroup(CombatBehaviorTreeConditionalNode* self, CombatBehaviorThread* apThread)
{
    void* rbx = CombatBehaviorController_GetCurrentCombatGroup(self);
    void* rax = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&self->unk30);
    if (!self->Condition_Value_Value1_Function(rbx, rax)) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (self->bFail != 0) {
        apThread->eStatus = 1;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatGroup

// @f4 0x1411ade00  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFunc2 {
struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

struct CombatBehaviorTreeNodeObject1
{
    void* unk00;
    void* Name;
    void* pParent;
    void* pChildArray;
    void* unk20;
    double (*Data1_Value_Function)(void* object, void* key);
    uint8_t Data1_Value_Data1;
    uint8_t Data1_Value_Data2;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size);
void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(uint8_t* field);
void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint8_t* field);
void CombatBehaviorIdle_ctor(uint8_t* dest, double value);

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorIdle(CombatBehaviorTreeNodeObject1* context, CombatBehaviorThread* apThread)
{
    uint32_t newCount = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newCount);
    uint32_t oldCount = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newCount;
    uint8_t* dest = apThread->Stack_pBuffer + oldCount;
    if (dest != 0)
    {
        void* key = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(&context->Data1_Value_Data2);
        void* object = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(&context->Data1_Value_Data1);
        double result = context->Data1_Value_Function(object, key);
        CombatBehaviorIdle_ctor(dest, result);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorFunc2

// @f4 0x1411ade80  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearch {
struct CombatBehaviorThread;
struct CombatBehaviorTreeNodeObject1;

struct CombatBehaviorThread
{
	unsigned __int64 Stack_pBuffer;
	char pad08[0x4];
	unsigned int Stack_uiSize;
	char pad10[0x110];
	unsigned int uiStackPosition;
};

struct CombatBehaviorTreeNodeObject1
{
	char pad00[0x28];
	unsigned int u28;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorSearch_ctor_uint(unsigned __int64, unsigned int);
void CombatBehaviorSearch_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearch(CombatBehaviorTreeNodeObject1* apThis, CombatBehaviorThread* apThread)
{
	unsigned int v0 = apThread->Stack_uiSize + 0x10;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->Stack_uiSize;
	apThread->Stack_uiSize = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->Stack_pBuffer;
	if (v2)
	{
	CombatBehaviorSearch_ctor_uint(v2, apThis->u28);
	}
	CombatBehaviorSearch_Enter((unsigned __int64)apThread->uiStackPosition + apThread->Stack_pBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearch

// @f4 0x1411adee0  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchCenter {
struct CombatSearchLocation;
struct CombatSearchState
{
    CombatSearchLocation* location;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t requiredSize);

    void* Reserve(uint32_t size)
    {
        const uint32_t newSize = Stack_uiSize + size;
        CombatBehaviorStack_CheckBuffer(newSize);
        const uint32_t offset = Stack_uiSize;
        Stack_uiSize = newSize;
        return Stack_pBuffer + offset;
    }

    CombatSearchState* CurrentState() const
    {
        const size_t stateOffset = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<CombatSearchState*>(Stack_pBuffer + *reinterpret_cast<const uint32_t*>(fields + stateOffset));
    }
};

struct CombatBehaviorSearchCenter
{
    uint32_t Priority() const
    {
        const size_t priorityOffset = 0x28;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return *reinterpret_cast<const uint32_t*>(fields + priorityOffset);
    }

    void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchCenter(CombatBehaviorThread* arena);
};

void CombatBehaviorSearchCenter_ctor_uint(CombatSearchState* state, uint32_t priority);
void CombatBehaviorSearchCenter_Enter(CombatSearchState* state);

void CombatBehaviorSearchCenter::CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchCenter(CombatBehaviorThread* apThread)
{
    CombatSearchState* state = static_cast<CombatSearchState*>(apThread->Reserve(sizeof(CombatSearchState)));
    if (state)
        CombatBehaviorSearchCenter_ctor_uint(state, Priority());

    return CombatBehaviorSearchCenter_Enter(apThread->CurrentState());
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchCenter

// @f4 0x1411adf40  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchInvestigateFromCover {
void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
void CombatBehaviorIdle_ctor(uint64_t, double);
void CombatBehaviorSearchInvestigateFromCover_Enter(uint64_t);

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchInvestigateFromCover(int64_t self,int64_t *apThread)
{
  double value4;

  int value2 = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize + 0x10;
  CombatBehaviorStack_CheckBuffer((uint64_t)(apThread), (uint32_t)(value2));
  uint32_t stack_uiSize = ((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
  *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = value2;
  int64_t value3 = (uint64_t)stack_uiSize + *apThread;
  if (value3 != 0) {
    value4 = (*(double (**)(uint64_t))(self + 0x28))(*(uint64_t *)(self + 0x30));
    CombatBehaviorIdle_ctor((uint64_t)(value3), value4);
    *(uint64_t *)(value3 + 8) = 0;
  }
  CombatBehaviorSearchInvestigateFromCover_Enter((uint64_t)*(uint32_t *)(apThread + 0x24) + *apThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411adfb0  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchLocation {

// One search-location entry pushed on the behavior stack (144 bytes).
// src: PDB 1.10.155
struct CombatBehaviorSearchLocation {
    char pad00[0x90];
};

// CombatBehaviorTreeNodeObject1<CombatBehaviorSearchLocation,
// CombatSearchLocation::PRIORITY>: the tree node owns a copy of the
// location's priority value used to initialize pushed entries.
// src: PDB 1.10.155
struct CombatBehaviorTreeNodeObject1 {
    void* vtable;             // 0x00
    char pad08[0x20];
    unsigned int Data1;       // 0x28
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* aStack, unsigned int aRequiredSize);   // CombatBehaviorStack::CheckBuffer // src: PDB 1.10.155
extern "C" void CombatBehaviorSearchLocation_ctor_uint(CombatBehaviorSearchLocation* aLocation, unsigned int aPriority); // CombatBehaviorSearchLocation ctor // src: PDB 1.10.155
extern "C" void CombatBehaviorSearchLocation_Enter(CombatBehaviorSearchLocation* aLocation);                   // CombatBehaviorSearchLocation::Enter // src: PDB 1.10.155

// CombatBehaviorTreeNodeObject1<CombatBehaviorSearchLocation, CombatSearchLocation::PRIORITY>::Enter
// Pushes a search-location entry onto the thread's behavior stack (sized to
// hold one more entry), constructs it from the node's priority, then enters it.
// src: PDB 1.10.155
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchLocation(CombatBehaviorTreeNodeObject1* aThis, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 144;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;

    CombatBehaviorSearchLocation* entry =
        (CombatBehaviorSearchLocation*)(apThread->Stack.pBuffer + oldSize);
    if (entry != nullptr)
        CombatBehaviorSearchLocation_ctor_uint(entry, aThis->Data1);

    return CombatBehaviorSearchLocation_Enter(
        (CombatBehaviorSearchLocation*)(apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchLocation

// @f4 0x1411ae010  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchWander {
void CombatBehaviorStack_CheckBuffer(void* object, uint32_t value);
void CombatBehaviorSearchWander_ctor_uint(void* element, uint32_t value);
void CombatBehaviorSearchWander_Enter(void* pointer);

struct CombatBehaviorTreeNodeObject1
{
    uint8_t unknown000[0x28];
    uint32_t unknown028;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchWander(CombatBehaviorTreeNodeObject1* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    uint8_t* element = apThread->Stack_pBuffer + currentOffset;
    if (element != nullptr)
    {
        CombatBehaviorSearchWander_ctor_uint(element, context->unknown028);
    }
    CombatBehaviorSearchWander_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorSearchWander

// @f4 0x1411ae070  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = uiSize + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = uiSize;
        uiSize = newSize;
        return pBuffer + offset;
    }

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition); }

    CombatBehaviorStack Stack;
    uint8_t pad010[0x110];
    uint32_t uiStackPosition;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct AITimer {
    AITimer() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that searches by a door.  src: RTTI (name); layout src: reasoned
class CombatPath;
class CombatBehaviorSearchInvestigateDoor {
public:
    CombatBehaviorSearchInvestigateDoor() : door(0), state(0) {}

    // The behavior's Enter (the PDB has no name at this address).  src: reasoned
    void CombatBehaviorSearchInvestigateDoor_Enter();
    void Enter() { CombatBehaviorSearchInvestigateDoor_Enter(); }

    CombatPath* door;
    uint32_t state;
    AITimer startTime;
    AITimer doneTime;
    uint8_t pad14[4];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSearchInvestigateDoor>::Enter(CombatBehaviorThread* thread)
{
    new (thread->Stack.Allocate(sizeof(CombatBehaviorSearchInvestigateDoor))) CombatBehaviorSearchInvestigateDoor;
    thread->GetObject<CombatBehaviorSearchInvestigateDoor>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchInvestigateDoor_Enter

// @f4 0x1411ae0d0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_Enter {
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
class CombatBehaviorSearchTakeCover {
public:
    // The data it keeps on the behavior stack (48 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value28 = -3.402823466e+38f;
            value2C = -3.402823466e+38f;
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
            value20 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
        uint64_t value20;
        float value28;
        float value2C;
    };

    // CombatBehaviorSearchTakeCover::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSearchTakeCover_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSearchTakeCover>::Enter(CombatBehaviorThread* apThread)
{
    apThread->Stack.Allocate<CombatBehaviorSearchTakeCover::Context>();
    apThread->GetObject<CombatBehaviorSearchTakeCover>()->CombatBehaviorSearchTakeCover_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSearchTakeCover_Enter

// @f4 0x1411ae140  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextSearch {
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

// src: RTTI (class key)

// One running behavior tree.  src: RTTI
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
    uint8_t pad14c[0xC];
    CombatBehaviorController* pController;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float AITimer_fTimer;
// The value of a game setting (1.5).  src: reasoned (.data, a setting's value at +8)
extern float fCombatSearchCheckInterruptInitialTime_uValue_str;

// The context CombatBehaviorContextSearch behaviors run in.  src: RTTI
class CombatBehaviorContextSearch {
public:
    // Starts the search now, for the set time.  src: reasoned
    // Starts the timer now, for length seconds.  src: reasoned
    void StartTimer(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    void Enter() { StartTimer(fCombatSearchCheckInterruptInitialTime_uValue_str); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t pad000[0x20];
    float startTime;
    float duration;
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->Stack.Push(apThread->ContextPtr);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->Stack, apThread->StackFrameArray_iSize - 1 };
    apThread->ContextPtr = newContext;
    void* node = apThread->pCurrentNode;
    CombatBehaviorContextSearch* context = apContextPtr.Get<CombatBehaviorContextSearch>();
    context->Enter();
    if (node == apThread->pCurrentNode) {
        context->Update();
        if (apThread->eStatus != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextSearch

// @f4 0x1411ae210  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Exit {
class CombatBehaviorStack
{
public:
    class ObjectPtr
    {
    public:
        template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(Stack_pBuffer + GetFrames()[uiFrame].uiDataOffset); }

    template <class T> T Pop()
    {
        uint32_t uiNewSize = uiSize - sizeof(T);
        T* pTop = (T*)(Stack_pBuffer + uiNewSize);
        T kResult = *pTop;
        uiSize -= sizeof(T);
        return kResult;
    }

    template <class T> void Deallocate()
    {
        uint32_t uiObjectSize = T::GetStackSize();
        T* pObject = (T*)(Stack_pBuffer + (uiSize - uiObjectSize));
        pObject->~T();
        uiSize -= (uiObjectSize + 3) & ~3u;
    }

    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t uiSize;
    uint32_t uiFrameCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };
};

class CombatController
{
public:
    void CombatController_ClearStance(); // CombatController::ClearStance (pack callee_names)

    uint8_t pad00[0x48];
    CombatState* pCombatState;
};

class CombatBehaviorController
{
public:
    uint8_t pad00[0x68];
    CombatController* pCombatController;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return ContextPtr; }

    CombatBehaviorStack Stack;
    uint8_t pad28[0x100];
    CombatBehaviorStack::ObjectPtr ContextPtr;
    uint8_t pad138[0x20];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatStaticBlackboardMemberArray
{
    uint8_t pad00[0x18];
    uint32_t uiMemberSize;
};

CombatStaticBlackboardMemberArray* GetSingletonArray_1411b5f90();

class CombatBehaviorContextSearch
{
public:
    ~CombatBehaviorContextSearch();

    static uint32_t GetStackSize() { return ((GetSingletonArray_1411b5f90()->uiMemberSize + 3) & ~3u) + sizeof(CombatBehaviorContextSearch); }

    void Exit()
    {
        CombatBehaviorController_pCurrentThread->pController->pCombatController->CombatController_ClearStance();
    }

    uint8_t pad00[0x30];
};

class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeNode
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <class T>
void CombatBehaviorTreeCreateContextNode<T>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorStack::ObjectPtr ppreviousContextPtr = apThread->Stack.Pop<CombatBehaviorStack::ObjectPtr>();
    apThread->GetCurrentObject().Get<T>()->Exit();
    apThread->Stack.Deallocate<T>();
    apThread->ContextPtr = ppreviousContextPtr;
}

// src: PC_PDB_2019 0x1411ae210
template class CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>;
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_Exit

// @f4 0x1411ae2c0  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_Exit(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->Stack_pBuffer + (stack->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->Stack_uiSize -= sizeof(PopStackElement16);
}

// @f4 0x1411ae300  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Exit {
// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement8*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    apThread->Stack_uiSize -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_Exit

// @f4 0x1411ae340  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorSearchInvestigateDoor {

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
class CombatBehaviorSearchInvestigateDoor {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        NiPointer<NiRefObject> object00;
        uint8_t pad08[0x10];
    };

    // CombatBehaviorSearchInvestigateDoor::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSearchInvestigateDoor_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorSearchInvestigateDoor>()->CombatBehaviorSearchInvestigateDoor_Exit();
    CombatBehaviorStack& stack = apThread->Stack;
    const uint32_t popped = (sizeof(CombatBehaviorSearchInvestigateDoor::Context) + 3) & ~3u;
    CombatBehaviorSearchInvestigateDoor::Context* context = reinterpret_cast<CombatBehaviorSearchInvestigateDoor::Context*>(stack.pBuffer + (stack.uiSize - popped));
    context->~Context();
    stack.uiSize -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411ae380  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorSearchInvestigateFromCover {

struct CombatBehaviorThread {
    unsigned char* Stack_pBuffer;
    unsigned int Stack_uiBufferSize;
    unsigned int Stack_uiSize;
    unsigned char executionState[0x148];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern void CombatController_ClearStance(CombatController*);

struct CombatBehaviorSearchInvestigateFromCover {
    CombatBehaviorTreeNode* node;
    NiRefObject* object;
    ~CombatBehaviorSearchInvestigateFromCover() {
        if (object)
            object->DecRefCount();
    }
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae380
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateFromCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pCombatController);
    CombatBehaviorSearchInvestigateFromCover* frame = reinterpret_cast<CombatBehaviorSearchInvestigateFromCover*>(
        apThread->Stack_pBuffer + (apThread->Stack_uiSize - static_cast<unsigned int>(sizeof(CombatBehaviorSearchInvestigateFromCover))));
    frame->~CombatBehaviorSearchInvestigateFromCover();
    apThread->Stack_uiSize -= sizeof(CombatBehaviorSearchInvestigateFromCover);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411ae3e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Exit {
struct Elem90 { char data[0x90]; };
void CombatBehaviorSearchLocation_dtor(Elem90* e);

struct CombatBehaviorThread
{
    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
};

class NodeBase_1411ae3e0
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Exit(CombatBehaviorThread* s);
};

void NodeBase_1411ae3e0::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorSearchLocation_dtor((Elem90*)(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x90)));
    apThread->Stack_uiSize -= 0x90;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_Exit

// @f4 0x1411ae410  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Exit {

struct CombatBehaviorThread {
    unsigned char* Stack_pBuffer;
    unsigned int Stack_uiBufferSize;
    unsigned int Stack_uiSize;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
    unsigned char frameState[0x34];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern void CombatController_ClearStance(CombatController*);

class CombatCoverLocation;
struct CombatBehaviorSearchTakeCover {
    CombatCoverLocation* cover;
    unsigned char state[0x28];
};
extern void CombatPath_Fail(CombatCoverLocation*);
extern void CombatBehaviorSearchTakeCover_dtor(CombatBehaviorSearchTakeCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae410
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatBehaviorSearchTakeCover* current = reinterpret_cast<CombatBehaviorSearchTakeCover*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
    if (current->cover)
        CombatPath_Fail(current->cover);
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->pController->pCombatController);
    CombatBehaviorSearchTakeCover* frame = reinterpret_cast<CombatBehaviorSearchTakeCover*>(
        apThread->Stack_pBuffer + (apThread->Stack_uiSize - static_cast<unsigned int>(sizeof(CombatBehaviorSearchTakeCover))));
    CombatBehaviorSearchTakeCover_dtor(frame);
    apThread->Stack_uiSize -= sizeof(CombatBehaviorSearchTakeCover);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_Exit

// @f4 0x1411ae480  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Exit {
// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;       // 00
    uint32_t Stack_uiBufferSize;   // 08
    uint32_t Stack_uiSize;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<PopStackElement8*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    apThread->Stack_uiSize -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_Exit

// @f4 0x1411ae4c0  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_Fail {
struct ScrapStackEntry_1411ae4c0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1411ae4c0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1411ae4c0* heap;
        ScrapStackEntry_1411ae4c0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1411ae4c0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1411ae4c0& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1411ae4c0 StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextSearch_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_Fail

// @f4 0x1411ae530  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextSearch {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextSearch(EntryArray* array, void* arName)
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
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextSearch

// @f4 0x1411ae5b0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool FinishSearch(void* state);
};

struct CombatNavmeshSearchT {
    char unk00[0x170];
    CombatPathingRequest* spRequest;
    char unk178[0x50];
    int eState;
    char unk1cc[0xc];
    void* spCoverSearch;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* state)
{
    if (!state->spRequest->FinishSearch(state)) {
        state->eState = 2;
    }
    CombatCoverSearch_FinishedSearch(state->spCoverSearch);
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411ae5f0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool FinishSearch(void* state);
};

struct CombatNavmeshSearchT {
    char unk00[0x170];
    CombatPathingRequest* spRequest;
    char unk178[0x50];
    int eState;
    char unk1cc[0xc];
    void* spCoverSearch;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* state)
{
    if (!state->spRequest->FinishSearch(state)) {
        state->eState = 2;
    }
    CombatCoverSearch_FinishedSearch(state->spCoverSearch);
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411ae630  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self)
{
    if (!self->spRequest->FinishSearch(self))
        self->eState = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411ae660  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411ae690  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411ae6c0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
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

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(char* apThis)
{
	if (!(*reinterpret_cast<CombatPathingRequest**>(apThis + 0x170))->FinishSearch(apThis))
		*reinterpret_cast<int*>(apThis + 0x1c8) = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411ae6f0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyInvestigateLocation {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 GoalData_spCoverSearch;
};

void CombatPathingRequest_FinishedBuilding();
void CombatCoverSearch_FinishedPath(unsigned __int64);

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyInvestigateLocation(Object* apThis)
{
	CombatPathingRequest_FinishedBuilding();
	CombatCoverSearch_FinishedPath(apThis->GoalData_spCoverSearch);
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyInvestigateLocation

// @f4 0x1411ae730  game/ai/combat/CombatBlackboard.inl:714
void* CombatBehaviorStaticBlackboardBase_GetBuffer_CombatBehaviorContextSearch(void* value)
{
    return value;
}

// @f4 0x1411ae740  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyInvestigateLocation(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingRequestGeneric();
}

// @f4 0x1411ae750  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearch();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicySearch(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearch();
}

// @f4 0x1411ae760  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearchWander();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicySearchWander(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicySearchWander();
}

// @f4 0x1411ae770  game/ai/combat/CombatBehaviorContext.inl:48
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* Stack_pBuffer;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* ContextPtr_pThread;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_CombatBehaviorContextSearch_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->ContextPtr_pThread;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->Stack_pBuffer + entries[static_cast<uint32_t>(index)].offset;
}

// @f4 0x1411ae7a0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextSearch {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextSearch;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextSearch()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextSearch & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextSearch |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextSearch

// @f4 0x1411ae800  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_Actor_ActorState {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_Actor_ActorState;
extern unsigned char CombatBehaviorTreeConditionalNode_type_Actor_ActorState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState();

void* CombatBehaviorTreeConditionalNode_GetClassType_Actor_ActorState()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_Actor_ActorState & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_Actor_ActorState |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_Actor_ActorState, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState);
    }
    return CombatBehaviorTreeConditionalNode_type_Actor_ActorState;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_Actor_ActorState

// @f4 0x1411ae860  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatGroup {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatGroup;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatGroup[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatGroup();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatGroup()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatGroup & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatGroup |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatGroup, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatGroup);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatGroup;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatGroup

// @f4 0x1411ae8c0  game/ai/combat/CombatBehaviorTreeNode.h:214
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorContextSearch {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorContextSearch;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch();

void* CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorContextSearch()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorContextSearch & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorContextSearch |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorContextSearch

// @f4 0x1411ae920  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearch;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearch();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearch & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearch |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearch);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType

// @f4 0x1411ae980  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchCenter;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchCenter & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchCenter |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_GetClassType

// @f4 0x1411ae9e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchInvestigateDoor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateDoor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchInvestigateDoor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateDoor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateDoor |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411aea40  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchInvestigateFromCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateFromCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchInvestigateFromCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateFromCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateFromCover |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411aeaa0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchLocation {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchLocation()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchLocation |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchLocation

// @f4 0x1411aeb00  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchTakeCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchTakeCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchTakeCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchTakeCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchTakeCover |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSearchTakeCover

// @f4 0x1411aeb60  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchWander;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchWander & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchWander |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_GetClassType

// @f4 0x1411aebc0  game/ai/combat/CombatBehaviorTreeNode.h:184
namespace ns_CombatBehaviorTreeNodeUpdateFunction_GetClassType {
extern int CombatBehaviorTreeNodeUpdateFunction_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeUpdateFunction_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeUpdateFunction_type();

void* CombatBehaviorTreeNodeUpdateFunction_GetClassType()
{
    if ((CombatBehaviorTreeNodeUpdateFunction_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeUpdateFunction_local_static_guard |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeUpdateFunction_type, "CombatBehaviorTreeNodeUpdateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeUpdateFunction_type);
    }
    return CombatBehaviorTreeNodeUpdateFunction_type;
}
}   // namespace ns_CombatBehaviorTreeNodeUpdateFunction_GetClassType

// @f4 0x1411af970  game/ai/combat/CombatPath.h:379

extern uint32_t CombatPathRequestRotatePath_GetClassType_local_static_guard, CombatPathRequestRotatePath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t CombatPathRequestRotatePath::GetClassType() {
    if (!(CombatPathRequestRotatePath_GetClassType_local_static_guard & 1)) {
        CombatPathRequestRotatePath_GetClassType_local_static_guard |= 1;
        return CombatPathRequestRotatePath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathRequestRotatePath");
    }
    return CombatPathRequestRotatePath_GetClassType_uiclassType;
}

// @f4 0x1411af9b0  game/ai/combat/CombatBehaviorSearch.cpp:662
namespace ns_CombatPathingGoalPolicyInvestigateLocation_GetClassType {
extern unsigned int CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyInvestigateLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyInvestigateLocation()
{
    if (!(CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyInvestigateLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyInvestigateLocation_GetClassType

// @f4 0x1411afa00  game/ai/combat/CombatBehaviorSearch.cpp:235
namespace ns_CombatPathingGoalPolicySearch_GetClassType {
extern unsigned int CombatPathingGoalPolicySearch_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicySearch_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicySearch", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicySearch()
{
    if (!(CombatPathingGoalPolicySearch_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicySearch_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicySearch", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicySearch_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicySearch_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicySearch_GetClassType

// @f4 0x1411afa50  game/ai/combat/CombatBehaviorSearch.cpp:507
namespace ns_CombatPathingGoalPolicySearchWander_GetClassType {
extern unsigned int CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicySearchWander_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicySearchWander", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicySearchWander()
{
    if (!(CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicySearchWander", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicySearchWander_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicySearchWander_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicySearchWander_GetClassType

// @f4 0x1411afaa0  game/ai/combat/CombatBehaviorSearch.cpp:349
namespace ns_CombatSearchLockData_GetClassType {
extern unsigned int CombatSearchLockData_GetClassType_local_static_guard;
extern unsigned int CombatSearchLockData_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static)
unsigned int GetTypeCRC_CombatSearchLockData()
{
    if (!(CombatSearchLockData_GetClassType_local_static_guard & 1))
    {
        CombatSearchLockData_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatSearchLockData", BSCRC32::FORCE_CASE_NONE, 0);
        CombatSearchLockData_GetClassType_uiclassType = crc;
    }
    return CombatSearchLockData_GetClassType_uiclassType;
}
}   // namespace ns_CombatSearchLockData_GetClassType

// @f4 0x1411afb40  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextSearch {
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
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextSearch

// @f4 0x1411afb90  game/ai/combat/CombatBehaviorSearch.cpp:226
// Three floats copied as a block.
struct CombatPathingGoalPolicySearch_GetGoalLocation_Point
{
    uint32_t x, y, z; // float bits
};

// Reasoned: copies the point at 0x3c out; returns true.
struct CombatPathingGoalPolicySearch_GetGoalLocation_Object
{
    bool CombatPathingGoalPolicySearch_GetGoalLocation(CombatPathingGoalPolicySearch_GetGoalLocation_Point* arLocation) const;

    uint8_t             unk00[0x3c];
    CombatPathingGoalPolicySearch_GetGoalLocation_Point GoalLocation; // 0x3c
};

bool CombatPathingGoalPolicySearch_GetGoalLocation_Object::CombatPathingGoalPolicySearch_GetGoalLocation(CombatPathingGoalPolicySearch_GetGoalLocation_Point* arLocation) const
{
    *arLocation = GoalLocation;
    return true;
}

// @f4 0x1411afbb0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType;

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

// src: reasoned name (returns the "CombatPathingGoalPolicyInvestigateLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyInvestigateLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411afc30  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType;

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

// src: reasoned name (returns the "CombatPathingGoalPolicyInvestigateLocation" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicyInvestigateLocation", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicyInvestigateLocation_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard

// @f4 0x1411afcb0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
// src: reasoned name
extern "C" uint32_t CombatPathingGoalPolicySearch_GetClassType_local_static_guard;
extern "C" uint32_t CombatPathingGoalPolicySearch_GetClassType_uiclassType;

// src: reasoned name
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* result, const char* name, uint32_t flags, uint32_t extra);

// The combat pathing object.  src: reasoned name
struct PathingObject {
    char pad00[0x1d0];
};

// Returns the search goal attached to the object, when the policy id matches.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(PathingObject* self, uint32_t type)
{
    if ((CombatPathingGoalPolicySearch_GetClassType_local_static_guard & 1) == 0) {
        CombatPathingGoalPolicySearch_GetClassType_local_static_guard |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingGoalPolicySearch", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicySearch_GetClassType_uiclassType = id;
    }

    if (CombatPathingGoalPolicySearch_GetClassType_uiclassType != type || self == NULL)
        return NULL;

    return (char*)self + 0x1d0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411afd30  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::GetGoalPolicy  // src: PDB 1.10.155

struct CombatPathingGoalPolicySearch;  // src: PDB 1.10.155

struct CombatNavmeshSearchT  // src: PDB 1.10.155
{
    char pad[0x1d0];
};

extern unsigned CombatPathingGoalPolicySearch_GetClassType_uiclassType;
extern unsigned CombatPathingGoalPolicySearch_GetClassType_local_static_guard;

unsigned __fastcall BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned *crcOut, const char *str, unsigned flags, unsigned seed);  // BSCRC32::GenerateCRC  // src: PDB 1.10.155

CombatPathingGoalPolicySearch* __fastcall CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *self, unsigned int auiType)
{
    unsigned int v4;
    if ((CombatPathingGoalPolicySearch_GetClassType_local_static_guard & 1) == 0)
    {
        unsigned int auiTypea = 0;
        CombatPathingGoalPolicySearch_GetClassType_local_static_guard |= 1u;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&auiTypea, "CombatPathingGoalPolicySearch", BSCRC32::FORCE_CASE_NONE, 0);
        v4 = auiTypea;
        CombatPathingGoalPolicySearch_GetClassType_uiclassType = auiTypea;
    }
    else
    {
        v4 = CombatPathingGoalPolicySearch_GetClassType_uiclassType;
    }
    if (v4 == auiType && self != nullptr)
        return (CombatPathingGoalPolicySearch*)((char*)self + 0x1d0);
    else
        return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411afdb0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicySearchWander_GetClassType_uiclassType;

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

// src: reasoned name (returns the "CombatPathingGoalPolicySearchWander" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicySearchWander", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicySearchWander_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicySearchWander_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411afe30  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicySearchWander_GetClassType_uiclassType;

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

// src: reasoned name (returns the "CombatPathingGoalPolicySearchWander" base when asked for that type id)
CombatPathingGoalPolicy* GetGoalPolicy(CombatPathRequest* request, uint32_t typeID)
{
    if (!(CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicySearchWander_GetClassType_local_static_guard |= 1;
        uint32_t hash = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, "CombatPathingGoalPolicySearchWander", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicySearchWander_GetClassType_uiclassType = hash;
    }
    CombatPathingGoalPolicy* policy = 0;
    if (CombatPathingGoalPolicySearchWander_GetClassType_uiclassType == typeID) policy = request;
    return policy;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard

// @f4 0x1411affa0  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextSearch {
struct CombatStaticBlackboardMemberArray
{
    uint8_t pad0[0x18];
    int uiMemberSize;
};

CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextSearch()
{
    CombatStaticBlackboardMemberArray* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    return obj->uiMemberSize;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextSearch

// @f4 0x1411affc0  bspathfinding/BSNavmesh.inl:75
namespace ns_BSNavmesh_GetNeighborCount {
struct BSNavmeshTriangle
{
    char pad00[6];
    uint16_t Triangles[3];      // 0x06
    char pad0c[12];
};

struct BSNavmesh
{
    char pad00[0x28];
    BSNavmeshTriangle* Triangles_pBuffer;   // 0x28

    uint32_t BSNavmesh_GetNeighborCount(uint16_t index);
};

uint32_t BSNavmesh::BSNavmesh_GetNeighborCount(uint16_t apTriangle)
{
    uint8_t cretValue = 0;
    const uint16_t* p = Triangles_pBuffer[apTriangle].Triangles;
    for (uint64_t n = 3; n != 0; --n, ++p)
        if (*p != 0xffff) ++cretValue;
    return cretValue;
}
}   // namespace ns_BSNavmesh_GetNeighborCount

// @f4 0x1411b2370  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_GetObjectExtraSize {
struct CombatStaticBlackboardMemberArray {
    uint64_t MemberArray_pBuffer;
    uint64_t unk08;
    uint32_t MemberArray_iSize;
    uint32_t unk14;
    uint32_t uiMemberSize;
    uint32_t unk1c;
};

extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorContextSearch_GetObjectExtraSize()
{
    CombatStaticBlackboardMemberArray* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch();
    uint32_t val = ptr->uiMemberSize;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextSearch_GetObjectExtraSize

// @f4 0x1411b3110  game/ai/combat/CombatGroup.h:443
namespace ns_CombatGroup_GetSearchCenter {
    struct CombatGroup { char m_pad[1];
    CombatGroup* GetSearchCenter();
};
CombatGroup* CombatGroup::GetSearchCenter() { return this + 0xc0; }
}   // namespace ns_CombatGroup_GetSearchCenter

// @f4 0x1411b3120  game/ai/combat/CombatGroup.h:437
namespace ns_CombatGroup_GetSearchLOSGridMap {
    struct CombatGroup { char m_pad[1];
    CombatGroup* GetSearchLOSGridMap();
};
CombatGroup* CombatGroup::GetSearchLOSGridMap() { return this + 0xa0; }
}   // namespace ns_CombatGroup_GetSearchLOSGridMap

// @f4 0x1411b3130  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel {
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, uint32_t arg3, uint32_t arg4);

struct Policy;

struct CombatNavmeshSearchT {
    uint8_t unk000[0x210];
    Policy * policy;
};

// The standard search policy part of the object when the type id names it, otherwise nothing.
Policy* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* owner, uint32_t typeId)
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t id = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = id;
    }
    if (CombatPathingSearchPolicyStandard_GetClassType_uiclassType == typeId && owner)
        return reinterpret_cast<Policy*>(&owner->policy);
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyTunnel

// @f4 0x1411b31b0  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyInvestigateLocation_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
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
        return obj + 528;
    }
    return nullptr;
}

// @f4 0x1411b3230  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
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
        return obj + 544;
    }
    return nullptr;
}

// @f4 0x1411b32b0  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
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
        return obj + 544;
    }
    return nullptr;
}

// @f4 0x1411b3330  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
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
        return obj + 512;
    }
    return nullptr;
}

// @f4 0x1411b33b0  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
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
        return obj + 512;
    }
    return nullptr;
}

// @f4 0x1411b3480  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextSearch {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextSearch;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextSearch()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextSearch & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextSearch |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextSearch;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextSearch

// @f4 0x1411b34e0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_Actor_ActorState {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_Actor_ActorState;
extern unsigned char CombatBehaviorTreeConditionalNode_type_Actor_ActorState[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState();

void* CombatBehaviorTreeConditionalNode_GetType_Actor_ActorState()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_Actor_ActorState & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_Actor_ActorState |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_Actor_ActorState, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_Actor_ActorState);
    }
    return CombatBehaviorTreeConditionalNode_type_Actor_ActorState;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_Actor_ActorState

// @f4 0x1411b3540  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatGroup {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatGroup;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatGroup[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatGroup();

void* CombatBehaviorTreeConditionalNode_GetType_CombatGroup()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatGroup & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatGroup |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatGroup, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatGroup);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatGroup;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatGroup

// @f4 0x1411b35a0  game/ai/combat/CombatBehaviorTreeNode.h:213
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorContextSearch {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorContextSearch;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch();

void* CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorContextSearch()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorContextSearch & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorContextSearch |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorContextSearch;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorContextSearch

// @f4 0x1411b3600  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearch;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearch();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearch & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearch |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearch);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_GetType

// @f4 0x1411b3660  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchCenter;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchCenter & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchCenter |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchCenter;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_GetType

// @f4 0x1411b36c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorSearchInvestigateDoor {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateDoor;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorSearchInvestigateDoor()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateDoor & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateDoor |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateDoor;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411b3720  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorSearchInvestigateFromCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateFromCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorSearchInvestigateFromCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateFromCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchInvestigateFromCover |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchInvestigateFromCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b3780  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchLocation;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchLocation & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchLocation |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchLocation;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_GetType

// @f4 0x1411b37e0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchTakeCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchTakeCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchTakeCover |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchTakeCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_GetType

// @f4 0x1411b3840  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchWander;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchWander & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSearchWander |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSearchWander;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_GetType

// @f4 0x1411b38a0  game/ai/combat/CombatBehaviorTreeNode.h:183
namespace ns_CombatBehaviorTreeNodeUpdateFunction_GetType {
extern int CombatBehaviorTreeNodeUpdateFunction_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeUpdateFunction_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeUpdateFunction_type();

void* CombatBehaviorTreeNodeUpdateFunction_GetType()
{
    if ((CombatBehaviorTreeNodeUpdateFunction_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeUpdateFunction_local_static_guard |= 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeUpdateFunction_type, "CombatBehaviorTreeNodeUpdateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeUpdateFunction_type);
    }
    return CombatBehaviorTreeNodeUpdateFunction_type;
}
}   // namespace ns_CombatBehaviorTreeNodeUpdateFunction_GetType

// @f4 0x1411b3930  game/ai/combat/CombatBehaviorSearch.cpp:348
namespace ns_CombatSearchLockData_GetType {
extern unsigned int CombatSearchLockData_GetClassType_local_static_guard;
extern unsigned int CombatSearchLockData_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatSearchLockData type object's CRC getter (it does not use the object).
struct CombatSearchLockData {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatSearchLockData::GetTypeCRC() const
{
    if (!(CombatSearchLockData_GetClassType_local_static_guard & 1))
    {
        CombatSearchLockData_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatSearchLockData", BSCRC32::FORCE_CASE_NONE, 0);
        CombatSearchLockData_GetClassType_uiclassType = crc;
    }
    return CombatSearchLockData_GetClassType_uiclassType;
}
}   // namespace ns_CombatSearchLockData_GetType

// @f4 0x1411b4080  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel {
extern "C" int CombatPathingGoalPolicySearch_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct CombatNavmeshSearchT {
    uint8_t unk000[0x1c0];
    void* pAlternateGoalNode;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, void* apNode)
{
    int result = CombatPathingGoalPolicySearch_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyTunnel

// @f4 0x1411b40f0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard {
// The owning object: the result slot and the sub-object looked up in.  src: reasoned name
struct CombatNavmeshSearchT {
    unsigned char pad00[0x1c0];  // 0x1c0
    void* pAlternateGoalNode;                // 0x1c0
    unsigned char pad1c8[8];     // 0x1c8
    unsigned char sub[0x10];     // 0x1d0
};

extern "C" int CombatPathingGoalPolicySearch_IsGoal(void* object, void* key);
extern "C" void CombatNavmeshSearch_AddWaypoint(CombatNavmeshSearchT* self, void* arg);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(CombatNavmeshSearchT* self);

// Applies the lookup result to the owner.  src: reasoned name
bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* self, void* apNode)
{
    int result = CombatPathingGoalPolicySearch_IsGoal(self->sub, (char*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearch_CombatPathingSearchPolicyStandard

// @f4 0x1411b4160  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel {
extern "C" int CombatPathingGoalPolicySearchWander_IsGoal(void* self, void* param);
extern "C" void CombatNavmeshSearch_AddWaypoint(void* self, void* param);
extern "C" void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* self);

struct CombatNavmeshSearchT {
    uint8_t unk000[0x1c0];
    void* pAlternateGoalNode;
    uint8_t unk1c8[0x8];
    uint8_t field1d0[0x8];
};

extern "C" bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, void* apNode)
{
    int result = CombatPathingGoalPolicySearchWander_IsGoal(self->field1d0, (uint8_t*)apNode + 8);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->pAlternateGoalNode = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander_CombatPathingSearchPolicyTunnel

// @f4 0x1411b41d0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander {
struct Message
{
    char pad00[8];
    char NodeData_pNavMesh[8];            // 0x08
};

struct Search
{
    bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander(Message* message);

    char pad00[0x1c0];
    Message* current; // 0x1c0
    char pad1c8[8];
    char pSearch[8];              // 0x1d0
};

int CombatPathingGoalPolicySearchWander_IsGoal(void* state, void* payload);
void CombatNavmeshSearch_AddWaypoint(Search* self, Message* message);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(Search* self);

bool Search::CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander(Message* apNode)
{
    int result = CombatPathingGoalPolicySearchWander_IsGoal(pSearch, apNode->NodeData_pNavMesh);
    if (result == 5)
    {
        CombatNavmeshSearch_AddWaypoint(this, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(this);
    }
    else if (result == 2)
    {
        current = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicySearchWander

// @f4 0x1411b4320  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);
extern "C" void AITimer_LoadGame(void* self, void* other);

struct Cls {
    uint8_t unk00[0xc];
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_LoadGame(Cls* self, layout::CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t ebx = apThread->Stack.uiSize;
    layout::CombatBehaviorThread* rdi = apThread;
    void* rsi = apLoadGameBuffer;
    ebx += 0x10;
    CombatBehaviorStack_CheckBuffer(rdi, ebx);
    uint32_t ecx = rdi->Stack.uiSize;
    rdi->Stack.uiSize = ebx;
    uint8_t* rcx = rdi->Stack.pBuffer + ecx;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
        *reinterpret_cast<uint32_t*>(rcx + 8) = 0xff7fffffU;
        *reinterpret_cast<uint32_t*>(rcx + 0xc) = 0xff7fffffU;
    }
    uint32_t ebx2 = rdi->uiStackPosition;
    void* rbx = rdi->Stack.pBuffer + ebx2;
    void* rax = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(rsi);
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
    AITimer_LoadGame(reinterpret_cast<uint8_t*>(rbx) + 8, rsi);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_LoadGame

// @f4 0x1411b43c0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_LoadGame(Cls* self, Cls* obj, void* apLoadGameBuffer)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchCenter_LoadGame

// @f4 0x1411b4440  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSearchInvestigateDoor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchInvestigateDoor>, virtual slot 7)
struct Range
{
    float lo;
    float hi;
    Range() throw() : lo(-3.402823466e+38f), hi(-3.402823466e+38f) {}
};

struct SearchState
{
    void* first;
    int32_t count;
    Range range;
    uint32_t pad;
    SearchState() throw() : first(0), count(0) {}
};

class NiRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long m_uiRefCount;         // 0x08
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                     // 0x000
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t uiStackPosition;                 // 0x120
};

struct Frame
{
    NiRefObject* target;      // 0x00
    uint32_t a;                     // 0x08
    char next[4];                   // 0x0C
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);
NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* argument);
void AITimer_LoadGame(void* next, void* argument);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void* argument, void* next);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSearchInvestigateDoor(void* node, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t top = apThread->Stack_uiSize + sizeof(SearchState);
    CombatBehaviorStack_CheckBuffer(apThread, top);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = top;
    new (apThread->Stack_pBuffer + offset) SearchState;
    Frame* frame = (Frame*)(apThread->Stack_pBuffer + apThread->uiStackPosition);
    NiRefObject* object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    NiRefObject* old = frame->target;
    if (old != object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
        frame->target = object;
        if (old && AtomicDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
    AITimer_LoadGame(frame->next, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &frame->a);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSearchInvestigateDoor

// @f4 0x1411b44f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSearchInvestigateFromCover {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_LoadGame(uint64_t, uint64_t);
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
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint8_t unknown8[4];
    uint32_t Stack_uiSize;
    uint8_t unknown10[272];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSearchInvestigateFromCover(uint64_t self, CombatBehaviorThread* typed2, uint64_t apLoadGameBuffer)
{
    const uint32_t value151 = typed2->Stack_uiSize;
    CombatBehaviorStack_CheckBuffer(reinterpret_cast<uintptr_t>(typed2), (value151 + 16));
    const uint32_t value371 = typed2->Stack_uiSize;
    typed2->Stack_uiSize = (value151 + 16);
    const uint64_t value451 = typed2->Stack_pBuffer;
    if ((static_cast<uint64_t>(value371) + value451) != 0) {
        const float value501 = 0.25f;
        CombatBehaviorIdle_ctor((static_cast<uint64_t>(value371) + value451), value501);
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value371) + value451) + 0x8) = 0;
    }
    const uint32_t value741 = typed2->uiStackPosition;
    const uint64_t value831 = typed2->Stack_pBuffer;
    CombatBehaviorIdle_LoadGame((static_cast<uint64_t>(value741) + value831), apLoadGameBuffer);
    const uint64_t callResult971 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    const uint64_t value1021 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value741) + value831) + 0x8);
    if (value1021 != callResult971) {
        if (callResult971 != 0) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult971)->value);
        }
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value741) + value831) + 0x8) = callResult971;
        if (value1021 != 0) {
            const uint32_t atomicValue1291 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1021)->value));
            if (atomicValue1291 == 0) {
                const uint64_t value1351 = *reinterpret_cast<const uint64_t*>(value1021);
                reinterpret_cast<NiRefObject*>(value1021)->DeleteThis();
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSearchInvestigateFromCover

// @f4 0x1411b4590  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSearchLocation_ctor(void* ptr);
extern "C" void CombatBehaviorSearchLocation_LoadGame(void* ptr, void* arg);

struct Cls {
    void* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->Stack_uiSize + 0x90;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* p = static_cast<uint8_t*>(apThread->Stack_pBuffer) + oldSize;
    if (p != nullptr) {
        CombatBehaviorSearchLocation_ctor(p);
    }
    uint8_t* q = static_cast<uint8_t*>(apThread->Stack_pBuffer) + apThread->uiStackPosition;
    CombatBehaviorSearchLocation_LoadGame(q, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchLocation_LoadGame

// @f4 0x1411b45f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_LoadGame {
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

// src: RTTI (class key)

// class key unknown (no RTTI)
class CombatBehaviorSearchTakeCover {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorSearchTakeCover()
    {
        value28 = -3.402823466e+38f;
        value2C = -3.402823466e+38f;
        value00 = 0;
        value08 = 0;
        value10 = 0;
        value18 = 0;
        value20 = 0;
    }

    uint64_t value00;
    uint64_t value08;
    uint64_t value10;
    uint64_t value18;
    uint64_t value20;
    float value28;
    float value2C;

    // CombatBehaviorSearchTakeCover::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorSearchTakeCover and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer)
{
    apThread->Stack.Allocate<CombatBehaviorSearchTakeCover>();
    apThread->GetObject<CombatBehaviorSearchTakeCover>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchTakeCover_LoadGame

// @f4 0x1411b4670  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* self);

struct Cls {
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_LoadGame(Cls* self, Cls* obj, void* apLoadGameBuffer)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearchWander_LoadGame

// @f4 0x1411b5d50  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* memberArray = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextSearch

// @f4 0x1411b5ec0  game/ai/combat/CombatBehaviorSearch.h:51
namespace ns_CombatBehaviorContextSearch_QCurrentSearchPriority {
// Same code as 0x142136180 (matched).

struct CombatBehaviorContextSearch
{
    char pad[44];
    int uiCurrentSearchPriority;
    int QCurrentSearchPriority();
};

int CombatBehaviorContextSearch::QCurrentSearchPriority()
{
    return uiCurrentSearchPriority;
}
}   // namespace ns_CombatBehaviorContextSearch_QCurrentSearchPriority

// @f4 0x1411b5f90  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextSearch();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextSearch;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextSearch;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextSearch;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    unsigned int witness = BSTSingletonImplicit_initBarrier_CombatBehaviorContextSearch;
    if (witness != 2) {
        witness = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextSearch, 1, 0);
        if (witness == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                witness = BSTSingletonImplicit_initBarrier_CombatBehaviorContextSearch;
            } while (witness == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextSearch & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextSearch |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextSearch.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextSearch);
    }
    if (witness == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextSearch = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextSearch;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextSearch

// @f4 0x1411b6700  game/ai/combat/CombatBehaviorTreeNode.inl:357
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
void CombatBehaviorContextSearch_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextSearch_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextSearch_SaveGame(static_cast<char*>(source->Stack_pBuffer) + source->uiStackPosition, arg);
}

// @f4 0x1411b6720  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_SaveGame {
struct BGSSaveFormBuffer
{
	void CombatObjectT_Save_CombatObject(void* a_value);
};

struct SearchState
{
	void AITimer_SaveGame(BGSSaveFormBuffer* a_buffer);  // save
};

struct SearchNodeData
{
	void*       target;  // 00
	SearchState state;   // 08
};

struct CombatBehaviorThread
{
	uint8_t* Stack_pBuffer;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint32_t uiStackPosition;  // 120
};

// src: RTTI owner (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearch>, virtual function slot 6) - saves node data
class CombatBehaviorTreeNodeSearch
{
public:
	void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_SaveGame(CombatBehaviorThread* a_context, BGSSaveFormBuffer* a_buffer);
};

void CombatBehaviorTreeNodeSearch::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
	SearchNodeData* data = reinterpret_cast<SearchNodeData*>(apThread->Stack_pBuffer + apThread->uiStackPosition);
	apSaveGameBuffer->CombatObjectT_Save_CombatObject(data->target);
	data->state.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSearch_SaveGame
