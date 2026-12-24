// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdPlanarGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x141f0f5e0
namespace ns_hkcdPlanarGeometry_collectUsedMaterialIds {
// Marks in a bit field every material id that a polygon of the geometry uses.

typedef unsigned int hkUint32;

class hkMemoryAllocator;

// src: Havok (class name)
struct hkContainerHeapAllocator;

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <class Array>
struct hkBitFieldStorage
{
    Array m_words;   // src: Havok
    int m_numBits;   // src: Havok
};

// src: Havok (class name)
template <class Storage>
class hkBitFieldBase
{
public:
    // Sets one bit.
    void set(int index)
    {
        m_storage.m_words[index >> 5] |= (1 << (index & 31));
    }

    Storage m_storage;   // src: Havok
};

// src: Havok (class name)
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >
{
};

// src: Havok (class name)
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

// src: Havok (class name)
template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

// src: Havok (class name)
class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

// src: Havok (class name)
class hkReferencedObject : public hkBaseObject
{
public:
    hkUint32 m_memSizeAndRefCount;
};

namespace hkcdPlanarGeometryPrimitives
{
    // src: RTTI (hkcdPlanarGeometryPrimitives::Collection<28>)
    template <int NBITS>
    class Collection : public hkReferencedObject
    {
    public:
        enum
        {
            IS_FREE_FLAG = 0x80000000,   // src: reasoned name
            END_FLAG = 0x40000000,       // src: reasoned name
            PADDING = 4                  // src: reasoned name
        };

        // Returns the address of the allocated element after the given one, or 0 when there is none.
        // src: reasoned name
        hkUint32 getNextElement(hkUint32 elementAddr) const
        {
            const hkUint32 maxAddr = m_storage.getSize() - PADDING;
            do
            {
                const hkUint32* element = &m_storage[elementAddr];
                if (!(element[0] & IS_FREE_FLAG))
                {
                    while (!(m_storage[elementAddr++] & END_FLAG))
                    {
                    }
                }
                else
                {
                    elementAddr += element[2];
                }
            } while (elementAddr < maxAddr && (m_storage[elementAddr] & IS_FREE_FLAG));
            return (elementAddr < maxAddr) ? elementAddr : 0;
        }

        hkArray<hkUint32, hkContainerHeapAllocator> m_storage;  // src: reasoned name
    };
}

// src: RTTI (class name)
class hkcdPlanarGeometryPolygonCollection : public hkcdPlanarGeometryPrimitives::Collection<28>
{
public:
    struct PolygonIdDiscriminant;
    typedef hkHandle<hkUint32, 0, PolygonIdDiscriminant> PolygonId;

    enum
    {
        INVALID_MATERIAL_ID = 0x0FFFFFFF,   // src: reasoned name
        MATERIAL_MASK = 0x1FFFFFFF          // src: reasoned name
    };

    // src: reasoned name
    PolygonId getFirstPolygonId() const
    {
        PolygonId id = { getNextElement(0) };
        return id;
    }

    // src: reasoned name
    PolygonId getNextPolygonId(PolygonId polygonId) const
    {
        PolygonId id = { getNextElement(polygonId.m_value) };
        return id;
    }

    // src: reasoned name
    hkUint32 getMaterialId(PolygonId polygonId) const
    {
        return m_storage[polygonId.m_value] & MATERIAL_MASK;
    }
};

class hkcdPlanarGeometryPlanesCollection;

// src: RTTI (class name)
class hkcdPlanarEntity : public hkReferencedObject
{
public:
    void* m_debugger;   // src: reasoned name
};

// src: RTTI (class name)
class hkcdPlanarGeometry : public hkcdPlanarEntity
{
public:
    void collectUsedMaterialIds(hkBitField& usedMatIdsOut) const;

    hkRefPtr<hkcdPlanarGeometryPlanesCollection> m_planes;     // src: PC_PDB_2019
    hkRefPtr<hkcdPlanarGeometryPolygonCollection> m_polys;     // src: PC_PDB_2019
};

// src: PC_PDB_2019 0x141f0f5e0
void hkcdPlanarGeometry::collectUsedMaterialIds(hkBitField& usedMatIdsOut) const
{
    for (hkcdPlanarGeometryPolygonCollection::PolygonId polygonId = m_polys->getFirstPolygonId(); polygonId.m_value;
         polygonId = m_polys->getNextPolygonId(polygonId))
    {
        const hkUint32 materialId = m_polys->getMaterialId(polygonId);
        if (materialId < hkcdPlanarGeometryPolygonCollection::INVALID_MATERIAL_ID)
        {
            usedMatIdsOut.set(materialId);
        }
    }
}
}   // namespace ns_hkcdPlanarGeometry_collectUsedMaterialIds

