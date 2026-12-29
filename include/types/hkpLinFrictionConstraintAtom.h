// hkpLinFrictionConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpLinFrictionConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_isEnabled;   // 0x2
    unsigned char m_frictionAxis;   // 0x3
    float m_maxFrictionForce;   // 0x4
    unsigned char m_padding[8];   // 0x8
};   // 0x10
