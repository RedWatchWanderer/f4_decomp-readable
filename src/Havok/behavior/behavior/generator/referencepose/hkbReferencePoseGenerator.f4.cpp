// Functions of Havok/behavior/behavior/generator/referencepose/hkbReferencePoseGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1418a5230
namespace ns_hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkbReferencePoseGenerator : public hkbGenerator
{
public:
    hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag);
};

// src: PC_PDB_2019 0x1418a5230
hkbReferencePoseGenerator::hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 7;
}
}   // namespace ns_hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag
