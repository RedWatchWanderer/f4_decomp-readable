// BGSProcedureAcquire: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureAcquireParamTypes[];

class BGSProcedureAcquire : public BGSProcedureTyped<BGSProcedureBase, kProcedureAcquireParamTypes>
{
public:
    BGSProcedureAcquire();
    virtual ~BGSProcedureAcquire() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitExecState(BGSProcessContext&) const;
    void UpdateExecState(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void ProcessHigh(BGSProcessContext&) const;
    void SubProcessActivate(BGSProcessContext&) const;
    void SubProcessSneakAndActivate(BGSProcessContext&) const;
    void SubProcedureComplete(BGSProcessContext&, bool) const;
};   // 0x38
