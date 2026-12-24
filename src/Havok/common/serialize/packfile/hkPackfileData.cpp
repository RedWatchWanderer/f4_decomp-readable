// Functions of Havok/common/serialize/packfile/hkPackfileData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <new>
#include <intrin.h>

// @f4 0x141940000
namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141940000)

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
}   // namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_dtor

// @f4 0x141940090
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileData {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileData(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_dtor_hkPackfileData

// @f4 0x1419400c0
namespace ns_hkPackfileData_operator_delete {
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

void hkPackfileData_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkPackfileData_operator_delete

// @f4 0x141940110
namespace ns_hkArray_hkResource_Export_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkResource
{
struct Export
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141940110
template <>
hkArray<hkResource::Export, hkContainerHeapAllocator>&
hkArray<hkResource::Export, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkResource::Export)));
    }

    const hkResource::Export* source = a.m_data;
    hkResource::Export* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkResource::Export* source2 = a.m_data + minSize;
    hkResource::Export* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkResource::Export* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_hkResource_Export_hkContainerHeapAllocator_operator_assign

// @f4 0x141940200
namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_operator_assign {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* memory, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* memory, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get()
    {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkResult
{
    int m_enum;
    hkResult& operator=(const hkResult&);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elemSize);
};

namespace hkResource
{
struct Import
{
    uint64_t m_data;
    uint64_t m_size;
};
}

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141940200
template <>
hkArray<hkResource::Import, hkContainerHeapAllocator>&
hkArray<hkResource::Import, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    const int otherSize = a.m_size;
    const int minSize = otherSize > m_size ? m_size : otherSize;
    const int capacity = m_capacityAndFlags & CAPACITY_MASK;
    if (capacity < otherSize)
    {
        int newCapacity = otherSize;
        if (newCapacity < capacity * 2)
            newCapacity = capacity * 2;
        hkResult result = hkArrayUtil::_reserve(hkContainerHeapAllocator::get(), this, newCapacity, static_cast<int>(sizeof(hkResource::Import)));
    }

    const hkResource::Import* source = a.m_data;
    hkResource::Import* dest = m_data;
    for (int i = 0; i < minSize; ++i)
        dest[i] = source[i];

    const int count = otherSize - minSize;
    const hkResource::Import* source2 = a.m_data + minSize;
    hkResource::Import* dest2 = m_data + minSize;
    for (int i = 0; i < count; ++i)
    {
        hkResource::Import* p = dest2 + i;
        if (p)
            *p = source2[i];
    }
    m_size = otherSize;
    return *this;
}
}   // namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_operator_assign

// @f4 0x141940320
namespace ns_hkPackfileData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkPackfileData_dtor(void* self);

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
    hkPackfileData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xa8 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkPackfileData_scalar_deleting_dtor

// @f4 0x141940380
namespace ns_hkArrayBase_hkPackfileData_Chunk_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141940380)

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
}   // namespace ns_hkArrayBase_hkPackfileData_Chunk_clearAndDeallocate

// @f4 0x1419403e0
namespace ns_hkArrayBase_hkResource_Export_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419403e0)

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
}   // namespace ns_hkArrayBase_hkResource_Export_clearAndDeallocate

// @f4 0x141940440
namespace ns_hkArrayBase_hkResource_Import_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141940440)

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
}   // namespace ns_hkArrayBase_hkResource_Import_clearAndDeallocate

// @f4 0x1419404a0
namespace ns_hkArrayBase_hkResource_Export_reserve {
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

// src: PC_PDB_2019 0x1419404a0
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
}   // namespace ns_hkArrayBase_hkResource_Export_reserve

// @f4 0x1419404f0
namespace ns_hkArrayBase_hkResource_Import_reserve {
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

// src: PC_PDB_2019 0x1419404f0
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
}   // namespace ns_hkArrayBase_hkResource_Import_reserve

// @f4 0x141940590
namespace ns_hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141940590)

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
}   // namespace ns_hkArray_hkPackfileData_Chunk_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1419405f0
namespace ns_hkArray_hkResource_Export_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1419405f0)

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
}   // namespace ns_hkArray_hkResource_Export_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141940650
namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141940650)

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
}   // namespace ns_hkArray_hkResource_Import_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141940710
namespace ns_hkArrayBase_hkResource_Export_copyFromArray {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkTrait { template <int B> struct TraitBool {}; }

namespace hkResource {
struct Export
{
    const char* m_name;
    void* m_data;
};
}

template <class T> struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);
    static void copyArray(hkResource::Export* dst, const hkResource::Export* src, int n)
    {
        for (int i = 0; i < n; i++)
            dst[i] = src[i];
    }
    static void constructArray(hkResource::Export* dst, const hkResource::Export* src, int n)
    {
        for (int i = 0; i < n; i++)
            new (dst + i) hkResource::Export(src[i]);
    }

};

