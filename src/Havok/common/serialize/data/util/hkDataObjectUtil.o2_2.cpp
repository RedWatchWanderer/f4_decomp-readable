// Functions of Havok/common/serialize/data/util/hkDataObjectUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1417df060
namespace ns_hkSerializeMultiMap_removeKey_hkDataObject_Handle {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef Dummy* Iterator;

    Iterator findKey(KEY key) const;

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef typename hkMapBase<KEY, VAL, OPS>::Iterator Iterator;
};

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename K, typename V, typename M>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        V   value;
        int next;
    };

    // Removes key and every value chained to it; the chain goes onto the free list.
    // src: PC_PDB_2019 0x1417df060
    void removeKey(K key)
    {
        typename M::Iterator it = m_indexMap.findKey(key);
        int index = m_indexMap.getValue(it);
        m_indexMap.remove(it);
        if (index != -1)
        {
            int last = index;
            while (m_valueChain[last].next != -1)
            {
                last = m_valueChain[last].next;
            }
            m_valueChain[last].next = m_freeChainStart;
            m_freeChainStart = index;
        }
    }

protected:
    int getFreeIndex();

public:
    hkArray<Value, hkContainerHeapAllocator> m_valueChain;
    M m_indexMap;
    int m_freeChainStart;
};

class hkBool
{
public:
    char m_bool;
};

class Copier
{
public:
    struct PointerPatch
    {
        void*  m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };
};

template void hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::removeKey(hkDataObject_Handle key);
}   // namespace ns_hkSerializeMultiMap_removeKey_hkDataObject_Handle

// @f4 0x1417df100
namespace ns_hkArray_reserve_hkDataObjectUtil {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct Alloc_1417df100 {
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417df100
template <>
hkResult hkArray<Elem, Alloc_1417df100>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417df100::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_reserve_hkDataObjectUtil

// @f4 0x1417df190
namespace ns_hkMapBase_reserve_hkDataObjectUtil {
// src: PC_PDB_2019 0x1417df190
// Reserves map space by doubling a starting capacity of eight until it covers twice
// the requested element count, then resizes the table through the helper.

struct Allocator
{
    char unused[8];
};

struct Map
{
    char unused[16];
};

extern void hkMapBase_resizeTable_hkDataObjectUtil(Map* self, int* result, Allocator* alloc, int capacity);

void hkMapBase_reserve_hkDataObjectUtil(Map* self, Allocator* alloc, int numElements)
{
    int wanted = numElements + numElements;
    int capacity = 8;
    if (wanted > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < wanted);
    }
    int result;
    hkMapBase_resizeTable_hkDataObjectUtil(self, &result, alloc, capacity);
}
}   // namespace ns_hkMapBase_reserve_hkDataObjectUtil

// @f4 0x1417df1c0
namespace ns_hkMapBase_reserve_hkDataObjectUtil_2 {
// hkMapBase: open-addressing hash map; reserve grows the table so that it can hold the
// requested number of elements without rehashing.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void  blockFree(void* p) = 0;
};

struct hkResult
{
    enum Result { RESULT_SUCCESS = 0, RESULT_FAILURE = 1 };

    int m_result;
};

struct hkDataObject_Handle
{
    void* m_object;
    void* m_owner;
};

template <typename T>
struct hkMapOperations
{
    static unsigned int hash(const T& key);
    static bool equal(const T& a, const T& b);
};

template <typename KEY, typename VALUE, typename OPS>
class hkMapBase
{
public:
    struct Pair
    {
        KEY   m_key;
        VALUE m_value;
    };

    void reserve(hkMemoryAllocator& alloc, int numElements);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newSize);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

// src: PC_PDB_2019 0x1417df1c0
template <typename KEY, typename VALUE, typename OPS>
void hkMapBase<KEY, VALUE, OPS>::reserve(hkMemoryAllocator& alloc, int numElements)
{
    numElements *= 2;

    int newSize = 8;
    while (newSize < numElements)
        newSize *= 2;

    resizeTable(alloc, newSize);
}

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle,
                        hkMapOperations<hkDataObject_Handle> >::reserve(hkMemoryAllocator&, int);
}   // namespace ns_hkMapBase_reserve_hkDataObjectUtil_2

// @f4 0x1417df1f0
namespace ns_hkMapBase_reserve_hkDataObjectUtil_3 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkDataObject_Handle { void* p0; void* p1; };
namespace Copier { struct LiveObjectInfo; }
template <class K> struct hkMapOperations {};
template <class K, class V, class Ops>
class hkMapBase {
public:
    enum { s_minimumCapacity = 8 };
    void reserve(hkMemoryAllocator& alloc, int numElements);
protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);
};
typedef hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> > LiveMap;

