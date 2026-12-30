// hkxVertexDescription: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkClass;
class hkxVertexDescription
{
public:
    void *getElementDecl(int, int);
    void *getElementDecl(int, int) const;
    unsigned int getByteSizeForType(int, int) const;

    __declspec(align(8)) uint8_t m_decls[0x10];   // hkArray<hkxVertexDescription::ElementDecl,hkContainerHeapAllocator>, 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static const hkClass &staticClass();
};   // 0x10
