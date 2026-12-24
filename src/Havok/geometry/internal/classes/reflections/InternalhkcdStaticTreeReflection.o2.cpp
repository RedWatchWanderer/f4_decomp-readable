// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <winsock2.h>
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141a60000
namespace ns_hkcdStaticTree_DefaultTreeStorage4_operator_delete {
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

void hkcdStaticTree_DefaultTreeStorage4_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage4_operator_delete

// @f4 0x141a60040
namespace ns_hkcdStaticTree_DefaultTreeStorage5_operator_delete {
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

void hkcdStaticTree_DefaultTreeStorage5_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage5_operator_delete

// @f4 0x141a60080
namespace ns_hkcdStaticTree_DefaultTreeStorage6_operator_delete {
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

void hkcdStaticTree_DefaultTreeStorage6_operator_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData* threadData = (ThreadData*)tls;
        Allocator* allocator = (Allocator*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage6_operator_delete

// @f4 0x141a600c0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_scalar_deleting_dtor {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

ValueBuffer* hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_scalar_deleting_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 32;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    return buffer;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage32_scalar_deleting_dtor

// @f4 0x141a60110
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_scalar_deleting_dtor {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

ValueBuffer* hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_scalar_deleting_dtor(ValueBuffer* buffer)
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
    return buffer;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_scalar_deleting_dtor

// @f4 0x141a60160
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141a60160
// Releases the packed node array of a static-tree storage through the heap allocator and leaves the
// storage empty, then hands the object back to the caller that is deleting it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);                // +0x08
    virtual void blockFree(void* memory, int numBytes);    // +0x10
    virtual void* bufAlloc(int& reqSizeInOut);             // +0x18
    virtual void bufFree(void* memory, int numBytes);      // +0x20
};

struct hkContainerHeapAllocator
{
    // The allocator that serves containers out of the process heap.
    class Allocator : public hkMemoryAllocator
    {
    public:
        virtual void* blockAlloc(int numBytes);
        virtual void blockFree(void* memory, int numBytes);
        virtual void* bufAlloc(int& reqSizeInOut);
        virtual void bufFree(void* memory, int numBytes);
    };

    static hkMemoryAllocator& getAllocator();
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;   // the heap container allocator

inline hkMemoryAllocator& hkContainerHeapAllocator::getAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct hkVector4f
{
    float m_quad[4];
};

struct hkAabb
{
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // One entry of the packed five-byte node array.
    struct DynamicStorage5Node
    {
        unsigned char m_bytes[5];
    };

    // The node array of a static tree: a count and a capacity word whose top bit forbids deallocation.
    struct DynamicStorage5
    {
        DynamicStorage5Node* m_data;   // 0x00
        int m_size;                    // 0x08
        int m_capacityAndFlags;        // 0x0c
    };

    template <typename Storage>
    class Tree : public Storage
    {
    public:
        // Empties the storage and gives its node array back to the heap allocator.
        void* clearAndDeallocate(unsigned int deleteFlags);

        hkAabb m_domain;   // 0x10
    };

    template <typename Storage>
    void* Tree<Storage>::clearAndDeallocate(unsigned int deleteFlags)
    {
        int capacityAndFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& alloc = hkContainerHeapAllocator::getAllocator();
            alloc.bufFree(this->m_data,
                          (capacityAndFlags & 0x3fffffff) * sizeof(DynamicStorage5Node));
        }
        this->m_data = 0;
        this->m_capacityAndFlags = (int)0x80000000;
        return this;
    }
}

template void* hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::clearAndDeallocate(unsigned int);
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage5_scalar_deleting_dtor

// @f4 0x141a601b0
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_scalar_deleting_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct SmallBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

SmallBuffer* hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_scalar_deleting_dtor(SmallBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
    return buffer;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage6_scalar_deleting_dtor

// @f4 0x141a60200
namespace ns_hkcdStaticTree_DefaultTreeStorage32_scalar_deleting_dtor {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void blockFree(void* p, int numBytes);  // 10
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);    // 20
};

struct hkMemoryRouter
{
	uint64_t unk00[11];
	hkMemoryAllocator* heap;  // 58
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

namespace hkcdStaticTree
{
	struct Codec32 { uint8_t raw[0x20]; };

	struct DefaultTreeStorage32
	{
		static void operator delete(void* p, size_t nbytes)
		{
			hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
			router->heap->blockFree(p, static_cast<int>(nbytes));
		}

		DefaultTreeStorage32* hkcdStaticTree_DefaultTreeStorage32_scalar_deleting_dtor(unsigned int flags);

		hkArray<Codec32, hkContainerHeapAllocator> m_nodes;  // 00
		uint8_t m_domain[0x20];                              // 10
	};

	// src: PC_PDB_2019 0x141a60200 (scalar deleting destructor)
	DefaultTreeStorage32* DefaultTreeStorage32::hkcdStaticTree_DefaultTreeStorage32_scalar_deleting_dtor(unsigned int flags)
	{
		this->~DefaultTreeStorage32();
		if (flags & 1)
			operator delete(this, sizeof(DefaultTreeStorage32));
		return this;
	}
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage32_scalar_deleting_dtor

// @f4 0x141a60280
namespace ns_hkcdStaticTree_DefaultTreeStorage4_scalar_deleting_dtor {
// hkcdStaticTree::DefaultTreeStorage4::`scalar deleting destructor'  // src: PC_PDB_2019 0x141a60280

// hkContainerHeapAllocator::s_alloc: the fifth vtable entry frees a block.
struct AllocatorVTable
{
    void (*unknown00)();
    void (*unknown08)();
    void (*unknown10)();
    void (*unknown18)();
    void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};
struct HeapAllocator
{
    AllocatorVTable* vtable;
};
extern HeapAllocator hkContainerHeapAllocator_s_alloc;  // hkContainerHeapAllocator::s_alloc

// Havok memory-router allocator interface.
struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
    void (__fastcall* deallocate)(void* allocator, void* p, unsigned __int64 size);
};
struct Allocator
{
    AllocatorVtable* vtable;
};

extern unsigned hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter.m_slotID
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// hkcdStaticTree::DefaultTreeStorage4 // src: PDB 1.10.155
struct DefaultTreeStorage4
{
    void* m_data;             // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c
};

// Clears the node array, frees its storage, then frees the object itself when asked.
DefaultTreeStorage4* hkcdStaticTree_DefaultTreeStorage4_scalar_deleting_dtor(DefaultTreeStorage4* self, unsigned int flags)
{
    int capacityAndFlags = self->m_capacityAndFlags;
    self->m_size = 0;
    if (capacityAndFlags >= 0)
    {
        hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, self->m_data,
            4 * (capacityAndFlags & 0x3fffffff));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = (int)0x80000000;

    if ((flags & 1) != 0)
    {
        Allocator** router = (Allocator**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = router[11];
        allocator->vtable->deallocate(allocator, self, 48);
    }
    return self;
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage4_scalar_deleting_dtor

// @f4 0x141a60300
namespace ns_hkcdStaticTree_DefaultTreeStorage5_scalar_deleting_dtor {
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
    virtual void vf4(void*, int);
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
    virtual void vf2(Object*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

Object* hkcdStaticTree_DefaultTreeStorage5_scalar_deleting_dtor(Object* apArg1, int apArg2)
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
        Object3* result2 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result2->m58->vf2(apArg1, 0x30);
    }
    return apArg1;
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage5_scalar_deleting_dtor

// @f4 0x141a60380
namespace ns_hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_dtor {
// src: RTTI
class Allocator;

class Allocator_141a60380 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct TlsHolder {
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
    void* unk58;
};

class TlsObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, uint32_t size);
};

struct TripleBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

TripleBuffer* hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_dtor(TripleBuffer* buffer, int freeFlag)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 6;
        Allocator_141a60380* allocator = reinterpret_cast<Allocator_141a60380*>(reinterpret_cast<uint32_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);

    if (freeFlag & 1)
    {
        TlsHolder* holder = static_cast<TlsHolder*>(TlsGetValue((*reinterpret_cast<DWORD*>(&hkMemoryRouter_s_memoryRouter))));
        TlsObject* object = static_cast<TlsObject*>(holder->unk58);
        object->unk10(buffer, 0x30);
    }

    return buffer;
}
}   // namespace ns_hkcdStaticTree_DefaultTreeStorage6_scalar_deleting_dtor

// @f4 0x141a60400
namespace ns_hkArrayBase_hkcdStaticTree_CodecRaw_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a60400)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArrayBase_hkcdStaticTree_CodecRaw_clearAndDeallocate

// @f4 0x141a60470
namespace ns_hkArray_clearAndDeallocate_InternalhkcdStaticTreeReflection {
// src: PC_PDB_2019 0x140060630 (twin 0x141a60470)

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
}   // namespace ns_hkArray_clearAndDeallocate_InternalhkcdStaticTreeReflection
