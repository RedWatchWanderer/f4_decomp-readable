// hkbNamedIntEventPayload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkbNamedEventPayload.h"

class hkbNamedIntEventPayload : public hkbNamedEventPayload
{
public:
    virtual ~hkbNamedIntEventPayload();

    int m_data;   // 0x18
};   // 0x20
