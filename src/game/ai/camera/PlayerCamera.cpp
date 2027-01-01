// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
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
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefCounted.h"
#include "shared/SharedObject.h"
#include "shared/TESCameraState.h"
#include "shared/Vector3.h"
#include "hknpCollisionTypes.h"
#include "NiAVObject.h"
#include "BSFixedString.h"
#include "NiPoint2.h"
#include "BSTEventSink.h"
#include "Actor.h"
#include "shared/Part.h"
#include "shared/ProcessLists.h"
#include "shared/NiQuaternion.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "NiMatrix3.h"
#include "shared/HandleManager.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "shared/BSInputEventUser.h"
#include "shared/Form.h"
#include "fields/FurnitureCameraState.h"
#include "types/InputEvent.h"
#include "types/PlayerControls.h"
#include "types/UI.h"
#include "types/TaskQueueInterface.h"
#include "types/NiNode.h"
#include "types/BSInputEventReceiver.h"
#include "types/UserEventEnabledEvent.h"
#include "types/OtherEventEnabledEvent.h"
#include "BSTSingletonSDM.h"
#include "types/BSSceneGraph.h"
#include "types/NiCamera.h"
#include "TESForm.h"
#include "types/VATS.h"
#include "types/TESCamera.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/CameraStates.h"
#include "enums/INPUT_EVENT_TYPE.h"
#include "BSHandleRefObject.h"
#include "enums/PlayerCameraTransitionState_InterpolationType.h"
#include "types/PlayerCamera.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTSmallArray_TESCameraState.h"
#include "layout/BSTSmartPointer_TESCameraState.h"
#include "layout/PlayerCamera.h"

template <class L, class R> struct ArrayEqualFunctor;
class BleedoutCameraState;
class FurnitureCameraState;

// @f4 0x1412489b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCamera_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCamera_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_PlayerCamera_lambda_3917b636_operator_call

// @f4 0x141248a00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCamera_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCamera_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCamera_lambda_4b841932_operator_call

// @f4 0x141249a10  game/ai/camera/PlayerCamera.cpp:440
namespace ns_PlayerCamera_UpdateFreeCamera {
void TESCamera_Update();

void PlayerCamera_UpdateFreeCamera(void)
{
    TESCamera_Update();
    return;
}
}   // namespace ns_PlayerCamera_UpdateFreeCamera

// @f4 0x141249a20  game/ai/camera/PlayerCamera.cpp:310
namespace ns_PlayerCamera_PerformInputProcessing {

class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
    uint8_t InputEventHandlingEnabled;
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
    uint64_t spCameraRoot_m_pObject;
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
    uint64_t spCameraShape_m_pntr;
    uint64_t spPhysicsWorld_m_pntr;
    uint64_t unk160;
    float fWorldFOV;
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    float fFOVAdjustTarget;
    float fFOVAdjustPerSec;
    float fFOVAnimatorAdjust;
    float fCollisionDistPercent;
    float fCurPlayerVisible;
    float bufferedCameraPos_x;
    float bufferedCameraPos_y;
    float bufferedCameraPos_z;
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
    for (const InputEvent* pcurrEvent = apQueueHead; pcurrEvent; pcurrEvent = pcurrEvent->pNext) {
        if (pcurrEvent->eHandled == InputEvent::HR_HANDLED_STOP)
            continue;
        BSInputEventUser* st = pCurrentState;
        if (st->InputEventHandlingEnabled && st->ShouldHandleEvent(pcurrEvent)) {
            switch (pcurrEvent->eEventType) {
            case IET_BUTTON: st->OnButtonEvent(pcurrEvent); break;
            case IET_CHAR: st->OnCharEvent(pcurrEvent); break;
            case IET_MOUSE_MOVE: st->OnMouseMoveEvent(pcurrEvent); break;
            case IET_CURSOR_MOVE: st->OnCursorMoveEvent(pcurrEvent); break;
            case IET_THUMBSTICK: st->OnThumbstickEvent(pcurrEvent); break;
            case IET_DEVICE_CONNECT: st->OnDeviceConnectEvent(pcurrEvent); break;
            case IET_KINECT: st->OnKinectEvent(pcurrEvent); break;
            }
        }
        if (bTrailerCameraMode)
            pCameraState3->HandleInputEvent(pcurrEvent);
    }
}
}   // namespace ns_PlayerCamera_PerformInputProcessing

// @f4 0x141249b50  game/ai/camera/PlayerCamera.cpp:333
namespace ns_PlayerCamera_SetEnabled {
// src: PC_PDB_2019 0x141249b50

extern "C" __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;
extern "C" const float fBS2HkScaleSC_PlayerCamera;
extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;

class TESCamera {
public:
    virtual void SetEnabled(bool abEnabled);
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

struct NiNode { char m_pad00[0xa0]; float m_kWorld_m_Translate_x, m_kWorld_m_Translate_y, m_kWorld_m_Translate_z; };

class PlayerCamera : public TESCamera {
public:
    char m_pad08[0x18];
    NiNode* spCameraRoot;              // 0x20
    char m_pad28[0x120];
    hknpBodyId CameraBodyId;              // 0x148
    char m_pad14c[0xc];
    hknpBSWorld* spPhysicsWorld;             // 0x158
    void SetEnabled(bool abEnabled);
};

void PlayerCamera::SetEnabled(bool abEnabled)
{
    TESCamera::SetEnabled(abEnabled);
    if (abEnabled)
        return;

    NiNode* src = spCameraRoot;
    if (!src)
        return;
    void* token = spPhysicsWorld;
    if (!token)
        return;
    if (CameraBodyId.m_value == 0x7fffffff)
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

    struct Vec4 { float x, y, z, w; } bodyTransl;
    float s = fBS2HkScaleSC_PlayerCamera;
    bodyTransl.x = s * src->m_kWorld_m_Translate_x;
    bodyTransl.y = s * src->m_kWorld_m_Translate_y;
    bodyTransl.z = s * src->m_kWorld_m_Translate_z;
    bodyTransl.w = 0.0f;
    spPhysicsWorld->setBodyPosition(CameraBodyId, *(hkVector4f const*)&bodyTransl, hknpActivationBehavior::ACTIVE);
    spPhysicsWorld->setBodyVelocity(CameraBodyId, g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_2_m128_f32_0);

    if (token)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(token);
        else
            hknpBSWorld_unmarkForWrite(token);
    }
}
}   // namespace ns_PlayerCamera_SetEnabled

// @f4 0x141249c90  game/ai/camera/PlayerCamera.cpp:448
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
struct PlayerCamera {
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
uint32_t PlayerCamera_ProcessEvent_IdleInputEvent(PlayerCamera* sink, const bool* arEvent)
{
    if (*arEvent) {
        if (sink->unk15C && PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls)) {
            PlayerCameraTargetsView* targets = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
            if ((!targets->unk28 || targets->unk28 != targets->unkF8) && BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->unk1E0 <= 0) {
                PlayerCamera_StartAutoVanityMode(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
            }
        }
    } else {
        PlayerCamera_StopAutoVanityMode(reinterpret_cast<PlayerCamera*>(reinterpret_cast<char*>(sink) - 0x48));
    }
    return Continue;
}
}   // namespace ns_PlayerCamera_ProcessEvent_IdleInputEvent

// @f4 0x141249d10  game/ai/camera/PlayerCamera.cpp:467
uint64_t PlayerCamera_StopAutoVanityMode(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;

uint32_t PlayerCamera_ProcessEvent_UserEventEnabledEvent(uint64_t self, uint64_t arEvent)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arEvent + 0x4);
    if ((value1 & 0x20) == 0) {
        return Continue;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arEvent);
    if ((value2 & 0x20) != 0) {
        return Continue;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    PlayerCamera_StopAutoVanityMode(value3);
    return Continue;
}

// @f4 0x141249d40  game/ai/camera/PlayerCamera.cpp:479
namespace ns_PlayerCamera_ProcessEvent_OtherEventEnabledEvent {
uint64_t PlayerCamera_StopAutoVanityMode(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_PlayerCamera;

uint32_t PlayerCamera_ProcessEvent_OtherEventEnabledEvent(uint64_t self, uint64_t arEvent)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arEvent + 0x4);
    if ((value1 & 8) == 0) {
        return Continue;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(arEvent);
    if ((value2 & 8) != 0) {
        return Continue;
    }
    const uint64_t value3 = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    PlayerCamera_StopAutoVanityMode(value3);
    return Continue;
}
}   // namespace ns_PlayerCamera_ProcessEvent_OtherEventEnabledEvent

// @f4 0x141249f70  game/ai/camera/PlayerCamera.cpp:1271
namespace ns_PlayerCamera_Get1stPersonCameraPosition {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
float PlayerCamera_Get1stPersonCameraPosition(char* self, char* arPosition)
{
    char* pstate = *reinterpret_cast<char**>((self + 0xE0));
    if (pstate != 0) {
        char* value5 = *reinterpret_cast<char**>(pstate);
        return (*reinterpret_cast<float (***)(char*)>(pstate))[13](pstate);
    }
    float value2 = NiPoint3_ZERO;
    *reinterpret_cast<float*>(arPosition) = value2;
    float value3 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((arPosition + 0x4)) = value3;
    float value4 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((arPosition + 0x8)) = value4;
    return value4;
}
}   // namespace ns_PlayerCamera_Get1stPersonCameraPosition

// @f4 0x141249fb0  game/ai/camera/PlayerCamera.cpp:1285
namespace ns_PlayerCamera_Get1stPersonGeometryOffset {
struct PlayerCamera {
    char pad00[0xe0];
    void* child;       // e0
    void PlayerCamera_Get1stPersonGeometryOffset(NiPoint3* out);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void FirstPersonState_GetGeometryOffset(void* child, NiPoint3* out);

void PlayerCamera::PlayerCamera_Get1stPersonGeometryOffset(NiPoint3* arOffset)
{
    void* pstate = child;
    if (pstate) {
        FirstPersonState_GetGeometryOffset(pstate, arOffset);
        return;
    }
    arOffset->x = NiPoint3_ZERO;
    arOffset->y = NiPoint3_ZERO_y;
    arOffset->z = NiPoint3_ZERO_z;
}
}   // namespace ns_PlayerCamera_Get1stPersonGeometryOffset

// @f4 0x141249ff0  game/ai/camera/PlayerCamera.cpp:1297
namespace ns_PlayerCamera_Get1stPersonDampeningOffset {
// src: reasoned name (sibling accessors at 0x141249f70/0x141249fb0 read the same field)
// A vector (x, y, z) is taken from the object held in the owner's field at 0xe0, or from the three
// module-level defaults when that object is absent.


class VectorHolder {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int uiRefCount;
    int unk14;
    int unk18;
    int unk1c;
    int uiID;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    NiPoint3 position;   // 0x40
};

class PlayerCamera {
public:
    int unk00;
    int unk04;
    int RotationInput_x;
    int RotationInput_y;
    int TranslationInput_x;
    int TranslationInput_y;
    int TranslationInput_z;
    int fZoomInput;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int uiCurrInputTimeCount;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int hCameraTarget_iBits;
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
    int TempReturnStatesA_iSize;
    int unkdc;
    VectorHolder* holder;   // 0xe0

    void PlayerCamera_Get1stPersonDampeningOffset(NiPoint3& out);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void PlayerCamera::PlayerCamera_Get1stPersonDampeningOffset(NiPoint3& arOffset)
{
    if (holder)
        arOffset = holder->position;
    else {
        arOffset.x = NiPoint3_ZERO;
        arOffset.y = NiPoint3_ZERO_y;
        arOffset.z = NiPoint3_ZERO_z;
    }
}
}   // namespace ns_PlayerCamera_Get1stPersonDampeningOffset

// @f4 0x14124a040  game/ai/camera/PlayerCamera.cpp:1309
namespace ns_PlayerCamera_Get3rdPersonCameraEyeHeight {
struct ScaleSettings;
extern ScaleSettings* pPlayer;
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

struct PlayerCamera
{
    uint8_t objectState[0x120];
    ScaleSource* source;

