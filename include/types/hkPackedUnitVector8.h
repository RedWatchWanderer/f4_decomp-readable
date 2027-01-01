// hkPackedUnitVector8: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"

class hkVector4f;

struct hkPackedUnitVector8
{
public:
    void setZero();
    bool isZero() const;
    void unpack(hkVector4f *) const;
    void pack(const hkVector4f &);
    unsigned int m_packed;   // 0x0
};   // size 0x4

static_assert(sizeof(hkPackedUnitVector8) == 0x4, "sizeof(hkPackedUnitVector8)");
static_assert(offsetof(hkPackedUnitVector8, m_packed) == 0x0, "offsetof(hkPackedUnitVector8, m_packed)");