// @f4 0x141f15880
namespace ns_hkInt128Vector4_setMul_3_hkSimdInt_128_hkInt64Vector4 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_128_setMul(void*, void*, void*);

void hkInt128Vector4_setMul_3(Object2* apArg1, void* apArg2, Object* apArg3)
{
    hkSimdInt_128_setMul(apArg1, apArg2, apArg3->m0);
    hkSimdInt_128_setMul(&apArg1->m10, apArg2, apArg3->m8);
    hkSimdInt_128_setMul(&apArg1->m20, apArg2, apArg3->m10);
}
}   // namespace ns_hkInt128Vector4_setMul_3_hkSimdInt_128_hkInt64Vector4

// @f4 0x141f1f140
namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_setAndDontIncrementRefCount {
struct hkVector4d;
struct hkContainerHeapAllocator;

template <typename T, typename A>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void DestroyObject();

    union {
        uint32_t m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_sizeAndFlags;
        };
    };

    void removeReference()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffffu);
        } while ((uint32_t)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xffffu) == 0) {
            DestroyObject();
        }
    }
};

namespace hkcdPlanarGeometry {

struct VertexStorage : hkReferencedObject, hkArray<hkVector4d, hkContainerHeapAllocator> {
};

}  // namespace hkcdPlanarGeometry

template <typename T>
struct hkRefPtr {
    T* m_pntr;

    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f1f140
template <>
void hkRefPtr<hkcdPlanarGeometry::VertexStorage>::setAndDontIncrementRefCount(hkcdPlanarGeometry::VertexStorage* e)
{
    if (m_pntr != nullptr && m_pntr != e) {
        hkcdPlanarGeometry::VertexStorage* old = m_pntr;
        if (old->m_sizeAndFlags != 0) {
            old->removeReference();
        }
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarGeometry_VertexStorage_setAndDontIncrementRefCount

// @f4 0x141f1f980
namespace ns_hkcdMathErrorBoundsCalculator_Vector_setFlipSign {
// void hkcdMathErrorBoundsCalculator::Vector::setFlipSign(hkcdMathErrorBoundsCalculator::Vector const& v, hkVector4dComparison const& m)
// src: PC_PDB_2019 0x141f1f980
struct hkVector4d
{
    __m128d xy;
    __m128d zw;
};

struct hkVector4dComparison_141f1f980
{
    __m128d xy;
    __m128d zw;
};

struct Vector_141f1f980
{
    hkVector4d m_val;
    hkVector4d m_err;
    void hkcdMathErrorBoundsCalculator_Vector_setFlipSign(const Vector_141f1f980& v, const hkVector4dComparison_141f1f980& m);
};

void Vector_141f1f980::hkcdMathErrorBoundsCalculator_Vector_setFlipSign(const Vector_141f1f980& v, const hkVector4dComparison_141f1f980& m)
{
    const __m128i s0 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.xy), 63), 63);
    const __m128i s1 = _mm_slli_epi64(_mm_srli_epi64(_mm_castpd_si128(m.zw), 63), 63);
    m_val.xy = _mm_xor_pd(_mm_castsi128_pd(s0), v.m_val.xy);
    m_val.zw = _mm_xor_pd(_mm_castsi128_pd(s1), v.m_val.zw);
    m_err = v.m_err;
}
}   // namespace ns_hkcdMathErrorBoundsCalculator_Vector_setFlipSign

// @f4 0x141f1fa20
namespace ns_hkcdPlanarGeometryPrimitives_Collection_Block_setFree {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdPlanarGeometryPrimitives
{
    namespace Collection_28
    {
        struct Block
        {
            uint32_t unknown000;
            uint32_t unknown004;
            uint32_t unknown008;
        };
    }
}

void hkcdPlanarGeometryPrimitives_Collection_Block_setFree(hkcdPlanarGeometryPrimitives::Collection_28::Block* object)
{
    uint32_t index = object->unknown008;
    object->unknown000 |= 0x80000000;
    index--;
    ((&object->unknown000)[index]) |= 0x80000000;
}
}   // namespace ns_hkcdPlanarGeometryPrimitives_Collection_Block_setFree

