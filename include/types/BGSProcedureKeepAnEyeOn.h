// BGSProcedureKeepAnEyeOn: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureKeepAnEyeOnParamTypes[];

class BGSProcedureKeepAnEyeOn : public BGSProcedureTyped<BGSProcedureBase, kProcedureKeepAnEyeOnParamTypes>
{
public:
    BGSProcedureKeepAnEyeOn();
    virtual ~BGSProcedureKeepAnEyeOn() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetMentalOnly() const;
    static void InitSDM();

private:
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
    bool ConsiderPursuingActor(Actor*, BGSProcessContext&) const;
};   // 0x38
