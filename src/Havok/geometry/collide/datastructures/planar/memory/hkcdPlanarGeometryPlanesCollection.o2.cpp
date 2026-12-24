// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <new>

// @f4 0x141f24170
namespace ns_hkcdPlanarGeometryPlanesCollection_weldPlanes {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20;
    uint8_t pad21[0xf];
    Object2* m30;
};

struct Object2
{
    void* m0;
    int m8;
    int mc;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object4
{
    uint8_t pad0[0x58];
    Object5* m58;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct StackObj30
{
    void* m0;
    int m8;
    unsigned int mc;
};

struct StackObj20
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap(void*, void*);
void* hkcdPlanarGeometryWeldUtil_weldPlanes(void*, void*, void*);
extern "C" __declspec(dllimport) Object4* __stdcall TlsGetValue(int);

void hkcdPlanarGeometryPlanesCollection_weldPlanes(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    StackObj30 tmp2;
    tmp2.m0 = 0;
    tmp2.m8 = 0;
    tmp2.mc = 0x80000000;
    tmp.m0 = 0;
    tmp.m8 = 0;
    tmp.mc = 0x80000000;
    hkcdPlanarGeometryWeldUtil_weldPlanes(&apArg1->m20, &tmp2, (apArg2 != 0 ? (void*)(apArg2) : (void*)(&tmp)));
    hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap(&apArg1->m20, &tmp2);
    Object2* value8 = apArg1->m30;
    if (value8 != 0)
    {
        int value4 = value8->mc;
        (&value8->m8)[0] = 0;
        if (value4 >= 0)
        {
            Object3* allocator = (Object3*)hkContainerHeapAllocator_s_alloc;
            void* data = value8->m0;
            int bytes = (value4 & 0x3fffffff) * 0x10;
            allocator->vf4(data, bytes);
        }
        (&value8->m0)[0] = 0;
        (&value8->mc)[0] = 0x80000000;
        Object4* result4 = (Object4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->vf2(value8, 0x30);
        (&apArg1->m30)[0] = 0;
    }
    int remapCount = tmp.mc;
    (&tmp.m8)[0] = 0;
    if (remapCount >= 0)
    {
        Object3* allocator = (Object3*)hkContainerHeapAllocator_s_alloc;
        void* data = tmp.m0;
        int bytes = (remapCount & 0x3fffffff) * 4;
        allocator->vf4(data, bytes);
    }
    (&tmp.m0)[0] = 0;
    (&tmp.mc)[0] = 0x80000000;
    int weldedCount = tmp2.mc;
    (&tmp2.m8)[0] = 0;
    if (weldedCount >= 0)
    {
        Object3* allocator = (Object3*)hkContainerHeapAllocator_s_alloc;
        void* data = tmp2.m0;
        int bytes = (weldedCount & 0x3fffffff) * 0x40;
        allocator->vf4(data, bytes);
    }
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_weldPlanes

// @f4 0x141f248c0
namespace ns_hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkcdPlanarGeometryWeldUtil_computeMappingBetweenPlaneSets(void*, void*, void*, int);

void hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets(Object2* apArg1, Object* apArg2, void* apArg3)
{
    hkcdPlanarGeometryWeldUtil_computeMappingBetweenPlaneSets(&apArg1->m20, &apArg2->m20, apArg3, 0xfffffff);
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_computeMappingBetweenPlaneSets

// @f4 0x141f29070
namespace ns_hkArray_int_hkContainerHeapAllocator_expandAt {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    __forceinline hkResult() {}
    __forceinline hkResult(hkResultEnum b) { m_enum = b; }
    __forceinline hkResult& operator=(hkResultEnum e) { m_enum = e; return *this; }
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const
    {
        return m_capacityAndFlags & 0x3fffffff;
    }

    __forceinline hkResult reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(Element));
        }
        return HK_SUCCESS;
    }

    __forceinline Element* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
    {
        const int newsize = numtoinsert + m_size;
        const int numtomove = m_size - index;
        if (newsize > getCapacity())
        {
            reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numtomove * sizeof(Element));
        m_size = newsize;
        return m_data + index;
    }
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    int* expandAt(int i, int n);
};

// src: PC_PDB_2019 0x141f29070
template <>
int* hkArray<int, hkContainerHeapAllocator>::expandAt(int i, int n)
{
    return _expandAt(hkContainerHeapAllocator_s_alloc, i, n);
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_expandAt

// @f4 0x141f29120
namespace ns_hkArray_expandBy_hkcdPlanarGeometryPlanesCollection {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    T* expandBy(int n);
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

namespace hkcdPlanarGeometryPrimitives { struct Plane { int64_t m_iEqn[4]; double m_dEqn[4]; }; }
typedef hkcdPlanarGeometryPrimitives::Plane GPlane;

// src: PC_PDB_2019 0x141f29120
template <>
GPlane* hkArray<GPlane, hkContainerHeapAllocator>::expandBy(int n) {
    const int oldSize = this->m_size;
    this->_reserve(hkContainerHeapAllocator::get(), oldSize + n);
    this->m_size += n;
    return this->m_data + oldSize;
}
}   // namespace ns_hkArray_expandBy_hkcdPlanarGeometryPlanesCollection

// @f4 0x141f291a0
namespace ns_hkArray_optimizeCapacity_hkcdPlanarGeometryPlanesCollection {
extern void* hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable
{
    void* entries;
    uint32_t count;
    uint32_t capacityBits;
};

void hkArray_optimizeCapacity_hkcdPlanarGeometryPlanesCollection(HashTable* table, uint32_t count, uint32_t grow)
{
    uint32_t newCapacity;
    if (grow != 0)
    {
        newCapacity = count + table->count;
    }
    else
    {
        uint32_t v = count - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, table, 0x40, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hkcdPlanarGeometryPlanesCollection

// @f4 0x141f29210
namespace ns_hkArray_reserve_hkcdPlanarGeometryPlanesCollection {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f29210 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f29210
template <>
hkResult hkArray<Elem, Alloc_141f29210>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f29210::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_hkcdPlanarGeometryPlanesCollection

// @f4 0x141f29270
namespace ns_hkInt64Vector4_set {
// addr: 0x141f29270
// src: Fallout standard vector store implementation

struct DataBlock_141f29270 {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};

void hkInt64Vector4_set(DataBlock_141f29270* dst, uint64_t rdx, uint64_t r8, uint64_t r9, uint64_t stack50)
{
    __m128i x0;
    x0.m128i_u64[0] = rdx;
    x0.m128i_u64[1] = r8;

    __m128i x1;
    x1.m128i_u64[0] = r9;
    x1.m128i_u64[1] = stack50;

    _mm_store_si128((__m128i*)&dst->v0, x0);
    _mm_store_si128((__m128i*)&dst->v2, x1);
}
}   // namespace ns_hkInt64Vector4_set

// @f4 0x141f29e70
namespace ns_hkArray_setSize_hkcdPlanarGeometryPlanesCollection {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f29e70 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[64];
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

// src: PC_PDB_2019 0x141f29e70
template <>
void hkArray<Elem, Alloc_141f29e70>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f29e70::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarGeometryPlanesCollection

// @f4 0x141f2a2a0
namespace ns_hkInt64Vector4_setUnsignedDiv {
struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkInt64Vector4
{
public:
    void setUnsignedDiv(const hkInt64Vector4& a, const hkInt64Vector4& b);

private:
    hkQuadUlong m_quad;
};

// src: PC_PDB_2019 0x141f2a2a0
void hkInt64Vector4::setUnsignedDiv(const hkInt64Vector4& a, const hkInt64Vector4& b)
{
    __declspec(align(16)) const unsigned __int64 quotients[4] = {
        a.m_quad.xy.m128i_u64[0] / b.m_quad.xy.m128i_u64[0],
        a.m_quad.xy.m128i_u64[1] / b.m_quad.xy.m128i_u64[1],
        a.m_quad.zw.m128i_u64[0] / b.m_quad.zw.m128i_u64[0],
        a.m_quad.zw.m128i_u64[1] / b.m_quad.zw.m128i_u64[1]
    };
    m_quad.xy = _mm_load_si128(reinterpret_cast<const __m128i*>(quotients));
    m_quad.zw = _mm_load_si128(reinterpret_cast<const __m128i*>(quotients + 2));
}
}   // namespace ns_hkInt64Vector4_setUnsignedDiv

// @f4 0x141f2a7b0
namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap {
void hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkcdPlanarGeometryPrimitives_Plane_hkContainerHeapAllocator_swap
