// hkQTransformf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkQTransformf
{
public:
    void setInverse(const hkQTransformf &);
    void _setInverse(const hkQTransformf &);

    hkQuaternionf m_rotation;   // 0x0
    hkVector4f m_translation;   // 0x10
};   // 0x20
