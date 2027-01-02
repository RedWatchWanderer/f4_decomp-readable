// CombatTargetLocationSearchResult: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObject.h"
#include "NiPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatTargetLocation;
class CombatTargetLocationSearch;

class CombatTargetLocationSearchResult : public CombatObject
{
public:
    CombatTargetLocationSearchResult(CombatTargetLocationSearch *);
    CombatTargetLocationSearchResult();
    virtual ~CombatTargetLocationSearchResult();
    bool GetResult(NiPointer<CombatTargetLocation> &);
    void SetResult(const NiPointer<CombatTargetLocation> &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x10
    NiPointer<CombatTargetLocation> spTargetLocation;   // 0x18
};   // 0x20
