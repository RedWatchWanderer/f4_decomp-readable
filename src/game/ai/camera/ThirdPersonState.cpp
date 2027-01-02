// Functions of game/ai/camera/ThirdPersonState in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <float.h>
#include "Setting.h"
#include "NiPoint3.h"
#include <atomic>
#include "shared/Collector.h"
#include "shared/EntryFilter.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiQuaternion.h"
#include "shared/NiRefObj.h"
#include "shared/Point3.h"
#include "BSFixedString.h"
#include "shared/TESCamera.h"
#include "shared/BGSEquipIndex.h"
#include "NiMatrix3.h"
#include "TESForm.h"
#include "NiAVObject.h"
#include "shared/Form.h"
#include "fields/ThirdPersonState.h"
#include "types/NiNode.h"
#include "enums/BSContainer.h"
#include "NiRefObject.h"
#include "types/PlayerCharacter.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "layout/NiPointer_Actor.h"
#include "shared/bscoremath.h"

// @f4 0x1412509a0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* ThirdPersonState_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}

// @f4 0x1412509c0  bsmain/BSModelDB.h:365
extern char BSTSmartPointerPrivate_IfHelperDummy[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ThirdPersonState_lambda_3763db3e_operator_call(char* self, layout::HandleListHead_HandleList* arEntry)
{
    char* value2 = *reinterpret_cast<char**>(*reinterpret_cast<char**>(self));
    char* value3 = value2 == 0 ? 0 : BSTSmartPointerPrivate_IfHelperDummy;
    char* value5 = arEntry->hHandle.pEntry == 0 ? 0 : BSTSmartPointerPrivate_IfHelperDummy;
    if (value5 == value3) {
        char* value6 = *reinterpret_cast<char**>((self + 0x8));
        *reinterpret_cast<char**>(value6) = reinterpret_cast<char*>(arEntry);
    }
    char* value9 = *reinterpret_cast<char**>(*reinterpret_cast<char**>((self + 0x8)));
    return value9 == 0;
}

// @f4 0x141250a00  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ThirdPersonState_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x141250a10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ThirdPersonState_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool ThirdPersonState_lambda_3917b636_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_ThirdPersonState_lambda_3917b636_operator_call

// @f4 0x141250a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ThirdPersonState_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ThirdPersonState_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ThirdPersonState_lambda_4b841932_operator_call

// @f4 0x141250ab0  game/ai/camera/ThirdPersonState.cpp:167
namespace ns_ThirdPersonState_ctor {


struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float xVal, float yVal, float zVal) : x(xVal), y(yVal), z(zVal) {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    void Set(float xVal, float yVal, float zVal) {
        x = xVal;
        y = yVal;
        z = zVal;
    }
};


struct BSFixedString;
extern "C" BSFixedString* BSFixedString_ctor(BSFixedString* str);

struct BSFixedString {
    const char* pData;

    BSFixedString() {
        BSFixedString_ctor(this);
    }
};

extern "C" const NiQuaternion NiQuaternion_IDENTITY;
extern "C" const NiPoint3 NiPoint3_ZERO;
extern "C" const NiPoint2 NiPoint2_ZERO;
extern "C" float fOverShoulderPosX_G_uValue_str;
extern "C" float fOverShoulderPosZ_G_uValue_str;

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser() {}

    bool inputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
    TESCameraState(TESCamera* cameraPtr, uint32_t stateId)
        : camera(cameraPtr), id(stateId) {}

    TESCamera* camera;
    uint32_t id;
};

// ThirdPersonState::ThirdPersonState  // src: RTTI
class ThirdPersonState : public TESCameraState {
public:
    ThirdPersonState(TESCamera* cameraPtr, uint32_t stateId);

    NiQuaternion Rotation;
    NiQuaternion AnimationRotation;
    NiPoint3 Translation;
    NiPoint3 PreCollisionTranslation;
    NiPoint3 TargetShoulderOffset;
    NiPoint3 CurrentShoulderOffset;
    NiPoint3 AnimationTranslation;
    NiPoint3 LastTranslation;
    NiPoint3 RootOffset;
    NiPoint3 SideOffsetCollisionBlend;
    NiPoint3 NearestHit;
    NiPoint3 NearestHitDir;
    NiPoint2 FreeRotation;
    BSFixedString AnimatedBoneName;
    NiAVObject* p3rdPersonCameraObj;
    NiNode* p3rdPersonFOVControl;
    NiAVObject* spAnimatedBone;
    void* controllerPtr;
    void* boneNode;
    void* targetNode;
    float fPitchZoomOffset;
    float fZoomChange;
    float _StartTogglePOVFreeRot_x;
    float _StartTogglePOVFreeRot_y;
    float fCollisionRecoveryFactor;
    float fSavedCollisionPercent;
    float fAnimationBlend;
    float fAnimationBlendDirection;
    float fSearchDistanceBlend;
    float fSearchLastCameraYaw;
    bool bFreeRotationEnabled;
    bool bZoomingInto1st;
    bool bShow3rdPersonModel;
    bool bPreserveRotation;
    bool bAnimatorMode;
    bool bApplyOffsets;
    bool bTogglePOVPressRegistered;
    bool bWasUsingScreenSpaceLastFrame;
    bool bIronSights;
};

ThirdPersonState::ThirdPersonState(TESCamera* arCamera, uint32_t auiID)
    : TESCameraState(arCamera, auiID),
      Rotation(NiQuaternion_IDENTITY),
      AnimationRotation(NiQuaternion_IDENTITY),
      Translation(NiPoint3_ZERO),
      PreCollisionTranslation(NiPoint3_ZERO),
      CurrentShoulderOffset(NiPoint3_ZERO),
      AnimationTranslation(NiPoint3_ZERO),
      LastTranslation(NiPoint3_ZERO),
      RootOffset(NiPoint3_ZERO),
      SideOffsetCollisionBlend(NiPoint3_ZERO),
      NearestHit(NiPoint3_ZERO),
      NearestHitDir(NiPoint3_ZERO),
      FreeRotation(NiPoint2_ZERO),
      AnimatedBoneName(),
      p3rdPersonCameraObj(nullptr),
      p3rdPersonFOVControl(nullptr),
      spAnimatedBone(nullptr),
      controllerPtr(nullptr),
      boneNode(nullptr),
      targetNode(nullptr),
      fPitchZoomOffset(0.0f),
      fZoomChange(FLT_MAX),
      _StartTogglePOVFreeRot_x(FLT_MAX),
      _StartTogglePOVFreeRot_y(FLT_MAX),
      fCollisionRecoveryFactor(FLT_MAX),
      fSavedCollisionPercent(0.0f),
      fAnimationBlend(0.0f),
      fAnimationBlendDirection(1.0f),
      fSearchDistanceBlend(0.0f),
      fSearchLastCameraYaw(0.0f),
      bFreeRotationEnabled(true),
      bZoomingInto1st(false),
      bShow3rdPersonModel(false),
      bPreserveRotation(false),
      bAnimatorMode(false),
      bApplyOffsets(true),
      bTogglePOVPressRegistered(false),
      bWasUsingScreenSpaceLastFrame(false),
      bIronSights(false) {
    TargetShoulderOffset.Set(fOverShoulderPosX_G_uValue_str, 0.0f, fOverShoulderPosZ_G_uValue_str);
}
}   // namespace ns_ThirdPersonState_ctor

// @f4 0x141251cc0  game/ai/camera/ThirdPersonState.cpp:975
// src: PDB 1.10.155 name ThirdPersonState::GetRotation; description (ours): copies the observed fields in order.
void ThirdPersonState_GetRotation(const uint32_t* src, uint32_t* arRotation) {
    arRotation[0] = src[10];
    arRotation[1] = src[11];
    arRotation[2] = src[12];
    arRotation[3] = src[13];
}

// @f4 0x141251ce0  game/ai/camera/ThirdPersonState.cpp:983
// src: PDB 1.10.155 name ThirdPersonState::GetTranslation; description (ours): copies the observed fields in order.
void ThirdPersonState_GetTranslation(const uint32_t* src, uint32_t* arTranslation) {
    NiPoint3* pNiPoint3 = reinterpret_cast<NiPoint3*>(arTranslation);
    reinterpret_cast<uint32_t&>(pNiPoint3->x) = src[18];
    reinterpret_cast<uint32_t&>(pNiPoint3->y) = src[19];
    reinterpret_cast<uint32_t&>(pNiPoint3->z) = src[20];
}

