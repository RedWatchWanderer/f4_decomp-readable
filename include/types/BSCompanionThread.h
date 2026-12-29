// BSCompanionThread: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSThread.h"

class BSCompanionThread : public BSThread
{
public:
    virtual ~BSCompanionThread();
    void Close();

    void *pThreadFuncCb;   // function *, 0x50
    void *pThreadFuncArg;   // 0x58
};   // 0x60
