// Functions of gamebryo/corelibs/nimain/NiMath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x141ba88a0
namespace ns_CreateSinTable {
// src: PC_PDB_2019
extern const float NI_TWO_PI_NiMath;

// src: reasoned name, number of samples in one full turn.
enum { SinTableSize = 512 };
extern float s_fSinTableA_2[SinTableSize];
extern float s_fCosTableA_2[SinTableSize];

// src: PC_PDB_2019 0x141ba88a0
void CreateSinTable()
{
    const float angleStep = NI_TWO_PI_NiMath / SinTableSize;
    float angle = 0.0f;

    for (unsigned int sample = 0; sample < SinTableSize; ++sample)
    {
        s_fSinTableA_2[sample] = sinf(angle);
        s_fCosTableA_2[sample] = cosf(angle);
        angle += angleStep;
    }
}
}   // namespace ns_CreateSinTable