// @f4 0x141251d00  game/ai/camera/ThirdPersonState.cpp:991
namespace ns_ThirdPersonState_Init3D {
class NiNode;
struct ThirdPersonState
{
    uint8_t unk000[0xd0];
    void* p3rdPersonCameraObj;
    void* p3rdPersonFOVControl;
    void Init3D(void* arg);
};

struct NiAVObject
{
    virtual void* unk00() = 0;
    virtual void* DeleteThis() = 0;
    virtual void* GetRTTI() = 0;
    virtual void* unk18() = 0;
    virtual void* IsNode() = 0;
};

class PlayerCharacter;
extern PlayerCharacter* pPlayer;
extern uint8_t FixedStrings_strCameraControlNode;

void* ActorUtils_GetBodyPart3D_Actor_NiAVObject(void* allocator, void* arg, uint32_t* local, uint32_t zero);
NiAVObject* BSUtilities_GetObjectByName(void* arg, void* data, bool flag1, bool flag2);

void ThirdPersonState::Init3D(void* ar3DRoot)
{
    uint32_t local = 0x15;
    void* created = ActorUtils_GetBodyPart3D_Actor_NiAVObject(pPlayer, ar3DRoot, &local, 0);
    p3rdPersonCameraObj = created;

    bool enabled = true;
    NiAVObject* pcameraControlObj = BSUtilities_GetObjectByName(ar3DRoot, &FixedStrings_strCameraControlNode, enabled, enabled);
    if (pcameraControlObj != 0)
        p3rdPersonFOVControl = pcameraControlObj->IsNode();
    else
        p3rdPersonFOVControl = 0;
}
}   // namespace ns_ThirdPersonState_Init3D

// @f4 0x141251d90  game/ai/camera/ThirdPersonState.cpp:237
namespace ns_ThirdPersonState_InitTransition {
struct ThirdPersonState   // the members used here
{
    char pad00[0x60];
    NiPoint3 TargetShoulderOffset;   // 0x60
    NiPoint3 CurrentShoulderOffset;   // 0x6c
    char pad78[0x70];
    float fTargetZoomOffset;   // 0xe8
    float fCurrentZoomOffset;   // 0xec
    char padf0[0xc];
    float fSavedZoomOffset;   // 0xfc
};

extern float fMinCurrentZoom_G_uValue_str;

// src: PDB 1.10.155 (name); a short helper written out from its behaviour.
void ThirdPersonState_InitTransition(ThirdPersonState* self, bool abDolly)
{
    *reinterpret_cast<uint32_t*>(&self->CurrentShoulderOffset.x) = *reinterpret_cast<uint32_t*>(&self->TargetShoulderOffset.x);
    *reinterpret_cast<uint32_t*>(&self->CurrentShoulderOffset.y) = *reinterpret_cast<uint32_t*>(&self->TargetShoulderOffset.y);
    *reinterpret_cast<uint32_t*>(&self->CurrentShoulderOffset.z) = *reinterpret_cast<uint32_t*>(&self->TargetShoulderOffset.z);
    *reinterpret_cast<uint32_t*>(&self->fTargetZoomOffset) = *reinterpret_cast<uint32_t*>(&self->fSavedZoomOffset);
    self->fCurrentZoomOffset = fMinCurrentZoom_G_uValue_str;
    if (abDolly == 0) {
        *reinterpret_cast<uint32_t*>(&self->fTargetZoomOffset) = *reinterpret_cast<uint32_t*>(&self->fCurrentZoomOffset);
    }
}
}   // namespace ns_ThirdPersonState_InitTransition

// @f4 0x141251de0  game/ai/camera/ThirdPersonState.cpp:1226
namespace ns_ThirdPersonState_ProcessWeaponDrawnChange {
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long uiRefCount; };
class TESObjectWEAP { public: uint8_t pad00[0x2cf]; uint8_t animType; };

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstanceT() {
        TBO_InstanceData* p = spInstanceData;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) delete p;
    }
};

class Actor {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex idx) const;
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern Actor* pPlayer;
extern Setting fOverShoulderPosX_G;
extern Setting fOverShoulderPosZ_G;
extern Setting fOverShoulderCombatPosX_G;
extern Setting fOverShoulderCombatPosZ_G;
extern Setting fOverShoulderCombatAddY_G;
extern Setting fOverShoulderMeleeCombatPosX_G;
extern Setting fOverShoulderMeleeCombatPosZ_G;
extern Setting fOverShoulderMeleeCombatAddY_G;class ThirdPersonState {
public:
    virtual void ProcessWeaponDrawnChange(bool abDrawn);
    uint8_t pad08[0x58];
    NiPoint3 TargetShoulderOffset;
};
// src: PC_PDB_2019 0x141251de0
void ThirdPersonState::ProcessWeaponDrawnChange(bool abDrawn) {
    if (abDrawn) {
        BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        TESObjectWEAP* weap = weapon.pObject;
        if (weap && weap->animType >= 7 && weap->animType <= 9) {
            TargetShoulderOffset = NiPoint3(fOverShoulderCombatPosX_G.uValue.f, fOverShoulderCombatAddY_G.uValue.f, fOverShoulderCombatPosZ_G.uValue.f);
        } else {
            TargetShoulderOffset = NiPoint3(fOverShoulderMeleeCombatPosX_G.uValue.f, fOverShoulderMeleeCombatAddY_G.uValue.f, fOverShoulderMeleeCombatPosZ_G.uValue.f);
        }
    } else {
        TargetShoulderOffset = NiPoint3(fOverShoulderPosX_G.uValue.f, 0.0f, fOverShoulderPosZ_G.uValue.f);
    }
}
}   // namespace ns_ThirdPersonState_ProcessWeaponDrawnChange

// @f4 0x141251eb0  game/ai/camera/ThirdPersonState.cpp:463
namespace ns_ThirdPersonState_UpdateTranslation {


extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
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
    virtual void GetRotation(NiQuaternion& rotation);

    void ThirdPersonState_UpdateTranslation();
    void ThirdPersonState_UpdateTranslation_NiMatrix3(const NiMatrix3& rotation, bool immediate);

    uint64_t unk08;
    uint64_t unk10;
    uint64_t rCamera;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiPoint3 Translation;
};

void ThirdPersonState::ThirdPersonState_UpdateTranslation()
{
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 rotMatrix;
    rotation.ToRotation(rotMatrix);
    Translation.x = NiPoint3_ZERO;
    Translation.y = NiPoint3_ZERO_y;
    Translation.z = NiPoint3_ZERO_z;
    ThirdPersonState_UpdateTranslation_NiMatrix3(rotMatrix, false);
}
}   // namespace ns_ThirdPersonState_UpdateTranslation

// @f4 0x141251f20  game/ai/camera/ThirdPersonState.cpp:896
namespace ns_ThirdPersonState_GetShoulderOffset {
// src: PC_PDB_2019 0x141251f20 (ThirdPersonState::GetShoulderOffset, Game/AI/Camera/ThirdPersonState.cpp)
// Rotates the current shoulder offset by the camera rotation; abIgnoreY drops the forward component first.


// src: modding community (NiMatrix3, rows padded to four floats in Fallout 4)
class NiMatrix3
{
public:
    float m_pEntry[3][4];
};

// v * M: the offset is transformed by the transposed rotation
inline NiPoint3 operator*(const NiPoint3& rkPt, const NiMatrix3& rkMat)
{
    return NiPoint3(rkPt.x * rkMat.m_pEntry[0][0] + rkPt.y * rkMat.m_pEntry[1][0] + rkPt.z * rkMat.m_pEntry[2][0],
                    rkPt.x * rkMat.m_pEntry[0][1] + rkPt.y * rkMat.m_pEntry[1][1] + rkPt.z * rkMat.m_pEntry[2][1],
                    rkPt.x * rkMat.m_pEntry[0][2] + rkPt.y * rkMat.m_pEntry[1][2] + rkPt.z * rkMat.m_pEntry[2][2]);
}

// src: modding community (NiQuaternion)
class NiQuaternion
{
public:
    void ToRotation(NiMatrix3& rkRot) const;

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: PC_PDB_2019 (TESCameraState; slot 12 reads the camera rotation)
class TESCameraState
{
public:
    virtual void Unk00();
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
    virtual void GetRotation(NiQuaternion& arRotation);

    char stateData[0x20];   // 08
};

class ThirdPersonState : public TESCameraState
{
public:
    void GetShoulderOffset(NiPoint3& arOffset, bool abIgnoreY);

