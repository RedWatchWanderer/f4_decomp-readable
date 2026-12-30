// BSPathingAvoidNode: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;
class NiPoint3;

class BSPathingStreamWrite;
class BSPathingAvoidNode
{
public:
    float GetCostForPoint(const NiPoint3 &) const;
    void Read(BSPathingStreamRead &);

    NiPoint3 Point1;   // 0x0
    NiPoint3 Point2;   // 0xc
    float fRadius;   // 0x18
    float fCost;   // 0x1c
    int eType;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &GetPoint1() const;
    float GetRadius() const;
    void Write(BSPathingStreamWrite &) const;
};   // 0x24
