// Functions of game/ai/camera/AutoVanityState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/TESCamera.h"
#include "shared/NiQuaternion.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x141241b50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AutoVanityState_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AutoVanityState_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_AutoVanityState_lambda_3917b636_operator_call

// @f4 0x141241ba0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AutoVanityState_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AutoVanityState_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AutoVanityState_lambda_4b841932_operator_call

// @f4 0x141241bf0  game/ai/camera/AutoVanityState.cpp:42
// src: RTTI
class BSInputEventUser
{
public:
    BSInputEventUser() {}
    virtual ~BSInputEventUser();

    void AutoVanityState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void BSInputEventUser::AutoVanityState_dtor()
{
    this->BSInputEventUser::BSInputEventUser();
}

// @f4 0x141241c10  game/ai/camera/AutoVanityState.cpp:46
namespace ns_AutoVanityState_Begin {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;  // 08
};

// src: modding community (TESObjectREFR: vtable slot 199 gives a float; its BSHandleRefObject base at +0x20)
class Actor {
public:
    virtual void v000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v005();
    virtual void v006();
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
    virtual void v050();
    virtual void v051();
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
    virtual void v076();
    virtual void v077();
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
    virtual void v112();
    virtual void v113();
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
    virtual void v139();
    virtual void v140();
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
    virtual void v161();
    virtual void v162();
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
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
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
    virtual float GetHeading();

    uint8_t unk08[0x18];
    NiRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference, released by hand)
struct NiPointer_Actor {
    Actor* m_pObject;

