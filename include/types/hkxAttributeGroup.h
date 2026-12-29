// hkxAttributeGroup: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/hkStringPtr.h"

class hkClass;
class hkQuaternionf;
class hkRefVariant;
class hkReferencedObject;
struct hkResult;
class hkVector4f;
class hkxAnimatedFloat;
class hkxAnimatedVector;
class hkxSparselyAnimatedBool;
class hkxSparselyAnimatedEnum;
class hkxSparselyAnimatedInt;
class hkxSparselyAnimatedString;

struct hkxAttributeGroup
{
public:
    hkResult getIntValue(const char *, bool, unsigned int &) const;
    hkResult getIntValue(const char *, bool, int &) const;
    hkResult getStringValue(const char *, bool, const char *&) const;
    hkResult getFloatValue(const char *, bool, float &) const;
    hkResult getVectorValue(const char *, bool, hkVector4f &) const;
    hkResult getQuaternionValue(const char *, bool, hkQuaternionf &) const;
    hkxSparselyAnimatedBool *findBoolAttributeByName(const char *) const;
    hkxSparselyAnimatedInt *findIntAttributeByName(const char *) const;
    hkxSparselyAnimatedEnum *findEnumAttributeByName(const char *) const;
    hkxSparselyAnimatedString *findStringAttributeByName(const char *) const;
    hkxAnimatedFloat *findFloatAttributeByName(const char *) const;
    hkxAnimatedVector *findVectorAttributeByName(const char *) const;
    int findAttributeIndexByName(const char *) const;
    hkRefVariant findAttributeVariantByName(const char *) const;
    hkReferencedObject *findAttributeObjectByName(const char *, const hkClass *) const;

    hkStringPtr m_name;   // 0x0
    __declspec(align(8)) uint8_t m_attributes[0x10];   // hkArray<hkxAttribute,hkContainerHeapAllocator>, 0x8
};   // 0x18
