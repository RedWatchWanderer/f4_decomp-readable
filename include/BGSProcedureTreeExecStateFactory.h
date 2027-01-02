// BGSProcedureTreeExecStateFactory.h: BGSProcedureTreeExecStateFactory, the factories of the IProcedureTreeExecState classes by their names.
// src: PC_PDB_2019 (the type record: base, method and its parameter)
#pragma once
#include "f4_common.h"
#include "BSTCreateFactoryManager.h"

class IProcedureTreeExecState;

class BGSProcedureTreeExecStateFactory : public BSTCreateFactoryManager<BSFixedString, IProcedureTreeExecState, 256>
{
public:
    static void DestroySafe(IProcedureTreeExecState*);
};
