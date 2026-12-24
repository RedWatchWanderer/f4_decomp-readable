// Functions of Havok/behavior/utilities/classes/reflections/hkbCameraShakeEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedcb0
namespace ns_finishLoadedObjecthkbCameraShakeEventPayload {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbCameraShakeEventPayload_vftable;

void finishLoadedObjecthkbCameraShakeEventPayload(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbCameraShakeEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbCameraShakeEventPayload

// @f4 0x141dedcd0
namespace ns_cleanupLoadedObjecthkbCameraShakeEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCameraShakeEventPayload(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCameraShakeEventPayload

// @f4 0x141dedce0
namespace ns_getVtablehkbCameraShakeEventPayload {
extern unsigned char hkbCameraShakeEventPayload_vftable[];

void* getVtablehkbCameraShakeEventPayload()
{
    return hkbCameraShakeEventPayload_vftable;
}
}   // namespace ns_getVtablehkbCameraShakeEventPayload

// @f4 0x141dedcf0
namespace ns_hkbCameraShakeEventPayload_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCameraShakeEventPayload_vftable[];

Object* hkbCameraShakeEventPayload_ctor(Object* apArg1)
{
    apArg1->m0 = hkbCameraShakeEventPayload_vftable;
    return apArg1;
}
}   // namespace ns_hkbCameraShakeEventPayload_ctor

// @f4 0x141dedd00
namespace ns_hkbCameraShakeEventPayload_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbCameraShakeEventPayload_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbCameraShakeEventPayload_dtor

// @f4 0x141dedd10
namespace ns_hkbCameraShakeEventPayload_operator_new {
// src: PC_PDB_2019 0x141dedd10
class hkbCameraShakeEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbCameraShakeEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkbCameraShakeEventPayload_operator_new

// @f4 0x141dedd20
namespace ns_hkbCameraShakeEventPayload_operator_delete {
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

void hkbCameraShakeEventPayload_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCameraShakeEventPayload_operator_delete

// @f4 0x141dedd70
namespace ns_hkbCameraShakeEventPayload_scalar_deleting_dtor {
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
}   // namespace ns_hkbCameraShakeEventPayload_scalar_deleting_dtor

// @f4 0x142b03c70
namespace ns_init_hkbCameraShakeEventPayloadClass {
extern char hkbCameraShakeEventPayloadClass;
extern char hkbEventPayloadClass;
extern char hkbCameraShakeEventPayloadClass_Members;
extern char hkbCameraShakeEventPayload_Default;

extern void hkClass_ctor(char*, const char*, char*, int,
                           void*, int, void*, int, void*, int,
                           void*, void*, int, int);

void init_hkbCameraShakeEventPayloadClass()
{
    hkClass_ctor(&hkbCameraShakeEventPayloadClass, "hkbCameraShakeEventPayload", &hkbEventPayloadClass, 0x18,
                  0, 0, 0, 0,
                  &hkbCameraShakeEventPayloadClass_Members, 2,
                  &hkbCameraShakeEventPayload_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbCameraShakeEventPayloadClass

// @f4 0x142b03ce0
namespace ns_init_hkbCameraShakeEventPayloadTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbCameraShakeEventPayloadTypeInfo;
void finishLoadedObjecthkbCameraShakeEventPayload(void* object, int finishing);
void cleanupLoadedObjecthkbCameraShakeEventPayload(void* object);
const void* getVtablehkbCameraShakeEventPayload();

void init_hkbCameraShakeEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbCameraShakeEventPayload();
    hkbCameraShakeEventPayloadTypeInfo.name = "hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo.scopedName = "!hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo.finish = finishLoadedObjecthkbCameraShakeEventPayload;
    hkbCameraShakeEventPayloadTypeInfo.cleanup = cleanupLoadedObjecthkbCameraShakeEventPayload;
    hkbCameraShakeEventPayloadTypeInfo.vtable = payloadVtable;
    hkbCameraShakeEventPayloadTypeInfo.objectSize = 0x18;
}
}   // namespace ns_init_hkbCameraShakeEventPayloadTypeInfo
