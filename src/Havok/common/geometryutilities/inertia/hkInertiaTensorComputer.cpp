// Functions of Havok/common/geometryutilities/inertia/hkInertiaTensorComputer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <cstdint>

// @f4 0x1417680d0
namespace ns_hkInertiaTensorComputer_shiftInertiaFromCom {
struct hkVector4f
{
    __m128 m_quad;
};

struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

void hkInertiaTensorComputer_shiftInertiaToCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia);

// src: PC_PDB_2019 0x1417680d0
void hkInertiaTensorComputer_shiftInertiaFromCom(const hkVector4f& arShift, const hkSimdFloat32& arMass, hkMatrix3f& arInertia)
{
    hkSimdFloat32 negatedMass;
    negatedMass.m_real = _mm_sub_ps(_mm_setzero_ps(), arMass.m_real);
    hkInertiaTensorComputer_shiftInertiaToCom(arShift, negatedMass, arInertia);
}
}   // namespace ns_hkInertiaTensorComputer_shiftInertiaFromCom

// @f4 0x141768100
namespace ns_scaleMassProperties {
struct VectorSource {
    __m128 values;
};

struct ScalarTarget {
    uint32_t unk00;
    float scalar;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

void hkMatrix3f_mul_hkSimdFloat32(void* target, VectorSource* source);

void scaleMassProperties(VectorSource* source, ScalarTarget* target)
{
    __m128 factor = _mm_set1_ps(target->scalar);
    __m128 product = _mm_mul_ps(factor, source->values);
    hkMatrix3f_mul_hkSimdFloat32(&target->unk20, source);
    _mm_store_ss(&target->scalar, product);
}
}   // namespace ns_scaleMassProperties

// @f4 0x141768c50
namespace ns_InternalInertiaTensorComputer_compGeometryAabb {
class hkVector4f {
public:
    __m128 m_quad;

    void setZero() {
        m_quad = _mm_setzero_ps();
    }

    void setNeg4(const hkVector4f& v) {
        __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
        m_quad = _mm_xor_ps(v.m_quad, signMask);
    }

    void setMax(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }

    void setMin(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }

    void setSub(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_sub_ps(a.m_quad, b.m_quad);
    }

    void setAdd(const hkVector4f& a, const hkVector4f& b) {
        m_quad = _mm_add_ps(a.m_quad, b.m_quad);
    }

    void mul(const hkVector4f& a) {
        m_quad = _mm_mul_ps(m_quad, a.m_quad);
    }

    void add(const hkVector4f& a) {
        m_quad = _mm_add_ps(m_quad, a.m_quad);
    }

    void setInterpolate(const hkVector4f& a, const hkVector4f& b, const hkVector4f& t) {
        __m128 diff = _mm_sub_ps(b.m_quad, a.m_quad);
        m_quad = _mm_add_ps(a.m_quad, _mm_mul_ps(diff, t.m_quad));
    }
};

extern const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern const hkVector4f g_vectorfConstants_18_m128_f32_0;

struct hkAabb {
    hkVector4f m_min;
    hkVector4f m_max;

    void setEmpty() {
        m_min.m_quad = g_vectorfConstants_33_m128_f32_0.m_quad;
        m_max.setNeg4(m_min);
    }

    void includePoint(const hkVector4f& point) {
        m_min.setMin(point, m_min);
        m_max.setMax(point, m_max);
    }

    void getCenter(hkVector4f& centerOut) const {
        centerOut.setInterpolate(m_min, m_max, g_vectorfConstants_18_m128_f32_0);
    }

