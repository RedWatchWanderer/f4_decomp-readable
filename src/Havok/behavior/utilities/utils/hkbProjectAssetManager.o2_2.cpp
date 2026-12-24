// Functions of Havok/behavior/utilities/utils/hkbProjectAssetManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141994220
namespace ns_hkStorageStringMap_insert_char_hkbProjectAssetManager_CharacterInfo {
extern uint32_t hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1417c8ad0
class Dummy;

// src: PC_PDB_2019 0x141654ea0
class hkMemoryAllocator;

// src: PC_PDB_2019 hkBool
class hkBool {
public:
    operator bool() const { return m_bool != 0; }

private:
    char m_bool;
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkStringMapOperations {
};

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
struct hkContainerHeapAllocator;

// src: PC_PDB_2019 hkCachedHashMap<hkStringMapOperations,hkContainerHeapAllocator>
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    struct Elem;

    // src: PC_PDB_2019 0x1417c8ee0
    void insert(unsigned __int64 key, unsigned __int64 val);
    // src: PC_PDB_2019 0x1417c8ad0
    Dummy* findKey(unsigned __int64 key) const;
    // src: PC_PDB_2019 0x1417c8d60
    unsigned __int64 getKey(Dummy* it) const;
    // src: PC_PDB_2019 0x1417c90b0
    hkBool isValid(Dummy* it) const;

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

typedef hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> StringHashMap;

// src: PC_PDB_2019 0x141654ea0
namespace hkString {
char* strDup(const char* src, hkMemoryAllocator& alloc);
}

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(StringHashMap* map, Dummy* it, unsigned __int64 val);

struct Type;

// A string-keyed map: thin typed wrappers over the shared hash map.
struct StringMap {
    Dummy* findKey(const char* key) const { return map.findKey((unsigned __int64)key); }
    hkBool isValid(Dummy* it) const { return map.isValid(it); }
    const char* getKey(Dummy* it) const { return (const char*)map.getKey(it); }
    void setValue(Dummy* it, Type* val) { hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&map, it, (unsigned __int64)val); }
    void insert(const char* key, Type* val) { map.insert((unsigned __int64)key, (unsigned __int64)val); }

    StringHashMap map;
};

// A string map that owns copies of its keys.
struct StorageStringMap : StringMap {
};

// Sets the value stored under key, copying the key when it is new, and returns the stored key.
const char* hkStorageStringMap_insert_char_hkbProjectAssetManager_CharacterInfo(StorageStringMap* self, const char* key, Type* val)
{
    Dummy* it = self->findKey(key);
    if (!self->isValid(it))
    {
        key = hkString::strDup(key, *(hkMemoryAllocator*)reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
        self->insert(key, val);
    }
    else
    {
        key = self->getKey(it);
        self->setValue(it, val);
    }
    return key;
}
}   // namespace ns_hkStorageStringMap_insert_char_hkbProjectAssetManager_CharacterInfo

// @f4 0x1419942c0
namespace ns_hkStorageStringMap_insert_char_hkbProjectAssetManager_ProjectDependencies {
struct hkContainerHeapAllocator;
struct hkStringMapOperations;
struct hkBool { uint8_t value; };
struct Dummy;

struct hkbProjectAssetManager_9942c0
{
    struct ProjectDependencies;
};

struct hkbProjectAssetManager_9942c0::ProjectDependencies
{
    uint8_t pad0[0x10];
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
    Dummy* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(const char* key) const;
    hkBool hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(Dummy* entry) const;
    const char* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(Dummy* entry) const;
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t hash, hkbProjectAssetManager_9942c0::ProjectDependencies* value);
};

char* hkString_strDup_char_hkMemoryAllocator(const char* str, hkContainerHeapAllocator& allocator);

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map,
    Dummy* entry, hkbProjectAssetManager_9942c0::ProjectDependencies* value);

template <typename T, typename A>
struct hkStorageStringMap
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    const char* insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val);
};

// src: PC_PDB_2019 0x1419942c0
template <typename T, typename A>
const char* hkStorageStringMap<T, A>::insert(const char* key, hkbProjectAssetManager_9942c0::ProjectDependencies* val)
{
    Dummy* entry = m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(key);
    hkBool valid = m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(entry);
    const char* result;
    if (valid.value == 0)
    {
        result = hkString_strDup_char_hkMemoryAllocator(key, hkContainerHeapAllocator_s_alloc);
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)result, val);
    }
    else
    {
        result = m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(entry);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(&m_map, entry, val);
    }
    return result;
}

template const char* hkStorageStringMap<hkbProjectAssetManager_9942c0::ProjectDependencies*, hkContainerHeapAllocator>::insert(const char*, hkbProjectAssetManager_9942c0::ProjectDependencies*);
}   // namespace ns_hkStorageStringMap_insert_char_hkbProjectAssetManager_ProjectDependencies

