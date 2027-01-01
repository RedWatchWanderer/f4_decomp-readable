// Functions of gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <cmath>
#include "types/NiParticleSystem.h"

// @f4 0x141c7ed40  gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier.cpp:166
// src: reasoned. Component-wise equality of two points (the engine's NiPoint3 comparison, inlined).
inline bool SamePoint(const NiPoint3& a, const NiPoint3& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

// src: RTTI (.?AVBSPSysRecycleBoundModifier@@); fields from this function, names from the modding community (nif format)
class BSPSysRecycleBoundModifier {
public:
    virtual ~BSPSysRecycleBoundModifier();

    void* unk08;
    void* m_kName_pData;
    void* unk18;
    NiParticleSystem* m_pkTarget;
    void* unk28;
    NiPoint3 BoundOffset;   // 30
    NiPoint3 BoundExtents;   // 3C
};

bool NiPSysModifier_IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysRecycleBoundModifier) and RTTI. Equal when
// the modifier base is equal and the bound offset and extent match.
bool IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* apObject)
{
    bool bequal = NiPSysModifier_IsEqual(modifier, apObject);
    if (bequal) {
        bequal &= SamePoint(apObject->BoundOffset, modifier->BoundOffset);
        bequal &= SamePoint(apObject->BoundExtents, modifier->BoundExtents);
    }
    return bequal;
}

// @f4 0x142af3fb0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier;

void init_ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier = result;
}

// @f4 0x142af3fd0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_BSPSysRecycleBoundModifier;

void init_ISQRT_FACTOR_BSPSysRecycleBoundModifier()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSPSysRecycleBoundModifier = result;
}
