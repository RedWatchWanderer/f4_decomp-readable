#pragma once
#include "f4_common.h"

class BGSSaveGameBuffer;
class CombatRange {
public:
  float fMinRange, fMaxRange;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QMaxRange() const;
    bool CheckDistanceSquared(float) const;
    float ClampDistance(float) const;
    void SaveGame(BGSSaveGameBuffer *) const;
};
