// Functions of Umbra/LineSegmentQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428aed40
namespace ns_Umbra_LineSegmentQuery_getStart {
extern "C" uintptr_t Umbra_LineSegmentQuery_getStart(void* self)
{
    if (self == nullptr)
    {
        return 0;
    }

    uintptr_t addr = reinterpret_cast<uintptr_t>(self) + 7;
    addr &= ~0x7;

    return addr;
}
}   // namespace ns_Umbra_LineSegmentQuery_getStart
