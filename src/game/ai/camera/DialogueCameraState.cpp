// Functions of game/ai/camera/DialogueCameraState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdlib.h>
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x140838f30
namespace ns_DialogueCameraState_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DialogueCameraState_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DialogueCameraState_lambda_3917b636_operator_call

// @f4 0x140838f80
namespace ns_DialogueCameraState_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueCameraState_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DialogueCameraState_lambda_4b841932_operator_call

// @f4 0x140838fd0
namespace ns_DialogueCameraState_ctor {
extern uint8_t DialogueCameraState_vftable;
extern uint8_t bDialgoueCameraPlayShootCameras_uValue_str;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
uint8_t ThirdPersonState_ctor(uint8_t *, uint8_t *, uint32_t);

uint8_t * DialogueCameraState_ctor(uint8_t *self,uint8_t *a1,uint32_t a2)
{
    uint8_t DVar1;

    ThirdPersonState_ctor((uint8_t *)self,a1,a2);
    *(uint8_t ***)self = (uint8_t **)(&DialogueCameraState_vftable);
    *(uint64_t *)(self + 0x138) = 0;
    *(uint64_t *)(self + 0x140) = 0;
    *(uint64_t *)(self + 0x148) = 0;
    *(uint64_t *)(self + 0x170) = 0;
    *(uint64_t *)(self + 0x178) = 0;
    *(uint64_t *)(self + 0x180) = 0;
    *(uint64_t *)(self + 0x188) = 0;
    *(uint64_t *)(self + 400) = 0;
    *(uint64_t *)(self + 0x198) = 0;
    *(uint64_t *)(self + 0x1a0) = 0;
    *(uint64_t *)(self + 0x1a8) = 0;
    *(uint64_t *)(self + 0x1b0) = 0;
    *(uint64_t *)(self + 0x1b8) = 0;
    *(uint64_t *)(self + 0x1c0) = 0;
    *(uint64_t *)(self + 0x1c8) = 0;
    *(uint64_t *)(self + 0x1d0) = 0;
    *(uint32_t *)(self + 0x1d8) = 0;
    *(uint64_t *)(self + 0x1e0) = 0;
    *(uint64_t *)(self + 0x1ec) = 0;
    *(float *)(self + 500) = NiPoint3_ZERO;
    *(float *)(self + 0x1f8) = NiPoint3_ZERO_y;
    *(float *)(self + 0x1fc) = NiPoint3_ZERO_z;
    *(float *)(self + 0x200) = NiPoint3_ZERO;
    *(float *)(self + 0x204) = NiPoint3_ZERO_y;
    *(float *)(self + 0x208) = NiPoint3_ZERO_z;
    *(float *)(self + 0x20c) = NiPoint3_ZERO;
    *(float *)(self + 0x210) = NiPoint3_ZERO_y;
    *(float *)(self + 0x214) = NiPoint3_ZERO_z;
    self[0x218] = (uint8_t)0x0;
    DVar1 = bDialgoueCameraPlayShootCameras_uValue_str;
    *(uint32_t *)(self + 0x21a) = 0x10000;
    self[0x219] = DVar1;
    return self;
}
}   // namespace ns_DialogueCameraState_ctor

// @f4 0x140839130
namespace ns_DialogueCameraState_dtor {
// Vftables installed at each stage of the destructor chain.  // src: PDB 1.10.155
extern "C" const unsigned char DialogueCameraState_vftable[]; // DialogueCameraState
extern "C" const unsigned char ThirdPersonState_vftable[]; // ThirdPersonState
extern "C" const unsigned char BSInputEventUser_vftable[]; // BSInputEventUser

// DialogueCameraState::ClearData, BSFixedString::~BSFixedString.  // src: PDB 1.10.155
extern "C" void DialogueCameraState_ClearData(void* self);
extern "C" void BSFixedString_dtor(void* self);

// Refcounted scene object: vftable at +0, refcount at +8, slot 1 deletes it.  // src: PDB 1.10.155
struct NiRefObject
{
    virtual void ReleaseRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount; // +8
};

// TESObjectREFR: its handle-refcount subobject lives at +0x20.  // src: PDB 1.10.155
struct ObjectWithHandleRef
{
    char pad[0x20];
    NiRefObject handleRef;
};

struct BSFixedString // src: PDB 1.10.155
{
    const char* m_pString;
};

// Fields used by this destructor, at their real offsets.  // src: PDB 1.10.155
struct DialogueCameraState
{
    const unsigned char* __vftable;              // 0x000
    char pad008[0x0c8 - 0x008];
    BSFixedString AnimatedBoneName;              // 0x0c8
    char pad0d0[0x0e0 - 0x0d0];
    NiRefObject* spAnimatedBone;                 // 0x0e0
    char pad0e8[0x178 - 0x0e8];
    ObjectWithHandleRef* spDialoguePlayer;       // 0x178
    ObjectWithHandleRef* spDialogueTarget;       // 0x180
    ObjectWithHandleRef* spDialogueSpeaker;      // 0x188
    ObjectWithHandleRef* spDialogueListener;     // 0x190
    ObjectWithHandleRef* spDialoguePrimary;      // 0x198
    ObjectWithHandleRef* spDialogueEventCamRef;  // 0x1a0
    ObjectWithHandleRef* spDialogueEventCamTargetRef; // 0x1a8
    NiRefObject* spDialogueMidLookAt;            // 0x1b0
    NiRefObject* spDialogueMidGround;            // 0x1b8
};

// DialogueCameraState::~DialogueCameraState  // src: PDB 1.10.155
void DialogueCameraState_dtor(DialogueCameraState* self)
{
    self->__vftable = DialogueCameraState_vftable;
    DialogueCameraState_ClearData(self);

    NiRefObject* midGround = self->spDialogueMidGround;
    if (midGround != nullptr)
    {
        long remaining = _InterlockedDecrement(&midGround->m_uiRefCount);
        if (remaining == 0)
            midGround->DeleteThis();
    }

    NiRefObject* midLookAt = self->spDialogueMidLookAt;
    if (midLookAt != nullptr)
    {
        long remaining = _InterlockedDecrement(&midLookAt->m_uiRefCount);
        if (remaining == 0)
            midLookAt->DeleteThis();
    }

    ObjectWithHandleRef* eventCamTarget = self->spDialogueEventCamTargetRef;
    if (eventCamTarget != nullptr)
    {
        NiRefObject* handle = &eventCamTarget->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* eventCam = self->spDialogueEventCamRef;
    if (eventCam != nullptr)
    {
        NiRefObject* handle = &eventCam->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* primary = self->spDialoguePrimary;
    if (primary != nullptr)
    {
        NiRefObject* handle = &primary->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* listener = self->spDialogueListener;
    if (listener != nullptr)
    {
        NiRefObject* handle = &listener->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* speaker = self->spDialogueSpeaker;
    if (speaker != nullptr)
    {
        NiRefObject* handle = &speaker->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* target = self->spDialogueTarget;
    if (target != nullptr)
    {
        NiRefObject* handle = &target->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    ObjectWithHandleRef* player = self->spDialoguePlayer;
    if (player != nullptr)
    {
        NiRefObject* handle = &player->handleRef;
        long remaining = _InterlockedDecrement(&handle->m_uiRefCount);
        if ((remaining & 0x3ff) == 0)
            handle->DeleteThis();
    }

    NiRefObject* animatedBone = self->spAnimatedBone;
    self->__vftable = ThirdPersonState_vftable;
    if (animatedBone != nullptr)
    {
        long remaining = _InterlockedDecrement(&animatedBone->m_uiRefCount);
        if (remaining == 0)
            animatedBone->DeleteThis();
    }

    BSFixedString_dtor(&self->AnimatedBoneName);
    self->__vftable = BSInputEventUser_vftable;
}
}   // namespace ns_DialogueCameraState_dtor

// @f4 0x1408392e0
namespace ns_DialogueCameraState_Begin {
struct NiPoint2 {
    float x, y;
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x20 - 8];
};
class Actor : public TESObjectREFR {
public:
    const NiPoint3& GetLocationOnActor() const;
};
class NiNode;

template<class T>
class NiPointer {
public:
    T* ptr;
    NiPointer& operator=(T* p) {
        T* old = ptr;
        if (old != p) {
            if (p)
                p->IncRefCount();
            ptr = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};

class ImageSpaceModifierInstance {
public:
    static void Stop(ImageSpaceModifierInstance* apInstance);
};
class ImageSpaceModifierInstanceForm;
class BGSCameraShot;
template<class T> class BSSimpleList;
class BGSCameraPath;
class HUDModeType;
namespace HUDMode {
const HUDModeType& QDialogueCameraMode();
}
extern void SendHUDMessage_PushHudMode(const HUDModeType& arHUDMode);
extern void BGSCameraShot_ResetContext();
namespace DialogueMenuUtils {
void SetInDialogueCameraMode(bool aFlag);
}

class BSInputEnableLayer {
public:
    unsigned uiLayerID;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class RefMan>
class BSTSmartPointer {
public:
    T* ptr;
};
typedef BSTSmartPointer<BSInputEnableLayer, BSTSmartPointerIntrusiveRefCount> InputLayerPtr;
class BSInputEnableManager;
extern bool BSInputEnableManager_GetLayerFromIDAlways(BSInputEnableManager* self, unsigned auiLayerID, InputLayerPtr& arpNewLayer);
extern bool BSInputEnableManager_AllocateNewLayer(BSInputEnableManager* self, InputLayerPtr& arpNewLayer, const char* asDebugName);
extern void BSInputEnableManager_EnableUserEvent(BSInputEnableManager* self, unsigned auiLayer, unsigned auiUserEventFlags, bool abEnable, int aeSenderID);
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern InputLayerPtr spInputLayer;
extern unsigned iInputLayerID_2;

struct PlayerCamera {
    char pad[0x1a9];
    bool bUnk1a9;
};
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern Actor* pPlayer_2;
extern NiPoint2 NiPoint2_ZERO;

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad08[0xc0 - 8];
    NiPoint2 freeRotation;
    char padc8[0x138 - 0xc8];
};

class DialogueCameraState : public ThirdPersonState {
public:
    virtual void Begin();
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
    int eCameraZoom;
    unsigned uiShootActionsAvailable;
    unsigned uiShootActionsPlayed;
    NiPoint3 CamRotation;
    NiPoint3 CamTranslation;
    NiPoint3 PlayerStartingPos;
    bool bPlayerControlsReenabled;
    bool bPlayOpening;
    bool bChangedSpeakerAndListener;
    bool bEnteredFrom1stP;
    bool bAllow1stP;
    bool bPlayingEventCam;
};

// src: PC_PDB_2019 0x1408392e0
void DialogueCameraState::Begin() {
    spDialoguePlayer = pPlayer_2;
    spDialogueEventCamRef = 0;
    spDialogueEventCamTargetRef = 0;
    fPlaybackTimer = 0.0f;
    fDialoguePathMaxTime = 0.0f;
    if (pImagespaceMod) {
        ImageSpaceModifierInstance::Stop((ImageSpaceModifierInstance*)pImagespaceMod);
        pImagespaceMod = 0;
    }
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->bUnk1a9 = false;
    PlayerStartingPos = pPlayer_2->GetLocationOnActor();
    freeRotation = NiPoint2_ZERO;
    BGSCameraShot_ResetContext();
    if (!bPlayOpening) {
        eDialogueCameraAction = 1;
        eDialogueNewCameraAction = 1;
    }
    memset(pLastCameraA, 0, sizeof(pLastCameraA));
    SendHUDMessage_PushHudMode(HUDMode::QDialogueCameraMode());
    DialogueMenuUtils::SetInDialogueCameraMode(true);
    if (iInputLayerID_2 != 0x7fffffff)
        BSInputEnableManager_GetLayerFromIDAlways(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, iInputLayerID_2, spInputLayer);
    else
        BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer, "DialogueCamera Input Layer");
    if (spInputLayer.ptr) {
        iInputLayerID_2 = spInputLayer.ptr->uiLayerID;
        BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, spInputLayer.ptr->uiLayerID, 0xd40, false, 2);
    }
}
}   // namespace ns_DialogueCameraState_Begin

// @f4 0x1408394d0
namespace ns_DialogueCameraState_End {
void  DialogueMenuUtils_SetInDialogueCameraMode(void* unused);
void* HUDMode_QDialogueCameraMode();
void  SendHUDMessage_PopHudMode(void* camera);
void  BSIdleInputWatcher_ResetInputTime(void* menu);

extern void* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;  // the dialogue menu
extern bool  bDelayClearData;  // whether the HUD may show

// src: reasoned
struct Settings
{
    uint8_t           unk000[0x360];
    uint32_t flags; // 0x360
    bool IsHidden() const { return (flags >> 1) & 1; }
};

extern Settings* pSaveLoadGame;

// src: RTTI
class DialogueCameraState
{
public:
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
    virtual void End(); // slot 10
};

// Virtual slot 10: resets the dialogue camera, updates the menu and re-enables the HUD unless flag bit 1 is set.
void DialogueCameraState::End()
{
    DialogueMenuUtils_SetInDialogueCameraMode(NULL);
    SendHUDMessage_PopHudMode(HUDMode_QDialogueCameraMode());
    BSIdleInputWatcher_ResetInputTime(BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher);
    if (!pSaveLoadGame->IsHidden())
    {
        bDelayClearData = true;
    }
}
}   // namespace ns_DialogueCameraState_End

// @f4 0x14083a700
namespace ns_DialogueCameraState_ShouldHandleEvent {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual Object2* vf2();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    void* m0; // +0x0
};

extern int UserEvents_QBack_local_static_guard;
extern int UserEvents_QForward_local_static_guard;
extern void* UserEvents_QBack_BackStr;
extern void* UserEvents_QForward_ForwardStr;
Object6* UserEvents_QLook(void*);
Object5* UserEvents_QMove(void*);
Object3* UserEvents_QStrafeLeft(void*);
Object4* UserEvents_QStrafeRight(void*);
Object7* UserEvents_QTogglePOV(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QBack_BackStr();
void atexit_UserEvents_QForward_ForwardStr();

bool DialogueCameraState_ShouldHandleEvent(void* apArg1, Object* apArg2)
{
    if ((UserEvents_QForward_local_static_guard & 1) == 0)
    {
        UserEvents_QForward_local_static_guard = UserEvents_QForward_local_static_guard | 1;
        BSFixedString_ctor_char(&UserEvents_QForward_ForwardStr, "Forward");
        atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
    }
    Object2* result3 = (Object2*)apArg2->vf2();
    if ((void*)result3->m0 != (void*)UserEvents_QForward_ForwardStr)
    {
        if ((UserEvents_QBack_local_static_guard & 1) == 0)
        {
            UserEvents_QBack_local_static_guard = UserEvents_QBack_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QBack_BackStr, "Back");
            atexit_atonexit(atexit_UserEvents_QBack_BackStr);
        }
        Object2* result6 = (Object2*)apArg2->vf2();
        if ((void*)result6->m0 != (void*)UserEvents_QBack_BackStr)
        {
            Object3* result7 = (Object3*)UserEvents_QStrafeLeft(UserEvents_QBack_BackStr);
            Object2* result8 = (Object2*)apArg2->vf2();
            Object7* value20 = (Object7*)result7;
            if ((void*)result8->m0 != (void*)result7->m0)
            {
                Object4* result9 = (Object4*)UserEvents_QStrafeRight(result7->m0);
                Object2* result10 = (Object2*)apArg2->vf2();
                Object7* value19 = (Object7*)result9;
                if ((void*)result10->m0 != (void*)result9->m0)
                {
                    Object5* result11 = (Object5*)UserEvents_QMove(result9->m0);
                    Object2* result12 = (Object2*)apArg2->vf2();
                    Object7* value18 = (Object7*)result11;
                    if ((void*)result12->m0 != (void*)result11->m0)
                    {
                        Object6* result13 = (Object6*)UserEvents_QLook(result11->m0);
                        Object2* result14 = (Object2*)apArg2->vf2();
                        Object7* value17 = (Object7*)result13;
                        if ((void*)result14->m0 != (void*)result13->m0)
                        {
                            Object7* result15 = (Object7*)UserEvents_QTogglePOV(result13->m0);
                            Object2* result16 = (Object2*)apArg2->vf2();
                            if ((void*)result16->m0 != (void*)result15->m0)
                            {
                                return false;
                            }
                            value17 = result15;
                        }
                        value18 = value17;
                    }
                    value19 = value18;
                }
                value20 = value19;
            }
        }
    }
    return true;
}
}   // namespace ns_DialogueCameraState_ShouldHandleEvent

// @f4 0x14083abc0
namespace ns_DialogueCameraState_HandleEvent_MouseMoveEvent {
struct DialogueCameraInput {
    char unknown[0x38];
    int horizontal;
    int vertical;
};

struct DialogueCameraManager;

extern float fDialogueCameraMouseMoveExit_uValue_str;
extern DialogueCameraManager* pPlayer_2;
void PlayerCharacter_StopDialogueCamera(DialogueCameraManager* camera, bool enabled, bool forced);

struct DialogueCameraState {
    char unknown[0x218];
    bool acceptInput;

    void HandleEvent(const DialogueCameraInput* input);
    void UpdatePlayerInput();
};

void DialogueCameraState::HandleEvent(const DialogueCameraInput* input)
{
    if (input && acceptInput) {
        const float threshold = fDialogueCameraMouseMoveExit_uValue_str;
        if (static_cast<float>(abs(input->horizontal)) > threshold ||
            static_cast<float>(abs(input->vertical)) > threshold) {
            PlayerCharacter_StopDialogueCamera(pPlayer_2, true, false);
        } else {
            UpdatePlayerInput();
        }
    }
}
}   // namespace ns_DialogueCameraState_HandleEvent_MouseMoveEvent

// @f4 0x14083b040
namespace ns_DialogueCameraState_GetTranslation {
// src: reasoned name. An object with a position at +0x200.
class PositionedObject {
public:
    void DialogueCameraState_GetTranslation(NiPoint3* out) const;

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Copies the position out.
void PositionedObject::DialogueCameraState_GetTranslation(NiPoint3* out) const
{
    *out = position;
}
}   // namespace ns_DialogueCameraState_GetTranslation

// @f4 0x14083b070
namespace ns_DialogueCameraState_SetCameraRotation {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x1f4];
    float x;  // 1f4
    float y;  // 1f8
    float z;  // 1fc
};

// src: reasoned name. Stores the three floats at +0x1f4.
void DialogueCameraState_SetCameraRotation(Record* record, float x, float y, float z)
{
    record->x = x;
    record->y = y;
    record->z = z;
}
}   // namespace ns_DialogueCameraState_SetCameraRotation

// @f4 0x14083b090
namespace ns_DialogueCameraState_SetCameraTranslation {
// src: reasoned name. An object whose position at +0x200 is set from a point.
class PositionedTarget {
public:
    void DialogueCameraState_SetCameraTranslation(const NiPoint3& point);

    char unk000[0x200];
    NiPoint3 position;  // 200
};

// Sets the position.
void PositionedTarget::DialogueCameraState_SetCameraTranslation(const NiPoint3& point)
{
    position = point;
}
}   // namespace ns_DialogueCameraState_SetCameraTranslation

// @f4 0x14083b0c0
namespace ns_DialogueCameraState_SetCameraTarget {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class HandleRefObject {
public:
    virtual ~HandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct HandleTargetReference {
    uint8_t unk00[0x20];
    HandleRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x180.
struct ReferenceHolder180 {
    char unk000[0x180];
    HandleTargetReference* reference;  // 180
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void DialogueCameraState_SetCameraTarget(ReferenceHolder180* holder, HandleTargetReference* const* source)
{
    HandleTargetReference* object = *source;
    HandleTargetReference* old = holder->reference;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        holder->reference = object;
        if (old) {
            HandleRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace ns_DialogueCameraState_SetCameraTarget

// @f4 0x14083b110
namespace ns_DialogueCameraState_SetPlayOpening {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x219];
    bool flag;  // 219
};

extern bool bDialgoueCameraPlayShootCameras_uValue_str;  // whether the flag may change

// src: reasoned name. Stores the flag at +0x219 while bDialgoueCameraPlayShootCameras_uValue_str allows it.
void DialogueCameraState_SetPlayOpening(Record* record, bool flag)
{
    if (bDialgoueCameraPlayShootCameras_uValue_str) {
        record->flag = flag;
    }
}
}   // namespace ns_DialogueCameraState_SetPlayOpening

// @f4 0x14083b130
namespace ns_DialogueCameraState_SetEnteredFrom1stP {
// src: reasoned name. An object with a uint8_t field at +0x21b.
struct FieldHolder_u8_21b {
    char unk00[0x21b];
    uint8_t field;  // 21b
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void DialogueCameraState_SetEnteredFrom1stP(FieldHolder_u8_21b* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace ns_DialogueCameraState_SetEnteredFrom1stP

// @f4 0x14083b140
namespace ns_DialogueCameraState_SetAllow1stP {
// src: reasoned name. An object with a uint8_t field at +0x21c.
struct FieldHolder_u8_21c {
    char unk00[0x21c];
    uint8_t field;  // 21c
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void DialogueCameraState_SetAllow1stP(FieldHolder_u8_21c* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace ns_DialogueCameraState_SetAllow1stP

// @f4 0x14083b150
namespace ns_DialogueCameraState_PlayEventCamera_BSSimpleList {
class BGSScene;

class BGSCameraShot
{
public:
    char pad00[0x60];
    int eCameraAction;          // 0x60
};

class TESObjectREFR;

class DialogueManager
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual BGSScene* GetCurrentScene();    // 0x2e0

    char pad08[0xd70 - 8];
    BGSScene* pDefaultScene;    // 0xd70
};

extern DialogueManager* pPlayer_2;

class DialogueCameraState
{
public:
    void PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    void PlayEventCamera(BGSCameraShot* apCameraShot, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);
    char pad00[0x1d4];
    int eDialogueNewCameraAction;   // 0x1d4

protected:
    void UpdateActorsAndAction(BGSScene* apScene);
};

// src: PC_PDB_2019 0x14083b150
void DialogueCameraState::PlayEventCamera(BSSimpleList<BGSCameraShot*>* apCameraList, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    DialogueManager* pManager = pPlayer_2;
    BGSScene* pScene = pManager->GetCurrentScene() ? pManager->GetCurrentScene() : pManager->pDefaultScene;
    if (pScene)
    {
        UpdateActorsAndAction(pScene);
        for (BSSimpleList<BGSCameraShot*>* node = apCameraList; node; node = node->m_pkNext)
        {
            if (node->m_item->eCameraAction == eDialogueNewCameraAction)
            {
                PlayEventCamera(node->m_item, apLocationRef, apTargetRef);
                break;
            }
        }
    }
}
}   // namespace ns_DialogueCameraState_PlayEventCamera_BSSimpleList

// @f4 0x14083b210
namespace ns_DialogueCameraState_PlayEventCamera {
// src: PC_PDB_2019 0x14083b210
// The dialogue camera state starts playing an event camera: it takes the shot,
// remembers the location and target references it plays at, and resets the
// per-shot state.

// Private stand-ins until include/ has these types (Q5).
class TESForm
{
public:
    virtual void Unused00();
    virtual void Unused08();

    uint8_t aucUnk10[0x18];     // 0x10
};

// The engine's reference-counted base for references.
class BSHandleRefObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }

    uint32_t m_uiRefCount;      // 0x08
};

// A counted pointer to a reference.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* pObject)
    {
        T* pPrevious = m_pObject;
        if (pPrevious != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class TESModel
{
public:
    uint8_t aucUnk00[0x30];
};

class TESImageSpaceModifiableForm
{
public:
    uint8_t aucUnk00[0x10];
};

class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    // The per-shot tuning data the shot carries.
    struct CAMERA_SHOT_DATA
    {
        int iCameraAction;      // 0x00
    };

    void FreeCamera();

    CAMERA_SHOT_DATA Data;      // 0x60
};

class ImageSpaceModifierInstanceForm;
class Actor;
class NiNode;
class BGSCameraPath;

class ThirdPersonState
{
public:
    uint8_t aucUnk00[0x138];
};

// src: PC_PDB_2019 (DialogueCameraState)
class DialogueCameraState : public ThirdPersonState
{
public:
    void PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef);

    float fCameraTimer;                                         // 0x138
    float fCameraMinTimer;                                      // 0x13C
    BSSimpleList<BGSCameraShot*>* pCameraList;                  // 0x140
    BGSCameraShot* pCamera;                                     // 0x148
    BGSCameraShot* pLastCameraA[4];                             // 0x150
    ImageSpaceModifierInstanceForm* pImagespaceMod;             // 0x170
    NiPointer<Actor> spDialoguePlayer;                          // 0x178
    NiPointer<TESObjectREFR> spDialogueTarget;                  // 0x180
    NiPointer<TESObjectREFR> spDialogueSpeaker;                 // 0x188
    NiPointer<TESObjectREFR> spDialogueListener;                // 0x190
    NiPointer<TESObjectREFR> spDialoguePrimary;                 // 0x198
    NiPointer<TESObjectREFR> spDialogueEventCamRef;             // 0x1A0
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;       // 0x1A8
    NiPointer<NiNode> spDialogueMidLookAt;                      // 0x1B0
    NiPointer<NiNode> spDialogueMidGround;                      // 0x1B8
    float fPlaybackTimer;                                       // 0x1C0
    float fNextSceneTimer;                                      // 0x1C4
    BGSCameraPath* pCameraPath;                                 // 0x1C8
    int eDialogueCameraAction;                                  // 0x1D0
    int eDialogueNewCameraAction;                               // 0x1D4
    float fDialoguePathMaxTime;                                 // 0x1D8
    BGSCameraPath* pForceCameraPath;                            // 0x1E0
    int eCameraZoom;                                            // 0x1E8
    unsigned int uiShootActionsAvailable;                       // 0x1EC
    unsigned int uiShootActionsPlayed;                          // 0x1F0
    NiPoint3 CamRotation;                                       // 0x1F4
    NiPoint3 CamTranslation;                                    // 0x200
    NiPoint3 PlayerStartingPos;                                 // 0x20C
    bool bPlayerControlsReenabled;                              // 0x218
    bool bPlayOpening;                                          // 0x219
    bool bChangedSpeakerAndListener;                            // 0x21A
    bool bEnteredFrom1stP;                                      // 0x21B
    bool bAllow1stP;                                            // 0x21C
    bool bPlayingEventCam;                                      // 0x21D
};

void DialogueCameraState::PlayEventCamera(BGSCameraShot* apCamera, TESObjectREFR* apLocationRef, TESObjectREFR* apTargetRef)
{
    spDialogueEventCamRef = apLocationRef;
    spDialogueEventCamTargetRef = apTargetRef;

    if (pCamera)
        pCamera->FreeCamera();

    pCamera = apCamera;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    pCameraPath = NULL;
    pCameraList = NULL;

    eDialogueCameraAction = eDialogueNewCameraAction = apCamera->Data.iCameraAction;
    bChangedSpeakerAndListener = false;
}
}   // namespace ns_DialogueCameraState_PlayEventCamera

// @f4 0x14083b310
namespace ns_DialogueCameraState_CheckClearData {
extern unsigned char bDelayClearData;
void DialogueCameraState_ClearData();

void DialogueCameraState_CheckClearData()
{
    if (bDelayClearData != 0)
    {
        DialogueCameraState_ClearData();
        bDelayClearData = 0;
    }
}
}   // namespace ns_DialogueCameraState_CheckClearData

// @f4 0x14083b340
namespace ns_DialogueCameraState_ForceBackToLastSpeaker {
struct ParentedRecord;
char* ParentedRecord_GetRootBlock(ParentedRecord* record) throw();

struct ParentedRecord
{
    char pad00[0xa8];
    void* table;        // 0xa8
};

int TESQuest_GetFormIDAliasID(void* table, uint32_t key) throw();
void BGSScene_SetLastSpeakerID(ParentedRecord* record, uint32_t index) throw();

class Manager
{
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
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual ParentedRecord* GetCurrent();

    char pad08[0xd70 - 0x08];
    ParentedRecord* fallback;     // 0xd70
};

void BGSScene_SetLastTarget(ParentedRecord* record, Manager* manager) throw();

extern Manager* pPlayer_2;

struct Target
{
    char pad000[0x13c];
    uint32_t value;         // 0x13c
    char pad140[0x21a - 0x140];
    uint8_t dirty;          // 0x21a
};


void DialogueCameraState_ForceBackToLastSpeaker(Target* self, uint32_t key) throw()
{
    Manager* manager = pPlayer_2;
    ParentedRecord* record;
    if (manager->GetCurrent())
        record = manager->GetCurrent();
    else
        record = manager->fallback;
    if (record) {
        uint32_t id = (uint32_t)-1;
        if (key)
            id = TESQuest_GetFormIDAliasID(record->table, key);
        if (id == (uint32_t)-1)
            BGSScene_SetLastSpeakerID(record, **(uint32_t**)ParentedRecord_GetRootBlock(record));
        else
            BGSScene_SetLastSpeakerID(record, id);
        BGSScene_SetLastTarget(record, pPlayer_2);
    }
    self->value = 0;
    self->dirty = 1;
}
}   // namespace ns_DialogueCameraState_ForceBackToLastSpeaker

// @f4 0x14083b3f0
namespace ns_DialogueCameraState_SaveGame {
// Forward declarations (not in shared headers yet, flagged Q5)
struct BGSSaveGameBuffer;
struct ThirdPersonState;

// Callees
void ThirdPersonState_SaveGame(ThirdPersonState *pState, BGSSaveGameBuffer *pBuffer);  // ThirdPersonState::SaveGame
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *pBuffer, unsigned int newPosition);   // BGSSaveGameBuffer::ExpandBuffer

// Globals
extern unsigned int iInputLayerID_2;  // anonymous namespace::iInputLayerID

// BGSSaveGameBuffer layout (offsets from disassembly)
struct BGSSaveGameBuffer {
    char pad_0[8];              // +0x00
    void *pBuffer;              // +0x08
    unsigned int iBufferSize;   // +0x10
    unsigned int iBufferPosition; // +0x14
};

// DialogueCameraState::SaveGame  // src: PDB 1.10.155
void __fastcall DialogueCameraState_SaveGame(void *pDialogueCameraState, BGSSaveGameBuffer *pBuffer)
{
    ThirdPersonState_SaveGame((ThirdPersonState *)pDialogueCameraState, pBuffer);

    unsigned int iInputLayerID = iInputLayerID_2;
    unsigned int newPosition = pBuffer->iBufferPosition + 4;

    if (newPosition > pBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(pBuffer, newPosition);
    }

    ((unsigned int *)((char *)pBuffer->pBuffer + pBuffer->iBufferPosition))[0] = iInputLayerID;
    pBuffer->iBufferPosition = newPosition;
}
}   // namespace ns_DialogueCameraState_SaveGame

// @f4 0x14083b450
namespace ns_DialogueCameraState_LoadGame {
extern "C" void ThirdPersonState_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* a, uint32_t b, uint32_t c);
extern "C" char iInputLayerID_2;

struct Cls {
    void* vtable;
};

extern "C" void DialogueCameraState_LoadGame(Cls* self, Cls* arg)
{
    ThirdPersonState_LoadGame(self);
    void** vtbl = *reinterpret_cast<void***>(arg);
    typedef uint8_t (*Fn)(void*);
    uint8_t result = reinterpret_cast<Fn>(vtbl[1])(arg);
    if (result >= 0x26) {
        BGSLoadGameBuffer_LoadDataEndian(arg, &iInputLayerID_2, 4, 4);
    }
}
}   // namespace ns_DialogueCameraState_LoadGame

// @f4 0x14083b4a0
namespace ns_DialogueCameraState_Revert {
// src: reasoned name. An object torn down in two steps.
class TwoStepObject {
public:
    void ThirdPersonState_Revert();  // first step
    void DialogueCameraState_ClearData();  // second step
    void DialogueCameraState_Revert();
};

// Runs both steps.
void TwoStepObject::DialogueCameraState_Revert()
{
    ThirdPersonState_Revert();
    DialogueCameraState_ClearData();
}
}   // namespace ns_DialogueCameraState_Revert

// @f4 0x14083b4d0
namespace ns_DialogueCameraState_SetCameraLocationAndTarget {
class NiAVObject;
class BSFixedString;
class TESObjectREFR;
class Actor;
struct ReferenceMethods {
  void *referenceMethods[139];
  NiAVObject *(*get3D)(TESObjectREFR *, bool);
};
class TESObjectREFR {
public:
  ReferenceMethods *methods;
  char formState[0x12];
  unsigned char formType;
  Actor *asActor() {
    return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0;
  }
};
enum BodyPart { Torso, Head1, Eye, LookAt, FlyGrab, Head2 };
extern NiAVObject *ActorUtils_GetBodyPart3D_Actor(const Actor &arActor, const BodyPart &arePart,
                                 bool abCheckFirst, bool abTarget);
extern NiAVObject *BSUtilities_GetObjectByName(NiAVObject *apScene,
                                 const BSFixedString &aName,
                                 bool bTestScenegraph, bool abDefer);
extern BSFixedString FixedStrings_strLookAtNode;
class BGSCameraShot {
public:
  char shotForm[0x64];
  int locationMode, targetMode;
};
extern void BGSCameraShot_SetCameraLocation(BGSCameraShot *, NiAVObject *);
extern void BGSCameraShot_SetCameraLocationRef(BGSCameraShot *, TESObjectREFR *);
extern void BGSCameraShot_SetCameraTarget(BGSCameraShot *, NiAVObject *);
extern void BGSCameraShot_SetCameraTargetRef(BGSCameraShot *, TESObjectREFR *);
class DialogueCameraState {
protected:
  void SetCameraLocationAndTarget(BGSCameraShot *, TESObjectREFR *,
                                  TESObjectREFR *);
};
// src: PC_PDB_2019 0x14083b4d0
void DialogueCameraState::SetCameraLocationAndTarget(
    BGSCameraShot *apCamera, TESObjectREFR *apLocationRef,
    TESObjectREFR *apTargetRef) {
  NiAVObject *location =
      apLocationRef ? apLocationRef->methods->get3D(apLocationRef, false) : 0;
  NiAVObject *locationTorso = 0, *locationHead = 0;
  if (location && apLocationRef) {
    Actor *actor = apLocationRef->asActor();
    if (actor) {
      locationTorso = ActorUtils_GetBodyPart3D_Actor(*actor, Torso, false, true);
      locationHead = ActorUtils_GetBodyPart3D_Actor(*actor, Head1, false, true);
    }
  }
  NiAVObject *target =
      apTargetRef ? apTargetRef->methods->get3D(apTargetRef, false) : 0;
  NiAVObject *targetTorso = 0, *targetHead = 0;
  if (target) {
    Actor *actor = apTargetRef ? apTargetRef->asActor() : 0;
    if (actor) {
      targetTorso = ActorUtils_GetBodyPart3D_Actor(*actor, Torso, false, true);
      targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, Head1, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, Eye, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, Head2, false, true);
      if (!targetHead)
        targetHead = ActorUtils_GetBodyPart3D_Actor(*actor, LookAt, false, true);
      if (!targetHead)
        targetHead = targetTorso;
    } else {
      targetHead = targetTorso =
          BSUtilities_GetObjectByName(target, FixedStrings_strLookAtNode, true, true);
    }
  }
  switch (apCamera->locationMode) {
  case 0:
    if (locationTorso)
      BGSCameraShot_SetCameraLocation(apCamera, locationTorso);
    else if (location)
      BGSCameraShot_SetCameraLocation(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  case 2:
    if (targetTorso)
      BGSCameraShot_SetCameraLocation(apCamera, targetTorso);
    else if (target)
      BGSCameraShot_SetCameraLocation(apCamera, target);
    else if (locationHead)
      BGSCameraShot_SetCameraLocation(apCamera, locationHead);
    else if (location)
      BGSCameraShot_SetCameraLocation(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  }
  switch (apCamera->targetMode) {
  case 0:
    if (locationHead)
      BGSCameraShot_SetCameraTarget(apCamera, locationHead);
    else if (location)
      BGSCameraShot_SetCameraTarget(apCamera, location);
    else
      BGSCameraShot_SetCameraLocationRef(apCamera, apLocationRef);
    break;
  case 2:
    if (targetHead)
      BGSCameraShot_SetCameraTarget(apCamera, targetHead);
    else if (target)
      BGSCameraShot_SetCameraTarget(apCamera, target);
    else if (apTargetRef)
      BGSCameraShot_SetCameraTargetRef(apCamera, apTargetRef);
    else
      BGSCameraShot_SetCameraTargetRef(apCamera, apLocationRef);
    break;
  }
}
}   // namespace ns_DialogueCameraState_SetCameraLocationAndTarget

// @f4 0x14083b800
namespace ns_DialogueCameraState_UseNextCamera {
class TESObjectREFR;
class TESConditionItem;

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* subject, TESObjectREFR* target) const;

    TESConditionItem* head;
};

enum CameraAction : int32_t {};

class BGSCameraShot {
public:
    bool IsInitialized() const;
    void FreeCamera();

    enum FlagBit {
        kForceFirstPerson = 3
    };

    uint8_t formFields[0x60];
    CameraAction action;
    uint8_t shotFields[0x8];
    uint32_t flags;
    uint8_t timingFields[0x10];
    float minimumDuration;
    uint8_t cameraFields[0x1c];
    TESCondition conditions;
};

typedef BSSimpleList<BGSCameraShot*> CameraShotList;

class BGSCameraPath {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* subject, TESObjectREFR* target);

    uint8_t formFields[0x20];
    TESCondition conditions;
    CameraShotList shots;
};

class PlayerCamera {
public:
    void Force1stPerson();
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BGSCameraPath* FailSafeCameraPath_DO_pForm;
extern bool btryFailSafe;

class DialogueCameraState {
protected:
    bool UseNextCamera();
    bool FindNewCameraList();

private:
    void ClearCameraPathFields()
    {
        currentShot = nullptr;
        shotTimeRemaining = 0.0f;
        minimumTimeRemaining = 0.0f;
        cameraPath = nullptr;
        cameraList = nullptr;
    }

    uint8_t thirdPersonState[0x138];
    float shotTimeRemaining;
    float minimumTimeRemaining;
    CameraShotList* cameraList;
    BGSCameraShot* currentShot;
    BGSCameraShot* previousShots[4];
    uint8_t cameraTargetFields[0x10];
    TESObjectREFR* conditionTarget;
    uint8_t participantFields[0x10];
    TESObjectREFR* conditionSubject;
    uint8_t dialogueFields[0x28];
    BGSCameraPath* cameraPath;
    CameraAction previousAction;
    CameraAction action;
};

// src: shared symbol map
bool DialogueCameraState::UseNextCamera()
{
    const TESCondition* pathConditions = cameraPath ? &cameraPath->conditions : nullptr;
    if (pathConditions && !pathConditions->IsTrue(conditionSubject, conditionTarget)) {
        FindNewCameraList();
    }

    CameraShotList* head = cameraList;
    const CameraAction shotAction = action;
    BGSCameraShot* lastShot = previousShots[shotAction];
    CameraShotList* entry = head;
    BGSCameraShot* nextShot = nullptr;
    bool switched = false;
    if (lastShot) {
        while (entry) {
            if (entry->m_item == lastShot) {
                entry = entry->m_pkNext;
                if (!entry) {
                    entry = head->m_pkNext;
                }
                if (entry) {
                    nextShot = entry->m_item;
                    if (nextShot && nextShot->action > shotAction) {
                        nextShot = nullptr;
                        entry = head;
                    }
                }
                goto skipUnavailableShots;
            }
            entry = entry->m_pkNext;
        }
        currentShot = nullptr;
    }

skipUnavailableShots:
    while (entry && nextShot &&
           (nextShot->action != action || !nextShot->conditions.IsTrue(conditionSubject, conditionTarget))) {
        entry = entry->m_pkNext;
        if (entry) {
            nextShot = entry->m_item;
        } else {
            entry = cameraList;
            nextShot = nullptr;
        }
    }

    if (!entry) {
        entry = cameraList;
    }
    if (entry) {
        BGSCameraShot* selectedShot;
        do {
            selectedShot = entry->m_item;
            if (selectedShot && selectedShot->action == action &&
                selectedShot->conditions.IsTrue(conditionSubject, conditionTarget)) {
                break;
            }
            entry = entry->m_pkNext;
            selectedShot = nullptr;
        } while (entry);

        if (selectedShot || (nextShot && nextShot->action == action)) {
            if (currentShot) {
                currentShot->FreeCamera();
                currentShot = nullptr;
            }
            currentShot = selectedShot ? selectedShot : nextShot;
            if (currentShot) {
                if (currentShot->minimumDuration > minimumTimeRemaining) {
                    minimumTimeRemaining = currentShot->minimumDuration;
                }
                const uint8_t shotFlags = static_cast<uint8_t>(currentShot->flags >> BGSCameraShot::kForceFirstPerson);
                if (shotFlags & 1) {
                    BSTSingletonSDMBase_pinstanceS_PlayerCamera->Force1stPerson();
                }
            }
            switched = true;
        }
    } else if (currentShot && !currentShot->IsInitialized()) {
        currentShot->FreeCamera();
        currentShot = nullptr;
    }

    if (!currentShot || currentShot->action != action) {
        BGSCameraPath* defaultPath = FailSafeCameraPath_DO_pForm;
        BGSCameraPath* savedPath = cameraPath;
        CameraShotList* savedList = cameraList;
        if (currentShot) {
            currentShot->FreeCamera();
        }
        if (btryFailSafe) {
            ClearCameraPathFields();
            if (!defaultPath) {
                goto rememberShot;
            }
            TESObjectREFR* target = conditionTarget;
            TESObjectREFR* subject = conditionSubject;
            btryFailSafe = false;
            cameraPath = defaultPath->GetCameraPathToPlay(subject, target);
            cameraList = &cameraPath->shots;
            if (UseNextCamera()) {
                currentShot->FreeCamera();
                cameraPath = savedPath;
                cameraList = savedList;
                switched = true;
            }
            btryFailSafe = true;
        } else {
            ClearCameraPathFields();
        }
    }

rememberShot:
    previousShots[action] = currentShot;
    return switched;
}
}   // namespace ns_DialogueCameraState_UseNextCamera

// @f4 0x14083bb00
namespace ns_DialogueCameraState_FindNewCameraList {
class Actor;
class BGSCameraShot;
class ImageSpaceModifierInstanceForm;
class NiNode;
class TESObjectREFR;

// src: PC_PDB_2019 0x14083bb00
template <class T>
class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object; // src: reasoned name for the stored pointer
};

// src: reasoned name for the path's embedded camera-shot list
class BGSCameraPath {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;

public:
    BSSimpleList<BGSCameraShot*> cameraShots;
};

// src: PC_PDB_2019 0x1404a21f0
class BGSCameraPathManager {
public:
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* primary, TESObjectREFR* target, float& maxTime);
};

// src: PC_PDB_2019 0x14124a520
class PlayerCamera {
public:
    void Force3rdPerson();
};

// src: reasoned name for the player object consulted before switching the camera
class PlayerCharacter {
public:
    virtual void Unk_000();
    virtual void Unk_008();
    virtual void Unk_010();
    virtual void Unk_018();
    virtual void Unk_020();
    virtual void Unk_028();
    virtual void Unk_030();
    virtual void Unk_038();
    virtual void Unk_040();
    virtual void Unk_048();
    virtual void Unk_050();
    virtual void Unk_058();
    virtual void Unk_060();
    virtual void Unk_068();
    virtual void Unk_070();
    virtual void Unk_078();
    virtual void Unk_080();
    virtual void Unk_088();
    virtual void Unk_090();
    virtual void Unk_098();
    virtual void Unk_0A0();
    virtual void Unk_0A8();
    virtual void Unk_0B0();
    virtual void Unk_0B8();
    virtual void Unk_0C0();
    virtual void Unk_0C8();
    virtual void Unk_0D0();
    virtual void Unk_0D8();
    virtual void Unk_0E0();
    virtual void Unk_0E8();
    virtual void Unk_0F0();
    virtual void Unk_0F8();
    virtual void Unk_100();
    virtual void Unk_108();
    virtual void Unk_110();
    virtual void Unk_118();
    virtual void Unk_120();
    virtual void Unk_128();
    virtual void Unk_130();
    virtual void Unk_138();
    virtual void Unk_140();
    virtual void Unk_148();
    virtual void Unk_150();
    virtual void Unk_158();
    virtual void Unk_160();
    virtual void Unk_168();
    virtual void Unk_170();
    virtual void Unk_178();
    virtual void Unk_180();
    virtual void Unk_188();
    virtual void Unk_190();
    virtual void Unk_198();
    virtual void Unk_1A0();
    virtual void Unk_1A8();
    virtual void Unk_1B0();
    virtual void Unk_1B8();
    virtual void Unk_1C0();
    virtual void Unk_1C8();
    virtual void Unk_1D0();
    virtual void Unk_1D8();
    virtual void Unk_1E0();
    virtual void Unk_1E8();
    virtual void Unk_1F0();
    virtual void Unk_1F8();
    virtual void Unk_200();
    virtual void Unk_208();
    virtual void Unk_210();
    virtual void Unk_218();
    virtual void Unk_220();
    virtual void Unk_228();
    virtual void Unk_230();
    virtual void Unk_238();
    virtual void Unk_240();
    virtual void Unk_248();
    virtual void Unk_250();
    virtual void Unk_258();
    virtual void Unk_260();
    virtual void Unk_268();
    virtual void Unk_270();
    virtual void Unk_278();
    virtual void Unk_280();
    virtual void Unk_288();
    virtual void Unk_290();
    virtual void Unk_298();
    virtual void Unk_2A0();
    virtual void Unk_2A8();
    virtual void Unk_2B0();
    virtual void Unk_2B8();
    virtual void Unk_2C0();
    virtual void Unk_2C8();
    virtual void Unk_2D0();
    virtual void Unk_2D8();
    virtual void Unk_2E0();
    virtual void Unk_2E8();
    virtual void Unk_2F0();
    virtual void Unk_2F8();
    virtual void Unk_300();
    virtual void Unk_308();
    virtual void Unk_310();
    virtual void Unk_318();
    virtual void Unk_320();
    virtual void Unk_328();
    virtual void Unk_330();
    virtual void Unk_338();
    virtual void Unk_340();
    virtual void Unk_348();
    virtual void Unk_350();
    virtual void Unk_358();
    virtual void Unk_360();
    virtual void Unk_368();
    virtual void Unk_370();
    virtual void Unk_378();
    virtual void Unk_380();
    virtual void Unk_388();
    virtual void Unk_390();
    virtual void Unk_398();
    virtual void Unk_3A0();
    virtual void Unk_3A8();
    virtual void Unk_3B0();
    virtual void Unk_3B8();
    virtual void Unk_3C0();
    virtual void Unk_3C8();
    virtual void Unk_3D0();
    virtual void Unk_3D8();
    virtual void Unk_3E0();
    virtual void Unk_3E8();
    virtual void Unk_3F0();
    virtual void Unk_3F8();
    virtual void Unk_400();
    virtual void Unk_408();
    virtual void Unk_410();
    virtual void Unk_418();
    virtual void Unk_420();
    virtual void Unk_428();
    virtual void Unk_430();
    virtual void Unk_438();
    virtual void Unk_440();
    virtual void Unk_448();
    virtual void Unk_450();
    virtual void Unk_458();
    virtual void Unk_460();
    virtual void Unk_468();
    virtual bool Unk_470();
};

extern "C" BGSCameraPathManager* pCameraPathManager;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

// src: PC_PDB_2019 0x14083bb00
class ThirdPersonState {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
};

// src: PC_PDB_2019 0x14083bb00
class DialogueCameraState : public ThirdPersonState {
protected:
    bool FindNewCameraList();

private:
    float fCameraTimer;
    float fCameraMinTimer;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    BGSCameraShot* pLastCameraA[4];
    ImageSpaceModifierInstanceForm* pImagespaceMod;
    NiPointer<Actor> spDialoguePlayer;
    NiPointer<TESObjectREFR> spDialogueTarget;
    NiPointer<TESObjectREFR> spDialogueSpeaker;
    NiPointer<TESObjectREFR> spDialogueListener;
    NiPointer<TESObjectREFR> spDialoguePrimary;
    NiPointer<TESObjectREFR> spDialogueEventCamRef;
    NiPointer<TESObjectREFR> spDialogueEventCamTargetRef;
    NiPointer<NiNode> spDialogueMidLookAt;
    NiPointer<NiNode> spDialogueMidGround;
    float fPlaybackTimer;
    float fNextSceneTimer;
    BGSCameraPath* pCameraPath;
    int eDialogueCameraAction;
    int eDialogueNewCameraAction;
    float fDialoguePathMaxTime;
    BGSCameraPath* pForceCameraPath;
};

// src: PC_PDB_2019 0x14083bb00
bool DialogueCameraState::FindNewCameraList()
{
    if (pForceCameraPath) {
        pCameraPath = pForceCameraPath;
    } else {
        pCameraPath = pCameraPathManager->GetCameraPathToPlay(spDialoguePrimary, spDialogueTarget, fDialoguePathMaxTime);
    }

    if (!pCameraPath && !pPlayer_2->Unk_470()) {
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->Force3rdPerson();
    }

    if (pCameraPath) {
        pCameraList = &pCameraPath->cameraShots;
    } else {
        pCameraList = nullptr;
    }
    return pCameraList != nullptr;
}
}   // namespace ns_DialogueCameraState_FindNewCameraList

// @f4 0x14083be80
namespace ns_DialogueCameraState_ClearCurrentCamera {
class ReleasedTarget;

// src: reasoned name. An object with a target at +0x148 and the fields cleared with it.
struct TargetCarrier {
    char unk000[0x138];
    void* targetData;          // 138
    void* targetExtra;         // 140
    ReleasedTarget* target;    // 148
    char unk150[0x78];
    void* cachedTarget;        // 1C8
};

void BGSCameraShot_FreeCamera(ReleasedTarget* target);  // lets the target go

// src: reasoned name. Lets the target go and clears it with its data; a full reset also clears the extra fields.
void DialogueCameraState_ClearCurrentCamera(TargetCarrier* carrier, bool full)
{
    if (carrier->target) {
        BGSCameraShot_FreeCamera(carrier->target);
    }
    carrier->target = 0;
    carrier->targetData = 0;
    if (full) {
        carrier->cachedTarget = 0;
        carrier->targetExtra = 0;
    }
}
}   // namespace ns_DialogueCameraState_ClearCurrentCamera

// @f4 0x14083bee0
namespace ns_DialogueCameraState_ClearData {
struct CameraRef {
  virtual ~CameraRef();
  virtual void deleteThis();
  long refs;
  void retain() { _InterlockedIncrement(&refs); }
  long release() {
    const long remaining = _InterlockedDecrement(&refs);
    if (!remaining)
      deleteThis();
    return remaining;
  }
};
struct HandleRef : CameraRef {
  void release() {
    if ((_InterlockedDecrement(&refs) & 0x3ff) == 0)
      deleteThis();
  }
};
struct CameraTarget {
  unsigned char form[32];
  HandleRef handle;
  void retain() { handle.retain(); }
  void release() { handle.release(); }
};
template <class T> struct CameraPointer {
  T *ptr;
  void set(T *value) {
    T *previous = ptr;
    if (previous != value) {
      if (value)
        value->retain();
      ptr = value;
      if (previous)
        previous->release();
    }
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &other) {
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
  }
};
extern const NiPoint3 NiPoint3_ZERO;
struct DialogueCameraState {
  void DialogueCameraState_ClearData();
  char cameraState[0x138];
  void *previousTarget, *currentTarget, *activeShot;
  char shotState[0x20];
  void *animation;
  CameraPointer<CameraTarget> actors[6];
  void *scene;
  CameraPointer<CameraRef> nodes[2];
  void *focus, *target, *subject, *transition, *speaker;
  unsigned shotIndex;
  float time, duration;
  NiPoint3 from, to;
  char tracking[12];
  bool active, enabled, pending;
  char modes[2];
  bool transitioning;
};
struct PlayerCamera {
  char state[0x1a9];
  bool refresh;
};
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern void *spInputLayer;
extern int MemoryManager_Instance_uiinitFence, iInputLayerID_2;
extern bool bPlayerInputThisFrame, bDialgoueCameraPlayShootCameras_uValue_str;
extern float fPlayerControlsTimer;
struct MemoryManager {
  void UpdateInitState(int *);
  void Deallocate(void *, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void BGSCameraShot_FreeCamera(void *);
extern int BSInputEnableLayer_DecRef(void *);
extern void ImageSpaceModifierInstance_Stop(void *);
void DialogueCameraState::DialogueCameraState_ClearData() {
  this->speaker = 0;
  this->subject = 0;
  if (this->activeShot)
    BGSCameraShot_FreeCamera(this->activeShot);
  this->actors[0].set(0);
  this->actors[1].set(0);
  this->actors[2].set(0);
  this->actors[3].set(0);
  this->actors[4].set(0);
  this->actors[5].set(0);
  this->nodes[0].set(0);
  this->nodes[1].set(0);
  this->target = 0;
  this->currentTarget = 0;
  this->activeShot = 0;
  this->previousTarget = 0;
  this->focus = 0;
  this->from = NiPoint3_ZERO;
  this->to = NiPoint3_ZERO;
  void *shot = spInputLayer;
  if (shot) {
    spInputLayer = 0;
    if (!BSInputEnableLayer_DecRef(shot)) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
      MemoryManager_Instance_cbuffer.Deallocate(shot, false);
    }
  }
  iInputLayerID_2 = 0x7fffffff;
  bPlayerInputThisFrame = false;
  fPlayerControlsTimer = 0;
  if (this->animation) {
    ImageSpaceModifierInstance_Stop(this->animation);
    this->animation = 0;
  }
  this->time = 0;
  this->duration = 0;
  this->active = false;
  this->enabled = bDialgoueCameraPlayShootCameras_uValue_str;
  this->pending = false;
  this->transitioning = false;
  BSTSingletonSDMBase_pinstanceS_PlayerCamera->refresh = true;
}
}   // namespace ns_DialogueCameraState_ClearData

// @f4 0x14083c1c0
namespace ns_DialogueCameraState_StartCameraImagespaceMod {
struct Node { char pad[0x24]; uint32_t flags; };
struct Inner { char pad[0x58]; void* handle; };

struct Owner {
    char pad0[0x148];
    Inner* inner;
    char pad1[0x170 - 0x150];
    Node* node;

    void DialogueCameraState_StartCameraImagespaceMod(void* arg);
};


extern float fVATSImageSpaceTransitionTime_uValue_str;

void ImageSpaceModifierInstanceForm_StartTransition(Node* node, void* handle, float a, float b, void* arg);
Node* ImageSpaceModifierInstanceForm_Trigger(void* handle, float a, void* arg);

static Node* CreateNode(void* handle, void* arg)
{
    return ImageSpaceModifierInstanceForm_Trigger(handle, 1.0f, arg);
}
void Owner::DialogueCameraState_StartCameraImagespaceMod(void* arg)
{
    if (node) {
        ImageSpaceModifierInstanceForm_StartTransition(node, inner->handle, fVATSImageSpaceTransitionTime_uValue_str, 1.0f, arg);
    } else {
        node = CreateNode(inner->handle, arg);
        if (node)
            node->flags |= 1;
    }
}
}   // namespace ns_DialogueCameraState_StartCameraImagespaceMod

// @f4 0x14083c380
namespace ns_DialogueCameraState_UpdatePlayerInput {
// src: reasoned name
struct Vec3 {
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

// src: reasoned name
struct Actor {
    unsigned char pad00[0xc0];
    float pitch;      // 0xc0
    float yaw;        // 0xc4
    unsigned char padC8[0x20c - 0xc8];
    float x;          // 0x20c
    float y;          // 0x210
    float z;          // 0x214
};

extern "C" Vec3* Actor_GetLocationOnActor(void* apObject);
extern "C" void PlayerCharacter_StopDialogueCamera(void* apObject, bool aFirst, bool aSecond);
extern "C" void* pPlayer_2;
extern "C" unsigned char bPlayerInputThisFrame;
extern float fDialogueCameraPlayerPosDeltaExit_uValue_str;
extern float fDialogueCameraPlayerRotDeltaExit_uValue_str;
extern float DEG_TO_RAD_DialogueCameraState;

// src: reasoned name
inline float Abs(float value)
{
    return value < 0.0f ? -value : value;
}

// src: reasoned name
void DialogueCameraState_UpdatePlayerInput(Actor* self)
{
    Vec3* pTarget = Actor_GetLocationOnActor(pPlayer_2);
    float dx = self->x - pTarget->x;
    float dy = self->y - pTarget->y;
    float dz = self->z - pTarget->z;
    float limit = fDialogueCameraPlayerPosDeltaExit_uValue_str * fDialogueCameraPlayerPosDeltaExit_uValue_str;

    if (dx * dx + dy * dy + dz * dz > limit)
        PlayerCharacter_StopDialogueCamera(pPlayer_2, false, false);

    float angle = DEG_TO_RAD_DialogueCameraState * fDialogueCameraPlayerRotDeltaExit_uValue_str;
    if (Abs(self->yaw) > angle || Abs(self->pitch) > angle)
        PlayerCharacter_StopDialogueCamera(pPlayer_2, bPlayerInputThisFrame == 0, false);
}
}   // namespace ns_DialogueCameraState_UpdatePlayerInput

// @f4 0x14083ce70
namespace ns_DialogueCameraState_lambda_e5903311_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t DialogueCameraState_lambda_e5903311_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_e5903311_operator_call

// @f4 0x14083cea0
namespace ns_DialogueCameraState_lambda_c6182fc8_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t DialogueCameraState_lambda_c6182fc8_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_c6182fc8_operator_call

// @f4 0x14083cec0
namespace ns_DialogueCameraState_lambda_d4b35411_operator_call {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor functor template). Calls the object's slot 6 virtual when there
// is an object, and asks for the next one; the functor itself is unused.
struct SlotSixVisitor {
    uint32_t DialogueCameraState_lambda_d4b35411_operator_call(SlotSixObject* object) const;
};

uint32_t SlotSixVisitor::DialogueCameraState_lambda_d4b35411_operator_call(SlotSixObject* object) const
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_d4b35411_operator_call

// @f4 0x14083cef0
namespace ns_DialogueCameraState_lambda_d4b35411_helper_func_cdecl {
// src: reasoned name. An object whose virtual function at slot 6 is the one the walk calls.
class SlotSixObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Slot06();  // slot 6
};

// src: reasoned name (one instance of a visitor template). Calls the object's slot 6 virtual when there is an
// object, and asks for the next one.
uint32_t DialogueCameraState_lambda_d4b35411_helper_func_cdecl(SlotSixObject* object)
{
    if (object) {
        object->Slot06();
    }
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_d4b35411_helper_func_cdecl

// @f4 0x14083cf30
namespace ns_DialogueCameraState_lambda_254be112_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DialogueCameraState_lambda_254be112_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DialogueCameraState_lambda_254be112_operator_call

// @f4 0x14083cfb0
namespace ns_DialogueCameraState_lambda_1daed4a8_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool DialogueCameraState_lambda_1daed4a8_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_DialogueCameraState_lambda_1daed4a8_operator_call

// @f4 0x14083d060
namespace ns_DialogueCameraState_lambda_18948491_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool DialogueCameraState_lambda_18948491_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_DialogueCameraState_lambda_18948491_operator_call

// @f4 0x14083d080
namespace ns_DialogueCameraState_lambda_18948491_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool DialogueCameraState_lambda_18948491_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_DialogueCameraState_lambda_18948491_helper_func_cdecl

// @f4 0x14083d0d0
namespace ns_DialogueCameraState_lambda_6ba8fdd5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DialogueCameraState_lambda_6ba8fdd5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_DialogueCameraState_lambda_6ba8fdd5_operator_call

// @f4 0x14083d120
namespace ns_DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl {
// DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl: visitor body. Queues the visited object with the manager when its state bits
// (28-30) say state 1 or 2. Returns true to keep visiting.

struct StatefulObject
{
    unsigned char pad00[0xc];
    volatile unsigned int stateFlags;
};

struct ObjectQueue
{
    void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(StatefulObject* a_object);
};

struct ObjectManager
{
    unsigned char pad000[0x100];
    ObjectQueue queue;
};

extern ObjectManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

inline void QueueIfPending(StatefulObject* a_object, ObjectManager* a_manager)
{
    unsigned int state = a_object->stateFlags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        a_manager->queue.BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(a_object);
        state = a_object->stateFlags;
    }
}

bool DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl(StatefulObject** a_object)
{
    QueueIfPending(*a_object, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_DialogueCameraState_lambda_6ba8fdd5_helper_func_cdecl

// @f4 0x14083d1e0
namespace ns_DialogueCameraState_lambda_aa89d414_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int DialogueCameraState_lambda_aa89d414_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_aa89d414_operator_call

// @f4 0x14083d220
namespace ns_DialogueCameraState_lambda_ff38ce62_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t DialogueCameraState_lambda_ff38ce62_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_ff38ce62_operator_call

// @f4 0x14083d260
namespace ns_DialogueCameraState_lambda_85c25bac_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int DialogueCameraState_lambda_85c25bac_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_DialogueCameraState_lambda_85c25bac_operator_call

// @f4 0x14083d2a0
namespace ns_ThirdPersonState_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* ThirdPersonState_vftable;
extern "C" void* BSInputEventUser_vftable;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct ThirdPersonState {
    void* vtable;
    uint8_t unk08[0xC0];
    void* unkC8;
    uint8_t unkD0[0x10];
    RefCounted* unkE0;
};

extern "C" void ThirdPersonState_dtor(ThirdPersonState* self)
{
    self->vtable = &ThirdPersonState_vftable;
    RefCounted* ref = self->unkE0;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            reinterpret_cast<void(*)(RefCounted*)>(ref->vtable[1])(ref);
        }
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0xC8);
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_ThirdPersonState_dtor

// @f4 0x14083d2f0
namespace ns_BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer {
class Counted
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target
{
    char pad00[0x20];
    Counted counted;  // 0x20
};

struct Ref
{
    Ref* BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer(Ref* source);

    Target* ptr;
};

Ref* Ref::BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer(Ref* source)
{
    Target* newObj = source->ptr;
    Target* old = ptr;
    if (old != newObj)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->counted.refCount);
        ptr = newObj;
        if (old)
        {
            Counted* c = &old->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
        }
    }
    return this;
}
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_TESObjectREFR_NiPointer

// @f4 0x14083d340
namespace ns_DialogueCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialogueCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialogueCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_DialogueCameraState_scalar_deleting_dtor

// @f4 0x14083d3a0
namespace ns_ThirdPersonState_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xc0];
    unsigned char mc8; // +0xc8
    uint8_t padc9[0x17];
    Object2* me0; // +0xe0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char ThirdPersonState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ThirdPersonState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = ThirdPersonState_vftable;
    if (apArg1->me0 != 0)
    {
        Object2* value = apArg1->me0;
        if (_InterlockedDecrement((long*)&apArg1->me0->m8) == 0)
        {
            value->vf1(apArg2);
        }
    }
    BSFixedString_dtor(&apArg1->mc8);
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
}   // namespace ns_ThirdPersonState_scalar_deleting_dtor

// @f4 0x14083d480
namespace ns_UserEvents_QBack {
extern int UserEvents_QBack_local_static_guard;
extern unsigned char UserEvents_QBack_BackStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QBack_BackStr();

void* UserEvents_QBack()
{
    if ((UserEvents_QBack_local_static_guard & 1) == 0)
    {
        UserEvents_QBack_local_static_guard = UserEvents_QBack_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QBack_BackStr, "Back");
        atexit_atonexit(atexit_UserEvents_QBack_BackStr);
    }
    return UserEvents_QBack_BackStr;
}
}   // namespace ns_UserEvents_QBack

// @f4 0x14083d4f0
namespace ns_UserEvents_QForward {
extern int UserEvents_QForward_local_static_guard;
extern unsigned char UserEvents_QForward_ForwardStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QForward_ForwardStr();

void* UserEvents_QForward()
{
    if ((UserEvents_QForward_local_static_guard & 1) == 0)
    {
        UserEvents_QForward_local_static_guard = UserEvents_QForward_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QForward_ForwardStr, "Forward");
        atexit_atonexit(atexit_UserEvents_QForward_ForwardStr);
    }
    return UserEvents_QForward_ForwardStr;
}
}   // namespace ns_UserEvents_QForward

// @f4 0x14083d5a0
namespace ns_UserEvents_QLook {
struct FixedString
{
    const char* text;
};

extern FixedString UserEvents_QLook_LookStr;
extern uint32_t UserEvents_QLook_local_static_guard;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_UserEvents_QLook_LookStr();

const FixedString* UserEvents_QLook()
{
    if ((UserEvents_QLook_local_static_guard & 1) == 0)
    {
        UserEvents_QLook_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QLook_LookStr, "Look");
        atexit_atonexit(atexit_UserEvents_QLook_LookStr);
    }
    return &UserEvents_QLook_LookStr;
}
}   // namespace ns_UserEvents_QLook

// @f4 0x14083d630
namespace ns_UserEvents_QMove {
extern int UserEvents_QMove_local_static_guard;
extern unsigned char UserEvents_QMove_MoveStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QMove_MoveStr();

void* UserEvents_QMove()
{
    if ((UserEvents_QMove_local_static_guard & 1) == 0)
    {
        UserEvents_QMove_local_static_guard = UserEvents_QMove_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QMove_MoveStr, "Move");
        atexit_atonexit(atexit_UserEvents_QMove_MoveStr);
    }
    return UserEvents_QMove_MoveStr;
}
}   // namespace ns_UserEvents_QMove

// @f4 0x14083d6b0
namespace ns_UserEvents_QStrafeLeft {
extern int UserEvents_QStrafeLeft_local_static_guard;
extern unsigned char UserEvents_QStrafeLeft_StrafeLeftStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QStrafeLeft_StrafeLeftStr();

void* UserEvents_QStrafeLeft()
{
    if ((UserEvents_QStrafeLeft_local_static_guard & 1) == 0)
    {
        UserEvents_QStrafeLeft_local_static_guard = UserEvents_QStrafeLeft_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QStrafeLeft_StrafeLeftStr, "StrafeLeft");
        atexit_atonexit(atexit_UserEvents_QStrafeLeft_StrafeLeftStr);
    }
    return UserEvents_QStrafeLeft_StrafeLeftStr;
}
}   // namespace ns_UserEvents_QStrafeLeft

// @f4 0x14083d710
namespace ns_UserEvents_QStrafeRight {
extern int UserEvents_QStrafeRight_local_static_guard;
extern unsigned char UserEvents_QStrafeRight_StrafeRightStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QStrafeRight_StrafeRightStr();

void* UserEvents_QStrafeRight()
{
    if ((UserEvents_QStrafeRight_local_static_guard & 1) == 0)
    {
        UserEvents_QStrafeRight_local_static_guard = UserEvents_QStrafeRight_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QStrafeRight_StrafeRightStr, "StrafeRight");
        atexit_atonexit(atexit_UserEvents_QStrafeRight_StrafeRightStr);
    }
    return UserEvents_QStrafeRight_StrafeRightStr;
}
}   // namespace ns_UserEvents_QStrafeRight

