// CombatArea: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/CombatObject.h"

class BGSLoadGameBuffer;
class BGSWorldLocation;
class BSPathingLocation;
class CombatPathingRequest;
class NiPoint3;

class CombatArea : public CombatObject
{
public:
    // src: PC_PDB_2019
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

    virtual ~CombatArea();
    virtual bool CheckLocation(const NiPoint3 &, float) const;
    virtual bool CheckLocation(const BGSWorldLocation &, float) const;
    virtual bool CheckLocation(const BSPathingLocation &, float) const;
    virtual bool CheckStraightLine(const NiPoint3 &, NiPoint3 &) const;
    virtual BGSWorldLocation GetWorldLocation() const;
    virtual void SetupPathingRequest(CombatPathingRequest *) const;
    virtual float CalculateDistance(const NiPoint3 &) const;
    virtual void Update();
    virtual void ClearCombatController();
    virtual void FinishLoadGame(BGSLoadGameBuffer *);
};
