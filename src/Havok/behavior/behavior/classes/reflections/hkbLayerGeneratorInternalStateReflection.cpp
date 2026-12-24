// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4e10
namespace ns_finishLoadedObjecthkbLayerGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbLayerGeneratorInternalState_vftable;

void finishLoadedObjecthkbLayerGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbLayerGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbLayerGeneratorInternalState

// @f4 0x141de4e30
namespace ns_cleanupLoadedObjecthkbLayerGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLayerGeneratorInternalState(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLayerGeneratorInternalState

// @f4 0x141de4e40
namespace ns_getVtablehkbLayerGeneratorInternalState {
extern unsigned char hkbLayerGeneratorInternalState_vftable[];

void* getVtablehkbLayerGeneratorInternalState()
{
    return hkbLayerGeneratorInternalState_vftable;
}
}   // namespace ns_getVtablehkbLayerGeneratorInternalState

// @f4 0x141de4e50
namespace ns_hkArrayUtil_destruct_hkbLayerGenerator_LayerInternalState {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hkbLayerGenerator_LayerInternalState() {
}
}   // namespace ns_hkArrayUtil_destruct_hkbLayerGenerator_LayerInternalState

// @f4 0x141de4e60
namespace ns_hkArray_ctor_hkbLayerGenerator {
struct Obj
{
    void* hkArray_ctor_hkbLayerGenerator();
};

void* Obj::hkArray_ctor_hkbLayerGenerator()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hkbLayerGenerator

// @f4 0x141de4e70
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor {
struct Obj
{
    void* hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor();
};

void* Obj::hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_ctor

// @f4 0x141de4e80
namespace ns_hkbLayerGeneratorInternalState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbLayerGeneratorInternalState_vftable[];

Object* hkbLayerGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = hkbLayerGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbLayerGeneratorInternalState_ctor

// @f4 0x141de4e90
namespace ns_hkArray_dtor_hkbLayerGenerator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de4e90)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_dtor_hkbLayerGenerator

// @f4 0x141de4f70
namespace ns_hkbLayerGeneratorInternalState_operator_delete {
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

void hkbLayerGeneratorInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbLayerGeneratorInternalState_operator_delete

// @f4 0x141de5060
namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141de5060)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArrayBase_hkbLayerGenerator_LayerInternalState_clearAndDeallocate

// @f4 0x141de50d0
namespace ns_hkArray_clearAndDeallocate_hkbLayerGenerator {
// src: PC_PDB_2019 0x140060630 (twin 0x141de50d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[2];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkbLayerGenerator

// @f4 0x142afd780
namespace ns_init_hkbLayerGeneratorInternalStateClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbLayerGeneratorInternalStateClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbLayerGeneratorInternalStateClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbLayerGeneratorInternalStateClass()
{
    hkClass_ctor(&hkbLayerGeneratorInternalStateClass, "hkbLayerGeneratorInternalState", &hkReferencedObjectClass_2, 0x30,
        0, 0, 0, 0, hkbLayerGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbLayerGeneratorInternalStateClass

// @f4 0x142afd7f0
namespace ns_init_hkbLayerGeneratorInternalStateTypeInfo {
extern const char* hkbLayerGeneratorInternalStateTypeInfo;
extern const char* hkbLayerGeneratorInternalStateTypeInfo_m_scopedName;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbLayerGeneratorInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbLayerGeneratorInternalStateTypeInfo_m_size;
void* getVtablehkbLayerGeneratorInternalState();
void finishLoadedObjecthkbLayerGeneratorInternalState(void* apObject);
void cleanupLoadedObjecthkbLayerGeneratorInternalState(void* apObject);

void init_hkbLayerGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbLayerGeneratorInternalState();
	hkbLayerGeneratorInternalStateTypeInfo = "hkbLayerGeneratorInternalState";
	hkbLayerGeneratorInternalStateTypeInfo_m_scopedName = "!hkbLayerGeneratorInternalState";
	hkbLayerGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLayerGeneratorInternalState;
	hkbLayerGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLayerGeneratorInternalState;
	hkbLayerGeneratorInternalStateTypeInfo_m_vtable = pType;
	hkbLayerGeneratorInternalStateTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbLayerGeneratorInternalStateTypeInfo
