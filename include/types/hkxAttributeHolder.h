// hkxAttributeHolder: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "havok_base.h"

class hkClass;
class hkRefVariant;
class hkReferencedObject;

class hkxAttributeHolder : public hkReferencedObject
{
public:
    virtual ~hkxAttributeHolder();
    hkReferencedObject *findAttributeObjectByName(const char *, const hkClass *) const;
    hkRefVariant findAttributeVariantByName(const char *) const;

    __declspec(align(8)) uint8_t m_attributeGroups[0x10];   // hkArray<hkxAttributeGroup,hkContainerHeapAllocator>, 0x10
};   // 0x20
