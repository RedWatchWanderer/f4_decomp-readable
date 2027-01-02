// CombatPathBuilderStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSCRC32.h"
#include "BSPathingLocation.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatRayCastPath.h"
#include "NiPoint3.h"

class BSPathingLocation;
class BSPathingSolution;
class CombatPathingRequest;
class NiPoint3;

class CombatPathBuilderStandard : public CombatPathBuilder
{
public:
    enum STAGE
    {
        BUILD_HIGH_LEVEL_PATH,
        BUILD_STRAIGHT_RAYCAST_PATH,
        VALIDATE_START_AND_GOAL,
        BUILD_STRAIGHT_PATH,
        BUILD_DETAILED_PATH,
        CONSTRUCT_DETAILED_PATH,
        STAGE_COUNT,
    };

    CombatPathBuilderStandard(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    const BSPathingLocation &QGoalLocation();
    virtual float GetGoalRadius() const;
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = BSCRC32::CRC("CombatPathBuilderStandard");
        return uiclassType;
    }
protected:
    virtual void BuildPathStep();
    virtual void FinishPath();
    void BuildHighLevelPath();
    void BuildStraightRaycastPath();
    void ValidateStartAndGoal();
    void BuildStraightPath();
    void BuildDetailedPath();
    void ConstructDetailedPath();
    bool CheckGoalRadius(const NiPoint3 &) const;

public:
    BSPathingLocation GoalLocation;   // 0x80
    NiPoint3 GoalRadiusLocation;   // 0xb0
    float fGoalRadiusOverride;   // 0xbc
    CombatRayCastPath RayCastPathArray[2];   // 0xc0
};   // 0x1d0
