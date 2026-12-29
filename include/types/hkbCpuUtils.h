// hkbCpuUtils: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkaSkeleton;
class hkbBehaviorGraph;
class hkbGenerator;

class hkbCpuUtils
{
public:
    static bool canGenerateOnSpu(hkbGenerator *, int, hkbBehaviorGraph &);
    static int computeSpuBytesForBehavior(const hkbBehaviorGraph &);
    static int computeSpuBytesForMirroredSkeleton(const hkaSkeleton &);
};   // 0x1
