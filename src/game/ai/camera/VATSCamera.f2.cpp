// Functions of game/ai/camera/VATSCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14083d820
namespace ns_VATSCamera_BaseCamera_Update {
struct Point {
    float x, y, z;

    Point operator-(const Point& other) const {
        Point result = {x - other.x, y - other.y, z - other.z};
        return result;
    }

    void set(const Point& other) {
        x = other.x;
        y = other.y;
        z = other.z;
    }
};

static inline Point interpolate(const Point& start, const Point& finish, float weight) {
    Point result = finish - start;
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

struct __declspec(align(16)) Matrix {
    union { __m128 basis[3]; Row rows[3]; };

    void set(const Matrix& other) {
        rows[0].set(other.rows[0]);
        rows[1].set(other.rows[1]);
        rows[2].set(other.rows[2]);
    }

    void setRows(const Matrix& other) {
        for (unsigned i = 0; i < 3; ++i) {
            const Row& row = other.rows[i];
            rows[i].set(row.x, row.y, row.z, row.w);
        }
    }
};

struct View {
    Matrix rotation;
    Point position;
    float fov;

    void set(const View& other) {
        rotation.set(other.rotation);
        position.set(other.position);
        fov = other.fov;
    }
};

struct CameraState {
    virtual void destroy();
    virtual void update(View* view, float delta);
    virtual void finish();
};
struct Transition { virtual void completed(); };
struct CameraNode { char object[0x30]; Matrix rotation; Point translation; };
struct UpdateData { float time; void* camera; void* context; unsigned flags; };
struct CameraSettings { char settings[0x168]; float fov; };

extern CameraSettings* BSTSingletonSDMBase_pinstanceS_6;
extern void* Main_spWorldRoot;
void VATSCamera_BaseState_Update(CameraState*, View*);
void NiMatrix3_FromEulerAnglesZXY(Matrix*, float heading, float pitch, float roll);
void NiAVObject_Update(CameraNode*, UpdateData*);
void BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(void*, float fov, unsigned, unsigned, bool apply);
void BSShaderManager_SetFOV(float fov);
float MovementUtils_ComputeHeadingFromVector(const Point*);
float MovementUtils_ComputePitchFromVector(const Point*);
float MovementUtils_ComputeHeadingOffsetBetweenVectors(const Point*, const Point*);
float MovementUtils_ComputePitchOffsetBetweenVectors(const Point*, const Point*);

struct Camera {
    View current, from;
    CameraState* state;
    Transition* transition;
    CameraNode* node;
    float duration, elapsed;
    bool applyToNode, transitionPending;

    void VATSCamera_BaseCamera_Update(float delta);
};

// Advances the active camera state and blends its view from the previous position and direction.
void Camera::VATSCamera_BaseCamera_Update(float delta) {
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

    View view;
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
        Point target = {newForward.x, newForward.y, newForward.z};
        Point start = {oldForward.x, oldForward.y, oldForward.z};
        float pitchDelta = -MovementUtils_ComputePitchOffsetBetweenVectors(&start, &target);
        float yawDelta = MovementUtils_ComputeHeadingOffsetBetweenVectors(&start, &target);
        float pitch = pitchDelta * weight - MovementUtils_ComputePitchFromVector(&start);
        float yaw = MovementUtils_ComputeHeadingFromVector(&start) + yawDelta * weight;
        NiMatrix3_FromEulerAnglesZXY(&view.rotation, yaw, pitch, 0);
        view.fov = (view.fov - from.fov) * weight + from.fov;
    }

    if (node && applyToNode) {
        node->translation.set(view.position);
        node->rotation.setRows(view.rotation);
        UpdateData update;
        update.time = 0;
        update.camera = 0;
        update.context = 0;
        update.flags = 0;
        NiAVObject_Update(node, &update);
        BSTSingletonSDMBase_pinstanceS_6->fov = view.fov;
        BSShaderUtil_SetCameraFOV_BSSceneGraph_float_bool_NiCamera_bool(Main_spWorldRoot, view.fov, 0, 0, true);
        BSShaderManager_SetFOV(view.fov);
    }

    current.set(view);
}
}   // namespace ns_VATSCamera_BaseCamera_Update
