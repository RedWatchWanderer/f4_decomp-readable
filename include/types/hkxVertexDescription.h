// hkxVertexDescription: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkxVertexDescription
{
public:
    void *getElementDecl(int, int);
    void *getElementDecl(int, int) const;
    unsigned int getByteSizeForType(int, int) const;

    __declspec(align(8)) uint8_t m_decls[0x10];   // hkArray<hkxVertexDescription::ElementDecl,hkContainerHeapAllocator>, 0x0
};   // 0x10
