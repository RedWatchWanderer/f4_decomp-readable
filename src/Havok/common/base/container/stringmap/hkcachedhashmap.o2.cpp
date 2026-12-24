// Functions of Havok/common/base/container/stringmap/hkcachedhashmap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417c90b0
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid

// @f4 0x1417c90c0
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_merge {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // Inserts every entry of other into this map.
    // src: PC_PDB_2019 0x1417c90c0
    void merge(const hkCachedHashMap& other)
    {
        const int hashMod = other.m_hashMod;
        for (int i = 0; i <= hashMod; ++i)
        {
            if (other.m_elem[i].hash != hkUlong(-1))
            {
                insert(other.m_elem[i].key, other.m_elem[i].value);
            }
        }
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::merge(const hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>& other);
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_merge

// @f4 0x1417c9130
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void*, void*, void*);
Object* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*, void*);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(void*, void*);

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64(void* apArg1, Object2* apArg2, void* apArg3)
{
    __int64 tmp;
    void* result = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(apArg1, apArg3, apArg3);
    Object* result2 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(apArg1, result);
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_u_int64

// @f4 0x1417c91b0
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkContainerHeapAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417c91b0
    void remove(Iterator it)
    {
        hkUlong i = reinterpret_cast<hkUlong>(it);

        --m_numElems;
        m_elem[i].hash = hkUlong(-1);

        // find lowest free slot
        hkUlong lo = (i + m_hashMod) & m_hashMod;
        while (m_elem[lo].hash != hkUlong(-1))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUlong empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            hkUlong hash = m_elem[i].hash & m_hashMod;
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].hash = m_elem[i].hash;
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].value = m_elem[i].value;
            m_elem[i].hash = hkUlong(-1);
            empty = i;
        }
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy

// @f4 0x1417c92d0
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_reserve {
struct Table
{
    char unk00[0xc];
    int count;
};

void hkCachedHashMap_resizeTable(void* table, int capacity);

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_reserve(Table* table, int requested)
{
    int needed = requested + requested;
    int capacity = 8;
    while (capacity < needed)
        capacity += capacity;

    if (capacity > table->count + 1)
        return hkCachedHashMap_resizeTable(table, capacity);
}
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_reserve

// @f4 0x1417c9300
namespace ns_hkCachedHashMap_resizeTable_hkStringMap {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

protected:
    // Rehashes every entry into a fresh table of newcap slots.
    // src: PC_PDB_2019 0x1417c9300
    void resizeTable(int newcap)
    {
        int oldcap = m_hashMod + 1;
        Elem* oldelem = m_elem;
        m_elem = static_cast<Elem*>(Allocator::get(this).blockAlloc(newcap * static_cast<int>(sizeof(Elem))));
        hkString_memSet(m_elem, 0xff, newcap * static_cast<int>(sizeof(Elem)));
        m_numElems = 0;
        m_hashMod = newcap - 1;

        for (int i = 0; i < oldcap; ++i)
        {
            if (oldelem[i].hash != hkUlong(-1))
            {
                insert(oldelem[i].key, oldelem[i].value);
            }
        }

        Allocator::get(this).blockFree(oldelem, oldcap * static_cast<int>(sizeof(Elem)));
    }

public:

    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator>::resizeTable(int newcap);
}   // namespace ns_hkCachedHashMap_resizeTable_hkStringMap

// @f4 0x1417c93d0
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct Dummy;

struct hkStringMapOperations
{
    uint8_t unknown000[0x8];
};

struct hkCachedHashMapElem
{
    uint8_t unknown000[0x10];
    uint64_t value;
};

struct hkCachedHashMap
{
    hkCachedHashMapElem* m_elem;
    int m_numElems;
    int m_hashMod;
    hkStringMapOperations m_ops;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap* object, Dummy* it, uint64_t val)
{
    uint64_t index = (uint64_t)(int)it;
    object->m_elem[index].value = val;
}
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue

// @f4 0x1417c93e0
namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_swap {
struct Object
{
    void* ptr;
    int32_t a;
    int32_t b;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_swap(Object* left, Object* right)
{
    void* leftPtr = left->ptr;
    int64_t leftA = left->a;
    int64_t leftB = left->b;

    left->ptr = right->ptr;
    left->a = right->a;
    left->b = right->b;

    right->ptr = leftPtr;
    right->a = (int32_t)leftA;
    right->b = (int32_t)leftB;
}
}   // namespace ns_hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_swap
