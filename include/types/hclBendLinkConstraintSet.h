// hclBendLinkConstraintSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/hclConstraintSet.h"

class hclBendLinkConstraintSet : public hclConstraintSet
{
public:
    virtual ~hclBendLinkConstraintSet();

    __declspec(align(8)) uint8_t m_links[0x10];   // hkArray<hclBendLinkConstraintSet::Link,hkContainerHeapAllocator>, 0x20
};   // 0x30
