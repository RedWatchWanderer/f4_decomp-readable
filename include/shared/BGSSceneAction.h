#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};
