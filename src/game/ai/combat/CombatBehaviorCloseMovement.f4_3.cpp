// Functions of game/ai/combat/CombatBehaviorCloseMovement in the original source (src: PDB 1.10.155).
#define AITIMER_SPECIAL_MEMBERS
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BGSWORLDLOCATION_SPECIAL_MEMBERS
#define BSFASTNAVMESH_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIREFOBJECTCTOR_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathingGoalPolicyRetreat.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationActor.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/BSPathingRequest.h"
#include "BSTArray.inl"

// @f4 0x1410fec90  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicyFindTargetLocation&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1410fed50  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicyRetreat&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1410feda0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x1410fee70  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1410fef10  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x1410fefe0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1410ff080  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x1410ff150  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1410ff1f0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationActor>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindTargetLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationActor&, CombatFlagsT<__int64>);

// @f4 0x1410ff2a0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationNone&, CombatFlagsT<__int64>);

// @f4 0x1410ff320  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicyRetreat&, const CombatPathingSearchPolicyStandard&);

// @f4 0x1410ff3b0  game/ai/combat/combatpathingrequestgeneric.h:58
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric();

// @f4 0x1410ff850  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1410ff8a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1410ff8f0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1410ff940  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::~CombatPathT();

// @f4 0x1411011c0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411011d0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411011e0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x1411011f0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::BuildPath();

// @f4 0x141101200  game/ai/combat/CombatPath.h:295
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::CloneRequest();

// @f4 0x1411012d0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1411012e0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x1411012f0  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x141101300  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CloneRequest();

// @f4 0x141101310  game/ai/combat/combatpathingrequestgeneric.inl:14
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CopyTo(BSPathingRequest*) const;

// @f4 0x141101be0  game/ai/combat/CombatPath.h:478
template CombatPathingRequest* CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::CreateRequest();

// @f4 0x141101c70  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();

// @f4 0x141101c80  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();

// @f4 0x141101c90  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();

// @f4 0x141101ca0  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::CreateRequest();

// @f4 0x1411022f0  game/ai/combat/combatpathingrequestgeneric.inl:50
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder*);

// @f4 0x141102530  game/ai/combat/CombatPath.h:488
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x141102610  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x1411026a0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x141102730  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x1411027e0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x141102890  game/ai/combat/combatpathingrequestgeneric.h:72
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x1411037a0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1411037b0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1411037c0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1411037d0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x1411037e0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x141103850  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x1411038c0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x141103930  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x1411039a0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x1411039e0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141103a20  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141103a60  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x141103aa0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x141103ab0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x141103ac0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x141103b00  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x141103b50  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x141103b60  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x141103b70  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x141103b80  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x141103b90  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x141103ba0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x141103bb0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x141103bc0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x141103bd0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x141103be0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x141103bf0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x141103c00  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x141103c10  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x141103f40  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x1411043d0  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141104410  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141104580  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411046f0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141104860  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411049d0  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141104be0  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x141104c30  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141104c90  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141104cf0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141104d50  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141104ed0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141104f30  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141104fc0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141105090  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141105160  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141105230  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141105300  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141105960  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141105970  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141105980  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141105990  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x1411059a0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x1411059b0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411059c0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411059d0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1411059e0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141105b80  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141105b90  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141105ba0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141105bb0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141105cf0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141105d20  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141105d50  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141105d80  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
