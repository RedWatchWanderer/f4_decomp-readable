// CombatThreat: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/CombatObject.h"

class CombatThreatData;
class NiPoint3;
class TESObjectREFR;

class CombatThreat : public CombatObject
{
public:
    virtual ~CombatThreat();
    virtual void Initialize(const CombatThreatData &);
    virtual bool CheckValid(TESObjectREFR *) const;
    virtual bool CheckExpired();
    virtual bool CheckDetection(const NiPoint3 &, float) const;
    virtual void CalculateLocationData(const TESObjectREFR *);
    virtual void CalculateCachedLinearVelocity(TESObjectREFR *) const;
};
