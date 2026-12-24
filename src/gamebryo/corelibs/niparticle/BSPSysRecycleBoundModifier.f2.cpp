// Functions of gamebryo/corelibs/niparticle/BSPSysRecycleBoundModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include <cmath>

// @f4 0x141c7ed40
namespace ns_BSPSysRecycleBoundModifier_IsEqual {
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
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiPoint3 boundOffset;   // 30
    NiPoint3 boundExtent;   // 3C
};

bool NiPSysModifier_IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other);  // NiPSysModifier::IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by BSPSysRecycleBoundModifier) and RTTI. Equal when
// the modifier base is equal and the bound offset and extent match.
bool IsEqual(BSPSysRecycleBoundModifier* modifier, BSPSysRecycleBoundModifier* other)
{
    bool equal = NiPSysModifier_IsEqual(modifier, other);
    if (equal) {
        equal &= SamePoint(other->boundOffset, modifier->boundOffset);
        equal &= SamePoint(other->boundExtent, modifier->boundExtent);
    }
    return equal;
}
}   // namespace ns_BSPSysRecycleBoundModifier_IsEqual

// @f4 0x142af3fb0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier;

void init_ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_BSPSysRecycleBoundModifier

// @f4 0x142af3fd0
namespace ns_init_ISQRT_FACTOR_BSPSysRecycleBoundModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSPSysRecycleBoundModifier;

void init_ISQRT_FACTOR_BSPSysRecycleBoundModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSPSysRecycleBoundModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_BSPSysRecycleBoundModifier
