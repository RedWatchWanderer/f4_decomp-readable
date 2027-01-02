// BGSProcedureEscort: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

class BSPathingLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];

class BGSProcedureEscort : public BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>
{
public:
    BGSProcedureEscort();
    virtual ~BGSProcedureEscort() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual const BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTArrayHeapAllocator>* GetEscortTargets(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
    void InitFollowers(BGSProcessContext&) const;
    bool ShouldWaitForEscortTarget(BGSProcessContext&, Actor*, Actor*, BSPathingLocation&, float, float, bool*, bool*, float*, float*) const;
    void CreateFollower(Actor&, Actor&, IPackageDataAIWorldLocationHandle*, TESPackage*, float, float, bool) const;
};   // 0x38
