// hkQuaternionf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkVector4f.h"

class hkRotationf;
class hkSimdFloat32;
class hkVector4f;

class hkQuaternionf
{
public:
    void set(const hkRotationf &);
    void set(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void set(float, float, float, float);
    void setInverse(const hkQuaternionf &);
    void setAxisAngle(const hkVector4f &, const hkSimdFloat32 &);
    void setAxisAngle(const hkVector4f &, float);
    void setFromEulerAngles(const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &);
    void setFromEulerAngles(float, float, float);
    void setSlerp(const hkQuaternionf &, const hkQuaternionf &, const hkSimdFloat32 &);
    const hkSimdFloat32 getRealPart() const;
    const hkVector4f &getImag() const;
    float getAngle() const;
    hkSimdFloat32 getAngleSr() const;
    unsigned int isOk(const float) const;

    hkVector4f m_vec;   // 0x0
};   // 0x10