    float PlayerCamera_Get3rdPersonCameraEyeHeight() const;
};

float PlayerCamera::PlayerCamera_Get3rdPersonCameraEyeHeight() const
{
    if (source)
    {
        const ScaleData* scale = source->scale;
        if (scale)
            return TESObjectREFR_GetScale(pPlayer) * scale->multiplier;
    }
    return fDefaultEyeHeightSC_uValue_str;
}
}   // namespace ns_PlayerCamera_Get3rdPersonCameraEyeHeight

// @f4 0x14124a190  game/ai/camera/PlayerCamera.cpp:489
namespace ns_PlayerCamera_Set1stPerson {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern uint32_t hPlayer;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;

bool Actor_IsOnMount(void* arg);
uint32_t* Actor_GetMountHandle(void* arg, uint32_t* out);
bool PlayerControls_QAllowChangePOV(void* arg);
bool PlayerCharacter_TryDialogueCamera(void* arg, uint8_t flag, int zero);
void TESCamera_SetState(void* self, void* arg);

struct PlayerCamera {
    uint8_t unk00[0x28];
    void* spCurrentState_pPtr;
    uint8_t unk30[0x34];
    uint32_t hCameraTarget_iBits;
    uint8_t unk68[0x78];
    void* unkE0;
    void Set1stPerson();
};

void PlayerCamera::Set1stPerson()
{
    if (Actor_IsOnMount(pPlayer))
    {
        uint32_t value;
        uint32_t* result = Actor_GetMountHandle(pPlayer, &value);
        if (hCameraTarget_iBits == *result)
            hCameraTarget_iBits = hPlayer;
    }

    if (hCameraTarget_iBits == hPlayer)
    {
        void* p = spCurrentState_pPtr;
        if (p == 0 || p != unkE0)
        {
            if (PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls))
            {
                if (!PlayerCharacter_TryDialogueCamera(pPlayer, 1, 0))
                {
                    TESCamera_SetState(this, unkE0);
                }
            }
        }
    }
}
}   // namespace ns_PlayerCamera_Set1stPerson

// @f4 0x14124a230  game/ai/camera/PlayerCamera.cpp:502
namespace ns_PlayerCamera_Force1stPerson {
struct PlayerCharacter;
struct CombatTarget;
struct BSPointerHandle_Actor
{
    uint32_t iBits;
};

struct PlayerCamera
{
    uint64_t controllerState[5];
    CombatTarget* currentTarget;
    uint32_t targetState[13];
    BSPointerHandle_Actor hCameraTarget;
    uint64_t TempReturnStatesA[15];
    CombatTarget* fallbackTarget;
};

extern PlayerCharacter* pPlayer;
extern BSPointerHandle_Actor hPlayer;

bool Actor_IsOnMount(PlayerCharacter* player);
BSPointerHandle_Actor* Actor_GetMountHandle(PlayerCharacter* player, BSPointerHandle_Actor* handle);
bool PlayerCharacter_TryDialogueCamera(PlayerCharacter* player, bool checkCombat, bool includePending);
void TESCamera_SetState(PlayerCamera* controller, CombatTarget* target);

void PlayerCamera_Force1stPerson(PlayerCamera* controller)
{
    if (Actor_IsOnMount(pPlayer))
    {
        BSPointerHandle_Actor playerHandle;
        if (controller->hCameraTarget.iBits == Actor_GetMountHandle(pPlayer, &playerHandle)->iBits)
            controller->hCameraTarget = hPlayer;
    }

    if (controller->hCameraTarget.iBits == hPlayer.iBits)
    {
        CombatTarget* current = controller->currentTarget;
        if ((!current || current != controller->fallbackTarget) &&
            !PlayerCharacter_TryDialogueCamera(pPlayer, true, false))
        {
            return TESCamera_SetState(controller, controller->fallbackTarget);
        }
    }
}
}   // namespace ns_PlayerCamera_Force1stPerson

// @f4 0x14124a2c0  game/ai/camera/PlayerCamera.cpp:276
void FirstPersonState_Init3D(char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_Init1stPersonCamera3D(char* self, char* ar3DRoot, char* apCamera3D)
{
    char* value1 = *reinterpret_cast<char**>((self + 0xE0));
    FirstPersonState_Init3D(value1);
    if (apCamera3D != 0) {
        char* value3 = *reinterpret_cast<char**>((self + 0x100));
        *reinterpret_cast<char**>((value3 + 0x28)) = apCamera3D;
    }
}

// @f4 0x14124a300  game/ai/camera/PlayerCamera.cpp:289
namespace ns_PlayerCamera_Clear1stPersonCamera3D {
struct PlayerCamera_Clear1stPersonCamera3D_Object;
void FirstPersonState_Clear3D(PlayerCamera_Clear1stPersonCamera3D_Object* object);

// Reasoned: hands on the object at 0xe0 when there is one.
struct PlayerCamera
{
    void PlayerCamera_Clear1stPersonCamera3D();

    uint8_t         unk00[0xe0];
    PlayerCamera_Clear1stPersonCamera3D_Object* object; // 0xe0
};

void PlayerCamera::PlayerCamera_Clear1stPersonCamera3D()
{
    if (object)
        FirstPersonState_Clear3D(object);
}
}   // namespace ns_PlayerCamera_Clear1stPersonCamera3D

// @f4 0x14124a320  game/ai/camera/PlayerCamera.cpp:2210
// src: PDB 1.10.155 name PlayerCamera::GetSittingRotation; description (ours): reads the pointed-to float field or returns zero when the pointer is null.
float PlayerCamera_GetSittingRotation(const float* const* pointers) {
    const float* pfst = pointers[28];
    if (pfst) {
        return pfst[24];
    }
    return 0.0f;
}

// @f4 0x14124a340  game/ai/camera/PlayerCamera.cpp:2219
namespace ns_PlayerCamera_SetSittingRotation {
// PlayerCamera_SetSittingRotation: sets the float at +0x60 of the object held at +0xE0, if there is one.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t rCamera;  // 18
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

struct PlayerCamera {
    uint64_t unk00;  // 00
    uint64_t RotationInput;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t spCameraRoot_m_pObject;  // 20
    uint64_t spCurrentState_pPtr;  // 28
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

void PlayerCamera::PlayerCamera_SetSittingRotation(float afNewRotation)
{
    if (inner) {
        inner->value = afNewRotation;
    }
}
}   // namespace ns_PlayerCamera_SetSittingRotation

// @f4 0x14124a360  game/ai/camera/PlayerCamera.cpp:2307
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
    void* rCamera;
    uint32_t uiID;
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
    CameraState* spCurrentState;
    CameraState* states[22];
    CameraState* preferredState;
    void* cameraNodes[7];
    CameraRig* rig;
    void SetSittingRotationPitch(float horizontal, float vertical);
};

struct CameraController;
extern CameraOffsets NiPoint2_ZERO;
extern CameraController* pPlayer;

void Actor_SetLooking(CameraController* controller, float vertical);

void PlayerCamera::SetSittingRotationPitch(float afRotation, float afPitch)
{
    CameraState* active = spCurrentState;
    if (active)
    {
        CameraState* pstate = preferredState;
        if (spCurrentState == pstate)
        {
            pstate->offsets.horizontal = afRotation;
            pstate->offsets.vertical = afPitch;
        }
        else if (spCurrentState && active->uiID >= 8)
        {
            CameraOffsets freeRotation = NiPoint2_ZERO;
            freeRotation.horizontal = afRotation;
            rig->offsets = freeRotation;
            Actor_SetLooking(pPlayer, afPitch);
        }
    }
}
}   // namespace ns_PlayerCamera_SetSittingRotationPitch

// @f4 0x14124a3d0  game/ai/camera/PlayerCamera.cpp:1427
namespace ns_PlayerCamera_StartTempForced3rdPerson {
void BSTArray_Add_PlayerCamera_2(char*, char*);
uint32_t TESCamera_SetState(char*, TESCameraState*);
uint32_t BSTArray_Add_PlayerCamera(char*, TESCameraState*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_StartTempForced3rdPerson(layout::PlayerCamera* self)
{
    TESCameraState* value1 = self->spCurrentState.pPtr;
    TESCameraState* value2 = self->CameraStatesA[8].pPtr;
    if (value1 != 0) {
        TESCameraState* value3 = self->CameraStatesA[6].pPtr;
        if (value1 == value3) {
            BSTArray_Add_PlayerCamera((reinterpret_cast<char*>(&self->TempReturnStatesA)), value2);
            return;
        }
        BSTArray_Add_PlayerCamera_2((reinterpret_cast<char*>(&self->TempReturnStatesA)), (reinterpret_cast<char*>(&self->spCurrentState)));
        TESCamera_SetState(reinterpret_cast<char*>(self), value2);
        return;
    }
    BSTArray_Add_PlayerCamera_2((reinterpret_cast<char*>(&self->TempReturnStatesA)), (reinterpret_cast<char*>(&self->spCurrentState)));
    TESCamera_SetState(reinterpret_cast<char*>(self), value2);
}
}   // namespace ns_PlayerCamera_StartTempForced3rdPerson

// @f4 0x14124a440  game/ai/camera/PlayerCamera.cpp:1433
namespace ns_PlayerCamera_StopTempForced3rdPerson {
struct TESCameraState
{
    char pad[0x20];
    int uiID;
};

struct PlayerCamera
{
    char pad[0x28];
    TESCameraState* spCurrentState;

    void PlayerCamera_StopTempForced3rdPerson();
};

void* PlayerCamera_PopState(PlayerCamera* self);
void* TESCamera_SetState(PlayerCamera* self, void* arg);

void PlayerCamera::PlayerCamera_StopTempForced3rdPerson()
{
    void* r = PlayerCamera_PopState(this);
    if (spCurrentState && spCurrentState->uiID == 8)
        { TESCamera_SetState(this, r); return; }
}
}   // namespace ns_PlayerCamera_StopTempForced3rdPerson

// @f4 0x14124a480  game/ai/camera/PlayerCamera.cpp:515
namespace ns_PlayerCamera_Set3rdPerson {
class Actor;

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
    float FreeRotation_x;   // 0xc0
    float FreeRotation_y;   // 0xc4
    uint64_t AnimatedBoneName;    // 0xc8
    NiAVObject* p3rdPersonCameraObj;   // 0xd0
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
    virtual void SetCameraRoot();
    virtual void SetEnabled();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t RotationInput;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t spCameraRoot;   // 0x20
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
extern PlayerCharacter* pPlayer;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a480
void PlayerCamera::Set3rdPerson()
{
    if (!IsInThirdPerson() && BSTSingletonSDMBase_pinstanceS_PlayerControls->QAllowChangePOV() && !pPlayer->TryDialogueCamera(true, false)) {
        if (pPlayer->IsOnMount())
            hCameraTarget = pPlayer->GetMountHandle();
        ThirdPersonState* pstate = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pstate->InitTransition(true);
        SetCameraState(pstate);
    }
}
}   // namespace ns_PlayerCamera_Set3rdPerson

// @f4 0x14124a520  game/ai/camera/PlayerCamera.cpp:530
namespace ns_PlayerCamera_Force3rdPerson {
class Actor;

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
    float FreeRotation_x;   // 0xc0
    float FreeRotation_y;   // 0xc4
    uint64_t AnimatedBoneName;    // 0xc8
    NiAVObject* p3rdPersonCameraObj;   // 0xd0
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
    virtual void SetCameraRoot();
    virtual void SetEnabled();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t RotationInput;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t spCameraRoot;   // 0x20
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

namespace InterfaceStrings { const BSFixedString& QPipboyMenu(); }


class Actor {
public:
    bool IsOnMount() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMountHandle() const;
};

class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerCharacter* pPlayer;    // PlayerCharacter singleton
extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;                  // UI::pinstanceS
extern TaskQueueInterface* TaskQueueInterface_pInstance;  // TaskQueueInterface singleton

// src: PC_PDB_2019 0x14124a520
void PlayerCamera::Force3rdPerson()
{
    if (!IsInThirdPerson() && !pPlayer->TryDialogueCamera(true, false)) {
        if (!bPipboyMode) {
            UI* pUI = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (pUI->GetMenuOpen(InterfaceStrings::QPipboyMenu())) {
                bPipboyMode = true;
                TaskQueueInterface_pInstance->QueueCullPlayerGeometry(true, false);
                return;
            }
        }
        if (pPlayer->IsOnMount())
            hCameraTarget = pPlayer->GetMountHandle();
        ThirdPersonState* pstate = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(CameraStatesA[8]));
        pstate->InitTransition(false);
        SetCameraState(pstate);
    }
}
}   // namespace ns_PlayerCamera_Force3rdPerson

// @f4 0x14124a600  game/ai/camera/PlayerCamera.cpp:299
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

// @f4 0x14124a670  game/ai/camera/PlayerCamera.cpp:580
namespace ns_PlayerCamera_QFreeRotationMode {
// The node's vtable; the ready query is at +0x90.  src: reasoned name
struct ReadyVtbl {
    void* m_pad000[18];
    bool (*IsReady)(void* self);   // +0x90
};

// The node being tested.  src: reasoned name
struct TESCameraState {
    ReadyVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x18];
    uint32_t uiID;   // +0x20
};

// The object holding the node.  src: PDB 1.10.155 (name)
struct PlayerCamera {
    uint8_t m_pad00[0x28];
    TESCameraState* spCurrentState;   // +0x28
    uint8_t QFreeRotationMode();
};

// Tells whether the node is usable.  src: PDB 1.10.155 (name)
uint8_t PlayerCamera::QFreeRotationMode()
{
    TESCameraState* pNode = spCurrentState;

    if (pNode) {
        int nReady = pNode->uiID >= 8;

        if ((uint8_t)nReady == 0)
            return (uint8_t)nReady;

        if (pNode->m_pVTable->IsReady(pNode))
            return 1;
    }

    return 0;
}
}   // namespace ns_PlayerCamera_QFreeRotationMode

// @f4 0x14124a6b0  game/ai/camera/PlayerCamera.cpp:556
namespace ns_PlayerCamera_Get3rdPersonShoulderOffset {
extern "C" void ThirdPersonState_GetShoulderOffset(void* self, void* out);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct PlayerCamera {
    uint8_t unk00[0x120];
    void* ptr120;
};

extern "C" void PlayerCamera_Get3rdPersonShoulderOffset(PlayerCamera* self, float* arOffset)
{
    if (self->ptr120 != nullptr) {
        ThirdPersonState_GetShoulderOffset(self->ptr120, arOffset);
        return;
    }
    arOffset[0] = NiPoint3_ZERO;
    arOffset[1] = NiPoint3_ZERO_y;
    arOffset[2] = NiPoint3_ZERO_z;
}
}   // namespace ns_PlayerCamera_Get3rdPersonShoulderOffset

// @f4 0x14124a6f0  game/ai/camera/PlayerCamera.cpp:568
namespace ns_PlayerCamera_Get3rdPersonRootOffset {
extern "C" void ThirdPersonState_GetRootOffset(void* self, void* out);
extern "C" float NiPoint3_ZERO;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct PlayerCamera {
    uint8_t unk00[0x120];
    void* ptr120;
};

extern "C" void PlayerCamera_Get3rdPersonRootOffset(PlayerCamera* self, NiPoint3* arOffset)
{
    if (self->ptr120 != nullptr) {
        ThirdPersonState_GetRootOffset(self->ptr120, arOffset);
        return;
    }
    arOffset->x = NiPoint3_ZERO;
    arOffset->y = NiPoint3_ZERO_y;
    arOffset->z = NiPoint3_ZERO_z;
}
}   // namespace ns_PlayerCamera_Get3rdPersonRootOffset

// @f4 0x14124a730  game/ai/camera/PlayerCamera.cpp:588
namespace ns_PlayerCamera_ModFreeRotation {
// src: PC_PDB_2019 0x14124a730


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
	NiNode* kCurrentCameraShot;
	TESCameraState* pCameraState;
	void* unk30;
};


struct IdleInputEvent {};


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

