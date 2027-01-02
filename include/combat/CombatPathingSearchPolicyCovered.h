// CombatPathingSearchPolicyCovered: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "combat/CombatPathingSearchPolicyStandard.h"
#include "NiPoint3.h"

struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyCovered();
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;
    void SetData(const NiPoint3 &, const NiPoint3 &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = GenerateClassType("CombatPathingSearchPolicyCovered");
        return uiclassType;
    }

    NiPoint3 Start;   // 0x18
    float fDirection;   // 0x24
};   // 0x28
