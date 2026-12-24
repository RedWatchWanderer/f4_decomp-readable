// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkDriverInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b4070
namespace ns_hkbFootIkDriverInfo_staticClass {
extern unsigned char hkbFootIkDriverInfoClass[];

void* hkbFootIkDriverInfo_staticClass()
{
    return hkbFootIkDriverInfoClass;
}
}   // namespace ns_hkbFootIkDriverInfo_staticClass

// @f4 0x1419b4080
namespace ns_hkbFootIkDriverInfo_Leg_staticClass {
extern unsigned char hkbFootIkDriverInfoLegClass[];

void* hkbFootIkDriverInfo_Leg_staticClass()
{
    return hkbFootIkDriverInfoLegClass;
}
}   // namespace ns_hkbFootIkDriverInfo_Leg_staticClass

// @f4 0x1419b4090
namespace ns_finishLoadedObjecthkbFootIkDriverInfoLeg {
// Nothing to unload for a foot-IK driver info leg.  The generated cleanup name
// is shared with 0x1419b40a0, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419b4090
extern "C" void finishLoadedObjecthkbFootIkDriverInfoLeg()
{
}
}   // namespace ns_finishLoadedObjecthkbFootIkDriverInfoLeg

// @f4 0x1419b40a0
namespace ns_cleanupLoadedObjecthkbFootIkDriverInfoLeg {
// Nothing to unload for a foot-IK driver info leg (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419b40a0
extern "C" void cleanupLoadedObjecthkbFootIkDriverInfoLeg()
{
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkDriverInfoLeg

// @f4 0x1419b40b0
namespace ns_finishLoadedObjecthkbFootIkDriverInfo {
extern uint8_t hkbFootIkDriverInfo_vftable;

void finishLoadedObjecthkbFootIkDriverInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbFootIkDriverInfo_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbFootIkDriverInfo

// @f4 0x1419b40d0
namespace ns_cleanupLoadedObjecthkbFootIkDriverInfo {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbFootIkDriverInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbFootIkDriverInfo

// @f4 0x1419b40e0
namespace ns_getVtablehkbFootIkDriverInfo {
extern unsigned char hkbFootIkDriverInfo_vftable[];

void* getVtablehkbFootIkDriverInfo()
{
    return hkbFootIkDriverInfo_vftable;
}
}   // namespace ns_getVtablehkbFootIkDriverInfo

// @f4 0x1419b40f0
namespace ns_hkArrayUtil_destruct_hkbFootIkDriverInfo_Leg {
namespace hkbFootIkDriverInfo {
// src: PC_PDB_2019 (hkbFootIkDriverInfo::Leg), 80 bytes
struct Leg {
    uint8_t m_data[80];
};
}

namespace hkTrait {
// src: PC_PDB_2019 (hkTrait::TraitBool<b>)
template <bool b>
struct TraitBool {
};
}

template <class T>
struct TraitValue {
    enum { value = 0 };
};

// src: PC_PDB_2019 (hkArrayUtil), static members
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x1419b40f0
template void hkArrayUtil::destruct<hkbFootIkDriverInfo::Leg>(hkbFootIkDriverInfo::Leg* t, int n, hkTrait::TraitBool<false>);
}   // namespace ns_hkArrayUtil_destruct_hkbFootIkDriverInfo_Leg

// @f4 0x1419b4100
namespace ns_hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1419b4100  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_ctor
{
    hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_ctor();
};

hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_ctor::hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_ctor

// @f4 0x1419b4110
namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_ctor {
// src: PC_PDB_2019 0x1419b4110  hkArrayBase<hkbFootIkDriverInfo::Leg>::hkArrayBase<hkbFootIkDriverInfo::Leg>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkbFootIkDriverInfo_Leg_ctor
{
    hkArrayBase_hkbFootIkDriverInfo_Leg_ctor();
};

hkArrayBase_hkbFootIkDriverInfo_Leg_ctor::hkArrayBase_hkbFootIkDriverInfo_Leg_ctor()
{
}
}   // namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_ctor

// @f4 0x1419b4120
namespace ns_hkbFootIkDriverInfo_Leg_ctor {
// src: PC_PDB_2019 0x1419b4120  hkbFootIkDriverInfo::Leg::Leg(hkFinishLoadedObjectFlag flag)
struct hkbFootIkDriverInfo_Leg_ctor
{
    hkbFootIkDriverInfo_Leg_ctor();
};

hkbFootIkDriverInfo_Leg_ctor::hkbFootIkDriverInfo_Leg_ctor()
{
}
}   // namespace ns_hkbFootIkDriverInfo_Leg_ctor

// @f4 0x1419b4130
namespace ns_hkbFootIkDriverInfo_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbFootIkDriverInfo_vftable[];

Object* hkbFootIkDriverInfo_ctor(Object* apArg1)
{
    apArg1->m0 = hkbFootIkDriverInfo_vftable;
    return apArg1;
}
}   // namespace ns_hkbFootIkDriverInfo_ctor

// @f4 0x1419b4140
namespace ns_hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419b4140)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_hkbFootIkDriverInfo_Leg_hkContainerHeapAllocator_dtor

// @f4 0x1419b41b0
namespace ns_hkbFootIkDriverInfo_dtor {
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct Object2 {
    uint8_t unk00[80];
};

struct Object3 {
    const void* const* vtable;
    uint64_t unk08;
    Object2* entries;
    uint32_t unk18;
    int32_t count;
};

void hkbFootIkDriverInfo_dtor(Object3* object)
{
    object->unk18 = 0;
    if (object->count >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->count) & 0x3fffffffu;
        uint32_t bytes = entryCount * 80;
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(object->entries, bytes);
    }
    object->entries = 0;
    object->count = static_cast<int32_t>(0x80000000u);
    object->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkbFootIkDriverInfo_dtor

// @f4 0x1419b4230
namespace ns_hkbFootIkDriverInfo_operator_delete {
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

void hkbFootIkDriverInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbFootIkDriverInfo_operator_delete

// @f4 0x1419b4320
namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_clearAndDeallocate {
// src: PC_PDB_2019 0x1419b4320

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 80u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkbFootIkDriverInfo_Leg_clearAndDeallocate

// @f4 0x1419b4380
namespace ns_hkArray_clearAndDeallocate_hkbFootIkDriverInfo {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1419b4380)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[10];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbFootIkDriverInfo

// @f4 0x142ae5080
namespace ns_init_hkbFootIkDriverInfoClass {
extern const unsigned char hkbFootIkDriverInfoClass_Members[];
extern const unsigned char hkbFootIkDriverInfo_Default[];
extern const char str_hkbFootIkDriverInfo[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbFootIkDriverInfoClass[];

void hkClass_ctor(
    void *result,
    const char *className,
    const void *parentClass,
    int objectSizeInBytes,
    const void *implementedInterfaces,
    int numImplementedInterfaces,
    const void *declaredEnums,
    int numDeclaredEnums,
    const void *declaredMembers,
    int numDeclaredMembers,
    const void *defaults,
    const void *attributes,
    uint32_t flags,
    uint32_t version);

void init_hkbFootIkDriverInfoClass(void)
{
    hkClass_ctor(
        hkbFootIkDriverInfoClass,
        str_hkbFootIkDriverInfo,
        hkReferencedObjectClass_2,
        72,
        nullptr,
        0,
        nullptr,
        0,
        hkbFootIkDriverInfoClass_Members,
        13,
        hkbFootIkDriverInfo_Default,
        nullptr,
        0,
        1u);
}
}   // namespace ns_init_hkbFootIkDriverInfoClass

// @f4 0x142ae50f0
namespace ns_init_hkbFootIkDriverInfoLegClass {
extern unsigned char hkbFootIkDriverInfo_LegClass_Members[];
extern const char hkbFootIkDriverInfoLeg_Default[];
extern unsigned char hkbFootIkDriverInfoLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkDriverInfoLegClass()
{
    hkClass_ctor(hkbFootIkDriverInfoLegClass, "hkbFootIkDriverInfoLeg", 0, 80, 0, 0, 0, 0, hkbFootIkDriverInfo_LegClass_Members, 14, hkbFootIkDriverInfoLeg_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkDriverInfoLegClass

// @f4 0x142ae5160
namespace ns_init_hkbFootIkDriverInfoTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbFootIkDriverInfo();
void finishLoadedObjecthkbFootIkDriverInfo();
void cleanupLoadedObjecthkbFootIkDriverInfo();

extern const char* hkbFootIkDriverInfoTypeInfo;
extern const char* hkbFootIkDriverInfoTypeInfo_m_scopedName;
extern void (*hkbFootIkDriverInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkDriverInfoTypeInfo_m_vtable;
extern uint64_t hkbFootIkDriverInfoTypeInfo_m_size;

void init_hkbFootIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbFootIkDriverInfo();
    hkbFootIkDriverInfoTypeInfo_m_size = 0x48;
    hkbFootIkDriverInfoTypeInfo = "hkbFootIkDriverInfo";
    hkbFootIkDriverInfoTypeInfo_m_scopedName = "!hkbFootIkDriverInfo";
    hkbFootIkDriverInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkDriverInfo;
    hkbFootIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkDriverInfo;
    hkbFootIkDriverInfoTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbFootIkDriverInfoTypeInfo
