// BGSProcedureSleep: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];

class BGSProcedureSleep : public BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>
{
public:
    BGSProcedureSleep();
    virtual ~BGSProcedureSleep() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual bool GetContinueWhenDone() const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();
};   // 0x38
