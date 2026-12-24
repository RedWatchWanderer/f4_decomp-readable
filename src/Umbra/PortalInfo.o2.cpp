// Functions of Umbra/PortalInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1428a80a0
namespace ns_Umbra_PortalInfo_ctor {
void Umbra_PortalInfo_operator_assign(void* apThis);

void* Umbra_PortalInfo_ctor(void* apThis)
{
	Umbra_PortalInfo_operator_assign(apThis);
	return apThis;
}
}   // namespace ns_Umbra_PortalInfo_ctor

// @f4 0x1428a9210
namespace ns_Umbra_PortalInfo_operator_assign {
static inline void* Align8(const void* p)
{
    if (!p)
        return 0;
    return (void*)(((uintptr_t)p + 7) & ~(uintptr_t)7);
}

void* Umbra_PortalInfo_operator_assign(void* dst, const void* src)
{
    memcpy(Align8(dst), Align8(src), 0x98);
    return dst;
}
}   // namespace ns_Umbra_PortalInfo_operator_assign
