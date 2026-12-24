// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include <cstddef>
#include "Setting.h"
#include "havok_base.h"
#include <atomic>
#include <cstdint>
#include <xmmintrin.h>
#include <new>
#include <windows.h>
#include <stddef.h>
#include <float.h>

// @f4 0x1412489b0
namespace ns_PlayerCamera_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCamera_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PlayerCamera_lambda_3917b636_operator_call

// @f4 0x141248a00
namespace ns_PlayerCamera_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCamera_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCamera_lambda_4b841932_operator_call

// @f4 0x141249a10
namespace ns_PlayerCamera_UpdateFreeCamera {
void TESCamera_Update();

void PlayerCamera_UpdateFreeCamera(void)
{
    TESCamera_Update();
    return;
}
}   // namespace ns_PlayerCamera_UpdateFreeCamera

// @f4 0x141249a20
namespace ns_PlayerCamera_PerformInputProcessing {
class InputEvent {
public:
    virtual ~InputEvent();
    uint32_t eDevice;
    int32_t _DeviceID;
    int32_t eEventType;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    uint32_t eHandled;
};

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    uint8_t unk08;
    virtual void OnKinectEvent(const InputEvent* apEvent);
    virtual void OnDeviceConnectEvent(const InputEvent* apEvent);
    virtual void OnThumbstickEvent(const InputEvent* apEvent);
    virtual void OnCursorMoveEvent(const InputEvent* apEvent);
    virtual void OnMouseMoveEvent(const InputEvent* apEvent);
    virtual void OnCharEvent(const InputEvent* apEvent);
    virtual void OnButtonEvent(const InputEvent* apEvent);
    void HandleInputEvent(const InputEvent* apEvent);
};

class TESCamera {
public:
    virtual ~TESCamera();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    BSInputEventUser* pCurrentState;  // +0x28
    uint64_t unk30;
};

class BSInputEventReceiver {
public:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

class PlayerCamera : public TESCamera, public BSInputEventReceiver {
public:
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    BSInputEventUser* pCameraState3;  // +0xf8 (CameraStatesA[3])
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    float bufferedCameraPosX;
    float bufferedCameraPosY;
    float bufferedCameraPosZ;
    float fHeading;
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;
    bool bAdjustFOV;
    bool bTrailerCameraMode;  // +0x1aa
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
};

// src: PC_PDB_2019 0x141249a20
void PlayerCamera::PerformInputProcessing(const InputEvent* apQueueHead)
{
    if (!pCurrentState || !apQueueHead)
        return;
    for (const InputEvent* ev = apQueueHead; ev; ev = ev->pNext) {
        if (ev->eHandled == 2)
            continue;
        BSInputEventUser* st = pCurrentState;
        if (st->unk08 && st->ShouldHandleEvent(ev)) {
            switch (ev->eEventType) {
            case 0: st->OnButtonEvent(ev); break;
            case 3: st->OnCharEvent(ev); break;
            case 1: st->OnMouseMoveEvent(ev); break;
            case 2: st->OnCursorMoveEvent(ev); break;
            case 4: st->OnThumbstickEvent(ev); break;
            case 5: st->OnDeviceConnectEvent(ev); break;
            case 6: st->OnKinectEvent(ev); break;
            }
        }
        if (bTrailerCameraMode)
            pCameraState3->HandleInputEvent(ev);
    }
}
}   // namespace ns_PlayerCamera_PerformInputProcessing

// @f4 0x141249b50
namespace ns_PlayerCamera_SetEnabled {
// src: PC_PDB_2019 0x141249b50

extern "C" __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;
extern "C" const float fBS2HkScaleSC_PlayerCamera;
extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;

class TESCamera {
public:
    virtual void SetEnabled(bool abEnabled);
};

struct hknpBodyId {
    unsigned int m_value;
};
struct hknpActivationBehavior { enum Enum { ACTIVE = 1 }; };

class hknpBSWorld {
public:
    void setBodyPosition(hknpBodyId id, hkVector4f const& pos, hknpActivationBehavior::Enum activation);
    void setBodyVelocity(hknpBodyId id, hkVector4f const& vel, hkVector4f const& vel2);
};

extern "C" {
void hknpBSWorld_markForWrite(void* p);
void hknpBSWorld_unmarkForWrite(void* p);
void hknpBSWorld_unmarkForRead(void* p);
}

struct PosSource { char m_pad00[0xa0]; float m_x, m_y, m_z; };

class PlayerCamera : public TESCamera {
public:
    char m_pad08[0x18];
    PosSource* m_source;              // 0x20
    char m_pad28[0x120];
    hknpBodyId m_bodyId;              // 0x148
    char m_pad14c[0xc];
    hknpBSWorld* m_world;             // 0x158
    void SetEnabled(bool abEnabled);
};

void PlayerCamera::SetEnabled(bool abEnabled)
{
    TESCamera::SetEnabled(abEnabled);
    if (abEnabled)
        return;

    PosSource* src = m_source;
    if (!src)
        return;
    void* token = m_world;
    if (!token)
        return;
    if (m_bodyId.m_value == 0x7fffffff)
        return;

    int mode = 1;
    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        hknpBSWorld_markForWrite(token);
    }
    else
    {
        token = 0;
        mode = 2;
    }

    struct Vec4 { float x, y, z, w; } pos;
    float s = fBS2HkScaleSC_PlayerCamera;
    pos.x = s * src->m_x;
    pos.y = s * src->m_y;
    pos.z = s * src->m_z;
    pos.w = 0.0f;
    m_world->setBodyPosition(m_bodyId, *(hkVector4f const*)&pos, hknpActivationBehavior::ACTIVE);
    m_world->setBodyVelocity(m_bodyId, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);

    if (token)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(token);
        else
            hknpBSWorld_unmarkForWrite(token);
    }
}
}   // namespace ns_PlayerCamera_SetEnabled

