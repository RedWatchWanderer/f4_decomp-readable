// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeStoragesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141a83b20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage32 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage32()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage32

// @f4 0x141a83b30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage32 {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83b30)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage32

// @f4 0x141a83ba0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage4 {
// src: PC_PDB_2019 0x141a83ba0
void finishLoadedObjecthkcdStaticTreeDynamicStorage4(void*, int) {}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage4

// @f4 0x141a83bb0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage4 {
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
void cleanupLoadedObjecthkcdStaticTreeDynamicStorage4(ValueBuffer* buffer)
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage4

// @f4 0x141a83c20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage5 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage5()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage5

// @f4 0x141a83c30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage5 {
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

void cleanupLoadedObjecthkcdStaticTreeDynamicStorage5(Buffer* buffer)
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage5

// @f4 0x141a83ca0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage6 {
void finishLoadedObjecthkcdStaticTreeDynamicStorage6()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStorage6

// @f4 0x141a83cb0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage6 {
// src: PC_PDB_2019 0x141a83cb0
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

// src: PC_PDB_2019 0x141a83cb0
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStorage6

// @f4 0x141a83d20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4

// @f4 0x141a83d30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4 {
// src: PC_PDB_2019 0x141a83d30

// Havok's container heap allocator. Only the block release entry (vtable +0x20)
// is used here; the earlier slots belong to the allocator's own interface.
class hkMemoryAllocator
{
public:
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void blockFree(void* p, unsigned int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A growable array of 4-byte nodes; the top bit of the capacity word marks
// storage the array does not own.
struct hkArrayNode
{
    void* m_data;              // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c
};

void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4(void* p)
{
    hkArrayNode* nodes = (hkArrayNode*)p;
    hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;

    nodes->m_size = 0;
    if (nodes->m_capacityAndFlags >= 0)
        allocator.blockFree(nodes->m_data, (nodes->m_capacityAndFlags & 0x3fffffff) * 4);
    nodes->m_data = 0;
    nodes->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4

// @f4 0x141a83da0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5

// @f4 0x141a83db0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5 {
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

void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5(Buffer* buffer)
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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5

// @f4 0x141a83e20
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6

// @f4 0x141a83e30
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkcdStaticTreeCodec3Axis6 {
    uint8_t m_xyz[3];    // 0
    uint8_t m_hiData;    // 3
    uint16_t m_loData;   // 4
};

template <typename T>
class hkArray {
public:
    ~hkArray()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
            allocator->bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

namespace hkcdStaticTree {

template <typename Codec>
struct DynamicStorage {
    hkArray<Codec> m_nodes;  // 00
};

}

// cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6 (src: PC_PDB_2019 0x141a83e30):
// the reflection cleanup callback, which runs the object's destructor in place.
void cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6(void* p)
{
    static_cast<hkcdStaticTree::DynamicStorage<hkcdStaticTreeCodec3Axis6>*>(p)->~DynamicStorage();
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6

// @f4 0x141a83ea0
namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw {
void finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw()
{
}
}   // namespace ns_finishLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw

// @f4 0x141a83eb0
namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw {
// src: PC_PDB_2019 0x140060630 (twin 0x141a83eb0)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw

// @f4 0x141a83fd0
namespace ns_hkcdStaticTree_DynamicStorage32_operator_delete {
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

void hkcdStaticTree_DynamicStorage32_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdStaticTree_DynamicStorage32_operator_delete

// @f4 0x141a84010
namespace ns_hkcdStaticTree_DynamicStorage4_operator_delete {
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

void hkcdStaticTree_DynamicStorage4_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdStaticTree_DynamicStorage4_operator_delete

// @f4 0x141a84050
namespace ns_hkcdStaticTree_DynamicStorage5_operator_delete {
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

void hkcdStaticTree_DynamicStorage5_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdStaticTree_DynamicStorage5_operator_delete

// @f4 0x141a84090
namespace ns_hkcdStaticTree_DynamicStorage6_operator_delete {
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

void hkcdStaticTree_DynamicStorage6_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkcdStaticTree_DynamicStorage6_operator_delete

// @f4 0x141a840d0
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis4 {
extern void* hkContainerHeapAllocator_s_alloc;

struct hkArray {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct DynStorage {
    hkArray m_nodes;
};

// src: PC_PDB_2019 0x141a840d0
// Scalar deleting destructor: empties the array, frees its storage through the global allocator's virtual slot 4
// when the storage is owned, then resets it. The flags argument is unused. Returns the object.
void* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis4(DynStorage* self, unsigned int flags) {
    unsigned int n = self->m_nodes.m_capacityAndFlags;
    self->m_nodes.m_size = 0;
    if ((int)n >= 0) {
        void* data = self->m_nodes.m_data;
        void** vt = (void**)hkContainerHeapAllocator_s_alloc;
        int count = (n & 0x3fffffff) * 4;
        ((void (__fastcall*)(void*, void*, int))vt[4])(&hkContainerHeapAllocator_s_alloc, data, count);
    }
    self->m_nodes.m_data = 0;
    self->m_nodes.m_capacityAndFlags = 0x80000000;
    return self;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis4

// @f4 0x141a84120
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis5 {
// hkArray-style header: data pointer at +0, count at +8, capacity at +0xc.
// The high bit of the capacity marks an inline (fixed-capacity) buffer.
struct Element5
{
	unsigned char m_data[5];
};

// Allocator vtable exposed through the global allocator object.
struct AllocVtable
{
	void* pad00[4];
	void (*m_deallocate)(void* a_allocator, void* a_data, unsigned int a_size);
};

extern void* hkContainerHeapAllocator_s_alloc;

struct Storage
{
	Element5* m_data;
	unsigned int m_count;
	unsigned int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141a84120
void* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis5(Storage* self, unsigned int a_flags)
{
	unsigned int cap = self->m_capacityAndFlags;
	self->m_count = 0;
	if (static_cast<int>(cap) >= 0)
	{
		Element5* data = self->m_data;
		unsigned int size = cap & 0x3fffffffU;
		size += size * 4;
		AllocVtable* vtable = *(AllocVtable**)&hkContainerHeapAllocator_s_alloc;
		vtable->m_deallocate(&hkContainerHeapAllocator_s_alloc, data, size);
	}
	self->m_data = 0;
	self->m_capacityAndFlags = 0x80000000U;
	return self;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis5

// @f4 0x141a84170
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis6 {
// Havok's memory allocator interface.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int a_numBytes);
	virtual void blockFree(void* a_ptr, int a_numBytes);
	virtual void* bufAlloc(int& a_reqNumBytesInOut);
	virtual void bufFree(void* a_ptr, int a_numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Havok's dynamic array.
template <class T>
struct hkArray
{
	enum
	{
		CAPACITY_MASK = 0x3FFFFFFF,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	void clearAndDeallocate()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
			hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
			allocator->bufFree(m_data, (getCapacity() * 3) * 2);
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;               // 00
	int m_size;              // 08
	int m_capacityAndFlags;  // 0C
};

// A 12-byte static-tree node.
struct Codec3Axis6
{
	uint64_t unk00;
	uint32_t unk08;
};

// The dynamic storage of a static tree: a single node array.
struct DynamicStorage
{
	hkArray<Codec3Axis6> m_nodes;  // 00

	// src: PC_PDB_2019 0x141a84170
	void* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis6(unsigned int a_flags);
};

void* DynamicStorage::hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis6(unsigned int a_flags)
{
	m_nodes.clearAndDeallocate();
	return this;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_Codec3Axis6

// @f4 0x141a841c0
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_CodecRaw {
// src: PC_PDB_2019 0x141a841c0
struct AllocObj;
struct AllocVt {
  void* slots[4];
  void (*bufFree)(AllocObj* self, void* p, int n);
};
struct AllocObj { AllocVt* vt; };
extern AllocObj hkContainerHeapAllocator_s_alloc;
struct DynamicStorage {
  void* m_data;
  int m_size;
  int m_capAndFlags;
};
DynamicStorage* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_CodecRaw(DynamicStorage* self)
{
  self->m_size = 0;
  if (self->m_capAndFlags >= 0)
    hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, self->m_data, (self->m_capAndFlags & 0x3fffffff) * 32);
  self->m_data = 0;
  self->m_capAndFlags = 0x80000000;
  return self;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_CodecRaw

// @f4 0x141a84210
namespace ns_hkcdStaticTree_DynamicStorage32_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(32)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage32_scalar_deleting_dtor

// @f4 0x141a84290
namespace ns_hkcdStaticTree_DynamicStorage4_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage4_scalar_deleting_dtor

// @f4 0x141a84310
namespace ns_hkcdStaticTree_DynamicStorage5_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdStaticTree_DynamicStorage5_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    int value = apArg1->mc;
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m0, (value & 0x3fffffff) + (value & 0x3fffffff) * 4);
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
    if ((apArg2 & 1) != 0)
    {
        Object3* result2 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x10);
    }
    return apArg1;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage5_scalar_deleting_dtor

// @f4 0x141a84390
namespace ns_hkcdStaticTree_DynamicStorage6_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct FreeNode {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    FreeNode* freeNode;
};

struct Object {
    void* data;
    uint32_t field08;
    int32_t count;
};

Object* hkcdStaticTree_DynamicStorage6_scalar_deleting_dtor(Object* buffer, int flags)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (flags & 1)
    {
        TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        FreeNode* node = tls->freeNode;
        node->unk10(buffer, 0x10);
    }

    return buffer;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage6_scalar_deleting_dtor

// @f4 0x142ae8c90
namespace ns_init_hkcdStaticTreeDynamicStorage32Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage32Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage32"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage32Class, "hkcdStaticTreeDynamicStorage32", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage32Class

// @f4 0x142ae8cf0
namespace ns_init_hkcdStaticTreeDynamicStorage4Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage4()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage4Class, "hkcdStaticTreeDynamicStorage4", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage4Class

// @f4 0x142ae8d50
namespace ns_init_hkcdStaticTreeDynamicStorage5Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage5Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage5()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage5Class, "hkcdStaticTreeDynamicStorage5", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage5Class

// @f4 0x142ae8db0
namespace ns_init_hkcdStaticTreeDynamicStorage6Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDynamicStorage6Class;
extern const hkClass hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDynamicStorage6()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStorage6Class, "hkcdStaticTreeDynamicStorage6", &hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class, 0x10, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStorage6Class

// @f4 0x142ae8e10
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis4Class

// @f4 0x142ae8e70
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis5Class

// @f4 0x142ae8ed0
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class {
// init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class: static initialiser for the reflection class record of str_hkcdStaticTreeDynamicStoragehkcdStaticTr.

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members[];
extern const char str_hkcdStaticTreeDynamicStoragehkcdStaticTr[];
extern hkClassRecord hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class()
{
    hkClass_ctor(&hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class, str_hkcdStaticTreeDynamicStoragehkcdStaticTr, 0, 0x10, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodec3Axis6Class

// @f4 0x142ae8f30
namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass {
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members[];
extern unsigned char hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass()
{
    hkClass_ctor(hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass, "hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw", 0, 16, 0, 0, 0, 0, hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRaw_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDynamicStoragehkcdStaticTreeCodecRawClass
