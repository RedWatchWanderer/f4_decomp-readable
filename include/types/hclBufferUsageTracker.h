// hclBufferUsageTracker: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hclClothData;
class hkBool;

class hclBufferUsageTracker
{
public:
    void flagAllVerticesRead(unsigned int, int);
    void flagAllVerticesWritten(unsigned int, int);
    void flagVertexRead(unsigned int, unsigned int, int);
    void flagVertexWritten(unsigned int, unsigned int, int);
    const hclClothData *getClothData() const;
    hkBool isRead(unsigned int, int) const;

    const hclClothData *m_clothData;   // 0x0
    __declspec(align(8)) uint8_t m_bufferUsage[0x10];   // hkArray<hclBufferUsageTracker::BufferTracker,hkContainerHeapAllocator>, 0x8
};   // 0x18
