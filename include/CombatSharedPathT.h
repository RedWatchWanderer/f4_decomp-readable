// CombatSharedPathT.h: CombatSharedPathT<PathType>, a combat path (CombatPath or CombatCoveredPath) that looks for a partner who
// goes the same way.
// src: PC_PDB_2019 (the type records: base, members, methods)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "shared/CombatFlagsT.h"
#include "NiPointer.h"
#include "combat/CombatPath.h"

class CombatMovementRequest;
namespace CombatSharedPath { enum FLAGS : unsigned __int64; }

template<class PathType> class CombatSharedPathT : public PathType
{
public:
    CombatSharedPathT(Actor* apActor, CombatFlagsT<__int64> aParameters);
    CombatSharedPathT();
    virtual ~CombatSharedPathT();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> QPartner() const;
    virtual void BuildRequest(CombatFlagsT<__int64> aParameters);
    virtual void Update();
    virtual void Start();
    virtual void Queue();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    static unsigned int GetClassType();

protected:
    CombatPath::STATE QInternalState() const { return eInternalState; }
    void SetStates(CombatPath::STATE aeState, CombatPath::STATE aeInternalState);
    void BeginPath();
    void RetryPath();
    bool StartQueuedPath();
    void UpdateQueuedPath();
    void UpdatePartnerSearch();
    void UpdatePartner();
    void UpdatePath();
    void BuildPartnerPath();
    void ClearCurrentPartner();
    bool QInternalFlag(CombatSharedPath::FLAGS aeFlag) const;
    float QPartnerSearchDistance() const;
    const BSPathingLocation& QDestination() const;

public:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatPath> spMeetPartnerPath;
    NiPointer<CombatPath> spPartnerPath;
    NiPointer<CombatPath> spPartnerFollowPath;
    NiPointer<CombatMovementRequest> spMovementRequest;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator> PartnerArray;
    CombatPath::STATE eInternalState;
    CombatFlagsT<int> InternalFlags;
    AITimer UpdateTimer;
    float fPathLength;
    float fFollowPathLength;
};