// @f4 0x14083d780
namespace ns_UserEvents_QTogglePOV {
extern int UserEvents_QTogglePOV_local_static_guard;
extern unsigned char UserEvents_QTogglePOV_TogglePOVStr[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_UserEvents_QTogglePOV_TogglePOVStr();

void* UserEvents_QTogglePOV()
{
    if ((UserEvents_QTogglePOV_local_static_guard & 1) == 0)
    {
        UserEvents_QTogglePOV_local_static_guard = UserEvents_QTogglePOV_local_static_guard | 1;
        BSFixedString_ctor_char(UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
        atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }
    return UserEvents_QTogglePOV_TogglePOVStr;
}
}   // namespace ns_UserEvents_QTogglePOV

// @f4 0x142a6eb40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState

// @f4 0x142a6eb70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialogueCameraState {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialogueCameraState()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_DialogueCameraState

// @f4 0x142a6eb80
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_DialogueCameraState {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_DialogueCameraState

// @f4 0x142a6ebd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState

// @f4 0x142a6ebe0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState

// @f4 0x142a6ebf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState

// @f4 0x142a6ec00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState

// @f4 0x142a6ec10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState

// @f4 0x142a6ec20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState

// @f4 0x142a6ec30
namespace ns_init_DEG_15_DialogueCameraState {
extern float DEG_1_DialogueCameraState;
extern float DEG_15_DialogueCameraState;

// Derives one global setting from another at startup.
void init_DEG_15_DialogueCameraState()
{
    DEG_15_DialogueCameraState = DEG_1_DialogueCameraState * 15.0f;
}
}   // namespace ns_init_DEG_15_DialogueCameraState

// @f4 0x142a6ec50
namespace ns_init_DEG_1_DialogueCameraState {
extern float DEG_TO_RAD_DialogueCameraState;
extern float DEG_1_DialogueCameraState;

void init_DEG_1_DialogueCameraState()
{
    DEG_1_DialogueCameraState = DEG_TO_RAD_DialogueCameraState;
}
}   // namespace ns_init_DEG_1_DialogueCameraState

// @f4 0x142a6ec70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DialogueCameraState {
extern unsigned char EmptyIdentifierSC_DialogueCameraState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_DialogueCameraState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_DialogueCameraState, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_DialogueCameraState

// @f4 0x142a6ee00
namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueCameraState {
extern float fHk2BSScaleSC_DialogueCameraState;
extern float fBS2HkScaleSC_DialogueCameraState;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_DialogueCameraState()
{
    fBS2HkScaleSC_DialogueCameraState = 1.0f / fHk2BSScaleSC_DialogueCameraState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_DialogueCameraState

// @f4 0x142a6f590
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueCameraState {
extern float DEG_15_DialogueCameraState;
extern float fMaxAngleToConsiderForwardC_DialogueCameraState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueCameraState()
{
    fMaxAngleToConsiderForwardC_DialogueCameraState = DEG_15_DialogueCameraState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_DialogueCameraState

// @f4 0x142a6f5b0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState {
extern float DEG_15_DialogueCameraState;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState = DEG_15_DialogueCameraState;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_DialogueCameraState

// @f4 0x142a6f5d0
namespace ns_init_Movement_Constants_fSmallAngleS_DialogueCameraState {
extern float DEG_1_DialogueCameraState;
extern float fSmallAngleS_DialogueCameraState;

void init_Movement_Constants_fSmallAngleS_DialogueCameraState()
{
    fSmallAngleS_DialogueCameraState = DEG_1_DialogueCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_DialogueCameraState

// @f4 0x142a6f5f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueCameraState {
extern float DEG_1_DialogueCameraState;
extern float fSmallAngleSpeedS_DialogueCameraState;

void init_Movement_Constants_fSmallAngleSpeedS_DialogueCameraState()
{
    fSmallAngleSpeedS_DialogueCameraState = DEG_1_DialogueCameraState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_DialogueCameraState

// @f4 0x142a6f610
namespace ns_init_spInputLayer_DialogueCameraState {
void atexit_spInputLayer_DialogueCameraState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_spInputLayer_DialogueCameraState()
{
    atexit_atonexit(atexit_spInputLayer_DialogueCameraState);
}
}   // namespace ns_init_spInputLayer_DialogueCameraState

// @f4 0x142a6f620
namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueCameraState {
extern float fBS2HkScaleSC_DialogueCameraState;
extern float vBS2HkScaleSC_DialogueCameraState;
extern float vBS2HkScaleSC_m128_f32_1_DialogueCameraState;
extern float vBS2HkScaleSC_m128_f32_2_DialogueCameraState;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_DialogueCameraState()
{
    vBS2HkScaleSC_DialogueCameraState = fBS2HkScaleSC_DialogueCameraState;
    vBS2HkScaleSC_m128_f32_1_DialogueCameraState = fBS2HkScaleSC_DialogueCameraState;
    vBS2HkScaleSC_m128_f32_2_DialogueCameraState = fBS2HkScaleSC_DialogueCameraState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_DialogueCameraState

// @f4 0x142a6f650
namespace ns_init_bhkConvert_vHk2BSScaleSC_DialogueCameraState {
extern float fHk2BSScaleSC_DialogueCameraState;
extern float vHk2BSScaleSC_DialogueCameraState;
extern float vHk2BSScaleSC_m128_f32_1_DialogueCameraState;
extern float vHk2BSScaleSC_m128_f32_2_DialogueCameraState;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_DialogueCameraState()
{
    vHk2BSScaleSC_DialogueCameraState = fHk2BSScaleSC_DialogueCameraState;
    vHk2BSScaleSC_m128_f32_1_DialogueCameraState = fHk2BSScaleSC_DialogueCameraState;
    vHk2BSScaleSC_m128_f32_2_DialogueCameraState = fHk2BSScaleSC_DialogueCameraState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_DialogueCameraState

// @f4 0x142bc39c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DialogueCameraState

// @f4 0x142bc3a20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_DialogueCameraState

// @f4 0x142bc3a30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_DialogueCameraState

// @f4 0x142bc3a40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_DialogueCameraState

// @f4 0x142bc3a50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_DialogueCameraState

// @f4 0x142bc3a60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_DialogueCameraState

// @f4 0x142bc3a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_DialogueCameraState

// @f4 0x142bc3a80
namespace ns_atexit_UserEvents_QBack_BackStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QBack_BackStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QBack_BackStr() { BSFixedString_dtor(&UserEvents_QBack_BackStr); }
}   // namespace ns_atexit_UserEvents_QBack_BackStr

// @f4 0x142bc3a90
namespace ns_atexit_UserEvents_QForward_ForwardStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QForward_ForwardStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QForward_ForwardStr() { BSFixedString_dtor(&UserEvents_QForward_ForwardStr); }
}   // namespace ns_atexit_UserEvents_QForward_ForwardStr

// @f4 0x142bc3aa0
namespace ns_atexit_UserEvents_QLook_LookStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QLook_LookStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QLook_LookStr() { BSFixedString_dtor(&UserEvents_QLook_LookStr); }
}   // namespace ns_atexit_UserEvents_QLook_LookStr

// @f4 0x142bc3ab0
namespace ns_atexit_UserEvents_QMove_MoveStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QMove_MoveStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QMove_MoveStr() { BSFixedString_dtor(&UserEvents_QMove_MoveStr); }
}   // namespace ns_atexit_UserEvents_QMove_MoveStr

// @f4 0x142bc3ac0
namespace ns_atexit_UserEvents_QStrafeLeft_StrafeLeftStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QStrafeLeft_StrafeLeftStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QStrafeLeft_StrafeLeftStr() { BSFixedString_dtor(&UserEvents_QStrafeLeft_StrafeLeftStr); }
}   // namespace ns_atexit_UserEvents_QStrafeLeft_StrafeLeftStr

// @f4 0x142bc3ad0
namespace ns_atexit_UserEvents_QStrafeRight_StrafeRightStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QStrafeRight_StrafeRightStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QStrafeRight_StrafeRightStr() { BSFixedString_dtor(&UserEvents_QStrafeRight_StrafeRightStr); }
}   // namespace ns_atexit_UserEvents_QStrafeRight_StrafeRightStr

// @f4 0x142bc3ae0
namespace ns_atexit_UserEvents_QTogglePOV_TogglePOVStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UserEvents_QTogglePOV_TogglePOVStr;
void BSFixedString_dtor(void *object);

void atexit_UserEvents_QTogglePOV_TogglePOVStr() { BSFixedString_dtor(&UserEvents_QTogglePOV_TogglePOVStr); }
}   // namespace ns_atexit_UserEvents_QTogglePOV_TogglePOVStr

// @f4 0x142bc4030
namespace ns_atexit_spInputLayer_DialogueCameraState {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* spInputLayer;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
uint32_t BSInputEnableLayer_DecRef(void*);

void atexit_spInputLayer_DialogueCameraState()
{
    void* value = spInputLayer;
    if (value != 0) {
        if (BSInputEnableLayer_DecRef(value) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
}
}   // namespace ns_atexit_spInputLayer_DialogueCameraState
