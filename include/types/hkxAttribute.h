// hkxAttribute: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"

struct hkxAttribute
{
public:
    hkStringPtr m_name;   // 0x0
    __declspec(align(8)) uint8_t m_value[0x8];   // hkRefVariant, 0x8
};   // 0x10
