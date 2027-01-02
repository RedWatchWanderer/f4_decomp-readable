// hclTransformSet: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "havok_base.h"
#include "shared/hkArray.h"

struct hclTransformSetUsage;
class hkBitField;
class hkMatrix4f;
class hkQsTransformf;
struct hkResult;

class hclTransformSet : public hkReferencedObject
{
public:
    // virtual functions of this class in vftable order
    virtual ~hclTransformSet();
    virtual hkResult notifyBeginAccess(const hclTransformSetUsage &);
    virtual hkResult notifyEndAccess();
    virtual void getDebugDisplayTransform(hkQsTransformf &) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void updateInverseTransposesOrthonormal(hkBitField &);
    void updateInverseTransposesOrthonormal();
    void updateInverseTransposesGeneric(hkBitField &);
    void updateInverseTransposesGeneric();
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_transforms;   // 0x10
    hkArray<hkMatrix4f,hkContainerHeapAllocator> m_inverseTransposes;   // 0x20
};   // size 0x30

static_assert(sizeof(hclTransformSet) == 0x30, "sizeof(hclTransformSet)");
static_assert(offsetof(hclTransformSet, m_transforms) == 0x10, "offsetof(hclTransformSet, m_transforms)");
static_assert(offsetof(hclTransformSet, m_inverseTransposes) == 0x20, "offsetof(hclTransformSet, m_inverseTransposes)");
