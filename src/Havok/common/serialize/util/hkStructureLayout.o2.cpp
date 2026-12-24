// Functions of Havok/common/serialize/util/hkStructureLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1e70
namespace ns_init_hkStructureLayout_HostLayoutRules {
extern int32_t endianChecker;
extern bool    hkStructureLayout_HostLayoutRules_m_littleEndian;

// Static initialiser: whether the configured mode is 1.
void init_hkStructureLayout_HostLayoutRules()
{
    hkStructureLayout_HostLayoutRules_m_littleEndian = endianChecker == 1;
}
}   // namespace ns_init_hkStructureLayout_HostLayoutRules
