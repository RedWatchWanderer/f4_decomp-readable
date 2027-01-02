// BGSProcedureHover: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureHoverParamTypes[];

class BGSProcedureHover : public BGSProcedureTyped<BGSProcedureBase, kProcedureHoverParamTypes>
{
public:
    BGSProcedureHover();
    virtual ~BGSProcedureHover() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual bool GetContinueWhenDone() const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
};   // 0x38
