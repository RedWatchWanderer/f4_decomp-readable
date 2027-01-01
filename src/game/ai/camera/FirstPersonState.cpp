// Functions of game/ai/camera/FirstPersonState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MagicTarget.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <cstring>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <stdint.h>
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/BGSEquipIndex.h"
#include "NiAVObject.h"
#include "shared/Form.h"
#include "types/NiExtraDataContainer.h"
#include "types/NiCamera.h"
#include "types/NiNode.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"

// @f4 0x141242ff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FirstPersonState_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FirstPersonState_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_FirstPersonState_lambda_3917b636_operator_call

// @f4 0x141243040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FirstPersonState_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FirstPersonState_lambda_4b841932_operator_call

// @f4 0x1412430b0  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int FirstPersonState_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x141243110  bsmain/Setting.h:728
// FirstPersonState_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t FirstPersonState_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::FirstPersonState_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *bres &= __this->Unk04(a_item);
    }
    return 1;
}

// @f4 0x141243150  game/ai/camera/FirstPersonState.cpp:94
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void FirstPersonState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::FirstPersonState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}

// @f4 0x141243170  game/ai/camera/FirstPersonState.cpp:98
namespace ns_FirstPersonState_Begin {
struct Point3
{
    float x;
    float y;
    float z;
    void Set(const float& newX, const float& newY, const float& newZ)
    {
        x = newX;
        y = newY;
        z = newZ;
    }
};

struct PlayerCharacter
{
    uint8_t referenceState[0xd0];
    Point3 position;
};

struct CameraEffects;
extern CameraEffects* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern PlayerCharacter* pPlayer;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void PlayerCamera_RestoreCollidedActorFade(CameraEffects* effects);
void PlayerCharacter_Show1stPerson(PlayerCharacter* player, bool enabled);

struct FirstPersonState
{
    uint8_t cameraBase[0x28];
    Point3 LastPosition;
    Point3 LastFrameSpringVelocity;
    uint8_t movementState[0x3c];
    float DampeningWeight;
    bool bCameraOverride;
    bool bCameraPitchOverride;

