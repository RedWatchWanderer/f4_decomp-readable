// Functions of Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee900
namespace ns_finishLoadedObjecthkbParticleSystemEventPayload {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbParticleSystemEventPayload_vftable;

void finishLoadedObjecthkbParticleSystemEventPayload(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbParticleSystemEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbParticleSystemEventPayload

// @f4 0x141dee920
namespace ns_cleanupLoadedObjecthkbParticleSystemEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbParticleSystemEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbParticleSystemEventPayload

// @f4 0x141dee930
namespace ns_getVtablehkbParticleSystemEventPayload {
extern unsigned char hkbParticleSystemEventPayload_vftable[];

void* getVtablehkbParticleSystemEventPayload()
{
    return hkbParticleSystemEventPayload_vftable;
}
}   // namespace ns_getVtablehkbParticleSystemEventPayload

// @f4 0x141dee940
namespace ns_hkEnum_hkbParticleSystemEventPayload_SystemType_unsigned_char_ctor {
struct Obj
{
    void* hkEnum_hkbParticleSystemEventPayload_SystemType_unsigned_char_ctor();
};

void* Obj::hkEnum_hkbParticleSystemEventPayload_SystemType_unsigned_char_ctor()
{
    return this;
}
}   // namespace ns_hkEnum_hkbParticleSystemEventPayload_SystemType_unsigned_char_ctor

// @f4 0x141dee950
namespace ns_hkbParticleSystemEventPayload_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbParticleSystemEventPayload_vftable[];

Object* hkbParticleSystemEventPayload_ctor(Object* apArg1)
{
    apArg1->m0 = hkbParticleSystemEventPayload_vftable;
    return apArg1;
}
}   // namespace ns_hkbParticleSystemEventPayload_ctor

// @f4 0x141dee960
namespace ns_hkbParticleSystemEventPayload_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbParticleSystemEventPayload_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbParticleSystemEventPayload_dtor

// @f4 0x141dee970
namespace ns_hkbParticleSystemEventPayload_operator_new {
// src: PC_PDB_2019 0x141dee970
class hkbParticleSystemEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbParticleSystemEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbParticleSystemEventPayload_operator_new

// @f4 0x141dee980
namespace ns_hkbParticleSystemEventPayload_operator_delete {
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

void hkbParticleSystemEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbParticleSystemEventPayload_operator_delete

// @f4 0x141dee9d0
namespace ns_hkbParticleSystemEventPayload_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbParticleSystemEventPayload_scalar_deleting_dtor

// @f4 0x142b04ce0
namespace ns_init_hkbParticleSystemEventPayloadClass {
extern unsigned char hkbParticleSystemEventPayloadEnums[];
extern unsigned char hkbParticleSystemEventPayload_Default[];
extern unsigned char hkbParticleSystemEventPayloadClass_Members[];
extern unsigned char hkbEventPayloadClass[];
extern unsigned char hkbParticleSystemEventPayloadClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbParticleSystemEventPayloadClass()
{
    hkClass_ctor(hkbParticleSystemEventPayloadClass, "hkbParticleSystemEventPayload", hkbEventPayloadClass, 80, 0, 0, hkbParticleSystemEventPayloadEnums, 1, hkbParticleSystemEventPayloadClass_Members, 6, hkbParticleSystemEventPayload_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbParticleSystemEventPayloadClass

// @f4 0x142b04d60
namespace ns_init_hkbParticleSystemEventPayloadClass_Members {
extern void* hkbParticleSystemEventPayloadSystemTypeEnum;
extern void* hkbParticleSystemEventPayloadClass_Members_0_m_enum;

void* init_hkbParticleSystemEventPayloadClass_Members()
{
    hkbParticleSystemEventPayloadClass_Members_0_m_enum = hkbParticleSystemEventPayloadSystemTypeEnum;
    return hkbParticleSystemEventPayloadSystemTypeEnum;
}
}   // namespace ns_init_hkbParticleSystemEventPayloadClass_Members

// @f4 0x142b04d70
namespace ns_init_hkbParticleSystemEventPayloadTypeInfo {
extern const void* hkbParticleSystemEventPayloadTypeInfo;
extern const void* hkbParticleSystemEventPayloadTypeInfo_m_scopedName;
extern void (*hkbParticleSystemEventPayloadTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbParticleSystemEventPayloadTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbParticleSystemEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbParticleSystemEventPayloadTypeInfo_m_size;
extern char str_hkbParticleSystemEventPayload[];
extern char str_hkbParticleSystemEventPayload_2[];
void* getVtablehkbParticleSystemEventPayload();
void finishLoadedObjecthkbParticleSystemEventPayload();
void cleanupLoadedObjecthkbParticleSystemEventPayload();

void init_hkbParticleSystemEventPayloadTypeInfo()
{
	void* pResult = getVtablehkbParticleSystemEventPayload();
	hkbParticleSystemEventPayloadTypeInfo = str_hkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_scopedName = str_hkbParticleSystemEventPayload_2;
	hkbParticleSystemEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_vtable = pResult;
	hkbParticleSystemEventPayloadTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbParticleSystemEventPayloadTypeInfo
