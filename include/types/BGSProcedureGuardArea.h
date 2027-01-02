// BGSProcedureGuardArea: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureGuardAreaParamTypes[];

class BGSProcedureGuardArea : public BGSProcedureTyped<BGSProcedureBase, kProcedureGuardAreaParamTypes>
{
public:
    BGSProcedureGuardArea();
    virtual ~BGSProcedureGuardArea() {}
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
