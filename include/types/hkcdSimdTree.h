// hkcdSimdTree: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

struct hkcdSimdTree : public hkBaseObject
{
public:
    virtual ~hkcdSimdTree();
    virtual void checkIntegrity() const;
    void clear();
    bool isEmpty() const;
    int countLeaves(int, bool) const;
    static void runDiagnostics();

    __declspec(align(8)) uint8_t m_nodes[0x10];   // hkArray<hkcdSimdTree::Node,hkContainerHeapAllocator>, 0x8
};   // 0x18