    void getExtents(hkVector4f& extentsOut) const {
        extentsOut.setSub(m_max, m_min);
    }
};

struct InternalInertiaTensorComputer {
    static void compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut);
};

// src: PC_PDB_2019 0x141768c50
void InternalInertiaTensorComputer::compGeometryAabb(const float* vertices, int numVerts, int striding, hkVector4f& centerOut, hkVector4f& aabbExtentsOut) {
    centerOut.setZero();
    aabbExtentsOut.setZero();

    hkAabb aabb;
    aabb.setEmpty();

    const char* pVert = reinterpret_cast<const char*>(vertices);
    for (int i = 0; i < numVerts; ++i) {
        hkVector4f v;
        v.m_quad = _mm_load_ps(reinterpret_cast<const float*>(pVert));
        pVert += striding;
        aabb.includePoint(v);
    }

    if (numVerts != 0) {
        aabb.getCenter(centerOut);
        aabb.getExtents(aabbExtentsOut);
    }
}
}   // namespace ns_InternalInertiaTensorComputer_compGeometryAabb

// @f4 0x141768cd0
namespace ns_hkArrayUtil_construct_hkSimdFloat32 {
class hkSimdFloat32;

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x141768cd0
template void hkArrayUtil::construct<hkSimdFloat32>(hkSimdFloat32* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_construct_hkSimdFloat32

// @f4 0x141768ce0
namespace ns_hkArrayUtil_constructWithCopy_hkMassElement {
class hkVector4f
{
    __m128 m_quad;
};

class hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
};

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class Element>
    static void constructWithCopy(Element* elements, int count, const Element& value, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141768ce0
template <>
void hkArrayUtil::constructWithCopy<hkMassElement>(
    hkMassElement* elements, int count, const hkMassElement& value, hkTrait::TraitBool<0>)
{
    for (int index = 0; index < count; ++index)
        new (elements + index) hkMassElement(value);
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkMassElement

// @f4 0x141768d50
namespace ns_hkArrayUtil_destruct_hkSimdFloat32 {
class hkBaseObject
{
public:
    virtual void firstVirtualFunction();
};

// src: PC_PDB_2019 0x141768d50
void hkBaseObject::firstVirtualFunction()
{
}
}   // namespace ns_hkArrayUtil_destruct_hkSimdFloat32

// @f4 0x141768d60
namespace ns_hkSimdFloat32_div_0_0 {
void hkSimdFloat32_div_0_0(__m128* value, const __m128* divisor)
{
    *value = _mm_div_ps(*value, *divisor);
}
}   // namespace ns_hkSimdFloat32_div_0_0

// @f4 0x141768d70
namespace ns_hkSimdFloat32_getConstant_5 {
extern __m128 g_vectorfConstants_5_m128_f32_0;

__m128* hkSimdFloat32_getConstant_5(__m128* result)
{
    *result = g_vectorfConstants_5_m128_f32_0;
    return result;
}
}   // namespace ns_hkSimdFloat32_getConstant_5

// @f4 0x141768d80
namespace ns_hkSimdFloat32_getConstant_53 {
extern __m128 g_vectorfConstants_53_m128_f32_0;

__m128* hkSimdFloat32_getConstant_53(__m128* result)
{
    *result = g_vectorfConstants_53_m128_f32_0;
    return result;
}
}   // namespace ns_hkSimdFloat32_getConstant_53

// @f4 0x141768d90
namespace ns_hkAddByteOffsetConst_hkMassElement {
// hkAddByteOffsetConst_hkMassElement: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkMassElement(char* a, size_t b) {
    return a + b;
}
}   // namespace ns_hkAddByteOffsetConst_hkMassElement

// @f4 0x141768de0
namespace ns_hkSimdFloat32_setDiv_0_0 {
void hkSimdFloat32_setDiv_0_0(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_div_ps(*a, *b);
}
}   // namespace ns_hkSimdFloat32_setDiv_0_0

// @f4 0x141768df0
namespace ns_hkVector4f_setPermutation_4097 {
void hkVector4f_setPermutation_4097(__m128* dst, const __m128* src)
{
    *dst = _mm_shuffle_ps(*src, *src, 0x41);
}
}   // namespace ns_hkVector4f_setPermutation_4097

// @f4 0x141768e00
namespace ns_hkVector4f_setPermutation_4643 {
void hkVector4f_setPermutation_4643(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xE9);
}
}   // namespace ns_hkVector4f_setPermutation_4643

// @f4 0x141768e10
namespace ns_hkVector4f_setPermutation_8483 {
void hkVector4f_setPermutation_8483(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0xe6);
}
}   // namespace ns_hkVector4f_setPermutation_8483

// @f4 0x141768e20
namespace ns_hkVector4f_setPermutation_8721 {
void hkVector4f_setPermutation_8721(__m128* dst, const __m128* src) {
    *dst = _mm_shuffle_ps(*src, *src, 0x5a);
}
}   // namespace ns_hkVector4f_setPermutation_8721

// @f4 0x141768e30
namespace ns_hkVector4f_setSelect_9 {
struct Float4
{
    float x;
    float y;
    float z;
    float w;
};

extern const __m128 hkVector4fComparison_maskToComparison_36_hkInertiaTensorComputer;

void hkVector4f_setSelect_9(Float4* out, const Float4& a, const Float4& b)
{
    __m128 selector = hkVector4fComparison_maskToComparison_36_hkInertiaTensorComputer;
    __m128 first = _mm_load_ps(&a.x);
    __m128 fromSecond = _mm_andnot_ps(selector, _mm_load_ps(&b.x));
    __m128 fromFirst = _mm_and_ps(first, hkVector4fComparison_maskToComparison_36_hkInertiaTensorComputer);
    __m128 combined = _mm_or_ps(fromSecond, fromFirst);
    _mm_store_ps(&out->x, combined);
}
}   // namespace ns_hkVector4f_setSelect_9

// @f4 0x141768e50
namespace ns_hkVector4f_setSelect_10 {
// The 16-byte component mask the select uses.
extern __m128 hkVector4fComparison_maskToComparison_40_hkInertiaTensorComputer;

class hkVector4f {
public:
    __m128 m_quad;   // +0x00

