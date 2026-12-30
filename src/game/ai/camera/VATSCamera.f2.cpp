// Functions of game/ai/camera/VATSCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14083d820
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
    NiMatrix3 rotation;
    NiPoint3 position;
    float fov;

    void set(const StateOutput& other) {
        rotation.set(other.rotation);
        position.set(other.position);
        fov = other.fov;
    }
};

struct BaseState {
    virtual void destroy();
    virtual void update(StateOutput* view, float delta);
    virtual void finish();
};
struct IStateTransitionCallback { virtual void completed(); };
struct NiNode { char object[0x30]; NiMatrix3 rotation; NiPoint3 translation; };
struct UpdateData { float time; void* camera; void* context; unsigned flags; };
struct CameraSettings { char settings[0x168]; float fov; };

extern CameraSettings* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void* Main_spWorldRoot;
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
    StateOutput current, from;
    BaseState* state;
    IStateTransitionCallback* transition;
    NiNode* spRoot;
    float duration, elapsed;
    bool applyToNode, transitionPending;

    void VATSCamera_BaseCamera_Update(float delta);
};

// Advances the active camera state and blends its view from the previous position and direction.
void BaseCamera::VATSCamera_BaseCamera_Update(float delta) {
    if (!state)
        return;

    if (elapsed < duration) {
        const float next = elapsed + delta;
        float end = duration;
        if (end >= next)
            end = next;
        elapsed = end;
    } else {
        duration = 0;
        elapsed = 0;
    }

    StateOutput view;
    view.rotation.basis[0] = _mm_load_ps(&current.rotation.rows[0].x);
    view.rotation.basis[1] = _mm_load_ps(&current.rotation.rows[1].x);
    view.rotation.basis[2] = _mm_load_ps(&current.rotation.rows[2].x);
    view.position.set(current.position);
    view.fov = current.fov;
    state->update(&view, delta);
    VATSCamera_BaseState_Update(state, &view);
    state->finish();

    if (transition && ((duration > 0 && !(duration > elapsed)) ||
                       (duration == 0 && transitionPending)))
        transition->completed();
    transitionPending = false;

    if (duration > 0) {
        float t = elapsed / duration;
        float weight = (3.0f - 2.0f * t) * (t * t);
        view.position.set(interpolate(from.position, view.position, weight));

        const Row& oldForward = from.rotation.rows[1];
        const Row& newForward = view.rotation.rows[1];
        NiPoint3 target = {newForward.x, newForward.y, newForward.z};
        NiPoint3 start = {oldForward.x, oldForward.y, oldForward.z};
        float pitchDelta = -MovementUtils_ComputePitchOffsetBetweenVectors(&start, &target);
        float yawDelta = MovementUtils_ComputeHeadingOffsetBetweenVectors(&start, &target);
        float pitch = pitchDelta * weight - MovementUtils_ComputePitchFromVector(&start);
        float yaw = MovementUtils_ComputeHeadingFromVector(&start) + yawDelta * weight;
        NiMatrix3_FromEulerAnglesZXY(&view.rotation, yaw, pitch, 0);
        view.fov = (view.fov - from.fov) * weight + from.fov;
    }

    if (spRoot && applyToNode) {
        spRoot->translation.set(view.position);
        spRoot->rotation.setRows(view.rotation);
        UpdateData update;
        update.time = 0;
        update.camera = 0;
        update.context = 0;
        update.flags = 0;
        NiAVObject_Update(spRoot, &update);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->fov = view.fov;
        BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, view.fov, 0, 0, true);
        BSShaderManager_SetFOV(view.fov);
    }

    current.set(view);
}
