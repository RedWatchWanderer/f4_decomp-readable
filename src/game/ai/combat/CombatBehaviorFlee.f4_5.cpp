// Functions of game/ai/combat/CombatBehaviorFlee in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFlee.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"

// @f4 0x14114b540  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14114b5b0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14114b620  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14114b690  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14114b700  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14114b740  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14114b780  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14114b7c0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14114b800  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14114b810  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14114b820  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14114b860  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14114b8b0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14114b8c0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14114b8d0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14114b8e0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14114b8f0  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x14114b900  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14114b910  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14114b920  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14114b930  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14114b940  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14114b950  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14114b960  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14114b970  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14114c0e0  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x14114c8b0  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14114c8f0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14114ca60  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14114cbd0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14114cd40  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14114ceb0  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14114d0d0  game/ai/combat/combatpathingrequestgeneric.h:67
template CombatPathingGoalPolicyFlee& CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x14114d1f0  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x14114d240  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x14114d2a0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x14114d300  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x14114d360  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x14114d6b0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114d710  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114d7a0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114d870  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114d940  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114da10  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114dae0  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x14114e190  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x14114e1a0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x14114e1b0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x14114e1c0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x14114e1d0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x14114e1e0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x14114e1f0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x14114e200  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x14114e210  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x14114e3b0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x14114e3c0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x14114e3d0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x14114e3e0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x14114e770  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14114e7a0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14114e7d0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14114e800  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFlee, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
