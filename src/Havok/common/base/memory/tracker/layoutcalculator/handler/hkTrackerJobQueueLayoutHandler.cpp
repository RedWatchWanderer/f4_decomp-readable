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

// @f4 0x141ac6030
namespace ns_hkTrackerJobQueueLayoutHandler_getSize {
// src: PC_PDB_2019 0x141ac6030

class hkTrackerTypeTreeNode;
class hkTrackerLayoutCalculator;

class hkTrackerJobQueueLayoutHandler
{
public:
    virtual unsigned __int64 getSize(hkTrackerTypeTreeNode const* type, hkTrackerLayoutCalculator* calculator);
};

unsigned __int64 hkTrackerJobQueueLayoutHandler::getSize(hkTrackerTypeTreeNode const* type, hkTrackerLayoutCalculator* calculator)
{
    return 0x350;
}
}   // namespace ns_hkTrackerJobQueueLayoutHandler_getSize

// @f4 0x141ac6040
namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_getReferences {
extern uint64_t hkString_strCmp(uint64_t, uint64_t);
extern uint64_t hkTrackerTypeTreeCache_newNode(uint64_t, uint64_t);
extern uint64_t hkTrackerLayoutCalculator_getLayout(uint64_t, uint64_t);
extern void hkTrackerLayoutCalculator_getReferencesRecursive(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkTrackerJobQueueDynamicDataLayoutHandler_getReferences(uint64_t argument1,uint64_t argument2,int64_t argument3,uint64_t argument4, int64_t argument5,uint64_t argument6)
{
  uint64_t value1;
  int64_t value2;
  uint32_t *value3;
  int value4;
  int64_t value5;
  uint32_t *value6;
  int64_t value7;
  int value8;

  value1 = *(uint64_t *)(argument5 + 0x30);
  value5 = hkTrackerLayoutCalculator_getLayout((uint64_t)(argument5), (uint64_t)(argument4));
  value8 = 0;
  if (0 < *(int *)(value5 + 0x20)) {
    value7 = 0;
    do {
      value6 = (uint32_t *)hkTrackerTypeTreeCache_newNode((uint64_t)(value1), (uint64_t)(0x13));
      value2 = *(int64_t *)(value5 + 0x18);
      value3 = *(uint32_t **)(value2 + value7);
      *value6 = *value3;
      *(uint64_t *)(value6 + 2) = *(uint64_t *)(value3 + 2);
      *(uint64_t *)(value6 + 4) = *(uint64_t *)(value3 + 4);
      value6[6] = value3[6];
      *(uint64_t *)(value6 + 8) = *(uint64_t *)(value3 + 8);
      *(uint64_t *)(value6 + 10) = *(uint64_t *)(value3 + 10);
      value4 = (int)hkString_strCmp((uint64_t)(*(uint64_t *)(value2 + 0x10 + value7)), (uint64_t)("m_jobQueue"));
      if (value4 == 0) {
        value6[6] = 0x14;
      }
      hkTrackerLayoutCalculator_getReferencesRecursive((uint64_t)(argument5), (uint64_t)(argument2), (uint64_t)((uint64_t)*(uint16_t *)(value2 + 8 + value7) + argument3), (uint64_t)(value6), (uint64_t)(argument6));
      value8 = value8 + 1;
      value7 = value7 + 0x20;
    } while (value8 < *(int *)(value5 + 0x20));
  }
  return;
}
}   // namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_getReferences

// @f4 0x141ac6160
namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_getSize {
// hkTrackerJobQueueDynamicDataLayoutHandler::getSize - reports the fixed layout size.
unsigned __int64 hkTrackerJobQueueDynamicDataLayoutHandler_getSize()
{
    return 0x220;
}
}   // namespace ns_hkTrackerJobQueueDynamicDataLayoutHandler_getSize

// @f4 0x141ac6170
namespace ns_hkTrackerTypeTreeNode_operator_assign {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
    void* m10; // +0x10
    int m18; // +0x18
    uint8_t pad1c[0x4];
    void* m20; // +0x20
    void* m28; // +0x28
};


Object2* hkTrackerTypeTreeNode_operator_assign(Object2* apArg1, Object* apArg2)
{
    apArg1->m0 = apArg2->m0;
    apArg1->m8 = apArg2->m8;
    apArg1->m10 = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    apArg1->m20 = apArg2->m20;
    apArg1->m28 = apArg2->m28;
    return apArg1;
}
}   // namespace ns_hkTrackerTypeTreeNode_operator_assign
