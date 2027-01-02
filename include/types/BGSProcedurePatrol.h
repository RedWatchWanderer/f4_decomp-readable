// BGSProcedurePatrol: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

class PathingRequest;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

class BGSProcedurePatrol : public BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>
{
public:
    BGSProcedurePatrol();
    virtual ~BGSProcedurePatrol() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void ProcessHigh(BGSProcessContext&) const;
    void StartTravelToRef(BGSProcessContext&, bool, bool) const;
    void StartAtRefBehavior(BGSProcessContext&) const;
    void TravelingToNextRef(BGSProcessContext&, bool) const;
    void AtRef(BGSProcessContext&, bool) const;
    bool ShouldPathThroughReference(BGSProcessContext&, const TESObjectREFR&) const;
    void BuildAppropriatePathingRequest(const BGSProcessContext&, const TESObjectREFR&, const float, BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount>&) const;
    bool UpdateBuildQueue(BGSProcessContext&, const TESObjectREFR&, const bool) const;
    void CreateQueueAndBuildPathToNextAndPathToFuture(BGSProcessContext&, const bool) const;
    void ClearBuildQueueAndRequests(BGSProcessContext&) const;
    bool StartUsingQueuedBuiltPath(BGSProcessContext&, const bool) const;
    void ProcessLow(BGSProcessContext&) const;
    void StartTravelToRefLow(BGSProcessContext&, bool) const;
    void StartAtRefBehaviorLow(BGSProcessContext&) const;
    float TravelingToNextRefLow(BGSProcessContext&, bool, float) const;
    float AtRefLow(BGSProcessContext&, bool, float) const;
    void ProcessStaticPath(BGSProcessContext&) const;
    float GetWaitTimeForPatrolPoint(const BGSPackageDataList&, const TESObjectREFR*) const;
};   // 0x38