// @f4 0x141249c90
namespace ns_PlayerCamera_ProcessEvent_IdleInputEvent {
// src: reasoned layout from this function: the UI's open-menu count at +0x1E0
struct PlayerCameraUIView {
    uint8_t unk000[0x1e0];
    uint32_t unk1E0;   // 1E0
};

// src: reasoned layout from this function: the player camera singleton (two targets compared)
struct PlayerCameraTargetsView {
    uint8_t unk00[0x28];
    void* unk28;       // 28
    uint8_t unk30[0xc8];
    void* unkF8;       // F8
};

// src: RTTI (PlayerCamera's event-sink base at +0x48); fields from this function
struct PlayerCameraSinkView {
    uint8_t unk000[0x15c];
    bool unk15C;       // 15C
};

class PlayerCamera;
class PlayerTutorialManager;
extern PlayerCameraUIView* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;          // the UI
extern PlayerCameraTargetsView* BSTSingletonSDMBase_pinstanceS_PlayerCamera;     // the player camera
extern PlayerTutorialManager* BSTSingletonSDMBase_pinstanceS_PlayerControls;       // the manager asked first
bool PlayerControls_QAllowChangePOV(PlayerTutorialManager* manager);  // whether the change may happen
void PlayerCamera_StartAutoVanityMode(PlayerCamera* camera);            // the camera's update on the event
void PlayerCamera_StopAutoVanityMode(PlayerCamera* camera);            // the camera's update when the event is off

// src: RTTI (slot 1 of PlayerCamera's vtable for its event-sink base at +0x48); the function's name is not known.
// Runs the off update for a cleared event; otherwise, with +0x15C set, the manager agreeing, the two camera targets
// not the same and no menus open, runs the camera's update. Continues the event chain (0).
uint32_t PlayerCamera_ProcessEvent_IdleInputEvent(PlayerCameraSinkView* sink, const bool* event)
{
    if (*event) {
        if (sink->unk15C && PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls)) {
            PlayerCameraTargetsView* targets = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
            if ((!targets->unk28 || targets->unk28 != targets->unkF8) && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk1E0 <= 0) {
                PlayerCamera_StartAutoVanityMode(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
            }
        }
    } else {
        PlayerCamera_StopAutoVanityMode(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
    }
    return 0;
}
}   // namespace ns_PlayerCamera_ProcessEvent_IdleInputEvent

// @f4 0x141249d10
namespace ns_PlayerCamera_ProcessEvent_UserEventEnabledEvent {
uint64_t PlayerCamera_StopAutoVanityMode(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;

uint32_t PlayerCamera_ProcessEvent_UserEventEnabledEvent(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    if ((value1 & 0x20) == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    if ((value2 & 0x20) != 0) {
        return 0;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    PlayerCamera_StopAutoVanityMode(value3);
    return 0;
}
}   // namespace ns_PlayerCamera_ProcessEvent_UserEventEnabledEvent

// @f4 0x141249d40
namespace ns_PlayerCamera_ProcessEvent_OtherEventEnabledEvent {
uint64_t PlayerCamera_StopAutoVanityMode(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;

uint32_t PlayerCamera_ProcessEvent_OtherEventEnabledEvent(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    if ((value1 & 8) == 0) {
        return 0;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arg2);
    if ((value2 & 8) != 0) {
        return 0;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    PlayerCamera_StopAutoVanityMode(value3);
    return 0;
}
}   // namespace ns_PlayerCamera_ProcessEvent_OtherEventEnabledEvent

// @f4 0x141249f70
namespace ns_PlayerCamera_Get1stPersonCameraPosition {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float PlayerCamera_Get1stPersonCameraPosition(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
    if (value1 != 0) {
        char* value5 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[13](value1);
    }
    float value2 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arg1) = value2;
    float value3 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((arg1 + 0x4)) = value3;
    float value4 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((arg1 + 0x8)) = value4;
    return value4;
}
}   // namespace ns_PlayerCamera_Get1stPersonCameraPosition

// @f4 0x141249fb0
namespace ns_PlayerCamera_Get1stPersonGeometryOffset {
struct Object {
    char pad00[0xe0];
    void* child;       // e0
    void PlayerCamera_Get1stPersonGeometryOffset(float* out);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void FirstPersonState_GetGeometryOffset(void* child, float* out);

void Object::PlayerCamera_Get1stPersonGeometryOffset(float* out)
{
    void* c = child;
    if (c) {
        FirstPersonState_GetGeometryOffset(c, out);
        return;
    }
    out[0] = NiPoint3_ZERO;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_PlayerCamera_Get1stPersonGeometryOffset

// @f4 0x141249ff0
namespace ns_PlayerCamera_Get1stPersonDampeningOffset {
// src: reasoned name (sibling accessors at 0x141249f70/0x141249fb0 read the same field)
// A vector (x, y, z) is taken from the object held in the owner's field at 0xe0, or from the three
// module-level defaults when that object is absent.

struct Vector3f {
    float x;
    float y;
    float z;
};

class VectorHolder {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    Vector3f position;   // 0x40
};

class VectorOwner {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    VectorHolder* holder;   // 0xe0

    void PlayerCamera_Get1stPersonDampeningOffset(Vector3f& out);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void VectorOwner::PlayerCamera_Get1stPersonDampeningOffset(Vector3f& out)
{
    if (holder)
        out = holder->position;
    else {
        out.x = NiPoint3_ZERO;
        out.y = NiPoint3_ZERO_y;
        out.z = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_PlayerCamera_Get1stPersonDampeningOffset

// @f4 0x14124a040
namespace ns_PlayerCamera_Get3rdPersonCameraEyeHeight {
struct ScaleSettings;
extern ScaleSettings* pPlayer_2;
extern float fDefaultEyeHeightSC_uValue_str;
float TESObjectREFR_GetScale(ScaleSettings* settings);

struct ScaleData
{
    uint8_t scaleState[0x68];
    float multiplier;
};

struct ScaleSource
{
    uint8_t sourceState[0xd0];
    ScaleData* scale;
};

struct ScaledObject
{
    uint8_t objectState[0x120];
    ScaleSource* source;

    float PlayerCamera_Get3rdPersonCameraEyeHeight() const;
};

float ScaledObject::PlayerCamera_Get3rdPersonCameraEyeHeight() const
{
    if (source)
    {
        const ScaleData* scale = source->scale;
        if (scale)
            return TESObjectREFR_GetScale(pPlayer_2) * scale->multiplier;
    }
    return fDefaultEyeHeightSC_uValue_str;
}
}   // namespace ns_PlayerCamera_Get3rdPersonCameraEyeHeight

// @f4 0x14124a190
namespace ns_PlayerCamera_Set1stPerson {
extern void* pPlayer_2;
extern uint32_t hPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

bool Actor_IsOnMount(void* arg);
uint32_t* Actor_GetMountHandle(void* arg, uint32_t* out);
bool PlayerControls_QAllowChangePOV(void* arg);
bool PlayerCharacter_TryDialogueCamera(void* arg, uint8_t flag, int zero);
void TESCamera_SetState(void* self, void* arg);

struct Object {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x34];
    uint32_t unk64;
    uint8_t unk68[0x78];
    void* unkE0;
};

void PlayerCamera_Set1stPerson(Object* self)
{
    if (Actor_IsOnMount(pPlayer_2))
    {
        uint32_t value;
        uint32_t* result = Actor_GetMountHandle(pPlayer_2, &value);
        if (self->unk64 == *result)
            self->unk64 = hPlayer_2;
    }

    if (self->unk64 == hPlayer_2)
    {
        void* p = self->unk28;
        if (p == 0 || p != self->unkE0)
        {
            if (PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls))
            {
                if (!PlayerCharacter_TryDialogueCamera(pPlayer_2, 1, 0))
                {
                    TESCamera_SetState(self, self->unkE0);
                }
            }
        }
    }
}
}   // namespace ns_PlayerCamera_Set1stPerson

// @f4 0x14124a230
namespace ns_PlayerCamera_Force1stPerson {
struct PlayerCharacter;
struct CombatTarget;
struct ObjectHandle
{
    uint32_t value;
};

struct CombatController
{
    uint64_t controllerState[5];
    CombatTarget* currentTarget;
    uint32_t targetState[13];
    ObjectHandle playerHandle;
    uint64_t behaviorState[15];
    CombatTarget* fallbackTarget;
};

extern PlayerCharacter* pPlayer_2;
extern ObjectHandle hPlayer_2;

bool Actor_IsOnMount(PlayerCharacter* player);
ObjectHandle* Actor_GetMountHandle(PlayerCharacter* player, ObjectHandle* handle);
bool PlayerCharacter_TryDialogueCamera(PlayerCharacter* player, bool checkCombat, bool includePending);
void TESCamera_SetState(CombatController* controller, CombatTarget* target);

void PlayerCamera_Force1stPerson(CombatController* controller)
{
    if (Actor_IsOnMount(pPlayer_2))
    {
        ObjectHandle playerHandle;
        if (controller->playerHandle.value == Actor_GetMountHandle(pPlayer_2, &playerHandle)->value)
            controller->playerHandle = hPlayer_2;
    }

    if (controller->playerHandle.value == hPlayer_2.value)
    {
        CombatTarget* current = controller->currentTarget;
        if ((!current || current != controller->fallbackTarget) &&
            !PlayerCharacter_TryDialogueCamera(pPlayer_2, true, false))
        {
            return TESCamera_SetState(controller, controller->fallbackTarget);
        }
    }
}
}   // namespace ns_PlayerCamera_Force1stPerson

// @f4 0x14124a2c0
namespace ns_PlayerCamera_Init1stPersonCamera3D {
void FirstPersonState_Init3D(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_Init1stPersonCamera3D(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xE0));
    FirstPersonState_Init3D(value1);
    if (arg2 != 0) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x100));
        *reinterpret_cast<char**>((value3 + 0x28)) = arg2;
    }
}
}   // namespace ns_PlayerCamera_Init1stPersonCamera3D

// @f4 0x14124a300
namespace ns_PlayerCamera_Clear1stPersonCamera3D {
struct PlayerCamera_Clear1stPersonCamera3D_Object;
void FirstPersonState_Clear3D(PlayerCamera_Clear1stPersonCamera3D_Object* object);

// Reasoned: hands on the object at 0xe0 when there is one.
struct PlayerCamera_Clear1stPersonCamera3D_Owner
{
    void PlayerCamera_Clear1stPersonCamera3D();

    uint8_t         unk00[0xe0];
    PlayerCamera_Clear1stPersonCamera3D_Object* object; // 0xe0
};

void PlayerCamera_Clear1stPersonCamera3D_Owner::PlayerCamera_Clear1stPersonCamera3D()
{
    if (object)
        FirstPersonState_Clear3D(object);
}
}   // namespace ns_PlayerCamera_Clear1stPersonCamera3D

// @f4 0x14124a320
namespace ns_PlayerCamera_GetSittingRotation {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAtE0Offset60(const float* const* pointers) {
    const float* values = pointers[28];
    if (values) {
        return values[24];
    }
    return 0.0f;
}
}   // namespace ns_PlayerCamera_GetSittingRotation

// @f4 0x14124a340
namespace ns_PlayerCamera_SetSittingRotation {
// PlayerCamera_SetSittingRotation: sets the float at +0x60 of the object held at +0xE0, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    float    value;  // 60
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    Inner* inner;  // E0

    void PlayerCamera_SetSittingRotation(float a_value);
};

void Object::PlayerCamera_SetSittingRotation(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace ns_PlayerCamera_SetSittingRotation

// @f4 0x14124a360
namespace ns_PlayerCamera_SetSittingRotationPitch {
struct CameraOffsets
{
    float horizontal;
    float vertical;
};

struct CameraState
{
    void** dispatch;
    uint32_t references;
    void* camera;
    void* sceneRoot;
    uint32_t stateId;
    uint64_t transitionData[7];
    CameraOffsets offsets;
};

struct CameraRig
{
    uint64_t rigState[24];
    CameraOffsets offsets;
};

struct PlayerCamera
{
    uint64_t cameraSettings[5];
    CameraState* activeState;
    CameraState* states[22];
    CameraState* preferredState;
    void* cameraNodes[7];
    CameraRig* rig;
};

struct CameraController;
extern CameraOffsets NiPoint2_ZERO;
extern CameraController* pPlayer_2;

void Actor_SetLooking(CameraController* controller, float vertical);

void PlayerCamera_SetSittingRotationPitch(PlayerCamera* camera, float horizontal, float vertical)
{
    CameraState* active = camera->activeState;
    if (active)
    {
        CameraState* preferred = camera->preferredState;
        if (camera->activeState == preferred)
        {
            preferred->offsets.horizontal = horizontal;
            preferred->offsets.vertical = vertical;
        }
        else if (camera->activeState && active->stateId >= 8)
        {
            CameraOffsets offsets = NiPoint2_ZERO;
            offsets.horizontal = horizontal;
            camera->rig->offsets = offsets;
            Actor_SetLooking(pPlayer_2, vertical);
        }
    }
}
}   // namespace ns_PlayerCamera_SetSittingRotationPitch

// @f4 0x14124a3d0
namespace ns_PlayerCamera_StartTempForced3rdPerson {
void BSTArray_Add_PlayerCamera_2(char*, char*);
uint32_t TESCamera_SetState(char*, char*);
uint32_t BSTArray_Add_PlayerCamera(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerCamera_StartTempForced3rdPerson(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x120));
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>((arg0 + 0x110));
        if (value1 == value3) {
            return BSTArray_Add_PlayerCamera((arg0 + 0x68), value2);
        }
        BSTArray_Add_PlayerCamera_2((arg0 + 0x68), (arg0 + 0x28));
        return TESCamera_SetState(arg0, value2);
    }
    BSTArray_Add_PlayerCamera_2((arg0 + 0x68), (arg0 + 0x28));
    return TESCamera_SetState(arg0, value2);
}
}   // namespace ns_PlayerCamera_StartTempForced3rdPerson

// @f4 0x14124a440
namespace ns_PlayerCamera_StopTempForced3rdPerson {
struct Info
{
    char pad[0x20];
    int kind;
};

struct Owner
{
    char pad[0x28];
    Info* info;

    void* PlayerCamera_StopTempForced3rdPerson();
};

void* PlayerCamera_PopState(Owner* self);
void* TESCamera_SetState(Owner* self, void* arg);

void* Owner::PlayerCamera_StopTempForced3rdPerson()
{
    void* r = PlayerCamera_PopState(this);
    if (info && info->kind == 8)
        return TESCamera_SetState(this, r);
    return r;
}
}   // namespace ns_PlayerCamera_StopTempForced3rdPerson

// @f4 0x14124a480
namespace ns_PlayerCamera_Set3rdPerson {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;     // PlayerControls singleton
extern PlayerCharacter* pPlayer_2;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a480
void PlayerCamera::Set3rdPerson()
{
    if (!IsInThirdPerson() && BSTSingletonSDMBase_pinstanceS_PlayerControls->QAllowChangePOV() && !pPlayer_2->TryDialogueCamera(true, false)) {
        if (pPlayer_2->IsOnMount())
            hCameraTarget = pPlayer_2->GetMountHandle();
        ThirdPersonState* pThirdPersonState = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pThirdPersonState->InitTransition(true);
        SetCameraState(pThirdPersonState);
    }
}
}   // namespace ns_PlayerCamera_Set3rdPerson

// @f4 0x14124a520
namespace ns_PlayerCamera_Force3rdPerson {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class BSFixedString;
namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }

class UI {
public:
    bool GetMenuOpen(const BSFixedString& arMenuName);
};

class TaskQueueInterface {
public:
    void QueueCullPlayerGeometry(bool abCull, bool abImmediate);
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerCharacter* pPlayer_2;    // PlayerCharacter singleton
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                  // UI::pinstanceS
extern TaskQueueInterface* TaskQueueInterface_pInstance;  // TaskQueueInterface singleton

// src: PC_PDB_2019 0x14124a520
void PlayerCamera::Force3rdPerson()
{
    if (!IsInThirdPerson() && !pPlayer_2->TryDialogueCamera(true, false)) {
        if (!bPipboyMode) {
            UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
                bPipboyMode = true;
                TaskQueueInterface_pInstance->QueueCullPlayerGeometry(true, false);
                return;
            }
        }
        if (pPlayer_2->IsOnMount())
            hCameraTarget = pPlayer_2->GetMountHandle();
        ThirdPersonState* pThirdPersonState = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pThirdPersonState->InitTransition(false);
        SetCameraState(pThirdPersonState);
    }
}
}   // namespace ns_PlayerCamera_Force3rdPerson

// @f4 0x14124a600
namespace ns_PlayerCamera_Init3rdPersonCamera3D {
struct Receiver;

void ThirdPersonState_Init3D(void* target, void* arg);

struct Dispatcher {
    uint8_t unk000[0x118];
    void* primary;
    void* slots[5];
};

void PlayerCamera_Init3rdPersonCamera3D(Dispatcher* self, void* arg)
{
    for (int i = 0; i < 5; ++i)
        ThirdPersonState_Init3D(self->slots[i], arg);
    ThirdPersonState_Init3D(self->primary, arg);
}
}   // namespace ns_PlayerCamera_Init3rdPersonCamera3D

// @f4 0x14124a670
namespace ns_PlayerCamera_QFreeRotationMode {
// The node's vtable; the ready query is at +0x90.  src: reasoned name
struct ReadyVtbl {
    void* m_pad000[18];
    bool (*IsReady)(void* self);   // +0x90
};

// The node being tested.  src: reasoned name
struct ReadyNode {
    ReadyVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x18];
    uint32_t m_uField20;   // +0x20
};

// The object holding the node.  src: reasoned name
struct ReadyOwner {
    uint8_t m_pad00[0x28];
    ReadyNode* m_pField28;   // +0x28
};

// Tells whether the node is usable.  src: reasoned name
uint8_t PlayerCamera_QFreeRotationMode(ReadyOwner* self)
{
    ReadyNode* pNode = self->m_pField28;

    if (pNode) {
        int nReady = pNode->m_uField20 >= 8;

        if ((uint8_t)nReady == 0)
            return (uint8_t)nReady;

        if (pNode->m_pVTable->IsReady(pNode))
            return 1;
    }

    return 0;
}
}   // namespace ns_PlayerCamera_QFreeRotationMode

// @f4 0x14124a6b0
namespace ns_PlayerCamera_Get3rdPersonShoulderOffset {
extern "C" void ThirdPersonState_GetShoulderOffset(void* self, void* out);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct Obj {
    uint8_t unk00[0x120];
    void* ptr120;
};

extern "C" void PlayerCamera_Get3rdPersonShoulderOffset(Obj* self, float* out)
{
    if (self->ptr120 != nullptr) {
        ThirdPersonState_GetShoulderOffset(self->ptr120, out);
        return;
    }
    out[0] = NiPoint3_ZERO;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_PlayerCamera_Get3rdPersonShoulderOffset

// @f4 0x14124a6f0
namespace ns_PlayerCamera_Get3rdPersonRootOffset {
extern "C" void ThirdPersonState_GetRootOffset(void* self, void* out);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct Obj {
    uint8_t unk00[0x120];
    void* ptr120;
};

extern "C" void PlayerCamera_Get3rdPersonRootOffset(Obj* self, float* out)
{
    if (self->ptr120 != nullptr) {
        ThirdPersonState_GetRootOffset(self->ptr120, out);
        return;
    }
    out[0] = NiPoint3_ZERO;
    out[1] = NiPoint3_ZERO_y;
    out[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_PlayerCamera_Get3rdPersonRootOffset

// @f4 0x14124a730
namespace ns_PlayerCamera_ModFreeRotation {
// src: PC_PDB_2019 0x14124a730

struct NiPoint2
{
	float x;
	float y;
};

class TESCameraState
{
public:
	virtual ~TESCameraState();
	virtual void _vt08();
	virtual void _vt10();
	virtual void _vt18();
	virtual void _vt20();
	virtual void _vt28();
	virtual void _vt30();
	virtual void _vt38();
	virtual void _vt40();
	virtual void _vt48();
	virtual void _vt50();
	virtual void _vt58();
	virtual void _vt60();
	virtual void _vt68();
	virtual void _vt70();
	virtual void _vt78();
	virtual void _vt80();
	virtual void _vt88();
	virtual bool CanModifyFreeRotation();

	TESCameraState* kParentState;
	TESCameraState* kChildState;
	void* kCamera;
	unsigned int eStateType;
	float fMinTimeToLive;
	float fMaxTimeToLive;
	float fBlendInTime;
	float fBlendOutTime;
	float fCurrentBlend;
	float fCurrentTimeInState;
	float fCurrentTimeInStateNormalized;
	float fCurrentTimeOutStateNormalized;
	float fCurrentTimeInStateLast;
	float fCurrentTimeInStateNormalizedLast;
	float fCurrentTimeOutStateNormalizedLast;
	float fCurrentTimeInStateLastLast;
	float fCurrentTimeInStateNormalizedLastLast;
	float fCurrentTimeOutStateNormalizedLastLast;
	float fCurrentTimeInStateLastLastLast;
	float fUnk60;
	float fUnk64;
	float fUnk68;
	float fUnk6C;
	float fUnk70;
	float fUnk74;
	float fUnk78;
	float fUnk7C;
	float fUnk80;
	float fUnk84;
	float fUnk88;
	float fUnk8C;
	float fUnk90;
	float fUnk94;
	float fUnk98;
	float fUnk9C;
	float fUnkA0;
	float fUnkA4;
	float fUnkA8;
	float fUnkAC;
	float fUnkB0;
	float fUnkB4;
	float fUnkB8;
	float fUnkBC;
	NiPoint2 mPosition;
};

class TESCamera
{
public:
	virtual ~TESCamera();

	void* kCameraStates;
	void* kCameraStateList;
	void* kCameraShots;
	void* kCurrentCameraShot;
	TESCameraState* pCameraState;
	void* unk30;
};

struct BSInputEventReceiver
{
	virtual ~BSInputEventReceiver();
	void* unk08;
};

template<class TEvent>
struct BSTEventSink
{
	virtual ~BSTEventSink();
	virtual void Notify(const TEvent* apEvent, void* apSource);
};

struct IdleInputEvent {};
struct UserEventEnabledEvent {};
struct OtherEventEnabledEvent {};

struct BSTSingletonSDMOpStaticBuffer
{
	unsigned int buffer;
};

template<class T, class TOperation>
struct BSTSingletonSDM
{
	TOperation kBuffer;
};

struct BSPointerHandle
{
	unsigned int uiHandle;
};

class PlayerCamera :
	public TESCamera,
	public BSInputEventReceiver,
	public BSTEventSink<IdleInputEvent>,
	public BSTEventSink<UserEventEnabledEvent>,
	public BSTEventSink<OtherEventEnabledEvent>,
	public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>
{
public:
	void ModFreeRotation(const NiPoint2& arMod);

	BSPointerHandle hCameraTarget;
};

void PlayerCamera::ModFreeRotation(const NiPoint2& arMod)
{
	TESCameraState* pState = pCameraState;
	if (pState != NULL) {
		if (pState->eStateType >= 8) {
			if (pState->CanModifyFreeRotation()) {
				TESCameraState* pPos = pCameraState;
				pCameraState->mPosition.x = arMod.x + pCameraState->mPosition.x;
				pPos->mPosition.y = arMod.y + pPos->mPosition.y;
			}
		}
	}
}
}   // namespace ns_PlayerCamera_ModFreeRotation

// @f4 0x14124a7a0
namespace ns_PlayerCamera_ToggleAnimatorMode {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_ToggleAnimatorMode(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x120));
    uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x12C));
    bool value3 = value2 == 0;
    *reinterpret_cast<uint8_t*>((value1 + 0x12C)) = value3;
}
}   // namespace ns_PlayerCamera_ToggleAnimatorMode

// @f4 0x14124a7c0
namespace ns_PlayerCamera_IsCameraDrivingLooking {
struct Target
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

struct Object
{
    uint8_t unknown000[0x28];
    Target* unknown028;
    uint8_t unknown030[0xb0];
    Target* unknown0e0;
    uint8_t unknown0e8[0xc0];
    uint8_t unknown1a8;
};

bool PlayerCamera_IsCameraDrivingLooking(Object* object)
{
    Target* field = object->unknown028;
    Target* other = object->unknown0e0;
    return (field != NULL && field == other && other->unknown080 != 0) ||
           object->unknown1a8 != 0;
}
}   // namespace ns_PlayerCamera_IsCameraDrivingLooking

// @f4 0x14124a800
namespace ns_PlayerCamera_GetCameraNode {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void Force3rdPerson();
    void StopPipboyMode();
    TESCameraState* PopState();

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;     // PlayerControls singleton
extern PlayerCharacter* pPlayer_2;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a800
NiAVObject* PlayerCamera::GetCameraNode() const
{
    NiAVObject* pNode = 0;
    if (IsInThirdPerson())
        pNode = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->pCameraNode;
    return pNode;
}
}   // namespace ns_PlayerCamera_GetCameraNode

// @f4 0x14124a830
namespace ns_PlayerCamera_GetMountStateFreeRotation {
// PlayerCamera_GetMountStateFreeRotation: returns the address of the part at +0xC0 of the object held at +0x130.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00
};

struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    Part part;  // C0
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    Inner* inner;  // 130

    Part* PlayerCamera_GetMountStateFreeRotation();
};

Part* Object::PlayerCamera_GetMountStateFreeRotation()
{
    return &inner->part;
}
}   // namespace ns_PlayerCamera_GetMountStateFreeRotation

// @f4 0x14124a850
namespace ns_PlayerCamera_SetAllowAutoVanityMode {
extern "C" {
    extern uint8_t bDisableAutoVanityMode_G_uValue_str;
}

struct TargetStruct
{
    uint8_t unk00[0x1a4];
    uint8_t unk1a4;
};

extern "C" void PlayerCamera_SetAllowAutoVanityMode(TargetStruct* self, uint8_t flag)
{
    if (flag != 0)
    {
        if (bDisableAutoVanityMode_G_uValue_str == 0)
        {
            self->unk1a4 = 1;
            return;
        }
    }

    self->unk1a4 = 0;
}
}   // namespace ns_PlayerCamera_SetAllowAutoVanityMode

// @f4 0x14124a880
namespace ns_PlayerCamera_ForceAutoVanityMode {
uint64_t SettingHandlerMap_SettingUpdated(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint8_t bDisableAutoVanityMode_G_uValue_str;
extern unsigned char bForceAutoVanityMode_G[];
extern uint8_t bForceAutoVanityMode_G_uValue_str;

uint64_t PlayerCamera_ForceAutoVanityMode(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = bDisableAutoVanityMode_G_uValue_str;
    bForceAutoVanityMode_G_uValue_str = static_cast<uint8_t>(value1 == 0);
    return SettingHandlerMap_SettingUpdated(reinterpret_cast<uintptr_t>(bForceAutoVanityMode_G), arg2, arg3, arg4);
}
}   // namespace ns_PlayerCamera_ForceAutoVanityMode

// @f4 0x14124a8a0
namespace ns_PlayerCamera_StartPipboyMode {
// CameraStates: the PlayerCamera camera-state slots.  src: PDB 1.10.155
enum CameraStates
{
    CS_FIRSTPERSON = 0,
    CS_AUTOVANITY,
    CS_VATS,
    CS_FREE,
    CS_IRONSIGHTS,
    CS_PCTRANSITION,
    CS_TWEEN,
    CS_ANIMATED,
    CS_THIRDPERSON,
    CS_FURNITURE,
    CS_MOUNT,
    CS_BLEEDOUT,
    CS_DIALOGUE,
    CS_COUNT
};

struct TESCamera;

// A camera state object.  src: PDB 1.10.155
class TESCameraState
{
public:
    char pad0[0x18];
    TESCamera* rCamera;          // 0x18
    unsigned int uiID;           // 0x20
};

// src: PDB 1.10.155 BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>
template <typename T>
struct BSTSmartPointer
{
    T* pPtr;
};

// src: PDB 1.10.155
struct TESCamera
{
    void* vftable;                                        // 0x00 TESCamera_vtbl
    float RotationInput[2];                               // 0x08 BSTPoint2<float>
    float TranslationInput[3];                            // 0x10 BSTPoint3<float>
    float fZoomInput;                                     // 0x1C
    void* spCameraRoot;                                   // 0x20 NiPointer<NiNode>
    BSTSmartPointer<TESCameraState> spCurrentState;       // 0x28
    bool bEnabled;                                        // 0x30
    char pad31[7];                                        // 0x31

    void SetCameraState(TESCameraState* cameraState);     // ?SetCameraState@TESCamera@@QEAAXPEAVTESCameraState@@@Z
};

// A 4-byte typed reference handle.  src: PDB 1.10.155 BSPointerHandle
struct ActorHandle
{
    unsigned int iBits;
};

// src: PDB 1.10.155
struct FirstPersonState : TESCameraState
{
    NiPoint3 LastPosition;               // 0x28
    NiPoint3 LastFrameSpringVelocity;    // 0x34
    NiPoint3 DampeningOffset;            // 0x40
    char pad4C[4];                       // 0x4C
    void* p1stPersonCameraObj;           // 0x50
    void* p1stPersonFOVControl;          // 0x58
    float fSittingRotation;              // 0x60
    float fSittingPitch;                 // 0x64
};

struct PlayerCharacter
{
    char pad0[0xe01];
    unsigned __int8 bUnused0 : 1;
    unsigned __int8 bUnused1 : 1;
    unsigned __int8 bUnused2 : 1;
    unsigned __int8 bUnused3 : 1;
    unsigned __int8 bUnused4 : 1;
    unsigned __int8 bUnused5 : 1;
    unsigned __int8 bDialogueCameraConsiderResume : 1;  // 0xE01, bit 6
    unsigned __int8 bUnused7 : 1;
};

// src: PDB 1.10.155
struct PlayerCamera : TESCamera
{
public:
    void StartPipboyMode(bool abForcePipboyModeC);

private:
    TESCameraState* PopState();
    TESCameraState* PushState(CameraStates state);

