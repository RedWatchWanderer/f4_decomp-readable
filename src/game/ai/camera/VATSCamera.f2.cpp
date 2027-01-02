// Functions of game/ai/camera/VATSCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "shared/bscoremath.h"

// @f4 0x14083d820  game/ai/camera/VATSCamera.cpp:48
struct NiPoint3 {
    float x, y, z;

    NiPoint3 operator-(const NiPoint3& other) const {
        NiPoint3 result = {x - other.x, y - other.y, z - other.z};
        return result;
    }

    void set(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

static inline NiPoint3 interpolate(const NiPoint3& start, const NiPoint3& finish, float weight) {
    NiPoint3 result = finish - start;
    result.x = result.x * weight + start.x;
    result.y = result.y * weight + start.y;
    result.z = result.z * weight + start.z;
    return result;
}

struct Row {
    float x, y, z, w;

    void set(const Row& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
    }

    void set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

struct __declspec(align(16)) NiMatrix3 {
    union { __m128 basis[3]; Row rows[3]; };

    void set(const NiMatrix3& other) {
        rows[0].set(other.rows[0]);
        rows[1].set(other.rows[1]);
        rows[2].set(other.rows[2]);
    }

    void setRows(const NiMatrix3& other) {
        for (unsigned i = 0; i < 3; ++i) {
            const Row& row = other.rows[i];
            rows[i].set(row.x, row.y, row.z, row.w);
        }
    }
};

struct StateOutput {
    NiMatrix3 Rotation;
    NiPoint3 Translation;
    float fFOV;

    void set(const StateOutput& other) {
        Rotation.set(other.Rotation);
        Translation.set(other.Translation);
        fFOV = other.fFOV;
    }
};

struct BaseState {
    virtual void destroy();
    virtual void PreUpdate(StateOutput* view, float delta);
    virtual void finish();
};
struct IStateTransitionCallback { virtual void OnStateTransitionComplete(); };
struct NiNode { char object[0x30]; NiMatrix3 m_kLocal_m_Rotate; NiPoint3 m_kLocal_m_Translate; };
struct UpdateData { float fTime; void* pCamera; void* context; unsigned FadeNodeDepth; };
struct CameraSettings { char settings[0x168]; float fov; };

extern CameraSettings* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
class SceneGraph;
extern SceneGraph* Main_spWorldRoot;
void VATSCamera_BaseState_Update(BaseState*, StateOutput*);
void NiMatrix3_FromEulerAnglesZXY(NiMatrix3*, float heading, float pitch, float roll);
void NiAVObject_Update(NiNode*, UpdateData*);
void BSShaderUtil_SetCameraFOV_BSSceneGraph(void*, float fov, unsigned, unsigned, bool apply);
void BSShaderManager_SetFOV(float fov);
float MovementUtils_ComputeHeadingFromVector(const NiPoint3*);
float MovementUtils_ComputePitchFromVector(const NiPoint3*);
float MovementUtils_ComputeHeadingOffsetBetweenVectors(const NiPoint3*, const NiPoint3*);
float MovementUtils_ComputePitchOffsetBetweenVectors(const NiPoint3*, const NiPoint3*);

struct BaseCamera {
    StateOutput CurrentStateData, PrevStateData;
    BaseState* pCurrentState;
    IStateTransitionCallback* pStateTransitionCallback;
    NiNode* spRoot;
    float fTransitionDurationSec, fTransitionElapsedSec;
    bool bApplyTransform, bStateFirstUpdate;

    void VATSCamera_BaseCamera_Update(float delta);
};

// Advances the active camera state and blends its view from the previous position and direction.
void BaseCamera::VATSCamera_BaseCamera_Update(float afTimeDelta) {
    if (!pCurrentState)
        return;

    if (fTransitionElapsedSec < fTransitionDurationSec) {
        const float next = fTransitionElapsedSec + afTimeDelta;
        float end = fTransitionDurationSec;
        end = BSMIN(end, next);
        fTransitionElapsedSec = end;
    } else {
        fTransitionDurationSec = 0;
        fTransitionElapsedSec = 0;
    }

    StateOutput updateStateData;
    updateStateData.Rotation.basis[0] = _mm_load_ps(&CurrentStateData.Rotation.rows[0].x);
    updateStateData.Rotation.basis[1] = _mm_load_ps(&CurrentStateData.Rotation.rows[1].x);
    updateStateData.Rotation.basis[2] = _mm_load_ps(&CurrentStateData.Rotation.rows[2].x);
    updateStateData.Translation.set(CurrentStateData.Translation);
    updateStateData.fFOV = CurrentStateData.fFOV;
    pCurrentState->PreUpdate(&updateStateData, afTimeDelta);
    VATSCamera_BaseState_Update(pCurrentState, &updateStateData);
    pCurrentState->finish();

    if (pStateTransitionCallback && ((fTransitionDurationSec > 0 && !(fTransitionDurationSec > fTransitionElapsedSec)) ||
                       (fTransitionDurationSec == 0 && bStateFirstUpdate)))
        pStateTransitionCallback->OnStateTransitionComplete();
    bStateFirstUpdate = false;

    if (fTransitionDurationSec > 0) {
        float t = fTransitionElapsedSec / fTransitionDurationSec;
        float ftransitionPercent = (3.0f - 2.0f * t) * (t * t);
        updateStateData.Translation.set(interpolate(PrevStateData.Translation, updateStateData.Translation, ftransitionPercent));

        const Row& oldForward = PrevStateData.Rotation.rows[1];
        const Row& newForward = updateStateData.Rotation.rows[1];
        NiPoint3 currentDirection = {newForward.x, newForward.y, newForward.z};
        NiPoint3 prevDirection = {oldForward.x, oldForward.y, oldForward.z};
        float fpitchOffset = -MovementUtils_ComputePitchOffsetBetweenVectors(&prevDirection, &currentDirection);
        float fyawOffset = MovementUtils_ComputeHeadingOffsetBetweenVectors(&prevDirection, &currentDirection);
        float pitch = fpitchOffset * ftransitionPercent - MovementUtils_ComputePitchFromVector(&prevDirection);
        float yaw = MovementUtils_ComputeHeadingFromVector(&prevDirection) + fyawOffset * ftransitionPercent;
        NiMatrix3_FromEulerAnglesZXY(&updateStateData.Rotation, yaw, pitch, 0);
        updateStateData.fFOV = (updateStateData.fFOV - PrevStateData.fFOV) * ftransitionPercent + PrevStateData.fFOV;
    }

    if (spRoot && bApplyTransform) {
        spRoot->m_kLocal_m_Translate.set(updateStateData.Translation);
        spRoot->m_kLocal_m_Rotate.setRows(updateStateData.Rotation);
        UpdateData updateData;
        updateData.fTime = 0;
        updateData.pCamera = 0;
        updateData.context = 0;
        updateData.FadeNodeDepth = 0;
        NiAVObject_Update(spRoot, &updateData);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->fov = updateStateData.fFOV;
        BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, updateStateData.fFOV, 0, 0, true);
        BSShaderManager_SetFOV(updateStateData.fFOV);
    }

    CurrentStateData.set(updateStateData);
}
