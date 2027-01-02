// CombatCoverSearchResult: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObject.h"
#include "NiPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatCoverLocation;
class CombatCoverSearch;

class CombatCoverSearchResult : public CombatObject
{
public:
    CombatCoverSearchResult(CombatCoverSearch *);
    CombatCoverSearchResult();
    virtual ~CombatCoverSearchResult();
    bool GetResult(NiPointer<CombatCoverLocation> &);
    void SetResult(const NiPointer<CombatCoverLocation> &);
    void ClearResult();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x18
};   // 0x20
