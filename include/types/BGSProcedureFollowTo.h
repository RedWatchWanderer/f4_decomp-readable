// BGSProcedureFollowTo: class
// src: PC_PDB_2019 (the complete type record: base, methods, members)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureFollowToParamTypes[];

class BGSProcedureFollowTo : public BGSProcedureTyped<BGSProcedureBase, kProcedureFollowToParamTypes>
{
public:
    BGSProcedureFollowTo();
    virtual ~BGSProcedureFollowTo() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetFollowTarget(BGSProcessContext&) const;
    void SetProtectLeader(bool);
    static void InitSDM();

    bool bProtectLeader;   // 0x38
};   // 0x40
