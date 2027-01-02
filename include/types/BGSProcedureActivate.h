// BGSProcedureActivate: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureActivateParamTypes[];

class BGSProcedureActivate : public BGSProcedureTyped<BGSProcedureBase, kProcedureActivateParamTypes>
{
public:
    BGSProcedureActivate();
    virtual ~BGSProcedureActivate() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();
};   // 0x38
