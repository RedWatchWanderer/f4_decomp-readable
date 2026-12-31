#pragma once
#include "f4_common.h"

class BSFixedString;
struct MovementData;
class IMovementPlayerControlsFilter { public:     virtual ~IMovementPlayerControlsFilter();
    virtual void FilterControllerOutput(const MovementData &, MovementData &, float) const;
    virtual bool ShouldPlayLargeDeltas() const;
    virtual bool IsInCombatStance() const;
    virtual bool DampenRotationInput() const;
    virtual bool DampenInput(float &, float &) const;
    virtual bool IsInThirdPerson() const;
    virtual void FilterDampenedOutput(const MovementData &, MovementData &) const;
    virtual bool ForceWalkBeforeRun() const;
    virtual float GetNormalizedAngleAccelerationMultiplier() const;


public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const BSFixedString &QClassType();
};