    char pad38[0x64 - 0x38];                             // 0x38 other bases
    ActorHandle hCameraTarget;                           // 0x64
    char pad68[0xE0 - 0x68];                             // 0x68 TempReturnStatesA
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xE0
    char pad148[0x170 - 0x148];                          // 0x148
    float fFOVAdjustCurrent;                             // 0x170
    float fFOVAdjustTarget;                              // 0x174
    char pad178[0x1AB - 0x178];                          // 0x178
    bool bPipboyMode;                                    // 0x1AB
};

extern PlayerCharacter* pPlayer_2;   // pPlayer.m_pObject  // src: PDB 1.10.155
extern unsigned hPlayer_2;           // hPlayer.iBits  // src: PDB 1.10.155
extern unsigned char ThirdPersonState_bSkipDialogueCamera;      // ThirdPersonState::bSkipDialogueCamera  // src: PDB 1.10.155

extern ActorHandle* Actor_GetMountHandle(PlayerCharacter* self, ActorHandle* out); // Actor::GetMountHandle  // src: PDB 1.10.155

// src: PC_PDB_2019 0x14124a8a0
void PlayerCamera::StartPipboyMode(bool abForcePipboyModeC)
{
    ThirdPersonState_bSkipDialogueCamera = 1;

    fFOVAdjustCurrent = fFOVAdjustTarget = 0.0f;

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_DIALOGUE].pPtr)
    {
        SetCameraState(PopState());
        pPlayer_2->bDialogueCameraConsiderResume = true;
    }

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_FIRSTPERSON].pPtr)
    {
        FirstPersonState* pFirstPerson = (FirstPersonState*)CameraStatesA[CS_FIRSTPERSON].pPtr;
        pFirstPerson->fSittingRotation = pFirstPerson->fSittingPitch = 0.0f;
    }

    bool bThirdPersonOrAbove = false;
    if (spCurrentState.pPtr != nullptr)
        bThirdPersonOrAbove = spCurrentState.pPtr->uiID >= CS_THIRDPERSON;

    unsigned int iBits = hPlayer_2;
    if (hCameraTarget.iBits != iBits)
    {
        ActorHandle mountHandle;
        if (hCameraTarget.iBits != Actor_GetMountHandle(pPlayer_2, &mountHandle)->iBits)
            return;
        iBits = hPlayer_2;
    }

    if (!bThirdPersonOrAbove && !abForcePipboyModeC)
        return;

    if (bThirdPersonOrAbove)
    {
        hCameraTarget.iBits = iBits;
        PushState(CS_FIRSTPERSON);
    }
    bPipboyMode = true;
}
}   // namespace ns_PlayerCamera_StartPipboyMode

// @f4 0x14124a980
namespace ns_PlayerCamera_StopPipboyMode {
class Actor;
class NiAVObject;

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
    uint64_t uiUnk28;    // 0x28
    uint64_t uiUnk30;    // 0x30
    uint64_t uiUnk38;    // 0x38
    uint64_t uiUnk40;    // 0x40
    uint64_t uiUnk48;    // 0x48
    uint64_t uiUnk50;    // 0x50
    uint64_t uiUnk58;    // 0x58
    float fUnk60;        // 0x60
};

class ThirdPersonState : public TESCameraState {
public:
    void InitTransition(bool abToThirdPerson);

    uint64_t uiUnk68;    // 0x68
    uint64_t uiUnk70;    // 0x70
    uint64_t uiUnk78;    // 0x78
    uint64_t uiUnk80;    // 0x80
    uint64_t uiUnk88;    // 0x88
    uint64_t uiUnk90;    // 0x90
    uint64_t uiUnk98;    // 0x98
    uint64_t uiUnkA0;    // 0xa0
    uint64_t uiUnkA8;    // 0xa8
    uint64_t uiUnkB0;    // 0xb0
    uint64_t uiUnkB8;    // 0xb8
    float fFreeRotationX;   // 0xc0
    float fFreeRotationY;   // 0xc4
    uint64_t uiUnkC8;    // 0xc8
    NiAVObject* pCameraNode;   // 0xd0
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arOther) const { return pPtr == arOther.pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    NiAVObject* GetCameraNode() const;
    void Set3rdPerson();
    void Force3rdPerson();
    void StopPipboyMode();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    bool QCameraEquals(unsigned int auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }
private:
    TESCameraState* PopState();
public:

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;   // 0x64
    uint64_t TempReturnStatesData[14];   // 0x68 (BSTSmallArray<BSTSmartPointer<TESCameraState>,13>: buffer)
    unsigned int uiTempReturnStatesSize;   // 0xd8
    unsigned int uiUnkDC;   // 0xdc
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148;   // 0x148
    uint64_t uiUnk150;   // 0x150
    uint64_t uiUnk158;   // 0x158
    unsigned int uiUnk160;   // 0x160
    unsigned int uiUnk164;   // 0x164
    float fWorldFOV;          // 0x168
    float f1stPersonFOV;      // 0x16c
    float fFOVAdjustCurrent;  // 0x170
    float fFOVAdjustTarget;   // 0x174
    float fFOVAdjustPerSec;   // 0x178
    float fFOVAnimatorAdjust; // 0x17c
    float fCollisionDistPercent;   // 0x180
    float fCurPlayerVisible;  // 0x184
    float fBufferedCameraPosX;   // 0x188
    float fBufferedCameraPosY;   // 0x18c
    float fBufferedCameraPosZ;   // 0x190
    float fHeading;           // 0x194
    float fTimeInPitchZero;   // 0x198
    float fOriginalPitchToZero;   // 0x19c
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
    bool bBowZoomedIn;           // 0x1a5
    bool bFreeRotationReady;     // 0x1a6
    bool bCameraPosBuffered;     // 0x1a7
    bool bZeroOutPitch;          // 0x1a8
    bool bAdjustFOV;             // 0x1a9
    bool bTrailerCameraMode;     // 0x1aa
    bool bPipboyMode;            // 0x1ab
    bool bSavedFadeOutCloseActors;   // 0x1ac
};

class PlayerControls {
public:
    bool QAllowChangePOV() const;
};

class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;     // PlayerControls singleton
extern PlayerCharacter* pPlayer_2;    // PlayerCharacter singleton
extern bool ThirdPersonState_bSkipDialogueCamera;

// src: PC_PDB_2019 0x14124a980
void PlayerCamera::StopPipboyMode()
{
    ThirdPersonState_bSkipDialogueCamera = false;
    if (bPipboyMode) {
        if (!uiTempReturnStatesSize)
            Force3rdPerson();
        else
            SetCameraState(PopState());
        if (!QCameraEquals(0)) {
            if (IsInThirdPerson() && pPlayer_2->IsOnMount())
                hCameraTarget = pPlayer_2->GetMountHandle();
            TESCamera::Update();
        }
    }
    bPipboyMode = false;
}
}   // namespace ns_PlayerCamera_StopPipboyMode

// @f4 0x14124aa30
namespace ns_PlayerCamera_StartVATSMode {
extern int32_t hPlayer_2;

bool PlayerCamera_IsInVATSState(char* self);
void DialogueCameraState_SetCameraTranslation(void* target, void** out);
void VATSCameraState_SetCameraTranslation(void* target, void** out);
void BSTArray_Add_PlayerCamera(char* sub, void* value);
void BSTArray_Add_PlayerCamera_2(char* sub, void** link);
void TESCamera_SetState(char* self, void* value);

// Refreshes the object's cached item when its generation counter is current and it is not disabled.
void PlayerCamera_StartVATSMode(char* self) {
    if (*reinterpret_cast<int32_t*>(self + 0x64) != hPlayer_2) {
        return;
    }
    if (PlayerCamera_IsInVATSState(self)) {
        return;
    }
    void* owner = *reinterpret_cast<void**>(self + 0x28);
    void* item[2];
    typedef void (*ItemSlot)(void* self, void** out);
    reinterpret_cast<ItemSlot>((*reinterpret_cast<void***>(owner))[13])(owner, item);
    void* current = *reinterpret_cast<void**>(self + 0x28);
    if (current != nullptr && current == *reinterpret_cast<void**>(self + 0x140)) {
        DialogueCameraState_SetCameraTranslation(*reinterpret_cast<void**>(self + 0x140), item);
    } else {
        VATSCameraState_SetCameraTranslation(*reinterpret_cast<void**>(self + 0xf0), item);
    }
    void* value = *reinterpret_cast<void**>(self + 0xf0);
    current = *reinterpret_cast<void**>(self + 0x28);
    if (current != nullptr && current == *reinterpret_cast<void**>(self + 0x110)) {
        BSTArray_Add_PlayerCamera(self + 0x68, value);
        return;
    }
    BSTArray_Add_PlayerCamera_2(self + 0x68, reinterpret_cast<void**>(self + 0x28));
    TESCamera_SetState(self, value);
}
}   // namespace ns_PlayerCamera_StartVATSMode

// @f4 0x14124ab10
namespace ns_PlayerCamera_ForceVATSMode {
uint8_t PlayerCamera_IsInVATSState();
uint32_t TESCamera_SetState(char*, char*);
extern uint32_t hPlayer_2;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_ForceVATSMode(char* arg0)
{
    uint32_t value1 = hPlayer_2;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg0 + 0x64));
    if (value2 == value1) {
        uint8_t result3 = PlayerCamera_IsInVATSState();
        if (result3 == 0) {
            char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
            TESCamera_SetState(arg0, value4);
        }
        return;
    }
}
}   // namespace ns_PlayerCamera_ForceVATSMode

// @f4 0x14124ab50
namespace ns_PlayerCamera_StopVATSMode {
struct CameraState;
struct CameraController;

extern CameraController* Main_spWorldRoot;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;

void BSShaderUtil_SetCameraFOV_BSSceneGraph(CameraController*, float transition, bool interpolate,
                   uint32_t mode, bool reset);

struct CameraStateStack {
    uint64_t stackState[5];
    CameraState* currentState;
    uint64_t savedStates[22];
    CameraState* defaultState;

    CameraState* PlayerCamera_PopState();
    void TESCamera_SetState(CameraState* state);
    void PlayerCamera_StopVATSMode();
};

void CameraStateStack::PlayerCamera_StopVATSMode()
{
    TESCamera_SetState(PlayerCamera_PopState());
    CameraState* state = currentState;
    float transition = state && state == defaultState ? BSSceneGraph_fDefault1stPersonFOV_uValue_str : BSSceneGraph_fDefaultWorldFOV_uValue_str;
    BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, transition, true, 0, false);
}
}   // namespace ns_PlayerCamera_StopVATSMode

// @f4 0x14124abb0
namespace ns_PlayerCamera_SetSpecialCameraPosition {
uint32_t VATSCameraState_SetCameraTranslation(char*, char*, char*);
uint32_t DialogueCameraState_SetCameraTranslation(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerCamera_SetSpecialCameraPosition(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x140));
        if (value1 == value2) {
            return DialogueCameraState_SetCameraTranslation(value2, arg1, value1);
        }
        char* value3 = *reinterpret_cast<char**>((arg0 + 0xF0));
        return VATSCameraState_SetCameraTranslation(value3, arg1, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
    return VATSCameraState_SetCameraTranslation(value4, arg1, value1);
}
}   // namespace ns_PlayerCamera_SetSpecialCameraPosition

// @f4 0x14124abe0
namespace ns_PlayerCamera_SetSpecialCameraRotation {
uint32_t VATSCameraState_SetCameraRotation(char*, char*);
uint32_t DialogueCameraState_SetCameraRotation(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t PlayerCamera_SetSpecialCameraRotation(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x140));
        if (value1 == value2) {
            return DialogueCameraState_SetCameraRotation(value2, value1);
        }
        char* value3 = *reinterpret_cast<char**>((arg0 + 0xF0));
        return VATSCameraState_SetCameraRotation(value3, value1);
    }
    char* value4 = *reinterpret_cast<char**>((arg0 + 0xF0));
    return VATSCameraState_SetCameraRotation(value4, value1);
}
}   // namespace ns_PlayerCamera_SetSpecialCameraRotation

// @f4 0x14124ac10
namespace ns_PlayerCamera_StartPlayerDeathCamera {
extern "C" uint32_t hPlayer_2;
extern "C" void* pPlayer_2;
extern "C" bool PlayerCamera_IsInVATSState();
extern "C" void PlayerCharacter_StopDialogueCamera(void* self, uint32_t a, uint32_t b);
extern "C" void PlayerCamera_StartVATSMode(void* self);

struct Obj {
    uint8_t unk00[0x64];
    uint32_t unk64;
};

extern "C" void PlayerCamera_StartPlayerDeathCamera(Obj* self)
{
    if (self->unk64 == hPlayer_2) {
        if (!PlayerCamera_IsInVATSState()) {
            PlayerCharacter_StopDialogueCamera(pPlayer_2, 0, 0);
            PlayerCamera_StartVATSMode(self);
        }
    }
}
}   // namespace ns_PlayerCamera_StartPlayerDeathCamera

// @f4 0x14124ac60
namespace ns_PlayerCamera_StartDialogueMode {
class NiNode;
class ProcessLists {
public:
    void UpdateFollowersPackages();
};

class NiPoint3 {
public:
    float x, y, z;

    NiPoint3& operator+=(const NiPoint3& offset)
    {
        x += offset.x;
        y += offset.y;
        z += offset.z;
        return *this;
    }
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& value);
    template <class U> unsigned int Add(U value);
};

enum CameraStateID : unsigned int { kTweenMenu = 6, kThirdPerson = 8, kDialogue = 12, kStateCount = 13 };

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Revert();
    virtual void SetCamera();
    virtual void OnStateTransition();
    virtual void OnAnimationEvent();
    virtual void OnCameraCollision();
    virtual void OnCameraTargetChanged();
    virtual void GetRotation() const;
    virtual void GetTranslation(NiPoint3& position) const;

    char stateData[0x20 - sizeof(void*)];
    CameraStateID stateID;
};

class DialogueCameraState : public TESCameraState {
public:
    void SetCameraTranslation(const NiPoint3& position);
    void SetPlayOpening(bool playOpening);
};

extern "C" void DialogueCameraState_SetEnteredFrom1stP(DialogueCameraState* state, bool allowFirstPerson); // src: PC_PDB_2019 DialogueCameraState::SetAllow1stP
extern "C" void BSPrecomputedVisibility_EnableCameraBufferZone(bool enabled); // src: PC_PDB_2019 BSPrecomputedVisibility::EnableCameraZShift
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" unsigned int hPlayer_2;
extern "C" const NiPoint3 NiTransform_PlayerAdjust;

class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiNode* cameraRoot;
    StatePtr currentState;
    bool enabled;
};

class PlayerCamera : public TESCamera {
public:
    void StartDialogueMode(bool abIsResume);

private:
    bool IsInThirdPerson() const
    {
        TESCameraState* state = currentState.get();
        return state ? state->stateID >= kThirdPerson : false;
    }

    char inputAndEventBases[0x64 - sizeof(TESCamera)];
    unsigned int hCameraTarget;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > TempReturnStatesA;
    StatePtr CameraStatesA[kStateCount];
    char cameraControlData[0x1a4 - 0x148];
    bool bAllowAutoVanityMode;
};

// src: PC_PDB_2019 0x14124ac60
void PlayerCamera::StartDialogueMode(bool abIsResume)
{
    if (hCameraTarget == hPlayer_2) {
        bAllowAutoVanityMode = false;
        NiPoint3 currentCameraPos;
        currentState.get()->GetTranslation(currentCameraPos);
        DialogueCameraState* dialogueState = static_cast<DialogueCameraState*>(CameraStatesA[kDialogue].get());
        currentCameraPos += NiTransform_PlayerAdjust;
        dialogueState->SetCameraTranslation(currentCameraPos);
        BSPrecomputedVisibility_EnableCameraBufferZone(false);
        dialogueState->SetPlayOpening(!abIsResume);
        DialogueCameraState_SetEnteredFrom1stP(dialogueState, !IsInThirdPerson());

        TESCameraState* state = currentState.get();
        TESCameraState* next = CameraStatesA[kDialogue].get();
        if (state && state == CameraStatesA[kTweenMenu].get()) {
            TempReturnStatesA.Add<TESCameraState*>(next);
        } else {
            TempReturnStatesA.Add(currentState);
            SetCameraState(next);
        }
        BSTSingletonSDMBase_pinstanceS_ProcessLists->UpdateFollowersPackages();
    }
}
}   // namespace ns_PlayerCamera_StartDialogueMode

