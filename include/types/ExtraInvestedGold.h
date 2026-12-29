// ExtraInvestedGold: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;

class ExtraInvestedGold : public BSExtraData
{
public:
    virtual ~ExtraInvestedGold();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    unsigned int Amount;   // 0x18
};   // 0x20
