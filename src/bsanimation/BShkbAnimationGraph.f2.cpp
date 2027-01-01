// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <float.h>
#include <math.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include "IPostAnimationChannelUpdateFunctor.h"
#include "types/bhkIWorldStepListener.h"
#include "types/BShkbAnimationGraphSwapData.h"

// @f4 0x141620ec0  bsanimation/BShkbAnimationGraph.cpp:969
class NiPoint3 {
public:
    float x, y, z;
    float SquaredDistance(const NiPoint3 &rhs) const {
        float dx=x-rhs.x, dy=y-rhs.y, dz=z-rhs.z;
        return dx*dx + dy*dy + dz*dz;
    }
};
struct BSAnimationUpdateData {
    float fDeltaTime;
    const NiPoint3 *pOptionalEyePosition;
    IPostAnimationChannelUpdateFunctor* pUpdateFunctor;
    unsigned short usMinUpdateBones;
    bool bForceUpdate, bCanInterpolate, bVisible, bEnableFootIK;
};
class hkbBehaviorGraph {
public:
    char graphState[0x1aa];
    bool m_isActive;
};
class NiAVObject {
public:
    char transforms[0xa0];
    NiPoint3 m_kWorld_m_Translate;
    float m_kWorld_m_fScale;
    NiPoint3 m_kWorldBound_m_kCenter;
    union { float boundRadius; unsigned boundRadiusBits; };
};
class hkbGeneratorOutput {
public:
    struct Tracks {
        int size, m_numTracks;
        char headers[0x30];
        float poseOnFraction;
        unsigned char poseFlags;
    } *m_tracks;
    bool HasPose() const {
        if (m_tracks->m_numTracks > 2 && !(m_tracks->poseFlags & 16))
            return m_tracks->poseOnFraction > 0;
        return false;
    }
};
class hkaSkeleton {
public:
    char beforeBoneCount[0x30];
    int m_bones_m_size;
};
class hkbFootIkDriverInfo;
class hkbCharacterData {
public:
    char configuration[0x98];
    hkbFootIkDriverInfo* m_footIkDriverInfo;
};
class hkbCharacterSetup {
public:
    char mapperData[0x20];
    hkaSkeleton *m_animationSkeleton;
    char bindingData[0x18];
    hkbCharacterData *m_data;
};
class hkbRagdollDriver;
class hkbFootIkDriver;
class hkbCharacter {
public:
    char outputData[0x40];
    hkbRagdollDriver *m_ragdollDriver;
    void *m_ragdollInterface, *m_characterControllerDriver;
    hkbFootIkDriver *m_footIkDriver;
    char otherDrivers[0x18];
    hkbCharacterSetup *m_setup;
    char runtimeState[0x58];
};
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbContext {
    void *contextState[12];
public:
    hkbContext(hkbCharacter *, hkbPhysicsInterface *, hkbAttachmentManager *) throw();
    ~hkbContext() throw();
};
class bhkWorld {
public:
    char listenerData[0x30];
    hkbPhysicsInterface *spBehaviorInterface;
};
class BShkbAnimationGraph;
extern bhkIWorldStepListener s_stepListener;
extern float bhkWorld_fPrevFramePhysicsUpdateReminderS, fAnimInterpMinTimeS_uValue_str, fAnimInterpMaxTimeS_uValue_str, fAnimInterpNearDistS_uValue_str, fAnimInterpFarDistS_uValue_str, fAnimInterpSlopS_uValue_str;
extern bool bFootIKS_uValue_str;
extern float BShkbUtils_GetTimeUntilEvent(const hkbBehaviorGraph &) throw();
extern void SetNumData(hkbGeneratorOutput &, unsigned, const hkaSkeleton &) throw();
extern void hkbRagdollDriver_preGenerate(hkbRagdollDriver *, const hkbContext &, float) throw();
extern void GraphPhysicsStepListener_AddGraphToUpdate(bhkIWorldStepListener *, BShkbAnimationGraph *) throw();
extern void bhkWorld_AddPhysicsStepListener(bhkWorld *, bhkIWorldStepListener &) throw();
extern void hkbFootIkDriver_setTimestep(hkbFootIkDriver *, float) throw();
class BShkbAnimationGraph {
    struct RagdollDispatch {
        void *driverMethods[19];
        bool (*IsPhysicsDrivenImpl)(BShkbAnimationGraph *);
    } *dispatch;
    char eventSources[0x1c0];
    hkbCharacter CharacterInstance;
    BSTArrayHeapAllocator boneMappingAllocator;
    BSTArrayBase BoneMappingA;
    char controllerAndLodData[0x350-0x2b4];
    float fInterpolationTimeOffsetA[2];
    char projectData[0x20];
    hkbBehaviorGraph *sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiAVObject *spSkeletonRoot;
    hkbGeneratorOutput *pOutput, *pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
    float fTimestep, fCurrentOutputWeight, fPreviousOutputWeight;
    bhkWorld *pPhysicsWorld;
    unsigned short usNumBones;
    bool bDirtyNonTransTargets, bIsInLoad, bIsInActivate, bUpdate, bGenerate, bUseBoneLOD, bControlsGamebryoAnimation, bFootIKEnabled;
    unsigned short GetBoneLOD(const NiPoint3 *, bool, bool &, unsigned short) throw();
    void UpdateHavokState(float) throw();
    void UpdateImpl(const BSAnimationUpdateData &);
};
// src: PC_PDB_2019 0x141620ec0
void BShkbAnimationGraph::UpdateImpl(const BSAnimationUpdateData &arUpdateData) {
    bFootIKEnabled = arUpdateData.bEnableFootIK;
    if (!CharacterInstance.m_setup || !CharacterInstance.m_setup->m_animationSkeleton ||
        !sphkbBehaviorGraph || !sphkbBehaviorGraph->m_isActive)
        return;
    float dt = arUpdateData.fDeltaTime;
    usNumBones = 0;
    bUpdate = bGenerate = true;
    bool blodBasedFootIKEnable = true;
    fInterpolationTimeOffsetA[0] -= dt;
    fInterpolationTimeOffsetA[1] -= dt;
    short usnewerInterpPose = fInterpolationTimeOffsetA[1] > fInterpolationTimeOffsetA[0];
    if (!arUpdateData.bForceUpdate && fInterpolationTimeOffsetA[usnewerInterpPose] >= 0 &&
        fInterpolationTimeOffsetA[usnewerInterpPose ^ 1] > -FLT_MAX) {
        bUpdate = false;
        usNumBones = GetBoneLOD(arUpdateData.pOptionalEyePosition, arUpdateData.bVisible, blodBasedFootIKEnable, arUpdateData.usMinUpdateBones);
        bGenerate = false;
    } else {
        std::swap(pLastOutput, pOutput);
        short usolderInterpPose = usnewerInterpPose;
        usnewerInterpPose ^= 1;
        bool interpolate = false;
        if (arUpdateData.pOptionalEyePosition && !arUpdateData.bForceUpdate && arUpdateData.bCanInterpolate &&
            !bControlsGamebryoAnimation && (!arUpdateData.bVisible || pLastOutput->HasPose())) {
            float fdistSquared = FLT_MAX;
            if (spSkeletonRoot && arUpdateData.bVisible)
                fdistSquared = spSkeletonRoot->m_kWorld_m_Translate.SquaredDistance(*arUpdateData.pOptionalEyePosition);
            if (spSkeletonRoot && spSkeletonRoot->boundRadiusBits != 0) {
                float scale = 80.0f / spSkeletonRoot->boundRadius;
                fdistSquared *= scale * scale;
            }
            if (fdistSquared > fAnimInterpNearDistS_uValue_str * fAnimInterpNearDistS_uValue_str) {
                float interval = fAnimInterpMaxTimeS_uValue_str;
                if (fdistSquared < fAnimInterpFarDistS_uValue_str * fAnimInterpFarDistS_uValue_str)
                    interval = fAnimInterpMinTimeS_uValue_str + (sqrtf(fdistSquared) - fAnimInterpNearDistS_uValue_str) / (fAnimInterpFarDistS_uValue_str - fAnimInterpNearDistS_uValue_str) * (interval - fAnimInterpMinTimeS_uValue_str);
                float ftimeUntilEvent = BShkbUtils_GetTimeUntilEvent(*sphkbBehaviorGraph);
                if (ftimeUntilEvent <= interval)
                    interval = ftimeUntilEvent - dt * 0.5f;
                float next = fInterpolationTimeOffsetA[usolderInterpPose] + interval;
                if (next > dt * (1.0f + fAnimInterpSlopS_uValue_str)) {
                    fInterpolationTimeOffsetA[usnewerInterpPose] = next;
                    dt = interval;
                    interpolate = true;
                }
            }
        }
        if (!interpolate) {
            if (-fInterpolationTimeOffsetA[usolderInterpPose] < dt)
                dt = -fInterpolationTimeOffsetA[usolderInterpPose];
            if (dt < 0) {
                dt = 0;
            } else {
                fInterpolationTimeOffsetA[0] = 0;
                fInterpolationTimeOffsetA[1] = -FLT_MAX;
                if (pLastOutput)
                    SetNumData(*pLastOutput, 0, *CharacterInstance.m_setup->m_animationSkeleton);
            }
        }
    }
    if (dispatch->IsPhysicsDrivenImpl(this) && !bIsInLoad) {
        hkbContext context(&CharacterInstance, pPhysicsWorld->spBehaviorInterface, 0);
        hkbRagdollDriver_preGenerate(CharacterInstance.m_ragdollDriver, context, bhkWorld_fPrevFramePhysicsUpdateReminderS);
        GraphPhysicsStepListener_AddGraphToUpdate(&s_stepListener, this);
        bhkWorld_AddPhysicsStepListener(pPhysicsWorld, s_stepListener);
    }
    if (bGenerate && bUpdate) {
        unsigned short numBones;
        if (arUpdateData.bForceUpdate) {
            int bones = CharacterInstance.m_setup->m_animationSkeleton->m_bones_m_size;
            int mappings = static_cast<int>(BoneMappingA.size);
            numBones = static_cast<unsigned short>(mappings < bones ? mappings : bones);
        } else {
            numBones = GetBoneLOD(arUpdateData.pOptionalEyePosition, arUpdateData.bVisible, blodBasedFootIKEnable, arUpdateData.usMinUpdateBones);
        }
        usNumBones = static_cast<unsigned short>(numBones);
        UpdateHavokState(dt);
    }
    fTimestep = arUpdateData.fDeltaTime;
    if (bFootIKS_uValue_str && CharacterInstance.m_setup->m_data && CharacterInstance.m_setup->m_data->m_footIkDriverInfo &&
        CharacterInstance.m_footIkDriver && spSkeletonRoot) {
        hkbFootIkDriver_setTimestep(CharacterInstance.m_footIkDriver, arUpdateData.fDeltaTime);
        bFootIKEnabled = arUpdateData.bEnableFootIK && blodBasedFootIKEnable;
    }
}

// @f4 0x141621b70  bsanimation/BShkbAnimationGraph.cpp:1739
extern "C" void BShkbUtils_GetActiveClips(void* self, float value);

extern "C" void BShkbAnimationGraph_QueryAnimationsImpl(void* self, float afDeltaTime)
{
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x354);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(self) + 0x350);
    float maxv = (lo > hi) ? lo : hi;
    float clamped = (maxv < 0.0f) ? 0.0f : maxv;
    float result = afDeltaTime - clamped;
    BShkbUtils_GetActiveClips(reinterpret_cast<uint8_t*>(self) + 0x1C8, result);
}