// @f4 0x141f1faa0
namespace ns_hkSimdInt_128_setFromUint64 {
struct Object {
    uint64_t first;
    uint64_t second;
};

void hkSimdInt_128_setFromUint64(Object* out, uint64_t value)
{
    uint64_t stored = value;
    __m128i v = _mm_loadl_epi64((__m128i*)&stored);
    v = _mm_unpacklo_epi64(v, _mm_setzero_si128());
    _mm_store_si128((__m128i*)out, v);
}
}   // namespace ns_hkSimdInt_128_setFromUint64

// @f4 0x141f1fac0
namespace ns_hkTransformd_setIdentity {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkRotationd
{
public:
    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

class hkTransformd
{
public:
    void setIdentity();

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

extern const hkVector4d g_vectordConstants_29_xy_m128d_f64_0;
extern const hkVector4d g_vectordConstants_30_xy_m128d_f64_0;
extern const hkVector4d g_vectordConstants_31_xy_m128d_f64_0;

// src: PC_PDB_2019 0x141f1fac0
void hkTransformd::setIdentity()
{
    m_rotation.m_col0 = g_vectordConstants_29_xy_m128d_f64_0;
    m_rotation.m_col1 = g_vectordConstants_30_xy_m128d_f64_0;
    m_rotation.m_col2 = g_vectordConstants_31_xy_m128d_f64_0;
    m_translation.m_quad.xy = _mm_setzero_pd();
    m_translation.m_quad.zw = _mm_setzero_pd();
}
}   // namespace ns_hkTransformd_setIdentity

// @f4 0x141f1fb10
namespace ns_hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkcdPlanarGeometryPolygonCollection
{
struct Polygon
{
    uint32_t m_materialId;
    uint32_t m_posCellId;
    uint32_t m_negCellId;
    uint32_t m_supportId;
};
}

void hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId(hkcdPlanarGeometryPolygonCollection::Polygon* const object, int mtlId)
{
    object->m_materialId &= 0xe0000000;
    object->m_materialId |= mtlId & 0x1fffffff;
}
}   // namespace ns_hkcdPlanarGeometryPolygonCollection_Polygon_setMaterialId

// @f4 0x141f20820
namespace ns_hkSimdInt_256_setShiftLeft {
void hkSimdInt_128_setShiftLeft(__m128i* output, const __m128i* input, uint32_t count);
void hkSimdInt_128_setShiftRight(__m128i* output, const __m128i* input, uint32_t count);

struct WideValue {
    __m128 low;
    __m128 high;
};

struct WideIntValue {
    __m128i low;
    __m128i high;
};

struct Work {
    __m128i first;
    __m128i second;
    __m128i part0;
    __m128i part1;
};

void hkSimdInt_256_setShiftLeft(WideIntValue* result, const WideValue* value, int shift)
{
    Work work;
    int count;
    __m128 v0 = _mm_load_ps((const float*)&value->low);
    __m128 v1 = _mm_load_ps((const float*)&value->high);

    _mm_store_ps((float*)&work.part0, v0);
    _mm_store_si128(&work.part1, _mm_castps_si128(v1));

    if (shift > 128) {
        count = shift - 128;
        if (shift > count) {
            work.part0 = work.part1;
            work.part1 = _mm_setzero_si128();
        }
    } else {
        count = shift;
    }

    hkSimdInt_128_setShiftLeft(&work.second, &work.part0, count);
    hkSimdInt_128_setShiftRight(&work.first, &work.part1, 128 - count);
    result->low = _mm_or_si128(work.first, work.second);
    hkSimdInt_128_setShiftLeft(&result->high, &work.part1, count);
}
}   // namespace ns_hkSimdInt_256_setShiftLeft

// @f4 0x141f20f30
namespace ns_hkArray_setSize_hkcdPlanarGeometry {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f20f30 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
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

// src: PC_PDB_2019 0x141f20f30
template <>
void hkArray<Elem, Alloc_141f20f30>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f20f30::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarGeometry

// @f4 0x141f20f90
namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_int_hkIntVector {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

class hkIntVector
{
public:
    __m128i m_quad;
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
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141f20f90
template <>
void hkArray<hkIntVector, hkContainerHeapAllocator>::setSize(int size, const hkIntVector& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkIntVector));
    }
    int count = size - m_size;
    hkIntVector* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        new (dest + i) hkIntVector(fill);
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkIntVector_hkContainerHeapAllocator_setSize_int_hkIntVector
