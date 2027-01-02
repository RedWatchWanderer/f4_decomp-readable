// CombatRange: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatRange
{
public:
    CombatRange(const CombatRange &, float);
    CombatRange(float, const CombatRange &);
    CombatRange(const CombatRange &, float, float);
    CombatRange(float, float);
    float QMinRange() const;
    float QMaxRange() const;
    float QMidRange() const;
    float QSize() const;
    void SetMinRange(float);
    void SetMaxRange(float);
    void SetRanges(float, float);
    void LimitRange(float);
    void ExtendMinRange(float);
    void ExtendMaxRange(float);
    bool CheckDistance(float) const;
    bool CheckDistanceSquared(float) const;
    bool CheckInside(const CombatRange &) const;
    bool CheckContains(const CombatRange &) const;
    float ClampDistance(float) const;
    float CalculateRange(float) const;
    float CalculateRangePercent(float) const;
    float CalculateDistanceFromRange(float) const;
    float CalculateDistanceFromRangeSquared(float) const;
    float CalculateDistanceDirection(float) const;
    float CalculateDistanceSquaredDirection(float) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    float fMinRange;   // 0x0
    float fMaxRange;   // 0x4
};   // 0x8
