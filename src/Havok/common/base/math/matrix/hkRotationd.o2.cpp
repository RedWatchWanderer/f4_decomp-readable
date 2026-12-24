// Functions of Havok/common/base/math/matrix/hkRotationd in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141a95ff0
namespace ns_hkRotationd_setAxisAngle_hkVector4d_double {
struct __declspec(align(32)) ParamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void hkQuaterniond_setAxisAngle_hkVector4d_double(ParamBuffer* params);
void* hkRotationd_set(void* arg, ParamBuffer* params);

void* hkRotationd_setAxisAngle_hkVector4d_double(void* arg)
{
    ParamBuffer params;
    hkQuaterniond_setAxisAngle_hkVector4d_double(&params);
    return hkRotationd_set(arg, &params);
}
}   // namespace ns_hkRotationd_setAxisAngle_hkVector4d_double
