// Functions of Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x141e07170
namespace ns_hknpTyremarkPoint_staticClass {
extern unsigned char hknpTyremarkPointClass[];

void* hknpTyremarkPoint_staticClass()
{
    return hknpTyremarkPointClass;
}
}   // namespace ns_hknpTyremarkPoint_staticClass

// @f4 0x141e07180
namespace ns_hknpTyremarksWheel_staticClass {
extern unsigned char hknpTyremarksWheelClass[];

void* hknpTyremarksWheel_staticClass()
{
    return hknpTyremarksWheelClass;
}
}   // namespace ns_hknpTyremarksWheel_staticClass

// @f4 0x141e07190
namespace ns_hknpTyremarksInfo_staticClass {
extern unsigned char hknpTyremarksInfoClass[];

void* hknpTyremarksInfo_staticClass()
{
    return hknpTyremarksInfoClass;
}
}   // namespace ns_hknpTyremarksInfo_staticClass

// @f4 0x141e071a0
namespace ns_finishLoadedObjecthknpTyremarkPoint {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpTyremarkPoint() {
}
}   // namespace ns_finishLoadedObjecthknpTyremarkPoint

// @f4 0x141e071b0
namespace ns_cleanupLoadedObjecthknpTyremarkPoint {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpTyremarkPoint() {
}
}   // namespace ns_cleanupLoadedObjecthknpTyremarkPoint

// @f4 0x141e071c0
namespace ns_finishLoadedObjecthknpTyremarksInfo {
extern uint8_t hknpTyremarksInfo_vftable;

void finishLoadedObjecthknpTyremarksInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpTyremarksInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpTyremarksInfo

// @f4 0x141e071e0
namespace ns_cleanupLoadedObjecthknpTyremarksInfo {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpTyremarksInfo

// @f4 0x141e071f0
namespace ns_getVtablehknpTyremarksInfo {
extern unsigned char hknpTyremarksInfo_vftable[];

void* getVtablehknpTyremarksInfo()
{
    return hknpTyremarksInfo_vftable;
}
}   // namespace ns_getVtablehknpTyremarksInfo

// @f4 0x141e07200
namespace ns_finishLoadedObjecthknpTyremarksWheel {
extern uint8_t hknpTyremarksWheel_vftable;

void finishLoadedObjecthknpTyremarksWheel(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpTyremarksWheel_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpTyremarksWheel

// @f4 0x141e07220
namespace ns_cleanupLoadedObjecthknpTyremarksWheel {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksWheel(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpTyremarksWheel

// @f4 0x141e07230
namespace ns_getVtablehknpTyremarksWheel {
extern unsigned char hknpTyremarksWheel_vftable[];

void* getVtablehknpTyremarksWheel()
{
    return hknpTyremarksWheel_vftable;
}
}   // namespace ns_getVtablehknpTyremarksWheel

// @f4 0x141e07240
namespace ns_hkArrayUtil_destruct_hknpTyremarksWheel {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpTyremarksWheel() {
}
}   // namespace ns_hkArrayUtil_destruct_hknpTyremarksWheel

// @f4 0x141e07250
namespace ns_hkArrayUtil_destruct_hknpTyremarkPoint {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpTyremarkPoint() {
}
}   // namespace ns_hkArrayUtil_destruct_hknpTyremarkPoint

// @f4 0x141e07260
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor

// @f4 0x141e07270
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor

// @f4 0x141e07280
namespace ns_hkArrayBase_hknpTyremarksWheel_ctor {
// src: PC_PDB_2019 0x141e07280
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hknpTyremarkPoint {
public:
    hknpTyremarkPoint(class hkFinishLoadedObjectFlag);
};

hknpTyremarkPoint::hknpTyremarkPoint(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkArrayBase_hknpTyremarksWheel_ctor

// @f4 0x141e07290
namespace ns_hkArrayBase_hknpTyremarkPoint_ctor {
struct Obj
{
    void* hkArrayBase_hknpTyremarkPoint_ctor();
};

void* Obj::hkArrayBase_hknpTyremarkPoint_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpTyremarkPoint_ctor

// @f4 0x141e072a0
namespace ns_hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag {
struct Obj
{
    void* hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag();
};

void* Obj::hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag()
{
    return this;
}
}   // namespace ns_hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e072b0
namespace ns_hknpTyremarksInfo_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpTyremarksInfo_vftable[];

Object* hknpTyremarksInfo_ctor(Object* apArg1)
{
    apArg1->m0 = hknpTyremarksInfo_vftable;
    return apArg1;
}
}   // namespace ns_hknpTyremarksInfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e072c0
namespace ns_hknpTyremarksWheel_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpTyremarksWheel_vftable[];

Object* hknpTyremarksWheel_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hknpTyremarksWheel_vftable;
    return apArg1;
}
}   // namespace ns_hknpTyremarksWheel_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e072d0
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141e072d0)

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
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_dtor

// @f4 0x141e07330
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07330)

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
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_dtor

// @f4 0x141e073b0
namespace ns_hknpTyremarksWheel_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    int m20; // +0x20
    int m24; // +0x24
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
extern unsigned char hknpTyremarksWheel_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpTyremarksWheel_dtor(Object* apArg1)
{
    apArg1->m0 = hknpTyremarksWheel_vftable;
    int value = (&apArg1->m24)[0];
    apArg1->m20 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m18, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m18 = 0;
    apArg1->m24 = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpTyremarksWheel_dtor

// @f4 0x141e07450
namespace ns_hknpTyremarksInfo_operator_delete {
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

void hknpTyremarksInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpTyremarksInfo_operator_delete

// @f4 0x141e074a0
namespace ns_hknpTyremarksWheel_operator_delete {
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

void hknpTyremarksWheel_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpTyremarksWheel_operator_delete

// @f4 0x141e074f0
namespace ns_hknpTyremarksInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpTyremarksInfo_dtor(void* self);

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
    hknpTyremarksInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpTyremarksInfo_scalar_deleting_dtor

// @f4 0x141e07600
namespace ns_hkArrayBase_hknpTyremarksWheel_clearAndDeallocate {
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

void hkArrayBase_hknpTyremarksWheel_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hknpTyremarksWheel_clearAndDeallocate

// @f4 0x141e07660
namespace ns_hkArrayBase_hknpTyremarkPoint_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e07660)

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
}   // namespace ns_hkArrayBase_hknpTyremarkPoint_clearAndDeallocate

// @f4 0x141e076e0
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141e076e0)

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
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e07740
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07740)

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
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_clearAndDeallocate
