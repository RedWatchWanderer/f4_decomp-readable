// Functions of Havok/common/serialize/version/hkVersionPatchManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1417f5170
namespace ns_hkVersionPatchManager_addPatch {
class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkArrayUtil::_reserveMore)
void hkArrayUtil_reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil_reserveMore(alloc, this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t) { this->_pushBack(hkContainerHeapAllocator_s_alloc, t); }
};

// src: Havok (hkMapOperations<K>)
template <class K>
struct hkMapOperations
{
};

// src: Havok (hkMapBase<K, V, Ops>; only clear() is used here)
template <class K, class V, class Ops>
class hkMapBase
{
public:
    void clear();

    void* m_elem;              // 00
    int m_numElems;            // 08
    int m_hashMod;             // 0c
};

// src: PC_PDB_2019 (hkVersionPatchManager, reduced to the members used here)
class hkVersionPatchManager
{
public:
    struct PatchInfo;

    void addPatch(const PatchInfo* p);

    void* vtable;                                           // 00
    unsigned int m_memSizeAndRefCount;                      // 08
    void* m_uidFromClassVersion;                            // 10
    hkArray<const PatchInfo*> m_patchInfos;                 // 18
    hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > m_patchIndexFromUid;   // 28
};

// src: PC_PDB_2019 (isValidPatch)
unsigned int isValidPatch(const hkVersionPatchManager::PatchInfo* p);

// src: PC_PDB_2019 0x1417f5170
// Registers a patch and invalidates the uid lookup, which is rebuilt on demand.
void hkVersionPatchManager::addPatch(const PatchInfo* p)
{
    if (isValidPatch(p)) {
        m_patchInfos.pushBack(p);
        m_patchIndexFromUid.clear();
    }
}
}   // namespace ns_hkVersionPatchManager_addPatch

// @f4 0x1417f5f50
namespace ns_hkVersionPatchManager_applyPatchesDebug {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void applyPatchesFinally_hkVersionPatchManager(void*, void*, void*);

void* hkVersionPatchManager_applyPatchesDebug(Object* apArg1, void* apArg2, void* apArg3)
{
    applyPatchesFinally_hkVersionPatchManager(apArg2, apArg3, &apArg1->m18);
    return apArg2;
}
}   // namespace ns_hkVersionPatchManager_applyPatchesDebug

// @f4 0x1417f5f90
namespace ns_hkVersionPatchManager_getUid {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkVersionPatchManager_UidFromClassVersion_get(void*);

void hkVersionPatchManager_getUid(Object* apArg1)
{
    hkVersionPatchManager_UidFromClassVersion_get(apArg1->m10);
}
}   // namespace ns_hkVersionPatchManager_getUid

// @f4 0x1417f5fa0
namespace ns_hkVersionPatchManager_getClassName {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkVersionPatchManager_UidFromClassVersion_getName(void*);

void hkVersionPatchManager_getClassName(Object* apArg1)
{
    hkVersionPatchManager_UidFromClassVersion_getName(apArg1->m10);
}
}   // namespace ns_hkVersionPatchManager_getClassName

// @f4 0x1417f5fb0
namespace ns_hkVersionPatchManager_getClassVersion {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkVersionPatchManager_UidFromClassVersion_getVersion(void*);

void hkVersionPatchManager_getClassVersion(Object* apArg1)
{
    hkVersionPatchManager_UidFromClassVersion_getVersion(apArg1->m10);
}
}   // namespace ns_hkVersionPatchManager_getClassVersion

// @f4 0x1417f80a0
namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1417f80a0
// hkStringMap<hkDataClassImpl*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkDataClassImpl;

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

template class hkStringMap<hkDataClassImpl*, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkDataClassImpl_hkContainerHeapAllocator_ctor