// src: PC_PDB_2019 0x1417df1f0
template <>
void LiveMap::reserve(hkMemoryAllocator& alloc, int numElements) {
    int minCap = numElements * 2;
    int cap = s_minimumCapacity;
    while (cap < minCap)
        cap *= 2;
    resizeTable(alloc, cap);
}
}   // namespace ns_hkMapBase_reserve_hkDataObjectUtil_3

// @f4 0x1417df220
namespace ns_hkMapBase_resizeTable_hkDataObjectUtil {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df220
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hkDataObjectUtil

// @f4 0x1417df340
namespace ns_hkMapBase_resizeTable_hkDataObjectUtil_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df340
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hkDataObjectUtil_2

// @f4 0x1417df460
namespace ns_hkMapBase_resizeTable_hkDataObjectUtil_3 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

class hkClass;

class Copier
{
public:
    struct LiveObjectInfo
    {
        void* m_object;
        const hkClass* m_class;
        hkUlong m_userData;
    };
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1417df460
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hkDataObjectUtil_3

// @f4 0x1417df5a0
namespace ns_Copier_resolvePointer {
struct hkDataObject_Handle {
    void *p0, *p1;
    bool operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
};
class Dummy;
extern Dummy* hkMapBase_findKey_hkDataObjectUtil_2(void*, hkDataObject_Handle);
extern int hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(void*, hkDataObject_Handle);
extern unsigned hkSerializeMultiMap_insert_hkDataObject_Handle_Copier_PointerPatch(void*, hkDataObject_Handle, const void*);
struct Copier {
    struct PointerPatch { void* m_addr; hkBool m_isVariant, m_isOwning; };
    struct LiveObjectInfo { hkVariant m_variant; int m_refCount, m_size; };
    struct Pending { PointerPatch value; int next; };
    struct LivePair { hkDataObject_Handle key; LiveObjectInfo value; };
    hkArray<hkDataObject_Handle> m_todos;
    struct { Pending* nodes; char index[32]; } m_pointerPatchesFromHandle;
    struct { LivePair* entries; int size, mask; } m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    void* m_classReg;
    void* m_trackedData;
    unsigned m_allocatedOnHeap, m_destroyOnCopy;
    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
};

// src: PC_PDB_2019 0x1417df5a0
hkResult Copier::resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle) {
    if (m_allocatedOnHeap && patch.m_isOwning && m_copyStack.indexOf(handle) != -1) return HK_FAILURE;
    int index = int(hkLong(hkMapBase_findKey_hkDataObjectUtil_2(&m_liveInfoFromHandle, handle)));
    if (index <= m_liveInfoFromHandle.mask) {
        LiveObjectInfo info = m_liveInfoFromHandle.entries[index].value;
        hkVariant* dest = static_cast<hkVariant*>(patch.m_addr);
        if (patch.m_isVariant) *dest = info.m_variant;
        else *static_cast<void**>(patch.m_addr) = info.m_variant.m_object;
        info.m_refCount += patch.m_isOwning;
        m_liveInfoFromHandle.entries[index].value = info;
    } else {
        if (hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(&m_pointerPatchesFromHandle, handle) == -1) {
            if (patch.m_isOwning) m_todos.pushBack(handle);
        } else if (patch.m_isOwning) {
            int i = hkSerializeMultiMap_getFirstIndex_hkDataObject_Handle(&m_pointerPatchesFromHandle, handle);
            for (; i != -1; i=m_pointerPatchesFromHandle.nodes[i].next)
                if (m_pointerPatchesFromHandle.nodes[i].value.m_isOwning) break;
            if (i == -1) m_todos.pushBack(handle);
        }
        hkSerializeMultiMap_insert_hkDataObject_Handle_Copier_PointerPatch(&m_pointerPatchesFromHandle, handle, &patch);
    }
    return HK_SUCCESS;
}
}   // namespace ns_Copier_resolvePointer

// @f4 0x1417df7d0
namespace ns_hkRefPtr_hkPackfileData_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x1417df7d0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkPackfileData_setAndDontIncrementRefCount

// @f4 0x1417df910
namespace ns_Copier_toObject {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct Allocator {
    virtual void* unk00_1417df910();
    virtual void* allocate(uint32_t size);
};

struct ThreadData {
    uint8_t unk00[0x58];
    Allocator* allocator;
};

struct CountedObject {
    virtual void unk00_1417df910();
    virtual void unk08();
    virtual void unk10();
    virtual void release();

