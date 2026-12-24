// Functions of Havok/common/base/memory/tracker/layoutcalculator/handler/hkTrackerJobQueueLayoutHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141ac5ef0
namespace ns_hkTrackerJobQueueLayoutHandler_getReferences {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);
extern uint64_t hkTrackerTypeTreeCache_newNode(uint64_t, uint64_t);
extern uint64_t hkTrackerLayoutCalculator_getLayout(uint64_t, uint64_t);
extern void hkTrackerLayoutCalculator_getReferencesRecursive(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkTrackerJobQueueLayoutHandler_getReferences(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5,uint64_t argument6)
{
  uint64_t value1;
  uint32_t *value2;
  int value3;
  int64_t value4;
  uint32_t *value5;
  uint64_t *value6;
  int value7;
  int64_t value8;

  value1 = *(uint64_t *)(argument5 + 0x30);
  value4 = hkTrackerLayoutCalculator_getLayout((uint64_t)(argument5), (uint64_t)(argument4));
  value7 = 0;
  if (0 < *(int *)(value4 + 0x20)) {
    value8 = 0;
    do {
      value5 = (uint32_t *)hkTrackerTypeTreeCache_newNode((uint64_t)(value1), (uint64_t)(0x13));
      value6 = (uint64_t *)(*(int64_t *)(value4 + 0x18) + value8);
      value2 = (uint32_t *)*value6;
      *value5 = *value2;
      *(uint64_t *)(value5 + 2) = *(uint64_t *)(value2 + 2);
      *(uint64_t *)(value5 + 4) = *(uint64_t *)(value2 + 4);
      value5[6] = value2[6];
      *(uint64_t *)(value5 + 8) = *(uint64_t *)(value2 + 8);
      *(uint64_t *)(value5 + 10) = *(uint64_t *)(value2 + 10);
      value3 = (int)hkString_strCmp((uint64_t)(value6[2]), (uint64_t)("m_queueSemaphores"));
      if (value3 == 0) {
        value5[6] = 5;
      }
      else {
        value3 = (int)hkString_strCmp((uint64_t)(value6[2]), (uint64_t)("m_jobFuncs"));
        if (value3 == 0) {
          value5[6] = 0xf;
        }
      }
      hkTrackerLayoutCalculator_getReferencesRecursive((uint64_t)(argument5), (uint64_t)(argument2), (uint64_t)((uint64_t)*(uint16_t *)(value6 + 1) + argument3), (uint64_t)(value5), (uint64_t)(argument6));
      value7 = value7 + 1;
      value8 = value8 + 0x20;
    } while (value7 < *(int *)(value4 + 0x20));
  }
  return;
}
}   // namespace ns_hkTrackerJobQueueLayoutHandler_getReferences
