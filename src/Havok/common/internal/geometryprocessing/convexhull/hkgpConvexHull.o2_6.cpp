// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141818be0
namespace ns_hkgpConvexHull_buildIndices {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x4];
    float m4; // +0x4
    uint8_t pad8[0x1e6];
    unsigned char m1ee; // +0x1ee
};

void hkgpConvexHullImpl_buildIndices_hkgpConvexHullImpl_PositionAsTransform(void*, float, unsigned char);

void hkgpConvexHull_buildIndices(Object* apArg1, float apArg2, unsigned char apArg3, Tag)
{
    if (apArg3 != 0)
    {
        apArg1->m10->m1ee = 0;
    }
    apArg1->m10->m4 = apArg2;
    hkgpConvexHullImpl_buildIndices_hkgpConvexHullImpl_PositionAsTransform(apArg1->m10, apArg2, apArg3);
}
}   // namespace ns_hkgpConvexHull_buildIndices

// @f4 0x141818c40
namespace ns_hkgpConvexHull_buildMassProperties {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull(void*, void*);

void* hkgpConvexHull_buildMassProperties(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_buildMassProperties_hkgpConvexHull(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_buildMassProperties

// @f4 0x141818c70
namespace ns_hkgpConvexHull_hasMassProperties {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
};

struct Object3
{
    unsigned char m0; // +0x0
};


void* hkgpConvexHull_hasMassProperties(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m10->m1ec;
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_hasMassProperties

// @f4 0x141818c90
namespace ns_hkgpConvexHull_hasValidMassProperties {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1ec];
    unsigned char m1ec; // +0x1ec
    unsigned char m1ed; // +0x1ed
};

struct Object3
{
    unsigned char m0; // +0x0
};


Object3* hkgpConvexHull_hasValidMassProperties(Object* apArg1, Object3* apArg2)
{
    if (apArg1->m10->m1ec != 0)
    {
        if (apArg1->m10->m1ed == 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
    }
    apArg2->m0 = 0;
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_hasValidMassProperties

// @f4 0x141818d90
namespace ns_hkgpConvexHull_isPointInside {
struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    void* inner;
};

bool hkgpConvexHullImpl_isPointInside(void* inner, void* arg, bool flag, float value);

bool* hkgpConvexHull_isPointInside(Holder* holder, bool* result, void* arg, bool flag, float value)
{
    bool r = hkgpConvexHullImpl_isPointInside(holder->inner, arg, flag != 0, value);
    *result = r;
    return result;
}
}   // namespace ns_hkgpConvexHull_isPointInside

// @f4 0x141818dd0
namespace ns_hkgpConvexHull_clipLine {
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    char m_bool;
};

class hkVector4f { public: __m128 m_quad; };

class hkgpConvexHullImpl
{
public:
    bool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
};

class hkReferencedObject { public: virtual ~hkReferencedObject(); int m_a; int m_b; };

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const;
    hkgpConvexHullImpl* m_data;
};

// src: PC_PDB_2019 0x141818dd0
hkBool hkgpConvexHull::clipLine(const hkVector4f& a, const hkVector4f& b, float& t0, float& t1, float epsilon) const
{
    return m_data->clipLine(a, b, t0, t1, epsilon);
}
}   // namespace ns_hkgpConvexHull_clipLine

// @f4 0x141818f50
namespace ns_hkgpConvexHull_getConfiguration {
// hkgpConvexHull_getConfiguration: returns the 64-bit value stored at offset 0x10 of its object.
struct Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkgpConvexHull_getConfiguration(Scaleform_ArrayDataBase_GetCapacity_GFx_ButtonDef_Object *object)
{
    return object->unk10;
}
}   // namespace ns_hkgpConvexHull_getConfiguration

// @f4 0x141818f60
namespace ns_hkgpConvexHull_getDimensions {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x1e0];
    int m1e0; // +0x1e0
};


int hkgpConvexHull_getDimensions(Object* apArg1)
{
    return apArg1->m10->m1e0;
}
}   // namespace ns_hkgpConvexHull_getDimensions

