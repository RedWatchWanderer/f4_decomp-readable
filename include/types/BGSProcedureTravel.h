// BGSProcedureTravel: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureTravelParamTypes[];

class BGSProcedureTravel : public BGSProcedureTyped<BGSProcedureBase, kProcedureTravelParamTypes>
{
public:
    BGSProcedureTravel();
    virtual ~BGSProcedureTravel() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual bool GetContinueWhenDone() const;
    static void InitSDM();
};   // 0x38
