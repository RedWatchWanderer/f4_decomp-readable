// hkDisplayBox: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkDisplayGeometry.h"
#include "types/hkVector4f.h"

class hkDisplayBox : public hkDisplayGeometry
{
public:
    virtual ~hkDisplayBox();
    virtual void buildGeometry();

    hkVector4f m_halfExtents;   // 0x70
};   // 0x80
