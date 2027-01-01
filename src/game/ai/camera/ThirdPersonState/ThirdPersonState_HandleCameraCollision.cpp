#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiBound.h"
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "Actor.h"
#include <cmath>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <nmmintrin.h>
#include <cstddef>
#include "shared/NiQuaternion.h"
#include "types/NiCollisionObject.h"

extern NiPoint3 NiPoint3_ZERO;
extern float fCameraRecoveryMult_G_uValue_str;
extern float f3rdPersonPowerArmorCameraAdjust_uValue_str;
extern NiPoint3 NiPoint3_UNIT_Z;
extern float real_41f00000;

class bhkWorld;
class NiNode;
class NiObjectNET;



__declspec(align(16)) struct NiMatrix3 {
    float m_pEntry[3][4];
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};


template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

class NiAVObject {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    uint64_t m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    uint8_t eMultType;
    uint8_t cMeshLODFadingLevel;
    uint8_t ucCurrentMeshLODLevel;
    uint8_t ucPreviousMeshLODLevel;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class PlayerCamera {
public:
    uint64_t unk00[0x30];
    float fCollisionZoomFactor;

    bool GetCameraTarget(NiPointer<Actor>& arTarget) const;
    bool ApplyCameraCaster(const NiPoint3& arStart, NiPoint3& arEnd, Actor*& apCollidedActor, NiPoint3* apHitPoint);
    void CollideAndFadeOutActor(NiPoint3& arPos, Actor*& apCollidedActor, bool abFade);
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

namespace PowerArmor {
    bool QActorInPowerArmor(const Actor& arActor);
}

namespace CameraCaster {
    bool CastRay(bhkWorld* apWorld, const NiPoint3& arStart, NiPoint3& arEnd);
}

float Actor_GetEyeLevel(const Actor* apActor);
bool Actor_UseScreenSpaceMovement(const Actor* apActor);

class TESCameraState {
public:
    uint64_t vtable;
    uint64_t unk08;
    uint64_t unk10;
    PlayerCamera* pCamera;
    uint32_t eStateID;
    uint32_t pad24;
};

class ThirdPersonState : public TESCameraState {
public:
    NiQuaternion Rotation;
    NiQuaternion AnimationRotation;
    NiPoint3 Translation;
    NiPoint3 PreCollisionTranslation;
    NiPoint3 TargetShoulderOffset;
    NiPoint3 CurrentShoulderOffset;
    NiPoint3 AnimationTranslation;
    NiPoint3 LastTranslation;
    NiPoint3 RootOffset;
    NiPoint3 SideOffsetCollisionBlend;
    NiPoint3 NearestHit;
    NiPoint3 NearestHitDir;
    NiPoint2 FreeRotation;
    uint64_t AnimatedBoneName;
    NiAVObject* p3rdPersonCameraObj;
    NiNode* p3rdPersonFOVControl;
    NiAVObject* spAnimatedBone;
    float fTargetZoomOffset;
    float fCurrentZoomOffset;
    float fTargetYaw;
    float fCurrentYaw;
    float fCameraHeightAdjust;
    float fSavedZoomOffset;
    float fPitchZoomOffset;
    float fZoomChange;
    NiPoint2 _StartTogglePOVFreeRot;
    float fCollisionRecoveryFactor;
    float fSavedCollisionPercent;
    float fAnimationBlend;
    float fAnimationBlendDirection;
    float fSearchDistanceBlend;
    float fSearchLastCameraYaw;
    bool bFreeRotationEnabled;
    bool bZoomingInto1st;
    bool bShow3rdPersonModel;
    bool bPreserveRotation;
    bool bAnimatorMode;
    bool bApplyOffsets;
    bool bTogglePOVPressRegistered;
    bool bWasUsingScreenSpaceLastFrame;
    bool bIronSights;

protected:
    void GetSideCastPosition(NiPoint3& arHalfPoint, NiPoint3& arEndPos, const NiPoint3& arBonePos, bhkWorld* apWorld, bool abInPowerArmor, bool abScreenSpace);
    void SearchForClosestCollisionPoint(NiPoint3& arEndPos, const NiPoint3& arAngle, bhkWorld* apWorld, float& arClosestDistance, NiPoint3& arNearestHit);
    void HandleCameraCollision(NiAVObject* apTargetBone);
};

static inline float NiSqrt(float fValue) {
    return sqrtf(fValue);
}

static inline float VecDot(const NiPoint3& a, const NiPoint3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline NiPoint3 VecMulMatrix(const NiPoint3& pt, const NiMatrix3& mat) {
    return NiPoint3(
        pt.x * mat.m_pEntry[0][0] + pt.y * mat.m_pEntry[1][0] + pt.z * mat.m_pEntry[2][0],
        pt.x * mat.m_pEntry[0][1] + pt.y * mat.m_pEntry[1][1] + pt.z * mat.m_pEntry[2][1],
        pt.x * mat.m_pEntry[0][2] + pt.y * mat.m_pEntry[1][2] + pt.z * mat.m_pEntry[2][2]);
}

static inline float VecLength(const NiPoint3& v) {
    return NiSqrt(v.y * v.y + v.x * v.x + v.z * v.z);
}

static inline float VecUnitize(NiPoint3& v) {
    float fLen = VecLength(v);
    if (fLen > 1e-6f) {
        float fInv = 1.0f / fLen;
        v.x *= fInv;
        v.y *= fInv;
        v.z *= fInv;
    } else {
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        fLen = 0.0f;
    }
    return fLen;
}

static inline NiPoint3 VecUnitized(const NiPoint3& v) {
    float fLen = VecLength(v);
    if (fLen > 1e-6f) {
        float fInv = 1.0f / fLen;
        return NiPoint3(v.x * fInv, v.y * fInv, v.z * fInv);
    }
    return NiPoint3(0.0f, 0.0f, 0.0f);
}

static inline bhkWorld* GetParentCellHavokWorld(TESObjectREFR* apRef) {
    if (apRef && apRef->pParentCell)
        return apRef->pParentCell->GetHavokWorld();
    return 0;
}

static inline void CopyPoint(NiPoint3& dst, const NiPoint3& src) {
    dst.x = src.x;
    dst.z = src.z;
    dst.y = src.y;
}

// src: PC_PDB_2019 0x141253a80
void ThirdPersonState::HandleCameraCollision(NiAVObject* apTargetBone) {
    NiPointer<Actor> sptarget;
    NiPoint3 casterhalfPoint;
    Actor* pcollidedActor;
    float closestDistance;
    NiMatrix3 actorRot;
    NiMatrix3 inverseActorRot;
    NiPoint3 BlendPos;
    NiPoint3 sideOffset;
    NiPoint3 casterOrigin;
    NiPoint3 casterEndPos;
    NiPoint3 collisionCastOrigin;
    NiPoint3 rayCastEnd;
    if (!pCamera->GetCameraTarget(sptarget))
        return;

    Actor* pActor = sptarget.m_pObject;
    bool inPowerArmor = PowerArmor::QActorInPowerArmor(*pActor);

    float fYaw = sptarget.m_pObject->data.Angle.z;
    NiPoint3 actorOrigin = sptarget.m_pObject->data.Location;
    bhkWorld* pworld = 0;
    sideOffset = NiPoint3_ZERO;
    casterhalfPoint = sideOffset;
    inverseActorRot.FromEulerAnglesZXY(-fYaw, 0.0f, 0.0f);
    actorRot.FromEulerAnglesZXY(fYaw, 0.0f, 0.0f);

    casterEndPos = actorOrigin;
    float fEyeAdj = Actor_GetEyeLevel(sptarget.m_pObject) - fCameraHeightAdjust;
    pActor = sptarget.m_pObject;
    casterEndPos.z += fEyeAdj;
    if (inPowerArmor)
        casterEndPos.z += f3rdPersonPowerArmorCameraAdjust_uValue_str;

    float defaultDistance;
    float lenTmp = VecLength((Translation - casterEndPos));
    __m128 lenv = _mm_set1_ps(lenTmp);
    _mm_store_ss(&closestDistance, lenv);
    _mm_store_ss(&defaultDistance, lenv);

    Actor* pChecked;
    pChecked = (sptarget.m_pObject != 0) ? sptarget.m_pObject : pActor;
    TESObjectCELL* pCell2 = 0;
    if (pChecked && (pCell2 = pChecked->pParentCell)) pworld = pCell2->GetHavokWorld(); else pworld = 0;

    if (apTargetBone) {
        GetSideCastPosition(casterhalfPoint, casterEndPos, apTargetBone->m_kWorld.m_Translate, pworld, inPowerArmor, Actor_UseScreenSpaceMovement(sptarget.m_pObject));
        SearchForClosestCollisionPoint(casterEndPos, sptarget.m_pObject->data.Angle, pworld, closestDistance, casterOrigin);
        CopyPoint(sideOffset, casterhalfPoint);
    }

    BlendPos = Translation;
    __m128 pctVec = _mm_load_ss(&fSavedCollisionPercent);
    if (_mm_cvtss_f32(pctVec) < 1.0f) {
        float fRecover = fCameraRecoveryMult_G_uValue_str;
        __m128 newPctVec = _mm_add_ss(_mm_sub_ss(_mm_set_ss(1.0f), _mm_set_ss(fRecover)), _mm_mul_ss(_mm_set_ss(fRecover), pctVec));
        fSavedCollisionPercent = _mm_cvtss_f32(newPctVec);
        BlendPos = Translation + (casterEndPos - Translation) * (1.0f - fSavedCollisionPercent);
    }
    float blendDistance = (BlendPos - casterEndPos).Length();

    NiPoint3 finalPos = actorOrigin;
    NiPoint3 dir = apTargetBone ? (apTargetBone->m_kWorld.m_Translate - Translation) : (casterEndPos - Translation);
    VecUnitize(dir);

    struct DistSlot_253a80 { float first; } distSlot;
    distSlot.first = blendDistance < real_41f00000 ? blendDistance : real_41f00000;

    collisionCastOrigin = casterEndPos - dir * distSlot.first;

    NiPoint3 backDir;
    backDir = Translation - collisionCastOrigin;
    VecUnitize(backDir);

    NiPoint3 scaledBack((blendDistance - distSlot.first) * backDir.x, (blendDistance - distSlot.first) * backDir.y, (blendDistance - distSlot.first) * backDir.z);
    rayCastEnd = collisionCastOrigin + scaledBack;

    pcollidedActor = 0;
    bool collision;
    if (blendDistance > real_41f00000)
        collision = pCamera->ApplyCameraCaster(casterEndPos, rayCastEnd, pcollidedActor, &collisionCastOrigin);
    else
        collision = pCamera->ApplyCameraCaster(casterEndPos, rayCastEnd, pcollidedActor, 0);

    float fallbackRate;
    int hitCap = collision;
    if (collision) {
        NiPoint3 lookDir = rayCastEnd - casterEndPos;
        float castLen = lookDir.UnitizeGetLength();

        float threshold = inPowerArmor ? 60.0f : 40.0f;
        float measured = fabsf(VecDot(lookDir, NiPoint3_UNIT_Z)) * threshold + castLen;
        if (!Actor_UseScreenSpaceMovement(sptarget.m_pObject) && measured < threshold) {
            float remaining = threshold - measured;
            NiPoint3 planarDir(casterEndPos.x - Translation.x, casterEndPos.y - Translation.y, 0.0f);
            VecUnitize(planarDir);

            NiPoint3 rayOrigin = actorOrigin;
            rayOrigin.z += 30.0f;
            NiPoint3 rayEnd = rayOrigin + planarDir * (remaining + 15.0f);
            if (!CameraCaster::CastRay(pworld, rayOrigin, rayEnd)) {
                rayOrigin.z += 30.0f;
                rayEnd.z += 30.0f;
                if (!CameraCaster::CastRay(pworld, rayOrigin, rayEnd)) {
                    finalPos = actorOrigin + planarDir * remaining;
                }
            }
        }

        fSavedCollisionPercent *= BSTSingletonSDMBase_pinstanceS_PlayerCamera->fCollisionZoomFactor;
        fCollisionRecoveryFactor = 0.0f;
        fallbackRate = _mm_cvtss_f32(_mm_set_ss(0.1f));
        SideOffsetCollisionBlend += (sideOffset - SideOffsetCollisionBlend) * fallbackRate;
        finalPos += SideOffsetCollisionBlend;
    } else {
        fallbackRate = 0.1f;
        float sV = _mm_cvtss_f32(_mm_set_ss(defaultDistance));
        float sUse = _mm_cvtss_f32(_mm_set_ss(defaultDistance));
        if (!hitCap) sUse = sV;
        float ratio = (sUse - closestDistance) / sUse;
        if (ratio > 0.0f) {
            sideOffset *= ratio;
            SideOffsetCollisionBlend = sideOffset;
            finalPos += sideOffset;
        } else {
            SideOffsetCollisionBlend = NiPoint3_ZERO;
        }
    }

    NiPoint3 rotated = VecMulMatrix(finalPos - actorOrigin, inverseActorRot);

    if (fSavedCollisionPercent > 0.99f)
        rotated = NiPoint3_ZERO;

    float blend = 1.0f - fSavedCollisionPercent;
    if (rotated.Length() == 0.0f || fSavedCollisionPercent > 0.95f)
        blend = 0.2f;
    if (!collision && fSavedCollisionPercent < 0.4f)
        blend = fallbackRate;

    RootOffset += (rotated - RootOffset) * blend;

    Translation += (casterEndPos - Translation) * (1.0f - fSavedCollisionPercent);
    float newDist = (Translation - casterEndPos).Length();
    if (apTargetBone && closestDistance < newDist) {
        Translation = casterOrigin;
        newDist = (Translation - casterEndPos).Length();
    }
    fSearchDistanceBlend = newDist;
    pCamera->CollideAndFadeOutActor(rayCastEnd, pcollidedActor, eStateID != 7);
}
