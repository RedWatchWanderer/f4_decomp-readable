// hkpAngLimitConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_isEnabled;   // 0x2
    unsigned char m_limitAxis;   // 0x3
    float m_minAngle;   // 0x4
    float m_maxAngle;   // 0x8
    float m_angularLimitsTauFactor;   // 0xc
};   // 0x10
