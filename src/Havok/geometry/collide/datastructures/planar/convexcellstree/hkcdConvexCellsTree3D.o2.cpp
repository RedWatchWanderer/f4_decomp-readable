// Functions of Havok/geometry/collide/datastructures/planar/convexcellstree/hkcdConvexCellsTree3D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141fd5650
namespace ns_hkcdConvexCellsTree3D_ctor_hkcdPlanarGeometry_bool {
struct ConvexCellsTree3D {
    const void* vtable;
    uint8_t unk08[0x28 - 0x08];
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void hkcdConvexCellsTree_ctor_hkcdPlanarGeometry_hkcdConvexCellsTree3D(ConvexCellsTree3D* tree);

extern const char hkcdConvexCellsTree3D_vftable;

ConvexCellsTree3D* hkcdConvexCellsTree3D_ctor_hkcdPlanarGeometry_bool(ConvexCellsTree3D* tree, uint8_t flag, uint8_t flag2)
{
    hkcdConvexCellsTree_ctor_hkcdPlanarGeometry_hkcdConvexCellsTree3D(tree);
    tree->vtable = &hkcdConvexCellsTree3D_vftable;
    tree->unk40 = flag2;
    tree->unk38 = 0;
    tree->unk30 = 0;
    tree->unk28 = 0;
    return tree;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor_hkcdPlanarGeometry_bool

// @f4 0x141fd56a0
namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsTree3D_2 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char hkcdConvexCellsTree3D_vftable[];
void hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry(void*, void*, void*, void*);

void* hkcdConvexCellsTree3D_ctor_hkcdConvexCellsTree3D_2(Object* apArg1, void* apArg2, void* apArg3, Object2* apArg4)
{
    hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry(apArg1, apArg2, apArg3, apArg4);
    apArg1->m0 = hkcdConvexCellsTree3D_vftable;
    apArg1->m40 = apArg4->m40;
    apArg1->m28 = apArg4->m28;
    apArg1->m2c = apArg4->m2c;
    apArg1->m30 = apArg4->m30;
    apArg1->m34 = apArg4->m34;
    apArg1->m38 = apArg4->m38;
    apArg1->m3c = apArg4->m3c;
    return apArg1;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsTree3D_2

// @f4 0x141fd5700
namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry_bool {
extern uint8_t hkcdConvexCellsTree3D_vftable[];
extern void hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry(void);

uint64_t * hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry_bool(uint64_t *argument1,uint64_t argument2,uint64_t argument3,uint8_t argument4)
{
  hkcdConvexCellsTree_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry();
  *(uint8_t *)(argument1 + 8) = argument4;
  *argument1 = reinterpret_cast<uint64_t>(hkcdConvexCellsTree3D_vftable);
  argument1[5] = 0;
  argument1[6] = 0;
  argument1[7] = 0;
  return argument1;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsCollection_hkcdPlanarGeometry_bool

// @f4 0x141fd5750
namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsTree3D {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
    int m2c; // +0x2c
    int m30; // +0x30
    int m34; // +0x34
    int m38; // +0x38
    int m3c; // +0x3c
    unsigned char m40; // +0x40
};

extern unsigned char hkcdConvexCellsTree3D_vftable[];
void hkcdConvexCellsTree_ctor_hkcdConvexCellsTree3D(void*, void*);

void* hkcdConvexCellsTree3D_ctor_hkcdConvexCellsTree3D(Object* apArg1, Object2* apArg2)
{
    hkcdConvexCellsTree_ctor_hkcdConvexCellsTree3D(apArg1, apArg2);
    apArg1->m0 = hkcdConvexCellsTree3D_vftable;
    apArg1->m40 = apArg2->m40;
    apArg1->m28 = apArg2->m28;
    apArg1->m2c = apArg2->m2c;
    apArg1->m30 = apArg2->m30;
    apArg1->m34 = apArg2->m34;
    apArg1->m38 = apArg2->m38;
    apArg1->m3c = apArg2->m3c;
    return apArg1;
}
}   // namespace ns_hkcdConvexCellsTree3D_ctor_hkcdConvexCellsTree3D

// @f4 0x141fd57b0
namespace ns_hkcdConvexCellsTree3D_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};


extern unsigned char hkcdConvexCellsTree3D_vftable[];
void hkcdConvexCellsTree_dtor_hkcdConvexCellsTree3D(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkcdConvexCellsTree3D_dtor(Object* apArg1)
{
    apArg1->m0 = hkcdConvexCellsTree3D_vftable;
    if (apArg1->m20 != 0)
    {
        HkRemoveReference(apArg1->m20);
    }
    apArg1->m20 = 0;
    hkcdConvexCellsTree_dtor_hkcdConvexCellsTree3D(apArg1);
}
}   // namespace ns_hkcdConvexCellsTree3D_dtor

// @f4 0x141fdab70
namespace ns_hkMemoryAllocator_bufAlloc_hkcdConvexCellsTree3D {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc_hkcdConvexCellsTree3D(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkcdConvexCellsTree3D

// @f4 0x141fdac30
namespace ns_hkArrayUtil_destruct_hkcdConvexCellsTree3D {
// src: PC_PDB_2019 0x141fdac30

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

namespace hkTrait {
template <int N>
struct TraitBool {};
}

struct hkcdConvexCellsCollection {
    struct CellIdDiscriminant {};
};

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get(this).bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0>);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>) {
    for (int i = n - 1; i >= 0; --i) {
        t[i].~T();
    }
}

template void hkArrayUtil::destruct<hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator> >(
    hkArray<hkHandle<unsigned int, 0, hkcdConvexCellsCollection::CellIdDiscriminant>, hkContainerHeapAllocator>* t,
    int n,
    hkTrait::TraitBool<0>);
}   // namespace ns_hkArrayUtil_destruct_hkcdConvexCellsTree3D

// @f4 0x141fdacb0
namespace ns_hkInt64Vector4_getIndexOfMaxComponent_3 {
extern "C" const __m128 hkVector4fComparison_maskToComparison_28_hkcdConvexCellsTree3D;
extern "C" const unsigned char hkVector4Comparison_maskToFirstIndex_2[];

struct __declspec(align(32)) hkQuadUlong {
    __m128i m_quad[2];
};

class hkInt64Vector4
{
public:
    hkQuadUlong m_quad;

    template <int N>
    __int64 horizontalMax() const;

    template <int N>
    int getIndexOfMaxComponent() const;
};

// src: PC_PDB_2019 0x141fdacb0
template <>
int hkInt64Vector4::getIndexOfMaxComponent<3>() const
{
    __int64 hmax = horizontalMax<3>();
    int low = (int)hmax;
    int high = (int)(hmax >> 32);
    __m128i hmaxVec = _mm_set_epi32(high, low, high, low);

    __m128 cmp0 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[0], hmaxVec));
    __m128 cmp1 = _mm_castsi128_ps(_mm_cmpeq_epi32(m_quad.m_quad[1], hmaxVec));
    __m128 lo = _mm_shuffle_ps(cmp0, cmp1, 0x88);
    __m128 hi = _mm_shuffle_ps(cmp0, cmp1, 0xdd);
    __m128 eq = _mm_and_ps(hi, lo);
    __m128 masked = _mm_and_ps(eq, hkVector4fComparison_maskToComparison_28_hkcdConvexCellsTree3D);
    int mask = _mm_movemask_ps(masked);
    return hkVector4Comparison_maskToFirstIndex_2[mask];
}
}   // namespace ns_hkInt64Vector4_getIndexOfMaxComponent_3

// @f4 0x141fdae40
namespace ns_hkAlgorithm_quickSortRecursive_hkIntVector_int_int_u_int_hkIntVector_hkIntVector {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Math/Vector/hkIntVector.h, Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef unsigned int hkUint32;
typedef __m128i hkQuadUint;

class hkIntVector
{
public:
    hkQuadUint m_quad;
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkIntVector, hkUint32 (*)(const hkIntVector&, const hkIntVector&)>(
    hkIntVector* pArr, int d, int h, hkUint32 (*cmpLess)(const hkIntVector&, const hkIntVector&));
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkIntVector_int_int_u_int_hkIntVector_hkIntVector

// @f4 0x141fdd0e0
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_int {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fdd0e0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141fdd0e0
template <>
void hkArray<Elem, Alloc_141fdd0e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fdd0e0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_int

// @f4 0x141fdd1c0
namespace ns_hkcdConvexCellsTreeImpl_vectorLess {
struct hkIntVectorData
{
    __m128i values;     // three integer coordinates
};

// Sort order of the integer vertices in hkcdConvexCellsTree3D::computeCellVertices: by the third coordinate, then the second, then the first.
unsigned int hkcdConvexCellsTreeImpl_vectorLess(const hkIntVectorData& left, const hkIntVectorData& right)
{
    const __m128i leftValues = left.values;
    const __m128i rightValues = right.values;
    const int equalMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(rightValues, leftValues))) & 3;
    const int lessMask = _mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(rightValues, leftValues))) & 7;
    return (0xfaf8faf0u >> ((lessMask << 2) | equalMask)) & 1;     // the table holds the answer for every combination of the masks
}
}   // namespace ns_hkcdConvexCellsTreeImpl_vectorLess