// @f4 0x1417f80e0
namespace ns_hkVersionPatchManager_UidFromClassVersion_ctor {
struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename Ops, typename Alloc>
class hkCachedHashMap
{
public:
    hkCachedHashMap(Ops ops);
    char m_storage[0x18];
};

template <typename V, typename Alloc>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, Alloc>
{
public:
    hkStringMap() : hkCachedHashMap<hkStringMapOperations, Alloc>(hkStringMapOperations()) {}
};

template <typename T, typename Alloc>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkVersionPatchManager
{
    class UidFromClassVersion
    {
    public:
        UidFromClassVersion();

        hkStringMap<int, hkContainerHeapAllocator> m_indexFromName;     // 0x00
        hkArray<const char*, hkContainerHeapAllocator> m_names;         // 0x18
        hkStringMap<char*, hkContainerHeapAllocator> m_cachedNames;     // 0x28
    };
}

// src: PC_PDB_2019 0x1417f80e0
hkVersionPatchManager::UidFromClassVersion::UidFromClassVersion()
{
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_ctor

// @f4 0x1417f8120
namespace ns_HeapArray_UidItem_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8120)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_HeapArray_UidItem_dtor

// @f4 0x1417f8180
namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8180)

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
}   // namespace ns_hkArray_hkVersionPatchManager_PatchInfo_hkContainerHeapAllocator_dtor

// @f4 0x1417f81e0
namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f81e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_ClassVersion_hkContainerHeapAllocator_dtor

// @f4 0x1417f8240
namespace ns_hkArray_UidItem_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8240)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_UidItem_hkContainerHeapAllocator_dtor

// @f4 0x1417f82a0
namespace ns_hkArray_dtor_hkVersionPatchManager {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f82a0)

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
}   // namespace ns_hkArray_dtor_hkVersionPatchManager

// @f4 0x1417f8300
namespace ns_hkArray_dtor_hkVersionPatchManager_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f8300)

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
}   // namespace ns_hkArray_dtor_hkVersionPatchManager_2

// @f4 0x1417f8360
namespace ns_hkArray_dtor_hkVersionPatchManager_3 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void _reserve(hkMemoryAllocator& alloc, int n) {
        const int capacity = getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    T* _expandBy(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};

template <class K, class V, class A> class hkPointerMap {};
template <class K, class V, class Map>
class hkSerializeMultiMap {
public:
    struct Value {
        V m_value;
        int m_next;
    };
};
typedef hkSerializeMultiMap<uint64_t, int, hkPointerMap<uint64_t, int, hkContainerHeapAllocator> >::Value MultiValue;

// src: PC_PDB_2019 0x1417f8360
template <>
hkArray<MultiValue, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_dtor_hkVersionPatchManager_3

// @f4 0x1417f8420
namespace ns_hkPointerMap_char_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_char_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_char_int_hkContainerHeapAllocator_dtor

// @f4 0x1417f8450
namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_hkMap(void* obj, void* allocator);
void hkMapBase_dtor_hkMap(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_hkVersionPatchManager(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_hkMap(&buffer->unk10, reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc)));
    hkMapBase_dtor_hkMap(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager

// @f4 0x1417f84c0
namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager_2 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_hkMap(void* obj, void* allocator);
void hkMapBase_dtor_hkMap(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_hkVersionPatchManager_2(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_hkMap(&buffer->unk10, reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc)));
    hkMapBase_dtor_hkMap(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager_2

// @f4 0x1417f8530
namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager_3 {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_hkMap(void* obj, void* allocator);
void hkMapBase_dtor_hkMap(void* obj);

struct BufferOwner {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void hkSerializeMultiMap_dtor_hkVersionPatchManager_3(BufferOwner* buffer)
{
    hkMapBase_clearAndDeallocate_hkMap(&buffer->unk10, reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc)));
    hkMapBase_dtor_hkMap(&buffer->unk10);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        Allocator* allocator = reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkSerializeMultiMap_dtor_hkVersionPatchManager_3

// @f4 0x1417f85b0
namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkVersionPatchManager_UidFromClassVersion_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  return;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_new

// @f4 0x1417f85e0
namespace ns_hkVersionPatchManager_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkVersionPatchManager_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkVersionPatchManager_operator_new

// @f4 0x1417f8610
namespace ns_hkVersionPatchManager_ClassWrapper_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkVersionPatchManager_ClassWrapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkVersionPatchManager_ClassWrapper_operator_delete

// @f4 0x1417f8660
namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkVersionPatchManager_UidFromClassVersion_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x40));
  }
  return;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_operator_delete

// @f4 0x1417f86a0
namespace ns_hkDefaultClassWrapper_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkDefaultClassWrapper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkDefaultClassWrapper_operator_delete

// @f4 0x1417f86f0
namespace ns_hkVersionPatchManager_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkVersionPatchManager_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkVersionPatchManager_operator_delete

// @f4 0x1417f8810
namespace ns_hkVersionPatchManager_ClassWrapper_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkVersionPatchManager_ClassWrapper_scalar_deleting_dtor

// @f4 0x1417f8870
namespace ns_hkVersionPatchManager_UidFromClassVersion_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVersionPatchManager_UidFromClassVersion_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkVersionPatchManager_UidFromClassVersion_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x40);
    }
    return self;
}
}   // namespace ns_hkVersionPatchManager_UidFromClassVersion_scalar_deleting_dtor