    NiQuaternion Rotation;                 // 28
    NiQuaternion AnimationRotation;        // 38
    NiPoint3 Translation;                  // 48
    NiPoint3 PreCollisionTranslation;      // 54
    NiPoint3 TargetShoulderOffset;         // 60
    NiPoint3 CurrentShoulderOffset;        // 6C
};

void ThirdPersonState::GetShoulderOffset(NiPoint3& arOffset, bool abIgnoreY)
{
    NiQuaternion rotation;
    GetRotation(rotation);
    NiMatrix3 rotMatrix;
    rotation.ToRotation(rotMatrix);
    if (abIgnoreY)
        arOffset = NiPoint3(CurrentShoulderOffset.x, 0.0f, CurrentShoulderOffset.z) * rotMatrix;
    else
        arOffset = CurrentShoulderOffset * rotMatrix;
}
}   // namespace ns_ThirdPersonState_GetShoulderOffset

// @f4 0x141252090  game/ai/camera/ThirdPersonState.cpp:912
struct Record { unsigned char unknown[0x90]; unsigned RootOffset[3]; };

void ThirdPersonState_GetRootOffset(const Record* record, unsigned* arOffset)
{
    NiPoint3* pNiPoint3 = reinterpret_cast<NiPoint3*>(arOffset);
    reinterpret_cast<unsigned&>(pNiPoint3->x) = record->RootOffset[0];
    reinterpret_cast<unsigned&>(pNiPoint3->y) = record->RootOffset[1];
    reinterpret_cast<unsigned&>(pNiPoint3->z) = record->RootOffset[2];
}

// @f4 0x1412520c0  game/ai/camera/ThirdPersonState.cpp:228
namespace ns_ThirdPersonState_GetFreeRotationMode {
// Whether the third-person camera rotates freely: in animator mode, with free rotation enabled, or while the player toggles the point of view.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// PlayerControlsData after CommonLibF4 PlayerControls.h (the members before togglePOV as one block).
struct PlayerControlsData
{
    unsigned char unknown00[0x46];
    bool togglePOV;   // 46
};

// src: RTTI (PlayerControls); data after CommonLibF4 PlayerControls.h
class PlayerControls
{
public:
    virtual ~PlayerControls();

    unsigned char unknown008[0x3C];
    PlayerControlsData data;   // 044
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;   // PlayerControls::singleton (src: CommonLibF4 PlayerControls.h id 544871; F4SE GameInput.cpp)

// src: RTTI (ThirdPersonState); members after CommonLibF4 TESCamera.h
class ThirdPersonState
{
public:
    virtual ~ThirdPersonState();
    bool GetFreeRotationMode() const;   // ThirdPersonState's GetFreeRotationMode (src: CommonLibF4 TESCamera.h, slot 12)

