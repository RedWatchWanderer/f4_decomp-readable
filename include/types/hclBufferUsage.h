// hclBufferUsage: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkBool.h"

struct hclBufferUsage
{
public:
    unsigned char m_perComponentFlags[4];   // 0x0
    hkBool m_trianglesRead;   // 0x4
};   // 0x5
