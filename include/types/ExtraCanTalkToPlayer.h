// ExtraCanTalkToPlayer: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class ExtraCanTalkToPlayer : public BSExtraData
{
public:
    virtual ~ExtraCanTalkToPlayer();

    bool bTalk;   // 0x18
};   // 0x20
