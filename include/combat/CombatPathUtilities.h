// CombatPathUtilities: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatPath.h"
#include "shared/CombatFlagsT.h"
#include "enums/LANDING_TYPE.h"
#include "shared/BSTTuple.h"

class Actor;
class BGSWorldLocation;
class BSPathingAvoidNode;
class BSPathingGoal;
class BSPathingLocation;
class BSPathingSolution;
class BSPathingStart;
class CombatPathingSolution;
class NiPoint3;
class TESObjectREFR;
template<class T0> class BSScrapArray;

class CombatPathUtilities
{
public:
    static CombatPath *CreatePath(Actor *, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> &, BSScrapArray<float> &, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, const BSScrapArray<BSTTuple<BGSWorldLocation, float>> &, BSScrapArray<float> &, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, const BSScrapArray<BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float>> &, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, const BSScrapArray<BSTTuple<BGSWorldLocation, float>> &, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, Actor *, float, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, TESObjectREFR *, float, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, const BSPathingLocation &, float, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, const BGSWorldLocation &, float, CombatFlagsT<__int64>);
    static CombatPath *CreatePath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
    static CombatPath *CreateFollowPath(Actor *, Actor *, float, CombatFlagsT<__int64>);
    static CombatPath *CreateStraightPath(Actor *, const NiPoint3 &, float, CombatFlagsT<__int64>);
    static CombatPath *CreateRotatePath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
    static CombatPath *CreateAnimatedPath(Actor *, const NiPoint3 &, CombatFlagsT<__int64>);
    static CombatPath *CreateOrbitPath(Actor *, const BGSWorldLocation &, float, CombatFlagsT<__int64>);
    static CombatPath *CreateLandingPath(Actor *, const BGSWorldLocation &, float, float, LANDING_TYPE, CombatFlagsT<__int64>);
    static CombatPath *CreateLandingPath(Actor *, TESObjectREFR *, LANDING_TYPE, CombatFlagsT<__int64>);
    static CombatPath *CreateHoverPath(Actor *, const BSScrapArray<BSPathingGoal> &, CombatFlagsT<__int64>);
    static CombatPath *CreateFlyingAttackPath(Actor *, TESObjectREFR *, CombatFlagsT<__int64>);
    static BSPathingSolution *BuildStraightPath(const BSPathingLocation &, const BSPathingLocation &);
    static BSPathingSolution *BuildStraightPath(Actor *, const NiPoint3 &);
    static bool CalculateAlternatePathStartLocations(Actor *, BSScrapArray<BSPathingStart> &);
    static void StartFollowingPath(Actor *, CombatPath *);
    static unsigned int GetStartIndex(const CombatPath *);
    static unsigned int GetGoalIndex(const CombatPath *);
    static CombatPath *GetChildPath(const CombatPath *);
    static CombatPath::SPEED GetCurrentSpeed(Actor *);
    static CombatPath::SPEED GetDesiredSpeed(Actor *);
    static CombatPath::SPEED GetSpeed(float);
    static BSPathingAvoidNode CreateActorAvoidNode(const Actor &, float);
    static float CalculateFollowDistance(const Actor &, const Actor &, float);
    static bool GetCurrentPath(Actor &, CombatPathingSolution &);
    static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float, NiPoint3 &);
    static bool CheckLocationNearPath(const CombatPathingSolution &, BSPathingLocation &, float);
    static bool CheckLocationNearPath(const CombatPathingSolution &, const BSPathingLocation &, float, NiPoint3 &);
    static bool CheckLocationNearPath(const CombatPathingSolution &, const BSPathingLocation &, float);
protected:
    static bool CheckUseCoveredPath(Actor *, CombatFlagsT<__int64>);
    static bool CheckUseSharedPath(Actor *, CombatFlagsT<__int64>);
    // the templates, which the type record does not have: parameters and local names from the functions of the game
    template<class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
    template<class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const RequestType& arRequest, CombatFlagsT<__int64> aParameters);
    template<class RequestType, class DestinationType>
    static CombatPath* CreateCombatPath(Actor* apActor, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
    template<class RequestType, class DestinationType>
    static CombatPath* CreateCustomPath(Actor* apActor, const RequestType& arRequest, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
public:
    template<class GoalType, class SearchType, class DestinationType>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalType& arGoalPolicy, const SearchType& arSearchPolicy, const DestinationType& arDestination, CombatFlagsT<__int64> aParameters);
    template<class GoalType, class SearchType>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalType& arGoalPolicy, const SearchType& arSearchPolicy, CombatFlagsT<__int64> aParameters);
    template<class GoalType>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalType& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};   // 0x1