// @f4 0x14124a7a0  game/ai/camera/PlayerCamera.cpp:596
// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_ToggleAnimatorMode(char* self)
{
    char* pstate = *reinterpret_cast<char**>((self + 0x120));
    uint8_t value2 = *((pstate + 0x12C));
    bool value3 = value2 == 0;
    *reinterpret_cast<uint8_t*>((pstate + 0x12C)) = value3;
}

// @f4 0x14124a7c0  game/ai/camera/PlayerCamera.cpp:604
namespace ns_PlayerCamera_IsCameraDrivingLooking {
struct Target
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

struct PlayerCamera
{
    uint8_t unknown000[0x28];
    Target* spCurrentState_pPtr;
    uint8_t unknown030[0xb0];
    Target* unknown0e0;
    uint8_t unknown0e8[0xc0];
    uint8_t bZeroOutPitch;
    bool IsCameraDrivingLooking();
};

bool PlayerCamera::IsCameraDrivingLooking()
{
    Target* field = spCurrentState_pPtr;
    Target* pstate = unknown0e0;
    return (field != NULL && field == pstate && pstate->unknown080 != 0) ||
           bZeroOutPitch != 0;
}
}   // namespace ns_PlayerCamera_IsCameraDrivingLooking

// @f4 0x14124a800  game/ai/camera/PlayerCamera.cpp:612
namespace ns_PlayerCamera_GetCameraNode {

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
    virtual void SetCameraRoot();
    virtual void SetEnabled();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t RotationInput;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t spCameraRoot;   // 0x20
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


class PlayerCharacter : public Actor {
public:
    bool TryDialogueCamera(bool abForce, bool abInstant);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;     // PlayerControls singleton
extern PlayerCharacter* pPlayer;    // PlayerCharacter singleton

// src: PC_PDB_2019 0x14124a800
NiAVObject* PlayerCamera::GetCameraNode() const
{
    NiAVObject* pNode = 0;
    if (IsInThirdPerson())
        pNode = static_cast<ThirdPersonState*>(static_cast<TESCameraState*>(spCurrentState))->pCameraNode;
    return pNode;
}
}   // namespace ns_PlayerCamera_GetCameraNode

// @f4 0x14124a830  game/ai/camera/PlayerCamera.cpp:2254
namespace ns_PlayerCamera_GetMountStateFreeRotation {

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

struct PlayerCamera {
    uint64_t unk00;  // 00
    uint64_t RotationInput;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t spCameraRoot_m_pObject;  // 20
    uint64_t spCurrentState_pPtr;  // 28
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

Part* PlayerCamera::PlayerCamera_GetMountStateFreeRotation()
{
    return &inner->part;
}
}   // namespace ns_PlayerCamera_GetMountStateFreeRotation

// @f4 0x14124a850  game/ai/camera/PlayerCamera.cpp:650
namespace ns_PlayerCamera_SetAllowAutoVanityMode {
extern "C" {
    extern uint8_t bDisableAutoVanityMode_G_uValue_str;
}

struct PlayerCamera
{
    uint8_t unk00[0x1a4];
    uint8_t bAllowAutoVanityMode;
};

extern "C" void PlayerCamera_SetAllowAutoVanityMode(PlayerCamera* self, bool abFlag)
{
    if (abFlag != 0)
    {
        if (bDisableAutoVanityMode_G_uValue_str == 0)
        {
            self->bAllowAutoVanityMode = 1;
            return;
        }
    }

    self->bAllowAutoVanityMode = 0;
}
}   // namespace ns_PlayerCamera_SetAllowAutoVanityMode

// @f4 0x14124a880  game/ai/camera/PlayerCamera.cpp:657
namespace ns_PlayerCamera_ForceAutoVanityMode {
uint64_t SettingHandlerMap_SettingUpdated(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint8_t bDisableAutoVanityMode_G_uValue_str;
extern unsigned char bForceAutoVanityMode_G[];
extern uint8_t bForceAutoVanityMode_G_uValue_str;

void PlayerCamera_ForceAutoVanityMode(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint8_t value1 = bDisableAutoVanityMode_G_uValue_str;
    bForceAutoVanityMode_G_uValue_str = static_cast<uint8_t>(value1 == 0);
    SettingHandlerMap_SettingUpdated(reinterpret_cast<uintptr_t>(bForceAutoVanityMode_G), arg2, arg3, arg4);
}
}   // namespace ns_PlayerCamera_ForceAutoVanityMode

// @f4 0x14124a8a0  game/ai/camera/PlayerCamera.cpp:1369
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
    NiNode* spCameraRoot;                                   // 0x20 NiPointer<NiNode>
    BSTSmartPointer<TESCameraState> spCurrentState;       // 0x28
    bool bEnabled;                                        // 0x30
    char pad31[7];                                        // 0x31

    void SetCameraState(TESCameraState* cameraState);     // ?SetCameraState@TESCamera@@QEAAXPEAVTESCameraState@@@Z
};

// A 4-byte typed reference handle.  src: PDB 1.10.155 BSPointerHandle
struct BSPointerHandle_Actor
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
    NiAVObject* p1stPersonCameraObj;           // 0x50
    NiNode* p1stPersonFOVControl;          // 0x58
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
    BSPointerHandle_Actor hCameraTarget;                           // 0x64
    char pad68[0xE0 - 0x68];                             // 0x68 TempReturnStatesA
    BSTSmartPointer<TESCameraState> CameraStatesA[13];   // 0xE0
    char pad148[0x170 - 0x148];                          // 0x148
    float fFOVAdjustCurrent;                             // 0x170
    float fFOVAdjustTarget;                              // 0x174
    char pad178[0x1AB - 0x178];                          // 0x178
    bool bPipboyMode;                                    // 0x1AB
};

extern PlayerCharacter* pPlayer;   // pPlayer.m_pObject  // src: PDB 1.10.155
extern unsigned hPlayer;           // hPlayer.iBits  // src: PDB 1.10.155
extern unsigned char ThirdPersonState_bSkipDialogueCamera;      // ThirdPersonState::bSkipDialogueCamera  // src: PDB 1.10.155

extern BSPointerHandle_Actor* Actor_GetMountHandle(PlayerCharacter* self, BSPointerHandle_Actor* out); // Actor::GetMountHandle  // src: PDB 1.10.155

// src: PC_PDB_2019 0x14124a8a0
void PlayerCamera::StartPipboyMode(bool abForcePipboyModeC)
{
    ThirdPersonState_bSkipDialogueCamera = 1;

    fFOVAdjustCurrent = fFOVAdjustTarget = 0.0f;

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_DIALOGUE].pPtr)
    {
        SetCameraState(PopState());
        pPlayer->bDialogueCameraConsiderResume = true;
    }

    if (spCurrentState.pPtr != nullptr && spCurrentState.pPtr == CameraStatesA[CS_FIRSTPERSON].pPtr)
    {
        FirstPersonState* pstate = (FirstPersonState*)CameraStatesA[CS_FIRSTPERSON].pPtr;
        pstate->fSittingRotation = pstate->fSittingPitch = 0.0f;
    }

    bool bThirdPersonOrAbove = false;
    if (spCurrentState.pPtr != nullptr)
        bThirdPersonOrAbove = spCurrentState.pPtr->uiID >= CS_THIRDPERSON;

    unsigned int iBits = hPlayer;
    if (hCameraTarget.iBits != iBits)
    {
        BSPointerHandle_Actor mountHandle;
        if (hCameraTarget.iBits != Actor_GetMountHandle(pPlayer, &mountHandle)->iBits)
            return;
        iBits = hPlayer;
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

// @f4 0x14124a980  game/ai/camera/PlayerCamera.cpp:1402
namespace ns_PlayerCamera_StopPipboyMode {
class Actor;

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
    virtual void SetCameraRoot();
    virtual void SetEnabled();
    virtual void Update();

    void SetCameraState(TESCameraState* apState);

    uint64_t RotationInput;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t spCameraRoot;   // 0x20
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
extern PlayerCharacter* pPlayer;    // PlayerCharacter singleton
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
            if (IsInThirdPerson() && pPlayer->IsOnMount())
                hCameraTarget = pPlayer->GetMountHandle();
            TESCamera::Update();
        }
    }
    bPipboyMode = false;
}
}   // namespace ns_PlayerCamera_StopPipboyMode

// @f4 0x14124aa30  game/ai/camera/PlayerCamera.cpp:676
namespace ns_PlayerCamera_StartVATSMode {
extern int32_t hPlayer;

bool PlayerCamera_IsInVATSState(char* self);
void DialogueCameraState_SetCameraTranslation(void* target, void** out);
void VATSCameraState_SetCameraTranslation(void* target, void** out);
void BSTArray_Add_PlayerCamera(char* sub, void* value);
void BSTArray_Add_PlayerCamera_2(char* sub, void** link);
void TESCamera_SetState(char* self, void* value);

struct TESCameraState {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void GetTranslation(void**);
};

// Refreshes the object's cached item when its generation counter is current and it is not disabled.
void PlayerCamera_StartVATSMode(char* self) {
    if (*reinterpret_cast<int32_t*>(self + 0x64) != hPlayer) {
        return;
    }
    if (PlayerCamera_IsInVATSState(self)) {
        return;
    }
    void* owner = *reinterpret_cast<void**>(self + 0x28);
    void* currentCameraPos[2];
    typedef void (*ItemSlot)(void* self, void** out);
    reinterpret_cast<TESCameraState*>(owner)->GetTranslation(currentCameraPos);
    void* current = *reinterpret_cast<void**>(self + 0x28);
    if (current != nullptr && current == *reinterpret_cast<void**>(self + 0x140)) {
        DialogueCameraState_SetCameraTranslation(*reinterpret_cast<void**>(self + 0x140), currentCameraPos);
    } else {
        VATSCameraState_SetCameraTranslation(*reinterpret_cast<void**>(self + 0xf0), currentCameraPos);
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

// @f4 0x14124ab10  game/ai/camera/PlayerCamera.cpp:692
uint8_t PlayerCamera_IsInVATSState();
uint32_t TESCamera_SetState(char*, TESCameraState*);
extern uint32_t hPlayer;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_ForceVATSMode(layout::PlayerCamera* self)
{
    uint32_t value1 = hPlayer;
    uint32_t value2 = self->hCameraTarget.iBits;
    if (value2 == value1) {
        uint8_t result3 = PlayerCamera_IsInVATSState();
        if (result3 == 0) {
            TESCameraState* value4 = self->CameraStatesA[2].pPtr;
            TESCamera_SetState(reinterpret_cast<char*>(self), value4);
        }
        return;
    }
}

// @f4 0x14124ab50  game/ai/camera/PlayerCamera.cpp:702
namespace ns_PlayerCamera_StopVATSMode {
struct CameraState;
struct CameraController;

extern CameraController* Main_spWorldRoot;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;

void BSShaderUtil_SetCameraFOV_BSSceneGraph(CameraController*, float transition, bool interpolate,
                   uint32_t mode, bool reset);

struct PlayerCamera {
    uint64_t stackState[5];
    CameraState* spCurrentState;
    uint64_t savedStates[22];
    CameraState* defaultState;

    CameraState* PlayerCamera_PopState();
    void TESCamera_SetState(CameraState* state);
    void PlayerCamera_StopVATSMode();
};

void PlayerCamera::PlayerCamera_StopVATSMode()
{
    TESCamera_SetState(PlayerCamera_PopState());
    CameraState* state = spCurrentState;
    float transition = state && state == defaultState ? BSSceneGraph_fDefault1stPersonFOV_uValue_str : BSSceneGraph_fDefaultWorldFOV_uValue_str;
    BSShaderUtil_SetCameraFOV_BSSceneGraph(Main_spWorldRoot, transition, true, 0, false);
}
}   // namespace ns_PlayerCamera_StopVATSMode

// @f4 0x14124abb0  game/ai/camera/PlayerCamera.cpp:710
namespace ns_PlayerCamera_SetSpecialCameraPosition {
uint32_t VATSCameraState_SetCameraTranslation(char*, char*, char*);
uint32_t DialogueCameraState_SetCameraTranslation(char*, char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_SetSpecialCameraPosition(char* self, char* arNewPosition)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((self + 0x140));
        if (value1 == value2) {
            DialogueCameraState_SetCameraTranslation(value2, arNewPosition, value1);
            return;
        }
        char* value3 = *reinterpret_cast<char**>((self + 0xF0));
        VATSCameraState_SetCameraTranslation(value3, arNewPosition, value1);
        return;
    }
    char* value4 = *reinterpret_cast<char**>((self + 0xF0));
    VATSCameraState_SetCameraTranslation(value4, arNewPosition, value1);
}
}   // namespace ns_PlayerCamera_SetSpecialCameraPosition

// @f4 0x14124abe0  game/ai/camera/PlayerCamera.cpp:726
uint32_t VATSCameraState_SetCameraRotation(char*, char*);
uint32_t DialogueCameraState_SetCameraRotation(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_SetSpecialCameraRotation(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x28));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((self + 0x140));
        if (value1 == value2) {
            DialogueCameraState_SetCameraRotation(value2, value1);
            return;
        }
        char* value3 = *reinterpret_cast<char**>((self + 0xF0));
        VATSCameraState_SetCameraRotation(value3, value1);
        return;
    }
    char* value4 = *reinterpret_cast<char**>((self + 0xF0));
    VATSCameraState_SetCameraRotation(value4, value1);
}

// @f4 0x14124ac10  game/ai/camera/PlayerCamera.cpp:664
namespace ns_PlayerCamera_StartPlayerDeathCamera {
extern "C" uint32_t hPlayer;
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;
extern "C" bool PlayerCamera_IsInVATSState();
extern "C" void PlayerCharacter_StopDialogueCamera(void* self, uint32_t a, uint32_t b);
extern "C" void PlayerCamera_StartVATSMode(void* self);

struct PlayerCamera {
    uint8_t unk00[0x64];
    uint32_t hCameraTarget_iBits;
};

extern "C" void PlayerCamera_StartPlayerDeathCamera(PlayerCamera* self)
{
    if (self->hCameraTarget_iBits == hPlayer) {
        if (!PlayerCamera_IsInVATSState()) {
            PlayerCharacter_StopDialogueCamera(pPlayer, 0, 0);
            PlayerCamera_StartVATSMode(self);
        }
    }
}
}   // namespace ns_PlayerCamera_StartPlayerDeathCamera