    void Release() throw()
    {
        if (m_pObject) {
            NiRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

class PlayerCamera;
bool PlayerCamera_GetCameraTarget(PlayerCamera* camera, NiPointer_Actor* target) throw();  // the camera's target reference
class PlayerCharacter;
extern PlayerCharacter* pPlayer;                   // the player character (modding community: PlayerCharacter singleton)
void PlayerCharacter_Show1stPerson(PlayerCharacter* player, bool flag) throw();  // a player update
void SendHUDMessage_AutoVanityMode(bool flag) throw();                    // a global update

// src: RTTI (.?AVAutoVanityState@@, a TESCameraState); fields from this function
struct AutoVanityState {
    uint8_t unk00[0x18];
    PlayerCamera* rCamera;   // 18
    uint8_t unk20[8];
    float fAutoVanityRot;            // 28
};

// src: RTTI (slot 9 of AutoVanityState's vtable). When the camera has a target,
// updates the player, keeps the target's slot-199 value at +0x28 and runs SendHUDMessage_AutoVanityMode.
void AutoVanityState_Begin(AutoVanityState* state)
{
    NiPointer_Actor target;
    target.m_pObject = 0;
    if (PlayerCamera_GetCameraTarget(state->rCamera, &target)) {
        PlayerCharacter_Show1stPerson(pPlayer, false);
        state->fAutoVanityRot = target.m_pObject->GetHeading();
        SendHUDMessage_AutoVanityMode(true);
    }
    target.Release();
}
}   // namespace ns_AutoVanityState_Begin

// @f4 0x141241e40  game/ai/camera/AutoVanityState.cpp:67
namespace ns_AutoVanityState_End {
extern void SendHUDMessage_AutoVanityMode(unsigned int value);
void AutoVanityState_End()
{
    SendHUDMessage_AutoVanityMode(0);
}
}   // namespace ns_AutoVanityState_End

// @f4 0x141241e50  game/ai/camera/AutoVanityState.cpp:113
namespace ns_AutoVanityState_GetRotation {
// The auto-vanity camera's rotation: a quaternion from the angles 0, 0 and the value at +0x28.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.



// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (AutoVanityState)
class AutoVanityState : public TESCameraState
{
public:
    void GetRotation(NiQuaternion& rotation) const;   // AutoVanityState's GetRotation (src: CommonLibF4 TESCamera.h, slot 0C)

    unsigned char unknown020[0x8];
    float fAutoVanityRot;   // 028
};

void AutoVanityState::GetRotation(NiQuaternion& arRotation) const
{
    arRotation.FromEulerAnglesXYZ(0.0f, 0.0f, fAutoVanityRot);
}
}   // namespace ns_AutoVanityState_GetRotation

// @f4 0x141241e70  game/ai/camera/AutoVanityState.cpp:120
extern "C" void NiQuaternion_ToRotation(void* self, void* out);
extern "C" void AutoVanityState_GetTranslation_NiMatrix3(void* self, void* arg, void* out);

struct VTable {
    uint64_t unk_field_1[12];
    void (*GetRotation)(void* self, void* out);
};

struct Object {
    VTable* vtable;
};

extern "C" void AutoVanityState_GetTranslation(Object* self, void* arTranslation)
{
    uint8_t rotation[0x10];
    uint8_t rotMatrix[0x30];
    self->vtable->GetRotation(self, rotation);
    NiQuaternion_ToRotation(rotation, rotMatrix);
    AutoVanityState_GetTranslation_NiMatrix3(self, arTranslation, rotMatrix);
}

// @f4 0x141241ec0  game/ai/camera/AutoVanityState.cpp:135
namespace ns_AutoVanityState_GetTranslation_NiMatrix3 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  void operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
  }
};
class NiMatrix3 {
public:
  __m128 m_pEntry[3];
  NiPoint3 operator*(const NiPoint3 &p) const {
    NiPoint3 out = {p.x * m_pEntry[0].m128_f32[0] + p.y * m_pEntry[1].m128_f32[0] +
                        p.z * m_pEntry[2].m128_f32[0],
                    p.x * m_pEntry[0].m128_f32[1] + p.y * m_pEntry[1].m128_f32[1] +
                        p.z * m_pEntry[2].m128_f32[1],
                    p.x * m_pEntry[0].m128_f32[2] + p.y * m_pEntry[1].m128_f32[2] +
                        p.z * m_pEntry[2].m128_f32[2]};
    return out;
  }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void release() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
struct CameraNode {
  virtual ~CameraNode();
  virtual void DeleteThis();
  long references;
  char nodeState[0xa0 - 12];
  NiPoint3 translation;
};
struct Actor;
struct ActorMethods {
  void *formMethods[139];
  CameraNode *(*Get3D)(Actor *, bool);
};
struct Actor {
  ActorMethods *methods;
  char formState[0x18];
  NiRefObject handle;
  float GetEyeLevel();
};
struct NiPointer_Actor {
  Actor *m_pObject;
  NiPointer_Actor() : m_pObject(0) {}
  Actor *operator->() const { return m_pObject; }
  operator Actor *() const { return m_pObject; }
  void release() {
    if (m_pObject) {
      m_pObject->handle.release();
    }
  }
};
struct PlayerCamera {
  bool PlayerCamera_GetCameraTarget(NiPointer_Actor &);
  bool ApplyCameraCaster(const NiPoint3 &, NiPoint3 &, Actor *&, void *);
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool);
};

extern Actor *TESObjectREFR_pPlayerRefr;
extern NiPoint3 NiPoint3_ZERO;
extern float fDefaultAutoVanityZoom_G_uValue_str, fVertibirdAutoVanityZoom_G_uValue_str;
class AutoVanityState {
  char state[0x18];
  PlayerCamera *rCamera;

protected:
  void GetTranslation(NiPoint3 &, const NiMatrix3 &) const;
};
// src: PC_PDB_2019 0x141241ec0
void AutoVanityState::GetTranslation(NiPoint3 &arTranslation,
                                     const NiMatrix3 &arRotation) const {
  NiPointer_Actor spTarget;
  if (rCamera->PlayerCamera_GetCameraTarget(spTarget)) {
    CameraNode *node = spTarget->methods->Get3D(spTarget, false);
    if (node) {
      _InterlockedIncrement(&node->references);
      arTranslation = node->translation;
      arTranslation.z += spTarget->GetEyeLevel();
      NiPoint3 casterOrigin = {arTranslation.x, arTranslation.y,
                               arTranslation.z};
      NiPoint3 zoomVec;
      zoomVec = NiPoint3_ZERO;
      if (spTarget == TESObjectREFR_pPlayerRefr)
        zoomVec.y -= fDefaultAutoVanityZoom_G_uValue_str;
      else
        zoomVec.y -= fVertibirdAutoVanityZoom_G_uValue_str;
      arTranslation += arRotation * zoomVec;
      Actor *pcollideActor = 0;
      rCamera->ApplyCameraCaster(casterOrigin, arTranslation, pcollideActor, 0);
      rCamera->CollideAndFadeOutActor(arTranslation, pcollideActor, true);
      long count = _InterlockedDecrement(&node->references);
      if (!count)
        node->DeleteThis();
    }
  } else {
    arTranslation = NiPoint3_ZERO;
  }
  spTarget.release();
}
}   // namespace ns_AutoVanityState_GetTranslation_NiMatrix3

// @f4 0x141242140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AutoVanityState_lambda_b2de4287_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AutoVanityState_lambda_b2de4287_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_AutoVanityState_lambda_b2de4287_operator_call

