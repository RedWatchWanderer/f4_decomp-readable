// Functions of Havok/behavior/custom/modifier/bsdirectat/BSDirectAtModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142007930
namespace ns_HasHeadingLimits {
struct Result {
    bool value;
};

struct Source {
    uint8_t unk00[0x64];
    float angleA;
    float angleB;
};

extern float real_43340000;

Result* HasHeadingLimits_BSDirectAtModifier(Result* result, Source* source)
{
    float limit = real_43340000;
    if (limit > source->angleA || limit > source->angleB)
        result->value = true;
    else
        result->value = false;
    return result;
}
}   // namespace ns_HasHeadingLimits

// @f4 0x142007c40
namespace ns_GetSourceBoneTargetOffsets {
class hkbModifier
{
public:
    virtual ~hkbModifier();
    uint64_t m_unk08;   // meaning unknown
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    hkBool m_enable;    // 0x50
};

class BSDirectAtModifier : public hkbModifier
{
public:
    hkBool m_directAtOn;                  // 0x58
    int8_t m_target;                      // 0x59
    int8_t m_context;                     // 0x5A
    int16_t m_sourceBoneIndex;            // 0x5C
    hkBool m_offsetsCharacterRelative;    // 0x5E
    int16_t m_startBoneIndex;             // 0x60
    int16_t m_endBoneIndex;               // 0x62
    float m_limitHeadingDegreesCCW;   // 0x64
    float m_limitHeadingDegreesCW;    // 0x68
    float m_limitPitchDegreesUp;      // 0x6C
    float m_limitPitchDegreesDown;    // 0x70
};

namespace BSCustomUtils
{
    float ComputeYawOffsetBetweenVectors(const hkVector4f& arVector1, const hkVector4f& arVector2);
    float ComputePitchOffsetBetweenVectors(const hkVector4f& arVector1, const hkVector4f& arVector2);
}

// `anonymous namespace'::HasHeadingLimits
hkBool HasHeadingLimits_BSDirectAtModifier(const BSDirectAtModifier& arMod);

namespace
{
    // src: PC_PDB_2019 0x142007c40
    void GetSourceBoneTargetOffsets(const BSDirectAtModifier& arMod, hkBool aDirectAt, const hkVector4f& arTargetLocation,
                                    const hkVector4f& arSourceLocation, const hkVector4f& arSourceDir, float& arYawOffset,
                                    float& arPitchOffset)
    {
        if (aDirectAt)
        {
            const float fDegToRad = 0.017453292f;
            hkVector4f vecSourceToTarget;
            vecSourceToTarget.setSub(arTargetLocation, arSourceLocation);
            vecSourceToTarget.normalize<3>();

            arYawOffset = -BSCustomUtils::ComputeYawOffsetBetweenVectors(arSourceDir, vecSourceToTarget);
            arPitchOffset = BSCustomUtils::ComputePitchOffsetBetweenVectors(arSourceDir, vecSourceToTarget);

            const float fPitchUp = arMod.m_limitPitchDegreesUp * fDegToRad;
            const float fPitchDown = arMod.m_limitPitchDegreesDown * fDegToRad;
            if (HasHeadingLimits_BSDirectAtModifier(arMod))
            {
                arYawOffset = hkMath::clamp(arYawOffset, -(arMod.m_limitHeadingDegreesCW * fDegToRad),
                                            arMod.m_limitHeadingDegreesCCW * fDegToRad);
            }
            arPitchOffset = hkMath::clamp(arPitchOffset, -fPitchDown, fPitchUp);
        }
        else
        {
            arYawOffset = 0.0f;
            arPitchOffset = 0.0f;
        }
    }
}
}   // namespace ns_GetSourceBoneTargetOffsets

// @f4 0x142007f50
namespace ns_UnwrapForNoYawLimit {
class hkBool {
public:
    char m_bool;
};

class BSDirectAtModifier {
public:
    char pad00[0xc4];
    float m_headingOffset;
};

namespace BSCustomUtils {
    void Wrap(float& value, float minVal, float maxVal);
}

namespace {
// src: PC_PDB_2019 0x142007f50
void UnwrapForNoYawLimit(BSDirectAtModifier& arMod, hkBool aWasWrapped) {
    if (aWasWrapped.m_bool) {
        BSCustomUtils::Wrap(arMod.m_headingOffset, -3.1415927f, 3.1415927f);
    }
}
}
}   // namespace ns_UnwrapForNoYawLimit

// @f4 0x142007f80
namespace ns_ApplySourceWSCounterAct {

float BSCustomUtils_ComputeYawOffsetBetweenVectors(void* self, void* arg);
float BSCustomUtils_ComputePitchOffsetBetweenVectors(void* self, void* arg);
float GetClampedSourceWSCounterActAngle(float a, float b);

struct Object {
    uint8_t unk00[0x9c];
    bool flag9c;
    uint8_t unk9d[0x23];
    bool flagC0;
    float valueC4;
    float valueC8;
    uint8_t unkCC[0x74];
    uint8_t data140[0x10];
};

void ApplySourceWSCounterAct(Object* self, bool enabled, void* arg, float delta, float delta2)
{
    if (!enabled)
        return;
    if (!self->flag9c)
        return;
    if (self->flagC0)
        return;

    float a = BSCustomUtils_ComputeYawOffsetBetweenVectors(self->data140, arg);
    float negA = a;
    negA = -negA;
    float b = BSCustomUtils_ComputePitchOffsetBetweenVectors(self->data140, arg);

    float v1 = self->valueC4;
    float r1 = GetClampedSourceWSCounterActAngle(negA, v1 - delta);
    self->valueC4 = v1 - r1;

    float v2 = self->valueC8;
    float r2 = GetClampedSourceWSCounterActAngle(b, v2 - delta2);
    self->valueC8 = v2 - r2;
}
}   // namespace ns_ApplySourceWSCounterAct