    void FirstPersonState_Begin();
};

void FirstPersonState::FirstPersonState_Begin()
{
    PlayerCamera_RestoreCollidedActorFade(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
    PlayerCharacter_Show1stPerson(pPlayer, true);
    bCameraPitchOverride = false;
    memcpy(&LastPosition, &pPlayer->position, sizeof(LastPosition));

    LastFrameSpringVelocity.Set(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    DampeningWeight = 1.0f;
}
}   // namespace ns_FirstPersonState_Begin

// @f4 0x141243200  game/ai/camera/FirstPersonState.cpp:114
namespace ns_FirstPersonState_End {
struct FirstPersonState;

struct FirstPersonState
{
	char pad00[0x18];
	unsigned __int64 rCamera;
};

void PlayerCamera_SetFOVAdjust(unsigned __int64, float, float);

void FirstPersonState_End(FirstPersonState* apThis)
{
	PlayerCamera_SetFOVAdjust(apThis->rCamera, 0.0f, 0.0f);
}
}   // namespace ns_FirstPersonState_End

// @f4 0x141243ad0  game/ai/camera/FirstPersonState.cpp:305
// src: modding community (NiQuaternion: four floats)
struct CameraQuaternion {
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: modding community (NiMatrix3: three rows of three floats)
struct CameraMatrix3 {
#if defined(__clang__) && defined(_WIN32)
    alignas(16) float entry[3][4];
#else
    float entry[3][3];
#endif
};

extern CameraQuaternion NiQuaternion_IDENTITY;  // the identity rotation
void NiMatrix3_ToEulerAnglesZXY(void* matrix, float* x, float* y, float* z) throw();                 // NiMatrix3::ToEulerAnglesXYZ (Gamebryo name)
void NiMatrix3_FromEulerAnglesZXY(CameraMatrix3* matrix, float x, float y, float z) throw();           // NiMatrix3::FromEulerAnglesXYZ (Gamebryo name)
void NiQuaternion_FromRotation(CameraQuaternion* rotation, const CameraMatrix3* matrix) throw();    // NiQuaternion::FromRotation (Gamebryo name)

// src: reasoned layout from this function: the first-person node (its rotation at +0x70)
struct FirstPersonNode {
    uint8_t unk00[0x70];
    uint8_t m_kWorld_m_Rotate[0x30];
};

// src: RTTI (.?AVFirstPersonState@@, a TESCameraState); fields from this function
struct FirstPersonStateRotationView {
    uint8_t unk00[0x50];
    FirstPersonNode* p1stPersonCameraObj;   // 50
    uint8_t unk58[8];
    float fSittingRotation;             // 60 (added to the first angle)
    float fSittingPitch;             // 64 (added to the second angle)
};

// src: RTTI (slot 12 of FirstPersonState's vtable). Gives the node's rotation with
// the state's two angle offsets added, or the identity rotation without a node.
void FirstPersonState_GetRotation(FirstPersonStateRotationView* state, CameraQuaternion* arRotation)
{
    if (state->p1stPersonCameraObj) {
        float x;
        float y;
        float froll;
        y = 0.0f;
        froll = 0.0f;
        x = 0.0f;
        NiMatrix3_ToEulerAnglesZXY(state->p1stPersonCameraObj->m_kWorld_m_Rotate, &x, &y, &froll);
        x += state->fSittingRotation;
        y += state->fSittingPitch;
        CameraMatrix3 matrix;
        NiMatrix3_FromEulerAnglesZXY(&matrix, x, y, froll);
        NiQuaternion_FromRotation(arRotation, &matrix);
    } else {
        *arRotation = NiQuaternion_IDENTITY;
    }
}

// @f4 0x141243ba0  game/ai/camera/FirstPersonState.cpp:369
namespace ns_FirstPersonState_GetTranslation {
// FirstPersonState::GetTranslation: the first-person camera's position: the world position of its camera node minus
// the camera's current offset (GetGeometryOffset), or the origin when there is no camera node.
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the GetTranslation slot of
// FirstPersonState's vtable)


extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// A scene graph object; only its world position is used here.  src: modding community (NiAVObject's world transform)
struct NiAVObject {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t m_kName;  // 10
    uint64_t m_spControllers;  // 18
    uint64_t pExtra;  // 20
    uint64_t m_pkParent;  // 28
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
    NiPoint3 m_kWorld_m_Translate;  // A0
};

// The first-person camera state.  src: RTTI
class FirstPersonState {
public:
    void GetGeometryOffset(NiPoint3& a_offset) const;  // the camera's current offset
    void GetTranslation(NiPoint3& a_translation) const;

    uint64_t              unk00;         // 00
    uint64_t              unk08;         // 08
    uint64_t              unk10;         // 10
    uint64_t              rCamera;         // 18
    uint64_t              unk20;         // 20
    uint64_t              unk28;         // 28
    uint64_t              unk30;         // 30
    uint64_t              unk38;         // 38
    uint64_t              unk40;         // 40
    uint64_t              unk48;         // 48
    NiAVObject* p1stPersonCameraObj;    // 50
};

void FirstPersonState::GetTranslation(NiPoint3& arTranslation) const
{
    if (p1stPersonCameraObj) {
        arTranslation = p1stPersonCameraObj->m_kWorld_m_Translate;
        NiPoint3 offset;
        GetGeometryOffset(offset);
        arTranslation -= offset;
    } else {
        arTranslation.x = NiPoint3_ZERO.x;
        arTranslation.y = NiPoint3_ZERO.y;
        arTranslation.z = NiPoint3_ZERO.z;
    }
}
}   // namespace ns_FirstPersonState_GetTranslation

// @f4 0x141243c40  game/ai/camera/FirstPersonState.cpp:464
namespace ns_FirstPersonState_Init3D {
class NiNode;

// src: PC_PDB_2019 (NiRTTI: the class name and the base class's RTTI)
class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

// src: PC_PDB_2019 (NiObject: GetRTTI and the IsNode pair follow the NiRefObject slots)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    NiObject* DynamicCast(const NiRTTI* pkRTTI) const
    {
        if (!pkRTTI)
            return 0;
        return IsKindOf(pkRTTI) ? (NiObject*)this : 0;
    }
    static NiObject* DynamicCast(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        return pkObject ? pkObject->DynamicCast(pkRTTI) : 0;
    }
};

class NiTimeController;
class NiObjectNET : public NiObject
{
public:
    BSFixedString m_kName;   // 0x10
    NiTimeController* m_spControllers;   // 0x18
    NiExtraDataContainer* pExtra;     // 0x20
};

// src: PC_PDB_2019 (NiMatrix3: three rows of four floats)
class NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& arOther) { Set(arOther.x, arOther.y, arOther.z, arOther.w); return *this; }
    void Set(float afX, float afY, float afZ, float afW) { x = afX; y = afY; z = afZ; w = afW; }

    float x, y, z, w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 (NiTransform: rotation, translation, scale)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;   // 0x00
    NiPoint3 m_Translate; // 0x30
    float m_fScale;       // 0x3c
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;     // 0x28
    NiTransform m_kLocal;   // 0x30
};


extern const NiMatrix3 NiMatrix3_IDENTITY;   // the identity rotation (no map name)
extern const NiRTTI NiCamera_ms_RTTI;      // the camera RTTI (no map name)
extern const BSFixedString FixedStrings_strCameraControlNode;   // the first-person FOV node's name (no map name)

// src: PC_PDB_2019 (NiNode: the child array NiTObjectArray<NiPointer<NiAVObject> > at 0x120)
class NiNode : public NiAVObject
{
public:
    unsigned int GetArrayCount() const { return m_usSize; }
    NiAVObject* GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    char cPad070[0xb0];
    void* m_kChildren_vtbl;     // 0x120
    NiAVObject** m_pBase;       // 0x128
    unsigned short m_usMaxSize; // 0x130
    unsigned short m_usSize;    // 0x132
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abTryShortName, bool abSearchChildren);
};