// @f4 0x1417f88c0
namespace ns_hkDefaultClassWrapper_scalar_deleting_dtor {
// src: PC_PDB_2019 0x1417f88c0 (twin 0x1417f88c0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Heap {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct Router {
    uint64_t f0[11];
    Heap* m_heap;
};

struct hkRefObj {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct Wrapper {
    void* vftable;
    uint16_t m_refCount;
    uint16_t m_memSizeAndFlags;
    uint32_t f_0c;
    const hkRefObj* m_nameReg;

    void* hkDefaultClassWrapper_scalar_deleting_dtor(uint32_t flags) {
        if (m_nameReg) {
            m_nameReg->removeReference();
        }
        m_nameReg = nullptr;
        vftable = &hkBaseObject_vftable;
        if (flags & 1) {
            int sz = (m_memSizeAndFlags == 0xFFFF) ? 24 : m_memSizeAndFlags;
            Router* r = reinterpret_cast<Router*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            r->m_heap->blockFree(this, sz);
        }
        return this;
    }
};

void* call(Wrapper* w, uint32_t flags) {
    return w->hkDefaultClassWrapper_scalar_deleting_dtor(flags);
}
}   // namespace ns_hkDefaultClassWrapper_scalar_deleting_dtor

// @f4 0x1417f8970
namespace ns_hkVersionPatchManager_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkVersionPatchManager_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkVersionPatchManager_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkVersionPatchManager_scalar_deleting_dtor

// @f4 0x1417f89d0
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkVersionPatchManager_PatchInfo_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_clearAndDeallocate

// @f4 0x1417f8a30
namespace ns_hkArrayBase_ClassVersion_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a30)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_ClassVersion_clearAndDeallocate

// @f4 0x1417f8a90
namespace ns_hkArrayBase_UidItem_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417f8a90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_UidItem_clearAndDeallocate

