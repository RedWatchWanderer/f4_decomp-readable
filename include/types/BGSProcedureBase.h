// BGSProcedureBase: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "shared/IProcedure.h"

class BGSProcedureBase : public IProcedure
{
public:
    virtual ~BGSProcedureBase();
    virtual bool GetMentalOnly() const;
    virtual bool CanHaveFlagOverrides() const;
    virtual void SetSuccessCompletesPackage(bool);
};
