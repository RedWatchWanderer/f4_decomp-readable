// BGSProcedureParamInfo: one entry of the table of parameters of a procedure (kProcedureEatParamTypes ...)
// src: PC_PDB_2019 (the type record: members)
#pragma once
#include "f4_common.h"

class IPackageDataTypeCheck;

struct BGSProcedureParamInfo {
    const char* pParamName;                    // 0x0
    const IPackageDataTypeCheck* pTypeCheck;   // 0x8
    bool bRequired;                            // 0x10
};   // 0x18
