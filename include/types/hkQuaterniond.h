// hkQuaterniond: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4d.h"

class hkSimdDouble64;
class hkVector4d;

class hkQuaterniond
{
public:
    void setAxisAngle(const hkVector4d &, const hkSimdDouble64 &);
    void setAxisAngle(const hkVector4d &, double);
    void setFromEulerAngles(const hkSimdDouble64 &, const hkSimdDouble64 &, const hkSimdDouble64 &);
    void setFromEulerAngles(double, double, double);
    hkSimdDouble64 getAngleSr() const;

    hkVector4d m_vec;   // 0x0
};   // 0x20
