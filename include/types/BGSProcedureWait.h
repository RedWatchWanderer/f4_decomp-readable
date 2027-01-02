// BGSProcedureWait: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureWaitParamTypes[];

class BGSProcedureWait : public BGSProcedureTyped<BGSProcedureBase, kProcedureWaitParamTypes>
{
public:
    BGSProcedureWait();
    virtual ~BGSProcedureWait() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetMentalOnly() const;
    static void InitSDM();
};   // 0x38
