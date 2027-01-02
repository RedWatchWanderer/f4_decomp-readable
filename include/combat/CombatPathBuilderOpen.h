// CombatPathBuilderOpen: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSCRC32.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathBuilder.h"
#include "combat/CombatRayCastPath.h"
#include "NiPoint3.h"

class BSPathingSolution;
class CombatPathingRequest;

class CombatPathBuilderOpen : public CombatPathBuilder
{
public:
    enum STAGE
    {
        VALIDATE_START,
        BUILD_DETAILED_PATH,
        CONSTRUCT_DETAILED_PATH,
        STAGE_COUNT,
    };

    CombatPathBuilderOpen(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = BSCRC32::CRC("CombatPathBuilderOpen");
        return uiclassType;
    }
protected:
    virtual void BuildPathStep();
    void ValidateStart();
    void BuildDetailedPath();
    void ConstructDetailedPath();

public:
    CombatRayCastPath RayCastPath;   // 0x80
    NiPoint3 Destination;   // 0x108
};   // 0x118
