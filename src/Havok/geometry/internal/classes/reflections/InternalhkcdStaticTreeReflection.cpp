// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a5f780
namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage32 {
void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage32()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage32

// @f4 0x141a5f790
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f790)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage32

// @f4 0x141a5f800
namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4 {
class FinishLoadedStub {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4();
};

// src: PC_PDB_2019 0x141a5f800
void FinishLoadedStub::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4() {}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage4

// @f4 0x141a5f810
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4 {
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
void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4(ValueBuffer* buffer)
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage4

// @f4 0x141a5f880
namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5 {
// A minimal virtual dispatch stub: the virtual table entry needs no work, so the
// function body is empty and exists only to satisfy the vtable slot.
class hkBaseObject {
public:
    virtual void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5();
};

// src: PC_PDB_2019 0x141a5f880
void hkBaseObject::finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5() {}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage5

// @f4 0x141a5f890
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage5

// @f4 0x141a5f900
namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage6 {
void finishLoadedObjecthkcdStaticTreeDefaultTreeStorage6()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDefaultTreeStorage6

// @f4 0x141a5f910
namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6 {
// Havok's memory allocator interface.
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <typename T>
    void _bufFree(void* p, int numElem)
    {
        bufFree(p, numElem * int(sizeof(T)));
    }
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// A six-byte element (three 16-bit values); its real type is not known yet.
struct Element6 {
    uint16_t m_values[3];
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<T>(m_data, getCapacity());
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An array whose buffer comes from the container heap.
template <typename T>
class hkArray : public hkArrayBase<T> {
public:
    void cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6();
};

// Empties the array and frees its buffer unless the buffer is not the array's to free (clearAndDeallocate).
template <typename T>
void hkArray<T>::cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}

template void hkArray<Element6>::cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6();
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDefaultTreeStorage6

// @f4 0x141a5f980
namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32

// @f4 0x141a5f990
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5f990)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage32

// @f4 0x141a5fa00
namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4

// @f4 0x141a5fa10
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fa10)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage4

// @f4 0x141a5fa80
namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5

// @f4 0x141a5fa90
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage5

// @f4 0x141a5fb00
namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6 {
void finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6

// @f4 0x141a5fb10
namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6 {
// src: PC_PDB_2019 0x141a5fb10
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct Elem
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141a5fb10
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeTreehkcdStaticTreeDynamicStorage6

// @f4 0x141a5fc50
namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_CodecRaw_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fc50)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_DynamicStorage_hkcdStaticTree_CodecRaw_dtor

// @f4 0x141a5fcb0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fcb0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_dtor

// @f4 0x141a5fd10
namespace ns_hkArray_hkcdStaticTree_CodecRaw_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hkcdStaticTree_CodecRaw_hkContainerHeapAllocator_dtor

// @f4 0x141a5fd80
namespace ns_hkcdStaticTree_DefaultTreeStorage32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fd80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage32_dtor

// @f4 0x141a5fde0
namespace ns_hkcdStaticTree_DefaultTreeStorage4_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fde0)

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
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage4_dtor

// @f4 0x141a5fe40
namespace ns_hkcdStaticTree_DefaultTreeStorage5_dtor {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkcdStaticTree_DefaultTreeStorage5_dtor(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage5_dtor

// @f4 0x141a5fea0
namespace ns_hkcdStaticTree_DynamicStorage32_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141a5fea0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkcdStaticTree_DynamicStorage32_dtor

// @f4 0x141a5ffc0
namespace ns_hkcdStaticTree_DefaultTreeStorage32_operator_delete {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hkcdStaticTree_DefaultTreeStorage32_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage32_operator_delete
