// BSSystemUtilitiesStrings: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BSSystemUtilitiesStrings
{
public:
    virtual ~BSSystemUtilitiesStrings();
    virtual void Initialize();
    virtual void Destroy();
    static BSSystemUtilitiesStrings &QInstance();

    char *pcStrings[16];   // 0x8
};   // 0x88
