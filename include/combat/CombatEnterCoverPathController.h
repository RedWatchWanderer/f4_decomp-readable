// CombatEnterCoverPathController: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathController.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatAimController;
class CombatCoverLocation;
class CombatPath;
class CombatPathingTweener;

class CombatEnterCoverPathController : public CombatPathController
{
public:
    CombatEnterCoverPathController(CombatCoverLocation *, float, float, float, float);
    CombatEnterCoverPathController();
    virtual void Start(CombatPath *);
    virtual void Update(CombatPath *);
    virtual void Finish(CombatPath *);
    virtual void Fail(CombatPath *);
    void SetDisableAimController(CombatAimController *);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    bool EnterCoverLocation(Actor *, CombatPath *);
    bool HasEnteredCover() const;

public:
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x18
    NiPointer<CombatAimController> spDisableAimController;   // 0x20
    NiPointer<CombatPathingTweener> spTweener;   // 0x28
    float fEnterCoverDistance;   // 0x30
    float fEnterCoverTweenTime;   // 0x34
    float fCoverSprintDistanceMin;   // 0x38
    float fCoverSprintDistanceMax;   // 0x3c
};   // 0x40
