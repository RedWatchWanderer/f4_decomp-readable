// BGSProcedureStayAway: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureStayAwayParamTypes[];

class BGSProcedureStayAway : public BGSProcedureTyped<BGSProcedureBase, kProcedureStayAwayParamTypes>
{
public:
    BGSProcedureStayAway();
    virtual ~BGSProcedureStayAway() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual bool GetCanSucceed() const;
    virtual bool GetMentalOnly() const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void UpdateExecState(BGSProcessContext&) const;
    void ProcessHigh(BGSProcessContext&) const;

public:
    void ProcessLow(BGSProcessContext&) const;
};   // 0x38
