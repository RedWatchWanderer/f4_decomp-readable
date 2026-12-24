// Functions of gamebryo/corelibs/nimain/BSDynPosData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bc69b0
namespace ns_BSDynPosData_CreateClone {
class BSDynPosData;

BSDynPosData* BSDynPosData_CreateClone(BSDynPosData* self)
{
    return self;
}
}   // namespace ns_BSDynPosData_CreateClone

// @f4 0x142bfe0d0
namespace ns_atexit_BSDynPosData_TagS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDynPosData_TagS;
void BSFixedString_dtor(void *object);

void atexit_BSDynPosData_TagS() { BSFixedString_dtor(&BSDynPosData_TagS); }
}   // namespace ns_atexit_BSDynPosData_TagS
