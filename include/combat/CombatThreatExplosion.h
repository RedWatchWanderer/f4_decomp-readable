// CombatThreatExplosion: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatThreat.h"

class NiPoint3;

class CombatThreatExplosion : public CombatThreat
{
public:
    virtual bool CheckExpired();
    virtual bool CheckDetection(const NiPoint3 &, float) const;
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
};   // 0x70
