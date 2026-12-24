// Functions of Havok/common/scenedata/classes/reflections/hkxVertexAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141a98960
namespace ns_cleanupLoadedObjecthkxVertexAnimationUsageMap {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkxVertexAnimationUsageMap() {
}
}   // namespace ns_cleanupLoadedObjecthkxVertexAnimationUsageMap

// @f4 0x141a989a0
namespace ns_cleanupLoadedObjecthkxVertexAnimation {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxVertexAnimation(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxVertexAnimation

// @f4 0x141a989b0
namespace ns_getVtablehkxVertexAnimation {
extern "C" void hkxVertexBuffer_ctor(void* self, int flag);
extern "C" char hkxVertexAnimation_vftable;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x18];
    char m_rest[0xa0];
};

// src: PC_PDB_2019 0x141a989b0
void* getVtablehkxVertexAnimation()
{
    hkObj obj;
    obj.m_vtable = &hkxVertexAnimation_vftable;
    hkxVertexBuffer_ctor((char*)&obj + 0x18, 0);
    return obj.m_vtable;
}
}   // namespace ns_getVtablehkxVertexAnimation

// @f4 0x141a989e0
namespace ns_hkArrayUtil_destruct_hkxVertexDescription_ElementDecl {
class hkStringPtr { public: ~hkStringPtr(); const char* m_stringAndFlag; };
class hkxVertexDescription {
public:
    struct ElementDecl {
        uint32_t m_byteOffset;     // 00
        uint16_t m_type;           // 04
        uint16_t m_usage;          // 06
        uint32_t m_byteStride;     // 08
        uint8_t m_numElements;     // 0c
        uint8_t unk0d;
        uint16_t unk0e;
        hkStringPtr m_channelID;   // 10
    };
};
namespace hkTrait { template <bool B> struct TraitBool {}; }
struct hkArrayUtil {
    template <typename T>
    static void destruct(T* t, int n, hkTrait::TraitBool<false>);
};

// src: PC_PDB_2019 0x141a989e0
template <>
void hkArrayUtil::destruct<hkxVertexDescription::ElementDecl>(hkxVertexDescription::ElementDecl* t, int n, hkTrait::TraitBool<false>) {
    for (int i = n - 1; i >= 0; i--)
        t[i].~ElementDecl();
}
}   // namespace ns_hkArrayUtil_destruct_hkxVertexDescription_ElementDecl

// @f4 0x141a98a50
namespace ns_hkxVertexAnimation_ctor {
// addr: 0x141a98a50
// src: RTTI (hkxVertexAnimation constructor)

class hkFinishLoadedObjectFlag { public: int m_finishing; };

extern const void* const hkxVertexAnimation_vftable[];

extern "C" void hkxVertexBuffer_ctor(void* self, hkFinishLoadedObjectFlag flag);

struct hkxVertexAnimation_141a98a50
{
    const void* m_vtable;
    uint8_t m_pad[0x10];
    uint8_t m_vertData[0x88];
};

void* hkxVertexAnimation_ctor(hkxVertexAnimation_141a98a50* self, hkFinishLoadedObjectFlag flag)
{
    self->m_vtable = hkxVertexAnimation_vftable;
    hkxVertexBuffer_ctor(&self->m_vertData, flag);
    return self;
}
}   // namespace ns_hkxVertexAnimation_ctor

// @f4 0x141a98a80
namespace ns_hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141a98a80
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_head[16];
	hkStringPtr m_member;

	~Elem() {}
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

// src: PC_PDB_2019 0x141a98a80
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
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
}   // namespace ns_hkArray_hkxVertexDescription_ElementDecl_hkContainerHeapAllocator_dtor

// @f4 0x141a98b10
namespace ns_hkArray_hkxVertexAnimation_UsageMap_hkContainerHeapAllocator_dtor {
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
void hkArray_hkxVertexAnimation_UsageMap_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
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
}   // namespace ns_hkArray_hkxVertexAnimation_UsageMap_hkContainerHeapAllocator_dtor

// @f4 0x141a98ba0
namespace ns_hkxVertexAnimation_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
    uint8_t pad29[0x67];
    unsigned char m90; // +0x90
    uint8_t pad91[0xf];
    void* ma0; // +0xa0
    int ma8; // +0xa8
    int mac; // +0xac
    void* mb0; // +0xb0
    int mb8; // +0xb8
    int mbc; // +0xbc
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkxVertexBuffer_VertexData_dtor(void*);
void hkxVertexDescription_dtor(void*);

