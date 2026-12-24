// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdPvsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141def090
namespace ns_cleanupLoadedObjecthkcdStaticPvsBlockHeader {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticPvsBlockHeader() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticPvsBlockHeader

// @f4 0x141def0a0
namespace ns_finishLoadedObjecthkcdStaticPvs {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdStaticPvs() {
}
}   // namespace ns_finishLoadedObjecthkcdStaticPvs

// @f4 0x141def0b0
namespace ns_cleanupLoadedObjecthkcdStaticPvs {
void hkcdStaticPvs_dtor();

void cleanupLoadedObjecthkcdStaticPvs(void)
{
    hkcdStaticPvs_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticPvs

// @f4 0x141def0c0
namespace ns_hkArrayUtil_destruct_hkcdStaticPvs_BlockHeader {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hkcdStaticPvs_BlockHeader() {
}
}   // namespace ns_hkArrayUtil_destruct_hkcdStaticPvs_BlockHeader

// @f4 0x141def0d0
namespace ns_hkArray_hkcdStaticPvs_BlockHeader_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141def0d0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkcdStaticPvs {
public:
    hkcdStaticPvs(class hkFinishLoadedObjectFlag);
};

hkcdStaticPvs::hkcdStaticPvs(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkArray_hkcdStaticPvs_BlockHeader_hkContainerHeapAllocator_ctor

// @f4 0x141def0e0
namespace ns_hkArrayBase_hkcdStaticPvs_BlockHeader_ctor {
struct Obj
{
    void* hkArrayBase_hkcdStaticPvs_BlockHeader_ctor();
};

void* Obj::hkArrayBase_hkcdStaticPvs_BlockHeader_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkcdStaticPvs_BlockHeader_ctor

// @f4 0x141def0f0
namespace ns_hkcdStaticPvs_ctor {
struct Obj
{
    void* hkcdStaticPvs_ctor();
};

void* Obj::hkcdStaticPvs_ctor()
{
    return this;
}
}   // namespace ns_hkcdStaticPvs_ctor

// @f4 0x141def100
namespace ns_hkArray_hkcdStaticPvs_BlockHeader_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141def100)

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
}   // namespace ns_hkArray_hkcdStaticPvs_BlockHeader_hkContainerHeapAllocator_dtor

// @f4 0x141def270
namespace ns_hkcdStaticPvs_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadContext
{
    uint8_t unk00[0x58];
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*free)(void* allocator, void* object, uint32_t size);
};

void hkcdStaticPvs_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = context->allocator;
        AllocatorVtable* vtable = *(AllocatorVtable**)allocator;
        vtable->free(allocator, object, 0x70);
    }
}
}   // namespace ns_hkcdStaticPvs_operator_delete

// @f4 0x141def2b0
namespace ns_hkcdStaticPvs_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdStaticPvs_dtor(void* self);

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
    hkcdStaticPvs_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x70);
    }
    return self;
}
}   // namespace ns_hkcdStaticPvs_scalar_deleting_dtor

// @f4 0x141def300
namespace ns_hkArrayBase_hkcdStaticPvs_BlockHeader_clearAndDeallocate {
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

void hkArrayBase_hkcdStaticPvs_BlockHeader_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkcdStaticPvs_BlockHeader_clearAndDeallocate

// @f4 0x141def370
namespace ns_hkArray_clearAndDeallocate_hkcdStaticPvs {
// src: PC_PDB_2019 0x140060630 (twin 0x141def370)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkcdStaticPvs

// @f4 0x142b05040
namespace ns_init_hkcdStaticPvsBlockHeaderClass {
extern const char hkcdStaticPvs_BlockHeaderClass_Members[];
extern unsigned char hkcdStaticPvsBlockHeaderClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticPvsBlockHeaderClass()
{
    hkClass_ctor(hkcdStaticPvsBlockHeaderClass, "hkcdStaticPvsBlockHeader", 0, 8, 0, 0, 0, 0, hkcdStaticPvs_BlockHeaderClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticPvsBlockHeaderClass

// @f4 0x142b050a0
namespace ns_init_hkcdStaticPvsClass {
extern unsigned char hkcdStaticPvsClass_Members[];
extern unsigned char hkcdStaticPvsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticPvsClass()
{
    hkClass_ctor(hkcdStaticPvsClass, "hkcdStaticPvs", 0, 112, 0, 0, 0, 0, hkcdStaticPvsClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticPvsClass
