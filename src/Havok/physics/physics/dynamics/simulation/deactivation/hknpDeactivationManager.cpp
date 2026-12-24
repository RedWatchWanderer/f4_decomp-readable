// Functions of Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "BSTArray.h"

// @f4 0x141759010
namespace ns_hkAlgorithm_quickSort_hknpDeactivatedIsland_CompareIslands {
// src: PC_PDB_2019 0x141759010

struct IslandIdHandle;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(IslandIdHandle* pArr, int lo, int hi, hkAlgorithm::less<IslandIdHandle> cmpLess);

void hkAlgorithm_quickSort_hknpDeactivatedIsland_CompareIslands(IslandIdHandle* pArr, int iSize, hkAlgorithm::less<IslandIdHandle> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_hknpDeactivatedIsland_CompareIslands

// @f4 0x141759050
namespace ns_hkAlgorithm_quickSort_hknpDeactivationManager {
struct hknpIslandIdDiscriminant;
template <class T, T INVALID, class D>
struct hkHandle { T m_value; };
typedef hkHandle<unsigned short, 0xffff, hknpIslandIdDiscriminant> IslandId;
namespace hkAlgorithm {
template <class T>
class less {
public:
    bool operator()(const T& a, const T& b) const { return a.m_value < b.m_value; }
};
template <class T, class L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
template <class T, class L>
void quickSort(T* pArr, int iSize, L cmpLess);
}

// src: PC_PDB_2019 0x141759050
template <>
void hkAlgorithm::quickSort<IslandId, hkAlgorithm::less<IslandId> >(IslandId* pArr, int iSize, less<IslandId> cmpLess) {
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpDeactivationManager

// @f4 0x141759070
namespace ns_hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands {
struct hknpDeactivatedIsland
{
    char unknown00[0x50];
    uint16_t sortKey;
};

struct CompareIslands
{
    bool operator()(const hknpDeactivatedIsland* a, const hknpDeactivatedIsland* b) const
    {
        return a->sortKey < b->sortKey;
    }
};

// hkAlgorithm::quickSortRecursive<hknpDeactivatedIsland*, CompareIslands>
void hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(hknpDeactivatedIsland** pArr, int d, int h, CompareIslands cmpLess)
{
setRecursive:
    int i = d;
    int j = h;
    hknpDeactivatedIsland* pivot = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[i], pivot))
            i++;
        while (cmpLess(pivot, pArr[j]))
            j--;
        if (j >= i)
        {
            if (j != i)
            {
                hknpDeactivatedIsland* tmp = pArr[j];
                pArr[j] = pArr[i];
                pArr[i] = tmp;
            }
            j--;
            i++;
        }
    } while (i <= j);

    if (d < j)
        hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(pArr, d, j, cmpLess);
    if (i < h)
    {
        d = i;
        goto setRecursive;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands

// @f4 0x141759150
namespace ns_hkAlgorithm_quickSortRecursive_hknpDeactivationManager {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }

    TYPE m_value;
};

struct hknpIslandIdDiscriminant;

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141759150
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;
    template void quickSortRecursive<hknpIslandId, less<hknpIslandId> >(hknpIslandId* pArr, int d, int h, less<hknpIslandId> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpDeactivationManager

// @f4 0x141759500
namespace ns_hkArray_hknpDeactivatedIsland_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759500)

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
}   // namespace ns_hkArray_hknpDeactivatedIsland_hkContainerHeapAllocator_dtor

// @f4 0x141759560
namespace ns_hkArray_dtor_hknpDeactivationManager {
// src: PC_PDB_2019 0x141759560
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141759560
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141759560
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Unnamed, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hknpDeactivationManager

// @f4 0x1417595c0
namespace ns_hkArray_dtor_hknpDeactivationManager_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417595c0)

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
}   // namespace ns_hkArray_dtor_hknpDeactivationManager_2

// @f4 0x141759620
namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759620)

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
}   // namespace ns_hkArray_hknpDeactivationState_hkContainerHeapAllocator_dtor

// @f4 0x141759680
namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759680)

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
}   // namespace ns_hkArray_hknpCollisionCacheRange_hkContainerHeapAllocator_dtor

// @f4 0x141759730
namespace ns_hkInplaceArray_int_5_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_int_5_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_int_5_hkContainerHeapAllocator_dtor

// @f4 0x141759790
namespace ns_hkInplaceArray_int_256_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759790)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkInplaceArray_int_256_hkContainerHeapAllocator_dtor

// @f4 0x1417597f0
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_hkMap(void*);
void hkMapBase_clearAndDeallocate_hkMap(void*, void*);

