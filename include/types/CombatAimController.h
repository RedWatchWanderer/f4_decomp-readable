// CombatAimController: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "shared/CombatAimControllerBase.h"

class ActorStance;
class BGSLoadGameBuffer;
class NiPoint3;
class TESObjectREFR;

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatAimController();
    // src: PC_PDB_2019
    enum PRIORITY
    {
        NONE,
        VERY_LOW,
        LOW,
        MEDIUM,
        HIGH,
        VERY_HIGH,
        CRITICAL,
        PRIORITY_COUNT,
    };

    virtual ~CombatAimController();
    virtual bool CheckAim(float);
    virtual bool CheckAim(const NiPoint3 &);
    virtual bool CheckAim(const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &);
    virtual bool CheckAim(const ActorStance &, const NiPoint3 &, TESObjectREFR &);
    virtual bool CheckExactAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &, const NiPoint3 &);
    virtual const NiPoint3 &GetTargetLocation() const;
    virtual void Update();
    virtual void ClearCombatController();
    virtual CombatAimController *Clone() const;
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
};
