// BGSProcedureFlightGrab: class
// src: PC_PDB_2019 (the complete type record: base, methods; it has no members of its own)
#pragma once
#include "f4_common.h"
#include "BGSProcedureTyped.h"

extern const BGSProcedureParamInfo kProcedureFlightGrabParamTypes[];

class BGSProcedureFlightGrab : public BGSProcedureTyped<BGSProcedureBase, kProcedureFlightGrabParamTypes>
{
public:
    BGSProcedureFlightGrab();
    virtual ~BGSProcedureFlightGrab() {}
    virtual unsigned int GetNumParamsExpected() const;
    virtual void InitActorLocation(BGSProcessContext&, BGSVisitProceduresInitActorLocation&) const;
    virtual void InitActorAnimPose(BGSProcessContext&) const;
    virtual void Process(BGSProcessContext&) const;
    static void InitSDM();

protected:
    void UpdateExecState(BGSProcessContext&) const;
    void ProcessHigh(BGSProcessContext&) const;
    void ProcessLow(BGSProcessContext&) const;
};   // 0x38
