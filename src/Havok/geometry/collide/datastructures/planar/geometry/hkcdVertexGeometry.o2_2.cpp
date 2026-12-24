// Functions of Havok/geometry/collide/datastructures/planar/geometry/hkcdVertexGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141fe9010
namespace ns_hkArray_pushBack_hkcdVertexGeometry {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
    template <typename T>
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
};

template <typename T, T N, typename D>
struct hkHandle
{
    T m_value;
};

namespace hkcdVertexGeometry
{
    struct VPolygonCollectionBase
    {
        struct VPolygonIdDiscriminant;
    };
}

template <typename T, typename Allocator>
struct hkArray
{
    void pushBack(const T& t);
    void pushBackUnchecked(const T& t)
    {
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

typedef hkHandle<unsigned int, 0, hkcdVertexGeometry::VPolygonCollectionBase::VPolygonIdDiscriminant> VPolygonId;

// src: PC_PDB_2019 0x141fe9010
template <>
void hkArray<VPolygonId, hkContainerHeapAllocator>::pushBack(const VPolygonId& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(VPolygonId));
    pushBackUnchecked(e);
}
}   // namespace ns_hkArray_pushBack_hkcdVertexGeometry

// @f4 0x141fe9060
namespace ns_hkArray_pushBack_hkcdVertexGeometry_2 {
// src: PC_PDB_2019 0x141fe9060
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdVertexGeometry { public: struct EdgeIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 4294967295u, hkcdVertexGeometry::EdgeIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdVertexGeometry_2

// @f4 0x141fe90b0
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::pushBack(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::pushBack(const hknpCollisionCacheRange& e);
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_pushBack

// @f4 0x141fe9110
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_pushBack {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h and hkArrayUtil.inl,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x14175a880 (the real name: void hkArray<class hknpCollisionCacheRange,struct hkContainerHeapAllocator>::pushBack(class hknpCollisionCacheRange const &)); 0x1414d7200 (hkArrayUtil::_reserveMore)

class hkBlockStreamBase
{
public:
    class Block;

    // src: Havok 2014.1.0 SDK, Common/Base/Container/BlockStream/hkBlockStreamBaseRange.h (HK_ALIGN16 on m_startBlock)
    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;
    };
};

// src: PDB 1.10.155 (hknpCollisionCacheRange derives from hkBlockStreamBase::Range)
class hknpCollisionCacheRange : public hkBlockStreamBase::Range
{
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void _pushBack(hkMemoryAllocator& alloc, const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t, hkTrait::TypeIsClass());
    m_size++;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    void pushBack(const T& e);
};

// hkArray<T, Allocator>::pushBack (src: PC_PDB_2019 0x14175a880); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::pushBack(const T& e)
{
    hkArrayBase<T>::_pushBack(AllocatorType().get(this), e);
}

template void hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator>::pushBack(const hknpCollisionCacheRange& e);
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_pushBack

// @f4 0x141fe9170
namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
    void pushBackImpl(const T& e) {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        ::new (static_cast<void*>(this->m_data + this->m_size)) T(e);
        this->m_size++;
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkIntVector { public: __m128 m_quad; };
struct hkcdIntAabb { hkIntVector m_min; hkIntVector m_max; };

// src: PC_PDB_2019 0x141fe9170
template <>
void hkArray<hkcdIntAabb, hkContainerHeapAllocator>::pushBack(const hkcdIntAabb& e) {
    pushBackImpl(e);
}
}   // namespace ns_hkArray_hkcdIntAabb_hkContainerHeapAllocator_pushBack

// @f4 0x141fe9220
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe9220 {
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141fe9220
template <>
hkResult hkArray<Elem, Alloc_141fe9220>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141fe9220::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_reserve

// @f4 0x141fe94b0
namespace ns_hkArray_setSize_hkcdVertexGeometry {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe94b0 {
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

// src: PC_PDB_2019 0x141fe94b0
template <>
void hkArray<Elem, Alloc_141fe94b0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe94b0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkcdVertexGeometry

// @f4 0x141fe9510
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe9510 {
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

// src: PC_PDB_2019 0x141fe9510
template <>
void hkArray<Elem, Alloc_141fe9510>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe9510::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_setSize

// @f4 0x141fe9570
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe9570 {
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

// src: PC_PDB_2019 0x141fe9570
template <>
void hkArray<Elem, Alloc_141fe9570>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe9570::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_setSize

// @f4 0x141fe95d0
namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe95d0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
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

// src: PC_PDB_2019 0x141fe95d0
template <>
void hkArray<Elem, Alloc_141fe95d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe95d0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_setSize

// @f4 0x141fe9630
namespace ns_hkArray_setSize_hkcdVertexGeometry_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141fe9630 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141fe9630
template <>
void hkArray<Elem, Alloc_141fe9630>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141fe9630::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkcdVertexGeometry_2

// @f4 0x141fe96b0
namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_swap {
void hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Edge_hkContainerHeapAllocator_swap

// @f4 0x141fe96e0
namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_swap {
void hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Line_hkContainerHeapAllocator_swap

// @f4 0x141fe9710
namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_swap {
void hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace ns_hkArray_hkcdVertexGeometry_Vertex_hkContainerHeapAllocator_swap

// @f4 0x141fe9740
namespace ns_hkPadSpu_hkcdVertexGeometryImpl_VertexPlanePair_val {
struct Obj
{
    void* f;
    void* hkPadSpu_hkcdVertexGeometryImpl_VertexPlanePair_val();
};

void* Obj::hkPadSpu_hkcdVertexGeometryImpl_VertexPlanePair_val()
{
    return f;
}
}   // namespace ns_hkPadSpu_hkcdVertexGeometryImpl_VertexPlanePair_val

// @f4 0x141fe9750
namespace ns_hkHandle_value_hkcdVertexGeometry {
// hkHandle_value_hkcdVertexGeometry: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_hkcdVertexGeometry(int* self)
{
    return *self;
}
}   // namespace ns_hkHandle_value_hkcdVertexGeometry

// @f4 0x141fe9760
namespace ns_hkHandle_value_hkcdVertexGeometry_2 {
// hkHandle_value_hkcdVertexGeometry_2: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_hkcdVertexGeometry_2(int* self)
{
    return *self;
}
}   // namespace ns_hkHandle_value_hkcdVertexGeometry_2

// @f4 0x141fe9770
namespace ns_hkHandle_value_hkcdVertexGeometry_3 {
// hkHandle_value_hkcdVertexGeometry_3: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_value_hkcdVertexGeometry_3(int* self)
{
    return *self;
}
}   // namespace ns_hkHandle_value_hkcdVertexGeometry_3

// @f4 0x141fe9780
namespace ns_hkHandle_valueUnchecked_hkcdVertexGeometry {
// hkHandle_valueUnchecked_hkcdVertexGeometry: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_hkcdVertexGeometry(int* self)
{
    return *self;
}
}   // namespace ns_hkHandle_valueUnchecked_hkcdVertexGeometry

// @f4 0x141fe9790
namespace ns_hkHandle_valueUnchecked_hkcdVertexGeometry_2 {
// hkHandle_valueUnchecked_hkcdVertexGeometry_2: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_hkcdVertexGeometry_2(int* self)
{
    return *self;
}
}   // namespace ns_hkHandle_valueUnchecked_hkcdVertexGeometry_2

// @f4 0x141fe97a0
namespace ns_hkHandle_valueUnchecked_hkcdVertexGeometry_3 {
// hkHandle_valueUnchecked_hkcdVertexGeometry_3: reads a 32-bit value at the object's first field and
// returns it.
int hkHandle_valueUnchecked_hkcdVertexGeometry_3(int* self)
{
    return *self;
}
}   // namespace ns_hkHandle_valueUnchecked_hkcdVertexGeometry_3
