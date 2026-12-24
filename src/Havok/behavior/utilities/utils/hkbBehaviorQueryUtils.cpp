// Functions of Havok/behavior/utilities/utils/hkbBehaviorQueryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>

// @f4 0x141a813a0
namespace ns_hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

struct hkLocalPointerMap {
    char pad[0x10];
    void* m_storage;
    int m_sizeInBytes;

    void* init(void* buf, int bytes);   // src: reasoned
    hkLocalPointerMap* hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor(int numKeys);
};
int hkMapBase_getSizeInBytesFor(int numKeys);
void hkMapBase_init_hkMap(void* self, void* buf, int bytes);

hkLocalPointerMap* hkLocalPointerMap::hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor(int numKeys)
{
    int bytes = hkMapBase_getSizeInBytesFor(numKeys);
    m_sizeInBytes = bytes;
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_storage = stack->fastBlockAlloc(bytes);
    hkMapBase_init_hkMap(this, m_storage, m_sizeInBytes);
    return this;
}
}   // namespace ns_hkLocalPointerMap_int_bool_hkContainerHeapAllocator_ctor

// @f4 0x141a81470
namespace ns_hkStringMap_bool_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141a81470
// hkStringMap<bool, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;

struct hkStringMapOperations
{
};

struct hkContainerHeapAllocator
{
};

// The hash table a string map is built on.
template <typename OPS, typename ALLOC>
struct hkCachedHashMap
{
public:
	hkCachedHashMap(OPS a_ops);
};

template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<bool, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_bool_hkContainerHeapAllocator_ctor

// @f4 0x141a81490
namespace ns_hkbAssetBundleStringData_ctor_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void hkStringPtr_ctor_void(void*);

void* hkbAssetBundleStringData_ctor_void(Object* apArg1)
{
    hkStringPtr_ctor_void(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    return apArg1;
}
}   // namespace ns_hkbAssetBundleStringData_ctor_void

// @f4 0x141a81570
namespace ns_hkPointerMap_int_bool_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_int_bool_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_int_bool_hkContainerHeapAllocator_dtor

// @f4 0x141a815a0
namespace ns_hkPointerMap_hkbNode_bool_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_hkbNode_bool_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_hkbNode_bool_hkContainerHeapAllocator_dtor

// @f4 0x141a81600
namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_expandOne {
// addr: 0x1414f8f70
// src: reasoned name -- Havok array expand-by-one for a 16-byte element type

class hkMemoryAllocator;

// Grows the array storage when it is full.
void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);

struct hkVector4f {
    float x;
    float y;
    float z;
    float w;
};

