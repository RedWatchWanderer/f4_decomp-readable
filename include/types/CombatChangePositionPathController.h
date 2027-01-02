// CombatChangePositionPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "shared/CombatPathController.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;

class CombatChangePositionPathController : public CombatPathController
{
public:
    CombatChangePositionPathController(unsigned int);
    virtual void Update(CombatPath *);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    unsigned int uiDirection;   // 0x18
};   // 0x20
