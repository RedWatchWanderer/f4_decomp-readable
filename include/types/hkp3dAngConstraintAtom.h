// hkp3dAngConstraintAtom: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkpConstraintAtom.h"

struct hkpConstraintAtom;

struct hkp3dAngConstraintAtom : public hkpConstraintAtom
{
public:
    hkpConstraintAtom *next() const;
    int numSolverResults() const;

    unsigned char m_padding[14];   // 0x2
};   // 0x10
