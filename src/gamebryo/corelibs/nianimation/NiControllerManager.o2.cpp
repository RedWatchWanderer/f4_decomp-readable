// Functions of gamebryo/corelibs/nianimation/NiControllerManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x141c10d40
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NiBlendAccumTransformInterpolator_ClearAccumulatedTransform {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

struct NiQuaternion {
    float components[4];
};

extern "C" const NiPoint3 NiQuatTransform_INVALID_TRANSLATE;
extern "C" const NiQuaternion NiQuatTransform_INVALID_ROTATE;
extern "C" const NiPoint3 NiPoint3_ZERO_2;
extern "C" const NiQuaternion NiQuaternion_IDENTITY;
extern "C" const float NiQuatTransform_INVALID_SCALE;

class NiQuatTransform {
public:
    NiQuatTransform() : translation(NiQuatTransform_INVALID_TRANSLATE), rotation(NiQuatTransform_INVALID_ROTATE), scale(NiQuatTransform_INVALID_SCALE) {}

    NiPoint3 translation;
    NiQuaternion rotation;
    float scale;
};

class NiBlendInterpolator {
protected:
    unsigned char interpolatorState[0x1a];
    unsigned char m_ucInterpCount;
    unsigned char interpolatorData[0x2d];
};

class NiBlendAccumTransformInterpolator : public NiBlendInterpolator {
public:
    void ClearAccumulatedTransform();

private:
    struct AccumArrayItem;
    NiQuatTransform m_kAccumulatedTransformValue;
    AccumArrayItem* m_pkAccumArray;
    bool m_bReset;
};

static_assert(sizeof(NiBlendAccumTransformInterpolator) == 120, "accumulation layout");

// src: PC_PDB_2019 0x141c10d40
void NiBlendAccumTransformInterpolator::ClearAccumulatedTransform()
{
    if (m_ucInterpCount == 1) {
        NiQuatTransform invalidPose;
        m_kAccumulatedTransformValue = invalidPose;
    } else {
        NiQuatTransform& pose = m_kAccumulatedTransformValue;
        pose.translation = NiPoint3_ZERO_2;
        for (unsigned int index = 0; index < 4; ++index)
            memcpy(&pose.rotation.components[index], &NiQuaternion_IDENTITY.components[index], sizeof(float));
        pose.scale = 1.0f;
    }
    m_bReset = true;
}
}   // namespace ns_NiBlendAccumTransformInterpolator_ClearAccumulatedTransform
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