    unsigned char unknown008[0x120];
    bool bFreeRotationEnabled;   // 128
    bool bZoomingInto1st;        // 129
    bool bShow3rdPersonModel;    // 12A
    bool bPreserveRotation;      // 12B
    bool bAnimatorMode;          // 12C
};

bool ThirdPersonState::GetFreeRotationMode() const
{
    return bAnimatorMode || bFreeRotationEnabled || BSTSingletonSDMBase_pinstanceS_PlayerControls->data.togglePOV;
}
}   // namespace ns_ThirdPersonState_GetFreeRotationMode

// @f4 0x1412520f0  game/ai/camera/ThirdPersonState.cpp:1004
namespace ns_ThirdPersonState_SetFreeRotationMode {
class Actor;

struct NiRefObject {            // BSHandleRefObject-like at Actor+0x20
    virtual void r0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
    __forceinline void DecRefCount() throw() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class Actor {
public:
    virtual void s0() throw();
    virtual void s1() throw();
    virtual void s2() throw();
    virtual void s3() throw();
    virtual void s4() throw();
    virtual void s5() throw();
    virtual void s6() throw();
    virtual void s7() throw();
    virtual void s8() throw();
    virtual void s9() throw();
    virtual void s10() throw();
    virtual void s11() throw();
    virtual void s12() throw();
    virtual void s13() throw();
    virtual void s14() throw();
    virtual void s15() throw();
    virtual void s16() throw();
    virtual void s17() throw();
    virtual void s18() throw();
    virtual void s19() throw();
    virtual void s20() throw();
    virtual void s21() throw();
    virtual void s22() throw();
    virtual void s23() throw();
    virtual void s24() throw();
    virtual void s25() throw();
    virtual void s26() throw();
    virtual void s27() throw();
    virtual void s28() throw();
    virtual void s29() throw();
    virtual void s30() throw();
    virtual void s31() throw();
    virtual void s32() throw();
    virtual void s33() throw();
    virtual void s34() throw();
    virtual void s35() throw();
    virtual void s36() throw();
    virtual void s37() throw();
    virtual void s38() throw();
    virtual void s39() throw();
    virtual void s40() throw();
    virtual void s41() throw();
    virtual void s42() throw();
    virtual void s43() throw();
    virtual void s44() throw();
    virtual void s45() throw();
    virtual void s46() throw();
    virtual void s47() throw();
    virtual void s48() throw();
    virtual void s49() throw();
    virtual void s50() throw();
    virtual void s51() throw();
    virtual void s52() throw();
    virtual void s53() throw();
    virtual void s54() throw();
    virtual void s55() throw();
    virtual void s56() throw();
    virtual void s57() throw();
    virtual void s58() throw();
    virtual void s59() throw();
    virtual void s60() throw();
    virtual void s61() throw();
    virtual void s62() throw();
    virtual void s63() throw();
    virtual void s64() throw();
    virtual void s65() throw();
    virtual void s66() throw();
    virtual void s67() throw();
    virtual void s68() throw();
    virtual void s69() throw();
    virtual void s70() throw();
    virtual void s71() throw();
    virtual void s72() throw();
    virtual void s73() throw();
    virtual void s74() throw();
    virtual void s75() throw();
    virtual void s76() throw();
    virtual void s77() throw();
    virtual void s78() throw();
    virtual void s79() throw();
    virtual void s80() throw();
    virtual void s81() throw();
    virtual void s82() throw();
    virtual void s83() throw();
    virtual void s84() throw();
    virtual void s85() throw();
    virtual void s86() throw();
    virtual void s87() throw();
    virtual void s88() throw();
    virtual void s89() throw();
    virtual void s90() throw();
    virtual void s91() throw();
    virtual void s92() throw();
    virtual void s93() throw();
    virtual void s94() throw();
    virtual void s95() throw();
    virtual void s96() throw();
    virtual void s97() throw();
    virtual void s98() throw();
    virtual void s99() throw();
    virtual void s100() throw();
    virtual void s101() throw();
    virtual void s102() throw();
    virtual void s103() throw();
    virtual void s104() throw();
    virtual void s105() throw();
    virtual void s106() throw();
    virtual void s107() throw();
    virtual void s108() throw();
    virtual void s109() throw();
    virtual void s110() throw();
    virtual void s111() throw();
    virtual void s112() throw();
    virtual void s113() throw();
    virtual void s114() throw();
    virtual void s115() throw();
    virtual void s116() throw();
    virtual void s117() throw();
    virtual void s118() throw();
    virtual void s119() throw();
    virtual void s120() throw();
    virtual void s121() throw();
    virtual void s122() throw();
    virtual void s123() throw();
    virtual void s124() throw();
    virtual void s125() throw();
    virtual void s126() throw();
    virtual void s127() throw();
    virtual void s128() throw();
    virtual void s129() throw();
    virtual void s130() throw();
    virtual void s131() throw();
    virtual void s132() throw();
    virtual void s133() throw();
    virtual void s134() throw();
    virtual void s135() throw();
    virtual void s136() throw();
    virtual void s137() throw();
    virtual void s138() throw();
    virtual void s139() throw();
    virtual void s140() throw();
    virtual void s141() throw();
    virtual void s142() throw();
    virtual void s143() throw();
    virtual void s144() throw();
    virtual void s145() throw();
    virtual void s146() throw();
    virtual void s147() throw();
    virtual void s148() throw();
    virtual void s149() throw();
    virtual void s150() throw();
    virtual void s151() throw();
    virtual void s152() throw();
    virtual void s153() throw();
    virtual void s154() throw();
    virtual void s155() throw();
    virtual void s156() throw();
    virtual void s157() throw();
    virtual void s158() throw();
    virtual void s159() throw();
    virtual void s160() throw();
    virtual void s161() throw();
    virtual void s162() throw();
    virtual void s163() throw();
    virtual void s164() throw();
    virtual void s165() throw();
    virtual void s166() throw();
    virtual void s167() throw();
    virtual void s168() throw();
    virtual void s169() throw();
    virtual void s170() throw();
    virtual void s171() throw();
    virtual void s172() throw();
    virtual void s173() throw();
    virtual void s174() throw();
    virtual void s175() throw();
    virtual void s176() throw();
    virtual void s177() throw();
    virtual void s178() throw();
    virtual void s179() throw();
    virtual void s180() throw();
    virtual void s181() throw();
    virtual void s182() throw();
    virtual void s183() throw();
    virtual void s184() throw();
    virtual void s185() throw();
    virtual void s186() throw();
    virtual void s187() throw();
    virtual void s188() throw();
    virtual void s189() throw();
    virtual void s190() throw();
    virtual void s191() throw();
    virtual void s192() throw();
    virtual void s193() throw();
    virtual void s194() throw();
    virtual void s195() throw();
    virtual void s196() throw();
    virtual void s197() throw();
    virtual void s198() throw();
    virtual float GetHeading() throw();
    virtual void s200() throw();
    virtual void s201() throw();
    virtual void s202() throw();
    virtual void s203() throw();
    virtual void s204() throw();
    virtual void s205() throw();
    virtual void s206() throw();
    virtual void s207() throw();
    virtual void s208() throw();
    virtual void s209() throw();
    virtual void s210() throw();
    virtual void s211() throw();
    virtual void s212() throw();
    virtual void s213() throw();
    virtual void s214() throw();
    virtual void s215() throw();
    virtual void s216() throw();
    virtual void s217() throw();
    virtual void s218() throw();
    virtual void s219() throw();
    virtual void s220() throw();
    virtual void s221() throw();
    virtual void s222() throw();
    virtual void s223() throw();
    virtual void s224() throw();
    virtual void s225() throw();
    virtual void s226() throw();
    virtual void s227() throw();
    virtual void s228() throw();
    virtual void s229() throw();
    virtual void s230() throw();
    virtual void s231() throw();
    virtual void s232() throw();
    virtual void s233() throw();
    virtual void s234() throw();
    virtual void s235() throw();
    virtual void s236() throw();
    virtual void s237() throw();
    virtual void s238() throw();
    virtual void s239() throw();
    virtual void s240() throw();
    virtual void s241() throw();
    virtual void s242() throw();
    virtual void s243() throw();
    virtual void s244() throw();
    virtual void s245() throw();
    virtual void s246() throw();
    virtual void s247() throw();
    virtual void s248() throw();
    virtual void s249() throw();
    virtual void s250() throw();
    virtual void s251() throw();
    virtual void s252() throw();
    virtual void s253() throw();
    virtual void s254() throw();
    virtual void s255() throw();
    virtual void s256() throw();
    virtual void s257() throw();
    virtual void s258() throw();
    virtual void s259() throw();
    virtual void s260() throw();
    virtual void s261() throw();
    virtual void s262() throw();
    virtual void s263() throw();
    virtual void s264() throw();
    virtual void s265() throw();
    virtual void s266() throw();
    virtual void s267() throw();
    virtual void s268() throw();
    virtual void s269() throw();
    virtual void s270() throw();
    virtual void s271() throw();
    virtual void s272() throw();
    virtual void s273() throw();
    virtual void s274() throw();
    virtual void s275() throw();
    virtual void s276() throw();
    virtual bool ShouldPivotToFaceCamera() throw();
    char pad8[0x18];
    NiRefObject ref;            // +0x20
    char pad30[0x100];
    unsigned int flags130;  // +0x130
};

template<class T> class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() throw() : m_pObject(0) {}
    __forceinline ~NiPointer() throw() { if (m_pObject) m_pObject->ref.DecRefCount(); }
    __forceinline T* operator->() const throw() { return m_pObject; }
    __forceinline operator T*() const throw() { return m_pObject; }
};


struct TESCameraState { char pad[0x20]; unsigned int uiID; };

class TESCamera {
public:
    char pad[0x28];
    TESCameraState* spCurrentState;   // +0x28
    __forceinline bool InVanity() const throw() { return spCurrentState ? spCurrentState->uiID >= 8 : false; }
    bool PlayerCamera_GetCameraTarget(NiPointer<Actor>& rTarget) throw();   // PlayerCamera_GetCameraTarget
};

struct UIGlobal { char pad[0x8a]; bool b8a; };

extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern UIGlobal* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern Actor* TESObjectREFR_pPlayerRefr;
extern NiPoint2 NiPoint2_ZERO;

__declspec(noalias) bool Actor_UseScreenSpaceMovement(Actor*) throw();
float Actor_GetDesiredSpeed(Actor*) throw();
__declspec(noalias) bool PlayerCamera_QCameraEquals(void*, int) throw();
void Actor_ModHeading(Actor*, float) throw();
void Actor_ModLooking(Actor*, float) throw();

class ThirdPersonState {
public:
    virtual ~ThirdPersonState();
    char pad8[0x10];
    TESCamera* rCamera;          // +0x18
    char pad20[0xa0];
    NiPoint2 FreeRotation;       // +0xc0
    char padc8[0x60];
    bool bFreeRotationEnabled;   // +0x128
    bool bZoomingInto1st;
    bool bShow3rdPersonModel;
    bool bPreserveRotation;
    bool bAnimatorMode;          // +0x12c
    bool bApplyOffsets;
    bool bTogglePOVPressRegistered;
    bool bWasUsingScreenSpaceLastFrame; // +0x12f
    void SetFreeRotationMode(bool abCameraEnable, bool abModifyRotation) throw();
};

void ThirdPersonState::SetFreeRotationMode(bool abCameraEnable, bool abModifyRotation) throw()
{
    NiPointer<Actor> sptarget;
    if (rCamera->PlayerCamera_GetCameraTarget(sptarget)) {
        bool busingScreenSpaceMovement = Actor_UseScreenSpaceMovement(sptarget) && rCamera->InVanity();
        bool btargetMoving = Actor_GetDesiredSpeed(sptarget) > 0.0f || (sptarget->flags130 & 0x1e0000) == 0x100000;
        bool bEnable = (abCameraEnable && (!btargetMoving || busingScreenSpaceMovement)) || sptarget->ShouldPivotToFaceCamera();
        bEnable = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12) ? true : bEnable;
        if (bFreeRotationEnabled != bEnable && !BSTSingletonSDMBase_pinstanceS_PlayerControls->b8a && !bAnimatorMode) {
            if (abModifyRotation && !bWasUsingScreenSpaceLastFrame && (btargetMoving || !abCameraEnable) && sptarget == TESObjectREFR_pPlayerRefr) {
                Actor_ModHeading(sptarget, FreeRotation.x);
                Actor_ModLooking(sptarget, -FreeRotation.y);
            }
            if (busingScreenSpaceMovement) {
                FreeRotation.x = sptarget->GetHeading();
            } else {
                FreeRotation = NiPoint2_ZERO;
            }
            bFreeRotationEnabled = bEnable;
        }
        bWasUsingScreenSpaceLastFrame = busingScreenSpaceMovement;
    }
}
}   // namespace ns_ThirdPersonState_SetFreeRotationMode

// @f4 0x141252300  game/ai/camera/ThirdPersonState.cpp:1048
namespace ns_ThirdPersonState_ShouldHandleEvent {
class ThirdPersonState;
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
extern int UserEvents_QZoomIn_local_static_guard;
extern void* UserEvents_QTogglePOV_TogglePOVStr;
extern void* UserEvents_QZoomIn_ZoomInStr;
Object3* UserEvents_QZoomOut(void*);
unsigned char ThirdPersonState_lambda_e67d1fa2_operator_call(void*);
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_UserEvents_QTogglePOV_TogglePOVStr();
void atexit_UserEvents_QZoomIn_ZoomInStr();

bool ThirdPersonState_ShouldHandleEvent(ThirdPersonState* apArg1, InputEvent* apEvent)
{
    int tmp;
    if ((UserEvents_QTogglePOV_local_static_guard & 1) == 0)
    {
        UserEvents_QTogglePOV_local_static_guard |= 1;
        BSFixedString_ctor_char(&UserEvents_QTogglePOV_TogglePOVStr, "TogglePOV");
        atexit_atonexit(atexit_UserEvents_QTogglePOV_TogglePOVStr);
    }
    Object2* result3 = apEvent->QUserEvent();
    if (result3->m0 != UserEvents_QTogglePOV_TogglePOVStr)
    {
        if ((UserEvents_QZoomIn_local_static_guard & 1) == 0)
        {
            UserEvents_QZoomIn_local_static_guard |= 1;
            BSFixedString_ctor_char(&UserEvents_QZoomIn_ZoomInStr, "ZoomIn");
            atexit_atonexit(atexit_UserEvents_QZoomIn_ZoomInStr);
        }
        Object2* result6 = apEvent->QUserEvent();
        if (result6->m0 != UserEvents_QZoomIn_ZoomInStr)
        {
            Object3* zoomOutString = UserEvents_QZoomOut(UserEvents_QZoomIn_ZoomInStr);
            Object2* result8 = apEvent->QUserEvent();
            if (result8->m0 != zoomOutString->pData)
            {
                goto tail_p2;
            }
        }
    }
    unsigned char result9 = ThirdPersonState_lambda_e67d1fa2_operator_call(&tmp);
    if (result9 == 0)
    {
        return true;
    }
    tail_p2:
    return false;
}
}   // namespace ns_ThirdPersonState_ShouldHandleEvent

// @f4 0x141252710  game/ai/camera/ThirdPersonState.cpp:1303
namespace ns_ThirdPersonState_SetAnimatedBone {
struct Object {
    uint64_t unk00;
    uint64_t unk08;
};

struct NiAVObject {
    virtual void unk00() = 0;
    virtual void DeleteThis() = 0;
    long m_uiRefCount;
    Object m_kName;
};

struct ThirdPersonState {
    uint8_t unk00[0xc8];
    void* AnimatedBoneName;
    uint8_t unkd0[0x10];
    NiAVObject* spAnimatedBone;
    uint8_t unke8[0x30];
    float fAnimationBlend;
    float fAnimationBlendDirection;
    void SetAnimatedBone(NiAVObject* incoming, bool flag);
};

extern Object BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char atexit_BSFixedString_QEmptyString_empty;

void BSFixedString_ctor_char(Object* name, const char* text);
void atexit_atonexit(void* arg);
void BSFixedString_operator_assign(void* target, const Object* name);

void ThirdPersonState::SetAnimatedBone(NiAVObject* apBone, bool abBlendAnimation)
{
    NiAVObject* previous = spAnimatedBone;
    if (previous != apBone)
    {
        if (apBone != 0)
            _InterlockedIncrement(&apBone->m_uiRefCount);
        spAnimatedBone = apBone;
        if (previous != 0 && _InterlockedDecrement(&previous->m_uiRefCount) == 0)
            previous->DeleteThis();
    }

    NiAVObject* current = spAnimatedBone;
    const Object* name;
    if (current != 0)
    {
        name = &current->m_kName;
    }
    else
    {
        uint32_t initFlags = BSFixedString_QEmptyString_local_static_guard;
        name = &BSFixedString_QEmptyString_empty;
        if ((initFlags & 1) == 0)
        {
            BSFixedString_QEmptyString_local_static_guard = initFlags | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
    }
    BSFixedString_operator_assign(&AnimatedBoneName, name);

    current = spAnimatedBone;
    float one = 1.0f;
    fAnimationBlendDirection = (current != 0) ? one : -1.0f;
    if (!abBlendAnimation)
    {
        fAnimationBlend = (current != 0) ? one : 0.0f;
    }
    else if (current != 0)
    {
        fAnimationBlend = 0.0f;
    }
}
}   // namespace ns_ThirdPersonState_SetAnimatedBone

// @f4 0x141252820  game/ai/camera/ThirdPersonState.cpp:1244
namespace ns_ThirdPersonState_SaveGame {


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};



// src: RTTI (TESCameraState)
class TESCameraState
{
public:
    virtual ~TESCameraState();
    virtual void ShouldHandleEvent();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t pad08[0x28 - 0x08];
};

// src: PC_PDB_2019 (ThirdPersonState)
class ThirdPersonState : public TESCameraState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    NiQuaternion Rotation;                  // 28
    NiQuaternion AnimationRotation;         // 38
    NiPoint3 Translation;                   // 48
    NiPoint3 PreCollisionTranslation;       // 54
    NiPoint3 TargetShoulderOffset;          // 60
    NiPoint3 CurrentShoulderOffset;         // 6c
    NiPoint3 AnimationTranslation;          // 78
    NiPoint3 LastTranslation;               // 84
    NiPoint3 RootOffset;                    // 90
    NiPoint3 SideOffsetCollisionBlend;      // 9c
    NiPoint3 NearestHit;                    // a8
    NiPoint3 NearestHitDir;                 // b4
    NiPoint2 FreeRotation;                  // c0
    BSFixedString AnimatedBoneName;         // c8
    NiAVObject* p3rdPersonCameraObj;        // d0
    NiNode* p3rdPersonFOVControl;           // d8
    NiAVObject* spAnimatedBone;             // e0
    float fTargetZoomOffset;                // e8
    float fCurrentZoomOffset;               // ec
    float fTargetYaw;                       // f0
    float fCurrentYaw;                      // f4
    float fCameraHeightAdjust;              // f8
    float fSavedZoomOffset;                 // fc
    float fPitchZoomOffset;                 // 100
    float fZoomChange;                      // 104
    NiPoint2 _StartTogglePOVFreeRot;        // 108
    float fCollisionRecoveryFactor;         // 110
    float fSavedCollisionPercent;           // 114
    float fAnimationBlend;                  // 118
    float fAnimationBlendDirection;         // 11c
    float fSearchDistanceBlend;             // 120
    float fSearchLastCameraYaw;             // 124
    bool bFreeRotationEnabled;              // 128
    bool bZoomingInto1st;                   // 129
    bool bShow3rdPersonModel;               // 12a
    bool bPreserveRotation;                 // 12b
    bool bAnimatorMode;                     // 12c
    bool bApplyOffsets;                     // 12d
    bool bTogglePOVPressRegistered;         // 12e
    bool bWasUsingScreenSpaceLastFrame;     // 12f
    bool bIronSights;                       // 130
};

// src: PC_PDB_2019 0x141252820
void ThirdPersonState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(TargetShoulderOffset);
    apSaveGameBuffer->Write(fTargetZoomOffset);
    apSaveGameBuffer->Write(FreeRotation);
    apSaveGameBuffer->Write(bFreeRotationEnabled);
    apSaveGameBuffer->Write(fSavedZoomOffset);
    apSaveGameBuffer->SaveString(AnimatedBoneName.QString(), 0);
    apSaveGameBuffer->Write(bWasUsingScreenSpaceLastFrame);
}
}   // namespace ns_ThirdPersonState_SaveGame

