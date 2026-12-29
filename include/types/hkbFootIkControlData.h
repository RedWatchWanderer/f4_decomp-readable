// hkbFootIkControlData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbFootIkGains.h"

struct hkbFootIkControlData
{
public:
    hkbFootIkGains m_gains;   // 0x0
    float m_enabled[8];   // 0x30
};   // 0x50
