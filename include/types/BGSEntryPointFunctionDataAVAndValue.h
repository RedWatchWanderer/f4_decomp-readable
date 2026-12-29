// BGSEntryPointFunctionDataAVAndValue: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BGSEntryPointFunctionData.h"

class ActorValueInfo;

class BGSEntryPointFunctionDataAVAndValue : public BGSEntryPointFunctionData
{
public:
    virtual ~BGSEntryPointFunctionDataAVAndValue();
    virtual int GetType() const;

    ActorValueInfo *pActorValue;   // 0x18
    float fValue;   // 0x20
};   // 0x28
