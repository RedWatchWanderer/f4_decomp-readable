// hkVector4d: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkQuadDouble64.h"

class hkBool;
class hkSimdDouble64;

class hkVector4d
{
public:
    const hkSimdDouble64 distanceToSquared(const hkVector4d &) const;
    hkSimdDouble64 lengthSquared3() const;
    hkBool isOk3() const;
    hkBool isOk4() const;

    hkQuadDouble64 m_quad;   // 0x0
};   // 0x20
