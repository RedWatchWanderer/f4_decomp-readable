// CombatArea: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "combat/CombatObject.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSPathingLocation;
class CombatController;
class CombatPathingRequest;
class NiPoint3;
class TESForm;

class CombatArea : public CombatObject
{
public:
    enum PRIORITY
    {
        NONE,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };

    CombatArea(CombatController *);
    CombatArea();
    virtual ~CombatArea();
    virtual bool CheckLocation(const NiPoint3 &, float) const = 0;
    virtual bool CheckLocation(const BGSWorldLocation &, float) const = 0;
    virtual bool CheckLocation(const BSPathingLocation &, float) const = 0;
    virtual bool CheckStraightLine(const NiPoint3 &, NiPoint3 &) const = 0;
    virtual BGSWorldLocation GetWorldLocation() const = 0;
    virtual void SetupPathingRequest(CombatPathingRequest *) const = 0;
    virtual float CalculateDistance(const NiPoint3 &) const = 0;
    void ForceTriggerUpdate();
    bool CheckShouldUpdate() const;
    virtual void Update();
    void SetPriority(PRIORITY);
    PRIORITY QPriority() const;
    void SetEnabled(bool);
    bool QEnabled() const;
    bool QActive() const;
    void SetOwner(TESForm *);
    TESForm *QOwner() const;
    void SetCombatController(CombatController *);
    virtual void ClearCombatController();
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
    static unsigned short GetShapeID();

    CombatController *pCombatController;   // 0x10
    TESForm *pOwner;   // 0x18
    AITimer UpdateTimer;   // 0x20
    PRIORITY ePriority;   // 0x28
    bool bEnabled;   // 0x2c
    bool bActive;   // 0x2d
};   // 0x30
