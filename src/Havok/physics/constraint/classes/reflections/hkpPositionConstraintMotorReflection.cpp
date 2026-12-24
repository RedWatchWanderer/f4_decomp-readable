// Functions of Havok/physics/constraint/classes/reflections/hkpPositionConstraintMotorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddf580
namespace ns_hkpPositionConstraintMotor_staticClass {
extern unsigned char hkpPositionConstraintMotorClass[];

void* hkpPositionConstraintMotor_staticClass()
{
    return hkpPositionConstraintMotorClass;
}
}   // namespace ns_hkpPositionConstraintMotor_staticClass

// @f4 0x141ddf590
namespace ns_finishLoadedObjecthkpPositionConstraintMotor {
extern uint8_t hkpPositionConstraintMotor_vftable;

void finishLoadedObjecthkpPositionConstraintMotor(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkpPositionConstraintMotor_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkpPositionConstraintMotor

// @f4 0x141ddf5b0
namespace ns_cleanupLoadedObjecthkpPositionConstraintMotor {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkpPositionConstraintMotor(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkpPositionConstraintMotor

// @f4 0x141ddf5c0
namespace ns_getVtablehkpPositionConstraintMotor {
extern unsigned char hkpPositionConstraintMotor_vftable[];

void* getVtablehkpPositionConstraintMotor()
{
    return hkpPositionConstraintMotor_vftable;
}
}   // namespace ns_getVtablehkpPositionConstraintMotor

// @f4 0x141ddf5d0
namespace ns_hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor {
// src: PC_PDB_2019 0x141ddf5d0  hkEnum<hkpConstraintMotor::MotorType,signed char>::hkEnum<hkpConstraintMotor::MotorType,signed char>()
struct hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor
{
    hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor();
};

hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor::hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor()
{
}
}   // namespace ns_hkEnum_hkpConstraintMotor_MotorType_signed_char_ctor

// @f4 0x141ddf5e0
namespace ns_hkpConstraintMotor_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpConstraintMotor_vftable[];

Object* hkpConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = hkpConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpConstraintMotor_ctor

// @f4 0x141ddf5f0
namespace ns_hkpLimitedForceConstraintMotor_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpLimitedForceConstraintMotor_vftable[];

Object* hkpLimitedForceConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = hkpLimitedForceConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpLimitedForceConstraintMotor_ctor

// @f4 0x141ddf600
namespace ns_hkpPositionConstraintMotor_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkpPositionConstraintMotor_vftable[];

Object* hkpPositionConstraintMotor_ctor(Object* apArg1)
{
    apArg1->m0 = hkpPositionConstraintMotor_vftable;
    return apArg1;
}
}   // namespace ns_hkpPositionConstraintMotor_ctor

// @f4 0x141ddf610
namespace ns_hkpConstraintMotor_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpConstraintMotor_dtor

// @f4 0x141ddf620
namespace ns_hkpLimitedForceConstraintMotor_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpLimitedForceConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpLimitedForceConstraintMotor_dtor

// @f4 0x141ddf630
namespace ns_hkpPositionConstraintMotor_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkpPositionConstraintMotor_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkpPositionConstraintMotor_dtor

// @f4 0x141ddf640
namespace ns_hkpPositionConstraintMotor_operator_new_hkpPositionConstraintMotorReflection {
// src: PC_PDB_2019 0x141ddf640  static void* hkpPositionConstraintMotor::operator new(unsigned __int64, void* p)
void* hkpPositionConstraintMotor_operator_new_hkpPositionConstraintMotorReflection(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkpPositionConstraintMotor_operator_new_hkpPositionConstraintMotorReflection

// @f4 0x141ddf650
namespace ns_hkpConstraintMotor_operator_delete {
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

void hkpConstraintMotor_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpConstraintMotor_operator_delete

// @f4 0x141ddf6a0
namespace ns_hkpLimitedForceConstraintMotor_operator_delete {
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

void hkpLimitedForceConstraintMotor_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpLimitedForceConstraintMotor_operator_delete

// @f4 0x141ddf6f0
namespace ns_hkpPositionConstraintMotor_operator_delete {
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

void hkpPositionConstraintMotor_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkpPositionConstraintMotor_operator_delete

// @f4 0x141ddf740
namespace ns_hkpConstraintMotor_scalar_deleting_dtor {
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
}   // namespace ns_hkpConstraintMotor_scalar_deleting_dtor

// @f4 0x141ddf7a0
namespace ns_hkpLimitedForceConstraintMotor_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void pad0() = 0;
    virtual void pad1() = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint32_t m_unk0C;
};

class hkpConstraintMotor : public hkReferencedObject {
public:
    uint64_t m_unk10;
};

class hkpLimitedForceConstraintMotor : public hkpConstraintMotor {
public:
    float m_minForce;
    float m_maxForce;
};

// src: PC_PDB_2019 0x141ddf7a0
void* hkpLimitedForceConstraintMotor_scalar_deleting_dtor(hkpLimitedForceConstraintMotor* self, unsigned int flags) {
    *reinterpret_cast<void**>(self) = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xFFFF) ? static_cast<int>(sizeof(hkpLimitedForceConstraintMotor)) : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hkpLimitedForceConstraintMotor_scalar_deleting_dtor

// @f4 0x141ddf800
namespace ns_hkpPositionConstraintMotor_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkpPositionConstraintMotor_scalar_deleting_dtor

// @f4 0x142af95c0
namespace ns_init_hkpPositionConstraintMotorClass {
extern unsigned char hkpPositionConstraintMotorClass_Members[];
extern unsigned char hkpLimitedForceConstraintMotorClass[];
extern unsigned char hkpPositionConstraintMotorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpPositionConstraintMotorClass()
{
    hkClass_ctor(hkpPositionConstraintMotorClass, "hkpPositionConstraintMotor", hkpLimitedForceConstraintMotorClass, 48, 0, 0, 0, 0, hkpPositionConstraintMotorClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpPositionConstraintMotorClass

// @f4 0x142af9630
namespace ns_init_hkpPositionConstraintMotorTypeInfo {
extern const char* hkpPositionConstraintMotorTypeInfo;
extern const char* hkpPositionConstraintMotorTypeInfo_m_scopedName;
extern void* hkpPositionConstraintMotorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkpPositionConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkpPositionConstraintMotorTypeInfo_m_vtable;
extern unsigned __int64 hkpPositionConstraintMotorTypeInfo_m_size;
void* getVtablehkpPositionConstraintMotor();
void finishLoadedObjecthkpPositionConstraintMotor(void* apObject);
void cleanupLoadedObjecthkpPositionConstraintMotor(void* apObject);

void init_hkpPositionConstraintMotorTypeInfo()
{
	void* pType = getVtablehkpPositionConstraintMotor();
	hkpPositionConstraintMotorTypeInfo = "hkpPositionConstraintMotor";
	hkpPositionConstraintMotorTypeInfo_m_scopedName = "!hkpPositionConstraintMotor";
	hkpPositionConstraintMotorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkpPositionConstraintMotor;
	hkpPositionConstraintMotorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkpPositionConstraintMotor;
	hkpPositionConstraintMotorTypeInfo_m_vtable = pType;
	hkpPositionConstraintMotorTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkpPositionConstraintMotorTypeInfo
