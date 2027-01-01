// Functions of game/ai/combat/CombatBehaviorFindAttackLocation in the original source (src: PDB 1.10.155).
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
#include "combat/CombatPathingGoalPolicyFindAttackLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationLocation.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathRequest.h"
#include "BSTArray.inl"

// @f4 0x14110d4d0  game/ai/combat/CombatPath.h:476
template CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric(const CombatPathingGoalPolicyFindAttackLocation&, const CombatPathingSearchPolicyStandard&);

// @f4 0x14110d5d0  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14110d710  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14110d850  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14110d990  game/ai/combat/CombatPath.h:256
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CombatPathT(Actor*, const CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>&, const CombatPathDestinationLocation&, CombatFlagsT<__int64>);

// @f4 0x14110db10  game/ai/combat/combatpathingrequestgeneric.h:59
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric(const CombatPathingGoalPolicyFindAttackLocation&, const CombatPathingSearchPolicyStandard&);

// @f4 0x14110e640  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14110e6a0  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14110e700  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x14110e760  game/ai/combat/CombatPath.h:257
template CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::~CombatPathT();

// @f4 0x141110fc0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();

// @f4 0x141110fd0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();

// @f4 0x141110fe0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();

// @f4 0x141110ff0  game/ai/combat/CombatPath.h:273
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::BuildPath();

// @f4 0x141111100  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x141111110  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x141111120  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x141111130  game/ai/combat/CombatPath.h:277
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CloneRequest();

// @f4 0x141111c20  game/ai/combat/CombatPath.h:478
template CombatPathingRequest* CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::CreateRequest();

// @f4 0x141111cb0  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();

// @f4 0x141111cc0  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();

// @f4 0x141111cd0  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();

// @f4 0x141111ce0  game/ai/combat/CombatPath.h:276
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::CreateRequest();

// @f4 0x1411124a0  game/ai/combat/combatpathingrequestgeneric.inl:50
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder*);

// @f4 0x141112700  game/ai/combat/CombatPath.h:488
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x1411127e0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x141112870  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x141112900  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x1411129b0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x141112a60  game/ai/combat/combatpathingrequestgeneric.h:72
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x141113940  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x141113950  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x141113960  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x141113970  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x1411139a0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141113a10  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141113a80  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141113af0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x141113b60  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141113ba0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141113be0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141113c20  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x141113c60  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141113c70  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141113c80  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141113cc0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x141113d10  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x141113d20  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x141113d30  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x141113d40  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x141113d50  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x141113d60  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x141113d70  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x141113d80  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x141113d90  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x141113da0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x141113db0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x141113dc0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x141113dd0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x1411140c0  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x141114be0  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141114c60  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141114dd0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141114f40  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411150b0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141115220  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411156d0  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x141115720  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141115780  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1411157e0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141115840  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141115b60  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141115c60  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141115d40  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141115e20  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141115ef0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141115fc0  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141116bd0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141116be0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141116bf0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141116c00  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141116c10  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x141116c20  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141116c30  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141116c40  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141116c50  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141116dc0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141116dd0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141116de0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141116df0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141116f50  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x141116f80  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x141116fb0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x141116fe0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();
