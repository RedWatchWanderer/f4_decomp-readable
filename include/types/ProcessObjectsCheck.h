// ProcessObjectsCheck: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class NiAVObject;
class ProcessObjectsLocal;

class ProcessObjectsCheck
{
public:
    bool CheckFinished();
    void Set(NiAVObject *);

    ProcessObjectsLocal *pProcess;   // 0x0
    bool bRunning;   // 0x8
};   // 0x10
