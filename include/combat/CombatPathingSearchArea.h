// CombatPathingSearchArea.h: the shapes that a combat path may use and those that it prefers
// src: PC_PDB_2019 (the type record: bases, members, virtual functions)
#pragma once
#include "f4_common.h"
#include "enums/BSContainer.h"
#include "combat/CombatMathUtilities.h"
#include "combat/CombatObject.h"

class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection
{
public:
    CombatPathingSearchArea(const CombatMathUtilities::GenericShape& arShape);
    CombatPathingSearchArea();
    bool CheckLocation(const NiPoint3& arLocation, float afRadius) const
    {
        CombatMathUtilities::Sphere sphere(arLocation, afRadius);
        return ForEachShape([&sphere](const CombatMathUtilities::GenericShape& arShape) -> BSContainer::ForEachResult {
            return arShape.QFlag(0x80) || CombatMathUtilities::CheckIntersection(arShape, sphere) != arShape.QFlag(CombatMathUtilities::Shape::NEGATIVE) ? BSContainer::Continue : BSContainer::Stop;
        }) == BSContainer::Continue;
    }
    // the shapes with the flag 0x80 are the preferred ones
    bool CheckPreferredLocation(const NiPoint3& arLocation, float afRadius) const
    {
        CombatMathUtilities::Sphere sphere(arLocation, afRadius);
        return ForEachShape([&sphere](const CombatMathUtilities::GenericShape& arShape) -> BSContainer::ForEachResult {
            if (arShape.QFlag(0x80) && CombatMathUtilities::CheckIntersection(arShape, sphere) != arShape.QFlag(CombatMathUtilities::Shape::NEGATIVE))
                return BSContainer::Stop;
            return BSContainer::Continue;
        }) == BSContainer::Stop;
    }
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
};   // 0x160