// @f4 0x1417f8af0
namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hkVersionPatchManager(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager

// @f4 0x1417f8b50
namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager_2 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hkVersionPatchManager_2(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager_2

// @f4 0x1417f8bb0
namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager_3 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate_hkVersionPatchManager_3(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkVersionPatchManager_3

// @f4 0x1417f8c10
namespace ns_hkArrayBase_expandOne_hkVersionPatchManager {
// src: PC_PDB_2019 0x1417f8c10
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f8c10
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkVersionPatchManager

// @f4 0x1417f8c60
namespace ns_hkArrayBase_expandOne_hkVersionPatchManager_2 {
// src: PC_PDB_2019 0x1417f8c60
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f8c60
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkVersionPatchManager_2

// @f4 0x1417f8cb0
namespace ns_hkArrayBase_expandOne_hkVersionPatchManager_3 {
// src: PC_PDB_2019 0x1417f8cb0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

struct Unnamed
{
	char m_pad[8];
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f8cb0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<Unnamed>;
}   // namespace ns_hkArrayBase_expandOne_hkVersionPatchManager_3

// @f4 0x1417f8d00
namespace ns_hkArrayBase_UidItem_insertAt_hkMemoryAllocator_int_UidItem {
// src: PC_PDB_2019 0x1417f8d00
// hkArrayBase<UidItem>::_insertAt
// Inserts one element at the given index by forwarding to the counted overload.

class hkMemoryAllocator
{
};

struct UidItem
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const& t);
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const& t)
{
	_insertAt(alloc, i, &t, 1);
}

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const& t);
}   // namespace ns_hkArrayBase_UidItem_insertAt_hkMemoryAllocator_int_UidItem

// @f4 0x1417f8d20
namespace ns_hkArrayBase_UidItem_insertAt_hkMemoryAllocator_int_UidItem_int {
// src: PC_PDB_2019 0x1417f8d20
// hkArrayBase<UidItem>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

struct UidItem
{
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<UidItem>::_insertAt(hkMemoryAllocator& alloc, int i, UidItem const* t, int count);
}   // namespace ns_hkArrayBase_UidItem_insertAt_hkMemoryAllocator_int_UidItem_int

// @f4 0x1417f8d40
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_pushBack {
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

namespace hkVersionPatchManager { struct PatchInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417f8d40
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

template void hkArrayBase<const hkVersionPatchManager::PatchInfo*>::_pushBack(hkMemoryAllocator& alloc, const hkVersionPatchManager::PatchInfo* const& t);
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_pushBack

// @f4 0x1417f8d90
namespace ns_hkArrayBase_UidItem_pushBack {
// addr: 0x1417f8d90
// src: reasoned (hkArray push_back of a 16-byte element)

struct TwoQwordEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct TwoQwordEntryArray
{
    TwoQwordEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_UidItem_pushBack(TwoQwordEntryArray* array, void* lock, const TwoQwordEntry* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x10);

    TwoQwordEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArrayBase_UidItem_pushBack

// @f4 0x1417f8df0
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_reserve {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417f8df0
{
    uint32_t value;
};

struct HashTable_1417f8df0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417f8df0* hkArrayBase_hkVersionPatchManager_PatchInfo_reserve(HashTable_1417f8df0* table, HashSlot_1417f8df0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_reserve

// @f4 0x1417f8e40
namespace ns_hkArrayBase_UidItem_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417f8e40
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
}   // namespace ns_hkArrayBase_UidItem_reserve

// @f4 0x1417f8e90
namespace ns_hkArrayBase_ClassVersion_reserveExactly {
struct HashSlot_1417f2490;
struct HashTable_1417f2490;

struct HashSlot_1417f8e90
{
    uint32_t value;
};

struct HashTable_1417f8e90
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1417f2490*,void*,HashTable_1417f2490*,int,int);

HashSlot_1417f8e90* hkArrayBase_ClassVersion_reserveExactly(HashTable_1417f8e90* table, HashSlot_1417f8e90* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
        hkArrayUtil_reserve((HashSlot_1417f2490*)slot, key, (HashTable_1417f2490*)table, capacity, 0x10);
    else
        slot->value = 0;
    return slot;
}
}   // namespace ns_hkArrayBase_ClassVersion_reserveExactly

// @f4 0x1417f8ee0
namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_setSize {
// src: PC_PDB_2019 0x1417f8ee0

namespace hkVersionPatchManager { struct PatchInfo; }

class hkMemoryAllocator;

struct hkResult
{
    hkResult(int status = 0) : m_status(status) {}
    int m_status;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int newNumElems, int elemSize);
};

namespace hkMath
{
    template <typename T>
    inline T max2(T a, T b)
    {
        return a < b ? b : a;
    }
}

template <typename T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    enum { CAPACITY_MASK = 0x3fffffff };

    void _setSize(hkMemoryAllocator& alloc, int n);
};

template <typename T>
void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if ((m_capacityAndFlags & CAPACITY_MASK) < n)
    {
        int newCapacity = hkMath::max2(n, (m_capacityAndFlags & CAPACITY_MASK) * 2);
        hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(T));
        m_size = n;
    }
    else
    {
        m_size = n;
    }
}

template class hkArrayBase<hkVersionPatchManager::PatchInfo const*>;
}   // namespace ns_hkArrayBase_hkVersionPatchManager_PatchInfo_setSize

// @f4 0x1417f8f40
namespace ns_hkArrayBase_UidItem_spliceInto {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }

    // Copy-constructs n elements (the non-POD path).
    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (dst + i) T(src[i]);
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x1417f8f40
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct UidItem
{
    unsigned __int64 uid;
    int              patchIndex;
};

template void hkArrayBase<UidItem>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, UidItem const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_UidItem_spliceInto
