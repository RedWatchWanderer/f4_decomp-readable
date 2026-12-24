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

// @f4 0x142b04750
namespace ns_init_hkcdStaticMeshTreeBaseClass {
extern unsigned char hkcdStaticMeshTreeBaseEnums[];
extern unsigned char hkcdStaticMeshTreeBaseClass_Members[];
extern unsigned char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class[];
extern unsigned char hkcdStaticMeshTreeBaseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseClass, "hkcdStaticMeshTreeBase", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, 112, 0, 0, hkcdStaticMeshTreeBaseEnums, 1, hkcdStaticMeshTreeBaseClass_Members, 6, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseClass

// @f4 0x142b047c0
namespace ns_init_hkcdStaticMeshTreeBasePrimitiveClass {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveEnums[];
extern unsigned char hkcdStaticMeshTreeBase_PrimitiveClass_Members[];
extern unsigned char hkcdStaticMeshTreeBasePrimitiveClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBasePrimitiveClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBasePrimitiveClass, "hkcdStaticMeshTreeBasePrimitive", 0, 4, 0, 0, hkcdStaticMeshTreeBasePrimitiveEnums, 1, hkcdStaticMeshTreeBase_PrimitiveClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBasePrimitiveClass

// @f4 0x142b04830
namespace ns_init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass {
extern unsigned char hkcdStaticMeshTreeBase_PrimitiveDataRunBase_unsigned_short_Members[];
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass, "hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshort", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_PrimitiveDataRunBase_unsigned_short_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass

// @f4 0x142b04890
namespace ns_init_hkcdStaticMeshTreeBaseSectionClass {
extern unsigned char hkcdStaticMeshTreeBaseSectionEnums[];
extern unsigned char hkcdStaticMeshTreeBase_SectionClass_Members[];
extern unsigned char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class[];
extern unsigned char hkcdStaticMeshTreeBaseSectionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkcdStaticMeshTreeBaseSectionClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionClass, "hkcdStaticMeshTreeBaseSection", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, 96, 0, 0, hkcdStaticMeshTreeBaseSectionEnums, 1, hkcdStaticMeshTreeBase_SectionClass_Members, 12, 0, 0, 0, 3);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionClass

// @f4 0x142b04900
namespace ns_init_hkcdStaticMeshTreeBaseSectionDataRunsClass {
extern unsigned char hkcdStaticMeshTreeBase_Section_DataRuns_Members[];
extern unsigned char hkcdStaticMeshTreeBaseSectionDataRunsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseSectionDataRunsClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionDataRunsClass, "hkcdStaticMeshTreeBaseSectionDataRuns", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_Section_DataRuns_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionDataRunsClass

// @f4 0x142b04960
namespace ns_init_hkcdStaticMeshTreeBaseSectionPrimitivesClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkcdStaticMeshTreeBaseSectionPrimitivesClass;
extern const hkClassMember hkcdStaticMeshTreeBase_Section_Primitives_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkcdStaticMeshTreeBaseSectionPrimitivesClass()
{
    hkClass_ctor(&hkcdStaticMeshTreeBaseSectionPrimitivesClass, "hkcdStaticMeshTreeBaseSectionPrimitives", 0, 4,
        0, 0, 0, 0, &hkcdStaticMeshTreeBase_Section_Primitives_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionPrimitivesClass

// @f4 0x142b049c0
namespace ns_init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass {
extern unsigned char hkcdStaticMeshTreeBase_Section_SharedVertices_Members[];
extern unsigned char hkcdStaticMeshTreeBaseSectionSharedVerticesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass()
{
    hkClass_ctor(hkcdStaticMeshTreeBaseSectionSharedVerticesClass, "hkcdStaticMeshTreeBaseSectionSharedVertices", 0, 4, 0, 0, 0, 0, hkcdStaticMeshTreeBase_Section_SharedVertices_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeBaseSectionSharedVerticesClass

// @f4 0x142b04a20
namespace ns_init_hkcdStaticMeshTreeDefaultDataRunClass {
extern unsigned char hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass[];
extern unsigned char hkcdStaticMeshTreeDefaultDataRunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkcdStaticMeshTreeDefaultDataRunClass()
{
    hkClass_ctor(hkcdStaticMeshTreeDefaultDataRunClass, "hkcdStaticMeshTreeDefaultDataRun", hkcdStaticMeshTreeBasePrimitiveDataRunBaseunsignedshortClass, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticMeshTreeDefaultDataRunClass
