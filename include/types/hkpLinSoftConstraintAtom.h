// hkpLinSoftConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpLinSoftConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_axisIndex;   // 0x2
    float m_tau;   // 0x4
    float m_damping;   // 0x8
    unsigned char m_padding[4];   // 0xc
};   // 0x10
