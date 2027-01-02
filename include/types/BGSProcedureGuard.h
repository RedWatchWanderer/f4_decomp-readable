// BGSProcedureGuard: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureGuardParamTypes[];

class BGSProcedureGuard : public BGSProcedureTyped<BGSProcedureBase, kProcedureGuardParamTypes>
{
public:
    BGSProcedureGuard();
    virtual ~BGSProcedureGuard() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetMentalOnly() const;
    virtual bool CheckGuardWarnTargets(BGSProcessContext&, BGSListForm&) const;
    static void InitSDM();

protected:
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
};   // 0x38
