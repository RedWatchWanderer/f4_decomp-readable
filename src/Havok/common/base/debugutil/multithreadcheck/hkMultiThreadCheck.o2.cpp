// Functions of Havok/common/base/debugutil/multithreadcheck/hkMultiThreadCheck in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14175afd0
namespace ns_hkMultiThreadCheck_disableChecks {
struct FlagsObject
{
    uint64_t unk00;
    uint16_t flags;
};

void hkMultiThreadCheck_disableChecks(FlagsObject* object)
{
    object->flags |= 0x8000;
}
}   // namespace ns_hkMultiThreadCheck_disableChecks

// @f4 0x14175afe0
namespace ns_hkMultiThreadCheck_enableChecks {
extern uint64_t hkMultiThreadCheck_m_criticalSection;

void hkMultiThreadCheck_enableChecks(uint32_t *argument1)
{
  if (((*(uint16_t *)(argument1 + 2) & 0x8000) != 0) || (hkMultiThreadCheck_m_criticalSection == 0)) {
    *argument1 = 0xfffffff1;
    *(uint16_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_hkMultiThreadCheck_enableChecks

// @f4 0x142ae1a20
namespace ns_init_hkMultiThreadCheck_s_stackTracer {
struct GlobalObject;
extern GlobalObject hkMultiThreadCheck_s_stackTracer;
void hkStackTracer_ctor(GlobalObject* object);
void atexit_hkMultiThreadCheck_s_stackTracer();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_hkMultiThreadCheck_s_stackTracer()
{
    hkStackTracer_ctor(&hkMultiThreadCheck_s_stackTracer);
    return atexit_atonexit(atexit_hkMultiThreadCheck_s_stackTracer);
}
}   // namespace ns_init_hkMultiThreadCheck_s_stackTracer