// @f4 0x14124ad90
namespace ns_PlayerCamera_StopDialogueMode {
class TESCameraState;
class BSSceneGraph;
class NiCamera;
class ProcessLists;
class hknpShape;
class hknpBSWorld;

class DialogueCameraState {
public:
    uint64_t stateFields[67];
    uint8_t stateFlag0;
    uint8_t stateFlag1;
    uint8_t stateFlag2;
    bool bForceThirdPerson;
};

extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

class TESCamera {
public:
    void* pVtable;
    float fRotationInputX;
    float fRotationInputY;
    float fTranslationInputX;
    float fTranslationInputY;
    float fTranslationInputZ;
    float fZoomInput;
    void* pCameraRoot;
    TESCameraState* pCurrentState;
    bool bEnabled;
    uint8_t bPad31[7];
};

class BSInputEventReceiver {
public:
    void* pInputVtable;
    uint64_t uiInputFlags;
};

class PlayerCamera : public TESCamera {
public:
    BSInputEventReceiver kInputReceiver;
    void* pIdleInputSink;
    void* pUserEventSink;
    void* pOtherEventSink;
    uint32_t uiSingletonPad;
    uint32_t hCameraTarget;
    uint64_t aTempReturnStates[15];
    TESCameraState* CameraStatesA[12];
    DialogueCameraState* pDialogueCameraState;
    uint64_t uiCameraBodyId;
    hknpShape* spCameraShape;
    hknpBSWorld* spPhysicsWorld;
    uint32_t hSavedCollidedActor;
    uint32_t hCollisionIgnoredReference;
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    NiPoint3 bufferedCameraPos;
    float fHeading;
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;

    void SetAllowAutoVanityMode(bool abAllow) {
        bAllowAutoVanityMode = !bDisableAutoVanityMode_G.uValue.b && abAllow;
    }

    void StopDialogueMode(bool abSwitchingTo1stP);
};

extern uint32_t hPlayer_2;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BSSceneGraph* Main_spWorldRoot;
extern Setting BSSceneGraph_fDefault1stPersonFOV;
extern Setting BSSceneGraph_fDefaultWorldFOV;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

extern "C" void BSPrecomputedVisibility_EnableCameraBufferZone(bool abEnable);
extern "C" void ProcessLists_UpdateFollowersPackages(ProcessLists* apLists);
extern "C" TESCameraState* PlayerCamera_PopState(PlayerCamera* apCamera);
extern "C" void PlayerCamera_Set1stPerson(PlayerCamera* apCamera);
extern "C" void TESCamera_SetState(TESCamera* apCamera, TESCameraState* apState);
extern "C" void BSShaderUtil_SetCameraFOV_BSSceneGraph(BSSceneGraph* apSceneGraph, float afFOV, bool abUpdate, NiCamera* apCamera, bool abIgnore);

// src: PC_PDB_2019 0x14124ad90
void PlayerCamera::StopDialogueMode(bool abSwitchingTo1stP)
{
    if (hCameraTarget == hPlayer_2) {
        if (!abSwitchingTo1stP || (pDialogueCameraState && pDialogueCameraState->bForceThirdPerson)) {
            TESCamera_SetState(this, PlayerCamera_PopState(this));
        } else {
            PlayerCamera_PopState(this);
            PlayerCamera_Set1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        }

        float fFOV = (pCurrentState && pCurrentState == CameraStatesA[0])
            ? BSSceneGraph_fDefault1stPersonFOV.uValue.f
            : BSSceneGraph_fDefaultWorldFOV.uValue.f;
        BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, fFOV, true, 0, false);

        SetAllowAutoVanityMode(true);
        BSPrecomputedVisibility_EnableCameraBufferZone(!abSwitchingTo1stP);
        ProcessLists_UpdateFollowersPackages(BSTSingletonSDMBase_pinstanceS_ProcessLists);
    }
}
}   // namespace ns_PlayerCamera_StopDialogueMode

// @f4 0x14124ae60
namespace ns_PlayerCamera_ToggleFreeCameraMode {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28;
    uint8_t pad30[0x38];
    unsigned char m68;
    uint8_t pad69[0x8f];
    void* mf8;
    uint8_t pad100[0x10];
    void* m110;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x28];
    float m28;
    float m2c;
    float m30;
};

struct Object4
{
    uint8_t pad0[0x2a];
    unsigned char m2a;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern "C" Object4* appMain;
extern "C" void* TESCamera_SetState(void*, void*);
extern "C" void* FreeCameraState_SetRotation(void*, void*);
extern "C" bool PlayerCamera_GetCameraPosition(void*, StackObj20*, bool);
extern "C" void* PlayerCamera_PopState(void*);
extern "C" uint32_t BSTArray_Add_PlayerCamera(void*, void*);
extern "C" uint32_t BSTArray_Add_PlayerCamera_2(void*, void*);

void PlayerCamera_ToggleFreeCameraMode(Object* apArg1, bool apArg2)
{
    unsigned char tmp[16];
    StackObj20 tmp2;
    if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->mf8)
    {
        void* result = PlayerCamera_PopState(apArg1);
        TESCamera_SetState(apArg1, result);
    }
    else
    {
        apArg1->m28->vf12(tmp);
        PlayerCamera_GetCameraPosition(apArg1, &tmp2, true);
        Object3* value11;
        void* value5 = apArg1->mf8;
        if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->m110)
        {
            BSTArray_Add_PlayerCamera(&apArg1->m68, value5);
            value11 = (Object3*)value5;
        }
        else
        {
            BSTArray_Add_PlayerCamera_2(&apArg1->m68, &apArg1->m28);
            TESCamera_SetState(apArg1, value5);
            value11 = (Object3*)value5;
        }
        value11->m28 = tmp2.m0;
        value11->m2c = tmp2.m4;
        value11->m30 = tmp2.m8;
        FreeCameraState_SetRotation(value11, tmp);
    }
    if (apArg1->m28 != 0 && (void*)apArg1->m28 == (void*)apArg1->mf8 && apArg2)
    {
        appMain->m2a = 1;
        return;
    }
    appMain->m2a = 0;
}
}   // namespace ns_PlayerCamera_ToggleFreeCameraMode

// @f4 0x14124af80
namespace ns_PlayerCamera_ToggleTrailerCameraMode {
struct Vector3
{
    float x;
    float y;
    float z;
};

struct Rotation
{
    float x;
    float y;
    float z;
    float w;
};

struct CameraSource;

struct CameraSourceDispatch
{
    void (*methods[12])();
    void (*readRotation)(CameraSource* source, Rotation* rotation);
};

struct CameraSource
{
    const CameraSourceDispatch* dispatch;
};

struct CameraPose
{
    unsigned char stateBeforePosition[0x28];
    Vector3 position;
};

struct CameraController
{
    unsigned char stateBeforeSource[0x28];
    CameraSource* source;
    unsigned char stateBeforePose[0xc8];
    CameraPose* pose;
    unsigned char stateBeforeCustomPose[0xaa];
    bool customPose;
};

void PlayerCamera_GetCameraPosition(CameraController* controller, Vector3* position, bool update);
void FreeCameraState_SetRotation(CameraPose* pose, const Rotation* rotation);

void PlayerCamera_ToggleTrailerCameraMode(CameraController* controller)
{
    const bool customPose = !controller->customPose;
    controller->customPose = customPose;
    if (customPose)
    {
        Rotation rotation;
        CameraSource* source = controller->source;
        source->dispatch->readRotation(source, &rotation);

        Vector3 position;
        PlayerCamera_GetCameraPosition(controller, &position, true);
        CameraPose* pose = controller->pose;
        pose->position.x = position.x;
        pose->position.y = position.y;
        pose->position.z = position.z;
        FreeCameraState_SetRotation(pose, &rotation);
    }
}
}   // namespace ns_PlayerCamera_ToggleTrailerCameraMode

// @f4 0x14124b030
namespace ns_PlayerCamera_StartIronSightsMode {
struct Object;

struct Member68_Object
{
	char data[0x98];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x34];
	unsigned int u64;
	Member68_Object k68;
	unsigned __int64 u100;
	char pad108[0x8];
	unsigned __int64 u110;
};

extern unsigned int hPlayer_2;
void BSTArray_Add_PlayerCamera(void*, unsigned __int64);
void BSTArray_Add_PlayerCamera_2(void*, void*);
void TESCamera_SetState(Object*, unsigned __int64);

void PlayerCamera_StartIronSightsMode(Object* apThis)
{
	if (apThis->u64 == hPlayer_2)
	{
	unsigned __int64 v0 = apThis->u28;
	if (!v0 || v0 != apThis->u100)
	{
	unsigned __int64 v1 = apThis->u100;
	if (v0)
	{
	if (v0 == apThis->u110)
	{
	BSTArray_Add_PlayerCamera(&apThis->k68, v1);
	return;
	}
	}
	BSTArray_Add_PlayerCamera_2(&apThis->k68, &apThis->u28);
	TESCamera_SetState(apThis, v1);
	}
	}
}
}   // namespace ns_PlayerCamera_StartIronSightsMode

// @f4 0x14124b0b0
namespace ns_PlayerCamera_StopIronSightsMode {
char* PlayerCamera_PopState();
uint32_t TESCamera_SetState(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_StopIronSightsMode(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x100));
        if (value1 == value2) {
            char* result3 = PlayerCamera_PopState();
            TESCamera_SetState(arg0, result3);
        }
        return;
    }
}
}   // namespace ns_PlayerCamera_StopIronSightsMode

// @f4 0x14124b0f0
namespace ns_PlayerCamera_IsInFurnitureMode {
class TESCameraState;

// bscore/bstsmallarray.h: BSTSmallArray<T, 13> at PlayerCamera+0x68 (0x78 bytes).
struct CameraStateArray13
{
    uint32_t uiCapacity;          // 0x00: high bit = buffer is inline
    uint32_t unk04;               // 0x04
    TESCameraState* pBuffer[13];  // 0x08
    uint32_t uiSize;              // 0x70

    TESCameraState** QBuffer() const
    {
        return (uiCapacity & 0x80000000u) ? (TESCameraState**)&pBuffer[0]
                                          : *(TESCameraState***)&pBuffer[0];
    }
    uint32_t QSize() const { return uiSize; }
};

class PlayerCamera
{
public:
    char pad00[0x28];
    TESCameraState* pCurrentState;      // 0x28
    char pad30[0x68 - 0x30];
    CameraStateArray13 TempReturnStatesA;   // 0x68
    char padE0[0x128 - 0xE0];
    TESCameraState* pFurnitureState;    // 0x128

    bool IsInFurnitureMode() const;
};

// src: PC_PDB_2019 0x14124b0f0
bool PlayerCamera::IsInFurnitureMode() const
{
    TESCameraState* pState = pFurnitureState;
    bool bResult = (pCurrentState == pState);
    if (!bResult)
    {
        int32_t iFound = -1;
        uint32_t uiCount = TempReturnStatesA.QSize();
        for (uint32_t i = 0; i < uiCount; i++)
        {
            if (iFound != -1)
                break;
            TESCameraState** ppStates = TempReturnStatesA.QBuffer();
            if (ppStates[i] == pState)
                iFound = i;
        }
        if (iFound != -1)
            bResult = true;
    }
    return bResult;
}
}   // namespace ns_PlayerCamera_IsInFurnitureMode

// @f4 0x14124b5e0
namespace ns_PlayerCamera_StartTweenMenuMode {
struct NiQuaternion {
    float w;   // 0x0
    float x;   // 0x4
    float y;   // 0x8
    float z;   // 0xc
};

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void GetRotation(NiQuaternion& arRotation) const;   // slot 12 (+0x60)

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class TweenMenuCameraState : public TESCameraState {
public:
    NiQuaternion kRotation;   // 0x28
};

class ThirdPersonState : public TESCameraState {
public:
    uint64_t uiUnk28[32];   // 0x28
    unsigned char ucUnk128[3];   // 0x128
    bool bPreserveRotation;   // 0x12b
};

template <class T>
class BSTSmartPointer {
public:
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;   // 0x0
};

class TESCamera {
public:
    virtual ~TESCamera();

    void SetCameraState(TESCameraState* apState);

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

struct CameraStateStack {
    unsigned int uiAllocSize;   // 0x0
    unsigned int uiPad04;       // 0x4
    BSTSmartPointer<TESCameraState> aBuffer[13];   // 0x8
    unsigned int uiSize;        // 0x70
    unsigned int uiPad74;       // 0x74
};

class PlayerCamera;
// BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> >::Add<TESCameraState*>
unsigned int BSTArray_Add_PlayerCamera(CameraStateStack* apArray, TESCameraState* apState);
// BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> >::Add
unsigned int BSTArray_Add_PlayerCamera_2(CameraStateStack* apArray, const BSTSmartPointer<TESCameraState>& arState);

class PlayerCamera : public TESCamera {
public:
    void StartTweenMenuMode();
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    bool QCameraEquals(unsigned int auiState) const { return spCurrentState ? spCurrentState == CameraStatesA[auiState] : false; }

    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    unsigned int uiUnk60;   // 0x60
    unsigned int hCameraTarget;   // 0x64
    CameraStateStack TempReturnStatesA;   // 0x68
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xe0
    uint64_t uiUnk148[11];   // 0x148
    unsigned int uiFurnitureCollisionGroup;   // 0x1a0
    bool bAllowAutoVanityMode;   // 0x1a4
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;   // PlayerCamera singleton

// src: PC_PDB_2019 0x14124b5e0
void PlayerCamera::StartTweenMenuMode()
{
    if (!(spCurrentState && spCurrentState == CameraStatesA[6])) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->bAllowAutoVanityMode = false;
        if (IsInThirdPerson())
            static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->bPreserveRotation = true;
        NiQuaternion kRotation;
        spCurrentState->GetRotation(kRotation);
        TESCameraState* pTweenState = CameraStatesA[6];
        if (spCurrentState && spCurrentState == pTweenState)
            BSTArray_Add_PlayerCamera(&TempReturnStatesA, pTweenState);
        else {
            BSTArray_Add_PlayerCamera_2(&TempReturnStatesA, spCurrentState);
            SetCameraState(pTweenState);
        }
        static_cast<TweenMenuCameraState*>(pTweenState)->kRotation = kRotation;
    }
}
}   // namespace ns_PlayerCamera_StartTweenMenuMode

// @f4 0x14124b6f0
namespace ns_PlayerCamera_StopTweenMenuMode {
class NiNode;
class TESCamera;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return object; }

private:
    T* object;
};

template <class T>
class NiPointer {
    T* object;
};

class TESCameraState {
public:
    virtual ~TESCameraState();

private:
    char beforeCamera[0x18 - sizeof(void*)];
    TESCamera* camera;
    unsigned int stateID;
};

class TweenMenuCameraState : public TESCameraState {
public:
    bool BlocksMenuExit() const { return blockMenuExit; }

private:
    char tweenData[0x54 - 0x28];
    bool blockMenuExit;
};

class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiPointer<NiNode> cameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> currentState;
    bool enabled;
};

class PlayerCamera : public TESCamera {
public:
    void StopTweenMenuMode();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool allowed);

    enum { kTweenMenu = 6, kStateCount = 13 };
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;

    char beforeStates[0xe0 - sizeof(TESCamera)];
    StatePtr states[kStateCount];
    char beforeVanityMode[0x1a4 - 0xe0 - sizeof(StatePtr) * kStateCount];
    bool allowAutoVanityMode;
};

extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    allowAutoVanityMode = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b6f0
void PlayerCamera::StopTweenMenuMode()
{
    TweenMenuCameraState* tweenMenu = static_cast<TweenMenuCameraState*>(states[kTweenMenu].get());
    TESCameraState* state = currentState.get();
    if (state && state == tweenMenu && !tweenMenu->BlocksMenuExit()) {
        SetCameraState(PopState());
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetAllowAutoVanityMode(true);
    }
}
}   // namespace ns_PlayerCamera_StopTweenMenuMode

// @f4 0x14124b750
namespace ns_PlayerCamera_StopTweenMenuModeForced {
class NiNode;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return object; }
private:
    T* object;
};

template <class T> class NiPointer { T* object; };
class TESCamera {
public:
    virtual ~TESCamera();
    void SetCameraState(TESCameraState* state);

protected:
    float rotationZ, rotationX;
    NiPoint3 position;
    float zoom;
    NiPointer<NiNode> cameraRoot;
    BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> currentState;
    bool enabled;
};

class BSInputEventReceiver {
public:
    virtual ~BSInputEventReceiver();
private:
    unsigned int inputEventFilter;
};

struct IdleInputEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Operation> struct BSTSingletonSDM { Operation operation; };

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {};

class PlayerCamera : public TESCamera, public BSInputEventReceiver, public BSTEventSink<IdleInputEvent>,
    public BSTEventSink<UserEventEnabledEvent>, public BSTEventSink<OtherEventEnabledEvent>,
    public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer> {
public:
    void StopTweenMenuModeForced();

private:
    TESCameraState* PopState();
    void SetAllowAutoVanityMode(bool allowed);
    bool& AllowAutoVanityMode()
    {
        return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x1a4);
    }

    enum CameraStateID { kTweenMenu = 6, kStateCount = 13 };
    unsigned int stateStackMemoryContext;
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > stateStack;
    StatePtr states[kStateCount];
};
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    AllowAutoVanityMode() = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b750
void PlayerCamera::StopTweenMenuModeForced()
{
    TESCameraState* state = currentState.get();
    if (state && state == states[kTweenMenu].get()) {
        SetCameraState(PopState());
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetAllowAutoVanityMode(true);
    }
}
}   // namespace ns_PlayerCamera_StopTweenMenuModeForced

// @f4 0x14124b7a0
namespace ns_PlayerCamera_StartMountMode {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x34];
    int m64;
    uint8_t pad68[0xc8];
    void* m130;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    uint8_t pad0[0x28];
    int m28;
};

extern int BSUntypedPointerHandle_21_5_hNull;
int BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void*, Object3*);
void HorseCameraState_SetMount(void*, void*);
void HorseCameraState_Init(void*);
void PlayerCamera_PushState(Object*, int);

