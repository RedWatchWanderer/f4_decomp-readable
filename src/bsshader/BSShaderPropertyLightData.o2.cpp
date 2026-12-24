// Functions of bsshader/BSShaderPropertyLightData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>

// @f4 0x1428b0b80
namespace ns_Umbra_QueryState_ctor_caller {
namespace Umbra_QueryState_ctor {
struct BufferContext {
    BufferContext(void* data, uint64_t size, void* context);
};
}

void* Umbra_QueryState_ctor_caller(void* basePtr, uint64_t size, uint64_t unused, void* context)
{
    uintptr_t base = (uintptr_t)basePtr;
    uintptr_t aligned = base ? (base + 7) & ~(uintptr_t)7 : 0;
    uintptr_t dataEnd = (aligned + 0xef) & ~(uintptr_t)0xf;
    uint64_t remaining = base - dataEnd + size;
    return new ((void*)aligned) Umbra_QueryState_ctor::BufferContext((void*)dataEnd, remaining, context);
}
}   // namespace ns_Umbra_QueryState_ctor_caller
