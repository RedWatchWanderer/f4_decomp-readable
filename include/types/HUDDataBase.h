// HUDDataBase: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "types/IUIMessageData.h"

class HUDDataBase : public IUIMessageData
{
public:
    virtual ~HUDDataBase();

    BSFixedString MessageType;   // 0x18
    int eClassType;   // 0x20
};   // 0x28
