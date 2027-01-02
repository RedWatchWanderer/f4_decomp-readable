// BGSProcedureFlee: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureFleeParamTypes[];

class BGSProcedureFlee : public BGSProcedureTyped<BGSProcedureBase, kProcedureFleeParamTypes>
{
public:
    BGSProcedureFlee();
    virtual ~BGSProcedureFlee() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void UpdateExecState(BGSProcessContext&) const;
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
};   // 0x38