// src: PC_PDB_2019 0x141940710
template <>
hkArrayBase<hkResource::Export>& hkArrayBase<hkResource::Export>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkResource::Export>& a, hkTrait::TraitBool<0>)
{
    int n = a.m_size;
    int common = n > m_size ? m_size : n;
    int cap = getCapacity();
    if (cap < n)
    {
        int grown = cap * 2;
        hkResult r = hkArrayUtil::_reserve(alloc, this, n < grown ? grown : n, sizeof(hkResource::Export));
    }
    copyArray(m_data, a.m_data, common);
    constructArray(m_data + common, a.m_data + common, n - common);
    m_size = n;
    return *this;
}
}   // namespace ns_hkArrayBase_hkResource_Export_copyFromArray

// @f4 0x141940800
namespace ns_hkArrayBase_hkResource_Import_copyFromArray {
class hkMemoryAllocator { public: virtual void v0(); };

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

namespace hkTrait { template <int B> struct TraitBool {}; }

namespace hkResource {
struct Import
{
    const char* m_identifier;
    void* m_location;
};
}

template <class T> struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141940800
template <>
hkArrayBase<hkResource::Import>& hkArrayBase<hkResource::Import>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkResource::Import>& a, hkTrait::TraitBool<0>)
{
    typedef hkResource::Import T;
    const int n = a.m_size;
    const int common = n > m_size ? m_size : n;
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = cap * 2;
        hkArrayUtil::_reserve(alloc, this, n < cap2 ? cap2 : n, sizeof(T));
    }
    const T* src = a.m_data;
    T* dst = m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i)
        new (&tail[i]) T(srcTail[i]);
    m_size = n;
    return *this;
}
}   // namespace ns_hkArrayBase_hkResource_Import_copyFromArray

// @f4 0x141940940
namespace ns_hkPackfileData_getName {
// Accessor for the callback object (RTTI: bnet::Callback<bnet_std::void_t,
// bnet::HttpResponseInfo>, virtual slot 3): returns the pointer held at offset 0x18.
class Unk {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* hkPackfileData_getName();
};

void* Unk::hkPackfileData_getName() {
    return unk18;
}
}   // namespace ns_hkPackfileData_getName

// @f4 0x141940950
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_getNext {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkPointerMap_void_char_hkContainerHeapAllocator_getNext(Container* object, int32_t startIndex)
{
    int64_t count = object->count;
    int32_t nextIndex = startIndex + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_getNext

// @f4 0x141940990
namespace ns_hkArrayBase_hkPackfileData_Chunk_getSize {
// src: PC_PDB_2019 0x141940990  int hkArrayBase<hkResource::Import>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkPackfileData_Chunk_getSize

// @f4 0x1419409a0
namespace ns_hkArrayBase_hkResource_Export_getSize {
// src: PC_PDB_2019 0x1419409a0  int hkArrayBase<hkResource::Export>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkResource_Export_getSize

// @f4 0x1419409b0
namespace ns_hkArrayBase_hkResource_Import_getSize {
// src: PC_PDB_2019 0x1419409b0  int hkStringMap<hkTypeInfo const*,hkContainerHeapAllocator>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkResource_Import_getSize

// @f4 0x1419409c0
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getSize {
// src: PC_PDB_2019 0x1419409c0  int hkStringMap<hkTypeInfo const*,hkContainerHeapAllocator>::hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getSize() const;
};

int hkArrayBase::hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getSize() const
{
    return size;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getSize

// @f4 0x1419409d0
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_getValue {
struct Table
{
    void** entries;
};

void* hkPointerMap_void_char_hkContainerHeapAllocator_getValue(Table* table, int index)
{
    return table->entries[index * 2 + 1];
}
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_getValue

// @f4 0x1419409e0
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_u_int64_u_int64();

void hkPointerMap_void_char_hkContainerHeapAllocator_getWithDefault(void)
{
    hkMapBase_getWithDefault_u_int64_u_int64();
    return;
}
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_getWithDefault

// @f4 0x1419409f0
namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_isValid {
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


Object2* hkPointerMap_void_char_hkContainerHeapAllocator_isValid(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg2->m0 = (apArg3 <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkPointerMap_void_char_hkContainerHeapAllocator_isValid
