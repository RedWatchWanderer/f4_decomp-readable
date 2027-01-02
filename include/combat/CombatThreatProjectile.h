// CombatThreatProjectile: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatThreat.h"

class CombatThreatData;
class TESObjectREFR;

class CombatThreatProjectile : public CombatThreat
{
public:
    virtual void Initialize(const CombatThreatData &);
    virtual void CalculateCachedLinearVelocity(TESObjectREFR *) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x70
