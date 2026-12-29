// CustomActorPackageData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSPackageDataList.h"
#include "types/ActorPackageData.h"

class IProcedureTreeExecState;

class CustomActorPackageData : public ActorPackageData
{
public:
    virtual ~CustomActorPackageData();

    BGSPackageDataList PackageData;   // 0x8
    IProcedureTreeExecState *pProcedureExecState;   // 0x20
};   // 0x28
