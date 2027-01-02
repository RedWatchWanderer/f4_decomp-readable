// BGSProcedureHeadtrack: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

class BGSProcedureHeadtrack : public BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>
{
public:
    BGSProcedureHeadtrack();
    virtual ~BGSProcedureHeadtrack() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetMentalOnly() const;
    static void InitSDM();
};   // 0x38