struct hkArrayBase {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

hkVector4f& hkArrayBase_hkbUtils_NodeBehaviorPair_expandOne(hkArrayBase* array, hkMemoryAllocator& allocator)
{
    if (array->m_size == (array->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reserveMore(allocator, array, sizeof(hkVector4f));
    }
    return array->m_data[array->m_size++];
}
}   // namespace ns_hkArrayBase_hkbUtils_NodeBehaviorPair_expandOne

// @f4 0x141a816d0
namespace ns_hkArrayBase_hkbFootIkTransforms_expandOne {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one uninitialized element and returns it.
    // src: PC_PDB_2019 0x141a816d0
    T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbFootIkTransforms
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

template hkbFootIkTransforms& hkArrayBase<hkbFootIkTransforms>::_expandOne(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbFootIkTransforms_expandOne

// @f4 0x141a81720
namespace ns_hkArrayBase_hkbHandIkTransforms_expandOne {
struct Element
{
    uint8_t data[0xf0];
};

struct Object_141a81720
{
    Element* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, Object_141a81720* array, uint32_t itemSize);

Element* hkArrayBase_hkbHandIkTransforms_expandOne(Object_141a81720* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0xf0);

    return &array->data[array->size++];
}
}   // namespace ns_hkArrayBase_hkbHandIkTransforms_expandOne

// @f4 0x141a81770
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_pushBack_hkbBehaviorQueryUtils {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbAnimationBindingWithTriggers;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a81770
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkbAnimationBindingWithTriggers*>::_pushBack(hkMemoryAllocator& alloc, const hkbAnimationBindingWithTriggers* const& t);
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_pushBack_hkbBehaviorQueryUtils

// @f4 0x141a817c0
namespace ns_hkArrayBase_hkbAssetBundle_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkbAssetBundle;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141a817c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hkbAssetBundle*>::_pushBack(hkMemoryAllocator& alloc, const hkbAssetBundle* const& t);
}   // namespace ns_hkArrayBase_hkbAssetBundle_pushBack

// @f4 0x141a81810
namespace ns_hkArrayBase_hkbAssetBundleStringData_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbAssetBundleStringData_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbAssetBundleStringData_reserve

// @f4 0x141a81860
namespace ns_hkArrayBase_hkbFootIkTransforms_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[144];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141a81860
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbFootIkTransforms_reserve

// @f4 0x141a818b0
namespace ns_hkArrayBase_hkbHandIkTransforms_reserve {
struct HashSlot;
struct HashTable;

struct HashSlot_141a818b0
{
    uint32_t value;
};

struct HashTable_141a818b0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

HashSlot_141a818b0* hkArrayBase_hkbHandIkTransforms_reserve(HashTable_141a818b0* table, HashSlot_141a818b0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 0xF0);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbHandIkTransforms_reserve

// @f4 0x141a81900
namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_reserveExactly {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
class hkbAnimationBindingWithTriggers;

struct hkResult
{
    hkResult() throw() {}
    hkResult(int e) throw() : m_enum(e) {}
    int m_enum;
};

class hkArrayUtil {
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* arr, int n, int elemSize);
};

template <typename T>
class hkArrayBase {
public:
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a81900
template <>
hkResult hkArrayBase<const hkbAnimationBindingWithTriggers*>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if ((m_capacityAndFlags & 0x3fffffff) < n)
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(m_data[0]));
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbAnimationBindingWithTriggers_reserveExactly

// @f4 0x141a81950
namespace ns_hkArrayBase_hkbAssetBundle_reserveExactly {
// src: placeholder name hkArrayBase_hkbAssetBundle_reserveExactly (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkArrayStub {
    void *data; int size; int capacityAndFlags;
    hkResult hkArrayBase_hkbAssetBundle_reserveExactly(hkMemoryAllocator &allocator, int numElem);
};
hkResult hkArrayStub::hkArrayBase_hkbAssetBundle_reserveExactly(hkMemoryAllocator &allocator, int numElem)
{
    if ((capacityAndFlags & 0x3fffffff) < numElem)
        return hkArrayUtil::_reserve(allocator, this, numElem, 8);
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hkbAssetBundle_reserveExactly

// @f4 0x141a81b40
namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_expandOne {
class hkbNode;
class hkbBehaviorGraph;

class hkbUtils
{
public:
    struct NodeBehaviorPair
    {
        hkbNode* m_nodeTemplate;
        hkbBehaviorGraph* m_behavior;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    Element& expandOne();
};

// src: PC_PDB_2019 0x141a81b40
template <>
hkbUtils::NodeBehaviorPair& hkArray<hkbUtils::NodeBehaviorPair, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbUtils::NodeBehaviorPair));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkbUtils_NodeBehaviorPair_hkContainerHeapAllocator_expandOne

// @f4 0x141a81c10
namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_expandOne {
// Havok container internals; the shared headers do not carry them yet.
class hkMemoryAllocator
{
public:
    virtual void* alloc(int size);
};

// Grows a container's storage.
class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int itemSize);
};

// One foot IK transform set.
struct hkbFootIkTransforms
{
    uint8_t m_data[0x90];   // 0x00
};

// The heap allocator an array starts with: the block it holds.
class hkContainerHeapAllocator
{
public:
    void* m_data;   // 0x00
};

class hkbFootIkTransformArray : public hkContainerHeapAllocator
{
public:
    hkbFootIkTransforms& expandOne();

    int32_t m_size;                // 0x08
    uint32_t m_capacityAndFlags;   // 0x0c
};

// The global allocator the container growth path uses.
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x141a81c10
hkbFootIkTransforms& hkbFootIkTransformArray::expandOne()
{
    if (m_size == static_cast<int32_t>(m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkbFootIkTransforms));

    hkbFootIkTransforms* const p = reinterpret_cast<hkbFootIkTransforms*>(m_data) + m_size;
    ++m_size;
    return *p;
}
}   // namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_expandOne

// @f4 0x141a81c60
namespace ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne {
struct Object_141a81720;

struct Element
{
    uint8_t data[0xf0];
};

struct Object_141a81c60
{
    Element* data;
    int32_t size;
    uint32_t flags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,Object_141a81720*,uint32_t);

Element* hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne(Object_141a81c60* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (Object_141a81720*)array, 0xf0);

    return array->data + array->size++;
}
}   // namespace ns_hkArray_hkbHandIkTransforms_hkContainerHeapAllocator_expandOne

// @f4 0x141a81d30
namespace ns_hkStringMap_bool_hkContainerHeapAllocator_hasKey {
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkStringMap_bool_hkContainerHeapAllocator_hasKey(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey((uint64_t)(argument1), (uint64_t)(argument3));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return argument2;
}
}   // namespace ns_hkStringMap_bool_hkContainerHeapAllocator_hasKey

// @f4 0x141a81d80
namespace ns_hkArray_pushBack_hkbBehaviorQueryUtils {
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
}   // namespace ns_hkArray_pushBack_hkbBehaviorQueryUtils

// @f4 0x141a81de0
namespace ns_hkArray_hkbAssetBundle_hkContainerHeapAllocator_pushBack {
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
}   // namespace ns_hkArray_hkbAssetBundle_hkContainerHeapAllocator_pushBack

// @f4 0x141a81f40
namespace ns_hkArray_short_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a81f40 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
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

// src: PC_PDB_2019 0x141a81f40
template <>
hkResult hkArray<Elem, Alloc_141a81f40>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a81f40::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_reserve

// @f4 0x141a81fa0
namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141a81fa0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[144];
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

// src: PC_PDB_2019 0x141a81fa0
template <>
hkResult hkArray<Elem, Alloc_141a81fa0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141a81fa0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkbFootIkTransforms_hkContainerHeapAllocator_reserve