// @f4 0x14124ac60  game/ai/camera/PlayerCamera.cpp:742
namespace ns_PlayerCamera_StartDialogueMode {
class ProcessLists {
public:
    void UpdateFollowersPackages();
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

private:
    T* pPtr;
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
    CameraStateID uiID;
};

class DialogueCameraState : public TESCameraState {
public:
    void SetCameraTranslation(const NiPoint3& position);
    void SetPlayOpening(bool playOpening);
};

extern "C" void DialogueCameraState_SetEnteredFrom1stP(DialogueCameraState* state, bool allowFirstPerson); // src: PC_PDB_2019 DialogueCameraState::SetAllow1stP
extern "C" void BSPrecomputedVisibility_EnableCameraBufferZone(bool enabled); // src: PC_PDB_2019 BSPrecomputedVisibility::EnableCameraZShift
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" unsigned int hPlayer;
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
        return state ? state->uiID >= kThirdPerson : false;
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
    if (hCameraTarget == hPlayer) {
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

// @f4 0x14124ad90  game/ai/camera/PlayerCamera.cpp:766
namespace ns_PlayerCamera_StopDialogueMode {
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
    NiNode* pCameraRoot;
    TESCameraState* pCurrentState;
    bool bEnabled;
    uint8_t bPad31[7];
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

extern uint32_t hPlayer;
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
    if (hCameraTarget == hPlayer) {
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

// @f4 0x14124ae60  game/ai/camera/PlayerCamera.cpp:867
namespace ns_PlayerCamera_ToggleFreeCameraMode {
struct PlayerCamera;
struct TESCameraState;
struct Object3;
struct Object4;

struct PlayerCamera
{
    uint8_t pad0[0x28];
    TESCameraState* spCurrentState_pPtr;
    uint8_t pad30[0x38];
    unsigned char m68;
    uint8_t pad69[0x8f];
    void* mf8;
    uint8_t pad100[0x10];
    void* m110;
    void ToggleFreeCameraMode(bool apArg2);
};

struct TESCameraState
{
    virtual void vf0();
    virtual void ShouldHandleEvent();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void* GetRotation(void*);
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

extern "C" Object4* appMain;
extern "C" void* TESCamera_SetState(void*, void*);
extern "C" void* FreeCameraState_SetRotation(void*, void*);
extern "C" bool PlayerCamera_GetCameraPosition(void*, NiPoint3*, bool);
extern "C" void* PlayerCamera_PopState(void*);
extern "C" uint32_t BSTArray_Add_PlayerCamera(void*, void*);
extern "C" uint32_t BSTArray_Add_PlayerCamera_2(void*, void*);

void PlayerCamera::ToggleFreeCameraMode(bool abFreezeTime)
{
    unsigned char currCameraRot[16];
    NiPoint3 currCameraPos;
    if (spCurrentState_pPtr != 0 && (void*)spCurrentState_pPtr == (void*)mf8)
    {
        void* result = PlayerCamera_PopState(this);
        TESCamera_SetState(this, result);
    }
    else
    {
        spCurrentState_pPtr->GetRotation(currCameraRot);
        PlayerCamera_GetCameraPosition(this, &currCameraPos, true);
        Object3* value11;
        void* value5 = mf8;
        if (spCurrentState_pPtr != 0 && (void*)spCurrentState_pPtr == (void*)m110)
        {
            BSTArray_Add_PlayerCamera(&m68, value5);
            value11 = (Object3*)value5;
        }
        else
        {
            BSTArray_Add_PlayerCamera_2(&m68, &spCurrentState_pPtr);
            TESCamera_SetState(this, value5);
            value11 = (Object3*)value5;
        }
        value11->m28 = currCameraPos.x;
        value11->m2c = currCameraPos.y;
        value11->m30 = currCameraPos.z;
        FreeCameraState_SetRotation(value11, currCameraRot);
    }
    if (spCurrentState_pPtr != 0 && spCurrentState_pPtr == mf8 && abFreezeTime)
    {
        appMain->m2a = 1;
        return;
    }
    appMain->m2a = 0;
}
}   // namespace ns_PlayerCamera_ToggleFreeCameraMode

// @f4 0x14124af80  game/ai/camera/PlayerCamera.cpp:891
namespace ns_PlayerCamera_ToggleTrailerCameraMode {
struct Rotation
{
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

struct TESCameraState;

struct CameraSourceDispatch
{
    void (*methods[12])();
    void (*GetRotation)(TESCameraState* source, Rotation* rotation);
};

struct TESCameraState
{
    const CameraSourceDispatch* dispatch;
};

struct CameraPose
{
    unsigned char stateBeforePosition[0x28];
    Vector3 position;
};

struct PlayerCamera
{
    unsigned char stateBeforeSource[0x28];
    TESCameraState* spCurrentState;
    unsigned char stateBeforePose[0xc8];
    CameraPose* pose;
    unsigned char stateBeforeCustomPose[0xaa];
    bool bTrailerCameraMode;
    void ToggleTrailerCameraMode();
};

void PlayerCamera_GetCameraPosition(PlayerCamera* controller, Vector3* position, bool update);
void FreeCameraState_SetRotation(CameraPose* pose, const Rotation* rotation);

void PlayerCamera::ToggleTrailerCameraMode()
{
    const bool customPose = !this->bTrailerCameraMode;
    this->bTrailerCameraMode = customPose;
    if (customPose)
    {
        Rotation currCameraRot;
        TESCameraState* source = this->spCurrentState;
        source->dispatch->GetRotation(source, &currCameraRot);

        Vector3 currCameraPos;
        PlayerCamera_GetCameraPosition(this, &currCameraPos, true);
        CameraPose* pstate = this->pose;
        pstate->position.x = currCameraPos.x;
        pstate->position.y = currCameraPos.y;
        pstate->position.z = currCameraPos.z;
        FreeCameraState_SetRotation(pstate, &currCameraRot);
    }
}
}   // namespace ns_PlayerCamera_ToggleTrailerCameraMode

// @f4 0x14124b030  game/ai/camera/PlayerCamera.cpp:1350
namespace ns_PlayerCamera_StartIronSightsMode {
struct PlayerCamera;

struct Member68_Object
{
	char data[0x98];
};

struct PlayerCamera
{
	char pad00[0x28];
	unsigned __int64 spCurrentState;
	char pad30[0x34];
	unsigned int hCameraTarget;
	Member68_Object k68;
	unsigned __int64 u100;
	char pad108[0x8];
	unsigned __int64 u110;
    void StartIronSightsMode();
};

extern unsigned int hPlayer;
void BSTArray_Add_PlayerCamera(void*, unsigned __int64);
void BSTArray_Add_PlayerCamera_2(void*, void*);
void TESCamera_SetState(PlayerCamera*, unsigned __int64);

void PlayerCamera::StartIronSightsMode()
{
	if (hCameraTarget == hPlayer)
	{
	unsigned __int64 u282 = spCurrentState;
	if (!u282 || u282 != u100)
	{
	unsigned __int64 u1002 = u100;
	if (u282)
	{
	if (u282 == u110)
	{
	BSTArray_Add_PlayerCamera(&k68, u1002);
	return;
	}
	}
	BSTArray_Add_PlayerCamera_2(&k68, &spCurrentState);
	TESCamera_SetState(this, u1002);
	}
	}
}
}   // namespace ns_PlayerCamera_StartIronSightsMode

// @f4 0x14124b0b0  game/ai/camera/PlayerCamera.cpp:1359
namespace ns_PlayerCamera_StopIronSightsMode {
char* PlayerCamera_PopState();
uint32_t TESCamera_SetState(char*, char*);

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void PlayerCamera_StopIronSightsMode(layout::PlayerCamera* self)
{
    TESCameraState* value1 = self->spCurrentState.pPtr;
    if (value1 != 0) {
        TESCameraState* value2 = self->CameraStatesA[4].pPtr;
        if (value1 == value2) {
            char* result3 = PlayerCamera_PopState();
            TESCamera_SetState(reinterpret_cast<char*>(self), result3);
        }
        return;
    }
}
}   // namespace ns_PlayerCamera_StopIronSightsMode

// @f4 0x14124b0f0  game/ai/camera/PlayerCamera.cpp:1496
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
    TESCameraState* spCurrentState;      // 0x28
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
    bool bResult = (spCurrentState == pState);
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

// @f4 0x14124b5e0  game/ai/camera/PlayerCamera.cpp:1564
namespace ns_PlayerCamera_StartTweenMenuMode {

class TESCameraState {
public:
    virtual ~TESCameraState();
    virtual void ShouldHandleEvent();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Begin();
    virtual void End();
    virtual void Update();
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

    uint64_t RotationInput;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t spCameraRoot;   // 0x20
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
        NiQuaternion rotation;
        spCurrentState->GetRotation(rotation);
        TESCameraState* pTweenState = CameraStatesA[6];
        if (spCurrentState && spCurrentState == pTweenState)
            BSTArray_Add_PlayerCamera(&TempReturnStatesA, pTweenState);
        else {
            BSTArray_Add_PlayerCamera_2(&TempReturnStatesA, spCurrentState);
            SetCameraState(pTweenState);
        }
        static_cast<TweenMenuCameraState*>(pTweenState)->kRotation = rotation;
    }
}
}   // namespace ns_PlayerCamera_StartTweenMenuMode

// @f4 0x14124b6f0  game/ai/camera/PlayerCamera.cpp:1602
namespace ns_PlayerCamera_StopTweenMenuMode {
class NiNode;
class TESCamera;
class TESCameraState;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }

private:
    T* pPtr;
};


class TESCameraState {
public:
    virtual ~TESCameraState();

private:
    char beforeCamera[0x18 - sizeof(void*)];
    TESCamera* rCamera;
    unsigned int uiID;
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
    StatePtr CameraStatesA[kStateCount];
    char beforeVanityMode[0x1a4 - 0xe0 - sizeof(StatePtr) * kStateCount];
    bool bAllowAutoVanityMode;
};

extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern SettingT<INISettingCollection> bDisableAutoVanityMode_G;

inline void PlayerCamera::SetAllowAutoVanityMode(bool allowed)
{
    bAllowAutoVanityMode = allowed && !bDisableAutoVanityMode_G.uValue.b;
}

// src: PC_PDB_2019 0x14124b6f0
void PlayerCamera::StopTweenMenuMode()
{
    TweenMenuCameraState* tweenMenu = static_cast<TweenMenuCameraState*>(CameraStatesA[kTweenMenu].get());
    TESCameraState* state = currentState.get();
    if (state && state == tweenMenu && !tweenMenu->BlocksMenuExit()) {
        SetCameraState(PopState());
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetAllowAutoVanityMode(true);
    }
}
}   // namespace ns_PlayerCamera_StopTweenMenuMode

// @f4 0x14124b750  game/ai/camera/PlayerCamera.cpp:1616
namespace ns_PlayerCamera_StopTweenMenuModeForced {
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
private:
    T* pPtr;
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


struct IdleInputEvent;


template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
    unsigned int capacityAndLocalFlag;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
};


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
    unsigned int hCameraTarget;
    typedef BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> StatePtr;
    BSTArray<StatePtr, BSTSmallArrayHeapAllocator<104> > TempReturnStatesA;
    StatePtr CameraStatesA[kStateCount];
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
    if (state && state == CameraStatesA[kTweenMenu].get()) {
        SetCameraState(PopState());
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->SetAllowAutoVanityMode(true);
    }
}
}   // namespace ns_PlayerCamera_StopTweenMenuModeForced

// @f4 0x14124b7a0  game/ai/camera/PlayerCamera.cpp:1626
namespace ns_PlayerCamera_StartMountMode {
struct PlayerCamera;
struct NiPointer_Actor;

struct PlayerCamera
{
    uint8_t pad0[0x28];
    void* spCurrentState_pPtr;
    uint8_t pad30[0x34];
    int hCameraTarget_iBits;
    uint8_t pad68[0xc8];
    void* m130;
    void StartMountMode(NiPointer_Actor* apArg2);
};

struct NiPointer_Actor
{
    Actor* m_pObject;
};


extern int BSUntypedPointerHandle_21_5_hNull;
int BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void*, Actor*);
void HorseCameraState_SetMount(void*, void*);
void HorseCameraState_Init(void*);
void PlayerCamera_PushState(PlayerCamera*, int);

void PlayerCamera::StartMountMode(NiPointer_Actor* arspMount)
{
    int tmp;
    void* pstate;
    if ((spCurrentState_pPtr == 0 || spCurrentState_pPtr != m130) && arspMount->m_pObject != 0)
    {
        int value2;
        if ((arspMount->m_pObject->m_uiRefCount & 0x3ff) == 0)
        {
            value2 = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, arspMount->m_pObject);
            value2 = tmp;
        }
        (&hCameraTarget_iBits)[0] = value2;
        pstate = m130;
        if (arspMount->m_pObject != 0 && (arspMount->m_pObject->m_uiRefCount & 0x3ff) == 0)
        {
            tmp = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp, arspMount->m_pObject);
        }
        HorseCameraState_SetMount(pstate, &tmp);
        HorseCameraState_Init(pstate);
        PlayerCamera_PushState(this, CS_MOUNT);
    }
}
}   // namespace ns_PlayerCamera_StartMountMode

// @f4 0x14124bad0  game/ai/camera/PlayerCamera.cpp:1706
namespace ns_PlayerCamera_StartBleedoutMode {
struct PlayerCamera;

struct Member68_Object
{
	char data[0xa8];
};

struct PlayerCamera
{
	char pad00[0x28];
	unsigned __int64 spCurrentState;
	char pad30[0x38];
	Member68_Object k68;
	unsigned __int64 u110;
	char pad118[0x20];
	unsigned __int64 u138;
    void StartBleedoutMode();
};

void BSTArray_Add_PlayerCamera(void*, unsigned __int64);
void BSTArray_Add_PlayerCamera_2(void*, void*);
void TESCamera_SetState(PlayerCamera*, unsigned __int64);

void PlayerCamera::StartBleedoutMode()
{
	unsigned __int64 u282 = spCurrentState;
	if (!u282 || u282 != u138)
	{
	unsigned __int64 u1382 = u138;
	if (u282)
	{
	if (u282 == u110)
	{
	BSTArray_Add_PlayerCamera(&k68, u1382);
	return;
	}
	}
	BSTArray_Add_PlayerCamera_2(&k68, &spCurrentState);
	TESCamera_SetState(this, u1382);
	}
}
}   // namespace ns_PlayerCamera_StartBleedoutMode

