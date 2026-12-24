// Functions of Havok/common/visualize/process/hkInspectProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141a8dab0
namespace ns_hkInspectProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkInspectProcess_ctor(uint64_t, uint64_t);

int64_t hkInspectProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x60));
  if (value1 != 0) {
    value1 = hkInspectProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkInspectProcess_create

// @f4 0x141a8db10
namespace ns_hkInspectProcess_registerProcess {
extern int hkInspectProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkInspectProcess_create();

void hkInspectProcess_registerProcess()
{
    hkInspectProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "ObjectInspection", hkInspectProcess_create);
}
}   // namespace ns_hkInspectProcess_registerProcess

// @f4 0x141a8db40
namespace ns_hkInspectProcess_getConsumableCommands {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

extern unsigned char inspectProcess_cmds[];

void* hkInspectProcess_getConsumableCommands(void* apArg1, Object* apArg2, Object2* apArg3)
{
    apArg2->m0 = inspectProcess_cmds;
    apArg3->m0 = 5;
    return inspectProcess_cmds;
}
}   // namespace ns_hkInspectProcess_getConsumableCommands

// @f4 0x141a8dfb0
namespace ns_hkInspectProcess_step {
struct Builder {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Object* entries;
    uint32_t count;
    uint32_t unk3c;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    Source source;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

void hkMapBase_clear_hkMap(Builder* builder);
void hkMapBase_clearAndDeallocate_hkMap(Builder* builder, const char* text);
void hkMapBase_dtor_hkMap(Builder* builder);
void hkInspectProcess_writeObject(Owner* owner, uint64_t first, uint64_t second, uint32_t flags, Builder* builder);

void hkInspectProcess_step(Source* source)
{
    Builder builder = { 0, 0, 0xffffffff };

    for (int32_t i = 0; i < (int32_t)source->count; ++i) {
        hkMapBase_clear_hkMap(&builder);
        const Object& entry = source->entries[i];
        hkInspectProcess_writeObject((Owner*)((char*)source - 0x10), entry.unk00, entry.unk08, 0, &builder);
    }

    hkMapBase_clearAndDeallocate_hkMap(&builder, reinterpret_cast<char*>(&hkContainerHeapAllocator_s_alloc));
    hkMapBase_dtor_hkMap(&builder);
}
}   // namespace ns_hkInspectProcess_step
