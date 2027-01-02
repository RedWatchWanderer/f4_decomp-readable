// CombatAreaStandard: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatAreaShape.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class CombatController;

class CombatAreaStandard : public CombatAreaShape
{
public:
    CombatAreaStandard(CombatController *, const BGSWorldLocation &);
    CombatAreaStandard();
    virtual void Update();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    float fBaseRadius;   // 0xd8
};   // 0xe0