// @f4 0x14181fae0
namespace ns_hkgpConvexHullImpl_classify_hkgpConvexHullImpl_PositionAsSource {
// src: PC_PDB_2019 0x14181fae0

typedef float hkReal;

class hkSimdFloat32
{
public:
    void setZero() { m_real = _mm_setzero_ps(); }
    void store1(hkReal* p) const { _mm_store_ss(p, m_real); }

    void operator=(const hkSimdFloat32& v) { m_real = v.m_real; }

    void setMin(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_min_ps(a.m_real, b.m_real); }
    void setMax(const hkSimdFloat32& a, const hkSimdFloat32& b) { m_real = _mm_max_ps(a.m_real, b.m_real); }

    void setAbs(const hkSimdFloat32& a)
    {
        m_real = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(a.m_real), 1), 1));
    }

    hkReal getReal() const { hkReal r; _mm_store_ss(&r, m_real); return r; }

    int operator<(const hkSimdFloat32& r) const { return _mm_ucomilt_ss(m_real, r.m_real); }
    int operator>(const hkSimdFloat32& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

class hkVector4f
{
public:
    void setMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }

    void setXYZ_W(const hkVector4f& xyz, const hkVector4f& w)
    {
        m_quad = _mm_shuffle_ps(xyz.m_quad, _mm_unpackhi_ps(xyz.m_quad, w.m_quad), _MM_SHUFFLE(3, 0, 1, 0));
    }

    hkSimdFloat32 horizontalAdd4() const
    {
        const __m128 sum0 = _mm_add_ps(_mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 0, 3, 2)), m_quad);
        hkSimdFloat32 r;
        r.m_real = _mm_add_ps(_mm_shuffle_ps(sum0, sum0, _MM_SHUFFLE(2, 3, 0, 1)), sum0);
        return r;
    }

    // plane . (p.x, p.y, p.z, 1)
    hkSimdFloat32 dot4xyz1(const hkVector4f& p) const
    {
        hkVector4f t;
        t.setMul(p, *this);
        t.setXYZ_W(t, *this);
        return t.horizontalAdd4();
    }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    // Names reasoned from the classification logic below.
    enum Side
    {
        INPLANE  = 0,
        ABOVE    = 1,
        BELOW    = 2,
        CROSSING = 3
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* next() const { return m_next; }
        Vertex* prev() const { return m_prev; }

        Vertex*        m_next;      // 0x00
        Vertex*        m_prev;      // 0x08
        hkVector4f     m_source;    // 0x10
        int            iUnknown20;  // 0x20
        int            iUnknown24;  // 0x24
        int            iUnknown28;  // 0x28
        mutable hkReal m_scratch;   // 0x2C
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const Vertex* v) { return v->m_source; }
    };

    template <typename POSITION>
    hkgpConvexHull::Side classify(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const;

    void*   pConfig00;      // 0x00
    void*   pConfig08;      // 0x08
    void*   m_hull;         // 0x10
    void*   pMesh18;        // 0x18
    void*   pMesh20;        // 0x20
    void*   pMesh28;        // 0x28
    Vertex* m_firstVertex;  // 0x30 (m_mesh vertex list head)
};

template <>
hkgpConvexHull::Side hkgpConvexHullImpl::classify<hkgpConvexHullImpl::PositionAsSource>(const hkVector4f& plane, const hkSimdFloat32& thickness, int* counts, hkSimdFloat32* bounds) const
{
    hkSimdFloat32 tmpbounds[2];
    if (!bounds)
        bounds = tmpbounds;
    counts[0] = counts[1] = 0;
    bounds[0].setZero();
    bounds[1].setZero();

    for (const Vertex* v = m_firstVertex; v; v = v->next())
    {
        const hkSimdFloat32 d = plane.dot4xyz1(PositionAsSource::get(v));
        if (!v->prev())
        {
            bounds[0] = d;
            bounds[1] = d;
        }
        else
        {
            bounds[0].setMin(d, bounds[0]);
            bounds[1].setMax(d, bounds[1]);
        }

        hkSimdFloat32 absD;
        absD.setAbs(d);
        if (absD < thickness)
        {
            v->m_scratch = 0.0f;
        }
        else
        {
            d.store1(&v->m_scratch);
            hkSimdFloat32 zero;
            zero.setZero();
            if (d > zero)
                counts[0]++;
            else
                counts[1]++;
        }
    }

    if (counts[0] && counts[1])
        return hkgpConvexHull::CROSSING;
    if (counts[1] > counts[0])
        return hkgpConvexHull::BELOW;
    return counts[0] ? hkgpConvexHull::ABOVE : hkgpConvexHull::INPLANE;
}
}   // namespace ns_hkgpConvexHullImpl_classify_hkgpConvexHullImpl_PositionAsSource

