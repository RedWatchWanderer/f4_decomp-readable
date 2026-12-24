// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeStoragesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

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
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection {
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
void* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection(DynStorage* self, unsigned int flags) {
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
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection

// @f4 0x141a84120
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_2 {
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
void* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_2(Storage* self, unsigned int a_flags)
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
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_2

// @f4 0x141a84170
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_3 {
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
	void* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_3(unsigned int a_flags);
};

void* DynamicStorage::hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_3(unsigned int a_flags)
{
	m_nodes.clearAndDeallocate();
	return this;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_3

// @f4 0x141a841c0
namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_4 {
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
DynamicStorage* hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_4(DynamicStorage* self)
{
  self->m_size = 0;
  if (self->m_capAndFlags >= 0)
    hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, self->m_data, (self->m_capAndFlags & 0x3fffffff) * 32);
  self->m_data = 0;
  self->m_capAndFlags = 0x80000000;
  return self;
}
}   // namespace ns_hkcdStaticTree_DynamicStorage_scalar_deleting_dtor_InternalhkcdStaticTreeStoragesReflection_4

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
