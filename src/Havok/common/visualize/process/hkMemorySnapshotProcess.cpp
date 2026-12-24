// Functions of Havok/common/visualize/process/hkMemorySnapshotProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <cstdint>
#include <windows.h>

// @f4 0x141a8ed10
namespace ns_hkMemorySnapshotProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkMemorySnapshotProcess_ctor(uint64_t, uint64_t);

int64_t hkMemorySnapshotProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x40));
  if (value1 != 0) {
    value1 = hkMemorySnapshotProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkMemorySnapshotProcess_create

// @f4 0x141a8ed70
namespace ns_hkMemorySnapshotProcess_registerProcess {
extern int hkMemorySnapshotProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkMemorySnapshotProcess_create();

void hkMemorySnapshotProcess_registerProcess()
{
    hkMemorySnapshotProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "* Grab Memory Snapshot", hkMemorySnapshotProcess_create);
}
}   // namespace ns_hkMemorySnapshotProcess_registerProcess

// @f4 0x141a8ee80
namespace ns_hkMemorySnapshotProcess_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char hkMemorySnapshotProcess_vftable_hkReferencedObject[];
extern unsigned char hkMemorySnapshotProcess_vftable_hkProcess[];

Object* hkMemorySnapshotProcess_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m18 = 1;
    apArg1->m0 = hkMemorySnapshotProcess_vftable_hkReferencedObject;
    apArg1->m10 = hkMemorySnapshotProcess_vftable_hkProcess;
    return apArg1;
}
}   // namespace ns_hkMemorySnapshotProcess_ctor

// @f4 0x141a8eeb0
namespace ns_hkMemorySnapshotProcess_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkProcess_vftable[];

void* hkMemorySnapshotProcess_dtor(Object* apArg1)
{
    apArg1->m10 = hkProcess_vftable;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkMemorySnapshotProcess_dtor

// @f4 0x141a8eed0
namespace ns_hkMemorySnapshotProcess_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMemorySnapshotProcess_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMemorySnapshotProcess_operator_new

// @f4 0x141a8ef00
namespace ns_hkMemorySnapshotProcess_operator_delete {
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

void hkMemorySnapshotProcess_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkMemorySnapshotProcess_operator_delete

// @f4 0x141a8ef60
namespace ns_hkMemorySnapshotProcess_scalar_deleting_dtor {
extern void* hkProcess_vftable;
extern void* hkBaseObject_vftable;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct Object2
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

struct ThreadData
{
    char pad00[0x58];
    Object2* allocator58;
};

struct Object
{
    void* vtable00;
    uint16_t unk08;
    uint16_t size0a;
    uint32_t unk0c;
    void* vtable10;
};

void* hkMemorySnapshotProcess_scalar_deleting_dtor(Object* object, uint8_t shouldFree)
{
    object->vtable10 = &hkProcess_vftable;
    object->vtable00 = &hkBaseObject_vftable;

    if (shouldFree & 1)
    {
        uint32_t size = 0x40;
        if (object->size0a != 0xffff)
            size = object->size0a;

        ThreadData* tls = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Object2* allocator = tls->allocator58;
        allocator->unk10(object, size);
    }

    return object;
}
}   // namespace ns_hkMemorySnapshotProcess_scalar_deleting_dtor

// @f4 0x141a8efe0
namespace ns_hkMemorySnapshotProcess_getProcessTag {
extern unsigned int hkMemorySnapshotProcess_m_tag;
unsigned int hkMemorySnapshotProcess_getProcessTag()
{
    return hkMemorySnapshotProcess_m_tag;
}
}   // namespace ns_hkMemorySnapshotProcess_getProcessTag
