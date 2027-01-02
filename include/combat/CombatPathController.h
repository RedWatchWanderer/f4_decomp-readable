// CombatPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObject.h"
#include "NiPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;

class CombatPathController : public CombatObject
{
public:
    virtual void Init(CombatPath *);
    virtual void Start(CombatPath *);
    virtual void Update(CombatPath *) = 0;
    virtual void Finish(CombatPath *);
    virtual void Fail(CombatPath *);
    virtual void Shutdown(CombatPath *);
    CombatPathController *QNextController() const;
    void SetNextController(CombatPathController *);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatPathController> spNextController;   // 0x10
};   // 0x18
