// BGSProcedureForceGreet: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureForceGreetParamTypes[];

class BGSProcedureForceGreet : public BGSProcedureTyped<BGSProcedureBase, kProcedureForceGreetParamTypes>
{
public:
    BGSProcedureForceGreet();
    virtual ~BGSProcedureForceGreet() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual bool ValidateExecState(const IProcedureTreeExecState&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool IsForceGreet() const;
    static void InitSDM();
};   // 0x38
