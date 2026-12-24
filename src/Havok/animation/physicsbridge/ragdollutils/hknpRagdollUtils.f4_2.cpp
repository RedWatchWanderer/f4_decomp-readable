// Functions of Havok/animation/physicsbridge/ragdollutils/hknpRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419c42b0
namespace ns_hkaSkeleton_ctor_void {
// src: PC_PDB_2019 0x1419c42b0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkStringPtr
{
public:
    hkStringPtr();
    ~hkStringPtr();

    uint8_t data[0x8];
};

struct hkArray_short_hkContainerHeapAllocator
{
    hkArray_short_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaBone_hkContainerHeapAllocator
{
    hkArray_hkaBone_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkQsTransformf_hkContainerHeapAllocator
{
    hkArray_hkQsTransformf_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_float_hkContainerHeapAllocator
{
    hkArray_float_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkStringPtr_hkContainerHeapAllocator
{
    hkArray_hkStringPtr_hkContainerHeapAllocator() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27
{
    hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

struct hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810
{
    hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkaSkeleton : public hkReferencedObject
{
public:
    hkaSkeleton();

    hkStringPtr m_name;   // 10
    hkArray_short_hkContainerHeapAllocator m_parentIndices;   // 18 hkArray<short,hkContainerHeapAllocator>
    hkArray_hkaBone_hkContainerHeapAllocator m_bones;   // 28 hkArray<hkaBone,hkContainerHeapAllocator>
    hkArray_hkQsTransformf_hkContainerHeapAllocator m_referencePose;   // 38 hkArray<hkQsTransformf,hkContainerHeapAllocator>
    hkArray_float_hkContainerHeapAllocator m_referenceFloats;   // 48 hkArray<float,hkContainerHeapAllocator>
    hkArray_hkStringPtr_hkContainerHeapAllocator m_floatSlots;   // 58 hkArray<hkStringPtr,hkContainerHeapAllocator>
    hkArray_hkaSkeleton_LocalFrameOnBone_hkContainer_7a27 m_localFrames;   // 68 hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator>
    hkArray_hkaSkeleton_Partition_hkContainerHeapAll_6810 m_partitions;   // 78 hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator>
};

hkaSkeleton::hkaSkeleton()
    : m_name(), m_parentIndices(), m_bones(), m_referencePose(), m_referenceFloats(), m_floatSlots(), m_localFrames(), m_partitions()
{
}
}   // namespace ns_hkaSkeleton_ctor_void

// @f4 0x1419c49d0
namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_expandOne {
class hkBool
{
public:
    hkBool() : m_bool(0) {}

private:
    char m_bool;
};

class hkStringPtr
{
public:
    hkStringPtr();

private:
    const char* m_stringAndFlag;
};

class hkaBone
{
public:
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x1419c49d0
template <>
hkaBone& hkArray<hkaBone, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkaBone));
    new (m_data + m_size) hkaBone;
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkaBone_hkContainerHeapAllocator_expandOne
