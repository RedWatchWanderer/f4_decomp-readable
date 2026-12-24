// Functions of Havok/common/serialize/typemanager/hkTypeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141938010
namespace ns_hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkTypeManager_Type_hkContainerHeapAllocator_isValid

// @f4 0x141938040
namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkTypeManager_Type_hkContainerHeapAllocator_pushBack

// @f4 0x1419380a0
namespace ns_hkPointerMultiMap_unsigned_int_hkTypeManager_Type_remove {
struct hkResult {
    int m_enum;
};

struct hkTypeManager {
    struct Type;
};

template <typename T>
struct hkMultiMapOperations {};

struct hkContainerHeapAllocator {};

template <typename K, typename V, typename Ops = hkMultiMapOperations<K>, typename Alloc = hkContainerHeapAllocator>
class hkMultiMap {
public:
    hkResult remove(K key, V val);
};

template <typename K, typename V>
class hkPointerMultiMap {
public:
    hkResult remove(K key, V val);

    hkMultiMap<uint64_t, uint64_t> m_map;
};

// src: PC_PDB_2019 0x1419380a0
template <typename K, typename V>
hkResult hkPointerMultiMap<K, V>::remove(K key, V val) {
    return m_map.remove(static_cast<uint64_t>(key), reinterpret_cast<uint64_t>(val));
}

template hkResult hkPointerMultiMap<unsigned int, hkTypeManager::Type*>::remove(unsigned int key, hkTypeManager::Type* val);
}   // namespace ns_hkPointerMultiMap_unsigned_int_hkTypeManager_Type_remove

// @f4 0x1419380c0
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_char {
class Dummy;
class hkMemoryAllocator;
struct hkStringMapOperations {};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

namespace hkString
{
    void strFree(char* s, hkMemoryAllocator& a);
}

struct hkResult
{
    enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
    hkResult(hkResultEnum e) : m_enum(e) {}
    hkResultEnum m_enum;
};
namespace hkTypeManager { struct Type; }

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    void clear();
    Dummy* getIterator() const;
    Dummy* getNext(Dummy* it) const;
    uint64_t getKey(Dummy* it) const;
    Dummy* findKey(uint64_t key) const;
    void remove(Dummy* it);
    hkBool isValid(Dummy* it) const;
    char data[24];
};

template <typename V, typename Alloc>
class hkStringMap
{
public:
    typedef Dummy* Iterator;
    Iterator getIterator() const { return m_map.getIterator(); }
    const char* getKey(Iterator i) const { return (const char*)m_map.getKey(i); }
    Iterator getNext(Iterator i) const { return m_map.getNext(i); }
    hkBool isValid(Iterator i) const { return m_map.isValid(i); }
    void clear() { m_map.clear(); }
    Iterator findKey(const char* key) const { return m_map.findKey((uint64_t)key); }
    void remove(Iterator i) { m_map.remove(i); }

    hkCachedHashMap<hkStringMapOperations, Alloc> m_map;
};

template <typename V, typename Alloc>
class hkStorageStringMap : public hkStringMap<V, Alloc>
{
public:
    hkResult remove(const char* key);
};

// src: PC_PDB_2019 0x1419380c0
template <typename V, typename Alloc>
hkResult hkStorageStringMap<V, Alloc>::remove(const char* key)
{
    typename hkStringMap<V, Alloc>::Iterator i = this->findKey(key);
    if (this->isValid(i))
    {
        hkString::strFree(const_cast<char*>(this->getKey(i)), hkContainerHeapAllocator().get());
        hkStringMap<V, Alloc>::remove(i);
        return hkResult::HK_SUCCESS;
    }
    return hkResult::HK_FAILURE;
}

template hkResult hkStorageStringMap<hkTypeManager::Type*, hkContainerHeapAllocator>::remove(const char*);
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_char

// @f4 0x141938150
namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_Dummy {
extern char hkContainerHeapAllocator_s_alloc;

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey();
void hkString_strFree_char_hkMemoryAllocator(void* self, const char* name);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(void* self, void* arg);

struct Object
{
    void* unk00;
};

void hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove(Object* self, void* arg)
{
    void* result = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey();
    hkString_strFree_char_hkMemoryAllocator(result, &hkContainerHeapAllocator_s_alloc);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_remove_Dummy(self, arg);
}
}   // namespace ns_hkStorageStringMap_hkTypeManager_Type_hkContainerHeapAllocator_remove_Dummy
