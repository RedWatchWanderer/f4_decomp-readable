// Functions of Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ac4030
namespace ns_hkCachedHashMap_operator_delete_hkDefaultMemoryTracker {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkCachedHashMap_operator_delete_hkDefaultMemoryTracker(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkCachedHashMap_operator_delete_hkDefaultMemoryTracker

// @f4 0x141ac4080
namespace ns_hkCachedHashMap_operator_assign_hkDefaultMemoryTracker {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

extern hkMemoryAllocator* hkDefaultMemoryTrackerAllocator_s_allocator;

namespace hkString
{
    void memCpy(void* dst, const void* src, int n);
}

struct hkStringMapOperations
{
};

struct hkDefaultMemoryTrackerAllocator
{
};

template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
    struct Elem
    {
        char data[24];
    };

    hkCachedHashMap& operator=(const hkCachedHashMap* other);

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

// src: PC_PDB_2019 0x141ac4080
template <>
hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>&
hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator=(const hkCachedHashMap* other)
{
    hkMemoryAllocator& allocator = *hkDefaultMemoryTrackerAllocator_s_allocator;
    allocator.blockFree(m_elem, (m_hashMod + 1) * (int)sizeof(Elem));
    m_hashMod = other->m_hashMod;
    m_numElems = other->m_numElems;
    m_elem = (Elem*)allocator.blockAlloc((m_hashMod + 1) * (int)sizeof(Elem));
    hkString::memCpy(m_elem, other->m_elem, (m_hashMod + 1) * (int)sizeof(Elem));
    return *this;
}
}   // namespace ns_hkCachedHashMap_operator_assign_hkDefaultMemoryTracker

// @f4 0x141ac4110
namespace ns_hkDefaultMemoryTracker_scalar_deleting_dtor {
void hkDefaultMemoryTracker_dtor(void*);

void* hkDefaultMemoryTracker_scalar_deleting_dtor(void* apArg1)
{
    hkDefaultMemoryTracker_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkDefaultMemoryTracker_scalar_deleting_dtor

// @f4 0x141ac41c0
namespace ns_hkCachedHashMap_findKey {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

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

    // The slot holding key, or the end iterator (capacity) when absent.
    // src: PC_PDB_2019 0x141ac41c0
    Iterator findKey(hkUlong key) const
    {
        hkUlong hash = m_ops.hash(key);
        for (hkUlong i = hash & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

struct hkDefaultMemoryTrackerAllocator;

template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::findKey(hkUlong key) const;
}   // namespace ns_hkCachedHashMap_findKey

// @f4 0x141ac42a0
namespace ns_hkCachedHashMap_findOrInsertKey_hkDefaultMemoryTracker {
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

struct hkDefaultMemoryTrackerAllocator;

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

    // The slot of key, inserting it with value when absent.
    // src: PC_PDB_2019 0x141ac42a0
    Iterator findOrInsertKey(hkUlong key, hkUlong value)
    {
        if ((m_numElems + m_numElems) > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUlong hash = m_ops.hash(key);
        hkUlong i;
        for (i = hash & m_hashMod; true; i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
            else if (m_elem[i].hash == hkUlong(-1))
            {
                break;
            }
        }

        m_elem[i].hash = hash;
        m_elem[i].key = key;
        m_elem[i].value = value;
        m_numElems += 1;
        return reinterpret_cast<Iterator>(i);
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::findOrInsertKey(hkUlong key, hkUlong value);
}   // namespace ns_hkCachedHashMap_findOrInsertKey_hkDefaultMemoryTracker

// @f4 0x141ac43a0
namespace ns_hkCachedHashMap_get {
typedef uint64_t hkUlong;

enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};

class hkBool {
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkStringMapOperations {
    void* m_unused;
};

struct hkDefaultMemoryTrackerAllocator;

template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong hkCachedHashMap_getValue(Iterator it) const;

    hkResult get(hkUlong key, hkUlong* out) const;

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// src: PC_PDB_2019 0x141ac43a0
template <typename Operations, typename Allocator>
hkResult hkCachedHashMap<Operations, Allocator>::get(hkUlong key, hkUlong* out) const
{
    Iterator it = findKey(key);
    if (isValid(it)) {
        *out = hkCachedHashMap_getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::get(hkUlong key, hkUlong* out) const;
}   // namespace ns_hkCachedHashMap_get

// @f4 0x141ac4440
namespace ns_hkDefaultMemoryTracker_getClassType {
extern unsigned char hkDefaultMemoryTrackerClass[];

void* hkDefaultMemoryTracker_getClassType()
{
    return hkDefaultMemoryTrackerClass;
}
}   // namespace ns_hkDefaultMemoryTracker_getClassType

// @f4 0x141ac4450
namespace ns_hkCachedHashMap_getIterator_hkDefaultMemoryTracker {
struct hkStringMapOperations
{
    char m_unused;
};

struct hkDefaultMemoryTrackerAllocator
{
    char m_unused;
};

class Dummy
{
    char m_unused;
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    struct Elem
    {
        long long m_key;
        char m_pad[16];
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    Dummy* getIterator() const;
};

// src: PC_PDB_2019 0x141ac4450
Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getIterator() const
{
    int result = 0;
    long long counter = result;
    if (counter <= m_hashMod)
    {
        Elem* elem = m_elem;
        do
        {
            if (elem->m_key != -1)
            {
                break;
            }
            ++counter;
            ++result;
            elem = (Elem*)((char*)elem + sizeof(Elem));
        } while (counter <= m_hashMod);
    }
    return (Dummy*)(__int64)result;
}
}   // namespace ns_hkCachedHashMap_getIterator_hkDefaultMemoryTracker

// @f4 0x141ac4480
namespace ns_hkStringMap_getIterator_hkDefaultMemoryTracker {
void hkCachedHashMap_getIterator_hkDefaultMemoryTracker();

void hkStringMap_getIterator_hkDefaultMemoryTracker(void)
{
    hkCachedHashMap_getIterator_hkDefaultMemoryTracker();
    return;
}
}   // namespace ns_hkStringMap_getIterator_hkDefaultMemoryTracker

// @f4 0x141ac4490
namespace ns_hkCachedHashMap_getKey {
struct hkStringMapOperations {};
struct hkDefaultMemoryTrackerAllocator {};
template <class Ops, class Allocator>
class hkCachedHashMap {
public:
    struct Dummy;
    struct Elem { size_t hash; size_t key; size_t value; };
    size_t getKey(Dummy* it) const;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
};
typedef hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator> TrackerStrMap;

// src: PC_PDB_2019 0x141ac4490
template <>
size_t TrackerStrMap::getKey(Dummy* it) const {
    int i = static_cast<int>(reinterpret_cast<size_t>(it));
    return m_elem[i].key;
}
}   // namespace ns_hkCachedHashMap_getKey

// @f4 0x141ac44a0
namespace ns_hkCachedHashMap_getNext {
typedef size_t hkUlong;

class Dummy;

struct hkStringMapOperations {};
struct hkDefaultMemoryTrackerAllocator {};

template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    struct Elem {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Iterator getNext(Iterator it) const {
        int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
        for (i += 1; i <= m_hashMod; ++i) {
            if (m_elem[i].hash != hkUlong(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

// src: PC_PDB_2019 0x141ac44a0
template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getNext(Dummy* it) const;
}   // namespace ns_hkCachedHashMap_getNext

// @f4 0x141ac44e0
namespace ns_hkStringMap_getNext {
void hkCachedHashMap_getNext();

void hkStringMap_getNext(void)
{
    hkCachedHashMap_getNext();
    return;
}
}   // namespace ns_hkStringMap_getNext

// @f4 0x141ac44f0
namespace ns_hkCachedHashMap_getOrInsert_hkDefaultMemoryTracker {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint64_t m0;
};

void* hkCachedHashMap_findKey(void*, uint64_t);
Object* hkCachedHashMap_isValid(void*, void*, void*);
uint64_t hkCachedHashMap_getValue(void*, void*);
void hkCachedHashMap_insert(void*, uint64_t, uint64_t);

uint64_t hkCachedHashMap_getOrInsert_hkDefaultMemoryTracker(void* apArg1, uint64_t apArg2, uint64_t apArg3)
{
    void* tmp;
    void* result = hkCachedHashMap_findKey(apArg1, apArg2);
    Object* result2 = hkCachedHashMap_isValid(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        return hkCachedHashMap_getValue(apArg1, result);
    }
    hkCachedHashMap_insert(apArg1, apArg2, apArg3);
    return apArg3;
}
}   // namespace ns_hkCachedHashMap_getOrInsert_hkDefaultMemoryTracker

// @f4 0x141ac4580
namespace ns_hkCachedHashMap_getValue {
uint64_t hkCachedHashMap_getValue(int64_t *argument1,int argument2)
{
  return *(uint64_t *)(*argument1 + 0x10 + (int64_t)argument2 * 0x18);
}
}   // namespace ns_hkCachedHashMap_getValue

// @f4 0x141ac4590
namespace ns_hkStringMap_getValue {
class Dummy;
struct hkStringMapOperations;
struct hkDefaultMemoryTrackerAllocator;

class hkMemoryTracker
{
public:
    struct TypeDefinition;
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
    // getValue(Iterator): the 64-bit value stored in the entry the iterator points at.
    unsigned __int64 hkCachedHashMap_getValue(Dummy* it) const;
};

template <typename V, typename ALLOC>
class hkStringMap
{
public:
    typedef Dummy* Iterator;

    V getValue(Iterator it) const;

protected:
    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// Returns the value of the entry the iterator points at.
// src: reasoned name; sits with getIterator (0x141ac4480) and getNext (0x141ac44e0) of the same
// hkStringMap instance, which forward to hkCachedHashMap in the same way.
template <typename V, typename ALLOC>
V hkStringMap<V, ALLOC>::getValue(Iterator it) const
{
    return (V)m_map.hkCachedHashMap_getValue(it);
}

template const hkMemoryTracker::TypeDefinition*
hkStringMap<const hkMemoryTracker::TypeDefinition*, hkDefaultMemoryTrackerAllocator>::getValue(Dummy* it) const;
}   // namespace ns_hkStringMap_getValue

// @f4 0x141ac45a0
namespace ns_hkCachedHashMap_getWithDefault_hkDefaultMemoryTracker {
struct hkStringMapOperations {};
struct hkDefaultMemoryTrackerAllocator {};

struct hkResult {
    enum Result { HK_SUCCESS = 0, HK_FAILURE = 1 };
    Result m_result;
    hkResult(Result r) : m_result(r) {}
};

template<class OPS, class ALLOC>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    hkResult get(unsigned __int64 key, unsigned __int64* value) const;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

// src: PC_PDB_2019 0x141ac45a0
template<class OPS, class ALLOC>
unsigned __int64 hkCachedHashMap<OPS, ALLOC>::getWithDefault(unsigned __int64 key, unsigned __int64 def) const {
    unsigned __int64 ret = def;
    get(key, &ret);
    return ret;
}

template unsigned __int64 hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getWithDefault(unsigned __int64, unsigned __int64) const;
}   // namespace ns_hkCachedHashMap_getWithDefault_hkDefaultMemoryTracker

// @f4 0x141ac45f0
namespace ns_hkCachedHashMap_hasKey {
extern uint64_t hkCachedHashMap_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkCachedHashMap_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkCachedHashMap_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace ns_hkCachedHashMap_hasKey

// @f4 0x141ac4630
namespace ns_hkCachedHashMap_insert {
// src: PC_PDB_2019 0x141654840
namespace hkString {
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 (hkStringMapOperations: string keys hashed as h = 31 * h + c)
struct hkStringMapOperations {
    unsigned __int64 hash(unsigned __int64 key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        unsigned __int64 h = 0;
        for (int i = 0; p[i] != 0; ++i) {
            h = 31 * h + p[i];
        }
        return h & 0x7fffffffffffffffULL;
    }
    bool equal(unsigned __int64 a, unsigned __int64 b) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(a), reinterpret_cast<const char*>(b)) == 0;
    }
};

// src: PC_PDB_2019 (allocator tag type)
struct hkDefaultMemoryTrackerAllocator;

// src: PC_PDB_2019 (hkCachedHashMap: open-addressing map that keeps each key's hash)
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    void insert(unsigned __int64 key, unsigned __int64 value);

protected:
    // src: PC_PDB_2019 0x141ac4b40 (this instantiation)
    void resizeTable(int newSize);

    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0C
    Operations m_ops;  // 10
};

// src: PC_PDB_2019 0x141ac4630
template <class Operations, class Allocator>
void hkCachedHashMap<Operations, Allocator>::insert(unsigned __int64 key, unsigned __int64 value)
{
    unsigned __int64 hash = m_ops.hash(key);
    if (m_numElems + m_numElems > m_hashMod) {
        resizeTable(m_hashMod + m_hashMod + 2);
    }
    unsigned __int64 i;
    for (i = hash & m_hashMod; m_elem[i].hash != static_cast<unsigned __int64>(-1); i = (i + 1) & m_hashMod) {
        if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key)) {
            m_elem[i].hash = hash;
            m_elem[i].key = key;
            m_elem[i].value = value;
            return;
        }
    }
    m_numElems += 1;
    m_elem[i].hash = hash;
    m_elem[i].key = key;
    m_elem[i].value = value;
}

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::insert(unsigned __int64, unsigned __int64);
}   // namespace ns_hkCachedHashMap_insert

// @f4 0x141ac47b0
namespace ns_hkCachedHashMap_isOk {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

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

    // Checks that every entry can be found again from its hash.
    // src: PC_PDB_2019 0x141ac47b0
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            hkUlong hash = m_elem[i].hash;
            if (hash != hkUlong(-1))
            {
                hkUlong key = m_elem[i].key;
                for (hkUlong j = hash & m_hashMod; true; j = (j + 1) & m_hashMod)
                {
                    if (m_elem[j].hash == hash && m_ops.equal(key, m_elem[j].key))
                    {
                        break;
                    }
                }
            }
        }
        return true;
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

struct hkDefaultMemoryTrackerAllocator;

template hkBool hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::isOk() const;
}   // namespace ns_hkCachedHashMap_isOk

// @f4 0x141ac4870
namespace ns_hkCachedHashMap_isValid {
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


Object2* hkCachedHashMap_isValid(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkCachedHashMap_isValid

// @f4 0x141ac4880
namespace ns_hkStringMap_isValid_hkDefaultMemoryTracker {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_hkDefaultMemoryTracker(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_isValid_hkDefaultMemoryTracker

// @f4 0x141ac48a0
namespace ns_hkCachedHashMap_merge {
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
    // src: PC_PDB_2019 0x141ac48a0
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

struct hkDefaultMemoryTrackerAllocator;

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::merge(const hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>& other);
}   // namespace ns_hkCachedHashMap_merge

// @f4 0x141ac4910
namespace ns_hkCachedHashMap_remove_u_int64 {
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

void* hkCachedHashMap_findKey(void*, void*, void*);
Object* hkCachedHashMap_isValid(void*, void*, void*);
void hkCachedHashMap_remove_Dummy(void*, void*);

void* hkCachedHashMap_remove_u_int64(void* apArg1, Object2* apArg2, void* apArg3)
{
    __int64 tmp;
    void* result = hkCachedHashMap_findKey(apArg1, apArg3, apArg3);
    Object* result2 = hkCachedHashMap_isValid(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        hkCachedHashMap_remove_Dummy(apArg1, result);
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkCachedHashMap_remove_u_int64

// @f4 0x141ac4990
namespace ns_hkCachedHashMap_remove_Dummy {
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

struct hkDefaultMemoryTrackerAllocator;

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
    // src: PC_PDB_2019 0x141ac4990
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

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::remove(Dummy* it);
}   // namespace ns_hkCachedHashMap_remove_Dummy

// @f4 0x141ac4b00
namespace ns_hkStringMap_reset {
// addr: 0x141ac4b00
// src: reasoned name -- map swap helper

struct hkStringMapOperations {};

struct hkCachedHashMap {
    uint8_t storage[0x20];
};

extern "C" {
void hkCachedHashMap_ctor(hkCachedHashMap* self, hkStringMapOperations ops);
void hkCachedHashMap_swap(hkCachedHashMap* self, hkCachedHashMap* other);
void hkCachedHashMap_dtor(hkCachedHashMap* self);
}

void hkStringMap_reset(void* object)
{
    hkCachedHashMap map;
    hkCachedHashMap_ctor(&map, hkStringMapOperations());
    hkCachedHashMap_swap(reinterpret_cast<hkCachedHashMap*>(object), &map);
    hkCachedHashMap_dtor(&map);
}
}   // namespace ns_hkStringMap_reset

// @f4 0x141ac4b40
namespace ns_hkCachedHashMap_resizeTable_hkDefaultMemoryTracker {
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

struct hkDefaultMemoryTrackerAllocator
{
    static hkMemoryAllocator& get(const void*);
};

// The memory tracker's allocator.
extern hkMemoryAllocator* hkDefaultMemoryTrackerAllocator_s_allocator;

inline hkMemoryAllocator& hkDefaultMemoryTrackerAllocator::get(const void*)
{
    return *hkDefaultMemoryTrackerAllocator_s_allocator;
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
    // src: PC_PDB_2019 0x141ac4b40
    void resizeTable(int newcap)
    {
        hkMemoryAllocator& alloc = Allocator::get(this);
        int oldcap = m_hashMod + 1;
        Elem* oldelem = m_elem;
        m_elem = static_cast<Elem*>(alloc.blockAlloc(newcap * static_cast<int>(sizeof(Elem))));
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

        alloc.blockFree(oldelem, oldcap * static_cast<int>(sizeof(Elem)));
    }

public:

    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::resizeTable(int newcap);
}   // namespace ns_hkCachedHashMap_resizeTable_hkDefaultMemoryTracker

// @f4 0x141ac4c10
namespace ns_hkCachedHashMap_swap {
// src: PC_PDB_2019 0x141ac4c10
struct MapPair
{
    void* elem;
    int numElems;
    int hashMod;
};

void hkCachedHashMap_swap(MapPair* self, MapPair* other)
{
    void* savedElem = self->elem;
    long long savedNum = self->numElems;
    long long savedMod = self->hashMod;

    self->elem = other->elem;
    self->numElems = other->numElems;
    self->hashMod = other->hashMod;

    other->elem = savedElem;
    other->numElems = static_cast<int>(savedNum);
    other->hashMod = static_cast<int>(savedMod);
}
}   // namespace ns_hkCachedHashMap_swap
