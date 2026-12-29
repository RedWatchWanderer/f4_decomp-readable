// hkQsTransformf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuaternionf.h"
#include "types/hkVector4f.h"

class hkQsTransformf
{
public:
    void setIdentity();
    bool isOk(const float) const;
    bool isApproximatelyEqual(const hkQsTransformf &, float) const;
    void setZero();
    static void fastRenormalizeBatch(hkQsTransformf *, float, unsigned int);
    static void fastRenormalizeBatch(hkQsTransformf *, float *, unsigned int);
    static void fastRenormalizeQuaternionBatch(hkQsTransformf *, unsigned int);

    hkVector4f m_translation;   // 0x0
    hkQuaternionf m_rotation;   // 0x10
    hkVector4f m_scale;   // 0x20
};   // 0x30
