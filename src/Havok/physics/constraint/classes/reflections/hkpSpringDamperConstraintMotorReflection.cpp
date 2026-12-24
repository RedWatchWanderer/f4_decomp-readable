// Functions of Havok/physics/constraint/classes/reflections/hkpSpringDamperConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141de2880
namespace ns_finishLoadedObjecthkpSpringDamperConstraintMotor {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkpSpringDamperConstraintMotor_vftable;

void finishLoadedObjecthkpSpringDamperConstraintMotor(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpSpringDamperConstraintMotor_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkpSpringDamperConstraintMotor

// @f4 0x141de28a0
namespace ns_cleanupLoadedObjecthkpSpringDamperConstraintMotor {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkpSpringDamperConstraintMotor(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpSpringDamperConstraintMotor

// @f4 0x141de28b0
namespace ns_getVtablehkpSpringDamperConstraintMotor {
extern unsigned char hkpSpringDamperConstraintMotor_vftable[];

void* getVtablehkpSpringDamperConstraintMotor()
{
    return hkpSpringDamperConstraintMotor_vftable;
}
}   // namespace ns_getVtablehkpSpringDamperConstraintMotor

// @f4 0x141de28c0
namespace ns_hkpSpringDamperConstraintMotor_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpSpringDamperConstraintMotor_vftable[];

Object* hkpSpringDamperConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = hkpSpringDamperConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_ctor

// @f4 0x141de28d0
namespace ns_hkpSpringDamperConstraintMotor_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpSpringDamperConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_dtor

// @f4 0x141de28e0
namespace ns_hkpSpringDamperConstraintMotor_operator_new_u_int64_void {
class hkpSpringDamperConstraintMotor {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkpSpringDamperConstraintMotor::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_operator_new_u_int64_void

// @f4 0x141de28f0
namespace ns_hkpSpringDamperConstraintMotor_operator_delete {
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

void hkpSpringDamperConstraintMotor_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpSpringDamperConstraintMotor_operator_delete

// @f4 0x141de2940
namespace ns_hkpSpringDamperConstraintMotor_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpSpringDamperConstraintMotor_scalar_deleting_dtor