// @f4 0x14124bb50  game/ai/camera/PlayerCamera.cpp:1717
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
        for (unsigned int i = 0; i < iSize && uiIndex == 0xFFFFFFFF; ++i)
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
    unsigned int iSize;              // +0x70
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
    CameraStack<BSTSmartPointer<TESCameraState>, 104> TempReturnStatesA; // +0x68
    TESCameraState* pCameraStates[16];                                  // +0xe0
};

void PlayerCamera::StopBleedoutMode(bool abWasKnockDown)
{
    if (spCurrentState.pPtr && spCurrentState.pPtr == pCameraStates[11])
    {
        BSTSmartPointer<TESCameraState> spLastSaved(PopState());
        PlayerCameraTransitionState* pTransition = (PlayerCameraTransitionState*)pCameraStates[5];
        if (!abWasKnockDown)
            pTransition->SetTargets(spCurrentState, spLastSaved, iBleedoutTransitionMillis_G_uValue_str, PlayerCameraTransitionState_InterpolationType::LINEAR);
        else
            pTransition->SetTargets(spCurrentState, spLastSaved, 0, PlayerCameraTransitionState_InterpolationType::LINEAR);
        TESCamera_SetState(pTransition);
    }
    else
    {
        TESCameraState* pBleedoutState = pCameraStates[11];
        unsigned int uiIndex = TempReturnStatesA.Find(pBleedoutState);
        if (uiIndex != 0xFFFFFFFF)
            TempReturnStatesA.BSTArray_Remove_TESCameraState(uiIndex, 1);
    }
}
}   // namespace ns_PlayerCamera_StopBleedoutMode

// @f4 0x14124bfa0  game/ai/camera/PlayerCamera.cpp:786
namespace ns_PlayerCamera_GetDialogueCameraPrimary {
// PlayerCamera::GetDialogueCameraPrimary  // src: PDB 1.10.155


struct NiPointer_TESObjectREFR {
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
    NiPointer_TESObjectREFR spDialoguePrimary;
};

struct BSTSmartPointer_TESCameraState {
    TESCameraState* pPtr;
};

struct PlayerCamera {
    char pad[0xE0];
    BSTSmartPointer_TESCameraState CameraStatesA[13];

    void GetDialogueCameraPrimary(NiPointer_TESObjectREFR* aspPrimary);
};

void PlayerCamera::GetDialogueCameraPrimary(NiPointer_TESObjectREFR* aspPrimary)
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

// @f4 0x14124bff0  game/ai/camera/PlayerCamera.cpp:794
namespace ns_PlayerCamera_GetDialogueCameraEnteredFrom1stP {
struct Inner { char pad[0x21b]; uint8_t flag; };
struct PlayerCamera
{
    char pad[0x140];
    Inner* inner;
    bool PlayerCamera_GetDialogueCameraEnteredFrom1stP();
};
bool PlayerCamera::PlayerCamera_GetDialogueCameraEnteredFrom1stP()
{
    bool benteredFrom1st = false;
    Inner* pstate = inner;
    if (pstate && pstate->flag)
        benteredFrom1st = true;
    return benteredFrom1st;
}
}   // namespace ns_PlayerCamera_GetDialogueCameraEnteredFrom1stP

// @f4 0x14124c020  game/ai/camera/PlayerCamera.cpp:806
namespace ns_PlayerCamera_GetDialogueCameraAllow1stP {
struct PlayerCamera
{
    bool PlayerCamera_GetDialogueCameraAllow1stP() const;
};

// Returns whether the object linked at +0x140 has its byte flag at +0x21c set.
bool PlayerCamera::PlayerCamera_GetDialogueCameraAllow1stP() const
{
    const uint8_t* linked = *reinterpret_cast<const uint8_t* const*>(reinterpret_cast<const uint8_t*>(this) + 0x140);
    bool ballow1stP = false;
    if (linked && linked[0x21c])
        ballow1stP = true;
    return ballow1stP;
}
}   // namespace ns_PlayerCamera_GetDialogueCameraAllow1stP

// @f4 0x14124c050  game/ai/camera/PlayerCamera.cpp:819
namespace ns_PlayerCamera_SetDialogueCameraAllow1stP {
struct PlayerCamera_SetDialogueCameraAllow1stP_Object;
void DialogueCameraState_SetAllow1stP(PlayerCamera_SetDialogueCameraAllow1stP_Object* object);

// Reasoned: hands on the object at 0x140 when there is one.
struct PlayerCamera
{
    void PlayerCamera_SetDialogueCameraAllow1stP();

    uint8_t         unk00[0x140];
    PlayerCamera_SetDialogueCameraAllow1stP_Object* object; // 0x140
};

void PlayerCamera::PlayerCamera_SetDialogueCameraAllow1stP()
{
    if (object)
        DialogueCameraState_SetAllow1stP(object);
}
}   // namespace ns_PlayerCamera_SetDialogueCameraAllow1stP

// @f4 0x14124c070  game/ai/camera/PlayerCamera.cpp:827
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
    void* pstate = self->sub_ptr;
    bool btryEventCam = false;

    if (pstate != nullptr)
    {
        PlayerCamera_GetDialogueCameraTryEventCam_SubStruct* sub = (PlayerCamera_GetDialogueCameraTryEventCam_SubStruct*)pstate;
        if (sub->val != 0)
        {
            btryEventCam = true;
        }
    }

    return btryEventCam;
}

// @f4 0x14124c0a0  game/ai/camera/PlayerCamera.cpp:842
namespace ns_PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList {
extern "C" void DialogueCameraState_PlayEventCamera_BSSimpleList(void* rcx);

struct PlayerCamera
{
    uint8_t unk00[0x140];
    void* ptr_140;
};

extern "C" void PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList(PlayerCamera* self, void* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    if (apLocationRef != nullptr)
    {
        if (apTargetRef != nullptr)
        {
            if (apCameraList != nullptr)
            {
                void* pstate = self->ptr_140;
                if (pstate != nullptr)
                {
                    DialogueCameraState_PlayEventCamera_BSSimpleList(pstate);
                }
            }
        }
    }
}
}   // namespace ns_PlayerCamera_PlayDialogueCameraEventCam_BSSimpleList

// @f4 0x14124c0d0  game/ai/camera/PlayerCamera.cpp:856
// src: PDB 1.10.155 name PlayerCamera::PlayDialogueCameraEventCam.
// Forwards the call to the target object.
extern "C" void DialogueCameraState_PlayEventCamera(void* target, void* arg2, void* arg3, void* arg4);

// An object that holds a forwarding target at 0x140.
struct ForwardingHolder {
    char pad00[0x140];
    void* target;  // 0x140
};

// Forwards the three arguments to the holder's target when all of them are present.
void PlayerCamera_PlayDialogueCameraEventCam(ForwardingHolder* self, void* apCamera, void* apLocationRef, void* apTargetRef)
{
    if (apLocationRef != NULL && apTargetRef != NULL && apCamera != NULL)
    {
        void* pstate = self->target;
        if (pstate != NULL)
            DialogueCameraState_PlayEventCamera(pstate, apCamera, apLocationRef, apTargetRef);
    }
}

// @f4 0x14124c100  game/ai/camera/PlayerCamera.cpp:922
namespace ns_PlayerCamera_ApplyCameraShake {
// src: PC_PDB_2019 0x14124c100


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

// @f4 0x14124c5d0  game/ai/camera/PlayerCamera.cpp:1048
namespace ns_PlayerCamera_CollideAndFadeOutActor {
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
  AIProcess *pCurrentProcess;
};
class PlayerCharacter : public Actor {
public:
  char playerFields[0xd70 - sizeof(Actor)];
  BGSScene *pScene;
  BGSScene *GetScene() {
    return GetCurrentScene() ? GetCurrentScene() : pScene;
  }
};
extern PlayerCharacter *pPlayer;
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
  TESCameraState* spCurrentState;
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
  if (spCurrentState && spCurrentState == CameraStatesA[5])
    return;
  NiPointer<Actor> spplayerMount;
  Actor_GetMount(pPlayer, spplayerMount);
  if (arCollidedActorP && spplayerMount.ptr == arCollidedActorP)
    arCollidedActorP = 0;
  if (sptarget.ptr) {
    Actor *pactor = sptarget.ptr->formType == 0x41 ? sptarget.ptr : 0;
    if (pactor && pactor->pCurrentProcess) {
      bool inFurniture = pactor->pCurrentProcess->GetOccupiedFurniture().valid();
      if (inFurniture && pactor->actorState.GetSitSleepState() != 3 &&
          pactor->actorState.GetSitSleepState() != 7) {
        if (arCollidedActorP != pPlayer)
          fCurPlayerVisible = 1.0f;
      } else {
        float radius = inFurniture                       ? fCameraCasterTargetFurnitureSize_G_uValue_str
                       : PowerArmor_QActorInPowerArmor(*sptarget.ptr) ? fCameraCasterTargetPASize_G_uValue_str
                                                      : fCameraCasterTargetSize_G_uValue_str;
        radius *= fBS2HkScaleSC_PlayerCamera;
        float offset = fCharControllerCheckHeightOffset_G_uValue_str;
        bool keepOut = CameraCaster_KeepOutOfCharacter(sptarget.ptr, arCollisionPoint, radius,
                                 Actor_GetHeight(sptarget.ptr) - offset);
        if (keepOut || fCurPlayerVisible < fMinTimeInvisible_G_uValue_str) {
          if (keepOut)
            fCurPlayerVisible = 0.0f;
          fCurPlayerVisible += appTimer_fDelta;
          if (!arCollidedActorP)
            arCollidedActorP = pPlayer;
        }
      }
    }
  }
  NiPointer<Actor> spOldCollidedActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      hSavedCollidedActor, spOldCollidedActor);
  BGSScene *pscene = pPlayer->GetScene();
  if (pscene && BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState &&
      BSTSingletonSDMBase_pinstanceS_PlayerCamera->spCurrentState == BSTSingletonSDMBase_pinstanceS_PlayerCamera->CameraStatesA[12]) {
    NiPointer<TESObjectREFR> spspeak(pscene->GetLastSpeaker());
    NiPointer<TESObjectREFR> sptarg(pscene->GetLastTarget());
    if ((spspeak.ptr && spspeak.ptr == arCollidedActorP) ||
        (sptarg.ptr && sptarg.ptr == arCollidedActorP))
      arCollidedActorP = 0;
  }
  if (spOldCollidedActor.ptr != arCollidedActorP ||
      bSavedFadeOutCloseActors != abFadeOutCloseActors) {
    if (spOldCollidedActor.ptr && bSavedFadeOutCloseActors &&
        spOldCollidedActor.ptr->pCurrentProcess &&
        AIProcess_GetFadeState(spOldCollidedActor.ptr->pCurrentProcess) == 2)
      Actor_FadeIn(spOldCollidedActor.ptr);
    if (arCollidedActorP && arCollidedActorP->pCurrentProcess &&
        AIProcess_GetFadeState(arCollidedActorP->pCurrentProcess) == 0) {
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

// @f4 0x14124ca20  game/ai/camera/PlayerCamera.cpp:1151
namespace ns_PlayerCamera_GetBody {

struct hknpBody {
    uint8_t data[0x90];
};

struct hknpBSWorld {
    uint8_t pad00[0x20];
    hknpBody* m_bodyManager_m_bodies_m_data;
    uint8_t pad28[0x668];
    hknpThreadSafetyCheck safetyCheck;
};

struct ReadGuard {
    ReadGuard(hknpThreadSafetyCheck& c) : check(c) { check.acquireReadAccess(); }
    ~ReadGuard() { check.releaseReadAccess(); }
    hknpThreadSafetyCheck& check;
};

struct PlayerCamera {
    uint8_t pad00[0x148];
    int32_t CameraBodyId;
    uint8_t pad14c[0x0c];
    hknpBSWorld* spPhysicsWorld;
};

extern "C" hknpBody* PlayerCamera_GetBody(const PlayerCamera* self) {
    hknpBSWorld* w = self->spPhysicsWorld;
    if (w) {
        int32_t idx = self->CameraBodyId;
        if (idx != 0x7fffffff) {
            ReadGuard guard(w->safetyCheck);
            return &w->m_bodyManager_m_bodies_m_data[idx];
        }
    }
    return 0;
}
}   // namespace ns_PlayerCamera_GetBody

// @f4 0x14124d000  game/ai/camera/PlayerCamera.cpp:1199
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

extern __m128 vBS2HkScaleSC_PlayerCamera, DirectX_g_XMMask3;
class TESObjectREFR;
class Actor;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template <unsigned A, unsigned B> class BSUntypedPointerHandle {
public:
  unsigned value;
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
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}

  void Set(T *value) throw() {
    T *old = m_pObject;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      m_pObject = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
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
          (static_cast<unsigned>(out.m_pObject->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.m_pObject != 0;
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
      sptarget.m_pObject && spPhysicsWorld.val()) {
    WorldLock lock(spPhysicsWorld.val());
    MemoryContext context(0x36);
    __m128 loc = sptarget.m_pObject->location;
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

// @f4 0x14124d1b0  game/ai/camera/PlayerCamera.cpp:1749
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
float PlayerCamera_GetDefaultFOV(layout::PlayerCamera* self)
{
    TESCameraState* value1 = self->spCurrentState.pPtr;
    if (value1 != 0) {
        TESCameraState* value2 = self->CameraStatesA[0].pPtr;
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

// @f4 0x14124d1e0  game/ai/camera/PlayerCamera.cpp:1766
namespace ns_PlayerCamera_GetAdjustedWorldFOV {
class PlayerCamera;
extern "C" bool ShouldAdjust1stPersonFOVOnly(void* self);

extern "C" float PlayerCamera_GetAdjustedWorldFOV(layout::PlayerCamera* self)
{
    layout::PlayerCamera* p = self;
    float freturnVal = p->fWorldFOV;
    if (p->bAdjustFOV != 0) {
        freturnVal += p->fFOVAdjustCurrent;
        if (!ShouldAdjust1stPersonFOVOnly(self)) {
            freturnVal += p->fFOVAnimatorAdjust;
        }
    }
    return freturnVal;
}
}   // namespace ns_PlayerCamera_GetAdjustedWorldFOV

// @f4 0x14124d230  game/ai/camera/PlayerCamera.cpp:1782
// Only the members this function reads are declared here.
struct Subject {
    uint8_t pad0000[0x16c];
    float f1stPersonFOV;
    float fFOVAdjustCurrent;
    uint8_t pad0174[0x17c - 0x174];
    float fFOVAnimatorAdjust;
    uint8_t pad0180[0x1a9 - 0x180];
    uint8_t bAdjustFOV;
};

float PlayerCamera_GetAdjusted1stPersonFOV(Subject* self)
{
    float freturnFOV = self->f1stPersonFOV;
    if (self->bAdjustFOV != 0) {
        freturnFOV += self->fFOVAnimatorAdjust + self->fFOVAdjustCurrent;
    }
    return freturnFOV;
}

// @f4 0x14124d260  game/ai/camera/PlayerCamera.cpp:1793
namespace ns_PlayerCamera_ResetFOVToDefaults {
extern float BSSceneGraph_fDefaultWorldFOV_uValue_str;
extern float BSSceneGraph_fDefault1stPersonFOV_uValue_str;

// src: PDB 1.10.155 (name); a short straight-line helper written out from its behaviour.
void PlayerCamera_ResetFOVToDefaults(PlayerCamera* self)
{
    float v1 = BSSceneGraph_fDefault1stPersonFOV_uValue_str;
    self->f1stPersonFOV = v1;
    float v2 = BSSceneGraph_fDefaultWorldFOV_uValue_str;
    self->fWorldFOV = v2;
}
}   // namespace ns_PlayerCamera_ResetFOVToDefaults

// @f4 0x14124d2e0  game/ai/camera/PlayerCamera.cpp:1802
namespace ns_PlayerCamera_GetCameraTarget {
struct PlayerCamera;

struct PlayerCamera
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
    void GetCameraTarget();
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*);

void PlayerCamera::GetCameraTarget()
{
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&m64);
}
}   // namespace ns_PlayerCamera_GetCameraTarget

// @f4 0x14124d2f0  game/ai/camera/PlayerCamera.cpp:1809
namespace ns_PlayerCamera_SetCameraTarget {
class PlayerCamera;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out);

extern "C" void PlayerCamera_SetCameraTarget(PlayerCamera* self, Actor* arg)
{
    if (arg == nullptr) {
        return;
    }
    if ((arg->m_uiRefCount & 0x3FF) == 0) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = BSUntypedPointerHandle_21_5_hNull;
        return;
    }
    uint32_t value;
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&value);
    *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x64) = value;
}
}   // namespace ns_PlayerCamera_SetCameraTarget

// @f4 0x14124d340  game/ai/camera/PlayerCamera.cpp:2227
namespace ns_PlayerCamera_CanActivateObjects {
class PlayerCharacter : public Actor {};
extern "C" PlayerCharacter* pPlayer;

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
    return IsEnabled() && (QCameraEquals(kFirstPerson) || (QCameraEquals(kThirdPerson) && !pPlayer->IsOnMount()) || QCameraEquals(kMount));
}
}   // namespace ns_PlayerCamera_CanActivateObjects

