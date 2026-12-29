// hkRotationf: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkMatrix3f.h"

class hkQuaternionf;

class hkRotationf : public hkMatrix3f
{
public:
    void set(const hkQuaternionf &);
    void renormalize();
};   // 0x30