    template <int MASK>
    void setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue);
};

template <int MASK>
void hkVector4f::setSelect(const hkVector4f& trueValue, const hkVector4f& falseValue)
{
    m_quad = _mm_or_ps(_mm_andnot_ps(hkVector4fComparison_maskToComparison_40_hkInertiaTensorComputer, falseValue.m_quad),
                       _mm_and_ps(trueValue.m_quad, hkVector4fComparison_maskToComparison_40_hkInertiaTensorComputer));
}

// src: PC_PDB_2019 0x141768e50
template void hkVector4f::setSelect<10>(const hkVector4f& trueValue, const hkVector4f& falseValue);
}   // namespace ns_hkVector4f_setSelect_10

// @f4 0x141768e70
namespace ns_hkVector4f_setSelect_12 {
void hkVector4f_setSelect_12(__m128* result, const __m128* a, const __m128* b)
{
    *result = _mm_shuffle_ps(*b, *a, 0xe4);
}
}   // namespace ns_hkVector4f_setSelect_12

// @f4 0x141768e80
namespace ns_hkSimdFloat32_sqrt_0_1 {
// addr: 0x141768e80
// src: reasoned from instruction sequence

struct hkSimdFloat32 { __m128 m_quad; };

hkSimdFloat32* hkSimdFloat32_sqrt_0_1(const hkSimdFloat32* in, hkSimdFloat32* out)
{
    __m128 v = _mm_load_ps((const float*)in);
    __m128 m = _mm_cmple_ps(v, _mm_setzero_ps());
    __m128 s = _mm_sqrt_ps(v);
    __m128& mask = m;
    out->m_quad = _mm_andnot_ps(mask, s);
    return out;
}
}   // namespace ns_hkSimdFloat32_sqrt_0_1

// @f4 0x141768ea0
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArray_hkSimdFloat32_hkContainerHeapAllocator_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_ctor

// @f4 0x141768ec0
namespace ns_hkArrayBase_hkSimdFloat32_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};


Object* hkArrayBase_hkSimdFloat32_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkArrayBase_hkSimdFloat32_ctor