// @f4 0x14124d3b0  game/ai/camera/PlayerCamera.cpp:1816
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


struct InterfaceFlags
{
    uint8_t data[0xe01];
    uint8_t menuFlags;
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern InterfaceFlags* pPlayer;
extern float appTimer_fDelta;
extern float fPitchZeroBlendTime_G_uValue_str;

float hkbBlendCurveUtils_evaluateBlendCurve(int curveType, float t);                 // hkbBlendCurveUtils::evaluateBlendCurve

class PlayerCamera
{
public:
    void* vtable;
    uint8_t cameraData[0x20];
    TESCameraState* spCurrentState;
    uint8_t baseData[0x64 - 0x30];
    BSPointerHandle<Actor> hCameraTarget;
    uint8_t TempReturnStatesA[0xe0 - 0x68];
    TESCameraState* CameraStatesA[13];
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
        TESCameraState* firstPerson = CameraStatesA[0];
        if (spCurrentState && spCurrentState == firstPerson && firstPerson->hasCameraNode) {
            if (!(pPlayer->menuFlags & 0x20))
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

// @f4 0x14124d4f0  game/ai/camera/PlayerCamera.cpp:2058
namespace ns_PlayerCamera_ProcessWeaponDrawnChange {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;

bool Actor_IsOnMount(void* device);

struct ThirdPersonState;

struct PlayerCamera {
    uint8_t unk00[0xe0];
    ThirdPersonState* slots[16];
    void ProcessWeaponDrawnChange(bool enabled);
};

struct ThirdPersonState {
    virtual void unk00();
    virtual void ShouldHandleEvent();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void Begin();
    virtual void End();
    virtual void Update();
    virtual void GetRotation();
    virtual void GetTranslation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Revert();
    virtual void ProcessWeaponDrawnChange(uint8_t enabled);
};

void PlayerCamera::ProcessWeaponDrawnChange(bool abDrawn)
{
    uint32_t index = Actor_IsOnMount(pPlayer) ? 10 : 8;
    ThirdPersonState* pstate = slots[index];
    if (pstate) {
        pstate->ProcessWeaponDrawnChange(abDrawn);
    }
}
}   // namespace ns_PlayerCamera_ProcessWeaponDrawnChange

// @f4 0x14124d550  game/ai/camera/PlayerCamera.cpp:2070
// src: PDB 1.10.155 name PlayerCamera::SetCameraOverride.
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern void PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(void* manager, unsigned char value);

// description (ours): notifies the manager before updating a changed byte property.
void PlayerCamera_SetCameraOverride(layout::PlayerCamera* owner, unsigned char abEnable)
{
    void* pstate = owner->CameraStatesA[0].pPtr;
    if (pstate) {
        unsigned char* currentValue =
            reinterpret_cast<unsigned char*>(static_cast<char*>(pstate) + 0x80);
        if (*currentValue != abEnable) {
            PlayerCharacter_SetBlendingOutFirstPersonRotationOffset(pPlayer, abEnable);
            *currentValue = abEnable;
        }
    }
}

// @f4 0x14124d5a0  game/ai/camera/PlayerCamera.cpp:2084
namespace ns_PlayerCamera_Set1stPersonCameraPitchOverride {
// The part's byte setting at +0x81.  src: reasoned name
struct Part {
    char unknown000[0x81];
    bool setting;
};

// An object with an optional part at +0xe0.  src: reasoned name
struct PlayerCamera {
    char unknown000[0xe0];
    Part* part;

    void PlayerCamera_Set1stPersonCameraPitchOverride(bool value);
};

// Sets the part's setting, if there is a part.
void PlayerCamera::PlayerCamera_Set1stPersonCameraPitchOverride(bool abEnable)
{
    if (part)
        part->setting = abEnable;
}
}   // namespace ns_PlayerCamera_Set1stPersonCameraPitchOverride

// @f4 0x14124d5c0  game/ai/camera/PlayerCamera.cpp:2112
namespace ns_PlayerCamera_SetZeroOutPitch {
struct PlayerCamera;
struct Object2;
struct NiRefObject;

struct PlayerCamera
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
    uint8_t pad65[0x133];
    int fTimeInPitchZero; // +0x198
    float fOriginalPitchToZero; // +0x19c
    uint8_t pad1a0[0x8];
    unsigned char bZeroOutPitch; // +0x1a8
    void SetZeroOutPitch(bool apArg2);
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


unsigned char BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
float Actor_GetLooking(void*);

void PlayerCamera::SetZeroOutPitch(bool abEnable)
{
    void* spcameraTarget;
    bZeroOutPitch = abEnable;
    spcameraTarget = 0;
    if (abEnable != 0)
    {
        unsigned char result = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&m64, &spcameraTarget);
        Object2* value4 = (Object2*)spcameraTarget;
        if (result != 0)
        {
            void* value2 = spcameraTarget;
            float result2 = Actor_GetLooking(spcameraTarget);
            fTimeInPitchZero = 0;
            fOriginalPitchToZero = result2;
            value4 = (Object2*)value2;
        }
        if (value4 != 0)
        {
            NiRefObject* sub = (NiRefObject*)&value4->m20;
            long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result3 - 1) & 0x3ff) == 0)
            {
                sub->DeleteThis();
            }
        }
    }
}
}   // namespace ns_PlayerCamera_SetZeroOutPitch

// @f4 0x14124d650  game/ai/camera/PlayerCamera.cpp:1140
namespace ns_PlayerCamera_RestoreCollidedActorFade {
extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* self, void** out);
extern "C" void Actor_FadeIn(void* self);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct PlayerCamera {
    uint8_t unk00[0x160];
    uint32_t hSavedCollidedActor_iBits;
    uint8_t unk164[0x20];
    uint32_t fCurPlayerVisible;
    uint8_t unk188[0x24];
    uint8_t bSavedFadeOutCloseActors;
};

extern "C" void PlayerCamera_RestoreCollidedActorFade(PlayerCamera* self)
{
    void* result = nullptr;
    bool ok = BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&self->hSavedCollidedActor_iBits, &result);
    void* ptr = result;
    if (ok) {
        if (self->bSavedFadeOutCloseActors != 0) {
            Actor_FadeIn(ptr);
        }
        uint32_t v = BSUntypedPointerHandle_21_5_hNull;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        self->hSavedCollidedActor_iBits = v;
        self->fCurPlayerVisible = 0x3f800000U;
    }
    if (ptr != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        reinterpret_cast<BSHandleRefObject*>(rc)->DecRefCount();
    }
}
}   // namespace ns_PlayerCamera_RestoreCollidedActorFade

// @f4 0x14124e5e0  game/ai/camera/PlayerCamera.cpp:2262
namespace ns_PlayerCamera_SetReferenceCollisionGroupToCamera {
extern "C" void* bhkUtilFunctions_FindFirstCollisionObject(void* self);
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);
extern "C" uint32_t CameraCaster_GetCollisionGroup();
extern "C" void TaskQueueInterface_QueueHavokCollisionLayerGroupChange(void* a, void* b, uint32_t c, uint32_t d);
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

extern "C" int PlayerCamera_SetReferenceCollisionGroupToCamera(void* self)
{
    NiAVObject* preference3D = reinterpret_cast<TESObjectREFR*>(self)->Get3D();
    uint32_t edi = 0;
    uint32_t ebx = 0xFFFFFFFFU;
    if (preference3D != nullptr) {
        void* pcol = bhkUtilFunctions_FindFirstCollisionObject(preference3D);
        if (pcol != nullptr) {
            uint32_t out;
            bhkNPCollisionObject_GetCollisionFilterInfo(pcol, &out);
            ebx = out;
            edi = ebx & 0x7f;
            ebx >>= 0x10;
        }
        uint32_t eax = CameraCaster_GetCollisionGroup();
        TaskQueueInterface_QueueHavokCollisionLayerGroupChange(TaskQueueInterface_pInstance, preference3D, edi, eax);
    }
    return static_cast<int>(ebx);
}
}   // namespace ns_PlayerCamera_SetReferenceCollisionGroupToCamera

// @f4 0x14124e660  game/ai/camera/PlayerCamera.cpp:2291
namespace ns_PlayerCamera_RestoreReferenceCollisionGroup {
extern "C" void* bhkUtilFunctions_FindFirstCollisionObject(void* self);
extern "C" void* bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);
extern "C" void TaskQueueInterface_QueueHavokCollisionLayerGroupChange(void* a, void* b, uint32_t c, uint32_t d);
extern "C" TaskQueueInterface* TaskQueueInterface_pInstance;

struct TESObjectREFR {
    void** vtable;
};

extern "C" void PlayerCamera_RestoreReferenceCollisionGroup(TESObjectREFR& self, uint32_t auiCollisionGroup)
{
    void* preference3D = reinterpret_cast<void*(*)(TESObjectREFR*)>(self.vtable[0x8c])(&self);
    void* rdi = preference3D;
    uint32_t ebx = 0;
    void* pcol = bhkUtilFunctions_FindFirstCollisionObject(preference3D);
    if (pcol != nullptr) {
        void* out;
        uint32_t* p = static_cast<uint32_t*>(bhkNPCollisionObject_GetCollisionFilterInfo(pcol, &out));
        ebx = *p & 0x7f;
    }
    TaskQueueInterface_QueueHavokCollisionLayerGroupChange(TaskQueueInterface_pInstance, rdi, ebx, auiCollisionGroup);
}
}   // namespace ns_PlayerCamera_RestoreReferenceCollisionGroup

// @f4 0x14124e6d0  game/ai/camera/PlayerCamera.cpp:624
namespace ns_PlayerCamera_StartAutoVanityMode {
// Owner of a target reference whose handle is cached when the target changes.
struct PlayerCamera {
    uint8_t unk00[0x28];
    void* spCurrentState;
    uint8_t unk30[0x64 - 0x30];
    uint32_t hCameraTarget;
    uint8_t unk68[0xe8 - 0x68];
    void* lastTarget;
};

extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
class PlayerCharacter;
extern PlayerCharacter* pPlayer;

bool PlayerControls_QAllowChangePOV(void* manager);
bool Actor_IsOnMount(void* ref);
uint32_t* Actor_GetMountHandle(void* ref, uint32_t* handle);
void PlayerCamera_PushState(PlayerCamera* state, int reason);

// src: reasoned name; refreshes the cached handle when the target changed, then requests an update.
void TargetTrackingState_Refresh(PlayerCamera* state)
{
    if (state->spCurrentState && state->spCurrentState == state->lastTarget) {
        return;
    }
    if (!PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls)) {
        return;
    }
    if (Actor_IsOnMount(pPlayer)) {
        uint32_t handle;
        state->hCameraTarget = *Actor_GetMountHandle(pPlayer, &handle);
    }
    PlayerCamera_PushState(state, CS_AUTOVANITY);
}
}   // namespace ns_PlayerCamera_StartAutoVanityMode

