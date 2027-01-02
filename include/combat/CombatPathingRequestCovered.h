// CombatPathingRequestCovered: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "BSTSmartPointer.h"
#include "combat/CombatCoveredPathParameters.h"
#include "combat/CombatPathingRequest.h"
#include "NiPointer.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingRequest;
class BSPathingSolution;
class CombatCoverSearch;
class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequestCovered : public CombatPathingRequest
{
public:
    CombatPathingRequestCovered();
    virtual CombatPathBuilder *CreateBuilder(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual bool SetupSearch(CombatNavmeshSearch *);
    virtual void FinishedSearch(CombatNavmeshSearch *);
    virtual void FinishedBuilding(CombatPathBuilder *);
    void SetData(CombatCoverSearch *, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, const CombatCoveredPathParameters &);
    const NiPointer<CombatCoverSearch> &QCoverSearch() const;
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &QPath() const;
    const CombatCoveredPathParameters &QParameters() const;
    void SetPathNode(unsigned int);
    unsigned int QPathNode() const;
    virtual void CopyTo(BSPathingRequest *) const;
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    virtual unsigned int GetType() const;
    static unsigned int GetClassType();

    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x168
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;   // 0x170
    CombatCoveredPathParameters Parameters;   // 0x178
    unsigned int uiPathNode;   // 0x188
};   // 0x190