// @f4 0x141994360
namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_insert {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994360
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbBehaviorGraph*, hkContainerHeapAllocator>::insert(const char* key, hkbBehaviorGraph* val);
}   // namespace ns_hkStorageStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_insert

// @f4 0x141994400
namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_insert {
typedef size_t hkUlong;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

namespace hkString
{
    char* strDup(const char* src, hkMemoryAllocator& a);
}

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }

    // hkContainerHeapAllocator::s_alloc
    static Allocator hkContainerHeapAllocator_s_alloc;
};

struct hkStringMapOperations;

class Dummy;

template<typename OPS, typename Allocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong getKey(Iterator it) const;
    void insert(hkUlong key, hkUlong val);
    // hkCachedHashMap::setValue (not named in the symbol map)
    void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(Iterator it, hkUlong val);

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

template<typename V, typename Allocator>
class hkStorageStringMap
{
public:
    // Inserts or updates key; new keys are duplicated into the map. Returns the stored key.
    // src: PC_PDB_2019 0x141994400
    const char* insert(const char* key, V val)
    {
        typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator it = m_map.findKey(hkUlong(key));
        const hkBool valid = m_map.isValid(it);
        if (!valid)
        {
            char* k = hkString::strDup(key, hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc);
            m_map.insert(hkUlong(k), hkUlong(val));
            return k;
        }
        const char* k = reinterpret_cast<const char*>(m_map.getKey(it));
        m_map.hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(it, hkUlong(val));
        return k;
    }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

class hkbBehaviorGraph;
class hkbProjectData;

template const char* hkStorageStringMap<hkbProjectData*, hkContainerHeapAllocator>::insert(const char* key, hkbProjectData* val);
}   // namespace ns_hkStorageStringMap_hkbProjectData_hkContainerHeapAllocator_insert

// @f4 0x1419944f0
namespace ns_hkStringMap_isValid_hkbProjectAssetManager {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_isValid_hkbProjectAssetManager(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_isValid_hkbProjectAssetManager

// @f4 0x141994510
namespace ns_hkStringMap_isValid_hkbProjectAssetManager_2 {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_isValid_hkbProjectAssetManager_2(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_isValid_hkbProjectAssetManager_2

// @f4 0x141994530
namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkbBehaviorGraph_hkContainerHeapAllocator_isValid

// @f4 0x141994550
namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkbProjectData_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkbProjectData_hkContainerHeapAllocator_isValid

// @f4 0x141994570
namespace ns_hkPointerMap_remove_hkbAnimationBindingSet {
void hkMapBase_remove_u_int64(void*, void*);

void* hkPointerMap_remove_hkbAnimationBindingSet(void* apArg1, void* apArg2)
{
    hkMapBase_remove_u_int64(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkPointerMap_remove_hkbAnimationBindingSet

// @f4 0x141994590
namespace ns_hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount_hkbProjectAssetManager {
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

// src: PC_PDB_2019 0x141994590
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbCharacterSetup_setAndDontIncrementRefCount_hkbProjectAssetManager

// @f4 0x141994600
namespace ns_hkRefPtr_hkbRagdollInterface_setAndDontIncrementRefCount {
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

// src: PC_PDB_2019 0x141994600
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbRagdollInterface_setAndDontIncrementRefCount

// @f4 0x141994670
namespace ns_hkRefPtr_hkbScriptAssetLoader_setAndDontIncrementRefCount {
// src: PC_PDB_2019 0x141994670

class hkbScriptAssetLoader
{
public:
    virtual ~hkbScriptAssetLoader();
    virtual void addReference();
    virtual void removeReference();
    virtual void deleteThis();

    unsigned short m_referenceCount;    // 0x08: low half of the packed word
    unsigned short m_memSizeAndFlags;   // 0x0a: memory size and flags, beside the count
    char m_pad0[4];                     // 0x0c
    bool m_precompileScripts;           // 0x10
    char m_pad1[7];                     // 0x11
    void* m_scriptEntries;              // 0x18
};

template <typename T>
class hkRefPtr
{
public:
    void setAndDontIncrementRefCount(T* e);

private:
    T* m_pntr;
};

template <typename T>
void hkRefPtr<T>::setAndDontIncrementRefCount(T* e)
{
    T* owned = m_pntr;

    // Only heap objects (the ones that carry memory size and flags) give up a reference.
    if (owned != nullptr && owned != e && owned->m_memSizeAndFlags != 0)
    {
        unsigned int* packed = (unsigned int*)&owned->m_referenceCount;
        unsigned int old;
        unsigned int desired;
        do
        {
            old = *packed;
            desired = (old & 0xffff0000u) | ((old - 1) & 0xffffu);
        } while (_InterlockedCompareExchange((long*)packed, (long)desired, (long)old) != (long)old);

        if ((unsigned short)desired == 0)
            owned->deleteThis();
    }
    m_pntr = e;
}

template class hkRefPtr<hkbScriptAssetLoader>;
}   // namespace ns_hkRefPtr_hkbScriptAssetLoader_setAndDontIncrementRefCount
