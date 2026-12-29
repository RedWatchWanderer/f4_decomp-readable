// hkFindUniquePositionsUtil: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkVector4f;

class hkFindUniquePositionsUtil
{
public:
    void reset(int);
    int addPosition(const hkVector4f &);
    int findPosition(const hkVector4f &) const;
    void setBuffer(void *, int);

    __declspec(align(8)) uint8_t m_positions[0x10];   // hkArray<hkVector4f,hkContainerHeapAllocator>, 0x0
    __declspec(align(8)) uint8_t m_hashMap[0x10];   // hkPointerMap<unsigned int,int,hkContainerHeapAllocator>, 0x10
    __declspec(align(8)) uint8_t m_entries[0x10];   // hkArray<hkFindUniquePositionsUtil::Entry,hkContainerHeapAllocator>, 0x20
};   // 0x30
