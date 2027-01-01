// Functions of game/ai/combat/CombatPathUtilities in the original source (src: PDB 1.10.155).
#define BGSSAVELOADGAMEBUFFER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include "combat/CombatPathRequestFlyingAttack.h"
#include "combat/CombatPathDestinationNone.h"
#include "CombatSharedPathT.h"
#include "CombatPathT.h"
#include "combat/CombatPathRequestHover.h"
#include "combat/CombatPathRequestLanding.h"
#include "combat/CombatPathDestinationLocation.h"
#include "combat/CombatPathRequestMultiGoal.h"
#include "combat/CombatPathDestinationLocations.h"
#include "combat/CombatPathDestinationRefs.h"
#include "combat/CombatPathRequestOrbit.h"
#include "combat/CombatPathRequestRotatePath.h"
#include "combat/CombatPathRequestStandard.h"
#include "combat/CombatPathDestinationActor.h"
#include "combat/CombatPathDestinationRef.h"
#include "combat/CombatPathRequestStraightPath.h"
#include "combat/CombatPathRequestWeightedMultiGoal.h"
#include "combat/CombatCoveredPath.h"
#include "combat/CombatPathingGoalPolicyFollow.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "combat/CombatPathDestinationFollowActor.h"
#include "CombatPathRequestGeneric.h"
#include "combat/CombatPathRequestFlight.h"
#include "CombatPathingRequestGeneric.h"
#include "CombatPathRequest.h"
#include "combat/CombatPathingRequestMultiGoal.h"
#include "combat/CombatPathingRequestStandard.h"

// @f4 0x14122e790  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122e8f0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122ea50  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122ebc0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122ed30  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122eea0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f010  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f180  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f2f0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f460  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f5d0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f740  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122f8b0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122fa20  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122fba0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122fd10  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122fe80  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x14122fff0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230150  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1412302b0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230420  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230590  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230700  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230870  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1412309e0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230b50  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230cc0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230e30  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141230fa0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231110  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231280  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231400  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231570  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1412316d0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231830  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231990  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231af0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231c50  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231db0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141231f20  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141232080  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1412321e0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141232350  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1412324b0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141232610  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141232770  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x1412328d0  game/ai/combat/CombatPath.inl:73
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141232a40  game/ai/combat/combatpathingrequestgeneric.inl:73
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer*);

// @f4 0x141232b70  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::Queue(CombatPath*);

// @f4 0x141232bc0  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestMultiGoal>::Queue(CombatPath*);

// @f4 0x141232c10  game/ai/combat/CombatPath.inl:112
template bool CombatPathRequest<CombatPathingRequestStandard>::Queue(CombatPath*);

// @f4 0x141232c60  game/ai/combat/CombatPath.inl:151
template bool CombatPathRequestAdapter<PathingRequestFly>::Queue(CombatPath*);

// @f4 0x141232d00  game/ai/combat/CombatPath.inl:151
template bool CombatPathRequestAdapter<PathingRequestFlyAction>::Queue(CombatPath*);

// @f4 0x141232da0  game/ai/combat/CombatPath.inl:151
template bool CombatPathRequestAdapter<PathingRequestFlyHover>::Queue(CombatPath*);

// @f4 0x141232e40  game/ai/combat/CombatPath.inl:151
template bool CombatPathRequestAdapter<PathingRequestFlyLand>::Queue(CombatPath*);

// @f4 0x141232ee0  game/ai/combat/CombatPath.inl:151
template bool CombatPathRequestAdapter<PathingRequestFlyOrbit>::Queue(CombatPath*);

// @f4 0x141232f90  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::QueueRequest();

// @f4 0x141232ff0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233000  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233010  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::QueueRequest();

// @f4 0x141233020  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141233030  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141233040  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233050  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x1412330b0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x141233110  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233120  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233130  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233190  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1412331f0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::QueueRequest();

// @f4 0x141233250  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233260  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x1412332c0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x141233320  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::QueueRequest();

// @f4 0x141233380  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233390  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1412333a0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::QueueRequest();

// @f4 0x1412333b0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::QueueRequest();

// @f4 0x1412333c0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::QueueRequest();

// @f4 0x1412333d0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1412333e0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x141233440  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x1412334a0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1412334b0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1412334c0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233520  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233580  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::QueueRequest();

// @f4 0x1412335e0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x1412335f0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x141233650  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x1412336b0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::QueueRequest();

// @f4 0x141233710  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233720  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233730  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::QueueRequest();

// @f4 0x141233740  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141233750  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141233760  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233770  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x1412337d0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x141233830  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233840  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233850  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::QueueRequest();

// @f4 0x1412338b0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233910  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::QueueRequest();

// @f4 0x141233970  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233980  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x1412339e0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x141233a40  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::QueueRequest();

// @f4 0x141233aa0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233ab0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233ac0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::QueueRequest();

// @f4 0x141233ad0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141233ae0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::QueueRequest();

// @f4 0x141233af0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233b00  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x141233b60  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x141233bc0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233bd0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233be0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::QueueRequest();

// @f4 0x141233c40  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233ca0  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::QueueRequest();

// @f4 0x141233d00  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::QueueRequest();

// @f4 0x141233d10  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::QueueRequest();

// @f4 0x141233d70  game/ai/combat/CombatPath.h:272
template bool CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::QueueRequest();

// @f4 0x141233df0  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141233e50  game/ai/combat/CombatPath.inl:175
template void CombatPathRequest<CombatPathingRequestStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141233eb0  game/ai/combat/CombatPath.inl:196
template void CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141233f40  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412343b0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234480  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234550  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234890  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141234f60  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235040  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235120  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235590  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235660  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235730  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141235a70  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236140  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236220  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236300  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236760  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236830  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236900  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141236c30  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412372f0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412373c0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237490  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237560  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412378d0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412379a0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237a70  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141237d90  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141238410  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412384e0  game/ai/combat/CombatPath.inl:53
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x1412385b0  game/ai/combat/combatpathingrequestgeneric.inl:62
template void CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>::SaveGame(BGSSaveGameBuffer*) const;

// @f4 0x141238ef0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupDestination();

// @f4 0x141238f00  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::SetupDestination();

// @f4 0x141238f10  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141238f20  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::SetupDestination();

// @f4 0x141238f30  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141238f40  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141238f50  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141238f60  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141238f70  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x141238f80  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141238f90  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141238fa0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::SetupDestination();

// @f4 0x141238fb0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141238fc0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::SetupDestination();

// @f4 0x141238fd0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141238fe0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141238ff0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x141239000  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupDestination();

// @f4 0x141239010  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::SetupDestination();

// @f4 0x141239020  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239030  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::SetupDestination();

// @f4 0x141239040  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141239050  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141239060  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239070  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141239080  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x141239090  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412390a0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412390b0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::SetupDestination();

// @f4 0x1412390c0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412390d0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::SetupDestination();

// @f4 0x1412390e0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412390f0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141239100  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x141239110  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupDestination();

// @f4 0x141239120  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::SetupDestination();

// @f4 0x141239130  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239140  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::SetupDestination();

// @f4 0x141239150  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141239160  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141239170  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239180  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141239190  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x1412391a0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412391b0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412391c0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::SetupDestination();

// @f4 0x1412391d0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412391e0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::SetupDestination();

// @f4 0x1412391f0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239200  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141239210  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x141239220  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupDestination();

// @f4 0x141239230  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::SetupDestination();

// @f4 0x141239240  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239250  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::SetupDestination();

// @f4 0x141239260  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141239270  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::SetupDestination();

// @f4 0x141239280  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239290  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x1412392a0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x1412392b0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412392c0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412392d0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::SetupDestination();

// @f4 0x1412392e0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x1412392f0  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::SetupDestination();

// @f4 0x141239300  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupDestination();

// @f4 0x141239310  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupDestination();

// @f4 0x141239320  game/ai/combat/CombatPath.h:269
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupDestination();

// @f4 0x141239330  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>>::SetupRequest(CombatPath*);

// @f4 0x141239340  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestMultiGoal>::SetupRequest(CombatPath*);

// @f4 0x141239350  game/ai/combat/CombatPath.h:302
template void CombatPathRequest<CombatPathingRequestStandard>::SetupRequest(CombatPath*);

// @f4 0x141239360  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupRequest();

// @f4 0x141239370  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::SetupRequest();

// @f4 0x141239380  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239390  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::SetupRequest();

// @f4 0x1412393a0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412393b0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412393c0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1412393d0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x1412393e0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x1412393f0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239400  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239410  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::SetupRequest();

// @f4 0x141239420  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239430  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::SetupRequest();

// @f4 0x141239440  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239450  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x141239460  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239470  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupRequest();

// @f4 0x141239480  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::SetupRequest();

// @f4 0x141239490  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1412394a0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::SetupRequest();

