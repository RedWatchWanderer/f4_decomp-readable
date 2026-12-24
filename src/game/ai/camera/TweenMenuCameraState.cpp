// Functions of game/ai/camera/TweenMenuCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x141255cf0
namespace ns_TweenMenuCameraState_ctor {
struct NiPoint2 {
    float x;
    float y;
};

struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;
};

extern NiQuaternion NiQuaternion_IDENTITY; // identity rotation
extern NiPoint2 NiPoint2_ZERO;     // zero vector

class TESCamera;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSInputEventUser
{
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser() {}
    bool inputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser
{
public:
    TESCameraState(TESCamera* camera, uint32_t id) : camera(camera), id(id) {}
    TESCamera* camera;
    uint32_t id;
};

class TweenMenuCameraState : public TESCameraState
{
public:
    TweenMenuCameraState(TESCamera* camera, uint32_t id);
    virtual ~TweenMenuCameraState();

    NiQuaternion initialRotation;
    uint32_t tweenState;
    NiPoint2 initialOffset;
    NiPoint2 currentOffset;
    float tweenTimer;
    float tweenDuration;
    bool tweenComplete;
};

// src: RTTI (TweenMenuCameraState vtable)
TweenMenuCameraState::TweenMenuCameraState(TESCamera* camera, uint32_t id)
    : TESCameraState(camera, id), initialRotation(NiQuaternion_IDENTITY), tweenState(0), initialOffset(NiPoint2_ZERO),
      currentOffset(NiPoint2_ZERO), tweenTimer(0), tweenDuration(0), tweenComplete(false)
{
}
}   // namespace ns_TweenMenuCameraState_ctor

// @f4 0x141255d60
namespace ns_TweenMenuCameraState_Begin {
float PlayerCamera_GetDefaultFOV(char*);
extern char* NiPoint2_ZERO;
extern float fTweenCamZoomFOVMod_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float TweenMenuCameraState_Begin(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    float result2 = PlayerCamera_GetDefaultFOV(value1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x4C)) = 0;
    *reinterpret_cast<float*>((arg0 + 0x38)) = result2;
    float value3 = fTweenCamZoomFOVMod_uValue_str;
    *reinterpret_cast<float*>((arg0 + 0x50)) = value3;
    char* value4 = NiPoint2_ZERO;
    *reinterpret_cast<char**>((arg0 + 0x3C)) = value4;
    char* value5 = NiPoint2_ZERO;
    *reinterpret_cast<char**>((arg0 + 0x44)) = value5;
    return result2;
}
}   // namespace ns_TweenMenuCameraState_Begin

// @f4 0x141255dc0
namespace ns_TweenMenuCameraState_End {
// Ends the tween menu camera state: the camera's world field of view returns to the value saved at +0x38.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESCamera)
class TESCamera
{
public:
    virtual ~TESCamera();
};

// src: RTTI (PlayerCamera); worldFOV after CommonLibF4 TESCamera.h
class PlayerCamera : public TESCamera
{
public:
    unsigned char unknown008[0x160];
    float worldFOV;   // 168
};

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (TweenMenuCameraState); the saved value is named in our own words
class TweenMenuCameraState : public TESCameraState
{
public:
    void End();   // TweenMenuCameraState's End (src: CommonLibF4 TESCamera.h, slot 0A)

    unsigned char unknown020[0x18];
    float savedWorldFOV;   // 038
};

void TweenMenuCameraState::End()
{
    static_cast<PlayerCamera*>(camera)->worldFOV = savedWorldFOV;
}
}   // namespace ns_TweenMenuCameraState_End

// @f4 0x141255f40
namespace ns_TweenMenuCameraState_GetRotation {
// Four floats copied member-wise (user assignment).
struct Quat {
    uint32_t x, y, z, w;
    Quat() {}
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { x = a; y = b; z = c; w = d; }
    Quat(const Quat& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Quat& operator=(const Quat& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

void NiQuaternion_FromEulerAnglesXYZ(Quat* out, float a, float b, float c);
Quat* NiQuaternion_operator_mul_assign(Quat* lhs, Quat* rhs);

// src: RTTI (TweenMenuCameraState, virtual slot 12)
class TweenMenuCameraState_141255f40 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void TweenMenuCameraState_GetRotation(Quat* out);

    char pad[0x20];
    Quat base;
    float unk38;
    float yaw;
    float pitch;
};

void TweenMenuCameraState_141255f40::TweenMenuCameraState_GetRotation(Quat* out)
{
    Quat offset;
    NiQuaternion_FromEulerAnglesXYZ(&offset, yaw, 0.0f, pitch);
    Quat q = base;
    Quat r = *NiQuaternion_operator_mul_assign(&q, &offset);
    *out = r;
}
}   // namespace ns_TweenMenuCameraState_GetRotation

// @f4 0x1412560f0
namespace ns_TweenMenuCameraState_ZoomInAndCloseCamera {
extern char* NiPoint2_ZERO;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TweenMenuCameraState_ZoomInAndCloseCamera(char* arg0)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x54));
    if (value1 == 0) {
        char* value2 = NiPoint2_ZERO;
        *reinterpret_cast<uint32_t*>((arg0 + 0x50)) = 0;
        *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 1;
        *reinterpret_cast<char**>((arg0 + 0x44)) = value2;
    }
}
}   // namespace ns_TweenMenuCameraState_ZoomInAndCloseCamera

// @f4 0x141256290
namespace ns_TweenMenuCameraState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSInputEventUser, vtable slot 0 is its scalar deleting destructor)
class BSInputEventUser
{
public:
	virtual ~BSInputEventUser() {}

	void* TweenMenuCameraState_scalar_deleting_dtor(unsigned int flags);
};

void* BSInputEventUser::TweenMenuCameraState_scalar_deleting_dtor(unsigned int flags)
{
	this->BSInputEventUser::~BSInputEventUser();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_TweenMenuCameraState_scalar_deleting_dtor

// @f4 0x142ac5f60
namespace ns_init_DEG_1_TweenMenuCameraState {
extern float DEG_TO_RAD_TweenMenuCameraState;
extern float DEG_1_TweenMenuCameraState;

void init_DEG_1_TweenMenuCameraState()
{
    DEG_1_TweenMenuCameraState = DEG_TO_RAD_TweenMenuCameraState;
}
}   // namespace ns_init_DEG_1_TweenMenuCameraState

// @f4 0x142ac5f80
namespace ns_init_DEG_45_TweenMenuCameraState {
extern float DEG_1_TweenMenuCameraState;
extern float real_42340000;
extern float DEG_45_TweenMenuCameraState;

void init_DEG_45_TweenMenuCameraState()
{
	DEG_45_TweenMenuCameraState = real_42340000 * DEG_1_TweenMenuCameraState;
}
}   // namespace ns_init_DEG_45_TweenMenuCameraState