// @f4 0x1412529a0  game/ai/camera/ThirdPersonState.cpp:1257
struct ThirdPersonState
{
    char pad0[0x60];
    uint32_t TargetShoulderOffset_x; // +0x60
    char pad64[0x84];
    uint32_t fTargetZoomOffset; // +0xE8
};

uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSLoadGameBuffer_LoadStringA_BSFixedString(uint64_t, uint64_t);

void ThirdPersonState_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x60, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    *reinterpret_cast<uint32_t*>(self + 0x6c) = reinterpret_cast<ThirdPersonState*>(self)->TargetShoulderOffset_x;
    *reinterpret_cast<uint32_t*>(self + 0x70) = *reinterpret_cast<const uint32_t*>(self + 0x64);
    *reinterpret_cast<uint32_t*>(self + 0x74) = *reinterpret_cast<const uint32_t*>(self + 0x68);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0xe8, 4, 4);
    *reinterpret_cast<uint32_t*>(self + 0xec) = reinterpret_cast<ThirdPersonState*>(self)->fTargetZoomOffset;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0xc0, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x4), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x128, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0xfc, 4, 4);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, self + 0xc8);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x12f, 1, 1);
}

// @f4 0x141252a90  game/ai/camera/ThirdPersonState.cpp:1273
namespace ns_ThirdPersonState_Revert {
struct ThirdPersonState
{
    char pad0[0x38];
    uint32_t AnimationRotation_m_fW; // +0x38
    char pad3C[0x84];
    uint64_t FreeRotation; // +0xC0
    char padC8[0x18];
    uint64_t spAnimatedBone; // +0xE0
    char padE8[0x20];
    uint64_t _StartTogglePOVFreeRot; // +0x108
    char pad110[0xC];
    uint32_t fAnimationBlendDirection; // +0x11C
    char pad120[0xF];
    uint8_t bWasUsingScreenSpaceLastFrame; // +0x12F
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int NiQuaternion_IDENTITY;
extern int NiQuaternion_IDENTITY_m_fX;
extern int NiQuaternion_IDENTITY_m_fY;
extern int NiQuaternion_IDENTITY_m_fZ;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char BSFixedString_QEmptyString_empty[];
extern unsigned char atexit_BSFixedString_QEmptyString_empty[];
extern unsigned char NiPoint2_ZERO[];

void BSFixedString_ctor_char(void*, const char*);
void BSFixedString_operator_assign(void*, void*);
extern "C" int atexit(void (*)());

struct ShoulderGroup
{
    Point3 target;
    Point3 current;
};

void ThirdPersonState_Revert(__int64 a0)
{
    uint32_t startRot[2];
    uint64_t zero = 0;

    startRot[0] = 0x7f7fffff;
    ((fields::ThirdPersonState *)a0)->Translation_x = NiPoint3_ZERO;
    startRot[1] = 0x7f7fffff;
    __int64 self = a0;
    ThirdPersonState* pThirdPersonState = reinterpret_cast<ThirdPersonState*>(self);
    ((fields::ThirdPersonState *)a0)->Translation_y = NiPoint3_ZERO_y;
    ((fields::ThirdPersonState *)a0)->Translation_z = NiPoint3_ZERO_z;

    *(uint32_t *)&((fields::ThirdPersonState *)a0)->Rotation_m_fW = (uint32_t)NiQuaternion_IDENTITY;
    *(uint32_t *)&((fields::ThirdPersonState *)a0)->Rotation_m_fX = (uint32_t)NiQuaternion_IDENTITY_m_fX;
    *(uint32_t *)&((fields::ThirdPersonState *)a0)->Rotation_m_fY = (uint32_t)NiQuaternion_IDENTITY_m_fY;
    *(uint32_t *)&((fields::ThirdPersonState *)a0)->Rotation_m_fZ = (uint32_t)NiQuaternion_IDENTITY_m_fZ;

    ShoulderGroup* sh = (ShoulderGroup*)(a0 + 0x60);
    sh->target.x = NiPoint3_ZERO;
    sh->target.y = NiPoint3_ZERO_y;
    sh->target.z = NiPoint3_ZERO_z;
    ((uint32_t*)&sh->current.x)[0] = ((uint32_t*)&sh->target.x)[0];
    ((uint32_t*)&sh->current.y)[0] = ((uint32_t*)&sh->target.y)[0];
    ((uint32_t*)&sh->current.z)[0] = ((uint32_t*)&sh->target.z)[0];

    uint64_t rotPair = *(uint64_t*)startRot;
    *(uint32_t *)&((fields::ThirdPersonState *)a0)->fPitchZoomOffset = (uint32_t)zero;
    *(uint64_t*)(a0 + 0xe8) = zero;
    *(uint32_t *)&((fields::ThirdPersonState *)a0)->fZoomChange = 0x7f7fffff;
    reinterpret_cast<ThirdPersonState*>(a0)->_StartTogglePOVFreeRot = rotPair;

    uint64_t freeRot = *(uint64_t*)NiPoint2_ZERO;
    *(uint32_t*)(a0 + 0x128) = 1;
    *(uint32_t *)&((fields::ThirdPersonState *)a0)->fSavedZoomOffset = (uint32_t)zero;
    reinterpret_cast<ThirdPersonState*>(a0)->FreeRotation = freeRot;
    *(uint8_t *)&((fields::ThirdPersonState *)a0)->bAnimatorMode = (uint8_t)zero;

    void* bone = *&((fields::ThirdPersonState *)a0)->spAnimatedBone_m_pObject;
    if (bone)
    {
        pThirdPersonState->spAnimatedBone = zero;
        ((NiRefObject *)bone)->DecRefCount();
    }

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, "");
        atexit((void (*)())(void*)atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign((uint8_t*)self + 0xc8, BSFixedString_QEmptyString_empty);

    pThirdPersonState->AnimationRotation_m_fW = (uint32_t)NiQuaternion_IDENTITY;
    *(uint32_t*)(self + 0x3c) = (uint32_t)NiQuaternion_IDENTITY_m_fX;
    *(uint32_t*)(self + 0x40) = (uint32_t)NiQuaternion_IDENTITY_m_fY;
    *(uint32_t*)(self + 0x44) = (uint32_t)NiQuaternion_IDENTITY_m_fZ;
    ((float*)(self + 0x78))[0] = NiPoint3_ZERO;
    ((float*)(self + 0x7c))[0] = NiPoint3_ZERO_y;
    ((float*)(self + 0x80))[0] = NiPoint3_ZERO_z;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *(uint32_t*)(self + 0x118) = (uint32_t)zero;
    pThirdPersonState->fAnimationBlendDirection = 0x3f800000;
    pThirdPersonState->bWasUsingScreenSpaceLastFrame = (uint8_t)zero;
    *(uint64_t*)(self + 0x110) = 0x7f7fffff;
    ((float*)(self + 0x54))[0] = NiPoint3_ZERO;
    ((float*)(self + 0x58))[0] = NiPoint3_ZERO_y;
    ((float*)(self + 0x5c))[0] = NiPoint3_ZERO_z;
}
}   // namespace ns_ThirdPersonState_Revert

// @f4 0x141253590  game/ai/camera/ThirdPersonState.cpp:1073
namespace ns_ThirdPersonState_HandleLookInput {
struct BSHandleRefObject;
struct HandleMethods {
  void *destructor;
  void (*release)(BSHandleRefObject *);
};
struct BSHandleRefObject {
  HandleMethods *methods;
  long m_uiRefCount;
  void release() {
    if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3ff) == 0)
      methods->release(this);
  }
};
struct CameraActor;
struct ActorMethods {
  void *beforeCameraCheck[277];
  bool (*shouldPivotToFaceCamera)(CameraActor *);
};
struct CameraActor {
  ActorMethods *methods;
  char formState[24];
  BSHandleRefObject handle;
};
struct Camera;
extern CameraActor *TESObjectREFR_pPlayerRefr;
extern float fFreeRotationDialogueSpeed_G_uValue_str, fFreeRotationSpeed_G_uValue_str, appTimer_fRealTimeDelta, fPlayerMaxLookDown_uValue_str,
    DEG_TO_RAD_ThirdPersonState, fPlayerMaxLookUp_uValue_str, fPitchZoomOutMaxDist_G_uValue_str;
