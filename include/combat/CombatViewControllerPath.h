// CombatViewControllerPath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "combat/CombatViewController.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class CombatPathStateChangeEvent;

class CombatViewControllerPath : public CombatViewController
{
public:
    CombatViewControllerPath(CombatController *, CombatViewController::PRIORITY);
    CombatViewControllerPath();
    virtual ~CombatViewControllerPath();
    virtual void Update();
    virtual void ClearCombatController();
    void ProcessEvent(const CombatPathStateChangeEvent &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    AITimer Timer;   // 0x30
};   // 0x38