void PlayerCamera_StartMountMode(Object* apArg1, Object2* apArg2)
{
    int tmp;
    void* mount;
    if ((apArg1->m28 == 0 || (void*)apArg1->m28 != (void*)apArg1->m130) && apArg2->m0 != 0)
    {
        int value2;
        if ((apArg2->m0->m28 & 0x3ff) == 0)
        {
            value2 = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, apArg2->m0);
            value2 = tmp;
        }
        (&apArg1->m64)[0] = value2;
        mount = apArg1->m130;
        if (apArg2->m0 != 0 && (apArg2->m0->m28 & 0x3ff) == 0)
        {
            tmp = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, apArg2->m0);
        }
        HorseCameraState_SetMount(mount, &tmp);
        HorseCameraState_Init(mount);
        PlayerCamera_PushState(apArg1, 0xa);
    }
}
}   // namespace ns_PlayerCamera_StartMountMode

// @f4 0x14124bad0
namespace ns_PlayerCamera_StartBleedoutMode {
struct Object;

struct Member68_Object
{
	char data[0xa8];
};

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
	char pad30[0x38];
	Member68_Object k68;
	unsigned __int64 u110;
	char pad118[0x20];
	unsigned __int64 u138;
};

void BSTArray_Add_PlayerCamera(void*, unsigned __int64);
void BSTArray_Add_PlayerCamera_2(void*, void*);
void TESCamera_SetState(Object*, unsigned __int64);

void PlayerCamera_StartBleedoutMode(Object* apThis)
{
	unsigned __int64 v0 = apThis->u28;
	if (!v0 || v0 != apThis->u138)
	{
	unsigned __int64 v1 = apThis->u138;
	if (v0)
	{
	if (v0 == apThis->u110)
	{
	BSTArray_Add_PlayerCamera(&apThis->k68, v1);
	return;
	}
	}
	BSTArray_Add_PlayerCamera_2(&apThis->k68, &apThis->u28);
	TESCamera_SetState(apThis, v1);
	}
}
}   // namespace ns_PlayerCamera_StartBleedoutMode

// @f4 0x14124bb50
namespace ns_PlayerCamera_StopBleedoutMode {
// src: PC_PDB_2019 0x14124bb50
class TESCameraState
{
public:
    virtual ~TESCameraState();
    char pad08[8];
    volatile long uiRefCount;   // +0x10
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class R = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* p) : pPtr(p) { if (pPtr) _InterlockedIncrement(&pPtr->uiRefCount); }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    bool operator==(const T* p) const { return pPtr == p; }
    T* pPtr;
};

class PlayerCameraTransitionState : public TESCameraState
{
public:
    // PlayerCameraTransitionState::SetTargets
    void SetTargets(const BSTSmartPointer<TESCameraState>& arFrom, const BSTSmartPointer<TESCameraState>& arTo, unsigned int auiTime, int aeInterp) throw();
};

extern unsigned int iBleedoutTransitionMillis_G_uValue_str; // bleedout transition time setting

template <class T, unsigned int N> class CameraStack
{
public:
    __forceinline T* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (T*)cBuffer : (T*)pHeap; }
    __forceinline unsigned int Find(TESCameraState* apState)
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (GetData()[i] == apState)
                uiIndex = i;
        }
        return uiIndex;
    }
    void BSTArray_Remove_TESCameraState(unsigned int auiIndex, unsigned int auiCount); // BSTArray<...,BSTSmallArrayHeapAllocator<104> >::Remove
    unsigned int uiCapacityAndFlag;   // +0x00
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];              // +0x08
    };
    unsigned int uiSize;              // +0x70
    unsigned int pad74;
};

class PlayerCamera
{
public:
    void StopBleedoutMode(bool abWasKnockDown);
private:
    TESCameraState* PopState();
public:
    void TESCamera_SetState(TESCameraState* apState) throw(); // TESCamera::SetState
    char pad00[0x28];
    BSTSmartPointer<TESCameraState> spCurrentState;                      // +0x28
    char pad30[0x38];
    CameraStack<BSTSmartPointer<TESCameraState>, 104> kCameraStates; // +0x68
    TESCameraState* pCameraStates[16];                                  // +0xe0
};

void PlayerCamera::StopBleedoutMode(bool abWasKnockDown)
{
    if (spCurrentState.pPtr && spCurrentState.pPtr == pCameraStates[11])
    {
        BSTSmartPointer<TESCameraState> spLastSaved(PopState());
        PlayerCameraTransitionState* pTransition = (PlayerCameraTransitionState*)pCameraStates[5];
        if (!abWasKnockDown)
            pTransition->SetTargets(spCurrentState, spLastSaved, iBleedoutTransitionMillis_G_uValue_str, 0);
        else
            pTransition->SetTargets(spCurrentState, spLastSaved, 0, 0);
        TESCamera_SetState(pTransition);
    }
    else
    {
        TESCameraState* pBleedoutState = pCameraStates[11];
        unsigned int uiIndex = kCameraStates.Find(pBleedoutState);
        if (uiIndex != 0xFFFFFFFF)
            kCameraStates.BSTArray_Remove_TESCameraState(uiIndex, 1);
    }
}
}   // namespace ns_PlayerCamera_StopBleedoutMode

// @f4 0x14124bfa0
namespace ns_PlayerCamera_GetDialogueCameraPrimary {
// PlayerCamera::GetDialogueCameraPrimary  // src: PDB 1.10.155

struct TESObjectREFR;
struct TESCameraState;

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRHandleObject {
    char pad[0x20];
    NiRefObject handleRefObject;
};

struct DialogueCameraState {
    char pad[0x198];
    NiPointerTESObjectREFR spDialoguePrimary;
};

struct BSTSmartPointerTESCameraState {
    TESCameraState* pPtr;
};

struct PlayerCamera {
    char pad[0xE0];
    BSTSmartPointerTESCameraState CameraStatesA[13];

    void GetDialogueCameraPrimary(NiPointerTESObjectREFR* aspPrimary);
};

void PlayerCamera::GetDialogueCameraPrimary(NiPointerTESObjectREFR* aspPrimary)
{
    TESCameraState* state = CameraStatesA[12].pPtr;
    if (state == nullptr)
        return;

    TESObjectREFR* previous = aspPrimary->m_pObject;
    TESObjectREFR* primary = ((DialogueCameraState*)state)->spDialoguePrimary.m_pObject;
    if (previous == primary)
        return;

    if (primary != nullptr)
        _InterlockedIncrement(&((TESObjectREFRHandleObject*)primary)->handleRefObject.m_uiRefCount);
    aspPrimary->m_pObject = primary;

    if (previous == nullptr)
        return;

    NiRefObject* refObject = &((TESObjectREFRHandleObject*)previous)->handleRefObject;
    if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
        refObject->DeleteThis();
}
}   // namespace ns_PlayerCamera_GetDialogueCameraPrimary

// @f4 0x14124bff0
namespace ns_PlayerCamera_GetDialogueCameraEnteredFrom1stP {
struct Inner { char pad[0x21b]; uint8_t flag; };
struct Obj
{
    char pad[0x140];
    Inner* inner;
    bool PlayerCamera_GetDialogueCameraEnteredFrom1stP();
};
bool Obj::PlayerCamera_GetDialogueCameraEnteredFrom1stP()
{
    bool result = false;
    Inner* p = inner;
    if (p && p->flag)
        result = true;
    return result;
}
}   // namespace ns_PlayerCamera_GetDialogueCameraEnteredFrom1stP

// @f4 0x14124c020
namespace ns_PlayerCamera_GetDialogueCameraAllow1stP {
struct Holder
{
    bool PlayerCamera_GetDialogueCameraAllow1stP() const;
};

// Returns whether the object linked at +0x140 has its byte flag at +0x21c set.
bool Holder::PlayerCamera_GetDialogueCameraAllow1stP() const
{
    const uint8_t* linked = *reinterpret_cast<const uint8_t* const*>(reinterpret_cast<const uint8_t*>(this) + 0x140);
    bool result = false;
    if (linked && linked[0x21c])
        result = true;
    return result;
}
}   // namespace ns_PlayerCamera_GetDialogueCameraAllow1stP

// @f4 0x14124c050
namespace ns_PlayerCamera_SetDialogueCameraAllow1stP {
struct PlayerCamera_SetDialogueCameraAllow1stP_Object;
void DialogueCameraState_SetAllow1stP(PlayerCamera_SetDialogueCameraAllow1stP_Object* object);

// Reasoned: hands on the object at 0x140 when there is one.
struct PlayerCamera_SetDialogueCameraAllow1stP_Owner
{
    void PlayerCamera_SetDialogueCameraAllow1stP();

    uint8_t         unk00[0x140];
    PlayerCamera_SetDialogueCameraAllow1stP_Object* object; // 0x140
};

void PlayerCamera_SetDialogueCameraAllow1stP_Owner::PlayerCamera_SetDialogueCameraAllow1stP()
{
    if (object)
        DialogueCameraState_SetAllow1stP(object);
}
}   // namespace ns_PlayerCamera_SetDialogueCameraAllow1stP

// @f4 0x14124c070
namespace ns_PlayerCamera_GetDialogueCameraTryEventCam {
struct PlayerCamera_GetDialogueCameraTryEventCam_Context
{
    uint8_t unk00[0x140];
    void* sub_ptr;
};

struct PlayerCamera_GetDialogueCameraTryEventCam_SubStruct
{
    uint8_t unk00[0x1a0];
    uint64_t val;
};

extern "C" bool PlayerCamera_GetDialogueCameraTryEventCam(PlayerCamera_GetDialogueCameraTryEventCam_Context* self)
{
    void* sub_ptr = self->sub_ptr;
    bool result = false;

    if (sub_ptr != nullptr)
    {
        PlayerCamera_GetDialogueCameraTryEventCam_SubStruct* sub = (PlayerCamera_GetDialogueCameraTryEventCam_SubStruct*)sub_ptr;
        if (sub->val != 0)
        {
            result = true;
        }
    }

    return result;
}
}   // namespace ns_PlayerCamera_GetDialogueCameraTryEventCam

// @f4 0x14124c0a0
namespace ns_PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList {
extern "C" void DialogueCameraState_PlayEventCamera_BSSimpleList(void* rcx);

struct PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList_Target
{
    uint8_t unk00[0x140];
    void* ptr_140;
};

extern "C" void PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList(PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList_Target* self, void* rdx_val, void* r8_val, void* r9_val)
{
    if (r8_val != nullptr)
    {
        if (r9_val != nullptr)
        {
            if (rdx_val != nullptr)
            {
                void* rcx_val = self->ptr_140;
                if (rcx_val != nullptr)
                {
                    DialogueCameraState_PlayEventCamera_BSSimpleList(rcx_val);
                }
            }
        }
    }
}
}   // namespace ns_PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList

// @f4 0x14124c0d0
namespace ns_PlayerCamera_PlayDialogueCameraEventCam {
// Forwards the call to the target object.  src: reasoned name
extern "C" void DialogueCameraState_PlayEventCamera(void* target, void* arg2, void* arg3, void* arg4);

// An object that holds a forwarding target at 0x140.  src: reasoned name
struct ForwardingHolder {
    char pad00[0x140];
    void* target;  // 0x140
};

// Forwards the three arguments to the holder's target when all of them are present.  src: reasoned name
void ForwardToTarget(ForwardingHolder* self, void* arg2, void* arg3, void* arg4)
{
    if (arg3 != NULL && arg4 != NULL && arg2 != NULL)
    {
        void* target = self->target;
        if (target != NULL)
            DialogueCameraState_PlayEventCamera(target, arg2, arg3, arg4);
    }
}
}   // namespace ns_PlayerCamera_PlayDialogueCameraEventCam

// @f4 0x14124c100
namespace ns_PlayerCamera_ApplyCameraShake {
// src: PC_PDB_2019 0x14124c100

class NiMatrix3
{
public:
    float m_afEntry[3][3];

    bool ToEulerAnglesXYZ(float& afX, float& afY, float& afZ) const;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FromEulerAnglesXYZ(float fX, float fY, float fZ);
    NiQuaternion& operator*=(NiQuaternion const& arRhs);

    NiQuaternion operator*(NiQuaternion const& arRhs) const
    {
        NiQuaternion kResult = *this;
        return kResult *= arRhs;
    }
};

class PlayerCamera
{
public:
    NiQuaternion ApplyCameraShake(NiQuaternion const& arRotation);
};

extern float GetCameraShake(float fAmount, NiMatrix3& arMatrix);
extern const NiQuaternion NiQuaternion_IDENTITY;
extern float fCellAppTime;

NiQuaternion PlayerCamera::ApplyCameraShake(NiQuaternion const& arRotation)
{
    NiMatrix3 cameraShakeMat;
    float fy, fz, fx;
    NiQuaternion quat = NiQuaternion_IDENTITY;

    float fAmount = GetCameraShake(fCellAppTime, cameraShakeMat);

    if (fAmount > 0.0f)
    {
        cameraShakeMat.ToEulerAnglesXYZ(fx, fy, fz);
        quat.FromEulerAnglesXYZ(fx * fAmount, fy * fAmount, fz * fAmount);
    }

    quat = arRotation * quat;
    return quat;
}
}   // namespace ns_PlayerCamera_ApplyCameraShake

// @f4 0x14124c5d0
namespace ns_PlayerCamera_CollideAndFadeOutActor {
class NiPoint3;
class AIProcess;
class TESObjectREFR;
class BGSScene;
class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = BSUntypedPointerHandle_21_5_hNull) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool valid() const { return this->value != BSUntypedPointerHandle_21_5_hNull; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class AIProcess {
public:
  ObjectHandle GetOccupiedFurniture() const;
};
class BGSScene {
public:
  ObjectHandle GetLastSpeaker();
  ObjectHandle GetLastTarget();
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  BGSScene *GetCurrentScene() {
    struct Methods {
      void *formMethods[92];
      BGSScene *(*getScene)(TESForm *);
    };
    return (*reinterpret_cast<Methods **>(this))->getScene(this);
  }
  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
struct ActorState {
  struct Methods {
    void *movement[36];
    int (*GetSitSleepState)(ActorState *);
  } *vtable;
  int GetSitSleepState() { return vtable->GetSitSleepState(this); }
};
class Actor : public TESObjectREFR {
public:
  char referenceFields[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
  char actorFields[0x300 - 0x130];
  AIProcess *currentProcess;
};
class PlayerCharacter : public Actor {
public:
  char playerFields[0xd70 - sizeof(Actor)];
  BGSScene *pScene;
  BGSScene *GetScene() {
    return GetCurrentScene() ? GetCurrentScene() : pScene;
  }
};
extern PlayerCharacter *pPlayer_2;
extern float fCameraCasterTargetFurnitureSize_G_uValue_str, fCameraCasterTargetPASize_G_uValue_str, fCameraCasterTargetSize_G_uValue_str, fBS2HkScaleSC_PlayerCamera;
extern float fCharControllerCheckHeightOffset_G_uValue_str, fMinTimeInvisible_G_uValue_str, appTimer_fDelta;
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  explicit NiPointer(const ObjectHandle &h);
  void Set(T *value) {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
        h.value = 0;
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(const ObjectHandle &h) : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
extern bool Actor_GetMount(const Actor *, NiPointer<Actor> &);
extern bool PowerArmor_QActorInPowerArmor(const Actor &);
extern float Actor_GetHeight(const Actor *);
extern bool CameraCaster_KeepOutOfCharacter(Actor *, NiPoint3 &, float, float);
extern int AIProcess_GetFadeState(const AIProcess *);
extern void Actor_FadeIn(Actor *);
extern void Actor_FadeOut(Actor *);
extern Handle BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Actor *);
inline Handle GetActorHandle(Actor *a) {
  if (a && !(a->refCount & 0x3ff))
    return Handle();
  return BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(a);
}
class PlayerCamera {
public:
  char cameraFields[0x28];
  void *currentState;
  char cameraBody[0x64 - 0x30];
  Handle hCameraTarget;
  char TempReturnStatesA[0xe0 - 0x68];
  void *CameraStatesA[13];
  char physics[0x160 - 0x148];
  Handle hSavedCollidedActor;
  char fovData[0x184 - 0x164];
  float fCurPlayerVisible;
  char positionData[0x1ac - 0x188];
  bool bSavedFadeOutCloseActors;
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool) throw();
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
// src: PC_PDB_2019 0x14124c5d0
void PlayerCamera::CollideAndFadeOutActor(NiPoint3 &arCollisionPoint,
                                          Actor *&arCollidedActorP,
                                          bool abFadeOutCloseActors) throw() {
  NiPointer<Actor> sptarget;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      static_cast<const Handle &>(hCameraTarget), sptarget);
  if (currentState && currentState == CameraStatesA[5])
    return;
  NiPointer<Actor> spplayerMount;
  Actor_GetMount(pPlayer_2, spplayerMount);
  if (arCollidedActorP && spplayerMount.ptr == arCollidedActorP)
    arCollidedActorP = 0;
  if (sptarget.ptr) {
    Actor *actor = sptarget.ptr->formType == 0x41 ? sptarget.ptr : 0;
    if (actor && actor->currentProcess) {
      bool occupied = actor->currentProcess->GetOccupiedFurniture().valid();
      if (occupied && actor->actorState.GetSitSleepState() != 3 &&
          actor->actorState.GetSitSleepState() != 7) {
        if (arCollidedActorP != pPlayer_2)
          fCurPlayerVisible = 1.0f;
      } else {
        float radius = occupied                       ? fCameraCasterTargetFurnitureSize_G_uValue_str
                       : PowerArmor_QActorInPowerArmor(*sptarget.ptr) ? fCameraCasterTargetPASize_G_uValue_str
                                                      : fCameraCasterTargetSize_G_uValue_str;
        radius *= fBS2HkScaleSC_PlayerCamera;
        float offset = fCharControllerCheckHeightOffset_G_uValue_str;
        bool hit = CameraCaster_KeepOutOfCharacter(sptarget.ptr, arCollisionPoint, radius,
                                 Actor_GetHeight(sptarget.ptr) - offset);
        if (hit || fCurPlayerVisible < fMinTimeInvisible_G_uValue_str) {
          if (hit)
            fCurPlayerVisible = 0.0f;
          fCurPlayerVisible += appTimer_fDelta;
          if (!arCollidedActorP)
            arCollidedActorP = pPlayer_2;
        }
      }
    }
  }
  NiPointer<Actor> spOldCollidedActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hSavedCollidedActor, spOldCollidedActor);
  BGSScene *scene = pPlayer_2->GetScene();
  if (scene && BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState &&
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->currentState == BSTSingletonSDMBase_pinstanceS_PlayerCamera->CameraStatesA[12]) {
    NiPointer<TESObjectREFR> spspeak(scene->GetLastSpeaker());
    NiPointer<TESObjectREFR> sptarg(scene->GetLastTarget());
    if ((spspeak.ptr && spspeak.ptr == arCollidedActorP) ||
        (sptarg.ptr && sptarg.ptr == arCollidedActorP))
      arCollidedActorP = 0;
  }
  if (spOldCollidedActor.ptr != arCollidedActorP ||
      bSavedFadeOutCloseActors != abFadeOutCloseActors) {
    if (spOldCollidedActor.ptr && bSavedFadeOutCloseActors &&
        spOldCollidedActor.ptr->currentProcess &&
        AIProcess_GetFadeState(spOldCollidedActor.ptr->currentProcess) == 2)
      Actor_FadeIn(spOldCollidedActor.ptr);
    if (arCollidedActorP && arCollidedActorP->currentProcess &&
        AIProcess_GetFadeState(arCollidedActorP->currentProcess) == 0) {
      if (abFadeOutCloseActors)
        Actor_FadeOut(arCollidedActorP);
      hSavedCollidedActor = GetActorHandle(arCollidedActorP);
    } else if (abFadeOutCloseActors) {
      hSavedCollidedActor.value = BSUntypedPointerHandle_21_5_hNull;
    }
    bSavedFadeOutCloseActors = abFadeOutCloseActors;
  }
}
}   // namespace ns_PlayerCamera_CollideAndFadeOutActor

