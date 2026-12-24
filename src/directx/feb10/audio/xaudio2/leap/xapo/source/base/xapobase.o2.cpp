// Functions of directx/feb10/audio/xaudio2/leap/xapo/source/base/xapobase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141b00f54
namespace ns_CXAPOBase_GetRegistrationProperties {
struct RegistrationProperties {
    uint8_t unk00[0x42c];
};

struct Object {
    void* unk00;
    const RegistrationProperties* properties;
};

extern "C" void* (*imp_CoTaskMemAlloc)(uint64_t size);
extern "C" void memcpy_2(void* dest, const void* src, uint64_t size);

// src: PC_PDB_2019 0x141b00f54
int32_t CXAPOBase_GetRegistrationProperties(Object* self, RegistrationProperties** result)
{
    RegistrationProperties* copy = (RegistrationProperties*)imp_CoTaskMemAlloc(0x42c);
    int32_t mask = ~(copy != 0 ? -1 : 0);
    int32_t status = mask & (int32_t)0x8007000E;
    if (status >= 0) {
        memcpy_2(copy, self->properties, 0x42c);
        *result = copy;
    }
    return status;
}
}   // namespace ns_CXAPOBase_GetRegistrationProperties

// @f4 0x141b00fe8
namespace ns_NORMANG {
extern "C" float (__stdcall *imp_floorf)(float);

float NORMANG(float angle)
{
    return angle - imp_floorf(angle / 360.0f) * 360.0f;
}
}   // namespace ns_NORMANG

// @f4 0x141b01690
namespace ns_CXAPOParametersBase_dtor {
extern "C" __declspec(dllimport) void __stdcall CoTaskMemFree(void* memory);

struct TaskBuffer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* memory;
};

// CXAPOParametersBase_dtor: frees the COM task memory block and clears the pointer.  src: reasoned name (placeholder kept)
void CXAPOParametersBase_dtor(TaskBuffer* self)
{
    if (self->memory) {
        CoTaskMemFree(self->memory);
        self->memory = 0;
    }
}
}   // namespace ns_CXAPOParametersBase_dtor
