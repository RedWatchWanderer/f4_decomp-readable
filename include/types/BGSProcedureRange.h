// BGSProcedureRange: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureRangeParamTypes[];

class BGSProcedureRange : public BGSProcedureTyped<BGSProcedureBase, kProcedureRangeParamTypes>
{
public:
    BGSProcedureRange();
    virtual ~BGSProcedureRange() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual void Process(BGSProcessContext&) const;
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
    void UpdateLeader(BGSProcessContext&) const;
    void UpdateStartIdlingCooldown(BGSProcessContext&) const;
    bool DoGuidedRanging(BGSProcessContext&) const;
    void DoDynamicRanging(BGSProcessContext&) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetFollowTarget(BGSProcessContext&) const;
    virtual bool GetAllowPreferredSpeed() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> DetectLeadingTarget(BGSProcessContext&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    void UpdateSpeed(BGSProcessContext&, const Actor&, float, bool) const;
    static void InitSDM();
};   // 0x38