bool PlayerCamera_GetCameraTarget(Camera *, CameraActor **);
bool PlayerCamera_QCameraEquals(Camera *, unsigned);
void BSWrap_float(float *, float, float);
float Actor_GetLooking(CameraActor *);
void Actor_ModLooking(CameraActor *, float);
struct NiPoint2 {
  float x, y;
  NiPoint2(float a, float b) : x(a), y(b) {}
  NiPoint2 operator*(float factor) const {
    NiPoint2 result(*this);
    result.x *= factor;
    result.y *= factor;
    return result;
  }
  void operator+=(const NiPoint2 &other) {
    x += other.x;
    y += other.y;
  }
};
struct ThirdPersonState {
  char stateHeader[0x18];
  Camera *rCamera;
  char targetState[0xa0];
  NiPoint2 FreeRotation;
  char distanceState[0x38];
  float fPitchZoomOffset;
  char interpolation[0x24];
  bool bFreeRotationEnabled;
  void HandleLookInput(const NiPoint2 &input);
};
// src: ThirdPersonState RTTI slot 21 and public modding headers
void ThirdPersonState::HandleLookInput(const NiPoint2 &arInput) {
  const float pi = 3.141592654f;
  CameraActor *spTarget = 0;
  if (PlayerCamera_GetCameraTarget(rCamera, &spTarget)) {
    if (bFreeRotationEnabled) {
      if (spTarget->methods->shouldPivotToFaceCamera(spTarget))
        FreeRotation.x = 0;
      if (spTarget == TESObjectREFR_pPlayerRefr) {
        if (PlayerCamera_QCameraEquals(rCamera, 12)) {
          FreeRotation +=
              NiPoint2(arInput.x, -arInput.y) * fFreeRotationDialogueSpeed_G_uValue_str * appTimer_fRealTimeDelta;
        } else {
          FreeRotation += arInput * fFreeRotationSpeed_G_uValue_str * appTimer_fRealTimeDelta;
          BSWrap_float(&FreeRotation.x, -pi, pi);
          float base = Actor_GetLooking(spTarget);
          float high = base + pi * 0.5f, low = base - pi * 0.5f;
          if (FreeRotation.y > high)
            FreeRotation.y = high;
          else if (!(FreeRotation.y >= low))
            FreeRotation.y = low;
          Actor_ModLooking(spTarget, -FreeRotation.y);
          FreeRotation.y = 0;
        }
      } else {
        FreeRotation +=
            NiPoint2(arInput.x, -arInput.y) * fFreeRotationSpeed_G_uValue_str * appTimer_fRealTimeDelta;
        float high = -(DEG_TO_RAD_ThirdPersonState * fPlayerMaxLookDown_uValue_str),
              low = -(DEG_TO_RAD_ThirdPersonState * fPlayerMaxLookUp_uValue_str);
        if (FreeRotation.y > high)
          FreeRotation.y = high;
        else if (!(FreeRotation.y >= low))
          FreeRotation.y = low;
      }
    }
    float pitch = -Actor_GetLooking(spTarget);
    if (spTarget != TESObjectREFR_pPlayerRefr)
      pitch = FreeRotation.y;
    if (!(pitch >= 0))
      fPitchZoomOffset = pitch * (-2.0f / pi) * fPitchZoomOutMaxDist_G_uValue_str;
  }
  if (spTarget)
    spTarget->handle.release();
}
}   // namespace ns_ThirdPersonState_HandleLookInput