// @f4 0x141768ee0
namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor {
// src: PDB 1.10.155
struct hkMassProperties
{
    float m_volume;
    float m_mass;
    __m128 m_centerOfMass;
    __m128 m_inertiaCol0;
    __m128 m_inertiaCol1;
    __m128 m_inertiaCol2;
};

// src: PDB 1.10.155
struct hkTransform
{
    __m128 m_rotationCol0;
    __m128 m_rotationCol1;
    __m128 m_rotationCol2;
    __m128 m_translation;
};

// src: PDB 1.10.155
struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransform m_transform;
};

// src: PDB 1.10.155
struct hkInplaceMassArray
{
    hkMassElement* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkMassElement m_storage[1];
};

extern __m128 g_vectorfConstants_29_m128_f32_0;
extern __m128 g_vectorfConstants_30_m128_f32_0;
extern __m128 g_vectorfConstants_31_m128_f32_0;

// hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor: initializes an inplace mass-element array.
hkInplaceMassArray* hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor(hkInplaceMassArray* thisArray, int size)
{
    thisArray->m_size = size;
    thisArray->m_capacityAndFlags = 0x80000001;
    thisArray->m_data = thisArray->m_storage;

    __m128 zero = _mm_setzero_ps();
    hkMassElement& element = thisArray->m_storage[0];
    element.m_properties.m_volume = 0.0f;
    element.m_properties.m_mass = 0.0f;
    element.m_properties.m_centerOfMass = zero;
    element.m_properties.m_inertiaCol0 = zero;
    element.m_properties.m_inertiaCol1 = zero;
    element.m_properties.m_inertiaCol2 = zero;
    element.m_transform.m_rotationCol0 = g_vectorfConstants_29_m128_f32_0;
    element.m_transform.m_rotationCol1 = g_vectorfConstants_30_m128_f32_0;
    element.m_transform.m_rotationCol2 = g_vectorfConstants_31_m128_f32_0;
    (&element.m_transform.m_translation)[0] = zero;

    return thisArray;
}
}   // namespace ns_hkInplaceArray_hkMassElement_1_hkContainerHeapAllocator_ctor

// @f4 0x141768f40
namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141768f40

extern "C" {
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
}

class hkVector4f
{
public:
    __m128 m_quad;
    __forceinline hkVector4f() {}
    __forceinline hkVector4f(const __m128& q) : m_quad(q) {}
    __forceinline void setZero() { m_quad = _mm_setzero_ps(); }
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    __forceinline void setZero() {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }
};

class hkRotationf : public hkMatrix3f
{
public:
    __forceinline void setIdentity() {
        m_col0.m_quad = g_vectorfConstants_29_m128_f32_0;
        m_col1.m_quad = g_vectorfConstants_30_m128_f32_0;
        m_col2.m_quad = g_vectorfConstants_31_m128_f32_0;
    }
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
    __forceinline hkTransformf() {
        m_rotation.setIdentity();
        m_translation.setZero();
    }
};

struct hkMassProperties
{
    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
    __forceinline hkMassProperties() {
        m_volume = 0.0f;
        m_mass = 0.0f;
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }
};

struct hkMassElement
{
    hkMassProperties m_properties;
    hkTransformf m_transform;
    __forceinline hkMassElement() : m_properties(), m_transform() {}
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArray(T* buffer, int size, int capacity)
        : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | 0x80000000)
    {
    }
};

template <typename T, unsigned int N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];

    hkInplaceArray(int size);
};

template <typename T, unsigned int N, typename Allocator>
hkInplaceArray<T, N, Allocator>::hkInplaceArray(int size)
    : hkArray<T, Allocator>(m_storage, size, N)
{
}

template hkInplaceArray<hkMassElement, 3, hkContainerHeapAllocator>::hkInplaceArray(int);
}   // namespace ns_hkInplaceArray_hkMassElement_3_hkContainerHeapAllocator_ctor

// @f4 0x141768fb0
namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141768fb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkSimdFloat32_hkContainerHeapAllocator_dtor
