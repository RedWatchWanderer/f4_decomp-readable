// Functions of bspathfinding/IMovementState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424cc000
namespace ns_NullMovementState_DoGetMovementPitch {
float NullMovementState_DoGetMovementPitch()
{
    return 0.0f;
}
}   // namespace ns_NullMovementState_DoGetMovementPitch

// @f4 0x1424cc010
namespace ns_NullMovementState_DoGetLookingHeight {
float NullMovementState_DoGetLookingHeight()
{
    return 0.0f;
}
}   // namespace ns_NullMovementState_DoGetLookingHeight

// @f4 0x1424cc020
namespace ns_NullMovementState_DoGetPathingRadius {
// Always returns zero.
float NullMovementState_DoGetPathingRadius()
{
    return 0.0f;
}
}   // namespace ns_NullMovementState_DoGetPathingRadius

// @f4 0x1424cc030
namespace ns_NullMovementState_DoMakeDefaultMovementParameters {
class NullMovementState;

bool NullMovementState_DoMakeDefaultMovementParameters(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoMakeDefaultMovementParameters

// @f4 0x1424cc040
namespace ns_NullMovementState_DoGetDefaultMovementParameters {
extern int defaultMovementParametersS_uiRefCount_IMovementState;
extern int defaultMovementParametersS_MaxRotationSpeedMult_x_IMovementState;
extern int defaultMovementParametersS_MaxRotationSpeedMult_y_IMovementState;
extern int defaultMovementParametersS_MaxRotationSpeedMult_z_IMovementState;
extern int defaultMovementParametersS_fMaxSpeed_IMovementState;
extern int defaultMovementParametersS_fAcceleration_IMovementState;
extern int defaultMovementParametersS_fDeceleration_IMovementState;
extern int defaultMovementParametersS_fAngleAcceleration_IMovementState;
extern int S4_IMovementState;
extern unsigned char MovementParameters_vftable[];
extern void* defaultMovementParametersS_IMovementState;
void* atexit_atonexit(void (*)());
void atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS();

void* NullMovementState_DoGetDefaultMovementParameters()
{
    if ((S4_IMovementState & 1) == 0)
    {
        defaultMovementParametersS_uiRefCount_IMovementState = 0;
        S4_IMovementState = S4_IMovementState | 1;
        defaultMovementParametersS_MaxRotationSpeedMult_x_IMovementState = 0x3f800000;
        defaultMovementParametersS_MaxRotationSpeedMult_y_IMovementState = 0x3f800000;
        defaultMovementParametersS_MaxRotationSpeedMult_z_IMovementState = 0x3f800000;
        defaultMovementParametersS_fMaxSpeed_IMovementState = 0x3f800000;
        defaultMovementParametersS_IMovementState = MovementParameters_vftable;
        defaultMovementParametersS_fAcceleration_IMovementState = 0x3f800000;
        defaultMovementParametersS_fDeceleration_IMovementState = 0x3f800000;
        defaultMovementParametersS_fAngleAcceleration_IMovementState = 0x3f800000;
        atexit_atonexit(atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS);
    }
    return &defaultMovementParametersS_IMovementState;
}
}   // namespace ns_NullMovementState_DoGetDefaultMovementParameters

// @f4 0x1424cc0e0
namespace ns_NullMovementState_DoGetFlightAngleGain {
float NullMovementState_DoGetFlightAngleGain()
{
    return 0.0f;
}
}   // namespace ns_NullMovementState_DoGetFlightAngleGain

// @f4 0x1424cc0f0
namespace ns_NullMovementState_DoGetCharacterState {
class NullMovementState;

int NullMovementState_DoGetCharacterState(const NullMovementState*)
{
    return 0;
}
}   // namespace ns_NullMovementState_DoGetCharacterState

// @f4 0x1424cc100
namespace ns_NullMovementState_DoGetUseVelocityObstacles {
class NullMovementState;

bool NullMovementState_DoGetUseVelocityObstacles(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetUseVelocityObstacles

// @f4 0x1424cc110
namespace ns_NullMovementState_DoGetCollisionFilter {
class NullMovementState;

int NullMovementState_DoGetCollisionFilter(const NullMovementState*)
{
    return 0;
}
}   // namespace ns_NullMovementState_DoGetCollisionFilter

// @f4 0x1424cc120
namespace ns_NullMovementState_DoCanRotate {
class NullMovementState;

bool NullMovementState_DoCanRotate(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoCanRotate

// @f4 0x1424cc130
namespace ns_NullMovementState_DoUpdatePathingRequest {
class NullMovementState;

bool NullMovementState_DoUpdatePathingRequest(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoUpdatePathingRequest

// @f4 0x1424cc140
namespace ns_NullMovementState_DoGetFaceTargetSource {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetFaceTargetSource(NiPoint3& location, NiPoint3& orientation) const
{
}
}   // namespace ns_NullMovementState_DoGetFaceTargetSource

// @f4 0x1424cc150
namespace ns_NullMovementState_DoGetFaceTargetAllowRoll {
class NullMovementState;

bool NullMovementState_DoGetFaceTargetAllowRoll(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetFaceTargetAllowRoll

// @f4 0x1424cc160
namespace ns_NullMovementState_DoShouldDecelerateToStop {
class NullMovementState;

bool NullMovementState_DoShouldDecelerateToStop(const NullMovementState*)
{
    return true;
}
}   // namespace ns_NullMovementState_DoShouldDecelerateToStop

// @f4 0x1424cc170
namespace ns_NullMovementState_DoGetMaxAngles {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetMaxAngles(NiPoint3& maxAngles) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetMaxAngles(NiPoint3& maxAngles) const
{
}
}   // namespace ns_NullMovementState_DoGetMaxAngles

// @f4 0x1424cc180
namespace ns_NullMovementState_DoGetLookingLocation {
class NiPoint3;

class NullMovementState {
public:
    virtual void DoGetLookingLocation(NiPoint3& location) const;
};

// src: RTTI identifies the owner. The modding community documents this IMovementState slot.
void NullMovementState::DoGetLookingLocation(NiPoint3& location) const
{
}
}   // namespace ns_NullMovementState_DoGetLookingLocation

// @f4 0x1424cc190
namespace ns_NullMovementState_DoGetSprinting {
class NullMovementState;

bool NullMovementState_DoGetSprinting(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoGetSprinting

// @f4 0x1424cc1a0
namespace ns_NullMovementState_DoIsHovering {
class NullMovementState;

bool NullMovementState_DoIsHovering(const NullMovementState*)
{
    return false;
}
}   // namespace ns_NullMovementState_DoIsHovering

// @f4 0x1424cc1b0
namespace ns_MovementStateTransformOverride_DoGetNumericID {
struct MovementStateTarget;

struct MovementStateTarget {
    virtual void Unused0();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 1 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 1 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetNumericID(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetNumericID

// @f4 0x1424cc1e0
namespace ns_MovementStateTransformOverride_DoGetCurrentMaxSpeeds {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Forward(void* argument);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 10 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 10 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetCurrentMaxSpeeds(MovementState* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace ns_MovementStateTransformOverride_DoGetCurrentMaxSpeeds

// @f4 0x1424cc210
namespace ns_MovementStateTransformOverride_DoGetMovementRadius {
struct MovementStateTarget;

struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 11 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 11 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementRadius(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementRadius

// @f4 0x1424cc240
namespace ns_MovementStateTransformOverride_DoGetMovementWidth {
struct MovementStateTarget;

struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 12 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 12 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementWidth(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementWidth

// @f4 0x1424cc270
namespace ns_MovementStateTransformOverride_DoGetMovementLength {
struct MovementStateTarget;

struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 13 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 13 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementLength(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementLength

// @f4 0x1424cc2a0
namespace ns_MovementStateTransformOverride_DoGetMovementHeight {
struct MovementStateTarget;

struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 14 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 14 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementHeight(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementHeight

// @f4 0x1424cc2d0
namespace ns_MovementStateTransformOverride_DoGetMovementPitch {
struct MovementStateTarget;

struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 15 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 15 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetMovementPitch(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetMovementPitch

// @f4 0x1424cc300
namespace ns_MovementStateTransformOverride_DoGetLookingHeight {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 16 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 16 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetLookingHeight(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetLookingHeight

// @f4 0x1424cc330
namespace ns_MovementStateTransformOverride_DoGetPathingRadius {
struct Result {
	virtual void R0();
	virtual void R1();
	virtual void R2();
	virtual void R3();
	virtual void R4();
	virtual void R5();
	virtual void R6();
	virtual void R7();
	virtual void R8();
	virtual void R9();
	virtual void R10();
	virtual void R11();
	virtual void R12();
	virtual void R13();
	virtual void R14();
	virtual void R15();
	virtual void R16();
	virtual void* Forward();
};

struct Target {
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void* V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual Result* V33();

	void* MovementStateTransformOverride_DoGetPathingRadius();
};

void* Target::MovementStateTransformOverride_DoGetPathingRadius()
{
	Result* r = V33();
	return r->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetPathingRadius

// @f4 0x1424cc360
namespace ns_MovementStateTransformOverride_DoMakeDefaultMovementParameters {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Forward(void* argument);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 18 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 18 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoMakeDefaultMovementParameters(MovementState* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace ns_MovementStateTransformOverride_DoMakeDefaultMovementParameters

// @f4 0x1424cc390
namespace ns_MovementStateTransformOverride_DoGetDefaultMovementParameters {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 19 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 19 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetDefaultMovementParameters(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetDefaultMovementParameters

// @f4 0x1424cc3c0
namespace ns_MovementStateTransformOverride_DoGetFlightAngleGain {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 20 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 20 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetFlightAngleGain(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetFlightAngleGain

// @f4 0x1424cc3f0
namespace ns_MovementStateTransformOverride_DoGetCharacterState {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 21 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 21 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetCharacterState(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetCharacterState

// @f4 0x1424cc420
namespace ns_MovementStateTransformOverride_DoGetUseVelocityObstacles {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 22 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 22 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetUseVelocityObstacles(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetUseVelocityObstacles

// @f4 0x1424cc450
namespace ns_MovementStateTransformOverride_DoGetPathingLocation {
struct Position {
    float x;
    float y;
    float z;
};

struct Location;
struct SpatialObject;

struct LocationProvider {
    virtual void Destroy();
    virtual void Reset();
    virtual void Describe(Location* location);
};

struct SpatialDispatch {
    void* objectMethods[3];
    void (*readPosition)(SpatialObject*, Position*);
    void* geometryMethods[29];
    LocationProvider* (*getLocationProvider)(SpatialObject*);
};

struct SpatialObject {
    const SpatialDispatch* dispatch;
};

void BSPathingLocation_SetLocation(Location*, const Position*);

void MovementStateTransformOverride_DoGetPathingLocation(SpatialObject* object, Location* location)
{
    LocationProvider* provider = object->dispatch->getLocationProvider(object);
    provider->Describe(location);
    Position position;
    object->dispatch->readPosition(object, &position);
    BSPathingLocation_SetLocation(location, &position);
}
}   // namespace ns_MovementStateTransformOverride_DoGetPathingLocation

// @f4 0x1424cc4b0
namespace ns_MovementStateTransformOverride_DoGetCollisionFilter {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 23 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 23 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetCollisionFilter(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetCollisionFilter

// @f4 0x1424cc4e0
namespace ns_MovementStateTransformOverride_DoCanRotate {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 24 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 24 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoCanRotate(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoCanRotate

// @f4 0x1424cc510
namespace ns_MovementStateTransformOverride_DoUpdatePathingRequest {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Forward(void* argument);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 25 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 25 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoUpdatePathingRequest(MovementState* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace ns_MovementStateTransformOverride_DoUpdatePathingRequest

// @f4 0x1424cc540
namespace ns_MovementStateTransformOverride_DoGetFaceTargetSource {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Forward(void* first, void* second);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 26 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its two arguments to virtual function 26 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetFaceTargetSource(MovementState* state, void* first, void* second)
{
    state->GetTarget()->Forward(first, second);
}
}   // namespace ns_MovementStateTransformOverride_DoGetFaceTargetSource

// @f4 0x1424cc580
namespace ns_MovementStateTransformOverride_DoGetFaceTargetAllowRoll {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 27 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 27 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetFaceTargetAllowRoll(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetFaceTargetAllowRoll

// @f4 0x1424cc5b0
namespace ns_MovementStateTransformOverride_DoShouldDecelerateToStop {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Forward(float value, void* argument);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 28 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call with its float and pointer arguments to virtual function 28 of
// the object the state's virtual function 33 returns.
void MovementStateTransformOverride_DoShouldDecelerateToStop(MovementState* state, float value, void* argument)
{
    state->GetTarget()->Forward(value, argument);
}
}   // namespace ns_MovementStateTransformOverride_DoShouldDecelerateToStop

// @f4 0x1424cc5f0
namespace ns_MovementStateTransformOverride_DoGetMaxAngles {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Forward(void* argument);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 29 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 29 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetMaxAngles(MovementState* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace ns_MovementStateTransformOverride_DoGetMaxAngles

// @f4 0x1424cc620
namespace ns_MovementStateTransformOverride_DoGetLookingLocation {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Forward(void* argument);
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 30 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call and its argument to virtual function 30 of the object the
// state's virtual function 33 returns.
void MovementStateTransformOverride_DoGetLookingLocation(MovementState* state, void* argument)
{
    state->GetTarget()->Forward(argument);
}
}   // namespace ns_MovementStateTransformOverride_DoGetLookingLocation

// @f4 0x1424cc650
namespace ns_MovementStateTransformOverride_DoGetSprinting {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 31 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 31 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoGetSprinting(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoGetSprinting

// @f4 0x1424cc680
namespace ns_MovementStateTransformOverride_DoIsHovering {
struct MovementStateTarget {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Forward();
};

struct MovementState {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual MovementStateTarget* GetTarget();
};

// src: RTTI (slot 32 of the vtables of MovementStateTweener, MovementStateFollowPath and MovementStateTransformOverride);
// the function's name is not known. Forwards the call to virtual function 32 of the object the state's virtual
// function 33 returns.
void MovementStateTransformOverride_DoIsHovering(MovementState* state)
{
    state->GetTarget()->Forward();
}
}   // namespace ns_MovementStateTransformOverride_DoIsHovering

// @f4 0x142b391c0
namespace ns_init_DEG_15_IMovementState {
extern float DEG_1_IMovementState;
extern float real_41700000;
extern float DEG_15_IMovementState;

void init_DEG_15_IMovementState()
{
	DEG_15_IMovementState = real_41700000 * DEG_1_IMovementState;
}
}   // namespace ns_init_DEG_15_IMovementState

// @f4 0x142b391e0
namespace ns_init_DEG_1_IMovementState {
extern float DEG_TO_RAD_IMovementState;
extern float DEG_1_IMovementState;

void init_DEG_1_IMovementState()
{
    DEG_1_IMovementState = DEG_TO_RAD_IMovementState;
}
}   // namespace ns_init_DEG_1_IMovementState

// @f4 0x142b39200
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IMovementState {
extern float DEG_15_IMovementState;
extern float fMaxAngleToConsiderForwardC_IMovementState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_IMovementState()
{
    fMaxAngleToConsiderForwardC_IMovementState = DEG_15_IMovementState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_IMovementState

// @f4 0x142b39220
namespace ns_init_Movement_Constants_fSmallAngleS_IMovementState {
extern float DEG_1_IMovementState;
extern float fSmallAngleS_IMovementState;

void init_Movement_Constants_fSmallAngleS_IMovementState()
{
    fSmallAngleS_IMovementState = DEG_1_IMovementState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_IMovementState

// @f4 0x142b39240
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IMovementState {
extern float DEG_1_IMovementState;
extern float fSmallAngleSpeedS_IMovementState;

void init_Movement_Constants_fSmallAngleSpeedS_IMovementState()
{
    fSmallAngleSpeedS_IMovementState = DEG_1_IMovementState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_IMovementState

// @f4 0x142c021c0
namespace ns_atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IMovementParameters_vftable[];
extern unsigned char defaultMovementParametersS_uiRefCount_IMovementState[];
extern void* defaultMovementParametersS_IMovementState;
void BSIntrusiveRefCounted_dtor(void*);

void atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS()
{
    defaultMovementParametersS_IMovementState = IMovementParameters_vftable;
    BSIntrusiveRefCounted_dtor(defaultMovementParametersS_uiRefCount_IMovementState);
}
}   // namespace ns_atexit_NullMovementState_DoGetDefaultMovementParameters_defaultMovementParametersS