class TESCameraState
{
public:
    virtual ~TESCameraState();

    char cPad008[0x20];
};

class FirstPersonState : public TESCameraState
{
public:
    void Init3D(NiAVObject& ar3DRoot, NiAVObject* apCameraParent);

    NiPoint3 LastPosition;             // 0x28
    NiPoint3 LastFrameSpringVelocity;  // 0x34
    NiPoint3 DampeningOffset;          // 0x40
    NiAVObject* p1stPersonCameraObj;   // 0x50
    NiNode* p1stPersonFOVControl;      // 0x58
};

// src: PC_PDB_2019 0x141243c40
void FirstPersonState::Init3D(NiAVObject& ar3DRoot, NiAVObject* apCameraParent)
{
    NiAVObject* pcameraControlObj = BSUtilities::GetObjectByName(&ar3DRoot, FixedStrings_strCameraControlNode, true, true);
    p1stPersonFOVControl = pcameraControlObj ? pcameraControlObj->IsNode() : 0;

    NiNode* pcameraParentNode;
    if (apCameraParent)
    {
        apCameraParent->m_kLocal.m_Rotate = NiMatrix3_IDENTITY;
        pcameraParentNode = apCameraParent->IsNode();
    }
    else
    {
        pcameraParentNode = 0;
    }

    NiAVObject* pCamera = 0;
    while (!pCamera && pcameraParentNode)
    {
        NiAVObject* pchildObj;
        if (pcameraParentNode->GetArrayCount() <= 0)
            pchildObj = 0;
        else
            pchildObj = pcameraParentNode->GetAt(0);
        pCamera = (NiAVObject*)NiObject::DynamicCast(&NiCamera_ms_RTTI, pchildObj);
        if (!pCamera)
            pcameraParentNode = pchildObj ? pchildObj->IsNode() : 0;
    }
    if (pCamera)
        p1stPersonCameraObj = pCamera;
    else
        p1stPersonCameraObj = apCameraParent;
}
}   // namespace ns_FirstPersonState_Init3D

// @f4 0x141243de0  game/ai/camera/FirstPersonState.cpp:493
struct Record { unsigned char unknown[0x50]; void* p1stPersonCameraObj; void* p1stPersonFOVControl; };

void FirstPersonState_Clear3D(Record* self)
{
    self->p1stPersonCameraObj = 0;
    self->p1stPersonFOVControl = 0;
}