// @f4 0x14124ca20
namespace ns_PlayerCamera_GetBody {
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct Body {
    uint8_t data[0x90];
};

struct World {
    uint8_t pad00[0x20];
    Body* bodies;
    uint8_t pad28[0x668];
    hknpThreadSafetyCheck safetyCheck;
};

struct ReadGuard {
    ReadGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
    ~ReadGuard() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct Holder {
    uint8_t pad00[0x148];
    int32_t bodyIdx;
    uint8_t pad14c[0x0c];
    World* world;
};

extern "C" Body* PlayerCamera_GetBody(Holder* self) {
    World* w = self->world;
    if (w) {
        int32_t idx = self->bodyIdx;
        if (idx != 0x7fffffff) {
            ReadGuard guard(w->safetyCheck);
            return &w->bodies[idx];
        }
    }
    return 0;
}
}   // namespace ns_PlayerCamera_GetBody

// @f4 0x14124d000
#pragma push_macro("g_vectorfConstants")
namespace ns_PlayerCamera_UpdateCameraRigidBodyPos {
#define g_vectorfConstants g_vectorfConstants_2


extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks; // thread is inside a physics step

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdTag> {
  hknpBodyId() {}
  explicit hknpBodyId(int v) : hkHandle(v) {}
};
class hknpWorld : public hkReferencedObject {
public:
  char bodyManager[0x690 - sizeof(hkReferencedObject)];
  hknpThreadSafetyCheck check;
};
struct hknpActivationBehavior {
  enum Enum { ACTIVATE = 1 };
};
class hknpBSWorld : public hknpWorld {
public:
  void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                        hknpActivationBehavior::Enum activationBehavior) throw();
  void setBodyLinearVelocity(hknpBodyId bodyId,
                             const hkVector4f &linearVelocity) throw();
};
class bhkWorld {
public:
  char worldState[0x60];
  hknpBSWorld *world;
};

extern void hknpBSWorld_markForWrite(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const *self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const *self) throw();

struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = owner ? owner->world : 0;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  WorldLock(hknpBSWorld *p) throw() : mode(Write) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      world = p;
      if (world)
        hknpBSWorld_markForWrite(world);
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class hknpShape : public hkReferencedObject {};
extern __m128 vBS2HkScaleSC_PlayerCamera, DirectX_g_XMMask3;
class TESObjectREFR;
class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(unsigned v = BSUntypedPointerHandle_21_5_hNull) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool valid() const { return this->value != BSUntypedPointerHandle_21_5_hNull; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> Handle;

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();

  char formFields[0x12];
  unsigned char formType;
  char remainingForm[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0xd0 - sizeof(TESObjectREFR)];
  __m128 location;
};
template <class T> class NiPointer;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) throw() : previous(etMemContextS) {
    etMemContextS = category;
  }
  ~MemoryContext() throw() { etMemContextS = previous; }
};
class PlayerCamera {
public:
  char states[0x64];
  Handle hCameraTarget;
  char remainingStates[0x148 - 0x68];
  hknpBodyId CameraBodyId;
  hkRefPtr<hknpShape> spCameraShape;
  hkRefPtr<hknpBSWorld> spPhysicsWorld;
  void UpdateCameraRigidBodyPos() throw();
};

// src: PC_PDB_2019 0x14124d000
void PlayerCamera::UpdateCameraRigidBodyPos() throw() {
  NiPointer<Actor> sptarget;
  if (CameraBodyId.value() != 0x7fffffff &&
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          hCameraTarget, sptarget) &&
      sptarget.ptr && spPhysicsWorld.val()) {
    WorldLock lock(spPhysicsWorld.val());
    MemoryContext context(0x36);
    __m128 loc = sptarget.ptr->location;
    hkTransformf bodyTransf;
    bodyTransf.getRotation().setIdentity();
    hkVector4f position;
    position.m_quad = _mm_and_ps(_mm_mul_ps(loc, vBS2HkScaleSC_PlayerCamera), DirectX_g_XMMask3);
    bodyTransf.setTranslation(position);
    spPhysicsWorld.val()->setBodyTransform(CameraBodyId, bodyTransf,
                                           hknpActivationBehavior::ACTIVATE);
    spPhysicsWorld.val()->setBodyLinearVelocity(CameraBodyId,
                                                hkVector4f::getZero());
  }
}
}   // namespace ns_PlayerCamera_UpdateCameraRigidBodyPos
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14124d1b0
namespace ns_PlayerCamera_GetDefaultFOV {
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float PlayerCamera_GetDefaultFOV(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0xE0));
        if (value1 == value2) {
            float value4 = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
            return value4;
        }
        float value3 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
        return value3;
    }
    float value5 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
    return value5;
}
}   // namespace ns_PlayerCamera_GetDefaultFOV

// @f4 0x14124d1e0
namespace ns_PlayerCamera_GetAdjustedWorldFOV {
extern "C" bool ShouldAdjust1stPersonFOVOnly(void* self);

extern "C" float PlayerCamera_GetAdjustedWorldFOV(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    float result = *reinterpret_cast<float*>(p + 0x168);
    if (p[0x1A9] != 0) {
        result += *reinterpret_cast<float*>(p + 0x170);
        if (!ShouldAdjust1stPersonFOVOnly(self)) {
            result += *reinterpret_cast<float*>(p + 0x17C);
        }
    }
    return result;
}
}   // namespace ns_PlayerCamera_GetAdjustedWorldFOV

// @f4 0x14124d230
namespace ns_PlayerCamera_GetAdjusted1stPersonFOV {
// Only the members this function reads are declared here.
struct Subject {
    uint8_t pad0000[0x16c];
    float f016c;
    float f0170;
    uint8_t pad0174[0x17c - 0x174];
    float f017c;
    uint8_t pad0180[0x1a9 - 0x180];
    uint8_t f01a9;
};

float PlayerCamera_GetAdjusted1stPersonFOV(Subject* self)
{
    float result = self->f016c;
    if (self->f01a9 != 0) {
        result += self->f017c + self->f0170;
    }
    return result;
}
}   // namespace ns_PlayerCamera_GetAdjusted1stPersonFOV

// @f4 0x14124d260
namespace ns_PlayerCamera_ResetFOVToDefaults {
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void PlayerCamera_ResetFOVToDefaults(char* p0)
{
    float v1 = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
    *reinterpret_cast<float*>((p0 + 0x16C)) = v1;
    float v2 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
    *reinterpret_cast<float*>((p0 + 0x168)) = v2;
}
}   // namespace ns_PlayerCamera_ResetFOVToDefaults

// @f4 0x14124d2e0
namespace ns_PlayerCamera_GetCameraTarget {
struct Object;

struct Object
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*);

void PlayerCamera_GetCameraTarget(Object* apArg1)
{
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&apArg1->m64);
}
}   // namespace ns_PlayerCamera_GetCameraTarget

// @f4 0x14124d2f0
namespace ns_PlayerCamera_SetCameraTarget {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out);

extern "C" void PlayerCamera_SetCameraTarget(void* self, void* arg)
{
    if (arg == nullptr) {
        return;
    }
    if ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg) + 0x28) & 0x3FF) == 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = BSUntypedPointerHandle_21_5_hNull;
        return;
    }
    uint32_t value;
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&value);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = value;
}
}   // namespace ns_PlayerCamera_SetCameraTarget

// @f4 0x14124d340
namespace ns_PlayerCamera_CanActivateObjects {
class Actor
{
public:
    bool IsOnMount() const;
};
class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer_2;

class TESCameraState;
class PlayerCamera
{
public:
    bool CanActivateObjects() const;
private:
    enum CameraStates { kFirstPerson = 0, kThirdPerson = 8, kMount = 10 };
    bool QCameraEquals(unsigned int index) const
    {
        TESCameraState* current = *reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0x28);
        TESCameraState* const* states = reinterpret_cast<TESCameraState* const*>(reinterpret_cast<const char*>(this) + 0xE0);
        return current && current == states[index];
    }
    bool IsEnabled() const { return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x30); }
};

// src: PC_PDB_2019 0x14124d340
bool PlayerCamera::CanActivateObjects() const
{
    return IsEnabled() && (QCameraEquals(kFirstPerson) || (QCameraEquals(kThirdPerson) && !pPlayer_2->IsOnMount()) || QCameraEquals(kMount));
}
}   // namespace ns_PlayerCamera_CanActivateObjects

// @f4 0x14124d3b0
namespace ns_PlayerCamera_UpdateTargetLooking {
// The handle-reference base of a reference: a vtable (DeleteThis at slot 1) and the handle/reference count.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class Actor
{
public:
    static Actor* FromHandleRef(BSHandleRefObject* object)
    {
        return reinterpret_cast<Actor*>(reinterpret_cast<uint8_t*>(object) - 0x20);
    }

    void SetLooking(float pitch);  // SetLooking

    uint8_t formData[0x20];
    BSHandleRefObject handleRef;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// An owning reference pointer; the reference count lives in the handle-reference base.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                _InterlockedIncrement(&object->handleRef.refCount);
            T* previous = m_pObject;
            m_pObject = object;
            if (previous)
                previous->handleRef.DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// One slot of the global handle table: the age and in-use bits, and the object's handle-reference base.
struct HandleEntry
{
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer)
{
    const uint32_t value = handle.handle;
    if (value == 0) {
        pointer = 0;
        return false;
    }

    const uint32_t index = value & 0x1fffff;
    const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    pointer = entry.object ? T::FromHandleRef(entry.object) : 0;
    if ((entry.bits & 0x4000000) != 0 && (entry.bits & 0x3e00000) == (value & 0x3e00000) &&
        (static_cast<uint32_t>(pointer.m_pObject->handleRef.refCount) >> 11) == index) {
        return true;
    }
    pointer = 0;
    return false;
}

struct TESCameraState
{
    uint8_t stateData[0x80];
    bool hasCameraNode;

    float FirstPersonState_GetCameraPitchFromNode() const;  // FirstPersonState::GetCameraPitchFromNode
};

struct VATS
{
    float GetPlayerUpdateMult() const;  // GetPlayerUpdateMult
};

struct InterfaceFlags
{
    uint8_t data[0xe01];
    uint8_t menuFlags;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern InterfaceFlags* pPlayer_2;
extern float appTimer_fDelta;
extern float fPitchZeroBlendTime_G_uValue_str;

float hkbBlendCurveUtils_evaluateBlendCurve(int curveType, float t);                 // hkbBlendCurveUtils::evaluateBlendCurve

class PlayerCamera
{
public:
    void* vtable;
    uint8_t cameraData[0x20];
    TESCameraState* currentState;
    uint8_t baseData[0x64 - 0x30];
    BSPointerHandle<Actor> hCameraTarget;
    uint8_t tempReturnStates[0xe0 - 0x68];
    TESCameraState* cameraStates[13];
    uint8_t physicsData[0x198 - 0x148];
    float fTimeInPitchZero;
    float fOriginalPitchToZero;
    uint32_t uiFurnitureCollisionGroup;
    bool bAllowAutoVanityMode;
    bool bBowZoomedIn;
    bool bFreeRotationReady;
    bool bCameraPosBuffered;
    bool bZeroOutPitch;

    void UpdateTargetLooking();
};

// src: PC_PDB_2019 0x14124d3b0
// Points the camera target's head at the first-person pitch, or eases the pitch back to zero.
void PlayerCamera::UpdateTargetLooking()
{
    NiPointer<Actor> spcameraTarget;
    bool found = BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hCameraTarget, spcameraTarget);
    Actor* target = spcameraTarget.m_pObject;
    if (found) {
        TESCameraState* firstPerson = cameraStates[0];
        if (currentState && currentState == firstPerson && firstPerson->hasCameraNode) {
            if (!(pPlayer_2->menuFlags & 0x20))
                target->SetLooking(firstPerson->FirstPersonState_GetCameraPitchFromNode());
        } else if (bZeroOutPitch) {
            const float pitchZeroRate = appTimer_fDelta;
            fTimeInPitchZero += pitchZeroRate * BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult();
            float blend = 1.0f;
            if (fTimeInPitchZero >= fPitchZeroBlendTime_G_uValue_str) {
                bZeroOutPitch = false;
            } else {
                blend = hkbBlendCurveUtils_evaluateBlendCurve(0, fTimeInPitchZero / fPitchZeroBlendTime_G_uValue_str);
            }
            target->SetLooking((1.0f - blend) * fOriginalPitchToZero);
        }
    }
    if (target)
        target->handleRef.DecRefCount();
}
}   // namespace ns_PlayerCamera_UpdateTargetLooking

// @f4 0x14124d4f0
namespace ns_PlayerCamera_ProcessWeaponDrawnChange {
extern void* pPlayer_2;

bool Actor_IsOnMount(void* device);

struct Node;

struct Renderer {
    uint8_t unk00[0xe0];
    Node* slots[16];
};

struct Node {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88(uint8_t enabled);
};

void PlayerCamera_ProcessWeaponDrawnChange(Renderer* renderer, uint8_t enabled)
{
    uint32_t index = Actor_IsOnMount(pPlayer_2) ? 10 : 8;
    Node* node = renderer->slots[index];
    if (node) {
        node->unk88(enabled);
    }
}
}   // namespace ns_PlayerCamera_ProcessWeaponDrawnChange

// @f4 0x14124d550
namespace ns_PlayerCamera_SetCameraOverride {
extern void* pPlayer_2;
extern void PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(void* manager, unsigned char value);

// src: reasoned name; notifies the manager before updating a changed byte property.
void UpdateManagedByteProperty(void* owner, unsigned char value)
{
    void* property = *reinterpret_cast<void**>(static_cast<char*>(owner) + 0xe0);
    if (property) {
        unsigned char* currentValue =
            reinterpret_cast<unsigned char*>(static_cast<char*>(property) + 0x80);
        if (*currentValue != value) {
            PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(pPlayer_2, value);
            *currentValue = value;
        }
    }
}
}   // namespace ns_PlayerCamera_SetCameraOverride

// @f4 0x14124d5a0
namespace ns_PlayerCamera_Set1stPersonCameraPitchOverride {
// The part's byte setting at +0x81.  src: reasoned name
struct Part {
    char unknown000[0x81];
    bool setting;
};

// An object with an optional part at +0xe0.  src: reasoned name
struct Owner {
    char unknown000[0xe0];
    Part* part;

    void PlayerCamera_Set1stPersonCameraPitchOverride(bool value);
};

// Sets the part's setting, if there is a part.
void Owner::PlayerCamera_Set1stPersonCameraPitchOverride(bool value)
{
    if (part)
        part->setting = value;
}
}   // namespace ns_PlayerCamera_Set1stPersonCameraPitchOverride

// @f4 0x14124d5c0
namespace ns_PlayerCamera_SetZeroOutPitch {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
    uint8_t pad65[0x133];
    int m198; // +0x198
    float m19c; // +0x19c
    uint8_t pad1a0[0x8];
    unsigned char m1a8; // +0x1a8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


unsigned char BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
float Actor_GetLooking(void*);

void PlayerCamera_SetZeroOutPitch(Object* apArg1, unsigned char apArg2)
{
    void* tmp;
    apArg1->m1a8 = apArg2;
    tmp = 0;
    if (apArg2 != 0)
    {
        unsigned char result = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&apArg1->m64, &tmp);
        Object2* value4 = (Object2*)tmp;
        if (result != 0)
        {
            void* value2 = tmp;
            float result2 = Actor_GetLooking(tmp);
            apArg1->m198 = 0;
            apArg1->m19c = result2;
            value4 = (Object2*)value2;
        }
        if (value4 != 0)
        {
            Object3* sub = (Object3*)&value4->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->vf1();
            }
        }
    }
}
}   // namespace ns_PlayerCamera_SetZeroOutPitch

