// Functions of gamebryo/corelibs/niparticle/NiPSysBoxEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include <cmath>
#include "types/NiPSysBoxEmitter.h"

// @f4 0x141c6cc00  gamebryo/corelibs/niparticle/NiPSysBoxEmitter.cpp:116
// NiPSysBoxEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysBoxEmitter fields are the same.


bool NiPSysVolumeEmitter_IsEqual(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other);

bool NiPSysBoxEmitter_IsEqual(NiPSysBoxEmitter* self, NiPSysBoxEmitter* pkObject)
{
	return NiPSysVolumeEmitter_IsEqual(self, pkObject) && self->m_fEmitterWidth == pkObject->m_fEmitterWidth && self->m_fEmitterHeight == pkObject->m_fEmitterHeight && self->m_fEmitterDepth == pkObject->m_fEmitterDepth;
}

// @f4 0x142af3080  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter = result;
}

// @f4 0x142af30a0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiPSysBoxEmitter;

void init_ISQRT_FACTOR_NiPSysBoxEmitter()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysBoxEmitter = result;
}
