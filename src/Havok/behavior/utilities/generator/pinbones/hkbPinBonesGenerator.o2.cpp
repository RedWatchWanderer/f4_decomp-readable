// Functions of Havok/behavior/utilities/generator/pinbones/hkbPinBonesGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141f51b00
namespace ns_hkMath_quadReciprocal_hkbPinBonesGenerator {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbPinBonesGenerator(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hkbPinBonesGenerator

// @f4 0x141f51b20
namespace ns_hkMath_quadReciprocalSquareRoot_hkbPinBonesGenerator {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hkbPinBonesGenerator(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hkbPinBonesGenerator

// @f4 0x141f51b50
namespace ns_hkbPinBonesGenerator_ctor_void {
class hkbNode_ctor_hkbNodeType_ {
public:
    explicit hkbNode_ctor_hkbNodeType_(int nodeType) throw();
    virtual void Update();
protected:
    unsigned char nodeState[0x28];
    uint64_t flags;                 // 0x30
    unsigned char nodeTail[0x18];
};

class GeneratorState_hkbGeneratorPartitionInfo_ctor_void {
public:
    GeneratorState_hkbGeneratorPartitionInfo_ctor_void() throw();
private:
    unsigned char state[0x28];
};

// src: RTTI.
class hkbGenerator : public hkbNode_ctor_hkbNodeType_ {
protected:
    explicit hkbGenerator(int nodeType) throw() : hkbNode_ctor_hkbNodeType_(nodeType), output(0) {}
private:
    GeneratorState_hkbGeneratorPartitionInfo_ctor_void generatorState;
    void* output;
    unsigned char generatorPadding[8];
};

struct PinBonesFields {
    PinBonesFields() throw() : m_referenceFrameGenerator(0), m_pinnedGenerator(0), m_boneIndices(0) {}
    void* m_referenceFrameGenerator;    // 0x88
    void* m_pinnedGenerator;            // 0x90
    void* m_boneIndices;                // 0x98
};

struct Fraction {
    Fraction() throw() : value(1.0f) {}
    float value;                        // 0xa0
};

// src: RTTI.
class hkbPinBonesGenerator : public hkbGenerator {
public:
    hkbPinBonesGenerator();
private:
    PinBonesFields m_fields;
    float m_fraction;
};

// src: PC_PDB_2019 0x141f51b50
hkbPinBonesGenerator::hkbPinBonesGenerator()
    : hkbGenerator(0xd)
{
    m_fraction = 1.0f;
}
}   // namespace ns_hkbPinBonesGenerator_ctor_void

// @f4 0x141f51de0
namespace ns_hkbPinBonesGenerator_dtor {
// src: PC_PDB_2019 0x141f51de0 hkbPinBonesGenerator::~hkbPinBonesGenerator
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThis();
    long m_refDword;
    void removeReference() {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThis();
        }
    }
};

template <class T> class hkRefPtr {
public:
    T* m_pntr;
    ~hkRefPtr() {
        if (m_pntr) m_pntr->removeReference();
        m_pntr = 0;
    }
};

class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    char pad[0x88 - 0x10];
};
class hkbBoneIndexArray : public hkReferencedObject {};

class hkbPinBonesGenerator : public hkbGenerator {
public:
    virtual ~hkbPinBonesGenerator() throw();
    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;
    hkRefPtr<hkbGenerator> m_pinnedGenerator;
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;
    float m_fraction;
};

hkbPinBonesGenerator::~hkbPinBonesGenerator() throw()
{
}
}   // namespace ns_hkbPinBonesGenerator_dtor

// @f4 0x141f51f00
namespace ns_hkbPinBonesGenerator_collectBindables {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0(void*);
};

struct Object2
{
    uint8_t pad0[0x98];
    Object3* m98; // +0x98
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(Object*);
};


void hkbPinBonesGenerator_collectBindables(Object2* apArg1, Object* apArg2)
{
    apArg2->vf0(apArg1);
    if (apArg1->m98 != 0)
    {
        apArg1->m98->vf4(apArg2);
    }
}
}   // namespace ns_hkbPinBonesGenerator_collectBindables

// @f4 0x141f51f50
namespace ns_hkbPinBonesGenerator_getChildren {
extern "C" {
extern void* hkContainerHeapAllocator_s_alloc;
void __fastcall hkArrayUtil_reserve(void* result, void* alloc, void* arr, int reqCap, int elemSize);
}

struct ChildInfo {
    void* m_node;
    void* m_propertyBag;
    uint16_t m_flags;
    uint8_t m_syncToParent;
    uint8_t m_ignoreEvents;
    uint32_t pad14;
    ChildInfo() : m_node(0), m_propertyBag(0), m_flags(0), m_syncToParent(0), m_ignoreEvents(0) {}
};

__forceinline void construct(ChildInfo* p, int n) {
    for (int i = 0; i < n; ++i) {
        new (&p[i]) ChildInfo();
    }
}

struct ChildInfoArray {
    ChildInfo* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap + cap;
            int newCap = (cap2 > n) ? cap2 : n;
            int res;
            hkArrayUtil_reserve(&res, &hkContainerHeapAllocator_s_alloc, this, newCap, (int)sizeof(ChildInfo));
        }
        construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

struct ChildrenInfo {
    ChildInfoArray* m_childInfos;
};

struct Node {
    uint8_t pad00[0x88];
    void* m_childB;
    void* m_childA;

    void getChildren(int flags, ChildrenInfo& childrenInfo);
};

// Populates the child info list with the pin-bones generator's two child nodes.
// src: PC_PDB_2019 0x141f51f50
void Node::getChildren(int flags, ChildrenInfo& childrenInfo) {
    if (m_childA != 0 && m_childB != 0) {
        childrenInfo.m_childInfos->setSize(2);
        childrenInfo.m_childInfos->m_data[0].m_node = m_childA;
        childrenInfo.m_childInfos->m_data[1].m_node = m_childB;
        if (flags & 1) {
            childrenInfo.m_childInfos->m_data[0].m_syncToParent = 1;
        }
    }
}
}   // namespace ns_hkbPinBonesGenerator_getChildren
