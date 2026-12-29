// BSSystemMonitorMessage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSystemMonitorMessage
{
public:
    void DoEndianConvert();

    unsigned int uiEndianFlag;   // 0x0
    unsigned int uiMsgSize;   // 0x4
    int eType;   // 0x8
};   // 0xc