// @f4 0x14124e740  game/ai/camera/PlayerCamera.cpp:637
namespace ns_PlayerCamera_StopAutoVanityMode {
extern "C" bool Actor_IsOnMount(void* self);
extern "C" void* Actor_GetMountHandle(void* self, void* out);
extern "C" void* PlayerCamera_PopState(void* self);
extern "C" void TESCamera_SetState(void* self, void* arg);
class PlayerCharacter;
extern "C" PlayerCharacter* pPlayer;
extern "C" int hPlayer;

struct PlayerCamera {
    uint8_t unk00[0x28];
    void* spCurrentState_pPtr;
    uint8_t unk30[0x34];
    int hCameraTarget_iBits;
    uint8_t unk68[0x80];
    void* unk_e8;
};

extern "C" void PlayerCamera_StopAutoVanityMode(PlayerCamera* self)
{
    void* rax = self->spCurrentState_pPtr;
    if (rax != nullptr && rax == self->unk_e8) {
        if (Actor_IsOnMount(pPlayer)) {
            void* out;
            void* p = Actor_GetMountHandle(pPlayer, &out);
            if (self->hCameraTarget_iBits == *reinterpret_cast<int*>(p)) {
                self->hCameraTarget_iBits = hPlayer;
            }
        }
    } else {
        return;
    }
    void* r = PlayerCamera_PopState(self);
    TESCamera_SetState(self, r);
}
}   // namespace ns_PlayerCamera_StopAutoVanityMode

// @f4 0x14124e7b0  game/ai/camera/PlayerCamera.cpp:111
namespace ns_PlayerCamera_QCameraState {
class TESCameraState;
struct PlayerCamera
{
    void* PlayerCamera_QCameraState(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* PlayerCamera::PlayerCamera_QCameraState(uint32_t auiState) const
{
    return items[auiState];
}
}   // namespace ns_PlayerCamera_QCameraState

// @f4 0x14124e7d0  game/ai/camera/PlayerCamera.cpp:117
namespace ns_PlayerCamera_QCameraState_2 {
class TESCameraState;
struct PlayerCamera
{
    void* PlayerCamera_QCameraState_2(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* PlayerCamera::PlayerCamera_QCameraState_2(uint32_t auiState) const
{
    return items[auiState];
}
}   // namespace ns_PlayerCamera_QCameraState_2

// @f4 0x14124e7f0  game/ai/camera/PlayerCamera.cpp:123
namespace ns_PlayerCamera_QCameraEquals {
// PlayerCamera_QCameraEquals: true when the current target is set and equals the target stored in the given
// slot.

struct PlayerCamera
{
    bool PlayerCamera_QCameraEquals(unsigned int a_slot) const;

    unsigned char pad00[0x28];
    void* spCurrentState;
    unsigned char pad30[0xe0 - 0x30];
    void* slots[1];
};

bool PlayerCamera::PlayerCamera_QCameraEquals(unsigned int auiState) const
{
    return spCurrentState && spCurrentState == slots[auiState];
}
}   // namespace ns_PlayerCamera_QCameraEquals

// @f4 0x14124e820  game/ai/camera/PlayerCamera.cpp:128
namespace ns_PlayerCamera_QThirdPersonCameraState {
class ThirdPersonState;
struct PlayerCamera
{
    void* PlayerCamera_QThirdPersonCameraState(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* PlayerCamera::PlayerCamera_QThirdPersonCameraState(uint32_t auiState) const
{
    return items[auiState];
}
}   // namespace ns_PlayerCamera_QThirdPersonCameraState

// @f4 0x14124e840  game/ai/camera/PlayerCamera.cpp:134
namespace ns_PlayerCamera_QThirdPersonCameraState_2 {
class ThirdPersonState;
struct PlayerCamera
{
    void* PlayerCamera_QThirdPersonCameraState_2(uint32_t index) const;

    uint8_t unk00[0xE0];
    void* items[1]; // 0xE0
};

// Returns the item at the index.
void* PlayerCamera::PlayerCamera_QThirdPersonCameraState_2(uint32_t auiState) const
{
    return items[auiState];
}
}   // namespace ns_PlayerCamera_QThirdPersonCameraState_2

// @f4 0x14124e860  game/ai/camera/PlayerCamera.cpp:140
namespace ns_PlayerCamera_PushState {
uint64_t BSTArray_Add_PlayerCamera_2(uint64_t, uint64_t);
uint64_t TESCamera_SetState(uint64_t, uint64_t);
uint64_t BSTArray_Add_PlayerCamera(uint64_t, uint64_t);

uint64_t PlayerCamera_PushState(layout::PlayerCamera* self, uint64_t aeState)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uint64_t>(self) + (static_cast<uint64_t>(static_cast<uint32_t>(aeState)) * 8) + 0xe0);
    TESCameraState* value2 = self->spCurrentState.pPtr;
    if (!(value2 == 0)) {
        TESCameraState* value3 = self->CameraStatesA[6].pPtr;
        if (!(value2 != value3)) {
            const uint64_t callResult1 = BSTArray_Add_PlayerCamera((reinterpret_cast<uint64_t>(&self->TempReturnStatesA)), value1);
            return value1;
        }
        const uint64_t callResult1 = BSTArray_Add_PlayerCamera_2((reinterpret_cast<uint64_t>(&self->TempReturnStatesA)), reinterpret_cast<uint64_t>(&self->spCurrentState));
        const uint64_t callResult2 = TESCamera_SetState(reinterpret_cast<uint64_t>(self), value1);
        return value1;
    }
    const uint64_t callResult1 = BSTArray_Add_PlayerCamera_2((reinterpret_cast<uint64_t>(&self->TempReturnStatesA)), reinterpret_cast<uint64_t>(&self->spCurrentState));
    const uint64_t callResult2 = TESCamera_SetState(reinterpret_cast<uint64_t>(self), value1);
    return value1;
}
}   // namespace ns_PlayerCamera_PushState

// @f4 0x14124e8d0  game/ai/camera/PlayerCamera.cpp:157
namespace ns_PlayerCamera_PushStateQuick {
class TESCameraState
{
public:
    virtual ~TESCameraState();
    uint32_t pad08;
    uint32_t pad0c;
    volatile long uiRefCount;         // 0x10
};

struct Table
{
    char pad00[0x78];
    TESCameraState* items[1];    // 0x78 (from the table at 0x68)

    void BSTArray_Add_PlayerCamera_2(TESCameraState** current);
};

struct PlayerCamera
{
    char pad00[0x28];
    TESCameraState* spCurrentState;     // 0x28
    char pad30[0x68 - 0x30];
    Table table;          // 0x68

    TESCameraState* PlayerCamera_PushStateQuick(uint32_t index);
};

TESCameraState* PlayerCamera::PlayerCamera_PushStateQuick(uint32_t aeState)
{
    TESCameraState* pstate = table.items[aeState];
    TESCameraState** slot = &spCurrentState;
    table.BSTArray_Add_PlayerCamera_2(slot);
    TESCameraState* old = *slot;
    if (pstate != old)
    {
        if (pstate)
            _InterlockedIncrement(&pstate->uiRefCount);
        *slot = pstate;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
    return pstate;
}
}   // namespace ns_PlayerCamera_PushStateQuick

// @f4 0x14124e930  game/ai/camera/PlayerCamera.cpp:165
namespace ns_PlayerCamera_PopState {
class TESCameraState;
struct IdleInputEvent;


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
        RefCountPolicy::Release(pPtr);
    }

