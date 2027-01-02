// CombatPathBuilder: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer.h"
#include "combat/CombatPathingRequest.h"
#include "combat/IPathBuilder.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSPathingSolution.h"
#include "types/ExpiredNavmeshesReadLock.h"

struct BSFastNavmeshTriLocation;
struct BSNavmeshEdgeLocation;
class BSPathingLocation;
class BSPathingRequest;
struct BSScrapNavmeshInfoPath;
class CombatNavmeshSearch;
class NiPoint3;
template<class T0> class BSScrapArray;

class CombatPathBuilder : public IPathBuilder
{
public:
    enum STATE
    {
        NORMAL,
        RESUMING,
        RETRYING,
        WAITING,
        SUCCESS,
        FAILURE,
    };

    CombatPathBuilder(const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &);
    virtual ~CombatPathBuilder();
    virtual bool BuildPath();
    const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> &QRequest() const;
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &QPath() const;
    const BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> &QSearch() const;
    bool QWaiting() const;
    bool QFailed() const;
    bool FindCloseEdges(BSPathingLocation &, float, BSScrapArray<BSNavmeshEdgeLocation> &) const;
    bool FindCloseLocation(const NiPoint3 &, float, const NiPoint3 &, const BSScrapArray<BSNavmeshEdgeLocation> &, BSPathingLocation &) const;
    bool FindCloseLocation(BSPathingLocation &, float, const NiPoint3 &, BSPathingLocation &) const;
    bool CheckPathingDistance(const NiPoint3 &, const NiPoint3 &, float) const;
    bool CheckStraightPath(BSPathingLocation &, BSPathingLocation &, bool);
    bool CheckStraightPath(BSPathingLocation &, bool);
    bool CheckNavmeshPath(BSPathingLocation &, BSPathingLocation &);
    bool CheckNavmeshPath(BSPathingLocation &);
    bool ResolvePathingLocation(BSPathingLocation &, bool) const;
    const BSPathingLocation &QStartLocation() const;
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> &QBadLinkArray() { return BadLinkArray; }
    static void SetupPath(const BSPathingRequest &, BSPathingSolution &);
    static bool SetupIncompletePath(BSPathingSolution &);
    virtual float GetGoalRadius() const;
protected:
    bool CheckValid() const;
    virtual void BuildPathStep() = 0;
    virtual void FinishPath();
    virtual bool CheckSearchFinished() const;
    bool ConstructPath(const CombatNavmeshSearch *);
    bool ConstructVirtualPath(const BSScrapNavmeshInfoPath &, const BSPathingLocation &);
    bool CreateStartNodeArray(BSScrapArray<BSFastNavmeshTriLocation> &) const;
    bool CreateSearch();
    virtual CombatNavmeshSearch *CreateNavmeshSearch() = 0;
    void RetryPathSearch(unsigned int);
    float GetTargetRadius() const;
    float GetTargetHeight() const;
    void AdvanceStage();

public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;   // 0x8
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;   // 0x10
    BSPathingLocation StartLocation;   // 0x18
    STATE eState;   // 0x48
    unsigned int uiStage;   // 0x4c
    BSTSmartPointer<CombatNavmeshSearch, BSTSmartPointerIntrusiveRefCount> spSearch;   // 0x50
    ExpiredNavmeshesReadLock NavmeshLock;   // 0x58
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> BadLinkArray;   // 0x60
    unsigned int uiRetryCount;   // 0x78
};   // 0x80