// @f4 0x1412538e0  game/ai/camera/ThirdPersonState.cpp:1135
namespace ns_ThirdPersonState_HandleFreeRotationInput {
// ThirdPersonState_HandleFreeRotationInput: applies a look/zoom input to a camera state.


struct Settings
{
    char pad00[0x8a];
    bool enabled;           // 0x8a
};

struct ThirdPersonState
{
    char pad00[0xc0];
    float FreeRotation_x;              // 0xc0
    char pad0c4[0xe8 - 0xc4];
    float fTargetZoomOffset;             // 0xe8
    float fCurrentZoomOffset;         // 0xec
    char pad0f0[0x104 - 0xf0];
    float fZoomChange;       // 0x104

    void ThirdPersonState_HandleFreeRotationInput(const NiPoint2* input);
};

extern Settings* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern bool bInvertYValues_G_uValue_str;
extern float fThumbstickZoomSpeed_G_uValue_str;
extern float fMinCurrentZoom_G_uValue_str;
extern float fFreeRotationSpeed_G_uValue_str;
extern float appTimer_fRealTimeDelta;

void ThirdPersonState::ThirdPersonState_HandleFreeRotationInput(const NiPoint2* arInput)
{
    if (BSTSingletonSDMBase_pinstanceS_PlayerControls->enabled) {
        float zoomdelta = fThumbstickZoomSpeed_G_uValue_str * arInput->y;
        if (bInvertYValues_G_uValue_str)
            zoomdelta *= -1.0f;
        fTargetZoomOffset -= zoomdelta;
        BSClamp(fTargetZoomOffset, fMinCurrentZoom_G_uValue_str, 1.0f);
        float change = fTargetZoomOffset - fCurrentZoomOffset;
        fZoomChange += change < 0.0f ? -change : change;
        fCurrentZoomOffset = fTargetZoomOffset;
    }
    FreeRotation_x += fFreeRotationSpeed_G_uValue_str * arInput->x * appTimer_fRealTimeDelta;
}
}   // namespace ns_ThirdPersonState_HandleFreeRotationInput

// @f4 0x1412539b0  game/ai/camera/ThirdPersonState.cpp:1382
namespace ns_ThirdPersonState_Set1stPersonSittingValues {
struct ThirdPersonState { char pad00[0xc0]; NiPoint2 FreeRotation; };   // the members used here

typedef int (*GetPlayerMode)(void* component);
typedef float (*GetPlayerAngle)(void* player);

extern unsigned char* pPlayer;
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern float DEG_360_ThirdPersonState;
extern float DEG_180_ThirdPersonState;

float Actor_GetLooking(void* player);
void Actor_SetLooking(void* player, float angle);
void PlayerCamera_SetSittingRotationPitch(void* camera, float relativeAngle, float otherAngle);
bool PlayerCamera_QCameraEquals(void* camera, uint32_t state);

// src: REASONED wraps the relative player angle before applying it to the current camera state.
void ApplyWrappedPlayerCameraAngle(const ThirdPersonState* state) {
    void* modeComponent = pPlayer + 0x128;
    auto modeMethods = *static_cast<GetPlayerMode**>(modeComponent);
    if (modeMethods[36](modeComponent) != 3 || !PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 0)) {
        return;
    }
    auto playerMethods = *reinterpret_cast<GetPlayerAngle**>(pPlayer);
    const float playerAngle = playerMethods[199](pPlayer);
    float fheading = state->FreeRotation.x - playerAngle;
    const float otherAngle = Actor_GetLooking(pPlayer);
    const float limit = DEG_180_ThirdPersonState;
    if (fheading > limit) {
        fheading -= DEG_360_ThirdPersonState;
    } else if (!(fheading >= -limit)) {
        fheading += DEG_360_ThirdPersonState;
    }
    PlayerCamera_SetSittingRotationPitch(BSTSingletonSDMBase_pinstanceS_PlayerCamera, fheading, otherAngle);
    Actor_SetLooking(pPlayer, 0.0f);
}
}   // namespace ns_ThirdPersonState_Set1stPersonSittingValues

// @f4 0x141254710  game/ai/camera/ThirdPersonState.cpp:253
namespace ns_ThirdPersonState_CameraParentUpdate {
extern "C" void* pPlayer;

struct ThirdPersonState {
    uint8_t unk00[0x28];
    void* ptr28;
};


struct Cls_c {
    float fTime;
    uint32_t unk04;
    void* pCamera;
    void* unk10;
    uint32_t FadeNodeDepth;
};

extern "C" bool ThirdPersonState_CameraParentUpdate(ThirdPersonState* self, NiAVObject* obj);

bool ThirdPersonState_CameraParentUpdate(ThirdPersonState* self, NiAVObject* apObj)
{
    void* pparent = reinterpret_cast<ThirdPersonState*>(apObj)->ptr28;
    if (pparent != nullptr) {
        void* p = pPlayer;
        void* r = reinterpret_cast<PlayerCharacter*>(p)->Get3D();
        if (apObj != r) {
            ThirdPersonState_CameraParentUpdate(self, reinterpret_cast<NiAVObject*>(pparent));
        }
        Cls_c updateData;
        updateData.fTime = 0.0f;
        updateData.pCamera = nullptr;
        updateData.unk10 = nullptr;
        updateData.FadeNodeDepth = 0;
        apObj->UpdateWorldData(reinterpret_cast<NiUpdateData*>(&updateData));
    }
    return true;
}
}   // namespace ns_ThirdPersonState_CameraParentUpdate

// @f4 0x141254790  game/ai/camera/ThirdPersonState.cpp:558
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_ThirdPersonState_GetSideCastPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class bhkWorld;

namespace CameraCaster {
    bool Pick(bhkWorld* apWorld, const NiPoint3& arOrigin, NiPoint3& arEnd, Actor*& arpHitActor, float afRadius);
}

extern volatile float real_3e99999a;   // power armor side cast blend
extern volatile float real_3f000000;   // side cast blend

class ThirdPersonState {
public:
    void GetSideCastPosition(NiPoint3& arSideOffset, NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, bhkWorld* apWorld, bool aInPowerArmor, bool aUseScreenSpaceMovement);
};

// src: PC_PDB_2019 0x141254790
void ThirdPersonState::GetSideCastPosition(NiPoint3& arSideOffset, NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, bhkWorld* apWorld, bool aInPowerArmor, bool aUseScreenSpaceMovement)
{
    const NiPoint3 kDiff = arCasterOrigin - arCasterEnd;
    const float fBlend = aInPowerArmor ? real_3e99999a : real_3f000000;
    Actor* unusedActor = 0;
    NiPoint3 sideCastEndPoint;
    sideCastEndPoint.z = kDiff.z * fBlend + arCasterEnd.z;
    sideCastEndPoint.y = kDiff.y * fBlend + arCasterEnd.y;
    sideCastEndPoint.x = kDiff.x * fBlend + arCasterEnd.x;
    const NiPoint3 kCastEnd = sideCastEndPoint;
    if (CameraCaster::Pick(apWorld, arCasterOrigin, sideCastEndPoint, unusedActor, 16.0f) && !aUseScreenSpaceMovement)
        arSideOffset = sideCastEndPoint - kCastEnd;
    arCasterOrigin = sideCastEndPoint;
}
}   // namespace ns_ThirdPersonState_GetSideCastPosition
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1412555d0  game/ai/camera/ThirdPersonState.cpp:1403
namespace ns_ThirdPersonState_GetTargetYawHelper {
extern "C" bool Actor_UseScreenSpaceMovement(void* self);

struct ThirdPersonState {
    uint8_t unk00[0x20];
    uint32_t uiID;
    uint8_t unk24[0xd0];
    float fCurrentYaw;
};

struct Vtbl {
    uint8_t unk00[0x638];
    void* unk638;
    uint8_t unk640[0x268];
    bool (*ShouldPivotToFaceCamera)(void* self);
};

extern "C" float ThirdPersonState_GetTargetYawHelper(ThirdPersonState* self, layout::NiPointer_Actor* arspTarget)
{
    void* obj = arspTarget->m_pObject;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(obj);
    if (vtbl->ShouldPivotToFaceCamera(obj)) {
        return self->fCurrentYaw;
    }
    if (Actor_UseScreenSpaceMovement(arspTarget->m_pObject) && self->uiID != 5) {
        return 0.0f;
    }
    void* obj2 = arspTarget->m_pObject;
    Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(obj2);
    return reinterpret_cast<float(*)(void*)>(vtbl2->unk638)(obj2);
}
}   // namespace ns_ThirdPersonState_GetTargetYawHelper

// @f4 0x141255650  game/ai/AIProcess.h:1380
namespace ns_ThirdPersonState_lambda_7aaf4935_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ThirdPersonState_lambda_7aaf4935_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ThirdPersonState_lambda_7aaf4935_operator_call

