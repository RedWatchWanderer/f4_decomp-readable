// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterStateManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141720fd0
namespace ns_hknpCharacterStateManager_ctor {
extern unsigned char hknpCharacterStateManager_vftable[];

uint64_t hknpCharacterStateManager_ctor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(hknpCharacterStateManager_vftable);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff0001u;
    __stosq(reinterpret_cast<unsigned __int64*>(arg1 + 0x10), static_cast<unsigned __int64>(static_cast<uint64_t>(0)), static_cast<uint64_t>(11));
    return arg1;
}
}   // namespace ns_hknpCharacterStateManager_ctor
