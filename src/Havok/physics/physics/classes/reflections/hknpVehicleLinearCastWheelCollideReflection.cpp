// Functions of Havok/physics/physics/classes/reflections/hknpVehicleLinearCastWheelCollideReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141e09b80
namespace ns_cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState() {
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleLinearCastWheelCollideWheelState

// @f4 0x141e09b90
namespace ns_finishLoadedObjecthknpVehicleLinearCastWheelCollide {
extern uint8_t hknpVehicleWheelCollide_vftable[];
extern uint8_t hknpVehicleLinearCastWheelCollide_vftable[];

void finishLoadedObjecthknpVehicleLinearCastWheelCollide(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(hknpVehicleLinearCastWheelCollide_vftable);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
    }
  }
  return;
}
}   // namespace ns_finishLoadedObjecthknpVehicleLinearCastWheelCollide

// @f4 0x141e09bd0
namespace ns_cleanupLoadedObjecthknpVehicleLinearCastWheelCollide {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleLinearCastWheelCollide

// @f4 0x141e09be0
namespace ns_getVtablehknpVehicleLinearCastWheelCollide {
extern unsigned char hknpVehicleLinearCastWheelCollide_vftable[];

void* getVtablehknpVehicleLinearCastWheelCollide()
{
    return hknpVehicleLinearCastWheelCollide_vftable;
}
}   // namespace ns_getVtablehknpVehicleLinearCastWheelCollide

// @f4 0x141e09bf0
namespace ns_hkArrayUtil_destruct_hknpVehicleLinearCastWheelCollide_WheelState {
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleLinearCastWheelCollide_WheelState() {
}
}   // namespace ns_hkArrayUtil_destruct_hknpVehicleLinearCastWheelCollide_WheelState

// @f4 0x141e09c00
namespace ns_hkArray_ctor_hknpVehicleLinearCastWheelCollide {
struct Obj
{
    void* hkArray_ctor_hknpVehicleLinearCastWheelCollide();
};

void* Obj::hkArray_ctor_hknpVehicleLinearCastWheelCollide()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09c10
namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor();
};

void* Obj::hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleLinearCastWheelCollide_WheelState_ctor

// @f4 0x141e09c20
namespace ns_hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor {
struct Obj
{
    void* hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor();
};

void* Obj::hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hknpVehicleWheelCollide_WheelCollideType_unsigned_char_ctor

// @f4 0x141e09c30
namespace ns_hknpVehicleLinearCastWheelCollide_ctor {
extern uint8_t hknpVehicleWheelCollide_vftable[];
extern uint8_t hknpVehicleLinearCastWheelCollide_vftable[];

uint64_t * hknpVehicleLinearCastWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(hknpVehicleLinearCastWheelCollide_vftable);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 2;
  }
  return argument1;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_ctor

// @f4 0x141e09c60
namespace ns_hknpVehicleWheelCollide_ctor {
extern uint8_t hknpVehicleWheelCollide_vftable[];

uint64_t * hknpVehicleWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  return argument1;
}
}   // namespace ns_hknpVehicleWheelCollide_ctor

// @f4 0x141e09c80
namespace ns_hkArray_dtor_hknpVehicleLinearCastWheelCollide {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09c80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArray_dtor_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09d10
namespace ns_hknpVehicleLinearCastWheelCollide_operator_delete {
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

void hknpVehicleLinearCastWheelCollide_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_operator_delete

// @f4 0x141e09d60
namespace ns_hknpVehicleWheelCollide_operator_delete {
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

void hknpVehicleWheelCollide_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleWheelCollide_operator_delete

// @f4 0x141e09dc0
namespace ns_hknpVehicleLinearCastWheelCollide_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleLinearCastWheelCollide_dtor(void* self);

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
    hknpVehicleLinearCastWheelCollide_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x38 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleLinearCastWheelCollide_scalar_deleting_dtor

// @f4 0x141e09e20
namespace ns_hknpVehicleWheelCollide_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleWheelCollide_scalar_deleting_dtor

// @f4 0x141e09e80
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleLinearCastWheelCollide {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e09e80)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09ef0
namespace ns_hkArray_clearAndDeallocate_hknpVehicleLinearCastWheelCollide {
// src: PC_PDB_2019 0x140060630 (twin 0x141e09ef0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[16];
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleLinearCastWheelCollide

// @f4 0x141e09f60
namespace ns_hknpVehicleWheelCollide_wheelCollideCallback {
// Empty stub: returns immediately without touching any state.
void hknpVehicleWheelCollide_wheelCollideCallback() {
}
}   // namespace ns_hknpVehicleWheelCollide_wheelCollideCallback

// @f4 0x142b12cc0
namespace ns_init_hknpVehicleLinearCastWheelCollideClass {
extern unsigned char hknpVehicleLinearCastWheelCollideClass_Members[];
extern unsigned char hknpVehicleWheelCollideClass[];
extern unsigned char hknpVehicleLinearCastWheelCollideClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleLinearCastWheelCollideClass()
{
    hkClass_ctor(hknpVehicleLinearCastWheelCollideClass, "hknpVehicleLinearCastWheelCollide", hknpVehicleWheelCollideClass, 56, 0, 0, 0, 0, hknpVehicleLinearCastWheelCollideClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleLinearCastWheelCollideClass

// @f4 0x142b12d30
namespace ns_init_hknpVehicleLinearCastWheelCollideTypeInfo {
extern const void* hknpVehicleLinearCastWheelCollideTypeInfo;
extern const void* hknpVehicleLinearCastWheelCollideTypeInfo_m_scopedName;
extern void (*hknpVehicleLinearCastWheelCollideTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleLinearCastWheelCollideTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpVehicleLinearCastWheelCollideTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleLinearCastWheelCollideTypeInfo_m_size;
extern char str_hknpVehicleLinearCastWheelCollide[];
extern char str_hknpVehicleLinearCastWheelCollide_2[];
void* getVtablehknpVehicleLinearCastWheelCollide();
void finishLoadedObjecthknpVehicleLinearCastWheelCollide();
void cleanupLoadedObjecthknpVehicleLinearCastWheelCollide();

void init_hknpVehicleLinearCastWheelCollideTypeInfo()
{
	void* pResult = getVtablehknpVehicleLinearCastWheelCollide();
	hknpVehicleLinearCastWheelCollideTypeInfo = str_hknpVehicleLinearCastWheelCollide;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_scopedName = str_hknpVehicleLinearCastWheelCollide_2;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleLinearCastWheelCollide;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleLinearCastWheelCollide;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_vtable = pResult;
	hknpVehicleLinearCastWheelCollideTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hknpVehicleLinearCastWheelCollideTypeInfo

// @f4 0x142b12d90
namespace ns_init_hknpVehicleLinearCastWheelCollideWheelStateClass {
extern unsigned char hknpVehicleLinearCastWheelCollide_WheelStateClass_Members[];
extern unsigned char hknpVehicleLinearCastWheelCollideWheelStateClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleLinearCastWheelCollideWheelStateClass()
{
    hkClass_ctor(hknpVehicleLinearCastWheelCollideWheelStateClass, "hknpVehicleLinearCastWheelCollideWheelState", 0, 128, 0, 0, 0, 0, hknpVehicleLinearCastWheelCollide_WheelStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleLinearCastWheelCollideWheelStateClass
