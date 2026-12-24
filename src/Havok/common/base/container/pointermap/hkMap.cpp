// Functions of Havok/common/base/container/pointermap/hkMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dc500
namespace ns_hkMath_max2_int_int_hkMap {
int hkMath_max2_int_int_hkMap(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_max2_int_int_hkMap

// @f4 0x1416dc510
namespace ns_hkMap_ctor_hkMap {
void hkMapBase_ctor_hkMap(void*);

void* hkMap_ctor_hkMap(void* apArg1)
{
    hkMapBase_ctor_hkMap(apArg1);
    return apArg1;
}
}   // namespace ns_hkMap_ctor_hkMap

// @f4 0x1416dc550
namespace ns_hkMapBase_ctor_hkMap {
void hkMapBase_init_hkMap(void*);

void* hkMapBase_ctor_hkMap(void* apArg1)
{
    hkMapBase_init_hkMap(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_ctor_hkMap

// @f4 0x1416dc570
namespace ns_hkMapBase_dtor_hkMap {
struct U64MapBase
{
    void hkMapBase_dtor_hkMap();
};

void U64MapBase::hkMapBase_dtor_hkMap()
{
}
}   // namespace ns_hkMapBase_dtor_hkMap

// @f4 0x1416dc580
namespace ns_hkMap_operator_new_hkMap {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkMap_operator_new_hkMap()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_hkMap

// @f4 0x1416dc5c0
namespace ns_hkMapBase_operator_new_hkMap {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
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
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

void* hkMapBase_operator_new_hkMap()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_hkMap

// @f4 0x1416dc610
namespace ns_hkMap_operator_delete_hkMap {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMap_operator_delete_hkMap(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_hkMap

// @f4 0x1416dc660
namespace ns_hkMapBase_operator_delete_hkMap {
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

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMapBase_operator_delete_hkMap(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_operator_delete_hkMap

// @f4 0x1416dc6e0
namespace ns_hkMapBase_clear_hkMap {
void hkMapBase_clear_hkMap(int64_t *argument1)
{
  int value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int *)((int64_t)argument1 + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    value2 = 0;
    do {
      *(uint64_t *)(value2 + *argument1) = 0xffffffffffffffff;
      value3 = value3 + -1;
      value2 = value2 + 0x10;
    } while (value3 != 0);
  }
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument1 + 1) & 0x80000000;
  return;
}
}   // namespace ns_hkMapBase_clear_hkMap

// @f4 0x1416dc710
namespace ns_hkMapBase_clearAndDeallocate_hkMap {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dc6e0
    void clear();
    // src: PC_PDB_2019 0x1416dc710
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc710 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace ns_hkMapBase_clearAndDeallocate_hkMap

// @f4 0x1416dc770
namespace ns_hkMapBase_findKey_u_int64 {
uint64_t hkMapBase_findKey_u_int64(int64_t *argument1,uint64_t argument2)
{
  uint32_t value1;
  uint64_t value2;
  uint32_t value3;

  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  if (0 < (int)value1) {
    value3 = (int)(argument2 >> 4) * -0x61c8864f & value1;
    value2 = *(uint64_t *)(*argument1 + (uint64_t)value3 * 0x10);
    while (value2 != 0xffffffffffffffff) {
      if (value2 == argument2) {
        return (uint64_t)value3;
      }
      value3 = value3 + 1 & value1;
      value2 = *(uint64_t *)(*argument1 + (uint64_t)value3 * 0x10);
    }
  }
  return (int64_t)(int)(value1 + 1);
}
}   // namespace ns_hkMapBase_findKey_u_int64

// @f4 0x1416dc7d0
namespace ns_hkMap_findOrInsertKey_u_int64_u_int64 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_findOrInsertKey(void*, void*, void*, void*);

void hkMap_findOrInsertKey_u_int64_u_int64(void* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_findOrInsertKey(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}
}   // namespace ns_hkMap_findOrInsertKey_u_int64_u_int64

// @f4 0x1416dc7f0
namespace ns_hkMapBase_findOrInsertKey_hkMemoryAllocator_u_int64_u_int64 {
class Dummy;
class hkMemoryAllocator;

struct hkResult
{
    int m_enum;
};

template <typename K> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };

    Dummy* findOrInsertKey(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc7f0
template <>
Dummy* hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::findOrInsertKey(hkMemoryAllocator& alloc, unsigned __int64 key, unsigned __int64 val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    unsigned int i = (((unsigned int)(key >> 4)) * 0x9e3779b1u) & m_hashMod;
    while (m_elem[i].key != key)
    {
        if (m_elem[i].key == (unsigned __int64)-1)
        {
            m_elem[i].key = key;
            m_elem[i].value = val;
            m_numElems++;
            return (Dummy*)(size_t)i;
        }
        i = (i + 1) & m_hashMod;
    }
    return (Dummy*)(size_t)i;
}
}   // namespace ns_hkMapBase_findOrInsertKey_hkMemoryAllocator_u_int64_u_int64

// @f4 0x1416dc8b0
namespace ns_hkMapBase_get_u_int64_u_int64 {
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

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1416dc8b0
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::get(unsigned __int64 key, unsigned __int64* out) const;
}   // namespace ns_hkMapBase_get_u_int64_u_int64

// @f4 0x1416dc940
namespace ns_hkMapBase_getMemSize {
template <typename K> struct hkMapOperations {};

// Open-addressed hash map storage: m_hashMod + 1 slots of key/value pairs.
template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V val;
    };

    int getMemSize() const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc940
// Bytes used by the slot array (capacity is m_hashMod + 1).
template <>
int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getMemSize() const
{
    return (m_hashMod + 1) * static_cast<int>(sizeof(Pair));
}
}   // namespace ns_hkMapBase_getMemSize

// @f4 0x1416dc950
namespace ns_hkMapBase_getMemStart {
// src: PC_PDB_2019 0x1416dc950  hkMapBase::operator new
struct hkMapBase
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkMapBase::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkMapBase_getMemStart

// @f4 0x1416dc960
namespace ns_hkMapBase_getSize {
// Object whose flags word lives at offset 8.
struct Unk {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t hkMapBase_getSize(Unk* obj) {
    return obj->unk08 & ~(1u << 31);
}
}   // namespace ns_hkMapBase_getSize

// @f4 0x1416dc970
namespace ns_hkMapBase_getSizeInBytesFor {
uint32_t hkMapBase_getSizeInBytesFor(int count)
{
    int needed = count + count;
    int capacity = 8;
    while (capacity < needed)
        capacity += capacity;
    return (uint32_t)capacity << 4;
}
}   // namespace ns_hkMapBase_getSizeInBytesFor

// @f4 0x1416dc990
namespace ns_hkMapBase_getWithDefault_u_int64_u_int64 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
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

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1416dc990
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault(
    unsigned __int64 key, unsigned __int64 def) const;
}   // namespace ns_hkMapBase_getWithDefault_u_int64_u_int64

// @f4 0x1416dc9f0
namespace ns_hkMapOperations_unsigned_int64_hash {
uint32_t hkMapOperations_unsigned_int64_hash(uint64_t value, uint32_t mask)
{
    uint32_t mixed = (uint32_t)(value >> 4) * 0x9e3779b1u;
    return mixed & mask;
}
}   // namespace ns_hkMapOperations_unsigned_int64_hash

// @f4 0x1416dca00
namespace ns_hkMapBase_init_hkMap {
struct FreeEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct IndexPool
{
    FreeEntry* entries;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkMapBase_init_hkMap(IndexPool* pool, FreeEntry* entries, uint32_t byteCount)
{
    pool->entries = entries;
    int count = (int)(byteCount >> 4);
    pool->unk08 = 0x80000000;
    pool->unk0c = count - 1;
    for (int i = 0; i < count; ++i)
        pool->entries[i].unk00 = 0xffffffffffffffff;
}
}   // namespace ns_hkMapBase_init_hkMap

// @f4 0x1416dca50
namespace ns_hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64 {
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

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Inserts or overwrites key; returns whether the key was new.
    // src: PC_PDB_2019 0x1416dca50
    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        hkBool32 isNewKey = true;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                isNewKey = false;
                break;
            }
        }

        m_numElems += isNewKey;

        m_elem[i].key = key;
        m_elem[i].val = val;
        return isNewKey;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkUint32 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(hkMemoryAllocator& alloc, unsigned __int64 key, unsigned __int64 val);
}   // namespace ns_hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64

// @f4 0x1416dcb20
namespace ns_hkMapBase_isOk_hkMap {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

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

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x1416dcb20
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            if (OPS::isValid(m_elem[i].key))
            {
                hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
                while (!OPS::equal(m_elem[j].key, m_elem[i].key))
                {
                    j = (j + 1) & m_hashMod;
                }
            }
        }
        return true;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_hkMap

// @f4 0x1416dcbc0
namespace ns_hkMapBase_remove_u_int64 {
struct LookupTable {
    uint8_t unk00[0xc];
    int count;
};

int64_t hkMapBase_findKey_u_int64(LookupTable* table, const void* key);
void hkMapBase_remove_hkMap(LookupTable* table, int64_t index);

int* hkMapBase_remove_u_int64(LookupTable* table, int* result, const void* key)
{
    int64_t index = hkMapBase_findKey_u_int64(table, key);
    if ((int)index <= table->count)
    {
        hkMapBase_remove_hkMap(table, index);
        *result = 0;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace ns_hkMapBase_remove_u_int64

// @f4 0x1416dcc10
namespace ns_hkMapBase_remove_hkMap {
template <class K> struct hkMapOperations {
    static unsigned hash(K key, unsigned mod) { return unsigned((key >> 4) * 2654435761U) & mod; }
    static void invalidate(K& key) { key = K(-1); }
    static bool isValid(K key) { return key != K(-1); }
};
class Dummy;
template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase {
public:
    typedef Dummy* Iterator;
    void remove(Iterator it);
    struct Pair { KEY key; VAL val; };
    Pair* m_elem;     // 00
    int m_numElems;   // 08
    int m_hashMod;    // 0c
};

// src: PC_PDB_2019 0x1416dcc10
template <>
void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::remove(Iterator it) {
    unsigned i = static_cast<unsigned>(reinterpret_cast<uintptr_t>(it));
    --m_numElems;
    hkMapOperations<unsigned __int64>::invalidate(m_elem[i].key);
    unsigned lo = (i + m_hashMod) & m_hashMod;
    while (hkMapOperations<unsigned __int64>::isValid(m_elem[lo].key))
        lo = (lo + m_hashMod) & m_hashMod;
    lo = (lo + 1) & m_hashMod;
    unsigned empty = i;
    for (i = (i + 1) & m_hashMod; hkMapOperations<unsigned __int64>::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        unsigned hash = hkMapOperations<unsigned __int64>::hash(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
            continue;
        else if ((i < empty) && (hash > empty || hash <= i))
            continue;
        else if (hash > empty && hash < lo)
            continue;
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        hkMapOperations<unsigned __int64>::invalidate(m_elem[i].key);
        empty = i;
    }
}
}   // namespace ns_hkMapBase_remove_hkMap

// @f4 0x1416dcd00
namespace ns_hkMapBase_reserve_hkMap {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkResult
{
    int unknown000;
};

class hkMemoryAllocator;

template <typename T>
struct hkMapOperations;

template <typename K, typename V, typename Ops>
struct hkMapBase;

void hkMapBase_reserve_hkMap(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count);

template <typename K, typename V, typename Ops>
struct hkMapBase
{
    friend void hkMapBase_reserve_hkMap(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count);
protected:
    hkResult resizeTable(hkMemoryAllocator& allocator, int capacity);
};

void hkMapBase_reserve_hkMap(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count)
{
    int doubled = count + count;
    int capacity = 8;
    if (doubled > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < doubled);
    }
    object->resizeTable(allocator, capacity);
}
}   // namespace ns_hkMapBase_reserve_hkMap

// @f4 0x1416dcd30
namespace ns_hkMapBase_resizeTable_hkMap {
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

template<typename KEY>
struct hkMapOperations
{
    static hkUint32 hash(KEY key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key) >> 4) * 2654435761U & mod;
    }

    static void invalidate(KEY& key)
    {
        key = KEY(-1);
    }

    static hkBool32 isValid(KEY key)
    {
        return key != KEY(-1);
    }

    static hkBool32 equal(KEY key0, KEY key1)
    {
        return key0 == key1;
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
    // src: PC_PDB_2019 0x1416dcd30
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

template hkResult hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_hkMap

// @f4 0x1416dce90
namespace ns_hkMap_tryInsert_u_int64_u_int64_hkResult {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkMapBase_tryInsert_hkMemoryAllocator_u_int64_u_int64_hkResult(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkMap_tryInsert_u_int64_u_int64_hkResult(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  hkMapBase_tryInsert_hkMemoryAllocator_u_int64_u_int64_hkResult((uint64_t)(argument1), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace ns_hkMap_tryInsert_u_int64_u_int64_hkResult

// @f4 0x1416dceb0
namespace ns_hkMapBase_tryInsert_hkMemoryAllocator_u_int64_u_int64_hkResult {
struct Map {
    uint64_t unk00;
    int32_t bucketCount;
    int32_t itemCount;
};

extern int* hkMapBase_resizeTable_hkMap(Map* map, int* local, void* key, int32_t newSize);
extern int hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(Map* map, void* key, void* arg3, void* arg4);

int hkMapBase_tryInsert_hkMemoryAllocator_u_int64_u_int64_hkResult(Map* map, void* key, void* arg3, void* arg4, int* out)
{
    int32_t capacity = (map->bucketCount & 0x7fffffff) * 2;
    int32_t count = map->itemCount;
    if (capacity > count)
    {
        int local;
        int value = *hkMapBase_resizeTable_hkMap(map, &local, key, count * 2 + 2);
        *out = value;
        if (value != 0)
            return 0;
    }
    else
    {
        *out = 0;
    }
    return hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(map, key, arg3, arg4);
}
}   // namespace ns_hkMapBase_tryInsert_hkMemoryAllocator_u_int64_u_int64_hkResult