// @f4 0x14181fe90
namespace ns_hkArrayUtil_destruct_hkArray_int_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x14181fe90
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181fe90
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkArray_int_hkContainerHeapAllocator

// @f4 0x14181ff10
namespace ns_hkArrayUtil_destruct_hkArray_hkVector4f_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x14181ff10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkVector4f
{
	char m_pad[16];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14181ff10
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<hkVector4f, hkContainerHeapAllocator> >(
	hkArray<hkVector4f, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkArray_hkVector4f_hkContainerHeapAllocator

// @f4 0x14181ffc0
namespace ns_hkAlgorithm_explicitStackQuickSort_hkgpConvexHull_2 {
// src: PC_PDB_2019 0x14181ffc0

void __cdecl f4_14181ffc0(uint32_t* arr, int count) {
    if (count <= 1) {
        return;
    }
    uint32_t* loStack[64];
    uint32_t* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = arr + (count - 1);

    do {
        uint32_t* lo = loStack[sp];
        uint32_t* hi = hiStack[sp];
        for (;;) {
            uint32_t* i = lo;
            uint32_t* j = hi;
            uint32_t pivot = lo[(hi - lo) >> 1];
            do {
                while (*i < pivot) {
                    ++i;
                }
                while (pivot < *j) {
                    --j;
                }
                if (j >= i) {
                    if (j != i) {
                        uint32_t tmp = *j;
                        *j = *i;
                        *i = tmp;
                    }
                    --j;
                    ++i;
                }
            } while (i <= j);

            if (lo < j) {
                if (i < hi) {
                    if ((hi - i) > (j - lo)) {
                        loStack[sp] = i;
                        hiStack[sp] = hi;
                        ++sp;
                        hi = j;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = j;
                        ++sp;
                        lo = i;
                    }
                    continue;
                }
                hi = j;
                continue;
            }
            if (i < hi) {
                lo = i;
                continue;
            }
            break;
        }
        --sp;
    } while (sp >= 0);
}
}   // namespace ns_hkAlgorithm_explicitStackQuickSort_hkgpConvexHull_2

// @f4 0x141829c70
namespace ns_hkArray_EdgeData_hkContainerTempAllocator_expandOne {
struct Object
{
    __m128 unk00;
    __m128 unk10;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};

extern void* hkContainerTempAllocator_s_alloc;
extern __m128 g_vectorfConstants_34_m128_f32_0;
void hkArrayUtil_reserveMore(void*,void*,int);

Object* hkArray_EdgeData_hkContainerTempAllocator_expandOne(EntryArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, (void*)array, 0x20);

    Object* entry = array->data + array->size;
    if (entry != 0)
    {
        entry->unk00 = _mm_setzero_ps();
        entry->unk10 = g_vectorfConstants_34_m128_f32_0;
    }

    return array->data + array->size++;
}
}   // namespace ns_hkArray_EdgeData_hkContainerTempAllocator_expandOne

// @f4 0x141829ce0
namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_expandOne {
// src: PC_PDB_2019 0x141829ce0

class hkMemoryAllocator;

extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int numElem);
};

