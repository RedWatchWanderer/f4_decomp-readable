// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticMeshTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee340
namespace ns_hkcdStaticMeshTreeBase_staticClass {
extern unsigned char hkcdStaticMeshTreeBaseClass[];

void* hkcdStaticMeshTreeBase_staticClass()
{
    return hkcdStaticMeshTreeBaseClass;
}
}   // namespace ns_hkcdStaticMeshTreeBase_staticClass

// @f4 0x141dee350
namespace ns_hkcdStaticMeshTreeBase_Section_staticClass {
extern unsigned char hkcdStaticMeshTreeBaseSectionClass[];

void* hkcdStaticMeshTreeBase_Section_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionClass;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_staticClass

// @f4 0x141dee360
namespace ns_hkcdStaticMeshTreeBase_Section_SharedVertices_staticClass {
extern unsigned char hkcdStaticMeshTreeBaseSectionSharedVerticesClass[];

void* hkcdStaticMeshTreeBase_Section_SharedVertices_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionSharedVerticesClass;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_SharedVertices_staticClass

// @f4 0x141dee370
namespace ns_hkcdStaticMeshTreeBase_Section_Primitives_staticClass {
extern unsigned char hkcdStaticMeshTreeBaseSectionPrimitivesClass[];

void* hkcdStaticMeshTreeBase_Section_Primitives_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionPrimitivesClass;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_Primitives_staticClass

// @f4 0x141dee380
namespace ns_hkcdStaticMeshTreeBase_Section_DataRuns_staticClass {
extern unsigned char hkcdStaticMeshTreeBaseSectionDataRunsClass[];

void* hkcdStaticMeshTreeBase_Section_DataRuns_staticClass()
{
    return hkcdStaticMeshTreeBaseSectionDataRunsClass;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_DataRuns_staticClass

// @f4 0x141dee390
namespace ns_hkcdStaticMeshTreeBase_Primitive_staticClass {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveClass[];

void* hkcdStaticMeshTreeBase_Primitive_staticClass()
{
    return hkcdStaticMeshTreeBasePrimitiveClass;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Primitive_staticClass

// @f4 0x141dee3a0
namespace ns_hkcdStaticMeshTreeDefaultDataRun_staticClass {
extern unsigned char hkcdStaticMeshTreeDefaultDataRunClass[];

void* hkcdStaticMeshTreeDefaultDataRun_staticClass()
{
    return hkcdStaticMeshTreeDefaultDataRunClass;
}
}   // namespace ns_hkcdStaticMeshTreeDefaultDataRun_staticClass

// @f4 0x141dee3b0
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionSharedVertices {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionSharedVertices() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionSharedVertices

// @f4 0x141dee3c0
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionPrimitives {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionPrimitives() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionPrimitives

// @f4 0x141dee3d0
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionDataRuns {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionDataRuns() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSectionDataRuns

// @f4 0x141dee3e0
namespace ns_finishLoadedObjecthkcdStaticMeshTreeBaseSection {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkcdStaticMeshTreeBaseSection() {
}
}   // namespace ns_finishLoadedObjecthkcdStaticMeshTreeBaseSection

// @f4 0x141dee3f0
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSection {
// src: PC_PDB_2019 0x140060630 (twin 0x141dee3f0)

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
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBaseSection

// @f4 0x141dee460
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitive {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitive() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitive

// @f4 0x141dee470
namespace ns_finishLoadedObjecthkcdStaticMeshTreeBase {
void hkcdStaticMeshTreeBase_ctor(void* object);

void finishLoadedObjecthkcdStaticMeshTreeBase(void* object)
{
    if (object != 0)
        hkcdStaticMeshTreeBase_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkcdStaticMeshTreeBase

// @f4 0x141dee490
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBase {
void hkcdStaticMeshTreeBase_dtor();

void cleanupLoadedObjecthkcdStaticMeshTreeBase(void)
{
    hkcdStaticMeshTreeBase_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBase

// @f4 0x141dee4a0
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort

// @f4 0x141dee4b0
namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeDefaultDataRun {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdStaticMeshTreeDefaultDataRun() {
}
}   // namespace ns_cleanupLoadedObjecthkcdStaticMeshTreeDefaultDataRun

// @f4 0x141dee4c0
namespace ns_hkcdStaticMeshTreeBase_Section_ctor {
struct Obj
{
    void* hkcdStaticMeshTreeBase_Section_ctor();
};

void* Obj::hkcdStaticMeshTreeBase_Section_ctor()
{
    return this;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_ctor

// @f4 0x141dee4d0
namespace ns_hkcdStaticMeshTreeBase_Section_operator_new {
// src: PC_PDB_2019 0x141dee4d0
namespace hkcdStaticMeshTreeBase {
class Section {
public:
    static void * operator new(unsigned __int64, void *);
};
}

void * hkcdStaticMeshTreeBase::Section::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkcdStaticMeshTreeBase_Section_operator_new

// @f4 0x141dee4e0
namespace ns_hkcdStaticMeshTreeBase_operator_new {
// src: PC_PDB_2019 0x141dee4e0
class hkcdStaticMeshTreeBase {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkcdStaticMeshTreeBase::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkcdStaticMeshTreeBase_operator_new

// @f4 0x141dee4f0
namespace ns_hkcdStaticMeshTreeBase_operator_delete {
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
    void (*unk10)(void* allocator, void* object, uint32_t size);
};

void hkcdStaticMeshTreeBase_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = context->allocator;
        AllocatorVtable* vtable = *(AllocatorVtable**)allocator;
        vtable->unk10(allocator, object, 0x70);
    }
}
}   // namespace ns_hkcdStaticMeshTreeBase_operator_delete

// @f4 0x141dee530
namespace ns_hkcdStaticMeshTreeBase_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkcdStaticMeshTreeBase_dtor(void* self);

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
    hkcdStaticMeshTreeBase_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x70);
    }
    return self;
}
}   // namespace ns_hkcdStaticMeshTreeBase_scalar_deleting_dtor
