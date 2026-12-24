// Functions of game/ai/EyeTracking in the original source (src: PDB 1.10.155).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFaceGenAnimationData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSSpinLock.h"
#include "NiPointer.h"
#include <math.h>
#include "NiMatrix3.h"
#include "NiPoint2.h"
#include "Setting.h"

// @f4 0x1409c0410
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_EyeTrackingService_UpdateEyeTracking {
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern float fSinEyeLeftRightMaximumAngle, fSinEyeUpMaximumAngle, fSinEyeDownMaximumAngle;
extern SettingT<GameSettingCollection> fEyeProjectionMult;
namespace {
// @f4-second-body 0x1409be800
void CalculateTargetTexCoordOffsets(const NiPoint3* apNormalizedRelativeToEye,
                                    const NiMatrix3** apEyeParentWorldMatrices, unsigned uiNumToCompute,
                                    NiPoint2* apTexCoords) {
    const unsigned count = uiNumToCompute;
    for (unsigned i = 0; i < count; ++i) {
        const NiMatrix3& parent = *apEyeParentWorldMatrices[i];
        const NiPoint3 up = NiPoint3(parent.m_pEntry[2].v.x, parent.m_pEntry[2].v.y, parent.m_pEntry[2].v.z);
        const float upDot = (apNormalizedRelativeToEye[i] * up);
        const NiPoint3 upOffset = apNormalizedRelativeToEye[i] - upDot * up;
        float horizontal = -upOffset.z;
        const NiPoint3 right =
            NiPoint3(parent.m_pEntry[0].v.x, parent.m_pEntry[0].v.y, parent.m_pEntry[0].v.z);
        float vertical = (apNormalizedRelativeToEye[i] - right * (apNormalizedRelativeToEye[i] * right)).x;
        if (horizontal >= fSinEyeLeftRightMaximumAngle)
            horizontal = fSinEyeLeftRightMaximumAngle;
        const float horizontalScale = fEyeProjectionMult.Float();
        apTexCoords[i].x = (-fSinEyeLeftRightMaximumAngle > horizontal ? -fSinEyeLeftRightMaximumAngle : horizontal) * horizontalScale;
        if (vertical >= fSinEyeUpMaximumAngle)
            vertical = fSinEyeUpMaximumAngle;
        const float verticalScale = fEyeProjectionMult.Float();
        apTexCoords[i].y = (fSinEyeDownMaximumAngle > vertical ? fSinEyeDownMaximumAngle : vertical) * verticalScale;
    }
}
} // namespace

static inline bool operator==(const NiPoint2& a, const NiPoint2& b) {
    return a.x == b.x && a.y == b.y;
}
static inline bool operator!=(const NiPoint2& a, const NiPoint2& b) {
    return a.x != b.x || a.y != b.y;
}

extern NiPoint2 NiPoint2_ZERO;     // NiPoint2::ZERO
extern unsigned int BSShaderManager_St_uiTextureTransformCurrentBuffer; // which of the two texture offsets is current

class BSShaderMaterial : public BSIntrusiveRefCounted {
  public:
    virtual ~BSShaderMaterial();
    NiPoint2 kTexCoordOffset[2];
};

class NiProperty {
    unsigned char objectNET[0x28];
};
class BSShaderProperty : public NiProperty {
  public:
    const NiPoint2& GetTexCoordOffset() const { return pMaterial->kTexCoordOffset[BSShaderManager_St_uiTextureTransformCurrentBuffer]; }

    void ApplyEyeOffset(const NiPoint2& arOffset, bool& reachedTarget, bool reached, float& eyeY) {
        BSShaderMaterial* material = pMaterial;
        if (pMaterial->kTexCoordOffset[0] == NiPoint2_ZERO &&
            pMaterial->kTexCoordOffset[1] == NiPoint2_ZERO && arOffset != NiPoint2_ZERO)
            iLastRenderPassState = 0x7fffffff;
        eyeY = arOffset.y;
        reachedTarget = reached;
        material->kTexCoordOffset[0] = arOffset;
        pMaterial->kTexCoordOffset[1] = arOffset;
    }

    float fAlpha;
    int iLastRenderPassState;
    unsigned __int64 ulFlags;
    void *kRenderPassList, *kDebugRenderPassList, *pFadeNode, *pEffectData;
    BSShaderMaterial* pMaterial;
};

class BSGeometry {
  public:
    unsigned char sceneObject[0x120];
    float kModelBound[4];
    NiPointer<NiProperty> spProperties[2];

    BSShaderProperty* GetShaderProperty() const {
        NiProperty* shader = spProperties[1];
        return static_cast<BSShaderProperty*>(shader);
    }
};

class NiAVObject;
class NiNode;
extern void GetEyeWorldSpaceTransforms_EyeTracking(const NiPointer<BSGeometry>* apNodes, const NiPointer<NiNode>* pEyeRotationParents,
                          unsigned int uiNumNodes, NiPoint3* apEyeWorldTranslations,
                          const NiMatrix3** apEyeParentWorldMatrices);
extern void GetNormalizedEyeToTargetInEyeSpace_NiPointer_NiAVObject_NiPoint3_NiMatrix3_u_int_NiPoint3(const NiPointer<NiAVObject>* apTargets, const NiPoint3* apEyeTranslations,
                          const NiMatrix3** apEyeParentWorldMatrices, unsigned int uiNumTargets,
                          NiPoint3* apNormalized);
extern void UpdateState_float_bool_NiPoint2_u_short_float_NiPoint2_NiPoint3_u_int(float afTime, const bool* apHitTargetA, const NiPoint2* apCurrentTargetsA,
                          unsigned short* apCurrentStateA, float* apTransitionTimesA,
                          NiPoint2* apSaccadeTargetsA, NiPoint3* apWorldSaccadeTargetsA,
                          unsigned int auiNumToUpdate);

enum { kMaxEyes = 30 };

extern unsigned int uiCurrentNumberTracking; // tracked eye count
extern BSSpinLock EyeTrackingLock_2;
extern NiPointer<BSGeometry> EyesTracking[kMaxEyes]; // eye geometry
extern NiPointer<NiNode> EyeRotationParents[kMaxEyes];     // eye rotation parents
extern NiPointer<NiAVObject> HeadTrackTargets_2[kMaxEyes]; // targets
extern unsigned short EyeTrackingState_2[kMaxEyes];        // state
extern float TimeAtExtents_2[kMaxEyes];                 // time at the limit
extern float TimeToNextStateTransition[kMaxEyes];                 // transition times
extern NiPoint2 SaccadeTargets[kMaxEyes];              // saccade targets
extern NiPoint3 WorldSaccadeTargets[kMaxEyes];              // world saccade targets
extern BSFaceGenAnimationData* FaceAnimationDatas_2[kMaxEyes];

extern Setting fEyeUpDownOffsetAtNeutralTexCoords_2;
extern Setting fEyeUpMaximumTexCoordOffset_2;
extern Setting fEyeDownMaximumTexCoordOffset_2;
extern Setting fEyeLeftRightMaximumTexCoordOffset_2;
extern Setting fMaxLeftRightEyeMovementPerSecondTexCoords_2;
extern Setting fMaxUpDownEyeMovementPerSecondTexCoords_2;
extern Setting fEyeUpReleaseOnExtents_2;
extern Setting fEyeDownReleaseOnExtents_2;
extern Setting fEyeLeftRightReleaseOnExtents_2;
extern Setting fEyeTrackTimeToDiscomfort_2;
extern Setting fEyeTrackTimeToRestAfterDiscomfort_2;

namespace EyeTrackingService {
void UpdateEyeTracking(float afTime);
}

// src: PC_PDB_2019 0x1409c0410
void EyeTrackingService::UpdateEyeTracking(float afTime) {
    if (afTime > 0.0f && uiCurrentNumberTracking > 0) {
        EyeTrackingLock_2.Lock(0);

        NiPoint3 pnormalizedEyeToTargetA[kMaxEyes];
        NiPoint3 peyeWorldTranslationsA[kMaxEyes];
        BSShaderProperty* pshaderPropertiesA[kMaxEyes];
        const NiMatrix3* peyeParentWorldMatricesA[kMaxEyes];
        float pYCoords[kMaxEyes];
        NiPoint2 pmaxAllowedDistancesA[kMaxEyes];
        bool preachedTargetA[kMaxEyes];
        NiPoint2 ptargetTexCoordsA[kMaxEyes];

        for (unsigned int i = 0; i < uiCurrentNumberTracking; ++i)
            pshaderPropertiesA[i] = EyesTracking[i]->GetShaderProperty();

        GetEyeWorldSpaceTransforms_EyeTracking(EyesTracking, EyeRotationParents, uiCurrentNumberTracking, peyeWorldTranslationsA,
                      peyeParentWorldMatricesA);
        GetNormalizedEyeToTargetInEyeSpace_NiPointer_NiAVObject_NiPoint3_NiMatrix3_u_int_NiPoint3(HeadTrackTargets_2, peyeWorldTranslationsA, peyeParentWorldMatricesA, uiCurrentNumberTracking,
                      pnormalizedEyeToTargetA);
        CalculateTargetTexCoordOffsets(pnormalizedEyeToTargetA, peyeParentWorldMatricesA, uiCurrentNumberTracking,
                                       ptargetTexCoordsA);
        unsigned int uiNum = uiCurrentNumberTracking;

        NiPoint2 maxDistance(fMaxLeftRightEyeMovementPerSecondTexCoords_2.uValue.f * afTime, fMaxUpDownEyeMovementPerSecondTexCoords_2.uValue.f * afTime);
        for (unsigned int i = 0; i < uiNum; ++i) {
            pmaxAllowedDistancesA[i] = maxDistance;
            unsigned short state = EyeTrackingState_2[i];
            if (state & 0x300) {
                if ((state & 0x200) || fabsf(ptargetTexCoordsA[i].x) >= fEyeLeftRightReleaseOnExtents_2.uValue.f ||
                    ptargetTexCoordsA[i].y >= fEyeUpReleaseOnExtents_2.uValue.f ||
                    ptargetTexCoordsA[i].y <= fEyeDownReleaseOnExtents_2.uValue.f) {
                    ptargetTexCoordsA[i].x = 0.0f;
                    ptargetTexCoordsA[i].y = fEyeUpDownOffsetAtNeutralTexCoords_2.uValue.f;
                }
            }
        }

        uiNum = uiCurrentNumberTracking;
        for (unsigned int i = 0; i < uiNum; ++i) {
            NiPoint2 current = pshaderPropertiesA[i]->GetTexCoordOffset();
            float ftargetX = ptargetTexCoordsA[i].x;
            float ftargetY = ptargetTexCoordsA[i].y + fEyeUpDownOffsetAtNeutralTexCoords_2.uValue.f;
            NiPoint2 delta(ftargetX - current.x, ftargetY - current.y);
            float fabsX = fabsf(delta.x);
            float fabsY = fabsf(delta.y);
            if (fabsX <= pmaxAllowedDistancesA[i].x && fabsY <= pmaxAllowedDistancesA[i].y) {
                NiPoint2 target(ftargetX, ftargetY);
                pshaderPropertiesA[i]->ApplyEyeOffset(target, preachedTargetA[i], true, pYCoords[i]);
            } else {
                float fx = pmaxAllowedDistancesA[i].x / fabsX;
                float fy = pmaxAllowedDistancesA[i].y / fabsY;
                float fmaxNormal = fx < fy ? fx : fy;
                NiPoint2 clamped;
                clamped.y = fmaxNormal * delta.y + current.y;
                clamped.x = fmaxNormal * delta.x + current.x;
                pshaderPropertiesA[i]->ApplyEyeOffset(clamped, preachedTargetA[i], false, pYCoords[i]);
            }
        }

        uiNum = uiCurrentNumberTracking;
        for (unsigned int i = 0; i < uiNum; ++i) {
            if (FaceAnimationDatas_2[i])
                FaceAnimationDatas_2[i]->SetLidsToFollowEyes(pYCoords[i]);
        }

        uiNum = uiCurrentNumberTracking;
        for (unsigned int i = 0; i < uiNum; ++i) {
            if (preachedTargetA[i]) {
                unsigned short state = EyeTrackingState_2[i];
                if (!(state & 0x200)) {
                    if (fabsf(ptargetTexCoordsA[i].x) == fEyeLeftRightMaximumTexCoordOffset_2.uValue.f ||
                        ptargetTexCoordsA[i].y == fEyeDownMaximumTexCoordOffset_2.uValue.f ||
                        ptargetTexCoordsA[i].y == fEyeUpMaximumTexCoordOffset_2.uValue.f) {
                        float ftime = afTime + TimeAtExtents_2[i];
                        if (ftime >= fEyeTrackTimeToDiscomfort_2.uValue.f) {
                            EyeTrackingState_2[i] = state | 0x200;
                            TimeAtExtents_2[i] = 0.0f;
                        } else {
                            TimeAtExtents_2[i] = ftime;
                        }
                    } else {
                        TimeAtExtents_2[i] = 0.0f;
                    }
                } else if (ptargetTexCoordsA[i].x == 0.0f &&
                           ptargetTexCoordsA[i].y == fEyeUpDownOffsetAtNeutralTexCoords_2.uValue.f) {
                    float ftime = afTime + TimeAtExtents_2[i];
                    if (ftime >= fEyeTrackTimeToRestAfterDiscomfort_2.uValue.f) {
                        EyeTrackingState_2[i] = state & 0xfdff;
                        TimeAtExtents_2[i] = 0.0f;
                    } else {
                        TimeAtExtents_2[i] = ftime;
                    }
                }
            } else {
                TimeAtExtents_2[i] = 0.0f;
            }
        }

        UpdateState_float_bool_NiPoint2_u_short_float_NiPoint2_NiPoint3_u_int(afTime, preachedTargetA, ptargetTexCoordsA, EyeTrackingState_2, TimeToNextStateTransition, SaccadeTargets,
                      WorldSaccadeTargets, uiCurrentNumberTracking);
        EyeTrackingLock_2.Unlock();
    }
}
}   // namespace ns_EyeTrackingService_UpdateEyeTracking
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
