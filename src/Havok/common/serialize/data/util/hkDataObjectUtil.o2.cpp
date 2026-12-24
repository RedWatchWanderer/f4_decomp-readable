// Functions of Havok/common/serialize/data/util/hkDataObjectUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1417de200
namespace ns_hkMapBase_getWithDefault_hkDataObject_Handle_int {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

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

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1417de200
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

template int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::getWithDefault(
    hkDataObject_Handle key, int def) const;
}   // namespace ns_hkMapBase_getWithDefault_hkDataObject_Handle_int

// @f4 0x1417de290
namespace ns_hkMapBase_getWithDefault_hkDataObject_Handle_hkDataObject_Handle {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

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

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1417de290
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

template hkDataObject_Handle hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::getWithDefault(
    hkDataObject_Handle key, hkDataObject_Handle def) const;
}   // namespace ns_hkMapBase_getWithDefault_hkDataObject_Handle_hkDataObject_Handle

// @f4 0x1417de350
namespace ns_hkMapBase_hasKey_hkDataObjectUtil {
struct QueryContext
{
    uint64_t unk00;
    uint32_t unk08;
    int32_t limit;
};

extern "C" int hkMapBase_findKey_hkDataObjectUtil(QueryContext* context, void* data);

bool* hkMapBase_hasKey_hkDataObject_Handle(QueryContext* context, bool* output, const void* data)
{
    __m128 scratch = _mm_loadu_ps((const float*)data);
    int value = hkMapBase_findKey_hkDataObjectUtil(context, &scratch);
    *output = value <= context->limit;
    return output;
}
}   // namespace ns_hkMapBase_hasKey_hkDataObjectUtil

// @f4 0x1417de3f0
namespace ns_hkMapBase_init_hkDataObjectUtil {
struct Slot {
    uint64_t unk00;
    uint8_t unk08[0x18];
};

struct Table {
    Slot* slots;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkMapBase_init_hkDataObjectUtil(Table* table, Slot* slots, uint32_t byteSize)
{
    uint32_t count = byteSize >> 5;
    table->slots = slots;
    table->unk08 = 0x80000000;
    uint64_t remaining = count;
    table->unk0c = count - 1;
    if ((int32_t)count > 0)
    {
        uint64_t index = 0;
        do {
            table->slots[index].unk00 = ~0ull;
            ++index;
            --remaining;
        } while (remaining != 0);
    }
}
}   // namespace ns_hkMapBase_init_hkDataObjectUtil

// @f4 0x1417de440
namespace ns_hkMap_insert_hkDataObjectUtil {
// src: PC_PDB_2019 0x1417de440

struct hkDataObject_Handle
{
    void* p0; // 0x00
    void* p1; // 0x08
};

extern char hkContainerHeapAllocator_s_alloc;

extern "C" unsigned int hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_int(const void*, void*, hkDataObject_Handle, int);

extern "C" unsigned int hkMap_insert_hkDataObjectUtil(const void* self, hkDataObject_Handle key, int val)
{
    return hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_int(self, &hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace ns_hkMap_insert_hkDataObjectUtil

// @f4 0x1417de470
namespace ns_hkMap_insert_hkDataObject_Handle_hkDataObject_Handle {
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

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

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

    // Inserts or overwrites key; true when key was new.
    // src: PC_PDB_2019 0x1417de470
    hkBool32 insert(KEY key, VAL val)
    {
        return ParentType::insert(Allocator::get(this), key, val);
    }
};

template hkBool32 hkMap<hkDataObject_Handle, hkDataObject_Handle>::insert(hkDataObject_Handle key, hkDataObject_Handle val);
}   // namespace ns_hkMap_insert_hkDataObject_Handle_hkDataObject_Handle

// @f4 0x1417de4a0
namespace ns_hkMap_insert_hkDataObject_Handle_Copier_LiveObjectInfo {
class hkMemoryAllocator {
public:
    virtual void Slot0();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator {
public:
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
template <typename K> struct hkMapOperations {};

struct hkVariant { void* m_object; void* m_class; };
struct hkDataObject_Handle { void* p0; void* p1; };
namespace Copier {
struct LiveObjectInfo { hkVariant m_variant; int m_refCount; int m_size; };
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

    void* m_elem;
    unsigned int m_numElems;
    unsigned int m_hashMod;
};

template <typename K, typename V, typename Ops, typename A>
class hkMap : public hkMapBase<K, V, Ops>
{
public:
    unsigned int insert(K key, V val);
};

// src: PC_PDB_2019 0x1417de4a0
template <>
unsigned int hkMap<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator>::insert(hkDataObject_Handle key, Copier::LiveObjectInfo val)
{
    return hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::insert(hkContainerHeapAllocator::get(), key, val);
}
}   // namespace ns_hkMap_insert_hkDataObject_Handle_Copier_LiveObjectInfo

// @f4 0x1417de4e0
namespace ns_hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_int {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename T> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);


public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de4e0
template <>
unsigned int hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, int val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_int

// @f4 0x1417de5c0
namespace ns_hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_hkDataObject_Handle {
class hkMemoryAllocator;

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

struct hkResult
{
    int m_enum;
    hkResult() {}
    hkResult(int e) : m_enum(e) {}
};

template <typename T> struct hkMapOperations {};

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };
    unsigned int insert(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);


public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

static inline bool IsEmpty(const hkDataObject_Handle& k) { return k.p0 == (void*)-1; }
static inline bool Equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b) { return a.p0 == b.p0 && a.p1 == b.p1; }

// src: PC_PDB_2019 0x1417de5c0
template <>
unsigned int hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, hkDataObject_Handle val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    uint32_t i = (((uint32_t)((uint64_t)key.p0 >> 4)) * 0x9e3779b1u) & m_hashMod;
    unsigned int isNew = 1;
    while (!IsEmpty(m_elem[i].key))
    {
        if (Equal(m_elem[i].key, key))
        {
            isNew = 0;
            break;
        }
        i = (i + 1) & m_hashMod;
    }
    m_numElems += isNew;
    m_elem[i].key = key;
    m_elem[i].value = val;
    return isNew;
}
}   // namespace ns_hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_hkDataObject_Handle

// @f4 0x1417de6a0
namespace ns_hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_Copier_LiveObjectInfo {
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

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Inserts or overwrites key; returns whether the key was new.
    // src: PC_PDB_2019 0x1417de6a0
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

template hkUint32 hkMapBase<hkDataObject_Handle, Copier::LiveObjectInfo, hkMapOperations<hkDataObject_Handle> >::insert(hkMemoryAllocator& alloc, hkDataObject_Handle key, Copier::LiveObjectInfo val);
}   // namespace ns_hkMapBase_insert_hkMemoryAllocator_hkDataObject_Handle_Copier_LiveObjectInfo

// @f4 0x1417de7b0
namespace ns_hkSerializeMultiMap_insert_hkDataObject_Handle_Copier_PointerPatch {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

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

