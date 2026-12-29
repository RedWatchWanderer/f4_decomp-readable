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
float NiInterpScalar_Bezier(float fTime, float fP, float fDP, float fQ, float fDQ)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((fDP + fDQ) - ((fQ - fP) * value631)) * fTime) + (((fQ - fP) * value491) - ((fDP * value331) + fDQ))) * fTime) + fDP) * fTime) + fP);
}
}   // namespace ns_NiInterpScalar_Bezier

// @f4 0x141c56d30
namespace ns_NiInterpScalar_TCB {
float NiInterpScalar_TCB(float fTime, float fP, float fPDD, float fQ, float fQDS)
{
    const float value331 = 2.0f;
    const float value491 = 3.0f;
    const float value631 = 2.0f;
    return ((((((((fPDD + fQDS) - ((fQ - fP) * value631)) * fTime) + (((fQ - fP) * value491) - ((fPDD * value331) + fQDS))) * fTime) + fPDD) * fTime) + fP);
}
}   // namespace ns_NiInterpScalar_TCB