// @f4 0x1412394b0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412394c0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412394d0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1412394e0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x1412394f0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239500  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239510  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239520  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::SetupRequest();

// @f4 0x141239530  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239540  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::SetupRequest();

// @f4 0x141239550  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239560  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x141239570  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239580  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupRequest();

// @f4 0x141239590  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::SetupRequest();

// @f4 0x1412395a0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1412395b0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::SetupRequest();

// @f4 0x1412395c0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412395d0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412395e0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1412395f0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x141239600  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239610  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239620  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239630  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::SetupRequest();

// @f4 0x141239640  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239650  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::SetupRequest();

// @f4 0x141239660  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239670  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x141239680  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239690  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::SetupRequest();

// @f4 0x1412396a0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::SetupRequest();

// @f4 0x1412396b0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x1412396c0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::SetupRequest();

// @f4 0x1412396d0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412396e0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::SetupRequest();

// @f4 0x1412396f0  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239700  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x141239710  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239720  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239730  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239740  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::SetupRequest();

// @f4 0x141239750  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239760  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::SetupRequest();

// @f4 0x141239770  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::SetupRequest();

// @f4 0x141239780  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::SetupRequest();

// @f4 0x141239790  game/ai/combat/CombatPath.h:270
template void CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::SetupRequest();

// @f4 0x141239f80  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::StartRequest();

// @f4 0x141239f90  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::StartRequest();

// @f4 0x141239fa0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141239fb0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::StartRequest();

// @f4 0x141239fc0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::StartRequest();

// @f4 0x141239fd0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::StartRequest();

// @f4 0x141239fe0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::StartRequest();

// @f4 0x141239ff0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a000  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a010  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a020  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a030  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a040  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a050  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a060  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a070  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a080  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a090  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::StartRequest();

// @f4 0x14123a0a0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a0b0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a0c0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a0d0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::StartRequest();

// @f4 0x14123a0e0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::StartRequest();

// @f4 0x14123a0f0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a100  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a110  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a120  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a130  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a140  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a150  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a160  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a170  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a180  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a190  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a1a0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::StartRequest();

// @f4 0x14123a1b0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a1c0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a1d0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlight, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a1e0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::StartRequest();

// @f4 0x14123a1f0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestHover, CombatPathDestinationNone>::StartRequest();

// @f4 0x14123a200  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestLanding, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a210  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a220  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a230  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a240  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a250  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a260  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a270  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStandard, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a280  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a290  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a2a0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a2b0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::StartRequest();

// @f4 0x14123a2c0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a2d0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a2e0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a2f0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::StartRequest();

// @f4 0x14123a300  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::StartRequest();

// @f4 0x14123a310  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestLanding, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a320  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a330  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a340  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestOrbit, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a350  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestRotatePath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a360  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationActor>::StartRequest();

// @f4 0x14123a370  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a380  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestStandard, CombatPathDestinationRef>::StartRequest();

// @f4 0x14123a390  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestStraightPath, CombatPathDestinationLocation>::StartRequest();

// @f4 0x14123a3a0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::StartRequest();

// @f4 0x14123a3b0  game/ai/combat/CombatPath.h:271
template bool CombatPathT<CombatPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::StartRequest();

// @f4 0x14123a460  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::UpdateDestination();

// @f4 0x14123a4b0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123a500  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a530  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlight, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123a580  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123a5b0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123a5e0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a610  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123a640  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123a690  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a6c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a6f0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123a740  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a770  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStandard, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123a7c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a7f0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123a820  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123a870  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard>, CombatPathDestinationFollowActor>::UpdateDestination();

// @f4 0x14123a8c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123a910  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123a940  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlight, CombatPathDestinationRef>::UpdateDestination();

// @f4 0x14123a990  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestFlyingAttack, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123a9c0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestHover, CombatPathDestinationNone>::UpdateDestination();

// @f4 0x14123a9f0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestLanding, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123aa20  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationLocations>::UpdateDestination();

// @f4 0x14123aa50  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestMultiGoal, CombatPathDestinationRefs>::UpdateDestination();

// @f4 0x14123aaa0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestOrbit, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123aad0  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestRotatePath, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123ab00  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationActor>::UpdateDestination();

// @f4 0x14123ab50  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationLocation>::UpdateDestination();

// @f4 0x14123ab80  game/ai/combat/CombatPath.inl:21
template void CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestStandard, CombatPathDestinationRef>::UpdateDestination();
