// Functions of gamebryo/corelibs/nianimation/NiInterpScalar in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141c56c80
namespace ns_NiInterpScalar_Linear {
float NiInterpScalar_Linear(float afArg0, float afArg1, float afArg2)
{

	return ((1.0f - afArg0) * afArg1) + (afArg0 * afArg2);
}
}   // namespace ns_NiInterpScalar_Linear

// @f4 0x141c56cb0
namespace ns_NiInterpScalar_Bezier {
float NiInterpScalar_Bezier(float arg1, float arg2, float arg3, float arg4, float arg5)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((arg3 + arg5) - ((arg4 - arg2) * value631)) * arg1) + (((arg4 - arg2) * value491) - ((arg3 * value331) + arg5))) * arg1) + arg3) * arg1) + arg2);
}
}   // namespace ns_NiInterpScalar_Bezier

// @f4 0x141c56d30
namespace ns_NiInterpScalar_TCB {
float NiInterpScalar_TCB(float arg1, float arg2, float arg3, float arg4, float arg5)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((arg3 + arg5) - ((arg4 - arg2) * value631)) * arg1) + (((arg4 - arg2) * value491) - ((arg3 * value331) + arg5))) * arg1) + arg3) * arg1) + arg2);
}
}   // namespace ns_NiInterpScalar_TCB
