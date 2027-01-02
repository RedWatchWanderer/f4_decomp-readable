// CombatPathBuilderUtilities.h: which builder a pathing request gets, by the goal policy of the request. The templates of the
// namespace CombatPathBuilderUtilities, one definition each.
// src: PC_PDB_2019 (names and parameters of the functions). The records do not say how a request names its policies and a goal policy
// its builder; PoliciesOf, BuilderOf and RepathingGoalOf are names of this project.
#pragma once
#include "f4_common.h"
#include "CombatPathBuilderT.h"
#include "CombatPathingRequestGeneric.h"
#include "NewOverloads.h"
#include "combat/CombatPathBuilderOpen.h"
#include "combat/CombatPathBuilderStandard.h"
#include "combat/CombatPathingGoalPolicyStandard.h"
#include "combat/CombatPathingSearchPolicyStandard.h"

class CombatPathingRequestCovered;
class CombatPathingRequestMultiGoal;
class CombatPathingRequestStandard;
class CombatPathingGoalPolicyCharge;
class CombatPathingGoalPolicyCovered;
class CombatPathingGoalPolicyDistract;
class CombatPathingGoalPolicyFindTargetLocation;
class CombatPathingGoalPolicyFlank;
class CombatPathingGoalPolicyFlankDistant;
class CombatPathingGoalPolicyFollow;
class CombatPathingGoalPolicyMultiGoal;
class CombatPathingGoalPolicyReturnToCombatArea;
class CombatPathingGoalPolicyWithdraw;

namespace CombatPathBuilderUtilities
{
    // The game asks QRebuilding too, with the same result as for a new path.

    // the policies of a request
    template<class RequestType> struct PoliciesOf;
    template<class GoalPolicy, class SearchPolicy> struct PoliciesOf<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy>> { typedef GoalPolicy GoalType; typedef SearchPolicy SearchType; };
    template<class RequestType> struct PoliciesOf<const RequestType> : PoliciesOf<RequestType> {};
    template<> struct PoliciesOf<CombatPathingRequestCovered> { typedef CombatPathingGoalPolicyCovered GoalType; typedef CombatPathingSearchPolicyStandard SearchType; };
    template<> struct PoliciesOf<CombatPathingRequestMultiGoal> { typedef CombatPathingGoalPolicyMultiGoal GoalType; typedef CombatPathingSearchPolicyStandard SearchType; };
    template<> struct PoliciesOf<CombatPathingRequestStandard> { typedef CombatPathingGoalPolicyStandard GoalType; typedef CombatPathingSearchPolicyStandard SearchType; };

    // the builder of a goal policy
    template<class GoalType> struct BuilderOf { typedef CombatPathBuilderOpen Type; };
    template<> struct BuilderOf<CombatPathingGoalPolicyStandard> { typedef CombatPathBuilderStandard Type; };
    template<> struct BuilderOf<CombatPathingGoalPolicyCharge> { typedef CombatPathBuilderStandard Type; };
    template<> struct BuilderOf<CombatPathingGoalPolicyFindTargetLocation> { typedef CombatPathBuilderStandard Type; };
    template<> struct BuilderOf<CombatPathingGoalPolicyFlank> { typedef CombatPathBuilderStandard Type; };
    template<> struct BuilderOf<CombatPathingGoalPolicyFollow> { typedef CombatPathBuilderStandard Type; };

    // the goal policy for building a finished path again: most need only the goal that was found
    template<class GoalType> struct RepathingGoalOf { typedef CombatPathingGoalPolicyStandard Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyCharge> { typedef CombatPathingGoalPolicyCharge Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyDistract> { typedef CombatPathingGoalPolicyDistract Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyFindTargetLocation> { typedef CombatPathingGoalPolicyFindTargetLocation Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyFlank> { typedef CombatPathingGoalPolicyFlank Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyFlankDistant> { typedef CombatPathingGoalPolicyFlankDistant Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyFollow> { typedef CombatPathingGoalPolicyFollow Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyReturnToCombatArea> { typedef CombatPathingGoalPolicyReturnToCombatArea Type; };
    template<> struct RepathingGoalOf<CombatPathingGoalPolicyWithdraw> { typedef CombatPathingGoalPolicyWithdraw Type; };

    template<class GoalType> unsigned int GetBuilderType() { return BuilderOf<GoalType>::Type::GetClassType(); }
    template<class RequestType> unsigned int GetBuilderType(RequestType* apRequest)
    {
        typedef typename PoliciesOf<RequestType>::GoalType GoalType;
        if (apRequest->QRepathing())
            return GetBuilderType<typename RepathingGoalOf<GoalType>::Type>();
        if (apRequest->QRebuilding())
            return GetBuilderType<GoalType>();
        return GetBuilderType<GoalType>();
    }

    template<class RequestType, class GoalType, class SearchType>
    CombatPathBuilder* CreateBuilder(RequestType* apRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution)
    {
        return new CombatPathBuilderT<typename BuilderOf<GoalType>::Type, GoalType, SearchType>(BSTSmartPointer<RequestType, BSTSmartPointerIntrusiveRefCount>(apRequest), arspSolution);
    }
    template<class RequestType>
    CombatPathBuilder* CreateBuilder(RequestType* apRequest, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& arspSolution)
    {
        typedef typename PoliciesOf<RequestType>::GoalType GoalType;
        typedef typename PoliciesOf<RequestType>::SearchType SearchType;
        if (apRequest->QRepathing())
            return CreateBuilder<RequestType, typename RepathingGoalOf<GoalType>::Type, SearchType>(apRequest, arspSolution);
        if (apRequest->QRebuilding())
            return CreateBuilder<RequestType, GoalType, SearchType>(apRequest, arspSolution);
        return CreateBuilder<RequestType, GoalType, SearchType>(apRequest, arspSolution);
    }
}
