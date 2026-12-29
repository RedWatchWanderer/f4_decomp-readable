// hkbNamedStringEventPayload: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"
#include "types/hkbNamedEventPayload.h"

class hkbNamedStringEventPayload : public hkbNamedEventPayload
{
public:
    virtual ~hkbNamedStringEventPayload();

    hkStringPtr m_data;   // 0x18
};   // 0x20