void* hkxVertexAnimation_dtor(Object* apArg1)
{
    int value = apArg1->mbc;
    apArg1->mb8 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->mb0, (value & 0x3fffffff) * 4);
    }
    apArg1->mb0 = 0;
    apArg1->mbc = 0x80000000;
    int value2 = (&apArg1->mac)[0];
    apArg1->ma8 = 0;
    if (value2 >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->ma0, (value2 & 0x3fffffff) * 4);
    }
    apArg1->ma0 = 0;
    apArg1->mac = 0x80000000;
    hkxVertexDescription_dtor(&apArg1->m90);
    hkxVertexBuffer_VertexData_dtor(&apArg1->m28);
    apArg1->m18 = hkBaseObject_vftable;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkxVertexAnimation_dtor

// @f4 0x141a98c70
namespace ns_hkxVertexBuffer_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x67];
    unsigned char m78; // +0x78
};

extern unsigned char hkBaseObject_vftable[];
void hkxVertexBuffer_VertexData_dtor(void*);
void hkxVertexDescription_dtor(void*);

void* hkxVertexBuffer_dtor(Object* apArg1)
{
    hkxVertexDescription_dtor(&apArg1->m78);
    hkxVertexBuffer_VertexData_dtor(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkxVertexBuffer_dtor

// @f4 0x141a98ca0
namespace ns_hkxVertexDescription_dtor {
// src: PC_PDB_2019 0x141a98ca0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_head[16];
	hkStringPtr m_member;

	~Elem() {}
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

// src: PC_PDB_2019 0x141a98ca0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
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
}   // namespace ns_hkxVertexDescription_dtor

// @f4 0x141a98d40
namespace ns_hkxVertexDescription_ElementDecl_operator_delete {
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

void hkxVertexDescription_ElementDecl_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkxVertexDescription_ElementDecl_operator_delete

// @f4 0x141a98d80
namespace ns_hkxVertexAnimation_operator_delete {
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

void hkxVertexAnimation_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkxVertexAnimation_operator_delete

// @f4 0x141a98dd0
namespace ns_hkxVertexDescription_ElementDecl_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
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
    void* unk50;
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*allocate)(void* object, void* data, uint32_t size);
};

void hkStringPtr_dtor(void* object);

void* hkxVertexDescription_ElementDecl_scalar_deleting_dtor(void* object, int flags)
{
    hkStringPtr_dtor((uint8_t*)object + 0x10);

    if ((flags & 1) != 0 && object != 0)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = ((ThreadData*)tls)->allocator;
        AllocatorVtable* vtable = *(AllocatorVtable**)allocator;
        vtable->allocate(allocator, object, 0x18);
    }

    return object;
}
}   // namespace ns_hkxVertexDescription_ElementDecl_scalar_deleting_dtor

// @f4 0x141a98e20
namespace ns_hkxVertexAnimation_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexAnimation_dtor(void* self);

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
    hkxVertexAnimation_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkxVertexAnimation_scalar_deleting_dtor

// @f4 0x141a98e80
namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkxVertexDescription
{
    struct ElementDecl
    {
        uint32_t m_byteOffset;
        uint32_t m_type;
        uint32_t m_usage;
        uint32_t m_byteStride;
        hkStringPtr m_channelID;
    };
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141a98e80
template <>
void hkArrayBase<hkxVertexDescription::ElementDecl>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkxVertexDescription::ElementDecl* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].m_channelID.~hkStringPtr();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkxVertexDescription::ElementDecl));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_clearAndDeallocate

// @f4 0x141a98f10
namespace ns_hkArrayBase_hkxVertexAnimation_UsageMap_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141a98f10)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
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
}   // namespace ns_hkArrayBase_hkxVertexAnimation_UsageMap_clearAndDeallocate

// @f4 0x141a98f70
namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141a98f70
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkxVertexDescription { struct ElementDecl
{
    uint64_t unk00;
    uint64_t unk08;
    hkStringPtr m_string10;
};
}

template void hkArrayBase<hkxVertexDescription::ElementDecl>::clear();
}   // namespace ns_hkArrayBase_hkxVertexDescription_ElementDecl_clear

// @f4 0x141a98fe0
namespace ns_hkArray_clearAndDeallocate_hkxVertexAnimationReflection {
// src: PC_PDB_2019 0x141a98fe0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_head[16];
	hkStringPtr m_member;

	~Elem() {}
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

// src: PC_PDB_2019 0x141a98fe0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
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
}   // namespace ns_hkArray_clearAndDeallocate_hkxVertexAnimationReflection
