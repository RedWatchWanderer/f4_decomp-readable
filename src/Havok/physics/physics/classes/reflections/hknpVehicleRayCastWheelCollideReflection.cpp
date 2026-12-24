// Functions of Havok/physics/physics/classes/reflections/hknpVehicleRayCastWheelCollideReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e09f70
namespace ns_hknpVehicleRayCastWheelCollide_staticClass {
extern unsigned char hknpVehicleRayCastWheelCollideClass[];

void* hknpVehicleRayCastWheelCollide_staticClass()
{
    return hknpVehicleRayCastWheelCollideClass;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_staticClass

// @f4 0x141e09f80
namespace ns_finishLoadedObjecthknpVehicleRayCastWheelCollide {
extern uint8_t hknpVehicleWheelCollide_vftable[];
extern uint8_t hknpVehicleRayCastWheelCollide_vftable[];

void finishLoadedObjecthknpVehicleRayCastWheelCollide(uint64_t *argument1,int argument2)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
    }
    *argument1 = reinterpret_cast<uint64_t>(hknpVehicleRayCastWheelCollide_vftable);
    if (argument2 != 0) {
      *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
    }
  }
  return;
}
}   // namespace ns_finishLoadedObjecthknpVehicleRayCastWheelCollide

// @f4 0x141e09fc0
namespace ns_cleanupLoadedObjecthknpVehicleRayCastWheelCollide {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleRayCastWheelCollide(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleRayCastWheelCollide

// @f4 0x141e09fd0
namespace ns_getVtablehknpVehicleRayCastWheelCollide {
extern unsigned char hknpVehicleRayCastWheelCollide_vftable[];

void* getVtablehknpVehicleRayCastWheelCollide()
{
    return hknpVehicleRayCastWheelCollide_vftable;
}
}   // namespace ns_getVtablehknpVehicleRayCastWheelCollide

// @f4 0x141e09fe0
namespace ns_hknpVehicleRayCastWheelCollide_ctor {
extern uint8_t hknpVehicleWheelCollide_vftable[];
extern uint8_t hknpVehicleRayCastWheelCollide_vftable[];

uint64_t * hknpVehicleRayCastWheelCollide_ctor(uint64_t *argument1,int argument2)
{
  *argument1 = reinterpret_cast<uint64_t>(hknpVehicleWheelCollide_vftable);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 0;
  }
  *argument1 = reinterpret_cast<uint64_t>(hknpVehicleRayCastWheelCollide_vftable);
  if (argument2 != 0) {
    *(uint8_t *)((int64_t)argument1 + 0x11) = 1;
  }
  return argument1;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_ctor

// @f4 0x141e0a010
namespace ns_hknpVehicleRayCastWheelCollide_operator_new {
// src: PC_PDB_2019 0x141e0a010
class hknpVehicleRayCastWheelCollide {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleRayCastWheelCollide::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_operator_new

// @f4 0x141e0a020
namespace ns_hknpVehicleRayCastWheelCollide_operator_delete {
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

void hknpVehicleRayCastWheelCollide_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_operator_delete

// @f4 0x141e0a070
namespace ns_hknpVehicleRayCastWheelCollide_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleRayCastWheelCollide_dtor(void* self);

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
    hknpVehicleRayCastWheelCollide_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_scalar_deleting_dtor

// @f4 0x142b12df0
namespace ns_init_hknpVehicleRayCastWheelCollideClass {
extern unsigned char hknpVehicleWheelCollideClass[];
extern unsigned char hknpVehicleRayCastWheelCollideClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpVehicleRayCastWheelCollideClass()
{
    hkClass_ctor(hknpVehicleRayCastWheelCollideClass, "hknpVehicleRayCastWheelCollide", hknpVehicleWheelCollideClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace ns_init_hknpVehicleRayCastWheelCollideClass

// @f4 0x142b12e50
namespace ns_init_hknpVehicleRayCastWheelCollideTypeInfo {
extern const char* hknpVehicleRayCastWheelCollideTypeInfo;
extern const char* hknpVehicleRayCastWheelCollideTypeInfo_m_scopedName;
extern void* hknpVehicleRayCastWheelCollideTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpVehicleRayCastWheelCollideTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpVehicleRayCastWheelCollideTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleRayCastWheelCollideTypeInfo_m_size;
void* getVtablehknpVehicleRayCastWheelCollide();
void finishLoadedObjecthknpVehicleRayCastWheelCollide(void* apObject);
void cleanupLoadedObjecthknpVehicleRayCastWheelCollide(void* apObject);

void init_hknpVehicleRayCastWheelCollideTypeInfo()
{
	void* pType = getVtablehknpVehicleRayCastWheelCollide();
	hknpVehicleRayCastWheelCollideTypeInfo = "hknpVehicleRayCastWheelCollide";
	hknpVehicleRayCastWheelCollideTypeInfo_m_scopedName = "!hknpVehicleRayCastWheelCollide";
	hknpVehicleRayCastWheelCollideTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleRayCastWheelCollide;
	hknpVehicleRayCastWheelCollideTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleRayCastWheelCollide;
	hknpVehicleRayCastWheelCollideTypeInfo_m_vtable = pType;
	hknpVehicleRayCastWheelCollideTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hknpVehicleRayCastWheelCollideTypeInfo
