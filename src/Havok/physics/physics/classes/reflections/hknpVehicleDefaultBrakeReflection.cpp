// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x141e082f0
namespace ns_cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties() {
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties

// @f4 0x141e08300
namespace ns_finishLoadedObjecthknpVehicleDefaultBrake {
extern uint8_t hknpVehicleDefaultBrake_vftable;

void finishLoadedObjecthknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultBrake_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultBrake

// @f4 0x141e08320
namespace ns_cleanupLoadedObjecthknpVehicleDefaultBrake {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultBrake

// @f4 0x141e08330
namespace ns_getVtablehknpVehicleDefaultBrake {
extern unsigned char hknpVehicleDefaultBrake_vftable[];

void* getVtablehknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection()
{
    return hknpVehicleDefaultBrake_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultBrake

// @f4 0x141e08340
namespace ns_hkArrayUtil_destruct_hknpVehicleDefaultBrake_WheelBrakingProperties {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleDefaultBrake_WheelBrakingProperties() {
}
}   // namespace ns_hkArrayUtil_destruct_hknpVehicleDefaultBrake_WheelBrakingProperties

// @f4 0x141e08350
namespace ns_hkArray_ctor_hknpVehicleDefaultBrakeReflection {
struct Obj
{
    void* hkArray_ctor_hknpVehicleDefaultBrakeReflection();
};

void* Obj::hkArray_ctor_hknpVehicleDefaultBrakeReflection()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleDefaultBrakeReflection

// @f4 0x141e08360
namespace ns_hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor();
};

void* Obj::hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor

// @f4 0x141e08370
namespace ns_hknpVehicleBrake_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleBrake_vftable[];

Object* hknpVehicleBrake_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleBrake_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleBrake_ctor

// @f4 0x141e08380
namespace ns_hknpVehicleDefaultBrake_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultBrake_vftable[];

Object* hknpVehicleDefaultBrake_ctor(Object* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultBrake_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultBrake_ctor

// @f4 0x141e08390
namespace ns_hkArray_dtor_hknpVehicleDefaultBrakeReflection {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08390)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_dtor_hknpVehicleDefaultBrakeReflection

// @f4 0x141e08410
namespace ns_hknpVehicleDefaultBrake_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    int m18; // +0x18
    int m1c; // +0x1c
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpVehicleDefaultBrake_dtor(Object* apArg1)
{
    int value = apArg1->m1c;
    apArg1->m18 = 0;
    if (value >= 0)
    {
        ((Object2*)hkContainerHeapAllocator_s_alloc)->vf4(apArg1->m10, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m10 = 0;
    apArg1->m1c = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultBrake_dtor

// @f4 0x141e08480
namespace ns_hknpVehicleBrake_operator_delete {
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

void hknpVehicleBrake_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleBrake_operator_delete

// @f4 0x141e084d0
namespace ns_hknpVehicleDefaultBrake_operator_delete {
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

void hknpVehicleDefaultBrake_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleDefaultBrake_operator_delete

// @f4 0x141e08520
namespace ns_hknpVehicleBrake_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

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
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleBrake_scalar_deleting_dtor

// @f4 0x141e08620
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultBrakeReflection {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* ptr, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* ptr, int numBytes);
};

namespace hknpVehicleDefaultBrake
{
struct WheelBrakingProperties;
}

template <class T> class hkArrayBase
{
public:
    T* m_data;                // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141e08620
template <>
void hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 12);
    }
    m_data = nullptr;
    m_capacityAndFlags = (int)0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultBrakeReflection

// @f4 0x141e08680
namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultBrakeReflection {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08680)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultBrakeReflection

// @f4 0x142b12100
namespace ns_init_hknpVehicleDefaultBrakeClass {
extern unsigned char hknpVehicleDefaultBrakeClass_Members[];
extern unsigned char hknpVehicleBrakeClass[];
extern unsigned char hknpVehicleDefaultBrakeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeClass, "hknpVehicleDefaultBrake", hknpVehicleBrakeClass, 40, 0, 0, 0, 0, hknpVehicleDefaultBrakeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultBrakeClass

// @f4 0x142b12170
namespace ns_init_hknpVehicleDefaultBrakeTypeInfo {
// Reflection type info record of the Havok brake class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hknpVehicleDefaultBrakeTypeInfo_2;
extern const char string_2266[];  // "hknpVehicleDefaultBrake"
extern const char string_2267[];  // "!hknpVehicleDefaultBrake"

void** getVtablehknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection();          // getVtablehknpVehicleDefaultBrake
void finishLoadedObjecthknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection(void*, int);  // finishLoadedObjecthknpVehicleDefaultBrake
void cleanupLoadedObjecthknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection(void*);       // cleanupLoadedObjecthknpVehicleDefaultBrake

// dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo'  // src: PDB 1.10.155
void init_hknpVehicleDefaultBrakeTypeInfo()
{
    void** vtable = getVtablehknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection();
    hknpVehicleDefaultBrakeTypeInfo_2.m_typeName = string_2266;
    hknpVehicleDefaultBrakeTypeInfo_2.m_size = 40;  // sizeof(hknpVehicleDefaultBrake)
    hknpVehicleDefaultBrakeTypeInfo_2.m_scopedName = string_2267;
    hknpVehicleDefaultBrakeTypeInfo_2.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection;
    hknpVehicleDefaultBrakeTypeInfo_2.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultBrake_hknpVehicleDefaultBrakeReflection;
    hknpVehicleDefaultBrakeTypeInfo_2.m_vtable = vtable;
}
}   // namespace ns_init_hknpVehicleDefaultBrakeTypeInfo

// @f4 0x142b121d0
namespace ns_init_hknpVehicleDefaultBrakeWheelBrakingPropertiesClass {
extern unsigned char hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members[];
extern unsigned char hknpVehicleDefaultBrakeWheelBrakingPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeWheelBrakingPropertiesClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeWheelBrakingPropertiesClass, "hknpVehicleDefaultBrakeWheelBrakingProperties", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultBrakeWheelBrakingPropertiesClass
