// DiveBombPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "combat/CombatPathController.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPath;

class DiveBombPathController : public CombatPathController
{
public:
    DiveBombPathController(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>);
    DiveBombPathController();
    virtual void Update(CombatPath *);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> hTarget;   // 0x18
};   // 0x20
