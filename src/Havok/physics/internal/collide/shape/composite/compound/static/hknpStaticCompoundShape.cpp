// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <intrin.h>
#include <cstdint>
#include <utility>
#include <stdint.h>

// @f4 0x141563680
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape {
struct Filter {
    uint64_t pad0[4];
    uint32_t* bits;
};

struct Inner {
    uint64_t pad0;
    Filter* filter;
};

struct BoxA {
    Inner* inner;
    __m128 minA;
    __m128 maxA;
    __m128 minB;
    __m128 maxB;
};

struct BoxB {
    __m128 min;
    __m128 max;
    int32_t id;
};

int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape(BoxA* a, BoxB* b)
{
    Filter* filter = a->inner->filter;
    if (filter)
    {
        int id = b->id;
        if (((filter->bits[id / 32] >> (id % 32)) & 1) == 0)
        {
            return 0;
        }
    }

    __m128 mask2 = _mm_cmple_ps(a->minA, b->max);
    __m128 mask1 = _mm_cmple_ps(b->min, a->maxA);

    __m128 newMin = _mm_max_ps(a->minB, b->max);
    __m128 newMax = _mm_min_ps(a->maxB, b->min);

    a->minB = _mm_or_ps(_mm_andnot_ps(mask2, newMin), _mm_and_ps(a->minB, mask2));
    a->maxB = _mm_or_ps(_mm_and_ps(a->maxB, mask1), _mm_andnot_ps(mask1, newMax));

    return (_mm_movemask_ps(_mm_and_ps(mask1, mask2)) & 7) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape

// @f4 0x141563740
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_2 {
// src: PC_PDB_2019 0x141563740
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<...>::processNode

struct BitFilter { char pad0[0x20]; unsigned int* m_bits; };
struct QueryObj { char pad0[8]; BitFilter* m_filter; };
struct NodeSlot { hkAabb m_aabb; int m_key; char pad2[0x0c]; };
struct NodeContext : NodeSlot { const void* m_node; char pad3[8]; };
struct Wrapper { QueryObj* m_query; char pad0[8]; hkAabb m_aabb; hkAabb m_nearMissAabb; };

extern "C" unsigned int hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_2(Wrapper* self, const NodeContext& node)
{
    QueryObj* q = self->m_query;
    BitFilter* filter = q->m_filter;
    if (filter)
    {
        unsigned int* bits = filter->m_bits;
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return self->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(node.m_aabb, self->m_nearMissAabb);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_2

// @f4 0x141563800
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_3 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_3(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_3

// @f4 0x141563870
namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_4 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_3(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsNearMissAabbWrapper_processNode_hknpStaticCompoundShape_4

// @f4 0x141572060
namespace ns_hkArrayBase_clear_hknpStaticCompoundShape {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141572060
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStoragePtrAGE>
    struct Tree : public DynamicStoragePtrAGE
    {
        typedef typename DynamicStoragePtrAGE::Index Index;

        // A bin of the surface-area-heuristic build.
        struct SAHBin
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            hkAabb                                   m_aabb;
            uint64_t                                 unk30;
            uint64_t                                 unk38;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin>::clear();
}   // namespace ns_hkArrayBase_clear_hknpStaticCompoundShape

// @f4 0x141572100
namespace ns_hkArrayBase_clear_hknpStaticCompoundShape_2 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x141572100
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree
{
    struct DynamicStorage16
    {
        typedef unsigned short Index;
    };

    struct DynamicStorage32
    {
        typedef unsigned int Index;
    };

    struct DynamicStoragePtr
    {
        typedef unsigned __int64 Index;
    };

    template<typename DynamicStoragePtrAGE>
    struct Tree : public DynamicStoragePtrAGE
    {
        typedef typename DynamicStoragePtrAGE::Index Index;

        // A pending node of the surface-area-heuristic build.
        struct SAHTask
        {
            hkArray<Index, hkContainerHeapAllocator> m_indices;
            Index                                    unk10;
            Index                                    unk18;
        };
    };
}

template void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::clear();
}   // namespace ns_hkArrayBase_clear_hknpStaticCompoundShape_2

// @f4 0x1415721c0
namespace ns_hkArray_hknpShapeKeyMask_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1415721c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_hknpShapeKeyMask_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141572220
namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape {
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
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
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
namespace hkcdStaticTree { struct Codec3Axis6 { uint8_t m_xyz[3]; uint8_t m_data; uint16_t m_pad; }; }

// src: PC_PDB_2019 0x141572220
template <>
void hkArray<hkcdStaticTree::Codec3Axis6, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->clear();
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape

// @f4 0x141572280
namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141572280)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_2

// @f4 0x1415722e0
namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415722e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_3

// @f4 0x141572340
namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_4 {
// The engine's memory manager: releases a block of the given size.
class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

// A small growable list; the top bit of capacity marks storage that must not be freed.
struct ItemList {
    void* data;             // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

// One 64-byte entry holding such a list.
struct Entry {
    ItemList items;       // 0x00
    uint8_t unk10[0x30];
};

struct EntryArray {
    Entry* data;  // 0x00
    uint32_t size;          // 0x08
    uint32_t capacity;      // 0x0C
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
}

void hkArray_clearAndDeallocate_hknpStaticCompoundShape(EntryArray* array)
{
    Entry* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        Entry& entry = items[index];
        uint32_t capacity = entry.items.capacity;
        entry.items.size = 0;
        if ((int)capacity >= 0)
            Allocator()->Free(entry.items.data, (capacity & 0x3fffffff) * 8);
        entry.items.data = 0;
        entry.items.capacity = 0x80000000;
    }
    uint32_t capacity = array->capacity;
    array->size = 0;
    if ((int)capacity >= 0)
        Allocator()->Free(array->data, (capacity & 0x3fffffff) * 64);
    array->data = 0;
    array->capacity = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_4

// @f4 0x141572400
namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_5 {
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
    void clear() { m_size = 0; }
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    void clearAndDeallocate();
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
namespace hkcdDynamicTree {
struct DynamicStoragePtr {};
template <class S> struct Tree {
    struct SAHTask { hkArray<uint64_t, hkContainerHeapAllocator> m_nodes; uint64_t m_a, m_b; };
};
}
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask DSAHTask;

// src: PC_PDB_2019 0x141572400
template <>
void hkArray<DSAHTask, hkContainerHeapAllocator>::clearAndDeallocate() {
    destruct(this->m_data, this->m_size);
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_5

// @f4 0x1415724c0
namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_6 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415724c0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpStaticCompoundShape_6

// @f4 0x141572520
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141572520)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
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
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141572580
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_collectLeaves {
// src: PC_PDB_2019 0x141572580

// The Havok heap allocator interface; only the block release entry (slot 4) is
// used by the shared types in this unit.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, int numBytes);
};

// The heap singleton the tree's arrays were allocated from.
class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* arrayData, int elementSize);
};

// A growable array; the top two bits of the capacity word are flags.
template <typename T, typename Allocator>
class hkArray
{
public:
    void pushBack(const T& e)
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }

        m_data[m_size++] = e;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};

class hkAabb
{
public:
    float m_min[4];             // 0x00
    float m_max[4];             // 0x10
};

namespace hkcdStaticTree
{

// Six bytes per tree node: the top bit of byte 3 marks an internal node, the
// bits below it hold the high part of the node's data.
class DynamicStorage6
{
public:
    class Node
    {
    public:
        unsigned char m_child[3];       // 0x00
        unsigned char m_flags;          // 0x03
        unsigned short m_data;          // 0x04

        bool isLeaf() const
        {
            return (signed char)m_flags >= 0;
        }

        int getData() const
        {
            return ((m_flags & 0x7f) << 16) | m_data;
        }
    };

    const Node* m_nodes;        // 0x00
    int m_numNodes;             // 0x08
    int m_pad0c;                // 0x0c
};

namespace hkMath
{
    template <typename T>
    T max2(T a, T b)
    {
        return a > b ? a : b;
    }
}

// A static AABB tree; the leaves under an internal node are the consecutive
// indices that start at it, so a range walk collects them without recursion.
template <typename Storage>
class Tree : public Storage
{
public:
    void collectLeaves(int node, hkArray<int, hkContainerHeapAllocator>& indices) const;

    hkAabb m_domain;            // 0x10
};

template <typename Storage>
void Tree<Storage>::collectLeaves(int node, hkArray<int, hkContainerHeapAllocator>& indices) const
{
    int endNode = node;

    while (node <= endNode)
    {
        const typename Storage::Node& n = m_nodes[node];

        if (!n.isLeaf())
        {
            endNode = hkMath::max2(endNode, node + 2 * n.getData());
        }
        else
        {
            indices.pushBack(node);
        }

        ++node;
    }
}

template class Tree<DynamicStorage6>;

}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_collectLeaves

// @f4 0x141572630
namespace ns_hknpCompoundShapeInternalsKeyMask_commitChanges {
class hknpCompoundShapeInternalsKeyMask
{
public:
    virtual bool commitChanges();
};

// src: PC_PDB_2019 0x141572630
bool hknpCompoundShapeInternalsKeyMask::commitChanges()
{
    return false;
}
}   // namespace ns_hknpCompoundShapeInternalsKeyMask_commitChanges

// @f4 0x141572640
namespace ns_hknpStaticCompoundShapeKeyMask_commitChanges {
struct hknpStaticCompoundShapeTree;
namespace hkcdStaticTree
{
template <int Mode> struct Filtering
{
    template <typename Tree> static bool computeFilter(const Tree& tree, unsigned int* words);
};
}
struct hknpShapeKeyMask
{
    virtual ~hknpShapeKeyMask();
    virtual void setShapeKeyEnabled(unsigned int key, bool enabled);
    virtual bool isShapeKeyEnabled(unsigned int key) const;
    virtual bool commitChanges();
};
struct hknpStaticCompoundShape;
struct hknpStaticCompoundShapeKeyMask : public hknpShapeKeyMask
{
    const hknpStaticCompoundShape* m_shape;
    hkArrayBase<hknpShapeKeyMask*> m_childMasks;
    unsigned int* m_filterWords;
    virtual bool commitChanges();
};

// src: PC_PDB_2019 0x141572640
bool hknpStaticCompoundShapeKeyMask::commitChanges()
{
    for (int i = 0; i < m_childMasks.getSize(); ++i)
    {
        hknpShapeKeyMask* child = m_childMasks[i];
        if (child)
        {
            unsigned int* words = m_filterWords;
            const char* instances = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(m_shape) + 96);
            int leafIndex = *reinterpret_cast<const int*>(instances + static_cast<short>(i) * 128 + 60) & 0xc0ffffff;
            int enabled = child->commitChanges() != 0;
            const int wordIndex = leafIndex / 32;
            const int bitIndex = leafIndex % 32;
            words[wordIndex] = (words[wordIndex] & ~(1 << bitIndex)) | (enabled << bitIndex);
        }
    }
    const char* tree = *reinterpret_cast<const char* const*>(reinterpret_cast<const char*>(m_shape) + 192);
    return hkcdStaticTree::Filtering<1>::computeFilter(*reinterpret_cast<const hknpStaticCompoundShapeTree*>(tree + 16), m_filterWords);
}
}   // namespace ns_hknpStaticCompoundShapeKeyMask_commitChanges

// @f4 0x141572720
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_compactIndices {
// Node stored in the dynamic tree; 64 bytes per slot.
struct CodecRawUlong  // src: PDB 1.10.155
{
	unsigned __int64 m_aabbMin;
	unsigned __int64 m_aabbMax;
	unsigned __int64 m_child[2];
	unsigned __int64 m_pad[4];
};

struct hkArrayRawUlong  // src: PDB 1.10.155
{
	CodecRawUlong* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
struct DynamicTree  // src: PDB 1.10.155
{
	hkArrayRawUlong m_nodes;
	unsigned __int64 m_firstFree;
	unsigned int m_numLeaves;
	unsigned int m_path;
	unsigned __int64 m_root;

	void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_compactIndices();
};

extern "C" unsigned __int64 hkContainerHeapAllocator_s_alloc;

extern void hkcdDynamicTree_Tree_copyTo_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr(DynamicTree* aSource, DynamicTree* aDest);
extern void hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_swap(hkArrayRawUlong* aFirst, hkArrayRawUlong* aSecond);

// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::compactIndices  // src: PDB 1.10.155
void DynamicTree::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_compactIndices()
{
	if (m_root != 0)
	{
		DynamicTree copy;
		copy.m_nodes.m_size = 0;
		copy.m_nodes.m_data = nullptr;
		copy.m_firstFree = 0;
		copy.m_root = 0;
		copy.m_numLeaves = 0;
		copy.m_path = 0;
		copy.m_nodes.m_capacityAndFlags = 0x80000000;

		hkcdDynamicTree_Tree_copyTo_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr(this, &copy);
		hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_swap(&copy.m_nodes, &m_nodes);

		int capacityAndFlags = copy.m_nodes.m_capacityAndFlags;
		std::swap(copy.m_firstFree, m_firstFree);
		copy.m_nodes.m_size = 0;
		m_root = 1;
		if (capacityAndFlags >= 0)
		{
			typedef void (*BufFree)(void* aAllocator, void* aBlock, unsigned int aSize);
			((BufFree)((unsigned __int64*)hkContainerHeapAllocator_s_alloc)[4])(
				&hkContainerHeapAllocator_s_alloc, copy.m_nodes.m_data, (unsigned int)((capacityAndFlags & 0x3fffffff) * 64));
		}
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_compactIndices

// @f4 0x141572800
namespace ns_hkArrayBase_unsigned_int64_copyFromArray {
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& hkArrayBase_unsigned_int64_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_unsigned_int64_copyFromArray(Allocator& allocator,const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)allocator.Free(data,(capacity&0x3fffffff)*8);int bytes=other.count*8;data=(unsigned __int64*)allocator.AllocBytes(&bytes);capacity=bytes/8;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace ns_hkArrayBase_unsigned_int64_copyFromArray

// @f4 0x1415729c0
namespace ns_hkcdDynamicTree_DynamicStorage_exchange_hknpStaticCompoundShape {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

struct Arg1
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_swap();

void hkcdDynamicTree_DynamicStorage_exchange_hknpStaticCompoundShape(Object* apThis, Arg1* apArg1)
{
	hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_swap();
	unsigned __int64 v0 = apArg1->u10;
	unsigned __int64 v1 = apThis->u10;
	apThis->u10 = v0;
	apArg1->u10 = v1;
}
}   // namespace ns_hkcdDynamicTree_DynamicStorage_exchange_hknpStaticCompoundShape

// @f4 0x1415729f0
namespace ns_hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_expandBy {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1415729f0 (struct hkcdDynamicTree::CodecRawUlong * hkArray<struct hkcdDynamicTree::CodecRawUlong,struct hkContainerHeapAllocator>::expandBy(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        uint8_t unknown000[0x40];
    };
};

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserve(hkMemoryAllocator& alloc, int n)
    {
    const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }

        return HK_SUCCESS;
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T* hkArrayBase<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldsize = m_size;
    _reserve(alloc, m_size + n);
    m_size += n;
    return m_data + oldsize;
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

    T* expandBy(int n);
};

template <typename T, typename Allocator>
T* hkArray<T, Allocator>::expandBy(int n)
{
    return hkArrayBase<T>::_expandBy(AllocatorType().get(this), n);
}

template hkcdDynamicTree::CodecRawUlong* hkArray<hkcdDynamicTree::CodecRawUlong, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdDynamicTree_CodecRawUlong_hkContainerHeapAllocator_expandBy

// @f4 0x141572a60
namespace ns_hkArray_expandBy_hknpStaticCompoundShape {
struct hkArray {
    char* data;                  // 0x00
    int32_t size;                // 0x08
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, hkArray* self, int newCapacity, int elemSize);

char* hkArray_expandBy_hknpStaticCompoundShape(hkArray* self, int count)
{
    int oldSize = self->size;
    int needed = oldSize + count;
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < needed)
    {
        int grown = capacity * 2;
        int newCapacity = needed < grown ? grown : needed;
        uint32_t result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, self, newCapacity, 0x40);
    }
    self->size += count;
    return self->data + (int64_t)oldSize * 0x40;
}
}   // namespace ns_hkArray_expandBy_hknpStaticCompoundShape

// @f4 0x141572b40
namespace ns_hkArray_expandOne_hknpStaticCompoundShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserveMore(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* hkArray_expandOne_hknpStaticCompoundShape(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace ns_hkArray_expandOne_hknpStaticCompoundShape

// @f4 0x141572b90
namespace ns_hkArray_expandOne_hknpStaticCompoundShape_2 {
struct Entry
{
    uint8_t data[0x30];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

Entry* hkArray_expandOne_hknpStaticCompoundShape_2(Array* array)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    return array->entries + array->count++;
}
}   // namespace ns_hkArray_expandOne_hknpStaticCompoundShape_2

// @f4 0x141572be0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_fetchChildren {
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren(const NodeContext&, NodeContext*, bool) const
// src: PC_PDB_2019 0x141572be0 (function and parameter names)
// src: PDB 1.10.155 (hkcdStaticTree::Tree, DynamicStorage6, Codec3Axis, Codec3Axis6, Slot and NodeContext: their members and
//      layouts; the unpack and getDelta bodies are read from the game's code, no header of them is shipped)

// v_mask (Codec3Axis::v_mask, the 4-bit mask) has no name in the symbol map: its address is the placeholder below.
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (Codec3Axis: m_xyz, the static unpack)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        /// the children's boxes: A takes the high nibbles of its three bytes, B the same of its own; the squared nibble
        /// scales the parent's extent
        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4 extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, hkcdStaticTree_Codec3Axis_v_mask);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, hkcdStaticTree_Codec3Axis_v_mask);

            hkVector4 minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    struct Codec3Axis6 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint16 m_loData;

        int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
    };

    struct DynamicStorage6Base
    {
        const Codec3Axis6* getNode(int index, bool) const { return &m_nodes[index]; }

        hkArray<Codec3Axis6, hkContainerHeapAllocator> m_nodes;
    };

    class DynamicStorage6 : public DynamicStorage6Base
    {
    };

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : public Slot
        {
            const Codec3Axis6* m_node;
        };

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

        hkAabb m_domain;
    };
}

template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
    children[0].m_node = getNode(children[0].m_index, useCache);
    children[1].m_node = getNode(children[1].m_index, useCache);
    hkcdStaticTree::Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_fetchChildren

// @f4 0x141572ed0
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpStaticCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpStaticCompoundShape: calls virtual function 6 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpStaticCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpStaticCompoundShape()
{
    inner->Unk06();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getHits_hknpStaticCompoundShape

// @f4 0x141572ee0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getIndex {
// One 0x40-byte entry of the array below (its contents are not known here).
struct ArrayEntry
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// An array whose entries start at the pointer at +0x0.
struct EntryArray
{
	ArrayEntry* m_entries;  // 00

	__int64 hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getIndex(const ArrayEntry* a_entry) const;
};

// Index of an entry from its address.
__int64 EntryArray::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getIndex(const ArrayEntry* a_entry) const
{
	return a_entry - m_entries;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getIndex

// @f4 0x141572ef0
namespace ns_hknpCompoundShapeInternals_Accessor_1_getInstance {
// src: reasoned; a 128-byte entry
struct Entry {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table {
    char unk00[0x60];
    Entry* entries;  // 60
};

struct Handle {
    Table* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table. Name unknown.
Entry* hknpCompoundShapeInternals_Accessor_1_getInstance(const Handle* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_1_getInstance

// @f4 0x141572f00
namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstance_hknpStaticCompoundShape {
// src: reasoned; a 128-byte entry
struct Entry {
    char data[0x80];
};

// src: reasoned layout: the entry array pointer at +0x60
struct Table {
    char unk00[0x60];
    Entry* entries;  // 60
};

struct Handle {
    Table* table;  // 00
};

// src: reasoned; address of entry i (a 16-bit index) of the held table (a second accessor). Name unknown.
Entry* hknpCompoundShapeInternals_Accessor_0_getInstance_hknpStaticCompoundShape(const Handle* handle, short i)
{
    return &handle->table->entries[i];
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstance_hknpStaticCompoundShape

// @f4 0x141572f10
namespace ns_hknpCompoundShapeInternals_Accessor_1_getInstanceMask {
// src: reasoned layout: a pointer array at +0x10
struct List {
    void* unk00;    // 00
    void* unk08;    // 08
    void** items;   // 10
};

struct Owner {
    void* unk00;           // 00
    List* list;  // 08
};

// src: reasoned; item i of the owned list, or null without a list. Name unknown.
void* hknpCompoundShapeInternals_Accessor_1_getInstanceMask(const Owner* owner, int i)
{
    List* list = owner->list;
    if (list) {
        return list->items[i];
    }
    return 0;
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_1_getInstanceMask

// @f4 0x141572f30
namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstanceMask_hknpStaticCompoundShape {
int hknpCompoundShapeInternals_Accessor_0_getInstanceMask_hknpStaticCompoundShape()
{
    return 0;
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_0_getInstanceMask_hknpStaticCompoundShape

// @f4 0x141572f40
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNode_int {
struct Entry6 {
    uint8_t bytes[6];
};

struct Holder {
    Entry6* entries;
};

// Returns the entry at `index` from the holder's contiguous entry array.
Entry6* hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNode_int(Holder* holder, int index) {
    return holder->entries + index;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNode_int

// @f4 0x141572f50
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNode_int_bool {
// src: reasoned; a 6-byte entry of three 16-bit values
struct Entry {
    unsigned short a;
    unsigned short b;
    unsigned short c;
};

struct Table {
    Entry* entries;  // 00
};

// src: reasoned; address of entry i. Name unknown.
Entry* hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNode_int_bool(const Table* table, int i)
{
    return &table->entries[i];
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNode_int_bool

// @f4 0x141572f60
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64 {
struct Item
{
    uint8_t unk00[0x40];
};

struct Object
{
    Item* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64(uint64_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64(uint64_t index) const
{
    return &items[index];
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64

// @f4 0x141572f70
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64_bool {
struct Item
{
    uint8_t unk00[0x40];
};

struct Object
{
    Item* hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64_bool(uint64_t index) const;

    Item* items; // 0x00
};

// The address of the item at the index.
Item* Object::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64_bool(uint64_t index) const
{
    return &items[index];
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getNode_u_int64_bool

// @f4 0x141572f80
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_getNodeAabb {
namespace hkcdStaticTree {
struct Codec3Axis {
    hkUint8 m_bounds[3];
    hkUint8 m_deltaHigh;
    hkUint16 m_deltaLow;
    int getDelta() const { return ((m_deltaHigh & 0x7f) << 16) | m_deltaLow; }
    static void unpack(const hkAabb& parent, const Codec3Axis& packed, hkAabb& aabb);
};
class DynamicStorage6 {
public:
    hkArray<Codec3Axis> m_nodes;
};
template <class Storage> class Tree : public Storage {
public:
    hkAabb m_domain;
    void getNodeAabb(int node, hkAabb& aabb) const;
};

// src: PC_PDB_2019 0x141572f80
template <>
void Tree<DynamicStorage6>::getNodeAabb(int node, hkAabb& aabb) const {
    hkAabb currentAabb = m_domain;
    int currentNode = 0;
    if (node != 0) {
        do {
            const Codec3Axis* nodes = m_nodes.begin();
            const Codec3Axis& packed = nodes[currentNode];
            int childrenIndex[2];
            childrenIndex[0] = currentNode + 1;
            childrenIndex[1] = currentNode + packed.getDelta() * 2;
            hkLong chooseRight = node >= childrenIndex[1];
            hkAabb childAabb;
            Codec3Axis::unpack(currentAabb, nodes[childrenIndex[chooseRight]], childAabb);
            currentAabb = childAabb;
            currentNode = childrenIndex[chooseRight];
        } while (currentNode != node);
    }
    aabb = currentAabb;
}
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_getNodeAabb

// @f4 0x141573090
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpStaticCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpStaticCompoundShape: calls virtual function 5 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpStaticCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpStaticCompoundShape()
{
    inner->Unk05();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_getNumHits_hknpStaticCompoundShape

// @f4 0x1415730a0
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNumNodes {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNumNodes(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_Codec3Axis6_getNumNodes

// @f4 0x1415730b0
namespace ns_hkcdDynamicTree_CodecRaw_unsigned_int64_getParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* hkcdDynamicTree_CodecRaw_unsigned_int64_getParent(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_hkcdDynamicTree_CodecRaw_unsigned_int64_getParent

// @f4 0x1415730c0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_getRoot {
// src: reasoned; a stub that reports no value.
int hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_getRoot()
{
    return 0;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_getRoot

// @f4 0x1415730d0
namespace ns_hkcdTreeQueriesStacks_Dynamic_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkcdTreeQueriesStacks_Dynamic_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_getSize

// @f4 0x1415730e0
namespace ns_hkArrayBase_hknpShapeKeyMask_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hknpShapeKeyMask_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hknpShapeKeyMask_getSize

// @f4 0x1415730f0
namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkcdStaticTree_Codec3Axis6_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkcdStaticTree_Codec3Axis6_getSize

// @f4 0x141573100
namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_hkcdDynamicTree_CodecRawUlong_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_hkcdDynamicTree_CodecRawUlong_getSize

// @f4 0x141573110
namespace ns_hkArrayBase_getSize_hknpStaticCompoundShape {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hknpStaticCompoundShape(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hknpStaticCompoundShape

// @f4 0x141573120
namespace ns_hkArrayBase_getSize_hknpStaticCompoundShape_2 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hknpStaticCompoundShape_2(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hknpStaticCompoundShape_2

// @f4 0x141573130
namespace ns_hkArrayBase_getSize_hknpStaticCompoundShape_3 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_getSize_hknpStaticCompoundShape_3(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_getSize_hknpStaticCompoundShape_3

// @f4 0x141573140
namespace ns_hkArrayBase_unsigned_int64_getSize {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int hkArrayBase_unsigned_int64_getSize(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace ns_hkArrayBase_unsigned_int64_getSize

// @f4 0x141573150
namespace ns_hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape {
// hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part part;  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner* inner;  // C0

    Part* hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape();
};

Part* Object::hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape()
{
    return &inner->part;
}
}   // namespace ns_hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape

// @f4 0x141573160
namespace ns_hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape_2 {
// hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape_2: returns the address of the part at +0x10 of the object held at +0xC0.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Part part;  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Inner* inner;  // C0

    Part* hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape_2();
};

Part* Object::hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape_2()
{
    return &inner->part;
}
}   // namespace ns_hknpStaticCompoundShapeInternals_getTree_hknpStaticCompoundShape_2

// @f4 0x141573170
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpStaticCompoundShape {
// hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpStaticCompoundShape: calls virtual function 4 of the object held at +0x48.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    Inner* inner;  // 48

    void hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpStaticCompoundShape();
};

void Object::hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpStaticCompoundShape()
{
    inner->Unk04();
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_hasHit_hknpStaticCompoundShape

// @f4 0x141573180
namespace ns_hkcdDynamicTree_CodecRaw_unsigned_int64_include {
// src: reasoned; an axis-aligned box as two SSE vectors (min, max)
struct Box {
    __m128 minimum;  // 00
    __m128 maximum;  // 10
};

// src: reasoned; grows the box to include the other box. Name unknown.
void hkcdDynamicTree_CodecRaw_unsigned_int64_include(Box* box, const Box* other)
{
    __m128 lo = box->minimum;
    __m128 hi = box->maximum;
    box->minimum = _mm_min_ps(lo, other->minimum);
    box->maximum = _mm_max_ps(hi, other->maximum);
}
}   // namespace ns_hkcdDynamicTree_CodecRaw_unsigned_int64_include

// @f4 0x1415731a0
namespace ns_hkcdDynamicTree_Tree_SAHTask_init_u_int64_int {
struct SlotStore
{
    long long unk00;
    long long unk08;
    void*     payload;
    int       flags;
};

void hkcdDynamicTree_Tree_SAHTask_init(SlotStore* self, void* payload, int flags)
{
    self->payload = payload;
    self->flags = flags;
}
}   // namespace ns_hkcdDynamicTree_Tree_SAHTask_init_u_int64_int

// @f4 0x1415731b0
namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_init_hknpStaticCompoundShape {
uint32_t hknpCompoundShapeInternals_ScaleAndTransformCollector_init_hknpStaticCompoundShape(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg3));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x20), value1);
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg4));
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = arg5;
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = arg2;
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x30), value3);
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg5 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arg5 + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(arg1 + 0x10), value9);
    return value7;
}
}   // namespace ns_hknpCompoundShapeInternals_ScaleAndTransformCollector_init_hknpStaticCompoundShape

// @f4 0x1415731e0
namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape

// @f4 0x141573220
namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_2 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_2(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_2

// @f4 0x141573260
namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_3 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_3(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_3(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_3

// @f4 0x1415732a0
namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_4 {
// src: reasoned name
struct Source {
    char unknown000[0x8];
    void* value;
};

// src: reasoned name
struct Context {
    char unknown000[0x28];
    void* value;
};

// A record of the arguments of one call.  src: reasoned name
struct CallRecord {
    void* first;
    void* contextValue;
    void* last;
    char unknown018[0x28];
    Source* source;
    void* arg2;
    void* arg3;
    void* arg6;
    Context* context;
    void* sourceValue;

    void hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_4(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last);
};

// Captures the arguments.
void CallRecord::hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_4(Source* source, void* arg2, void* arg3, void* first, Context* context, void* arg6, void* last)
{
    void* value = context->value;
    this->first = first;
    this->arg6 = arg6;
    contextValue = value;
    this->source = source;
    this->arg2 = arg2;
    this->arg3 = arg3;
    this->context = context;
    sourceValue = source->value;
    this->last = last;
}
}   // namespace ns_hknpCompoundShapeInternals_AabbOverlaps_initialize_hknpStaticCompoundShape_4

// @f4 0x1415732e0
namespace ns_hknpCompoundShapeInternals_Accessor_1_initialize {
struct Object
{
    void hknpCompoundShapeInternals_Accessor_1_initialize(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object::hknpCompoundShapeInternals_Accessor_1_initialize(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_1_initialize

// @f4 0x1415732f0
namespace ns_hknpCompoundShapeInternals_Accessor_0_initialize_hknpStaticCompoundShape_hknpShapeKeyMask {
struct Object
{
    void hknpCompoundShapeInternals_Accessor_0_initialize_hknpStaticCompoundShape_hknpShapeKeyMask(void* first, void* second);

    void* first; // 0x00
    void* second; // 0x08
};

// Sets both values.
void Object::hknpCompoundShapeInternals_Accessor_0_initialize_hknpStaticCompoundShape_hknpShapeKeyMask(void* first, void* second)
{
    this->first = first;
    this->second = second;
}
}   // namespace ns_hknpCompoundShapeInternals_Accessor_0_initialize_hknpStaticCompoundShape_hknpShapeKeyMask

// @f4 0x141573300
namespace ns_hknpCompoundShapeInternals_ClosestPointsToConvexQuery_1_initialize {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
};

class hknpBody;
class hknpShape;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpClosestPointsQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
class hknpStaticCompoundShape;

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpStaticCompoundShapeInternals;

template <class INTERNALS>
struct hknpCompoundShapeInternals {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector);
    };
};

// src: PC_PDB_2019 0x141573300
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1>::initialize(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpStaticCompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    Accessor<1>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
    m_queryContext = queryContext;
    m_query = &query;
    m_queryShapeInfo = &queryShapeInfo;
    m_targetShapeInfo = &targetShapeInfo;
    m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
    m_targetShapeFilterData = &targetShapeFilterData;
    m_queryToTarget = queryToTarget;
    m_queryAndTargetSwapped = queryAndTargetSwapped;
    m_collector = collector;
}
}   // namespace ns_hknpCompoundShapeInternals_ClosestPointsToConvexQuery_1_initialize

// @f4 0x141573400
namespace ns_hknpCompoundShapeInternals_RayCast_1_initialize {
void hknpCompoundShapeInternals_RayCast_1_initialize(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)

{

  uint64_t value1;

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace ns_hknpCompoundShapeInternals_RayCast_1_initialize

// @f4 0x141573440
namespace ns_hknpCompoundShapeInternals_RayCast_0_initialize_hknpStaticCompoundShape {
void hknpCompoundShapeInternals_RayCast_0_initialize_hknpStaticCompoundShape(uint64_t *argument1,int64_t argument2,uint64_t argument3,uint64_t argument4,

                  int64_t argument5,uint64_t argument6,uint64_t argument7)

{

  uint64_t value1;

  value1 = *(uint64_t *)(argument5 + 0x28);

  *argument1 = argument4;

  argument1[3] = argument3;

  argument1[1] = value1;

  argument1[2] = argument2;

  argument1[6] = argument6;

  argument1[5] = argument5;

  argument1[7] = argument7;

  argument1[4] = *(uint64_t *)(argument2 + 8);

  return;

}
}   // namespace ns_hknpCompoundShapeInternals_RayCast_0_initialize_hknpStaticCompoundShape

// @f4 0x141573480
namespace ns_hknpCompoundShapeInternals_ShapeCast_1_initialize {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void hknpCompoundShapeInternals_ShapeCast_1_initialize(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace ns_hknpCompoundShapeInternals_ShapeCast_1_initialize

// @f4 0x1415734e0
namespace ns_hknpCompoundShapeInternals_ShapeCast_0_initialize_hknpStaticCompoundShape {
struct Source
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Other
{
    uint8_t unknown000[0x28];
    uint64_t unknown028;
};

struct Destination
{
    uint64_t unknown000;
    uint64_t unknown008;
    const Source* unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
    const Other* unknown030;
    uint64_t unknown038;
    uint8_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
};

void hknpCompoundShapeInternals_ShapeCast_0_initialize_hknpStaticCompoundShape(Destination* object, const Source* source, uint64_t firstValue, uint64_t secondValue, uint64_t thirdValue, uint64_t fourthValue, const Other* other, uint8_t fifthValue, uint64_t sixthValue, uint64_t seventhValue)
{
    const Other* otherObject = other;
    uint64_t third = thirdValue;
    uint64_t otherField = otherObject->unknown028;
    object->unknown000 = third;
    object->unknown028 = fourthValue;
    object->unknown008 = otherField;
    object->unknown010 = source;
    object->unknown018 = firstValue;
    object->unknown020 = secondValue;
    uint64_t sourceField = source->unknown008;
    object->unknown038 = sourceField;
    uint8_t fifth = fifthValue;
    object->unknown030 = otherObject;
    object->unknown040 = fifth;
    object->unknown048 = sixthValue;
    object->unknown050 = seventhValue;
}
}   // namespace ns_hknpCompoundShapeInternals_ShapeCast_0_initialize_hknpStaticCompoundShape

// @f4 0x141573540
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext {
struct hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext_Out
{
    __m128   first;  // 0x00
    __m128   second; // 0x10
    uint32_t count;  // 0x20
    uint8_t  unk24[0xc];
    void*    owner;  // 0x30
};

// Reasoned: fills the output with the two vectors (0x10, 0x20) and the owner (0x00).
struct hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext_Object
{
    void hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext(hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext_Out* out) const;

    void*   owner;  // 0x00
    uint8_t unk08[8];
    __m128  first;  // 0x10
    __m128  second; // 0x20
};

void hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext_Object::hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext(hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext_Out* out) const
{
    out->first = first;
    out->second = second;
    void* o = owner;
    out->count = 0;
    out->owner = o;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_initializeRootContext

// @f4 0x141573560
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalIndex {
// src: reasoned; a 64-byte entry with a key at +0x30
struct Entry {
    char unk00[0x30];
    void* key;          // 30
    char unk38[8];
};

struct Table {
    Entry* entries;  // 00
};

// src: reasoned; true when entry i holds the key. Name unknown.
int hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalIndex(const Table* table, unsigned long long i, void* key)
{
    return table->entries[i].key == key;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalIndex

// @f4 0x1415737e0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalInsert_u_int64_u_int64_hkAabb {
// Source: disassembly of 0x1415737e0 + library pdb_class (Tree<DynamicStoragePtr>, DynamicStoragePtr, DefaultDynamicStorage, DynamicStorage<0,AnisotropicMetric,CodecRawUlong>, CodecRaw<unsigned __int64>, CodecRawUlong, AnisotropicMetric) + shared hkPlanarPrelude.h (hkAabb, hkVector4, hkArray)

namespace hkcdDynamicTree
{
	template <typename T>
	struct CodecRaw
	{
		typedef T Index;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline Index getNext() const { return *reinterpret_cast<const Index*>(this); }

		__forceinline const hkAabb& getAabb() const { return m_aabb; }
		__forceinline void include(const hkAabb& a) { m_aabb.includeAabb(a); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUlong : public CodecRaw<unsigned __int64>
	{
	};

	struct AnisotropicMetric
	{
	};

	template <int N, typename METRIC, typename CODEC>
	struct DynamicStorage : public METRIC
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkResult reserveNodes(int count);

		__forceinline Node& getNode(Index i) { return m_nodes.begin()[i]; }
		__forceinline Index getIndex(const Node& n) const { return (Index)(&n - m_nodes.begin()); }
		__forceinline Index allocateNode()
		{
			if (!m_firstFree) reserveNodes(1);
			Index i = m_firstFree;
			m_firstFree = m_nodes[(int)i].getNext();
			return i;
		}

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Index m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;

	protected:
		void internalInsert(Index leafIndex, Index insertionPoint, const hkAabb& leafAabb);

	public:
		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x1415737e0
	template <>
	void Tree<DynamicStoragePtr>::internalInsert(unsigned __int64 leafIndex, unsigned __int64 insertionPoint, const hkAabb& leafAabb)
	{
		if (insertionPoint)
		{
			Index newIndex = allocateNode();
			Node* sibling = &getNode(insertionPoint);
			Node& newParent = getNode(newIndex);
			if (sibling->isInternal())
			{
				hkVector4 leafCenter; leafAabb.getCenter2(leafCenter);
				hkVector4 leafExtents; leafAabb.getExtents(leafExtents);
				do
				{
					Node* children[2] = { &getNode(sibling->m_children[0]), &getNode(sibling->m_children[1]) };
					sibling->include(leafAabb);
					hkAabb a0 = children[0]->m_aabb;
					hkAabb a1 = children[1]->m_aabb;
					hkVector4 c0; a0.getCenter2(c0);
					hkVector4 e0; a0.getExtents(e0);
					hkVector4 c1; a1.getCenter2(c1);
					hkVector4 e1; a1.getExtents(e1);
					c0.setSub(c0, leafCenter);
					e0.setAdd(e0, leafExtents);
					c1.setSub(c1, leafCenter);
					e1.setAdd(e1, leafExtents);
					hkSimdReal metric[2];
					metric[0] = c0.dot<3>(c0) * e0.horizontalAdd<3>();
					metric[1] = c1.dot<3>(c1) * e1.horizontalAdd<3>();
					sibling = children[metric[0] > metric[1] ? 1 : 0];
				} while (sibling->isInternal());
			}
			Index newParentIndex = getIndex(newParent);
			Index parent = sibling->m_parent;
			if (parent)
			{
				getNode(parent).m_children[getNode(parent).m_children[1] == getIndex(*sibling)] = newParentIndex;
			}
			else
			{
				m_root = newParentIndex;
			}
			newParent.m_parent = sibling->m_parent;
			newParent.m_children[0] = getIndex(*sibling);
			newParent.m_children[1] = leafIndex;
			sibling->m_parent = newParentIndex;
			getNode(leafIndex).m_parent = newParentIndex;
			const hkAabb aabb = sibling->m_aabb;
			newParent.m_aabb.setUnion(aabb, leafAabb);
		}
		else
		{
			m_root = leafIndex;
			getNode(leafIndex).m_parent = 0;
		}
	}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_internalInsert_u_int64_u_int64_hkAabb

// @f4 0x141573a30
namespace ns_hknpCompoundShapeInternalsKeyMask_isInstanceEnabled {
// src: PC_PDB_2019 0x141573a30

unsigned int hknpCompoundShapeInternalsKeyMask_isInstanceEnabled(void const* pThis, int aInstanceId)
{
    char const* pBytes = (char const*)pThis;
    void* pShape = *(void**)(pBytes + 8);
    unsigned int const* pMask = *(unsigned int const**)(pBytes + 0x20);
    char* pData = *(char**)((char*)pShape + 0x60);

    __int64 const iOffset = (__int64)(short)aInstanceId * 0x80;
    int iValue = *(int*)(pData + iOffset + 0x3c);
    iValue &= 0xC0FFFFFF;

    __int64 const iWord = (__int64)(iValue / 32);
    int const iBit = iValue % 32;
    return (pMask[iWord] >> iBit) & 1;
}
}   // namespace ns_hknpCompoundShapeInternalsKeyMask_isInstanceEnabled

// @f4 0x141573a80
namespace ns_hkcdDynamicTree_CodecRaw_unsigned_int64_isInternal {
// src: PC_PDB_2019 0x141573a80  unsigned int hkcdDynamicTree::CodecRaw<unsigned __int64>::isInternal() const
struct hkcdDynamicTree_CodecRaw_unsigned_int64_isInternal
{
    uint8_t pad0[0x28];   // 0x00
    int value;                // 0x28
    int get() const;
};

int hkcdDynamicTree_CodecRaw_unsigned_int64_isInternal::get() const
{
    return value;
}
}   // namespace ns_hkcdDynamicTree_CodecRaw_unsigned_int64_isInternal

// @f4 0x141573a90
namespace ns_hkcdStaticTree_Codec3Axis6_isInternal {
struct Object;

struct Object
{
    uint8_t pad0[0x3];
    unsigned char m3; // +0x3
};


int hkcdStaticTree_Codec3Axis6_isInternal(Object* apArg1)
{
    return apArg1->m3 & 0x80;
}
}   // namespace ns_hkcdStaticTree_Codec3Axis6_isInternal

// @f4 0x141573aa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompoundShapeInternalsKeyMask_isShapeKeyEnabled {
#define HK_DISABLE_MATH_CONSTRUCTORS

template<class T>
struct hkFreeListArrayElement
{
    T m_value;
};

struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkUint8 m_pad[0x80 - sizeof(hkTransformf)];
};

struct hknpCompoundShape
{
    hkUint8 m_pad00[0x12];
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_pad13[0x60 - 0x13];
    struct Instances
    {
        hkArray<hkFreeListArrayElement<hknpShapeInstance> > m_elements;
    } m_instances;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }
};

class hknpShapeKeyMask
{
public:
    virtual ~hknpShapeKeyMask() {}
    virtual void vfn_1() {}
    virtual void vfn_2() {}
    virtual void vfn_3() {}
    virtual bool isShapeKeyEnabled(unsigned int key) const = 0;
};

class hknpCompoundShapeInternalsKeyMask : public hknpShapeKeyMask
{
public:
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*> m_instanceMasks;
    hkArray<hkUint32> m_filter;

    virtual bool isShapeKeyEnabled(unsigned int key) const;
};

// src: PDB 1.10.155
bool hknpCompoundShapeInternalsKeyMask::isShapeKeyEnabled(unsigned int key) const
{
    const hknpCompoundShape* shape = m_shape;
    int id = (short)(key >> (32 - shape->getNumShapeKeyBits()));
    hknpShapeKeyMask* instanceMask = m_instanceMasks[id];
    if (instanceMask)
    {
        unsigned int subKey = key << shape->getNumShapeKeyBits();
        return instanceMask->isShapeKeyEnabled(subKey);
    }
    int leaf = shape->m_instances.m_elements[id].m_value.m_transform.getTranslation().getInt24W();
    return ((m_filter[leaf / 32] >> (leaf % 32)) & 1) ? true : false;
}
}   // namespace ns_hknpCompoundShapeInternalsKeyMask_isShapeKeyEnabled
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141573c70
namespace ns_hkArrayBase_popBack_hknpStaticCompoundShape {
class hkMemoryAllocator
{
public:
    virtual void allocatorFn0();
    virtual void allocatorFn1();
    virtual void allocatorFn2();
    virtual void allocatorFn3();
    virtual void deallocate(void* ptr, int numBytes);
};

extern char hkContainerHeapAllocator_s_alloc[8];

template <class Element, class Allocator>
class hkArray
{
public:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0)
        {
            ((hkMemoryAllocator*)(void*)hkContainerHeapAllocator_s_alloc)->deallocate(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(Element));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

namespace hkcdDynamicTree
{
    struct DynamicStoragePtr
    {
    };

    template <class Storage>
    class Tree
    {
    public:
        struct SAHTask
        {
            hkArray<void*, DynamicStoragePtr> m_children;
            char m_padding[16];
        };
    };
}

namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    void popBack(int numToRemove);
};

// src: PC_PDB_2019 0x141573c70
template <>
void hkArrayBase<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask>::popBack(int numToRemove)
{
    typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHTask SAHTask;
    hkArrayUtil::destruct(m_data + m_size - numToRemove, numToRemove);
    m_size -= numToRemove;
}
}   // namespace ns_hkArrayBase_popBack_hknpStaticCompoundShape
