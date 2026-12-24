// Functions of gamebryo/corelibs/nimain/NiMatrix3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x141b93590
namespace ns_lambda_a1d1594f_operator_call {
extern "C" void NiPoint3_IsOk(float* out);

struct lambda_a1d1594f_operator_call_Struct {
    float* unk00;
    float* unk08;
    float* unk10;
};

extern "C" void lambda_a1d1594f_operator_call(lambda_a1d1594f_operator_call_Struct* self)
{
    float z = *self->unk10;
    float y = *self->unk08;
    float x = *self->unk00;
    float out[3];
    out[0] = x;
    out[1] = y;
    out[2] = z;
    NiPoint3_IsOk(out);
}
}   // namespace ns_lambda_a1d1594f_operator_call