void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_hkMap(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_hkMap(apArg1);
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_dtor

// @f4 0x141759890
namespace ns_hknpDeactivatedIsland_dtor {
struct Allocator {
    virtual void f0() {}
    virtual void f1() {}
    virtual void f2() {}
    virtual void f3() {}
    virtual void Free(void* ptr, int size) {}
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

template <typename T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((Allocator*)&hkContainerHeapAllocator_s_alloc)->Free(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int32_t)0x80000000;
    }
};

struct Elem4 { uint8_t d[4]; };
struct Elem16 { uint8_t d[16]; };
struct Elem8 { uint8_t d[8]; };

struct Object {
    uint8_t pad0[0x20];
    hkArray<Elem4> a20;
    hkArray<Elem16> a30;
    hkArray<Elem8> a40;

    void hknpDeactivatedIsland_dtor();
};

void Object::hknpDeactivatedIsland_dtor()
{
    a40.clearAndDeallocate();
    a30.clearAndDeallocate();
    a20.clearAndDeallocate();
}
}   // namespace ns_hknpDeactivatedIsland_dtor

// @f4 0x141759950
namespace ns_hknpDeactivationThreadData_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141759950)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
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
}   // namespace ns_hknpDeactivationThreadData_dtor

// @f4 0x1417599b0
namespace ns_hkFixedArray_int_operator_new {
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

void* hkFixedArray_int_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkFixedArray_int_operator_new

// @f4 0x1417599e0
namespace ns_hkUnionFind_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkUnionFind_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkUnionFind_operator_new

// @f4 0x141759a10
namespace ns_hknpDeactivatedIsland_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpDeactivatedIsland_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  return;
}
}   // namespace ns_hknpDeactivatedIsland_operator_new

// @f4 0x141759a40
namespace ns_hkFixedArray_int_operator_delete {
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

void hkFixedArray_int_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkFixedArray_int_operator_delete

// @f4 0x141759a80
namespace ns_hkUnionFind_operator_delete {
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

void hkUnionFind_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkUnionFind_operator_delete

// @f4 0x141759ac0
namespace ns_hknpDeactivatedIsland_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpDeactivatedIsland_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace ns_hknpDeactivatedIsland_operator_delete

// @f4 0x141759c40
namespace ns_hkUnionFind_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkUnionFind_scalar_deleting_dtor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkUnionFind_scalar_deleting_dtor

// @f4 0x141759c80
namespace ns_hknpDeactivatedIsland_scalar_deleting_dtor {
extern int hkMemoryRouter_s_memoryRouter;

void hknpDeactivatedIsland_dtor(void* arg, uint32_t flags);

struct WorkerObject {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* arg, uint32_t size);
};

struct TlsData {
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
    WorkerObject* unk58;
};

void* hknpDeactivatedIsland_scalar_deleting_dtor(void* arg, uint32_t flags)
{
    hknpDeactivatedIsland_dtor(arg, flags);
    if ((flags & 1) != 0 && arg != 0) {
        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls->unk58->unk10(arg, 0x60);
    }
    return arg;
}
}   // namespace ns_hknpDeactivatedIsland_scalar_deleting_dtor

// @f4 0x141759d70
namespace ns_hkArrayBase_hknpDeactivatedIsland_clearAndDeallocate {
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

void hkArrayBase_hknpDeactivatedIsland_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_clearAndDeallocate

// @f4 0x141759dd0
namespace ns_hkArrayBase_clearAndDeallocate_hknpDeactivationManager {
// src: PC_PDB_2019 0x141759dd0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

struct StandIn
{
	unsigned short m_value;
};

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141759dd0
template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template class hkArrayBase<StandIn>;
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpDeactivationManager

// @f4 0x141759e30
namespace ns_hkArrayBase_hknpDeactivatedIsland_ActivationInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141759e30)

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
}   // namespace ns_hkArrayBase_hknpDeactivatedIsland_ActivationInfo_clearAndDeallocate

// @f4 0x141759e90
namespace ns_hkArrayBase_hknpDeactivationState_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141759e90)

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
}   // namespace ns_hkArrayBase_hknpDeactivationState_clearAndDeallocate

// @f4 0x141759ef0
namespace ns_hkArrayBase_hknpCollisionCacheRange_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141759ef0)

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
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_clearAndDeallocate

// @f4 0x141759f50
namespace ns_hkArrayBase_hknpBodyIdPair_expandOne {
// src: PC_PDB_2019 0x141759f50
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

struct hknpBodyIdPair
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

// src: PC_PDB_2019 0x141759f50
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hknpBodyIdPair>;
}   // namespace ns_hkArrayBase_hknpBodyIdPair_expandOne

// @f4 0x141759fa0
namespace ns_hkArrayBase_hknpCollisionCacheRange_expandOne {
struct QwordArray;

struct Object
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

Object* hkArrayBase_hknpCollisionCacheRange_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray*)array, 0x10);

    Object* entry = array->data + array->size;
    if (entry != 0)
        entry->unk0c = 0;

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hknpCollisionCacheRange_expandOne
