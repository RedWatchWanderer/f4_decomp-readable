// Functions of Havok/cloth/cloth/operator/bonespaceskin/hclBoneSpaceSkinOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141f80260
namespace ns_hclBoneSpaceSkinOperator_ctor_hclOperatorType {
extern "C" void* hclOperator_vftable;
extern "C" void hkStringPtr_ctor_char(void* self, const char* s);
extern "C" void* hkStringPtr_operator_assign_char(void* self, const char* s);

struct hkStringPtr {
    const char* m_stringAndFlag;
    hkStringPtr(const char* s) { hkStringPtr_ctor_char(this, s); }
    hkStringPtr& operator=(const char* s) { hkStringPtr_operator_assign_char(this, s); return *this; }
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    uint32_t m_capacityAndFlags;
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
};

struct hclOperator {
    virtual void Dummy() {}
    uint32_t m_memSizeAndFlags;
    uint32_t m_pad;
    hkStringPtr m_name;
    int m_type;

    hclOperator(int type) : m_memSizeAndFlags(0xffff0001), m_name(0), m_type(type) {
        ((void**)this)[0] = &hclOperator_vftable;
    }
};

struct hclBoneSpaceDeformer {
    hkArray<uint8_t> m_fourBlendEntries;
    hkArray<uint8_t> m_threeBlendEntries;
    hkArray<uint8_t> m_twoBlendEntries;
    hkArray<uint8_t> m_oneBlendEntries;
    hkArray<uint8_t> m_controlBytes;
    uint64_t m_pad;
};

class hclBoneSpaceSkinOperator : public hclOperator {
public:
    virtual void Dummy() {}
    hkArray<uint16_t> m_transformSubset;
    uint32_t m_outputBufferIndex;
    uint32_t m_transformSetIndex;
    hclBoneSpaceDeformer m_boneSpaceDeformer;

    hclBoneSpaceSkinOperator(int type);
};

hclBoneSpaceSkinOperator::hclBoneSpaceSkinOperator(int type)
    : hclOperator(type)
    , m_outputBufferIndex(0)
    , m_transformSetIndex(0)
{
    m_name = "Skin Operator";
}
}   // namespace ns_hclBoneSpaceSkinOperator_ctor_hclOperatorType

// @f4 0x141f80330
namespace ns_hclBoneSpaceSkinOperator_dtor {
// src: RTTI (class names)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

void hkStringPtr_dtor(void* p) throw();

struct hkStringPtr_dtor_
{
    ~hkStringPtr_dtor_() throw();
    void* data;
};

struct Member_hclBoneSpaceDeformer_dtor
{
    ~Member_hclBoneSpaceDeformer_dtor() throw();
    char pad[0x10];
};

struct ByteArray
{
    ~ByteArray() throw()
    {
        count = 0;
        const uint32_t capacity = capacityAndFlags;
        if ((int32_t)capacity >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    void* data;                 // 0x20
    int count;                  // 0x28
    uint32_t capacityAndFlags;  // 0x2c
};

class hclOperator : public hkBaseObject
{
public:
    virtual ~hclOperator() throw() {}

    char pad08[8];
    hkStringPtr_dtor_ name;     // 0x10
    char pad18[8];
};

class hclBoneSpaceSkinOperator : public hclOperator
{
public:
    virtual ~hclBoneSpaceSkinOperator() throw();

    ByteArray array;          // 0x20
    char pad30[8];
    Member_hclBoneSpaceDeformer_dtor member;        // 0x38
};

// src: RTTI (class name)
hclBoneSpaceSkinOperator::~hclBoneSpaceSkinOperator() throw()
{
}
}   // namespace ns_hclBoneSpaceSkinOperator_dtor

// @f4 0x141f803c0
namespace ns_hclBoneSpaceSkinOperator_getTransformSetUsage {
// src: RTTI (hclBoneSpaceSkinOperator) and Havok Cloth's operator shape. Virtual slot 8: registers which transforms
// of the transform set (+0x34) the operator reads: each listed bone index when the subset (+0x20) is non-empty,
// otherwise everything the member at +0x38 describes. Real Havok names unknown.

struct hclTransformSetUsage;
void hclTransformSetUsageTracker_flagTransformRead(hclTransformSetUsage* usage, uint32_t transformSetIndex, uint32_t transformIndex,
                   uint32_t flags);

// src: Havok (hkArray<T>)
template <class T>
struct hkArray141f803c0
{
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct Skinning
{
    void hclBoneSpaceDeformer_flagTransformsRead(hclTransformSetUsage* usage, uint32_t transformSetIndex);
};

// src: RTTI (hclBoneSpaceSkinOperator)
class hclBoneSpaceSkinOperator
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void UpdateTransformUsage(hclTransformSetUsage* usage);   // slot 8

    char unk08[0x20 - 0x08];
    hkArray141f803c0<uint16_t> m_transformSubset;   // 20
    uint32_t unk30;                                // 30
    uint32_t m_transformSetIndex;                  // 34
    Skinning m_skinning;                  // 38
};

void hclBoneSpaceSkinOperator::UpdateTransformUsage(hclTransformSetUsage* usage)
{
    const int numTransforms = m_transformSubset.getSize();
    if (numTransforms > 0) {
        for (int i = 0; i < numTransforms; i++)
            hclTransformSetUsageTracker_flagTransformRead(usage, m_transformSetIndex, m_transformSubset[i], 0);
    } else {
        m_skinning.hclBoneSpaceDeformer_flagTransformsRead(usage, m_transformSetIndex);
    }
}
}   // namespace ns_hclBoneSpaceSkinOperator_getTransformSetUsage
