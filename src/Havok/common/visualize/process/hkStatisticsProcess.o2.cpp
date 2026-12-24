// Functions of Havok/common/visualize/process/hkStatisticsProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141a8f8a0
namespace ns_hkStatisticsProcess_create {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern uint64_t hkStatisticsProcess_ctor(uint64_t, uint64_t);

int64_t hkStatisticsProcess_create(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x70));
  if (value1 != 0) {
    value1 = hkStatisticsProcess_ctor((uint64_t)(value1), (uint64_t)(argument1));
    if (value1 != 0) {
      return value1 + 0x10;
    }
  }
  return 0;
}
}   // namespace ns_hkStatisticsProcess_create

// @f4 0x141a8f900
namespace ns_hkStatisticsProcess_registerProcess {
extern int hkStatisticsProcess_m_tag;
extern void* hkSingleton_hkProcessFactory_s_instance;
int hkProcessFactory_registerProcess(void*, const char*, void (*)());
void hkStatisticsProcess_create();

void hkStatisticsProcess_registerProcess()
{
    hkStatisticsProcess_m_tag = hkProcessFactory_registerProcess(hkSingleton_hkProcessFactory_s_instance, "Statistics", hkStatisticsProcess_create);
}
}   // namespace ns_hkStatisticsProcess_registerProcess