    VAL getWithDefault(KEY key, VAL def) const;

    hkBool32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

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
    hkBool32 insert(KEY key, VAL val) { return hkMapBase<KEY, VAL, OPS>::insert(Allocator::get(this), key, val); }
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

    // Adds v to the front of the chain of k.
    // src: PC_PDB_2019 0x1417de7b0
    hkBool32 insert(K k, const V& v)
    {
        int next = m_indexMap.getWithDefault(k, -1);
        int i = getFreeIndex();
        Value& slot = m_valueChain[i];
        slot.value = v;
        slot.next = next;
        return m_indexMap.insert(k, i);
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

template hkBool32 hkSerializeMultiMap<hkDataObject_Handle, Copier::PointerPatch, hkMap<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle>, hkContainerHeapAllocator> >::insert(hkDataObject_Handle k, const Copier::PointerPatch& v);
}   // namespace ns_hkSerializeMultiMap_insert_hkDataObject_Handle_Copier_PointerPatch

// @f4 0x1417de870
namespace ns_hkMapBase_isOk_hkDataObjectUtil {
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
    // src: PC_PDB_2019 0x1417de870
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

template hkBool hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_hkDataObjectUtil

// @f4 0x1417de900
namespace ns_Copier_isReferencedObject {
extern uint8_t hkReferencedObjectClass_2[];
extern uint64_t hkClass_isSuperClass(uint64_t, uint64_t, uint64_t);
extern uint64_t hkClass_hasVtable(uint64_t, uint64_t);

uint64_t Copier_isReferencedObject(uint64_t argument1,uint64_t argument2)
{
  char *value1;
  uint8_t buffer18 [8];
  uint8_t buffer20 [8];

  value1 = (char *)hkClass_hasVtable((uint64_t)(argument2), (uint64_t)(buffer18));
  if (*value1 != '\0') {
    value1 = (char *)hkClass_isSuperClass((uint64_t)(hkReferencedObjectClass_2), (uint64_t)(buffer20), (uint64_t)(argument2));
    if (*value1 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace ns_Copier_isReferencedObject

// @f4 0x1417dead0
namespace ns_Copier_postFinishObjects {
typedef void (*Callback1V)(uint64_t);
extern uint64_t hkClass_getAttribute(uint64_t, uint64_t);

void Copier_postFinishObjects(int64_t argument1)
{
  uint64_t value1;
  uint64_t *value2;
  uint64_t *value3;

  value3 = *(uint64_t **)(argument1 + 0x58);
  if (value3 < value3 + (int64_t)*(int *)(argument1 + 0x60) * 2) {
    do {
      value1 = *value3;
      value2 = (uint64_t *)hkClass_getAttribute((uint64_t)(value3[1]), (uint64_t)("hk.PostFinish"));
      ((Callback1V)(*(uint64_t *)*value2))((uint64_t)(value1));
      value3 = value3 + 2;
    } while (value3 < (uint64_t *)
                      ((int64_t)*(int *)(argument1 + 0x60) * 0x10 + *(int64_t *)(argument1 + 0x58)));
  }
  return;
}
}   // namespace ns_Copier_postFinishObjects

// @f4 0x1417deb40
namespace ns_Copier_processPointersAndAllocations {
// src: Havok 2013.2.0 SDK, Common/Serialize/Data/Util/hkDataObjectUtil.cpp

class hkClassNameRegistry;
class hkPackfileData;

// hkDataObjectDeclarations.h
struct hkDataObject_Handle
{
    void* p0;
    void* p1;
    hkBool32 operator==(const hkDataObject_Handle& h) const { return p0 == h.p0 && p1 == h.p1; }
    hkBool32 operator!=(const hkDataObject_Handle& h) const { return p0 != h.p0 || p1 != h.p1; }
};

template <>
struct hkMapOperations<hkDataObject_Handle>
{
    inline static unsigned hash(hkDataObject_Handle key, unsigned mod) { return unsigned(((hkUlong(key.p0) >> 4) * 2654435761U) & (unsigned)(-1)) & mod; }
    inline static void invalidate(hkDataObject_Handle& key) { key.p0 = (void*)(hkUlong)(-1); key.p1 = (void*)(hkUlong)(-1); }
    inline static hkBool32 isValid(hkDataObject_Handle key) { return key.p0 != (void*)(hkUlong)(-1); }
    inline static hkBool32 equal(hkDataObject_Handle key0, hkDataObject_Handle key1) { return key0 == key1; }
};

// hkSerializeMultiMap.h (declarations only)
template <typename KeyType, typename ItemType, typename IndexMapType>
class hkSerializeMultiMap
{
public:
    struct Value
    {
        ItemType value;
        int next;
    };

    hkArray<Value> m_valueChain;
    IndexMapType m_indexMap;
    int m_freeChainStart;
};

// hkCachedHashMap.h, hkStringMap.h (declarations only)
template <typename MapOps, typename MapAlloc>
class hkCachedHashMap
{
protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    MapOps m_ops;
};

struct hkStringMapOperations
{
};

template <typename StoredData, typename MapAlloc = hkContainerHeapAllocator>
class hkStringMap
{
private:
    hkCachedHashMap<hkStringMapOperations, MapAlloc> m_map;
};

// hkResource.h, hkPackfileData.h (the members this function touches)
class hkResource : public hkReferencedObject
{
public:
    struct Export
    {
        const char* name;
        void* data;
    };

    struct Import
    {
        const char* name;
        void** location;
    };
};

class hkPackfileData : public hkResource
{
public:
    void addAllocation(void* p) { m_memory.pushBack(p); }
    void addChunk(void* p, int n, HK_MEMORY_CLASS c) { m_chunks.pushBack(Chunk(p, n, c)); }

protected:
    struct Chunk
    {
        Chunk(void* p, int n, HK_MEMORY_CLASS c) : pointer(p), numBytes(n), memClass(c) {}
        Chunk() {}
        void* pointer;
        int numBytes;
        HK_MEMORY_CLASS memClass;
    };

    typedef hkPointerMap<void*, const char*> TrackedObjectMap;
    typedef hkStringMap<const void*> TrackedTypeMap;

    void* m_topLevelObject;
    char* m_name;
    TrackedObjectMap m_trackedObjects;
    mutable TrackedTypeMap m_trackedTypes;
    hkRefPtr<const hkClassNameRegistry> m_packfileClassRegistry;
    hkBool32 m_destructorsEnabled;
    hkArray<void*> m_memory;
    hkArray<Chunk> m_chunks;
    hkArray<Export> m_exports;
    hkArray<Import> m_imports;
    hkArray<hkVariant> m_postFinishObjects;
};

// hkDataObjectToNative.h
class hkDataObjectToNative
{
public:
    struct PointerInfo
    {
        hkDataObject_Handle m_handle;
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    struct Alloc
    {
        void* m_addr;
        int m_size;
    };

    struct CopyInfoOut
    {
        hkArray<PointerInfo>::Temp pointersOut;
        hkArray<Alloc>::Temp allocs;
    };
};

struct Copier
{
    struct LiveObjectInfo
    {
        hkVariant m_variant;
        int m_refCount;
        int m_size;
    };

    struct PointerPatch
    {
        void* m_addr;
        hkBool m_isVariant;
        hkBool m_isOwning;
    };

    typedef hkMap<hkDataObject_Handle, int> IndexMapType;
    typedef hkMap<hkDataObject_Handle, LiveObjectInfo> LiveObjectInfoFromHandle;

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch, IndexMapType> m_pointerPatchesFromHandle;
    LiveObjectInfoFromHandle m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;

    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    hkBool32 m_allocatedOnHeap;
    hkBool32 m_destroyOnCopy;

    hkResult resolvePointer(const PointerPatch& patch, const hkDataObject_Handle& handle);
    hkResult processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& infoOut);
};

hkResult Copier::processPointersAndAllocations(const hkDataObjectToNative::CopyInfoOut& infoOut)
{
    // remember any allocations
    for (int i = 0; i < infoOut.allocs.getSize(); ++i)
    {
        const hkDataObjectToNative::Alloc& alloc = infoOut.allocs[i];
        if (alloc.m_size != -1)
        {
            m_trackedData->addChunk(alloc.m_addr, alloc.m_size, HK_MEMORY_CLASS_SERIALIZE);
        }
        else
        {
            m_trackedData->addAllocation(alloc.m_addr);
        }
    }

    // handle any pointers
    for (int i = 0; i < infoOut.pointersOut.getSize(); ++i)
    {
        const hkDataObjectToNative::PointerInfo& info = infoOut.pointersOut[i];
        PointerPatch patch = { info.m_addr, info.m_isVariant, info.m_isOwning };
        if (resolvePointer(patch, info.m_handle) == HK_FAILURE)
        {
            return HK_FAILURE; // circular ref
        }
    }
    return HK_SUCCESS;
}
}   // namespace ns_Copier_processPointersAndAllocations

// @f4 0x1417deca0
namespace ns_hkArray_void_hkContainerHeapAllocator_pushBack_hkDataObjectUtil {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_void_hkContainerHeapAllocator_pushBack_hkDataObjectUtil

// @f4 0x1417ded00
namespace ns_hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_pushBack {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_pushBack(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_pushBack

// @f4 0x1417ded60
namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_pushBack {
struct Entry
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(unsigned char* allocator, Array* array, int entrySize);

void hkArray_hkDataObject_Handle_hkContainerHeapAllocator_pushBack(Array* array, const Entry* source)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
    {
        entry->unknown000 = source->unknown000;
        entry->unknown008 = source->unknown008;
    }
    array->count++;
}
}   // namespace ns_hkArray_hkDataObject_Handle_hkContainerHeapAllocator_pushBack

// @f4 0x1417dedc0
namespace ns_hkMapBase_remove_hkDataObjectUtil {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417dedc0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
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
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_hkDataObjectUtil

// @f4 0x1417deee0
namespace ns_hkMapBase_remove_hkDataObject_Handle_hkDataObjectUtil {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Types/hkBaseTypes.h, Common/Base/Types/hkBaseDefs.h, Common/Serialize/Data/hkDataObjectDeclarations.h

typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <typename KEY>
struct hkMapOperations;

template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    typedef class Dummy* Iterator;

    hkBool isValid(Iterator it) const;
    // src: PC_PDB_2019 0x1417dd9b0
    Iterator findKey(KEY key) const;
    // src: PC_PDB_2019 0x1417def40
    void remove(Iterator it);
    // src: PC_PDB_2019 0x1417deee0
    hkResult remove(KEY key);

protected:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

template <typename KEY, typename VAL, typename OPS>
inline hkBool hkMapBase<KEY, VAL, OPS>::isValid(Iterator it) const
{
    int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
    return i <= m_hashMod;
}

// src: PC_PDB_2019 0x1417deee0 (function name)
template <typename KEY, typename VAL, typename OPS>
hkResult hkMapBase<KEY, VAL, OPS>::remove(KEY key)
{
    Iterator it = findKey(key);
    if (isValid(it))
    {
        remove(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::remove(
    hkDataObject_Handle key);
}   // namespace ns_hkMapBase_remove_hkDataObject_Handle_hkDataObjectUtil

// @f4 0x1417def40
namespace ns_hkMapBase_remove_hkDataObjectUtil_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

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

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1417def40
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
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
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template void hkMapBase<hkDataObject_Handle, hkDataObject_Handle, hkMapOperations<hkDataObject_Handle> >::remove(Dummy* it);
}   // namespace ns_hkMapBase_remove_hkDataObjectUtil_2
