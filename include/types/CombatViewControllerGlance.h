// CombatViewControllerGlance: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "shared/CombatViewController.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatController;
class NiPoint3;
class TESObjectREFR;

class CombatViewControllerGlance : public CombatViewController
{
public:
    CombatViewControllerGlance(CombatController *, CombatViewController::PRIORITY, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>, float, float);
    CombatViewControllerGlance(CombatController *, CombatViewController::PRIORITY, const NiPoint3 &, float, float);
    CombatViewControllerGlance();
    virtual void Update();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    void UpdateViewLocation();

public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> hRef;   // 0x30
    AITimer Timer;   // 0x34
};   // 0x40