// @f4 0x141255680  game/ai/AIProcess.h:1395
namespace ns_ThirdPersonState_lambda_2d1a2323_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ThirdPersonState_lambda_2d1a2323_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ThirdPersonState_lambda_2d1a2323_operator_call

// @f4 0x141255990  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ThirdPersonState_lambda_d0e9b8da_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ThirdPersonState_lambda_d0e9b8da_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ThirdPersonState_lambda_d0e9b8da_operator_call

// @f4 0x141255a10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ThirdPersonState_lambda_a873896e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ThirdPersonState_lambda_a873896e_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ThirdPersonState_lambda_a873896e_operator_call

// @f4 0x141255ac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ThirdPersonState_lambda_bf8da274_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ThirdPersonState_lambda_bf8da274_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ThirdPersonState_lambda_bf8da274_operator_call

// @f4 0x141255ae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ThirdPersonState_lambda_bf8da274_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool ThirdPersonState_lambda_bf8da274_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ThirdPersonState_lambda_bf8da274_helper_func_cdecl

// @f4 0x141255b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ThirdPersonState_lambda_9929b121_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ThirdPersonState_lambda_9929b121_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ThirdPersonState_lambda_9929b121_operator_call

// @f4 0x141255b80  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ThirdPersonState_lambda_9929b121_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x141255c40  game/ai/AIProcess.h:1441
namespace ns_ThirdPersonState_lambda_993b9039_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int ThirdPersonState_lambda_993b9039_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ThirdPersonState_lambda_993b9039_operator_call

// @f4 0x141255c80  game/ai/AIProcess.h:1453
namespace ns_ThirdPersonState_lambda_b0d80f7f_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ThirdPersonState_lambda_b0d80f7f_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ThirdPersonState_lambda_b0d80f7f_operator_call

// @f4 0x141255cc0  game/ai/AIProcess.h:1441
namespace ns_ThirdPersonState_lambda_885f0b06_operator_call {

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

uint32_t ThirdPersonState_lambda_885f0b06_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ThirdPersonState_lambda_885f0b06_operator_call

// @f4 0x142ac4ec0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ThirdPersonState {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ThirdPersonState();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ThirdPersonState()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ThirdPersonState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ThirdPersonState

// @f4 0x142ac4ef0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ThirdPersonState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac4f00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ThirdPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ThirdPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ThirdPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ThirdPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ThirdPersonState

// @f4 0x142ac4f10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState

// @f4 0x142ac4f20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState

// @f4 0x142ac4f30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState

// @f4 0x142ac4f40  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ThirdPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ThirdPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ThirdPersonState);
}

// @f4 0x142ac4f50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState

// @f4 0x142ac4f60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ThirdPersonState {
extern float DEG_1_ThirdPersonState;
extern float DEG_15_ThirdPersonState;

void init_DEG_15_ThirdPersonState()
{
	DEG_15_ThirdPersonState = 15.0f * DEG_1_ThirdPersonState;
}
}   // namespace ns_init_DEG_15_ThirdPersonState

// @f4 0x142ac4f80  bscore/bscoremath.h:56
namespace ns_init_DEG_180_ThirdPersonState {
extern float DEG_1_ThirdPersonState;
extern float DEG_180_ThirdPersonState;

void init_DEG_180_ThirdPersonState()
{
	DEG_180_ThirdPersonState = 180.0f * DEG_1_ThirdPersonState;
}
}   // namespace ns_init_DEG_180_ThirdPersonState

// @f4 0x142ac4fa0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ThirdPersonState {
extern float DEG_TO_RAD_ThirdPersonState;
extern float DEG_1_ThirdPersonState;

void init_DEG_1_ThirdPersonState()
{
    DEG_1_ThirdPersonState = DEG_TO_RAD_ThirdPersonState;
}
}   // namespace ns_init_DEG_1_ThirdPersonState

// @f4 0x142ac4fc0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_ThirdPersonState {
extern float DEG_1_ThirdPersonState;
extern float DEG_360_ThirdPersonState;

void init_DEG_360_ThirdPersonState()
{
	DEG_360_ThirdPersonState = 360.0f * DEG_1_ThirdPersonState;
}
}   // namespace ns_init_DEG_360_ThirdPersonState

// @f4 0x142ac4fe0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_ThirdPersonState {
extern float DEG_1_ThirdPersonState;
extern float DEG_90_ThirdPersonState;

void init_DEG_90_ThirdPersonState()
{
	DEG_90_ThirdPersonState = 90.0f * DEG_1_ThirdPersonState;
}
}   // namespace ns_init_DEG_90_ThirdPersonState

// @f4 0x142ac5000  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ThirdPersonState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ThirdPersonState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ThirdPersonState, 0);
}

// @f4 0x142ac5300  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ThirdPersonState;
extern float fBS2HkScaleSC_ThirdPersonState;

void init_bhkConvert_fBS2HkScaleSC_ThirdPersonState()
{
    fBS2HkScaleSC_ThirdPersonState = 1.0f / fHk2BSScaleSC_ThirdPersonState;
}

// @f4 0x142ac55c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ThirdPersonState {
extern float DEG_15_ThirdPersonState;
extern float fMaxAngleToConsiderForwardC_ThirdPersonState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ThirdPersonState()
{
    fMaxAngleToConsiderForwardC_ThirdPersonState = DEG_15_ThirdPersonState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ThirdPersonState

// @f4 0x142ac55e0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ThirdPersonState {
extern float DEG_15_ThirdPersonState;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ThirdPersonState;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ThirdPersonState()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ThirdPersonState = DEG_15_ThirdPersonState;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ThirdPersonState

// @f4 0x142ac5c90  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ThirdPersonState {
extern float DEG_1_ThirdPersonState;
extern float fSmallAngleS_ThirdPersonState;

void init_Movement_Constants_fSmallAngleS_ThirdPersonState()
{
    fSmallAngleS_ThirdPersonState = DEG_1_ThirdPersonState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ThirdPersonState

// @f4 0x142ac5cb0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ThirdPersonState {
extern float DEG_1_ThirdPersonState;
extern float fSmallAngleSpeedS_ThirdPersonState;

void init_Movement_Constants_fSmallAngleSpeedS_ThirdPersonState()
{
    fSmallAngleSpeedS_ThirdPersonState = DEG_1_ThirdPersonState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ThirdPersonState

// @f4 0x142ac5f00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ThirdPersonState {
extern float fBS2HkScaleSC_ThirdPersonState;
extern float vBS2HkScaleSC_ThirdPersonState;
extern float vBS2HkScaleSC_m128_f32_1_ThirdPersonState;
extern float vBS2HkScaleSC_m128_f32_2_ThirdPersonState;

// Copies one float setting into three consecutive globals.
void init_bhkConvert_vBS2HkScaleSC_ThirdPersonState()
{
    float value = fBS2HkScaleSC_ThirdPersonState;
    vBS2HkScaleSC_ThirdPersonState = value;
    vBS2HkScaleSC_m128_f32_1_ThirdPersonState = value;
    vBS2HkScaleSC_m128_f32_2_ThirdPersonState = value;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ThirdPersonState

// @f4 0x142ac5f30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ThirdPersonState {
extern float fHk2BSScaleSC_ThirdPersonState;
extern float vHk2BSScaleSC_ThirdPersonState;
extern float vHk2BSScaleSC_m128_f32_1_ThirdPersonState;
extern float vHk2BSScaleSC_m128_f32_2_ThirdPersonState;

void init_bhkConvert_vHk2BSScaleSC_ThirdPersonState()
{
	vHk2BSScaleSC_ThirdPersonState = fHk2BSScaleSC_ThirdPersonState;
	vHk2BSScaleSC_m128_f32_1_ThirdPersonState = fHk2BSScaleSC_ThirdPersonState;
	vHk2BSScaleSC_m128_f32_2_ThirdPersonState = fHk2BSScaleSC_ThirdPersonState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ThirdPersonState

// @f4 0x142bef810
extern "C" extern NiPtrElem BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[1 << 21];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bef870
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ThirdPersonState()
{
}

// @f4 0x142bef880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ThirdPersonState

// @f4 0x142bef890
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ThirdPersonState

// @f4 0x142bef8a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ThirdPersonState

// @f4 0x142bef8b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ThirdPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ThirdPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ThirdPersonState

// @f4 0x142bef8c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ThirdPersonState

// @f4 0x142bef950
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ThirdPersonState::Update::camTarget'

extern char camTarget_ThirdPersonState;
void BSFixedString_dtor(void *object);

void atexit_ThirdPersonState_Update_camTarget() { BSFixedString_dtor(&camTarget_ThirdPersonState); }
