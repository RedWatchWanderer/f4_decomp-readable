// Functions of game/ai/combat/CombatBehaviorMisc in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathingGoalPolicyFindValidLocation.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "CombatPathingRequestGeneric.h"
#include "combat/CombatPathingGoalPolicyReturnToCombatArea.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/BSPathingRequest.h"
#include "CombatPathRequest.h"

// @f4 0x14117c4b0  game/ai/combat/combatpathingrequestgeneric.inl:50
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder*);

// @f4 0x14117c4c0  game/ai/combat/combatpathingrequestgeneric.inl:50
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::FinishedBuilding(CombatPathBuilder*);

// @f4 0x14117c960  game/ai/combat/CombatPath.h:488
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x14117ca40  game/ai/combat/CombatPath.h:488
template unsigned int CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x14117cb20  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x14117cbb0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x14117cc40  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x14117ccd0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x14117cd60  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x14117ce10  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x14117cec0  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetClassType();

// @f4 0x14117cf70  game/ai/combat/CombatPath.h:260
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetClassType();

// @f4 0x14117d020  game/ai/combat/combatpathingrequestgeneric.h:72
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x14117d130  game/ai/combat/combatpathingrequestgeneric.h:72
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::GetClassType();

// @f4 0x14117ed50  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14117ed60  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x14117ed70  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14117ed80  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x14117ed90  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14117eda0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x14117edb0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetObjectType() const;

// @f4 0x14117edc0  game/ai/combat/CombatPath.h:259
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetObjectType() const;

// @f4 0x14117edf0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14117ee60  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x14117eed0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14117ef40  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x14117efb0  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14117f020  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x14117f090  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathDestination(unsigned int);

// @f4 0x14117f100  game/ai/combat/CombatPath.inl:45
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathDestination(unsigned int);

// @f4 0x14117f170  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14117f1b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x14117f1f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14117f230  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x14117f270  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14117f2b0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x14117f2f0  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathRequest(unsigned int);

// @f4 0x14117f330  game/ai/combat/CombatPath.inl:36
template void* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathRequest(unsigned int);

// @f4 0x14117f370  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14117f380  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14117f390  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14117f3a0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14117f3b0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14117f3f0  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14117f430  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathType() const;

// @f4 0x14117f470  game/ai/combat/CombatPath.h:262
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathType() const;

// @f4 0x14117f4d0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14117f4e0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14117f4f0  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14117f500  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14117f510  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14117f520  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14117f530  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetPathingRequest() const;

// @f4 0x14117f540  game/ai/combat/CombatPath.h:275
template BSPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetPathingRequest() const;

// @f4 0x14117f550  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x14117f560  game/ai/combat/CombatPath.h:293
template CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>* CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>>::GetRequest() const;

// @f4 0x14117f570  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14117f580  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14117f590  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14117f5a0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14117f5b0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14117f5c0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14117f5d0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequest() const;

// @f4 0x14117f5e0  game/ai/combat/CombatPath.h:274
template CombatPathingRequest* CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequest() const;

// @f4 0x14117f5f0  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14117f600  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14117f610  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14117f620  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14117f630  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14117f640  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14117f650  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::GetRequestType() const;

// @f4 0x14117f660  game/ai/combat/CombatPath.h:263
template unsigned int CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::GetRequestType() const;

// @f4 0x14117fb10  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x14117fb20  game/ai/combat/combatpathingrequestgeneric.h:71
template unsigned int CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::GetType() const;

// @f4 0x141180aa0  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141180b00  game/ai/combat/CombatPath.inl:207
template void CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141180b70  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141180d10  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141180e80  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181020  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181190  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181320  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181490  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181620  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181790  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1411817f0  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141181950  game/ai/combat/combatpathingrequestgeneric.h:67
template CombatPathingGoalPolicyFindValidLocation& CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x141181960  game/ai/combat/combatpathingrequestgeneric.h:67
template CombatPathingGoalPolicyReturnToCombatArea& CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::QGoalPolicy();

// @f4 0x1411819d0  game/ai/combat/combatpathingrequestgeneric.h:68
template CombatPathingSearchPolicyStandard& CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::QSearchPolicy();

// @f4 0x1411819e0  game/ai/combat/combatpathingrequestgeneric.h:68
template CombatPathingSearchPolicyStandard& CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::QSearchPolicy();

// @f4 0x141181a60  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x141181ab0  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x141181b00  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141181b60  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141181bc0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141181c20  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141181c80  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141181ce0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141181d40  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141181da0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141182090  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411820f0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141182150  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141182270  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1411826a0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141182770  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141182840  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141182910  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141182950  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141183c40  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141183c50  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141183c60  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141183c70  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141183c80  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141183c90  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141183ca0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141183cb0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141183cc0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x141183cd0  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x141183ce0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141183cf0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141183d00  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141183d10  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141183d20  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141183d30  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141183d40  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::SetupRequest();

// @f4 0x141183d50  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141184050  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141184060  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141184070  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x141184080  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141184090  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411840a0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x1411840b0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::StartRequest();

// @f4 0x1411840c0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141184320  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141184350  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x141184380  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x1411843b0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x1411843e0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141184410  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x141184440  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x141184470  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard>, CombatPathDestinationLocation>::UpdateDestination();
