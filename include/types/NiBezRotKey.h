// NiBezRotKey: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/NiQuaternion.h"
#include "types/NiRotKey.h"

class NiAnimationKey;

class NiBezRotKey : public NiRotKey
{
public:
    static NiAnimationKey *CreateArray(unsigned int);
    static bool Insert(float, NiAnimationKey *&, unsigned int &);
    static void FillDerivedVals(NiAnimationKey *, unsigned int, unsigned char);

    NiQuaternion m_IntQuat;   // 0x14
};   // 0x24
