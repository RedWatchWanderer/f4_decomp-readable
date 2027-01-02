// CombatPathRequestCovered: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "combat/CombatCoveredPathParameters.h"
#include "combat/CombatObjectBase.h"
#include "combat/CombatPathingRequestCovered.h"
#include "CombatPathRequest.h"
#include "NiPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingSolution;
class CombatCoverSearch;
class CombatPath;

class CombatPathRequestCovered : public CombatPathRequest<CombatPathingRequestCovered>
{
public:
    CombatPathRequestCovered(CombatCoverSearch *, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, const CombatCoveredPathParameters &);
    CombatPathRequestCovered();
    void SetupRequest(CombatPath *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    static const char *GetRequestType() { return "CombatPathRequestCovered"; }
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType(GetRequestType());
        return uiclassType;
    }

    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x8
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;   // 0x10
    CombatCoveredPathParameters Parameters;   // 0x18
};   // 0x28
