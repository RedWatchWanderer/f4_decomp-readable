// BGSProcedureLock: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureLockParamTypes[];

class BGSProcedureLock : public BGSProcedureTyped<BGSProcedureBase, kProcedureLockParamTypes>
{
public:
    BGSProcedureLock();
    virtual ~BGSProcedureLock() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitExecState(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    virtual bool GetMentalOnly() const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    static void InitSDM();
};   // 0x38
