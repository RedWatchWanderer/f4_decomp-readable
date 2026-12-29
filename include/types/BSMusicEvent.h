// BSMusicEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSIMusicType;

struct BSMusicEvent
{
public:
    static void ProcessEvent(const BSMusicEvent &);

    BSIMusicType *pMusicType;   // 0x0
    const int eMsgType;   // 0x8
    const char *pDebugMessage;   // 0x10
};   // 0x18
