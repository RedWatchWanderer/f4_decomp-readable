// BGSProcedureFollow: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureFollowParamTypes[];

class BGSProcedureFollow : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowParamTypes>
{
public:
    BGSProcedureFollow();
    virtual ~BGSProcedureFollow() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetCanSucceed() const;
    virtual bool GetAllowPreferredSpeed() const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetFollowTarget(BGSProcessContext&) const;
    virtual bool GetWarningToLeave(BGSProcessContext&) const;
    static void InitSDM();
};   // 0x38
