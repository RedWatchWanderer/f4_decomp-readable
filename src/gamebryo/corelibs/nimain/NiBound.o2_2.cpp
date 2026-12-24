// Functions of gamebryo/corelibs/nimain/NiBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x141bb1f80
namespace ns_NiBound_ComputeMinimalBound {
extern "C" void NiBound_Merge(void* self, void* item);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Arg {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
};

extern "C" void NiBound_ComputeMinimalBound(Cls* self, Arg* arg)
{
    void* r8 = *arg->data;
    self->unk00 = *static_cast<uint32_t*>(r8);
    self->unk04 = *(static_cast<uint32_t*>(r8) + 1);
    self->unk08 = *(static_cast<uint32_t*>(r8) + 2);
    self->unk0c = *(static_cast<uint32_t*>(r8) + 3);
    uint32_t bx = 1;
    if (bx < arg->unk12) {
        do {
            void* rdx = arg->data[bx];
            NiBound_Merge(self, rdx);
            uint32_t n = arg->unk12;
            ++bx;
            if (bx >= n) break;
        } while (true);
    }
}
}   // namespace ns_NiBound_ComputeMinimalBound
