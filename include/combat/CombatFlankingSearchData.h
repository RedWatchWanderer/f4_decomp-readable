// CombatFlankingSearchData: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatObject.h"
#include "NiPoint3.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class NiPoint3;

class CombatFlankingSearchData : public CombatObject
{
public:
    CombatFlankingSearchData(float, float);
    CombatFlankingSearchData();
    void Setup(const NiPoint3 &, const NiPoint3 &);
    const NiPoint3 &QStartLocation() const;
    const NiPoint3 &QGoalLocation() const;
    const NiPoint3 &QStartDirection() const;
    float QStartAngle() const;
    float QGoalAngle() const;
    float QStartDistance() const;
    float QFlankDistance() const;
    float QRange() const;
    unsigned int QDirection() const;
    void SetDirection(unsigned int);
    float QCurrentAngle() const;
    void SetCurrentAngle(float);
    void SetGoalAngle(float);
    const NiPoint3 &QChosenLocation() const;
    void SetChosenLocation(const NiPoint3 &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();

    NiPoint3 StartLocation;   // 0x10
    NiPoint3 GoalLocation;   // 0x1c
    NiPoint3 StartDirection;   // 0x28
    NiPoint3 ChosenLocation;   // 0x34
    float fStartAngle;   // 0x40
    float fGoalAngle;   // 0x44
    float fCurrentAngle;   // 0x48
    float fStartDistance;   // 0x4c
    float fFlankDistance;   // 0x50
    float fRange;   // 0x54
    unsigned int uiDirection;   // 0x58
};   // 0x60
