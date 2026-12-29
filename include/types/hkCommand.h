// hkCommand: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkCommand
{
public:
    unsigned short m_sizePaddedTo16;   // 0x0
    unsigned char m_filterBits;   // 0x2
    uint8_t m_primaryType[0x1];   // hkEnum<enum hkCommand::PrimaryType,unsigned char>, 0x3
    unsigned short m_secondaryType;   // 0x4
};   // 0x6
