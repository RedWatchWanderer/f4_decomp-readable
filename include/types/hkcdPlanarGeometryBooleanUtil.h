// hkcdPlanarGeometryBooleanUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkcdPlanarCsgOperand;
class hkcdPlanarGeometry;

class hkcdPlanarGeometryBooleanUtil
{
public:
    static void *setOperatorsForInPlaceMerge(hkcdPlanarCsgOperand *, hkcdPlanarGeometry &);
    static void mergeInPlace(void *, const hkcdPlanarCsgOperand *, int, bool);
    static void compute(const hkcdPlanarCsgOperand *, int, const hkcdPlanarCsgOperand *, void *, void *, bool, bool, void *, void *);
};   // 0x1
