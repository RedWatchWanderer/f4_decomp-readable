// BGSProcedureFind: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureFindParamTypes[];

class BGSProcedureFind : public BGSProcedureTyped<BGSProcedureBase, kProcedureFindParamTypes>
{
public:
    BGSProcedureFind();
    virtual ~BGSProcedureFind() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetMentalOnly() const;
    static void InitSDM();
    static bool EvaluateReferenceforFind(TESObjectREFR*, __int64);
};   // 0x38
