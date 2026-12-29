// BSTableCurve: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiRefObject.h"

class NiStream;

class BSTableCurve : public NiRefObject
{
public:
    virtual ~BSTableCurve();
    float GetSample(float) const;
    void SaveBinary(NiStream &);

    float *pfTableA;   // 0x10
    unsigned int uiTableSize;   // 0x18
};   // 0x20
