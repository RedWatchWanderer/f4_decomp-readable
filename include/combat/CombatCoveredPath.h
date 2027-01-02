// CombatCoveredPath: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPath.h"
#include "shared/CombatFlagsT.h"
#include "NiPointer.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSPathingLocation;
class BSPathingSolution;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;
class NiPoint3;

class CombatCoveredPath : public CombatPath
{
public:
    enum FLAGS
    {
        DISABLE = 0x400,
        INVESTIGATE = 0x800,
        STAND = 0x1000,
        IN_COVER = 0x2000,
        DERIVED_FLAG_START = 0x400,
    };

    CombatCoveredPath(Actor *, CombatFlagsT<__int64>);
    CombatCoveredPath();
    virtual ~CombatCoveredPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void SetSpeed(CombatPath::SPEED);
    virtual void SetSpeed(float);
    virtual void SetAccelerationDecelerationMult(float, float);
    virtual bool GetPathDestination(BSPathingLocation &) const;
    virtual bool GetPathDistance(float &) const;
    virtual bool CheckFinalPathSegment() const;
    const NiPointer<CombatPath> &QCoveredPath() const;
    void ProcessEvent(CombatSuppressiveFireRequest &);
    virtual void SaveGame(BGSSaveGameBuffer *) const;
    virtual void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType()
    {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatCoveredPath");
        return uiclassType;
    }
protected:
    void UpdateCover();
    void UpdateCoveredPath();
    void UpdateQueuedPath();
    bool CreateCoveredPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    bool StartCoveredPath();
    bool StartQueuedPath();
    void BeginPath();
    void Repath();
    void RetryPath();
    void LeaveCoverLocation();
    bool ShouldPeek(Actor *) const;
    NiPoint3 CalculateAimLocation(const NiPoint3 &) const;
    bool RequestSuppressiveFire(NiPointer<CombatSuppressiveFireBehavior> &) const;
    void SetStates(CombatPath::STATE, CombatPath::STATE);
    CombatPath::STATE QInternalState() const { return eInternalState; }
    bool IsInCover() const;

public:
    CombatPath::STATE eInternalState;   // 0x40
    NiPointer<CombatPath> spCoveredPath;   // 0x48
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x50
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;   // 0x58
    NiPointer<CombatAimController> spAimController;   // 0x60
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // 0x68
    AITimer CoverTimer;   // 0x70
};   // 0x78
