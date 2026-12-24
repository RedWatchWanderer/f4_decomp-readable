// Functions of Havok/common/base/system/stopwatch/hkStopwatch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include "hkMultiMap.h"

// @f4 0x141a772f0
namespace ns_hkStopwatch_getTickCounter {
void hkSystemClock_getTickCounter();

void hkStopwatch_getTickCounter(void)
{
    hkSystemClock_getTickCounter();
    return;
}
}   // namespace ns_hkStopwatch_getTickCounter

// @f4 0x141a77300
namespace ns_hkStopwatch_getTicksPerSecond {
void hkSystemClock_getTicksPerSecond();

void hkStopwatch_getTicksPerSecond(void)
{
    hkSystemClock_getTicksPerSecond();
    return;
}
}   // namespace ns_hkStopwatch_getTicksPerSecond

// @f4 0x141a77310
namespace ns_hkStopwatch_secondsFromTicks {
extern void hkStopwatch_divide64(uint64_t, uint64_t);
extern uint64_t hkSystemClock_getTicksPerSecond(void);

void hkStopwatch_secondsFromTicks(uint64_t argument1)
{
  uint64_t value1;

  value1 = hkSystemClock_getTicksPerSecond();
  hkStopwatch_divide64((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace ns_hkStopwatch_secondsFromTicks

// @f4 0x141a77340
namespace ns_hkStopwatch_divide64 {
float hkStopwatch_divide64(int64_t argument1,int64_t argument2)
{
  return (float)((double)argument1 / (double)argument2);
}
}   // namespace ns_hkStopwatch_divide64