// @f4 0x141243e00  game/ai/camera/FirstPersonState.cpp:501
namespace ns_FirstPersonState_ShouldHandleEvent {
class FirstPersonState;
struct InputEvent;
struct Object2;
struct Object3;

struct InputEvent
{
    virtual void vf0();
    virtual void HasIDCode();
    virtual Object2* QUserEvent();
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    void* pData; // +0x0
};

extern int UserEvents_QTogglePOV_local_static_guard;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern void* UserEvents_QTogglePOV_TogglePOVStr;
Object3* UserEvents_QZoomOut(void*);
unsigned char PlayerControls_QAllowChangePOV(void*, void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QTogglePOV_TogglePOVStr();

bool FirstPersonState_ShouldHandleEvent(void* apArg1, InputEvent* apEvent)
{
    unsigned char result = PlayerControls_QAllowChangePOV(BSTSingletonSDMBase_pinstanceS_PlayerControls, apEvent);
    if (result != 0)
    {
        if ((UserEvents_QTogglePOV_local_static_guard & 1) == 0)
        {
            UserEvents_QTogglePOV_local_static_guard = UserEvents_QTogglePOV_local_static_guard | 1;
            BSFixedString_ctor_char(&UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
            atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
        }
        Object2* result4 = apEvent->QUserEvent();
        if (result4->m0 != UserEvents_QTogglePOV_TogglePOVStr)
        {
            Object3* result5 = UserEvents_QZoomOut(UserEvents_QTogglePOV_TogglePOVStr);
            Object2* result6 = apEvent->QUserEvent();
            if (result6->m0 != result5->pData)
            {
                return false;
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_FirstPersonState_ShouldHandleEvent

// @f4 0x1412441e0  game/ai/camera/FirstPersonState.cpp:572
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Src {
    uint8_t unk00[0x60];
    float fSittingRotation;
    float fSittingPitch;
    float fCurrPitchOffsetMult;
    float fPrevPitchOffsetMult;
    uint8_t unk70[0x10];
    uint8_t bCameraOverride;
    uint8_t bCameraPitchOverride;
    uint8_t bIsOffsettingPitch;
};

struct Dst {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void FirstPersonState_SaveGame(Src* src, Dst* apSaveGameBuffer)
{
    uint32_t idx = apSaveGameBuffer->iBufferPosition + 4;
    float f = src->fSittingRotation;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    f = src->fSittingPitch;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    f = src->fCurrPitchOffsetMult;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    idx += 4;
    f = src->fPrevPitchOffsetMult;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *reinterpret_cast<float*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = f;
    apSaveGameBuffer->iBufferPosition = idx;

    uint8_t b0 = src->bCameraOverride;
    idx += 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = b0;
    apSaveGameBuffer->iBufferPosition = idx;

    uint8_t b1 = src->bCameraPitchOverride;
    idx += 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = b1;
    apSaveGameBuffer->iBufferPosition = idx;

    uint8_t b2 = src->bIsOffsettingPitch;
    idx += 1;
    if (idx > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, idx);
    }
    *(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = b2;
    apSaveGameBuffer->iBufferPosition = idx;
}

// @f4 0x141244330  game/ai/camera/FirstPersonState.cpp:585
class FirstPersonStateLoadBuffer;
void BGSLoadGameBuffer_LoadDataEndian(FirstPersonStateLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);  // reads raw bytes

// src: RTTI (.?AVFirstPersonState@@, a camera state); fields from this function
struct FirstPersonStateLoadView {
    uint8_t unk00[0x60];
    float fSittingRotation;    // 60
    float fSittingPitch;    // 64
    float fCurrPitchOffsetMult;    // 68
    float fPrevPitchOffsetMult;    // 6C
    uint8_t unk70[0x10];
    uint8_t bCameraOverride;     // 80
    uint8_t bCameraPitchOverride;     // 81
    uint8_t bIsOffsettingPitch;     // 82
};

// src: RTTI (slot 15 of FirstPersonState's vtable). Reads the 4-byte fields at
// +0x60 to +0x6C and the bytes at +0x80, +0x81 and +0x82.
void FirstPersonState_LoadGame(FirstPersonStateLoadView* state, FirstPersonStateLoadBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->fSittingRotation, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->fSittingPitch, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->fCurrPitchOffsetMult, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->fPrevPitchOffsetMult, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->bCameraOverride, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->bCameraPitchOverride, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &state->bIsOffsettingPitch, 1, 1);
}

// @f4 0x1412443f0  game/ai/camera/FirstPersonState.cpp:597
namespace ns_FirstPersonState_Revert {
// FirstPersonState::Revert: puts the first-person camera's state back to its defaults (scales to 1, offsets to zero,
// the last position to "none yet" (FLT_MAX), the flags cleared, one flag set).
// src: modding community (CommonLibF4's TESCameraState virtual functions: this is the Revert slot of FirstPersonState's
// vtable)

struct BGSLoadFormBuffer;  // src: RTTI


extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// Copies a point component by component.
inline void CopyPoint(NiPoint3& a_to, const NiPoint3& a_from)
{
    a_to.x = a_from.x;
    a_to.y = a_from.y;
    a_to.z = a_from.z;
}

// A scene graph object; only its world position is used here.  src: modding community (NiAVObject's world transform)
struct LocalNiAVObject;

// The first-person camera state (the fields its GetTranslation and Revert use).  src: RTTI
class FirstPersonState {
public:
    void FirstPersonState_GetGeometryOffset(NiPoint3& a_offset) const;  // the camera's current offset
    void GetTranslation(NiPoint3& a_translation) const;
    void Revert(BGSLoadFormBuffer* a_buffer);

    uint64_t              unk00;         // 00
    uint64_t              unk08;         // 08
    uint64_t              unk10;         // 10
    uint64_t              rCamera;         // 18
    uint64_t              unk20;         // 20
    NiPoint3              LastPosition;  // 28
    NiPoint3              LastFrameSpringVelocity;        // 34
    uint64_t              unk40;         // 40
    uint64_t              unk48;         // 48
    LocalNiAVObject* p1stPersonCameraObj;    // 50
    uint64_t              p1stPersonFOVControl;         // 58
    uint64_t              unk60;         // 60
    float                 fCurrPitchOffsetMult;       // 68
    float                 fPrevPitchOffsetMult;       // 6C
    uint32_t              fCurrentPitchOffset;         // 70
    uint32_t              fTargetPitchOffset;         // 74
    uint32_t              fIronSightsAnim;         // 78
    float                 DampeningWeight;       // 7C
    bool                  bCameraOverride;        // 80
    bool                  bCameraPitchOverride;        // 81
    bool                  bIsOffsettingPitch;        // 82
};

void FirstPersonState::Revert(BGSLoadFormBuffer* a_buffer)
{
    fCurrPitchOffsetMult = 1.0f;
    fPrevPitchOffsetMult = 1.0f;
    fCurrentPitchOffset = 0;
    unk60 = 0;
    fTargetPitchOffset = 0;
    CopyPoint(LastFrameSpringVelocity, NiPoint3_ZERO);
    DampeningWeight = 1.0f;
    LastPosition.x = 3.402823466e+38f;
    LastPosition.y = 3.402823466e+38f;
    LastPosition.z = 3.402823466e+38f;
    bCameraOverride = false;
    bCameraPitchOverride = false;
    bIsOffsettingPitch = true;
}
}   // namespace ns_FirstPersonState_Revert

// @f4 0x141244460  game/ai/camera/FirstPersonState.cpp:389
namespace ns_FirstPersonState_GetGeometryOffset {

class __declspec(align(16)) NiPoint3A {
public:
    union {
        struct { float x, y, z; };
        float data[4];
    };
};

class NiMatrix3 {
public:
    float m_pEntry[3][4];
};

class NiAVObject {
public:
    char object[0x70];
    NiMatrix3 m_kWorld_m_Rotate;
};

class BGSAimModel {
public:
    char form[0x2c];
    NiPoint3 geometryOffset;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class TESObjectWEAP {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char weaponData[0x80];
        BGSAimModel* aimModel;
    };

    char weaponForm[0x228];
    BGSAimModel* aimModel;
};

template <class T>
class BGSObjectInstanceT {
public:
    ~BGSObjectInstanceT() {
        typename T::InstanceData* data = spInstanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    T* pObject;
    typename T::InstanceData* spInstanceData;
};


class Actor {
public:
    enum WeaponState : int { kDrawn = 3 };

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex index) const;
    WeaponState GetWeaponState() const { return static_cast<WeaponState>((actorStateFlags >> 1) & 7); }
    bool IsWeaponDrawn() const { return GetWeaponState() >= kDrawn; }

    char actor[0x134];
    uint32_t actorStateFlags;
};

class VATS {
public:
    char cameraData[0x40];
    int mode;
};

extern NiPoint3 NiPoint3_ZERO;
extern Actor* pPlayer;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern SettingT<GameSettingCollection> fVATS1stPersonOffset;

class FirstPersonState {
public:
    void GetGeometryOffset(NiPoint3& offset) const;

private:
    char cameraState[0x50];
    NiAVObject* p1stPersonCameraObj;
    char firstPersonData[0x20];
    float fIronSightsAnim;
};

// src: PC_PDB_2019 0x141244460
void FirstPersonState::GetGeometryOffset(NiPoint3& arOffset) const {
    arOffset = NiPoint3_ZERO;
    if (pPlayer->IsWeaponDrawn()) {
        const BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (weapon.pObject && p1stPersonCameraObj) {
            const BGSAimModel* aimModel = weapon.spInstanceData ? weapon.spInstanceData->aimModel : weapon.pObject->aimModel;
            if (aimModel) {
                NiPoint3A rotated;
                const NiPoint3& point = aimModel->geometryOffset;
                const NiMatrix3& rotate = p1stPersonCameraObj->m_kWorld_m_Rotate;
                rotated.x = point.x * rotate.m_pEntry[0][0] + point.y * rotate.m_pEntry[1][0] + point.z * rotate.m_pEntry[2][0];
                rotated.y = point.x * rotate.m_pEntry[0][1] + point.y * rotate.m_pEntry[1][1] + point.z * rotate.m_pEntry[2][1];
                rotated.z = point.x * rotate.m_pEntry[0][2] + point.y * rotate.m_pEntry[1][2] + point.z * rotate.m_pEntry[2][2];
                const __m128 scaled = _mm_mul_ps(_mm_set1_ps(-fIronSightsAnim), _mm_load_ps(rotated.data));
                arOffset.x = scaled.m128_f32[0];
                arOffset.y = scaled.m128_f32[1];
                arOffset.z = scaled.m128_f32[2];
            }
            if (BSTSingletonSDMBase_pinstanceS_VATS->mode)
                arOffset.z = fVATS1stPersonOffset.uValue.f + arOffset.z;
        }
    }
}
}   // namespace ns_FirstPersonState_GetGeometryOffset

// @f4 0x1412447c0  game/ai/camera/FirstPersonState.cpp:614
namespace ns_FirstPersonState_Set3rdPersonSittingValues {

class TESCameraState {
public:
    virtual ~TESCameraState();

    uint64_t uiUnk08;    // 0x8
    uint64_t uiUnk10;    // 0x10
    uint64_t uiUnk18;    // 0x18
    unsigned int uiId;   // 0x20
    unsigned int uiUnk24;   // 0x24
};

class FirstPersonState : public TESCameraState {
public:
    void Set3rdPersonSittingValues();

    NiPoint3 LastPosition;              // 0x28
    NiPoint3 LastFrameSpringVelocity;   // 0x34
    NiPoint3 DampeningOffset;           // 0x40
    NiAVObject* p1stPersonCameraObj;    // 0x50
    NiNode* p1stPersonFOVControl;       // 0x58
    float fSittingRotation;             // 0x60
    float fSittingPitch;                // 0x64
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

    uint64_t RotationInput;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t spCameraRoot;   // 0x20
    BSTSmartPointer<TESCameraState> spCurrentState;   // 0x28
};

class PlayerCamera : public TESCamera {
public:
    bool IsInThirdPerson() const { return spCurrentState ? spCurrentState->uiId >= 8 : false; }
    void SetSittingRotationPitch(float afRotation, float afPitch);
};

// vtable stand-ins for the player: only the slots this function calls are named
class TESObjectREFR {
public:
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk050();
    virtual void Unk051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk076();
    virtual void Unk077();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk112();
    virtual void Unk113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk139();
    virtual void Unk140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk161();
    virtual void Unk162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual float GetHeading() const;   // slot 199 (+0x638)

    uint64_t uiUnk08;   // 0x8
    uint64_t uiUnk10;   // 0x10
    uint64_t uiUnk18;   // 0x18
    uint64_t uiUnk20;   // 0x20
    uint64_t uiUnk28;   // 0x28
    uint64_t uiUnk30;   // 0x30
    uint64_t uiUnk38;   // 0x38
    uint64_t uiUnk40;   // 0x40
    uint64_t uiUnk48;   // 0x48
    uint64_t uiUnk50;   // 0x50
    uint64_t uiUnk58;   // 0x58
    uint64_t uiUnk60;   // 0x60
    uint64_t uiUnk68;   // 0x68
    uint64_t uiUnk70;   // 0x70
    uint64_t uiUnk78;   // 0x78
    uint64_t uiUnk80;   // 0x80
    uint64_t uiUnk88;   // 0x88
    uint64_t uiUnk90;   // 0x90
    uint64_t uiUnk98;   // 0x98
    uint64_t uiUnkA0;   // 0xa0
    uint64_t uiUnkA8;   // 0xa8
    uint64_t uiUnkB0;   // 0xb0
    uint64_t uiUnkB8;   // 0xb8
    uint64_t uiUnkC0;   // 0xc0
    uint64_t uiUnkC8;   // 0xc8
    uint64_t uiUnkD0;   // 0xd0
    uint64_t uiUnkD8;   // 0xd8
    uint64_t uiUnkE0;   // 0xe0
    uint64_t uiUnkE8;   // 0xe8
    uint64_t uiUnkF0;   // 0xf0
    uint64_t uiUnkF8;   // 0xf8
    uint64_t uiUnk100;   // 0x100
    uint64_t uiUnk108;   // 0x108
};


class ActorState {
public:
    virtual void Unk000();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int GetSitSleepState() const;   // slot 36 (+0x120)
};

class PlayerCharacter : public TESObjectREFR, public MagicTarget, public ActorState {
public:
};

extern PlayerCharacter* pPlayer;   // PlayerCharacter singleton
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;      // PlayerCamera singleton

// src: PC_PDB_2019 0x1412447c0
void FirstPersonState::Set3rdPersonSittingValues()
{
    if (pPlayer->GetSitSleepState() == 3) {
        PlayerCamera* pCamera = BSTSingletonSDMBase_pinstanceS_PlayerCamera;
        if (pCamera->IsInThirdPerson()) {
            const float fRotation = pPlayer->GetHeading() + fSittingRotation;
            pCamera->SetSittingRotationPitch(fRotation, fSittingPitch);
        }
    }
    fSittingRotation = 0.0f;
    fSittingPitch = 0.0f;
}
}   // namespace ns_FirstPersonState_Set3rdPersonSittingValues

// @f4 0x141244c10  game/ai/AIProcess.h:1380
namespace ns_FirstPersonState_lambda_e455e94a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FirstPersonState_lambda_e455e94a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_FirstPersonState_lambda_e455e94a_operator_call

// @f4 0x141244c40  game/ai/AIProcess.h:1395
namespace ns_FirstPersonState_lambda_f896ea49_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FirstPersonState_lambda_f896ea49_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_FirstPersonState_lambda_f896ea49_operator_call

// @f4 0x141244c70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FirstPersonState_lambda_109f17f6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool FirstPersonState_lambda_109f17f6_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_FirstPersonState_lambda_109f17f6_operator_call

// @f4 0x141244cf0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FirstPersonState_lambda_44772406_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool FirstPersonState_lambda_44772406_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_FirstPersonState_lambda_44772406_operator_call

// @f4 0x141244d70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FirstPersonState_lambda_3ec4664b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool FirstPersonState_lambda_3ec4664b_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_FirstPersonState_lambda_3ec4664b_operator_call

// @f4 0x141244df0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FirstPersonState_lambda_8a686edc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool FirstPersonState_lambda_8a686edc_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_FirstPersonState_lambda_8a686edc_operator_call

// @f4 0x141244e70  bsmain/BSQueuedResourceCollection.h:216
namespace ns_FirstPersonState_lambda_810e3d2a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool FirstPersonState_lambda_810e3d2a_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_FirstPersonState_lambda_810e3d2a_operator_call

// @f4 0x141244f00  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool FirstPersonState_lambda_32235baf_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x141244f20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_32235baf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool FirstPersonState_lambda_32235baf_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_FirstPersonState_lambda_32235baf_helper_func_cdecl

// @f4 0x141244f70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_8864f03b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FirstPersonState_lambda_8864f03b_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FirstPersonState_lambda_8864f03b_operator_call

// @f4 0x141244fc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_8864f03b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FirstPersonState_lambda_8864f03b_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_FirstPersonState_lambda_8864f03b_helper_func_cdecl

// @f4 0x141245040  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_a7d51d10_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FirstPersonState_lambda_a7d51d10_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_FirstPersonState_lambda_a7d51d10_operator_call

// @f4 0x141245090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_a7d51d10_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FirstPersonState_lambda_a7d51d10_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_FirstPersonState_lambda_a7d51d10_helper_func_cdecl

// @f4 0x1412450f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_99b3be92_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool FirstPersonState_lambda_99b3be92_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_FirstPersonState_lambda_99b3be92_operator_call

// @f4 0x141245110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_99b3be92_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* owner, void* entry);

bool FirstPersonState_lambda_99b3be92_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_FirstPersonState_lambda_99b3be92_helper_func_cdecl

// @f4 0x141245140  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool FirstPersonState_lambda_739c6263_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}

// @f4 0x141245160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_FirstPersonState_lambda_739c6263_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* owner, void* entry);

bool FirstPersonState_lambda_739c6263_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_FirstPersonState_lambda_739c6263_helper_func_cdecl

// @f4 0x1412451b0  game/ai/AIProcess.h:1441
namespace ns_FirstPersonState_lambda_1d6788e1_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int FirstPersonState_lambda_1d6788e1_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_FirstPersonState_lambda_1d6788e1_operator_call

// @f4 0x1412451f0  game/ai/AIProcess.h:1453
namespace ns_FirstPersonState_lambda_f0c2c854_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int FirstPersonState_lambda_f0c2c854_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_FirstPersonState_lambda_f0c2c854_operator_call

// @f4 0x141245230  game/ai/AIProcess.h:1441
namespace ns_FirstPersonState_lambda_1f662d45_operator_call {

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

uint32_t FirstPersonState_lambda_1f662d45_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_FirstPersonState_lambda_1f662d45_operator_call

// @f4 0x142ac2b60  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState

// @f4 0x142ac2b90  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_FirstPersonState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac2ba0  bscore/bstsingleton.h:138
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

// @f4 0x142ac2bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState

// @f4 0x142ac2c00  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FirstPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FirstPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FirstPersonState);
}

// @f4 0x142ac2c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState

// @f4 0x142ac2c20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState

// @f4 0x142ac2c30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState

// @f4 0x142ac2c40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState

// @f4 0x142ac2c50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_FirstPersonState {
extern float DEG_1_FirstPersonState;
extern float DEG_15_FirstPersonState;

void init_DEG_15_FirstPersonState()
{
    DEG_15_FirstPersonState = DEG_1_FirstPersonState * 15.0f;
}
}   // namespace ns_init_DEG_15_FirstPersonState

// @f4 0x142ac2c70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_FirstPersonState {
extern float DEG_TO_RAD_FirstPersonState;
extern float DEG_1_FirstPersonState;

void init_DEG_1_FirstPersonState()
{
    DEG_1_FirstPersonState = DEG_TO_RAD_FirstPersonState;
}
}   // namespace ns_init_DEG_1_FirstPersonState

// @f4 0x142ac2c90  bscore/bscoremath.h:52
namespace ns_init_DEG_90_FirstPersonState {
extern float DEG_1_FirstPersonState;
extern float DEG_90_FirstPersonState;

void init_DEG_90_FirstPersonState()
{
	DEG_90_FirstPersonState = 90.0f * DEG_1_FirstPersonState;
}
}   // namespace ns_init_DEG_90_FirstPersonState

// @f4 0x142ac2cb0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_FirstPersonState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_FirstPersonState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_FirstPersonState, 0);
}

// @f4 0x142ac3200  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_FirstPersonState {
extern float fHk2BSScaleSC_FirstPersonState;
extern float fBS2HkScaleSC_FirstPersonState;

void init_bhkConvert_fBS2HkScaleSC_FirstPersonState()
{
    fBS2HkScaleSC_FirstPersonState = 1.0f / fHk2BSScaleSC_FirstPersonState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_FirstPersonState

// @f4 0x142ac3290  game/ai/camera/FirstPersonState.cpp:48
namespace ns_init_fFirstPersonSittingAngleLimit_G {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void Add(void*);
};

extern Object* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern float fFirstPersonSittingAngleLimit_G_uValue_str;
extern float DEG_90_FirstPersonState;
extern unsigned char fFirstPersonSittingAngleLimit_G[];
void SettingT_INISettingCollection_InitCollection(float);
void atexit_atonexit(void (*)());
void atexit_fFirstPersonSittingAngleLimit_G();

void init_fFirstPersonSittingAngleLimit_G()
{
    fFirstPersonSittingAngleLimit_G_uValue_str = DEG_90_FirstPersonState;
    int value = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection(DEG_90_FirstPersonState);
    SettingT_INISettingCollection_pCollection->Add(fFirstPersonSittingAngleLimit_G);
    etMemContextS = value;
    atexit_atonexit(atexit_fFirstPersonSittingAngleLimit_G);
}
}   // namespace ns_init_fFirstPersonSittingAngleLimit_G

// @f4 0x142ac3460  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FirstPersonState {
extern float DEG_15_FirstPersonState;
extern float fMaxAngleToConsiderForwardC_FirstPersonState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_FirstPersonState()
{
    fMaxAngleToConsiderForwardC_FirstPersonState = DEG_15_FirstPersonState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_FirstPersonState

// @f4 0x142ac3480  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FirstPersonState {
extern float DEG_15_FirstPersonState;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_FirstPersonState;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FirstPersonState()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_FirstPersonState = DEG_15_FirstPersonState;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_FirstPersonState

// @f4 0x142ac34a0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_FirstPersonState {
extern float DEG_1_FirstPersonState;
extern float fSmallAngleS_FirstPersonState;

void init_Movement_Constants_fSmallAngleS_FirstPersonState()
{
    fSmallAngleS_FirstPersonState = DEG_1_FirstPersonState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_FirstPersonState

// @f4 0x142ac34c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FirstPersonState {
extern float DEG_1_FirstPersonState;
extern float fSmallAngleSpeedS_FirstPersonState;

void init_Movement_Constants_fSmallAngleSpeedS_FirstPersonState()
{
    fSmallAngleSpeedS_FirstPersonState = DEG_1_FirstPersonState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_FirstPersonState

// @f4 0x142ac3550  game/ai/camera/FirstPersonState.cpp:89
namespace ns_init_strPitchOffset {
class BSFixedString;

extern BSFixedString strPitchOffset;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_strPitchOffset();

// src: The initializer's string literal supplies the name.
void InitializePitchOffsetFixedString()
{
    BSFixedString_ctor_char(&strPitchOffset, "PitchOffset");
    atexit_atonexit(atexit_strPitchOffset);
}
}   // namespace ns_init_strPitchOffset

// @f4 0x142ac3580  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_FirstPersonState {
extern float fBS2HkScaleSC_FirstPersonState;
extern float vBS2HkScaleSC_FirstPersonState;
extern float vBS2HkScaleSC_m128_f32_1_FirstPersonState;
extern float vBS2HkScaleSC_m128_f32_2_FirstPersonState;

void init_bhkConvert_vBS2HkScaleSC_FirstPersonState()
{
	vBS2HkScaleSC_FirstPersonState = fBS2HkScaleSC_FirstPersonState;
	vBS2HkScaleSC_m128_f32_1_FirstPersonState = fBS2HkScaleSC_FirstPersonState;
	vBS2HkScaleSC_m128_f32_2_FirstPersonState = fBS2HkScaleSC_FirstPersonState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_FirstPersonState

// @f4 0x142ac35b0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_FirstPersonState;
extern float vHk2BSScaleSC_FirstPersonState;
extern float vHk2BSScaleSC_m128_f32_1_FirstPersonState;
extern float vHk2BSScaleSC_m128_f32_2_FirstPersonState;

void init_bhkConvert_vHk2BSScaleSC_FirstPersonState()
{
	vHk2BSScaleSC_FirstPersonState = fHk2BSScaleSC_FirstPersonState;
	vHk2BSScaleSC_m128_f32_1_FirstPersonState = fHk2BSScaleSC_FirstPersonState;
	vHk2BSScaleSC_m128_f32_2_FirstPersonState = fHk2BSScaleSC_FirstPersonState;
}

// @f4 0x142bee670
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_FirstPersonState

// @f4 0x142bee6d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_FirstPersonState

// @f4 0x142bee6e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FirstPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FirstPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_FirstPersonState

// @f4 0x142bee6f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMater...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_FirstPersonState

// @f4 0x142bee700
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_FirstPersonState

// @f4 0x142bee710
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_FirstPersonState

// @f4 0x142bee720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<B...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_FirstPersonState

// @f4 0x142beea70


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fFirstPersonSittingAngleLimit_G;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fFirstPersonSittingAngleLimit:Camera" (the key of the setting at fFirstPersonSittingAngleLimit_G)
void DestroyINISetting_fFirstPersonSittingAngleLimit_Camera()
{
	fFirstPersonSittingAngleLimit_G = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fFirstPersonSittingAngleLimit_G));
	Setting_dtor(&fFirstPersonSittingAngleLimit_G);
}

// @f4 0x142beebb0
namespace ns_atexit_strPitchOffset {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::strPitchOffset'

extern char strPitchOffset;
void BSFixedString_dtor(void *object);

void atexit_strPitchOffset() { BSFixedString_dtor(&strPitchOffset); }
}   // namespace ns_atexit_strPitchOffset