// @f4 0x14124d650
namespace ns_PlayerCamera_RestoreCollidedActorFade {
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_FadeIn(void* self);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    uint8_t unk00[0x160];
    uint32_t unk160;
    uint8_t unk164[0x20];
    uint32_t unk184;
    uint8_t unk188[0x24];
    uint8_t unk1ac;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void PlayerCamera_RestoreCollidedActorFade(Cls* self)
{
    void* result = nullptr;
    bool ok = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&self->unk160, &result);
    void* ptr = result;
    if (ok) {
        if (self->unk1ac != 0) {
            Actor_FadeIn(ptr);
        }
        uint32_t v = BSUntypedPointerHandle_21_5_hNull;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->unk160 = v;
        self->unk184 = 0x3f800000U;
    }
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace ns_PlayerCamera_RestoreCollidedActorFade

// @f4 0x14124e5e0
namespace ns_PlayerCamera_SetReferenceCollisionGroupToCamera {
extern "C" void* bhkUtilFunctions_FindFirstCollisionObject(void* self);
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);
extern "C" uint32_t CameraCaster_GetCollisionGroup();
extern "C" void TaskQueueInterface_QueueHavokCollisionLayerGroupChange(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void* TaskQueueInterface_pInstance;

extern "C" int PlayerCamera_SetReferenceCollisionGroupToCamera(void* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    void* rsi = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(self);
    uint32_t edi = 0;
    uint32_t ebx = 0xFFFFFFFFU;
    if (rsi != nullptr) {
        void* rax = bhkUtilFunctions_FindFirstCollisionObject(rsi);
        if (rax != nullptr) {
            uint32_t out;
            bhkNPCollisionObject_GetCollisionFilterInfo(rax, &out);
            ebx = out;
            edi = ebx & 0x7f;
            ebx >>= 0x10;
        }
        uint32_t eax = CameraCaster_GetCollisionGroup();
        TaskQueueInterface_QueueHavokCollisionLayerGroupChange(TaskQueueInterface_pInstance, rsi, edi, eax);
    }
    return static_cast<int>(ebx);
}
}   // namespace ns_PlayerCamera_SetReferenceCollisionGroupToCamera

// @f4 0x14124e660
namespace ns_PlayerCamera_RestoreReferenceCollisionGroup {
extern "C" void* bhkUtilFunctions_FindFirstCollisionObject(void* self);
extern "C" void* bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);
extern "C" void TaskQueueInterface_QueueHavokCollisionLayerGroupChange(void* a, void* b, uint32_t c, uint32_t d);
extern "C" void* TaskQueueInterface_pInstance;

struct Cls {
    void** vtable;
};

extern "C" void PlayerCamera_RestoreReferenceCollisionGroup(Cls* self, uint32_t flags)
{
    void* rax = reinterpret_cast<void*(*)(Cls*)>(self->vtable[0x8c])(self);
    void* rdi = rax;
    uint32_t ebx = 0;
    void* r = bhkUtilFunctions_FindFirstCollisionObject(rax);
    if (r != nullptr) {
        void* out;
        uint32_t* p = static_cast<uint32_t*>(bhkNPCollisionObject_GetCollisionFilterInfo(r, &out));
        ebx = *p & 0x7f;
    }
    TaskQueueInterface_QueueHavokCollisionLayerGroupChange(TaskQueueInterface_pInstance, rdi, ebx, flags);
}
}   // namespace ns_PlayerCamera_RestoreReferenceCollisionGroup

// @f4 0x14124e6d0
namespace ns_PlayerCamera_StartAutoVanityMode {
// Owner of a target reference whose handle is cached when the target changes.
struct TargetTrackingState {
    uint8_t unk00[0x28];
    void* target;
    uint8_t unk30[0x64 - 0x30];
    uint32_t targetHandle;
    uint8_t unk68[0xe8 - 0x68];
    void* lastTarget;
};

extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* pPlayer_2;

bool PlayerControls_QAllowChangePOV(void* manager);
bool Actor_IsOnMount(void* ref);
uint32_t* Actor_GetMountHandle(void* ref, uint32_t* handle);
void PlayerCamera_PushState(TargetTrackingState* state, int reason);

// src: reasoned name; refreshes the cached handle when the target changed, then requests an update.
void TargetTrackingState_Refresh(TargetTrackingState* state)
{
    if (state->target && state->target == state->lastTarget) {
        return;
    }
    if (!PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls)) {
        return;
    }
    if (Actor_IsOnMount(pPlayer_2)) {
        uint32_t handle;
        state->targetHandle = *Actor_GetMountHandle(pPlayer_2, &handle);
    }
    PlayerCamera_PushState(state, 1);
}
}   // namespace ns_PlayerCamera_StartAutoVanityMode

// @f4 0x14124e740
namespace ns_PlayerCamera_StopAutoVanityMode {
extern "C" bool Actor_IsOnMount(void* self);
extern "C" void* Actor_GetMountHandle(void* self, void* out);
extern "C" void* PlayerCamera_PopState(void* self);
extern "C" void TESCamera_SetState(void* self, void* arg);
extern "C" void* pPlayer_2;
extern "C" int hPlayer_2;

struct Cls {
    uint8_t unk00[0x28];
    void* unk28;
    uint8_t unk30[0x34];
    int unk64;
    uint8_t unk68[0x80];
    void* unk_e8;
};

extern "C" void PlayerCamera_StopAutoVanityMode(Cls* self)
{
    void* rax = self->unk28;
    if (rax != nullptr && rax == self->unk_e8) {
        if (Actor_IsOnMount(pPlayer_2)) {
            void* out;
            void* p = Actor_GetMountHandle(pPlayer_2, &out);
            if (self->unk64 == *reinterpret_cast<int*>(p)) {
                self->unk64 = hPlayer_2;
            }
        }
    } else {
        return;
    }
    void* r = PlayerCamera_PopState(self);
    TESCamera_SetState(self, r);
}
}   // namespace ns_PlayerCamera_StopAutoVanityMode

// @f4 0x14124e7b0
namespace ns_PlayerCamera_QCameraState {
struct Object
{
    void* PlayerCamera_QCameraState(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object::PlayerCamera_QCameraState(uint32_t index) const
{
    return items[index];
}
}   // namespace ns_PlayerCamera_QCameraState

// @f4 0x14124e7d0
namespace ns_PlayerCamera_QCameraState_2 {
struct Object
{
    void* PlayerCamera_QCameraState_2(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object::PlayerCamera_QCameraState_2(uint32_t index) const
{
    return items[index];
}
}   // namespace ns_PlayerCamera_QCameraState_2

// @f4 0x14124e7f0
namespace ns_PlayerCamera_QCameraEquals {
// PlayerCamera_QCameraEquals: true when the current target is set and equals the target stored in the given
// slot.

struct TargetSlots
{
    bool PlayerCamera_QCameraEquals(unsigned int a_slot) const;

    unsigned char pad00[0x28];
    void* current;
    unsigned char pad30[0xe0 - 0x30];
    void* slots[1];
};

bool TargetSlots::PlayerCamera_QCameraEquals(unsigned int a_slot) const
{
    return current && current == slots[a_slot];
}
}   // namespace ns_PlayerCamera_QCameraEquals

// @f4 0x14124e820
namespace ns_PlayerCamera_QThirdPersonCameraState {
struct Object
{
    void* PlayerCamera_QThirdPersonCameraState(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object::PlayerCamera_QThirdPersonCameraState(uint32_t index) const
{
    return items[index];
}
}   // namespace ns_PlayerCamera_QThirdPersonCameraState

// @f4 0x14124e840
namespace ns_PlayerCamera_QThirdPersonCameraState_2 {
struct Object
{
    void* PlayerCamera_QThirdPersonCameraState_2(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* Object::PlayerCamera_QThirdPersonCameraState_2(uint32_t index) const
{
    return items[index];
}
}   // namespace ns_PlayerCamera_QThirdPersonCameraState_2

// @f4 0x14124e860
namespace ns_PlayerCamera_PushState {
uint64_t BSTArray_Add_PlayerCamera_2(uint64_t, uint64_t);
uint64_t TESCamera_SetState(uint64_t, uint64_t);
uint64_t BSTArray_Add_PlayerCamera(uint64_t, uint64_t);

uint64_t PlayerCamera_PushState(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8) + 0xe0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value2 == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x110);
        if (!(value2 != value3)) {
            const uint64_t callResult1 = BSTArray_Add_PlayerCamera((arg1 + 0x68), value1);
            return value1;
        }
        const uint64_t callResult1 = BSTArray_Add_PlayerCamera_2((arg1 + 0x68), arg1 + 0x28);
        const uint64_t callResult2 = TESCamera_SetState(arg1, value1);
        return value1;
    }
    const uint64_t callResult1 = BSTArray_Add_PlayerCamera_2((arg1 + 0x68), arg1 + 0x28);
    const uint64_t callResult2 = TESCamera_SetState(arg1, value1);
    return value1;
}
}   // namespace ns_PlayerCamera_PushState

// @f4 0x14124e8d0
namespace ns_PlayerCamera_PushStateQuick {
class Counted
{
public:
    virtual ~Counted();
    uint32_t pad08;
    uint32_t pad0c;
    volatile long refCount;         // 0x10
};

struct Table
{
    char pad00[0x78];
    Counted* items[1];    // 0x78 (from the table at 0x68)

    void BSTArray_Add_PlayerCamera_2(Counted** current);
};

struct Owner
{
    char pad00[0x28];
    Counted* current;     // 0x28
    char pad30[0x68 - 0x30];
    Table table;          // 0x68

    Counted* PlayerCamera_PushStateQuick(uint32_t index);
};

Counted* Owner::PlayerCamera_PushStateQuick(uint32_t index)
{
    Counted* item = table.items[index];
    Counted** slot = &current;
    table.BSTArray_Add_PlayerCamera_2(slot);
    Counted* old = *slot;
    if (item != old)
    {
        if (item)
            _InterlockedIncrement(&item->refCount);
        *slot = item;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return item;
}
}   // namespace ns_PlayerCamera_PushStateQuick

// @f4 0x14124e930
namespace ns_PlayerCamera_PopState {
class Actor;
class NiNode;
class TESCameraState;
struct IdleInputEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;

// src: modding community
class TESCamera
{
public:
    virtual ~TESCamera();

private:
    float rotationX;
    float rotationY;
    NiPoint3 translation;
    float zoom;
    NiNode* cameraRoot;
    TESCameraState* currentState;
    bool enabled;
};

// src: RTTI; input time is a reasoned name
class BSInputEventReceiver
{
public:
    virtual ~BSInputEventReceiver();

private:
    uint32_t inputTime;
};

// src: modding community
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

private:
    bool inputEventHandlingEnabled;
};

// src: RTTI; reference count is inferred from intrusive release
struct BSIntrusiveRefCounted
{
    long refCount;
};

// src: PC_PDB_2019 layout
class TESCameraState : public BSInputEventUser, public BSIntrusiveRefCounted
{
private:
    TESCamera& rCamera;
    unsigned int uiID;
};

// src: PC_PDB_2019 type name
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

// src: PC_PDB_2019 type name; pointer access and destruction are inferred
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        RefCountPolicy::Release(pointer);
    }

    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI; capacity and local storage are inferred from buffer selection
template <size_t ByteCount>
class BSTSmallArrayHeapAllocator
{
public:
    void* data()
    {
        return local ? storage.buffer : storage.heap;
    }

private:
    uint32_t capacity : 31;
    uint32_t local : 1;

