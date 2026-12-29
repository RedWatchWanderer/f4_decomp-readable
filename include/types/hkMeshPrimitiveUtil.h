// hkMeshPrimitiveUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkMeshPrimitiveUtil
{
public:
    static int calculateNumIndices(int, int);
    static void copyPrimitives(const void *, int, int, int, void *, int, int, int);
    static void copyAndRemapPrimitives(const void *, int, int, int, void *, int, int, const int *);
};   // 0x1
