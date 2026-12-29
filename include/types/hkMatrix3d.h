// hkMatrix3d: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4d.h"

class hkQuaterniond;
class hkSimdDouble64;
class hkVector4d;

class hkMatrix3d
{
public:
    void getRows(hkVector4d &, hkVector4d &, hkVector4d &) const;
    bool isApproximatelyEqual(const hkMatrix3d &, double) const;
    bool isApproximatelyEqualSimd(const hkMatrix3d &, const hkSimdDouble64 &) const;
    hkSimdDouble64 frobeniusNormSqr() const;
    void setMul(const hkSimdDouble64 &, const hkMatrix3d &);
    void setMul(const hkQuaterniond &, const hkMatrix3d &);
    void setMul(const hkMatrix3d &, const hkMatrix3d &);
    void mul(const hkSimdDouble64 &);
    void mul(const hkMatrix3d &);
    bool isOk() const;

    hkVector4d m_col0;   // 0x0
    hkVector4d m_col1;   // 0x20
    hkVector4d m_col2;   // 0x40
};   // 0x60
