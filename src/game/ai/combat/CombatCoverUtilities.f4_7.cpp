// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFindCover.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathRequestGeneric.h"
#include "CombatPathT.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingGoalPolicyFindCover.inl"

// @f4 0x14101f4e0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14101f4f0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14101f500  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14101f510  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14101f570  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14101f5e0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14101f650  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14101f6c0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14101f730  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14101f770  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14101f7b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14101f7f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14101f830  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14101f840  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14101f850  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14101f890  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14101f8e0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14101f8f0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14101f900  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14101f910  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14101f920  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x14101f930  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14101f940  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14101f950  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14101f960  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14101f970  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14101f980  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14101f990  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14101f9a0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14101fac0  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x14101fdf0  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1410204f0  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141020920  game/ai/combat/combatpathingrequestgeneric.h:67
template CombatPathingGoalPolicyFindCover& CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x141020b60  game/ai/combat/combatpathingrequestgeneric.h:68
template CombatPathingSearchPolicyStandard& CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::QSearchPolicy();

// @f4 0x141020c40  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x141020c90  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141020cf0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141020d50  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141020db0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141020fb0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1410210a0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141021170  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141021240  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141021310  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1410213e0  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141021e20  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141021e30  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141021e40  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141021e50  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141021e60  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x141021e70  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141021e80  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141021e90  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141021ea0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141022060  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141022070  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141022080  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141022090  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141022200  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141022230  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141022260  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141022290  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();
