// CombatAreaShape: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatArea.h"
#include "combat/CombatMathUtilities.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSPathingLocation;
class CombatController;
class CombatPathingRequest;
class NiPoint3;
class TESForm;

class CombatAreaShape : public CombatArea
{
public:
    CombatAreaShape(CombatController *, TESForm *, const CombatMathUtilities::GenericShape &);
    CombatAreaShape();
    const CombatMathUtilities::GenericShape &QShape() const;
    TESForm *QSpace() const;
    virtual bool CheckLocation(const NiPoint3 &, float) const;
    virtual bool CheckLocation(const BGSWorldLocation &, float) const;
    virtual bool CheckLocation(const BSPathingLocation &, float) const;
    virtual bool CheckStraightLine(const NiPoint3 &, NiPoint3 &) const;
    virtual BGSWorldLocation GetWorldLocation() const;
    virtual void SetupPathingRequest(CombatPathingRequest *) const;
    virtual float CalculateDistance(const NiPoint3 &) const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType();
protected:
    void SetShape(const CombatMathUtilities::GenericShape &);
    void SetShapeLocation(const NiPoint3 &);

public:
    CombatMathUtilities::GenericShape Shape;   // 0x30
    TESForm *pSpace;   // 0xd0
};   // 0xd8
