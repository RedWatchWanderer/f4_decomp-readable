// Functions of Havok/common/serialize/copier/hkObjectCopier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1419c8da0
namespace ns_hkObjectCopier_ctor {
extern uint8_t hkObjectCopier_vftable[];

uint64_t * hkObjectCopier_ctor(uint64_t *argument1,uint32_t *argument2,uint32_t *argument3,uint32_t argument4)
{
  uint32_t value1;

  *(uint32_t *)(argument1 + 1) = 0xffff0001;
  *argument1 = reinterpret_cast<uint64_t>(hkObjectCopier_vftable);
  *(uint32_t *)(argument1 + 2) = *argument2;
  value1 = *argument3;
  *(uint32_t *)(argument1 + 3) = argument4;
  *(uint32_t *)((int64_t)argument1 + 0x14) = value1;
  *(bool *)((int64_t)argument1 + 0x1c) =
       *(char *)((int64_t)argument1 + 0x11) != *(char *)((int64_t)argument1 + 0x15);
  return argument1;
}
}   // namespace ns_hkObjectCopier_ctor

// @f4 0x1419c8de0
namespace ns_hkObjectCopier_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkObjectCopier_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkObjectCopier_dtor

// @f4 0x1419c91d0
namespace ns_hkObjectCopier_areMembersCompatible {
uint64_t hkObjectCopier_areMembersCompatible(uint64_t argument1,int64_t argument2,int64_t argument3)
{
  if ((*(char *)(argument2 + 0x18) == *(char *)(argument3 + 0x18)) &&
     ((*(char *)(argument2 + 0x19) == *(char *)(argument3 + 0x19) ||
      (*(char *)(argument2 + 0x18) == '\x18')))) {
    return 1;
  }
  return 0;
}
}   // namespace ns_hkObjectCopier_areMembersCompatible