    union
    {
        uintptr_t buffer[ByteCount / sizeof(uintptr_t)];
        void* heap;
    } storage;
};

// src: PC_PDB_2019 type name; array operations are inferred from the stack pop
template <class T, size_t InlineCount>
class BSTSmallArray : private BSTSmallArrayHeapAllocator<InlineCount * sizeof(T)>,
                      private BSTArrayBase
{
public:
    bool empty() const { return size == 0; }

    T& back() { return static_cast<T*>(this->data())[size - 1]; }

    void pop_back()
    {
        DestructItems(size - 1, 1);
        --size;
    }

private:
    // src: PC_PDB_2019 member name
    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data()) + index;
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
};

// src: PC_PDB_2019 base types
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class Storage>
class BSTSingletonSDM {};

// src: PC_PDB_2019 member type; handle value is inferred from its representation
template <unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle
{
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle
{
    Handle handle;
};

// src: PC_PDB_2019 layout through CameraStatesA
class PlayerCamera : public TESCamera,
                     public BSInputEventReceiver,
                     public BSTEventSink<IdleInputEvent>,
                     public BSTEventSink<UserEventEnabledEvent>,
                     public BSTEventSink<OtherEventEnabledEvent>,
                     public BSTSingletonSDM<PlayerCamera, BSTSingletonSDMOpStaticBuffer>
{
private:
    TESCameraState* PopState();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCameraTarget;
    BSTSmallArray<BSTSmartPointer<TESCameraState>, 13> TempReturnStatesA;
    BSTSmartPointer<TESCameraState> CameraStatesA[13];
};

// src: PC_PDB_2019 0x14124e930
TESCameraState* PlayerCamera::PopState()
{
    if (!TempReturnStatesA.empty())
    {
        TESCameraState* state = TempReturnStatesA.back().get();
        TempReturnStatesA.pop_back();
        return state;
    }

    return CameraStatesA[0].get();
}
}   // namespace ns_PlayerCamera_PopState

// @f4 0x14124e9d0
namespace ns_PlayerCamera_lambda_9293f56e_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerCamera_lambda_9293f56e_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_PlayerCamera_lambda_9293f56e_operator_call

// @f4 0x14124ea00
namespace ns_PlayerCamera_lambda_db7ce5b6_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int PlayerCamera_lambda_db7ce5b6_operator_call(void *object) {
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace ns_PlayerCamera_lambda_db7ce5b6_operator_call

// @f4 0x14124eac0
namespace ns_PlayerCamera_lambda_426cc64a_operator_call {
// Table visitor: hands each non-null value and its key to the table at offset 0x200 of the global manager, and
// never stops the walk early.

struct ManagedTable
{
	void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* a_value, uint32_t a_key);
};

struct Manager
{
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	ManagedTable table;  // 200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

bool PlayerCamera_lambda_426cc64a_operator_call(const uint32_t& a_key, void* const& a_value)
{
	if (a_value)
		BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table.BSResource_Streamer_RescheduleEntry_BSAnimationDBData(a_value, a_key);
	return false;
}
}   // namespace ns_PlayerCamera_lambda_426cc64a_operator_call

// @f4 0x14124eb40
namespace ns_PlayerCamera_lambda_91449d16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCamera_lambda_91449d16_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_PlayerCamera_lambda_91449d16_operator_call

// @f4 0x14124ebd0
namespace ns_PlayerCamera_lambda_738ab4e1_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCamera_lambda_738ab4e1_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCamera_lambda_738ab4e1_operator_call

// @f4 0x14124ec20
namespace ns_PlayerCamera_lambda_738ab4e1_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCamera_lambda_738ab4e1_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCamera_lambda_738ab4e1_helper_func_cdecl

// @f4 0x14124eca0
namespace ns_PlayerCamera_lambda_e272b9fc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayerCamera_lambda_e272b9fc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PlayerCamera_lambda_e272b9fc_operator_call

// @f4 0x14124ecc0
namespace ns_PlayerCamera_lambda_e272b9fc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool PlayerCamera_lambda_e272b9fc_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_PlayerCamera_lambda_e272b9fc_helper_func_cdecl

// @f4 0x14124ed70
namespace ns_PlayerCamera_lambda_9c90f6ec_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int PlayerCamera_lambda_9c90f6ec_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_PlayerCamera_lambda_9c90f6ec_operator_call

// @f4 0x14124edb0
namespace ns_PlayerCamera_lambda_a3da07a4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PlayerCamera_lambda_a3da07a4_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_PlayerCamera_lambda_a3da07a4_operator_call

// @f4 0x14124edf0
namespace ns_PlayerCamera_lambda_c6aa403a_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t PlayerCamera_lambda_c6aa403a_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_PlayerCamera_lambda_c6aa403a_operator_call

// @f4 0x14124ee90
namespace ns_BSTArray_Add_PlayerCamera {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_Add_PlayerCamera(void* pThis, void* a2) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_vftable;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x70, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = a2;
            if (a2) {
                _InterlockedIncrement((long*)((char*)a2 + 0x10));
            }
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_PlayerCamera

// @f4 0x14124efb0
namespace ns_Find_TESCameraState_BleedoutCameraState_104 {
uint32_t Find_BleedoutCameraState(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_TESCameraState_BleedoutCameraState_104

// @f4 0x14124f010
namespace ns_Find_PlayerCamera {
uint32_t Find_PlayerCamera(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCamera

// @f4 0x14124f070
namespace ns_Find_PlayerCamera_2 {
uint32_t Find_PlayerCamera_2(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCamera_2

// @f4 0x14124f0d0
namespace ns_Find_TESCameraState_104_BleedoutCameraState {
typedef uint64_t Elem;
struct SmallArr {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            Elem* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(SmallArr* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_TESCameraState_104_BleedoutCameraState

// @f4 0x14124f130
namespace ns_Find_PlayerCamera_3 {
typedef uint64_t Elem;
struct SmallArr {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            Elem* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(SmallArr* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_PlayerCamera_3

// @f4 0x14124f190
namespace ns_Find_PlayerCamera_4 {
typedef uint64_t Elem;
struct SmallArr {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            Elem* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(SmallArr* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_PlayerCamera_4

// @f4 0x14124f1f0
namespace ns_BSTArray_ctor_TESCameraState {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
};

TargetObject* BSTArray_ctor_TESCameraState(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x70);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESCameraState

// @f4 0x14124f2b0
namespace ns_BSTSmallArray_ctor_TESCameraState {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
};

TargetObject* BSTSmallArray_ctor_TESCameraState(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x70);
    return self;
}
}   // namespace ns_BSTSmallArray_ctor_TESCameraState

// @f4 0x14124f350
namespace ns_BleedoutCameraState_ctor {
// src: RTTI
class TESCamera;

struct Object
{
    Object(const Object& other)
    {
        _mm_store_ps(rows[0], _mm_load_ps(other.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(other.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(other.rows[2]));
    }

    __declspec(align(16)) float rows[3][4];
};

extern const Object NiMatrix3_IDENTITY;

struct Object2
{
    Object2() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    unsigned int soundID;
    bool assumeSuccess;
    unsigned char state;
};

struct Object3
{
    Object3() : object(0) {}

    void* object;
};

// src: PC_PDB_2019 0x141250ab0
class ThirdPersonState
{
public:
    ThirdPersonState(TESCamera& arCamera, unsigned int auiID);  // src: PC_PDB_2019 0x141250ab0
    virtual ~ThirdPersonState();  // src: symbol map 0x14083d3a0

    char unk08[0x130];
};

// src: RTTI
class BleedoutCameraState : public ThirdPersonState
{
public:
    BleedoutCameraState(TESCamera& arCamera, unsigned int auiID);

    Object RotationMtx;
    float fZoom;
    float fPitch;
    float fYaw;
    float fRandHeading;
    Object3 spAnimatedBone;
    Object2 ActiveSound;
    bool bUseCurrentHeading;
};

// src: PC_PDB_2019 0x14124f350
BleedoutCameraState::BleedoutCameraState(TESCamera& arCamera, unsigned int auiID)
    : ThirdPersonState(arCamera, auiID),
      RotationMtx(NiMatrix3_IDENTITY),
      fZoom(200.0f),
      fPitch(0.52359879f),
      fYaw(0.0f),
      bUseCurrentHeading(false)
{
}
}   // namespace ns_BleedoutCameraState_ctor

// @f4 0x14124f450
namespace ns_FreeCameraState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    float m28; // +0x28
    float m2c; // +0x2c
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    int m54; // +0x54
};

extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char FreeCameraState_vftable[];

Object* FreeCameraState_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m10 = 0;
    (&apArg1->m0)[0] = FreeCameraState_vftable;
    apArg1->m8 = 1;
    apArg1->m18 = apArg2;
    apArg1->m20 = apArg3;
    apArg1->m28 = NiPoint3_ZERO;
    apArg1->m2c = NiPoint3_ZERO_y;
    apArg1->m30 = NiPoint3_ZERO_z;
    apArg1->m34 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m38 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->m3c = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m40 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->m44 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m48 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->m4c = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m50 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    (&apArg1->m54)[0] = 0;
    return apArg1;
}
}   // namespace ns_FreeCameraState_ctor

// @f4 0x14124f510
namespace ns_FurnitureCameraState_ctor {
extern uint8_t FurnitureCameraState_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void ThirdPersonState_ctor(void);

uint64_t * FurnitureCameraState_ctor(uint64_t *argument1)
{
  ThirdPersonState_ctor();
  *argument1 = reinterpret_cast<uint64_t>(FurnitureCameraState_vftable);
  *(uint32_t *)(argument1 + 0x27) = 0;
  *(float *)((int64_t)argument1 + 0x13c) = NiPoint3_ZERO;
  *(float *)(argument1 + 0x28) = NiPoint3_ZERO_y;
  *(float *)((int64_t)argument1 + 0x144) = NiPoint3_ZERO_z;
  argument1[0x29] = 0;
  *(uint32_t *)(argument1 + 0x2a) = 0;
  *(uint16_t *)((int64_t)argument1 + 0x154) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x156) = 0;
  return argument1;
}
}   // namespace ns_FurnitureCameraState_ctor

// @f4 0x14124f600
namespace ns_BSTArray_dtor_TESCameraState {
// src: PC_PDB_2019 0x14124f600
// BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >
// ::~BSTArray() (Game/AI/Camera/PlayerCamera.cpp): releases the camera states, frees the storage and the
// BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (TESCameraState, reduced: intrusive count at +0x10)
class TESCameraState
{
public:
    virtual ~TESCameraState();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    char unk08[0x10 - 0x08];
    volatile long uiRefCount;   // 10
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >;
}   // namespace ns_BSTArray_dtor_TESCameraState

// @f4 0x14124f6f0
namespace ns_BleedoutCameraState_dtor {
uint64_t BSFixedString_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BleedoutCameraState_vftable[];
extern unsigned char ThirdPersonState_vftable[];
extern unsigned char BSInputEventUser_vftable[];

uint64_t BleedoutCameraState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BleedoutCameraState_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x180);
    if (!(value231 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface_2c*>(value231)->Invoke();
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ThirdPersonState_vftable);
    if (!(value471 == 0)) {
        const uint32_t atomicValue691 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value471)->value));
        if (!(atomicValue691 != 0)) {
            const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value471);
            reinterpret_cast<DispatchInterface_4e*>(value471)->Invoke();
        }
    }
    BSFixedString_dtor(arg1 + 0xc8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSInputEventUser_vftable);
    return reinterpret_cast<uintptr_t>(BSInputEventUser_vftable);
}
}   // namespace ns_BleedoutCameraState_dtor

// @f4 0x14124f770
namespace ns_PlayerCameraTransitionState_dtor {
extern "C" void* BSInputEventUser_vftable;

struct RefCounted {
    void* vtable;
    uint8_t unk08[8];
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t unk08[0x30];
    RefCounted* ptr38;
    RefCounted* ptr40;
};

extern "C" void PlayerCameraTransitionState_dtor(Cls* self)
{
    RefCounted* p40 = self->ptr40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p40);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p40, 1);
        }
    }
    RefCounted* p38 = self->ptr38;
    if (p38 != nullptr) {
        if (_InterlockedDecrement(&p38->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p38);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p38, 1);
        }
    }
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_PlayerCameraTransitionState_dtor

// @f4 0x14124f7d0
namespace ns_hkRefPtr_hknpBSWorld_operator_assign_PlayerCamera {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpBSWorld_operator_assign_PlayerCamera(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_operator_assign_PlayerCamera

// @f4 0x14124f860
namespace ns_hkRefPtr_hknpShape_operator_assign_PlayerCamera {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpShape_operator_assign_PlayerCamera(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpShape_operator_assign_PlayerCamera

// @f4 0x14124f990
namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESCameraState {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_TESCameraState(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 16)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESCameraState

// @f4 0x14124fa00
namespace ns_AutoVanityState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AutoVanityState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AutoVanityState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AutoVanityState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_AutoVanityState_scalar_deleting_dtor

// @f4 0x14124fa60
namespace ns_BleedoutCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BleedoutCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BleedoutCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BleedoutCameraState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BleedoutCameraState_scalar_deleting_dtor

// @f4 0x14124fac0
namespace ns_FirstPersonState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FirstPersonState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FirstPersonState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FirstPersonState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FirstPersonState_scalar_deleting_dtor

// @f4 0x14124fb20
namespace ns_FreeCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FreeCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FreeCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FreeCameraState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FreeCameraState_scalar_deleting_dtor

// @f4 0x14124fb80
namespace ns_FurnitureCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FurnitureCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FurnitureCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FurnitureCameraState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_FurnitureCameraState_scalar_deleting_dtor

// @f4 0x14124fbe0
namespace ns_IronSightsState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IronSightsState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IronSightsState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IronSightsState_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IronSightsState_scalar_deleting_dtor

// @f4 0x14124fc40
namespace ns_PlayerCamera_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PlayerCamera_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PlayerCamera_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PlayerCamera_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PlayerCamera_scalar_deleting_dtor

// @f4 0x14124fca0
namespace ns_PlayerCameraTransitionState_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    Object3* m38; // +0x38
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PlayerCameraTransitionState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        Object2* value = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m10) == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m38 != 0)
    {
        Object3* value3 = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m10) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m0 = BSInputEventUser_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PlayerCameraTransitionState_scalar_deleting_dtor

// @f4 0x14124fd50
namespace ns_BSTArray_Add_PlayerCamera_2 {
// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[N];
    } data;
};

// An object with an intrusive reference count at +0x10.
struct RefCountedEntry {
    void* m_unk00;
    void* m_unk08;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer {
    RefCountedEntry* m_object;

    EntryPointer(const EntryPointer& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A small array of smart pointers (104 bytes inside the object).
struct EntryPointerSmallArray : BSTSmallArrayHeapAllocator<0x68> {
    BSTArrayBase base;

    uint32_t BSTArray_Add_PlayerCamera_2(const EntryPointer& a_item);
};

// Appends a copy of a_item; returns its index, or -1 when the array could not grow.
uint32_t EntryPointerSmallArray::BSTArray_Add_PlayerCamera_2(const EntryPointer& a_item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(EntryPointer));
    if (index != 0xFFFFFFFF) {
        EntryPointer* items = local ? reinterpret_cast<EntryPointer*>(data.inlineData) : static_cast<EntryPointer*>(data.heap);
        new (&items[index]) EntryPointer(a_item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCamera_2

// @f4 0x14124fdd0
namespace ns_BSTArray_AddUninitialized_TESCameraState {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_TESCameraState();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_TESCameraState()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_TESCameraState

// @f4 0x14124fe10
namespace ns_BSTArray_Clear_TESCameraState {
// src: PC_PDB_2019 0x14124fe10
// void BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >
// ::Clear(bool abFreeMemory) (Game/AI/Camera/PlayerCamera.cpp): releases the camera states and, when asked, frees the
// storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (TESCameraState, reduced: intrusive count at +0x10)
class TESCameraState
{
public:
    virtual ~TESCameraState();

    char unk08[0x10 - 0x08];
    volatile long uiRefCount;   // 10
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

template void BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >::Clear(
    bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_TESCameraState

// @f4 0x14124fea0
namespace ns_BSTArray_DestructItems_TESCameraState {
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[8];
    long references;
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    RefCounted* elements;
};

void BSTArray_DestructItems_TESCameraState(ElementArray* object, uint32_t index, uint32_t count)
{
    RefCounted** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (RefCounted**)object->elements;
    RefCounted** current = elements + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            RefCounted* element = *current;
            if (element != NULL && InterlockedDecrement(&element->references) == 0)
                element->unknown000(1);
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_TESCameraState

// @f4 0x14124ff70
namespace ns_BSTArray_MoveItems_TESCameraState {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x70)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace ns_BSTArray_MoveItems_TESCameraState

// @f4 0x1412500c0
namespace ns_BSTArray_Remove_TESCameraState {
struct Ref {
    virtual void Destroy(uint32_t flags);
    uint64_t unk08;
    long refCount;
};

struct Arr {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        Ref** ptr;
        Ref* inlineBuf[13];
    } data;
    BSTArrayBase base;

    Ref** GetData() {
        return (capacityAndFlags >> 31) ? data.inlineBuf : data.ptr;
    }
};

// src: PC_PDB_2019 0x1412500c0
void BSTArray_Remove_TESCameraState(Arr* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        if (arr->GetData()) {
            Ref** it = arr->GetData();
            if (size) {
                size_t i = size;
                do {
                    Ref* p = *it;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    ++it;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Ref** it = arr->GetData() + index;
    if (count) {
        size_t i = count;
        do {
            Ref* p = *it;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->GetData(), index, index + count, moveCount, sizeof(Ref*));
    arr->base.size -= count;
}
}   // namespace ns_BSTArray_Remove_TESCameraState

// @f4 0x1412501e0
namespace ns_BSTArray_RemoveLast_TESCameraState {
struct StackValue
{
    virtual void Destroy(uint32_t deleteFlags);

    void* typeInfo;
    long referenceCount;
};

struct ValueStack
{
    uint32_t storageFlags;
    union
    {
        StackValue** heapValues;
        StackValue* inlineValues[13];
    };
    uint32_t count;

    void BSTArray_RemoveLast_TESCameraState();

    StackValue** Data()
    {
        if (storageFlags & 0x80000000)
            return inlineValues;
        return heapValues;
    }
};

void ValueStack::BSTArray_RemoveLast_TESCameraState()
{
    uint32_t last = count - 1;
    StackValue* value = Data()[last];
    if (value && _InterlockedDecrement(&value->referenceCount) == 0)
        value->Destroy(1);
    --count;
}
}   // namespace ns_BSTArray_RemoveLast_TESCameraState

// @f4 0x142ac4500
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera

// @f4 0x142ac4530
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCamera {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCamera()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCamera

// @f4 0x142ac4540
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCamera {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCamera

// @f4 0x142ac4590
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera

// @f4 0x142ac45a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera

// @f4 0x142ac45b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera

// @f4 0x142ac45c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera

// @f4 0x142ac45d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera

// @f4 0x142ac45e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera

// @f4 0x142ac45f0
namespace ns_init_DEG_15_PlayerCamera {
extern float DEG_1_PlayerCamera;
extern float real_41700000;
extern float DEG_15_PlayerCamera;

void init_DEG_15_PlayerCamera()
{
	DEG_15_PlayerCamera = real_41700000 * DEG_1_PlayerCamera;
}
}   // namespace ns_init_DEG_15_PlayerCamera

// @f4 0x142ac4610
namespace ns_init_DEG_1_PlayerCamera {
extern float DEG_TO_RAD_PlayerCamera;
extern float DEG_1_PlayerCamera;

void init_DEG_1_PlayerCamera()
{
    DEG_1_PlayerCamera = DEG_TO_RAD_PlayerCamera;
}
}   // namespace ns_init_DEG_1_PlayerCamera

// @f4 0x142ac4630
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCamera {
extern unsigned char EmptyIdentifierSC_PlayerCamera[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCamera()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PlayerCamera, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCamera

// @f4 0x142ac4700
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCamera {
extern float fHk2BSScaleSC_PlayerCamera;
extern float fBS2HkScaleSC_PlayerCamera;

float init_bhkConvert_fBS2HkScaleSC_PlayerCamera()
{
    fBS2HkScaleSC_PlayerCamera = 1.0f / fHk2BSScaleSC_PlayerCamera;
    return 1.0f / fHk2BSScaleSC_PlayerCamera;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCamera

// @f4 0x142ac4b80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCamera {
extern float DEG_15_PlayerCamera;
extern float fMaxAngleToConsiderForwardC_PlayerCamera;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCamera()
{
    fMaxAngleToConsiderForwardC_PlayerCamera = DEG_15_PlayerCamera;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCamera

// @f4 0x142ac4ba0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera {
extern float DEG_15_PlayerCamera;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera = DEG_15_PlayerCamera;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera

// @f4 0x142ac4ca0
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCamera {
extern float DEG_1_PlayerCamera;
extern float fSmallAngleS_PlayerCamera;

void init_Movement_Constants_fSmallAngleS_PlayerCamera()
{
    fSmallAngleS_PlayerCamera = DEG_1_PlayerCamera;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCamera

// @f4 0x142ac4cc0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCamera {
extern float DEG_1_PlayerCamera;
extern float fSmallAngleSpeedS_PlayerCamera;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerCamera()
{
    fSmallAngleSpeedS_PlayerCamera = DEG_1_PlayerCamera;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCamera

// @f4 0x142ac4e60
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCamera {
extern float fBS2HkScaleSC_PlayerCamera;
extern float vBS2HkScaleSC_PlayerCamera;
extern float vBS2HkScaleSC_m128_f32_1_PlayerCamera;
extern float vBS2HkScaleSC_m128_f32_2_PlayerCamera;

void init_bhkConvert_vBS2HkScaleSC_PlayerCamera()
{
	vBS2HkScaleSC_PlayerCamera = fBS2HkScaleSC_PlayerCamera;
	vBS2HkScaleSC_m128_f32_1_PlayerCamera = fBS2HkScaleSC_PlayerCamera;
	vBS2HkScaleSC_m128_f32_2_PlayerCamera = fBS2HkScaleSC_PlayerCamera;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCamera

// @f4 0x142ac4e90
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCamera {
extern float fHk2BSScaleSC_PlayerCamera;
extern float vHk2BSScaleSC_PlayerCamera;
extern float vHk2BSScaleSC_m128_f32_1_PlayerCamera;
extern float vHk2BSScaleSC_m128_f32_2_PlayerCamera;

void init_bhkConvert_vHk2BSScaleSC_PlayerCamera()
{
	vHk2BSScaleSC_PlayerCamera = fHk2BSScaleSC_PlayerCamera;
	vHk2BSScaleSC_m128_f32_1_PlayerCamera = fHk2BSScaleSC_PlayerCamera;
	vHk2BSScaleSC_m128_f32_2_PlayerCamera = fHk2BSScaleSC_PlayerCamera;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCamera

// @f4 0x142bef2d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCamera

// @f4 0x142bef330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera

// @f4 0x142bef340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera

// @f4 0x142bef350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera

// @f4 0x142bef360
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera

// @f4 0x142bef370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera

// @f4 0x142bef380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera
