// BGSProcedureEat: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureEatParamTypes[];

class BGSProcedureEat : public BGSProcedureTyped<BGSProcedureBase, kProcedureEatParamTypes>
{
public:
    BGSProcedureEat();
    virtual ~BGSProcedureEat() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();
};   // 0x38
