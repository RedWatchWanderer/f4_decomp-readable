// Functions of game/ai/camera/TweenMenuCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include <stdint.h>
#include <stddef.h>
#include "shared/TESCamera.h"
#include "shared/NiQuaternion.h"
#include "MemoryManager.h"

// @f4 0x141255cf0  game/ai/camera/TweenMenuCameraState.cpp:34
namespace ns_TweenMenuCameraState_ctor {


extern NiQuaternion NiQuaternion_IDENTITY; // identity rotation
extern NiPoint2 NiPoint2_ZERO;     // zero vector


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

    NiQuaternion InitialRotation;
    float fInitialFOV;
    NiPoint2 CurrentAddedRot;
    NiPoint2 TargetAddedRot;
    float fCurrentAddedFOV;
    float fTargetAddedFOV;
    bool bEndingState;
};

// src: RTTI (TweenMenuCameraState vtable)
TweenMenuCameraState::TweenMenuCameraState(TESCamera* arCamera, uint32_t auiID)
    : TESCameraState(arCamera, auiID), InitialRotation(NiQuaternion_IDENTITY), fInitialFOV(0), CurrentAddedRot(NiPoint2_ZERO),
      TargetAddedRot(NiPoint2_ZERO), fCurrentAddedFOV(0), fTargetAddedFOV(0), bEndingState(false)
{
}
}   // namespace ns_TweenMenuCameraState_ctor

// @f4 0x141255d60  game/ai/camera/TweenMenuCameraState.cpp:39
struct TweenMenuCameraState
{
    char pad0[0x18];
    char* rCamera; // +0x18
    char pad20[0x18];
    float fInitialFOV; // +0x38
    char pad3C[0x10];
    uint32_t fCurrentAddedFOV; // +0x4C
    float fTargetAddedFOV; // +0x50
    char bEndingState; // +0x54
};

float PlayerCamera_GetDefaultFOV(char*);
extern char* NiPoint2_ZERO;
extern float fTweenCamZoomFOVMod_uValue_str;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
float TweenMenuCameraState_Begin(char* self)
{
    TweenMenuCameraState* pThis = reinterpret_cast<TweenMenuCameraState*>(self);
    pThis->bEndingState = 0;
    char* value1 = pThis->rCamera;
    float result2 = PlayerCamera_GetDefaultFOV(value1);
    pThis->fCurrentAddedFOV = 0;
    pThis->fInitialFOV = result2;
    float value3 = fTweenCamZoomFOVMod_uValue_str;
    pThis->fTargetAddedFOV = value3;
    char* value4 = NiPoint2_ZERO;
    *reinterpret_cast<char**>((self + 0x3C)) = value4;
    char* value5 = NiPoint2_ZERO;
    *reinterpret_cast<char**>((self + 0x44)) = value5;
    return result2;
}

// @f4 0x141255dc0  game/ai/camera/TweenMenuCameraState.cpp:51
namespace ns_TweenMenuCameraState_End {
// Ends the tween menu camera state: the camera's world field of view returns to the value saved at +0x38.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

// Private stand-ins until include/ has the types.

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
    float fInitialFOV;   // 038
};

void TweenMenuCameraState::End()
{
    static_cast<PlayerCamera*>(camera)->worldFOV = fInitialFOV;
}
}   // namespace ns_TweenMenuCameraState_End

// @f4 0x141255f40  game/ai/camera/TweenMenuCameraState.cpp:90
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
class LocalTweenMenuCameraState {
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
    virtual void TweenMenuCameraState_GetRotation(Quat* arRotation);

    char pad[0x20];
    Quat InitialRotation;
    float fInitialFOV;
    float CurrentAddedRot_x;
    float CurrentAddedRot_y;
};

void LocalTweenMenuCameraState::TweenMenuCameraState_GetRotation(Quat* arRotation)
{
    Quat offset;
    NiQuaternion_FromEulerAnglesXYZ(&offset, CurrentAddedRot_x, 0.0f, CurrentAddedRot_y);
    Quat q = InitialRotation;
    Quat r = *NiQuaternion_operator_mul_assign(&q, &offset);
    *arRotation = r;
}

// @f4 0x1412560f0  game/ai/camera/TweenMenuCameraState.cpp:182
extern char* NiPoint2_ZERO;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void TweenMenuCameraState_ZoomInAndCloseCamera(char* self)
{
    TweenMenuCameraState* pThis = reinterpret_cast<TweenMenuCameraState*>(self);
    uint8_t value1 = pThis->bEndingState;
    if (value1 == 0) {
        char* value2 = NiPoint2_ZERO;
        reinterpret_cast<uint32_t&>(pThis->fTargetAddedFOV) = 0;
        pThis->bEndingState = 1;
        *reinterpret_cast<char**>((self + 0x44)) = value2;
    }
}

// @f4 0x141256290
namespace ns_TweenMenuCameraState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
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

// @f4 0x142ac5f60  bscore/bscoremath.h:44
extern float DEG_TO_RAD_TweenMenuCameraState;
extern float DEG_1_TweenMenuCameraState;

void init_DEG_1_TweenMenuCameraState()
{
    DEG_1_TweenMenuCameraState = DEG_TO_RAD_TweenMenuCameraState;
}

// @f4 0x142ac5f80  bscore/bscoremath.h:49
extern float DEG_1_TweenMenuCameraState;
extern float DEG_45_TweenMenuCameraState;

void init_DEG_45_TweenMenuCameraState()
{
	DEG_45_TweenMenuCameraState = 45.0f * DEG_1_TweenMenuCameraState;
}