// @f4 0x1412421c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AutoVanityState_lambda_081887cf_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool AutoVanityState_lambda_081887cf_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_AutoVanityState_lambda_081887cf_operator_call

// @f4 0x141242250  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AutoVanityState_lambda_1e63a5f8_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AutoVanityState_lambda_1e63a5f8_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AutoVanityState_lambda_1e63a5f8_operator_call

// @f4 0x141242270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AutoVanityState_lambda_1e63a5f8_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool AutoVanityState_lambda_1e63a5f8_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AutoVanityState_lambda_1e63a5f8_helper_func_cdecl

// @f4 0x1412422c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AutoVanityState_lambda_92ae5155_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AutoVanityState_lambda_92ae5155_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AutoVanityState_lambda_92ae5155_operator_call

// @f4 0x141242310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AutoVanityState_lambda_92ae5155_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AutoVanityState_lambda_92ae5155_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AutoVanityState_lambda_92ae5155_helper_func_cdecl

// @f4 0x142ac2650  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_AutoVanityState

// @f4 0x142ac2680  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_AutoVanityState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac2690  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState

// @f4 0x142ac26a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState

// @f4 0x142ac26b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState

// @f4 0x142ac26c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float DEG_15_AutoVanityState;

void init_DEG_15_AutoVanityState()
{
	DEG_15_AutoVanityState = 15.0f * DEG_1_AutoVanityState;
}
}   // namespace ns_init_DEG_15_AutoVanityState

// @f4 0x142ac26e0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_AutoVanityState;
extern float DEG_1_AutoVanityState;

void init_DEG_1_AutoVanityState()
{
    DEG_1_AutoVanityState = DEG_TO_RAD_AutoVanityState;
}

// @f4 0x142ac2700  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AutoVanityState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AutoVanityState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AutoVanityState, 0);
}

// @f4 0x142ac2780  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_AutoVanityState {
extern float fHk2BSScaleSC_AutoVanityState;
extern float fBS2HkScaleSC_AutoVanityState;

void init_bhkConvert_fBS2HkScaleSC_AutoVanityState()
{
    fBS2HkScaleSC_AutoVanityState = 1.0f / fHk2BSScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_AutoVanityState

// @f4 0x142ac2810  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState {
extern float DEG_15_AutoVanityState;
extern float fMaxAngleToConsiderForwardC_AutoVanityState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState()
{
    fMaxAngleToConsiderForwardC_AutoVanityState = DEG_15_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_AutoVanityState

// @f4 0x142ac2830  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float fSmallAngleS_AutoVanityState;

void init_Movement_Constants_fSmallAngleS_AutoVanityState()
{
    fSmallAngleS_AutoVanityState = DEG_1_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_AutoVanityState

// @f4 0x142ac2850  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState {
extern float DEG_1_AutoVanityState;
extern float fSmallAngleSpeedS_AutoVanityState;

void init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState()
{
    fSmallAngleSpeedS_AutoVanityState = DEG_1_AutoVanityState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_AutoVanityState

// @f4 0x142ac28e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_AutoVanityState {
extern float fBS2HkScaleSC_AutoVanityState;
extern float vBS2HkScaleSC_AutoVanityState;
extern float vBS2HkScaleSC_m128_f32_1_AutoVanityState;
extern float vBS2HkScaleSC_m128_f32_2_AutoVanityState;

void init_bhkConvert_vBS2HkScaleSC_AutoVanityState()
{
	vBS2HkScaleSC_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
	vBS2HkScaleSC_m128_f32_1_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
	vBS2HkScaleSC_m128_f32_2_AutoVanityState = fBS2HkScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_AutoVanityState

// @f4 0x142ac2910  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_AutoVanityState {
extern float fHk2BSScaleSC_AutoVanityState;
extern float vHk2BSScaleSC_AutoVanityState;
extern float vHk2BSScaleSC_m128_f32_1_AutoVanityState;
extern float vHk2BSScaleSC_m128_f32_2_AutoVanityState;

void init_bhkConvert_vHk2BSScaleSC_AutoVanityState()
{
	vHk2BSScaleSC_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
	vHk2BSScaleSC_m128_f32_1_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
	vHk2BSScaleSC_m128_f32_2_AutoVanityState = fHk2BSScaleSC_AutoVanityState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_AutoVanityState

// @f4 0x142bee450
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

// @f4 0x142bee4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AutoVanityState

// @f4 0x142bee4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AutoVanityState

// @f4 0x142bee4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AutoVanityState