    union {
        uint32_t value;
        struct {
            uint16_t strong;
            uint16_t weak;
        };
    } refCount;
    uint8_t unk0c[0x44];
    uint32_t unk50;
    uint8_t unk54[0x0c];
    uint32_t unk60;
    uint8_t unk64[0x0c];
    uint32_t unk70;
};

struct Variant {
    void* object;
    void* klass;
};

struct Copier {
    uint8_t unk00[0x68];
    const void* classReg;
    CountedObject* trackedData;
    uint32_t allocatedOnHeap;
    uint32_t destroyOnCopy;
};

struct ObjectResource;

CountedObject* hkPackfileData_ctor(void* memory, const void* registry);
void Copier_deepCopyToNative(Copier* copier, Variant* result, const void* obj);
void Copier_finishAndRefcountLiveObjects(Copier* copier, const void* typeReg);
void Copier_postFinishObjects(Copier* copier);
ObjectResource* hkObjectResource_ctor(void* memory, const Variant* variant);
void hkObjectResource_setClassNameRegistry(ObjectResource* resource, const void* classReg);
void hkObjectResource_setTypeInfoRegistry(ObjectResource* resource, const void* typeReg);

static inline void* AllocateMemory(uint32_t size)
{
    ThreadData* threadData = (ThreadData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return threadData->allocator->allocate(size);
}

static inline void ReleaseRef(CountedObject* object)
{
    uint32_t newValue;
    for (;;) {
        uint32_t oldValue = object->refCount.value;
        uint32_t diff = (oldValue - 1) ^ oldValue;
        newValue = (diff & 0xffffu) ^ oldValue;
        if (_InterlockedCompareExchange((long*)&object->refCount.value, (long)newValue, (long)oldValue) == (long)oldValue)
            break;
    }
    if ((newValue & 0xffffu) == 0)
        object->release();
}

// src: PC_PDB_2019 0x1417df910
ObjectResource* Copier_toObject(Copier* copier, const void* obj, const void* typeReg)
{
    void* memory = AllocateMemory(0xa8);
    CountedObject* data = memory ? hkPackfileData_ctor(memory, 0) : 0;

    CountedObject* oldData = copier->trackedData;
    if (oldData != 0 && oldData != data && oldData->refCount.weak != 0)
        ReleaseRef(oldData);

    copier->trackedData = data;

    Variant result;
    Copier_deepCopyToNative(copier, &result, obj);

    if (result.object == 0) {
        copier->trackedData->unk50 = 0;
        CountedObject* old = copier->trackedData;
        if (old != 0 && old->refCount.weak != 0)
            ReleaseRef(old);
        copier->trackedData = 0;
        return 0;
    }

    Copier_finishAndRefcountLiveObjects(copier, typeReg);
    Copier_postFinishObjects(copier);

    void* resourceMemory = AllocateMemory(0x30);
    ObjectResource* resource = resourceMemory ? hkObjectResource_ctor(resourceMemory, &result) : 0;

    hkObjectResource_setClassNameRegistry(resource, copier->classReg);
    hkObjectResource_setTypeInfoRegistry(resource, typeReg);

    CountedObject* tracked = copier->trackedData;
    tracked->unk50 = 0;
    tracked->unk60 = 0;
    tracked->unk70 = 0;
    oldData = copier->trackedData;
    if (oldData != 0 && oldData->refCount.weak != 0)
        ReleaseRef(oldData);

    copier->trackedData = 0;
    return resource;
}
}   // namespace ns_Copier_toObject

// @f4 0x1417dfcc0
namespace ns_hkMap_tryInsert_hkDataObject_Handle_hkDataObject_Handle_hkResult {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResultEnum m_enum;
};

class Dummy;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};


template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    typedef Dummy* Iterator;

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res);

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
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

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY>, typename Allocator = hkContainerHeapAllocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
public:
    typedef hkMapBase<KEY, VAL, OPS> ParentType;
    typedef typename ParentType::Iterator Iterator;

    // Inserts or overwrites key, reporting allocation failure in res.
    // src: PC_PDB_2019 0x1417dfcc0
    hkBool32 tryInsert(KEY key, VAL val, hkResult& res)
    {
        return ParentType::tryInsert(Allocator::get(this), key, val, res);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace ns_hkMap_tryInsert_hkDataObject_Handle_hkDataObject_Handle_hkResult

// @f4 0x1417dfd00
namespace ns_hkMapBase_tryInsert_hkDataObjectUtil {
typedef unsigned int hkBool32;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template<typename KEY>
struct hkMapOperations;

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    enum
    {
        NUM_ELEMS_MASK = 0x7fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Inserts key/val, first growing the table when it is more than half full; res reports the growth.
    // src: PC_PDB_2019 0x1417dfd00
    hkBool32 tryInsert(hkMemoryAllocator& alloc, KEY key, VAL val, hkResult& res)
    {
        if ((m_numElems & static_cast<int>(NUM_ELEMS_MASK)) * 2 > m_hashMod)
        {
            res = resizeTable(alloc, m_hashMod + m_hashMod + 2);
            if (res.m_enum != HK_SUCCESS)
            {
                return 0;
            }
        }
        else
        {
            res = HK_SUCCESS;
        }
        return insert(alloc, key, val);
    }

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int capacity);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template hkBool32 hkMapBase<hkDataObject_Handle, hkDataObject_Handle>::tryInsert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val, hkResult& res);
}   // namespace ns_hkMapBase_tryInsert_hkDataObjectUtil