    T* get() const { return pPtr; }

private:
    T* pPtr;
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


// src: PC_PDB_2019 member type; handle value is inferred from its representation
template <unsigned IndexBits, unsigned AgeBits>
struct BSUntypedPointerHandle
{
    uint32_t value;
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

// @f4 0x14124e9d0  game/ai/AIProcess.h:1380
namespace ns_PlayerCamera_lambda_9293f56e_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int PlayerCamera_lambda_9293f56e_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCamera_lambda_9293f56e_operator_call

// @f4 0x14124ea00  game/ai/AIProcess.h:1395
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void *object);

int PlayerCamera_lambda_db7ce5b6_operator_call(void *object) {
  BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*reinterpret_cast<void **>(object));
  return 1;
}

// @f4 0x14124eac0  bsmain/BSQueuedResourceCollection.h:216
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

bool PlayerCamera_lambda_426cc64a_operator_call(const uint32_t& a_key, void* const& aHandle)
{
	if (aHandle)
		BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table.BSResource_Streamer_RescheduleEntry_BSAnimationDBData(aHandle, a_key);
	return false;
}
}   // namespace ns_PlayerCamera_lambda_426cc64a_operator_call

// @f4 0x14124eb40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PlayerCamera_lambda_91449d16_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool PlayerCamera_lambda_91449d16_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_PlayerCamera_lambda_91449d16_operator_call

// @f4 0x14124ebd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCamera_lambda_738ab4e1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCamera_lambda_738ab4e1_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCamera_lambda_738ab4e1_operator_call

// @f4 0x14124ec20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCamera_lambda_738ab4e1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PlayerCamera_lambda_738ab4e1_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PlayerCamera_lambda_738ab4e1_helper_func_cdecl

// @f4 0x14124eca0  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PlayerCamera_lambda_e272b9fc_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x14124ecc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PlayerCamera_lambda_e272b9fc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool PlayerCamera_lambda_e272b9fc_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PlayerCamera_lambda_e272b9fc_helper_func_cdecl

// @f4 0x14124ed70  game/ai/AIProcess.h:1441
namespace ns_PlayerCamera_lambda_9c90f6ec_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int PlayerCamera_lambda_9c90f6ec_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCamera_lambda_9c90f6ec_operator_call

// @f4 0x14124edb0  game/ai/AIProcess.h:1453
namespace ns_PlayerCamera_lambda_a3da07a4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int PlayerCamera_lambda_a3da07a4_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_PlayerCamera_lambda_a3da07a4_operator_call

// @f4 0x14124edf0  game/ai/AIProcess.h:1441
namespace ns_PlayerCamera_lambda_c6aa403a_operator_call {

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

uint32_t PlayerCamera_lambda_c6aa403a_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_PlayerCamera_lambda_c6aa403a_operator_call

// @f4 0x14124ee90  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_PlayerCamera {
struct TESCameraState
{
    char pad0[0x10];
    unsigned int uiRefCount; // +0x10
};

extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t BSTArray_Add_PlayerCamera(void* pThis, void* aP0) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_104_vftable;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = BSTArrayBase_AddUninitialized((char*)pThis + 0x70, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = aP0;
            if (aP0) {
                _InterlockedIncrement(&((TESCameraState*)aP0)->uiRefCount);
            }
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_PlayerCamera

// @f4 0x14124efb0  bscore/bstarrayalg.h:197
uint32_t Find_BleedoutCameraState(uint8_t* arr, const uint64_t* key, uint32_t start,
    const ArrayEqualFunctor<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,BleedoutCameraState*>& arFunctor)
{
    uint32_t isize = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < isize && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x14124f010  bscore/bstarrayalg.h:197
uint32_t Find_PlayerCamera(uint8_t* arr, const uint64_t* key, uint32_t start,
    const ArrayEqualFunctor<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,FurnitureCameraState*>& arFunctor)
{
    uint32_t isize = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < isize && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x14124f070  bscore/bstarrayalg.h:197
uint32_t Find_PlayerCamera_2(uint8_t* arr, const uint64_t* key, uint32_t start,
    const ArrayEqualFunctor<BSTSmartPointer<TESCameraState,BSTSmartPointerIntrusiveRefCount>,FurnitureCameraState const*>& arFunctor)
{
    uint32_t isize = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < isize && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x14124f0d0  bscore/bstarrayalg.h:220
namespace ns_Find_TESCameraState_104_BleedoutCameraState {
typedef uint64_t Elem;
struct BSTArray {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t iSize;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < iSize && idx == -1; ++i) {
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
int32_t FindKey(BSTArray* arArray, const uint64_t* arValue) {
    return arArray->Find(arValue);
}
}   // namespace ns_Find_TESCameraState_104_BleedoutCameraState

// @f4 0x14124f130  bscore/bstarrayalg.h:220
namespace ns_Find_PlayerCamera_3 {
typedef uint64_t Elem;
struct BSTArray {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t iSize;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < iSize && idx == -1; ++i) {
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
int32_t FindKey(BSTArray* arArray, const uint64_t* arValue) {
    return arArray->Find(arValue);
}
}   // namespace ns_Find_PlayerCamera_3

// @f4 0x14124f190  bscore/bstarrayalg.h:220
namespace ns_Find_PlayerCamera_4 {
typedef uint64_t Elem;
struct BSTArray {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        Elem inlineBuf[1];
        Elem* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t iSize;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < iSize && idx == -1; ++i) {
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
int32_t FindKey(BSTArray* arArray, const uint64_t* arValue) {
    return arArray->Find(arValue);
}
}   // namespace ns_Find_PlayerCamera_4

// @f4 0x14124f1f0  bscore/BSTArray.inl:43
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

// @f4 0x14124f2b0  bscore/BSTSmallArray.inl:129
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

// @f4 0x14124f350  game/ai/camera/BleedoutCameraState.h:39
namespace ns_BleedoutCameraState_ctor {
// src: RTTI

struct NiMatrix3
{
    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(m_pEntry[0], _mm_load_ps(other.m_pEntry[0]));
        _mm_store_ps(m_pEntry[1], _mm_load_ps(other.m_pEntry[1]));
        _mm_store_ps(m_pEntry[2], _mm_load_ps(other.m_pEntry[2]));
    }

    __declspec(align(16)) float m_pEntry[3][4];
};

extern const NiMatrix3 NiMatrix3_IDENTITY;

struct BSSoundHandle
{
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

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

    NiMatrix3 RotationMtx;
    float fZoom;
    float fPitch;
    float fYaw;
    float fRandHeading;
    Object3 spAnimatedBone;
    BSSoundHandle ActiveSound;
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

// @f4 0x14124f450  game/ai/camera/FreeCameraState.h:34
namespace ns_FreeCameraState_ctor {
struct FreeCameraState;

struct FreeCameraState
{
    void* m0; // +0x0
    unsigned char InputEventHandlingEnabled; // +0x8
    uint8_t pad9[0x7];
    int uiRefCount; // +0x10
    uint8_t pad14[0x4];
    void* rCamera; // +0x18
    int uiID; // +0x20
    uint8_t pad24[0x4];
    float Translation_x; // +0x28
    float Translation_y; // +0x2c
    float Translation_z; // +0x30
    float Rotation_x; // +0x34
    float Rotation_y; // +0x38
    float UpDown_x; // +0x3c
    float UpDown_y; // +0x40
    float LeftThumbstick_x; // +0x44
    float LeftThumbstick_y; // +0x48
    float RightThumbstick_x; // +0x4c
    float RightThumbstick_y; // +0x50
    int m54; // +0x54
};

extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char FreeCameraState_vftable[];

FreeCameraState* FreeCameraState_ctor(FreeCameraState* apArg1, void* arCamera, unsigned int auiID)
{
    apArg1->uiRefCount = 0;
    (&apArg1->m0)[0] = FreeCameraState_vftable;
    apArg1->InputEventHandlingEnabled = 1;
    apArg1->rCamera = arCamera;
    apArg1->uiID = auiID;
    apArg1->Translation_x = NiPoint3_ZERO;
    apArg1->Translation_y = NiPoint3_ZERO_y;
    apArg1->Translation_z = NiPoint3_ZERO_z;
    apArg1->Rotation_x = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->Rotation_y = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->UpDown_x = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->UpDown_y = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->LeftThumbstick_x = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->LeftThumbstick_y = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->RightThumbstick_x = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->RightThumbstick_y = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    (&apArg1->m54)[0] = 0;
    return apArg1;
}
}   // namespace ns_FreeCameraState_ctor

// @f4 0x14124f510  game/ai/camera/FurnitureCameraState.h:30
namespace ns_FurnitureCameraState_ctor {
extern uint8_t FurnitureCameraState_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void ThirdPersonState_ctor(void);

uint64_t * FurnitureCameraState_ctor(uint64_t *self)
{
  ThirdPersonState_ctor();
  *self = reinterpret_cast<uint64_t>(FurnitureCameraState_vftable);
  *(uint32_t *)(self + 0x27) = 0;
  ((fields::FurnitureCameraState *)self)->FocusTranslate_x = NiPoint3_ZERO;
  *(float *)(self + 0x28) = NiPoint3_ZERO_y;
  ((fields::FurnitureCameraState *)self)->FocusTranslate_z = NiPoint3_ZERO_z;
  self[0x29] = 0;
  *(uint32_t *)(self + 0x2a) = 0;
  *(uint16_t *)((int64_t)self + 0x154) = 0;
  *(uint8_t *)&((fields::FurnitureCameraState *)self)->bPrevAllowAutoVanity = 0;
  return self;
}
}   // namespace ns_FurnitureCameraState_ctor

// @f4 0x14124f600  bscore/BSTArray.inl:155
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

// @f4 0x14124f6f0  game/ai/camera/BleedoutCameraState.h:40
namespace ns_BleedoutCameraState_dtor {
uint64_t BSFixedString_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern unsigned char BleedoutCameraState_vftable[];
extern unsigned char ThirdPersonState_vftable[];
extern unsigned char BSInputEventUser_vftable[];

uint64_t BleedoutCameraState_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BleedoutCameraState_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(self + 0x180);
    if (!(value231 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<NiRefObject*>(value231)->DeleteThis();
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(self + 0xe0);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ThirdPersonState_vftable);
    if (!(value471 == 0)) {
        const uint32_t atomicValue691 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value471)->value));
        if (!(atomicValue691 != 0)) {
            const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value471);
            reinterpret_cast<DispatchInterface_4e*>(value471)->DeleteThis();
        }
    }
    BSFixedString_dtor(self + 0xc8);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSInputEventUser_vftable);
    return reinterpret_cast<uintptr_t>(BSInputEventUser_vftable);
}
}   // namespace ns_BleedoutCameraState_dtor

// @f4 0x14124f770
namespace ns_PlayerCameraTransitionState_dtor {
extern "C" void* BSInputEventUser_vftable;

struct TESCameraState {
    void* vtable;
    uint8_t unk08[8];
    volatile long uiRefCount;
};

struct PlayerCameraTransitionState {
    void* vtable;
    uint8_t unk08[0x30];
    TESCameraState* spStartState;
    TESCameraState* spEndState;
};

extern "C" void PlayerCameraTransitionState_dtor(PlayerCameraTransitionState* self)
{
    TESCameraState* p40 = self->spEndState;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->uiRefCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p40);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p40, 1);
        }
    }
    TESCameraState* p38 = self->spStartState;
    if (p38 != nullptr) {
        if (_InterlockedDecrement(&p38->uiRefCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p38);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p38, 1);
        }
    }
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_PlayerCameraTransitionState_dtor

// @f4 0x14124f7d0  Havok/common/base/types/hkrefptr.inl:109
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

// @f4 0x14124f860  Havok/common/base/types/hkrefptr.inl:109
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

// @f4 0x14124f990
namespace ns_BSTSmartPointer_scalar_deleting_dtor_TESCameraState {
struct TESCameraState { char pad00[0x10]; unsigned int uiRefCount; };   // the members used here
struct BSTSmartPointer_TESCameraState { TESCameraState* pPtr; };   // the members used here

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

void* BSTSmartPointer_scalar_deleting_dtor_TESCameraState(BSTSmartPointer_TESCameraState* self, uint32_t flags) {
    TESCameraState* ref = self->pPtr;
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&ref->uiRefCount)) == 0) {
        delete reinterpret_cast<BSInputEventUser*>(ref);
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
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

// @f4 0x14124fca0
namespace ns_PlayerCameraTransitionState_scalar_deleting_dtor {
struct PlayerCameraTransitionState;
struct TESCameraState;
struct Object3;

struct PlayerCameraTransitionState
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    Object3* spStartState; // +0x38
    TESCameraState* spEndState; // +0x40
};

struct TESCameraState
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int uiRefCount; // +0x10
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int uiRefCount; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PlayerCameraTransitionState_scalar_deleting_dtor(PlayerCameraTransitionState* apArg1, int apArg2)
{
    if (apArg1->spEndState != 0)
    {
        TESCameraState* value = apArg1->spEndState;
        if (_InterlockedDecrement((long*)&apArg1->spEndState->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->spStartState != 0)
    {
        Object3* value3 = apArg1->spStartState;
        if (_InterlockedDecrement((long*)&apArg1->spStartState->uiRefCount) == 0)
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

// @f4 0x14124fd50  bscore/BSTArray.inl:584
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
struct TESCameraState {
    void* m_unk00;
    void* m_unk08;
    volatile long uiRefCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct BSTSmartPointer_TESCameraState {
    TESCameraState* pPtr;

    BSTSmartPointer_TESCameraState(const BSTSmartPointer_TESCameraState& a_rhs) :
        pPtr(a_rhs.pPtr)
    {
        if (a_rhs.pPtr)
            _InterlockedIncrement(&a_rhs.pPtr->uiRefCount);
    }
};

// A small array of smart pointers (104 bytes inside the object).
struct EntryPointerSmallArray : BSTSmallArrayHeapAllocator<0x68> {
    BSTArrayBase base;

    uint32_t BSTArray_Add_PlayerCamera_2(const BSTSmartPointer_TESCameraState& a_item);
};

// Appends a copy of a_item; returns its index, or -1 when the array could not grow.
uint32_t EntryPointerSmallArray::BSTArray_Add_PlayerCamera_2(const BSTSmartPointer_TESCameraState& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(this);
    uint32_t iindex = base.AddUninitialized(functor, capacity, sizeof(BSTSmartPointer_TESCameraState));
    if (iindex != 0xFFFFFFFF) {
        BSTSmartPointer_TESCameraState* items = local ? reinterpret_cast<BSTSmartPointer_TESCameraState*>(data.inlineData) : static_cast<BSTSmartPointer_TESCameraState*>(data.heap);
        new (&items[iindex]) BSTSmartPointer_TESCameraState(aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_PlayerCamera_2

// @f4 0x14124fdd0  bscore/BSTArray.inl:731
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

// @f4 0x14124fe10  bscore/BSTArray.inl:1188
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

// @f4 0x14124fea0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESCameraState {
struct TESCameraState
{
    virtual void unknown000(int value);
    uint8_t unknown008[8];
    long uiRefCount;
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    TESCameraState* elements;
};

void BSTArray_DestructItems_TESCameraState(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    TESCameraState** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (TESCameraState**)object->elements;
    TESCameraState** current = elements + aiStartIndex;
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            TESCameraState* element = *current;
            if (element != NULL && InterlockedDecrement(&element->uiRefCount) == 0)
                element->unknown000(1);
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_TESCameraState

// @f4 0x14124ff70  bscore/BSTArray.inl:1478
// src: PDB 1.10.155 name BSTArray::MoveItems; description (ours): chooses inline or heap data using the storage flag, then moves the requested elements.
void BSTArray_BSTSmartPointer_TESCameraState_BSTSmallArrayHeapAllocator_MoveItems(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x70)->MoveItems(items, aiDestIndex, aiSrcIndex, aiCount, 0x8);
}

// @f4 0x1412500c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_TESCameraState {
struct TESCameraState {
    virtual void Destroy(uint32_t flags);
    uint64_t unk08;
    long uiRefCount;
};

struct Arr {
    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        TESCameraState** ptr;
        TESCameraState* inlineBuf[13];
    } data;
    BSTArrayBase base;

    TESCameraState** GetData() {
        return (capacityAndFlags >> 31) ? data.inlineBuf : data.ptr;
    }
};

// src: PC_PDB_2019 0x1412500c0
void BSTArray_Remove_TESCameraState(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        if (arr->GetData()) {
            TESCameraState** it = arr->GetData();
            if (size) {
                size_t i = size;
                do {
                    TESCameraState* p = *it;
                    if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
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
    TESCameraState** it = arr->GetData() + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            TESCameraState* p = *it;
            if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->GetData(), aiIndex, aiIndex + aiHowMany, moveCount, sizeof(TESCameraState*));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_Remove_TESCameraState

// @f4 0x1412501e0  bscore/BSTArray.inl:1173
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
    uint32_t iSize;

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
    uint32_t last = iSize - 1;
    StackValue* value = Data()[last];
    if (value && _InterlockedDecrement(&value->referenceCount) == 0)
        value->Destroy(1);
    --iSize;
}

// @f4 0x142ac4500  bsmain/bspointerhandlemanager.h:615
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

// @f4 0x142ac4530  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCamera()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac4540  bscore/bstsingleton.h:138
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_PlayerCamera {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// Original: dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity'. src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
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

// @f4 0x142ac4590  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera);
}

// @f4 0x142ac45a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera

// @f4 0x142ac45b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera

// @f4 0x142ac45c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera

// @f4 0x142ac45d0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera);
}

// @f4 0x142ac45e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera

// @f4 0x142ac45f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PlayerCamera {
extern float DEG_1_PlayerCamera;
extern float DEG_15_PlayerCamera;

void init_DEG_15_PlayerCamera()
{
	DEG_15_PlayerCamera = 15.0f * DEG_1_PlayerCamera;
}
}   // namespace ns_init_DEG_15_PlayerCamera

// @f4 0x142ac4610  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PlayerCamera {
extern float DEG_TO_RAD_PlayerCamera;
extern float DEG_1_PlayerCamera;

void init_DEG_1_PlayerCamera()
{
    DEG_1_PlayerCamera = DEG_TO_RAD_PlayerCamera;
}
}   // namespace ns_init_DEG_1_PlayerCamera

// @f4 0x142ac4630  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_PlayerCamera[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCamera()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PlayerCamera, 0);
}

// @f4 0x142ac4700  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCamera {
extern float fHk2BSScaleSC_PlayerCamera;
extern float fBS2HkScaleSC_PlayerCamera;

void init_bhkConvert_fBS2HkScaleSC_PlayerCamera()
{
    fBS2HkScaleSC_PlayerCamera = 1.0f / fHk2BSScaleSC_PlayerCamera;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCamera

// @f4 0x142ac4b80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCamera {
extern float DEG_15_PlayerCamera;
extern float fMaxAngleToConsiderForwardC_PlayerCamera;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCamera()
{
    fMaxAngleToConsiderForwardC_PlayerCamera = DEG_15_PlayerCamera;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCamera

// @f4 0x142ac4ba0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera {
extern float DEG_15_PlayerCamera;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera = DEG_15_PlayerCamera;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCamera

// @f4 0x142ac4ca0  bspathfinding/MovementDefines.h:205
extern float DEG_1_PlayerCamera;
extern float fSmallAngleS_PlayerCamera;

void init_Movement_Constants_fSmallAngleS_PlayerCamera()
{
    fSmallAngleS_PlayerCamera = DEG_1_PlayerCamera;
}

// @f4 0x142ac4cc0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCamera {
extern float DEG_1_PlayerCamera;
extern float fSmallAngleSpeedS_PlayerCamera;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerCamera()
{
    fSmallAngleSpeedS_PlayerCamera = DEG_1_PlayerCamera;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCamera

// @f4 0x142ac4e60  bshavok/bhkconvert.h:61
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

// @f4 0x142ac4e90  bshavok/bhkconvert.h:55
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

// @f4 0x142bef330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCamera

// @f4 0x142bef340
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCamera

// @f4 0x142bef350
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCamera

// @f4 0x142bef360
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCamera()
{
}

// @f4 0x142bef370
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCamera

// @f4 0x142bef380
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_PlayerCamera
