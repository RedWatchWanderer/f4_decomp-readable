// Functions of Havok/common/visualize/process/hkDebugDisplayProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1418e9ea0
namespace ns_hkDebugDisplayProcess_ctor {
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_hkDebugDisplay_s_instance;

extern void* hkDebugDisplayProcess_vftable;
extern void* hkDebugDisplayProcess_vftable_2;
extern void* hkDebugDisplayProcess_vftable_3;

void hkDebugDisplayProcess_registerProcess();
void hkDebugDisplay_addDebugDisplayHandler(void* list, void* item);

struct Object
{
    void* vtable0;
    uint32_t unk08;
    uint32_t unk0c;
    void* vtable10;
    uint8_t unk18;
    uint8_t unk19[0x27];
    void* vtable40;
};

Object* hkDebugDisplayProcess_ctor(Object* object)
{
    object->unk08 = 0xffff0001;
    object->unk18 = 1;
    object->vtable0 = &hkDebugDisplayProcess_vftable;
    object->vtable10 = &hkDebugDisplayProcess_vftable_2;
    object->vtable40 = &hkDebugDisplayProcess_vftable_3;

    if (hkDebugDisplayProcess_m_tag == 0)
        hkDebugDisplayProcess_registerProcess();

    hkDebugDisplay_addDebugDisplayHandler(hkSingleton_hkDebugDisplay_s_instance, &object->vtable40);
    return object;
}
}   // namespace ns_hkDebugDisplayProcess_ctor

// @f4 0x1418e9f10
namespace ns_hkDebugDisplayProcess_dtor {
extern uint8_t hkBaseObject_vftable[];
extern uint8_t hkDebugDisplayHandler_vftable[];
extern uint8_t hkProcess_vftable[];
extern uint8_t hkDebugDisplayProcess_vftable[];
extern uint8_t hkDebugDisplayProcess_vftable_2[];
extern uint8_t hkDebugDisplayProcess_vftable_3[];
extern uint64_t hkSingleton_hkDebugDisplay_s_instance;
extern void hkDebugDisplay_removeDebugDisplayHandler(uint64_t, uint64_t);

void hkDebugDisplayProcess_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(hkDebugDisplayProcess_vftable);
  argument1[2] = reinterpret_cast<uint64_t>(hkDebugDisplayProcess_vftable_2);
  argument1[8] = reinterpret_cast<uint64_t>(hkDebugDisplayProcess_vftable_3);
  hkDebugDisplay_removeDebugDisplayHandler((uint64_t)(hkSingleton_hkDebugDisplay_s_instance), (uint64_t)(argument1 + 8));
  argument1[8] = reinterpret_cast<uint64_t>(hkDebugDisplayHandler_vftable);
  argument1[2] = reinterpret_cast<uint64_t>(hkProcess_vftable);
  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkDebugDisplayProcess_dtor

// @f4 0x1418e9f80
namespace ns_hkDebugDisplayProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkDebugDisplayProcess_ctor(uint64_t);

int64_t hkDebugDisplayProcess_create(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 != 0) {
    value1 = hkDebugDisplayProcess_ctor((uint64_t)(value1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkDebugDisplayProcess_create

// @f4 0x1418e9fd0
namespace ns_hkDebugDisplayProcess_registerProcess {
extern int hkDebugDisplayProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
void hkDebugDisplayProcess_create();
int hkProcessFactory_registerProcess(void*, const char*, void (*)());

void hkDebugDisplayProcess_registerProcess()
{
    hkDebugDisplayProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "Debug Display", hkDebugDisplayProcess_create);
}
}   // namespace ns_hkDebugDisplayProcess_registerProcess