struct hkgpConvexHullImpl {
    struct SortedEdge {
        char data[0x18];
    };
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
struct hkArray : hkArrayBase<T> {
    T& expandOne() {
        if (this->m_size == (this->m_capacityAndFlags & 0x3FFFFFFF)) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, static_cast<int>(sizeof(T)));
        }
        return this->m_data[this->m_size++];
    }
};

template hkgpConvexHullImpl::SortedEdge&
hkArray<hkgpConvexHullImpl::SortedEdge, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkgpConvexHullImpl_SortedEdge_hkContainerHeapAllocator_expandOne

// @f4 0x141829d30
namespace ns_hkArray_hkSphere_hkContainerTempAllocator_expandOne {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSphere
{
    hkVector4f m_pos;
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {};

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

// src: PC_PDB_2019 0x141829d30
template <>
hkSphere& hkArray<hkSphere, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkSphere));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkSphere_hkContainerTempAllocator_expandOne

// @f4 0x141829d80
namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_expandOne {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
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

// src: PC_PDB_2019 0x141829d80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerTempAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerTempAllocator_s_alloc, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkVector4f_hkContainerTempAllocator_expandOne

// @f4 0x14182e110
namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern __m128 g_vectorfConstants_2_m128_f32_0;

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

namespace
{
    struct VertexInfo
    {
        int field00;
        uint8_t field04[0x2c];
    };
}

template <class T, class A>
class hkArray
{
public:
    void setSize(int size);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x14182e110
template <>
void hkArray<VertexInfo, hkContainerHeapAllocator>::setSize(int size)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, size < doubled ? doubled : size, 0x30);
    }
    int count = size - m_size;
    __int64 remaining = count;
    VertexInfo* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
            {
                dst->field00 = 0;
                *(__m128*)((uint8_t*)dst + 0x10) = g_vectorfConstants_2_m128_f32_0;
            }
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace ns_hkArray_VertexInfo_hkContainerHeapAllocator_setSize

// @f4 0x14182ec10
namespace ns_hkGeometryProcessing_tetrahedronVolume6 {
void hkMatrix3f_getDeterminant(__m128* diffs, void* object);

void* hkGeometryProcessing_tetrahedronVolume6(void* object, __m128* base, __m128* a, __m128* b, __m128* d)
{
    __m128 diffs[3];
    diffs[0] = _mm_sub_ps(*a, *base);
    diffs[1] = _mm_sub_ps(*b, *base);
    diffs[2] = _mm_sub_ps(*d, *base);
    hkMatrix3f_getDeterminant(diffs, object);
    return object;
}
}   // namespace ns_hkGeometryProcessing_tetrahedronVolume6

// @f4 0x14182ee10
namespace ns_hkgpConvexHullImpl_translateInertia {
class hkVector4f { public: __m128 m_quad; };
class hkSimdFloat32 { public: __m128 m_real; };

struct PackedVector3;
void AccumulateScaledPackedVector3(PackedVector3* apOut, const __m128* apScale, const PackedVector3* apIn);

class hkMatrix3f
{
public:
	void setCrossSkewSymmetric(const hkVector4f& r);
	void setMul(const hkMatrix3f& a, const hkMatrix3f& b);
	void transpose();
	void sub(const hkMatrix3f& m);  // subtract
	hkVector4f m_col0, m_col1, m_col2;
};

class hkgpConvexHullImpl
{
public:
	static void translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia);
};

// src: PC_PDB_2019 0x14182ee10
void hkgpConvexHullImpl::translateInertia(const hkSimdFloat32& mass, const hkVector4f& oldcom, const hkVector4f& newcom, hkMatrix3f& inertia)
{
	hkMatrix3f b, q, a, w;
	a.setCrossSkewSymmetric(oldcom);
	b.setCrossSkewSymmetric(newcom);
	q.setMul(a, a);
	w.setMul(b, b);
	w.transpose();
	q.sub(w);
	AccumulateScaledPackedVector3(reinterpret_cast<PackedVector3*>(&inertia), &mass.m_real, reinterpret_cast<const PackedVector3*>(&q));
}
}   // namespace ns_hkgpConvexHullImpl_translateInertia
