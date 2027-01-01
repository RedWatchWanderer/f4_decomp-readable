// Functions of game/magic/EnhanceWeaponEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "Actor.h"
#include <type_traits>
#include "TESForm.h"
#include "shared/Collector.h"
#include "shared/FlagValue.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerPair.h"
#include "shared/BGSEquipIndex.h"
#include "BSTEventSink.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/EnhanceWeaponEffect.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/EffectArchetypes.h"
#include "enums/INVENTORY_EVENT.h"
#include "types/EnchantmentItem.h"
#include "types/EquippedItem.h"
#include "types/EquippedWeapon.h"
#include "layout/BGSObjectInstance.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/EffectSetting.h"
#include "layout/EffectSetting_EffectSettingData.h"
#include "layout/EquippedItem.h"

// @f4 0x140d22510  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EnhanceWeaponEffect_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool EnhanceWeaponEffect_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_3917b636_operator_call

// @f4 0x140d22560  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EnhanceWeaponEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EnhanceWeaponEffect_lambda_4b841932_operator_call

// @f4 0x140d225c0  game/ai/AIProcess.h:1380
namespace ns_EnhanceWeaponEffect_lambda_a06376a7_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int EnhanceWeaponEffect_lambda_a06376a7_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_a06376a7_operator_call

// @f4 0x140d225f0  game/ai/AIProcess.h:1395
namespace ns_EnhanceWeaponEffect_lambda_15025c6c_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int EnhanceWeaponEffect_lambda_15025c6c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_15025c6c_operator_call

// @f4 0x140d22630  game/magic/EnhanceWeaponEffect.cpp:191
namespace ns_EnhanceWeaponEffect_lambda_af7db0ed_operator_call {
extern "C" void* Actor_GetCurrentWeaponEnchantment(void* self, uint32_t id);

struct EnhanceWeaponEffect_lambda_af7db0ed_operator_call_Struct {
    uint8_t* ballEnchanted;
    uint64_t* pcasterActor;
    uint8_t* bfound;
};

extern "C" bool EnhanceWeaponEffect_lambda_af7db0ed_operator_call(EnhanceWeaponEffect_lambda_af7db0ed_operator_call_Struct* self, EquippedWeapon* arEquippedWeapon)
{
    uint32_t id = arEquippedWeapon->EquipIndex.uiIndex;
    void* result = Actor_GetCurrentWeaponEnchantment(*reinterpret_cast<void**>(self->pcasterActor), id);
    *self->ballEnchanted = (result != nullptr);
    *self->bfound = 1;
    return *self->ballEnchanted != 0;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_af7db0ed_operator_call

// @f4 0x140d22690  game/magic/EnhanceWeaponEffect.cpp:292
namespace ns_EnhanceWeaponEffect_lambda_1214fe9e_operator_call {
// addr: 0x140d22690
// src: PC_PDB_2019 0x140d22690
// src: public symbol name, PC_PDB_2019 0x140d22690


struct EnchantmentItem;
struct MagicItem;

// Actor
struct LocalActor
{
    // GetCurrentWeaponEnchantment
    EnchantmentItem* Actor_GetCurrentWeaponEnchantment(BGSEquipIndex aIndex) const throw();
    // SetCurrentWeaponEnchantment
    void Actor_SetCurrentWeaponEnchantment(EnchantmentItem* apEnchantment, BGSEquipIndex aIndex) throw();
    // SetSelectedSpell
    void Actor_SetSelectedSpell(int aeSource, MagicItem* apSpell) throw();
};

int Actor_GetMagicCastingSource_BGSEquipIndex(LocalActor* apActor, BGSEquipIndex aIndex) throw();

// BGSObjectInstanceT<TESObjectWEAP> equip data
struct EquippedWeapon
{
    uint8_t pad00[0x18];
    BGSEquipIndex EquipIndex;
};

// BSContainer::ForEachResult
enum LocalForEachResult
{
    kStop = 0,
    kContinue = 1
};

// captured lambda state
struct Lambda
{
    LocalActor** ptargetActor;
    EnchantmentItem** penchantment;
    uint32_t* uiequipMask;
};

LocalForEachResult EnhanceWeaponEffect_lambda_1214fe9e_operator_call(Lambda* self, const EquippedWeapon& arEquippedWeapon) throw()
{
    if (!(*self->ptargetActor)->Actor_GetCurrentWeaponEnchantment(arEquippedWeapon.EquipIndex))
    {
        (*self->ptargetActor)->Actor_SetCurrentWeaponEnchantment(*self->penchantment, arEquippedWeapon.EquipIndex);
        (*self->ptargetActor)->Actor_SetSelectedSpell(Actor_GetMagicCastingSource_BGSEquipIndex(*self->ptargetActor, arEquippedWeapon.EquipIndex),
            (MagicItem*)*self->penchantment);
    }
    *self->uiequipMask |= 1 << arEquippedWeapon.EquipIndex.uiIndex;
    return kContinue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_1214fe9e_operator_call

// @f4 0x140d22740  game/magic/EnhanceWeaponEffect.cpp:329
namespace ns_EnhanceWeaponEffect_lambda_83504d80_operator_call {
extern "C" uint64_t Actor_GetCurrentWeaponEnchantment(void* self, uint32_t index);
extern "C" void Actor_SetCurrentWeaponEnchantment(void* self, uint32_t a, uint32_t b);
extern "C" uint32_t Actor_GetMagicCastingSource_BGSEquipIndex(void* self, uint32_t index);
extern "C" void Actor_SetSelectedSpell(void* self, uint32_t a, uint32_t b);

struct EnhanceWeaponEffect_lambda_83504d80_operator_call_Inner {
    uint64_t unk00;
};

struct EquippedWeapon {
    uint8_t unk00[0x18];
    uint32_t EquipIndex;
};

struct EnhanceWeaponEffect_lambda_83504d80_operator_call_Self {
    EnhanceWeaponEffect_lambda_83504d80_operator_call_Inner** ptargetActor;
    uint64_t* penchantment;
};

extern "C" uint32_t EnhanceWeaponEffect_lambda_83504d80_operator_call(EnhanceWeaponEffect_lambda_83504d80_operator_call_Self* self, EquippedWeapon* arEquippedWeapon)
{
    uint64_t result = Actor_GetCurrentWeaponEnchantment(self->ptargetActor[0], arEquippedWeapon->EquipIndex);
    uint64_t* ptr = self->penchantment;
    if (result == *ptr) {
        Actor_SetCurrentWeaponEnchantment(self->ptargetActor[0], 0, arEquippedWeapon->EquipIndex);
        uint32_t value = Actor_GetMagicCastingSource_BGSEquipIndex(self->ptargetActor[0], arEquippedWeapon->EquipIndex);
        Actor_SetSelectedSpell(self->ptargetActor[0], value, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_83504d80_operator_call

// @f4 0x140d227b0  game/magic/EnhanceWeaponEffect.cpp:351
namespace ns_CheckEnhanceWeaponTarget {
// src: PC_PDB_2019 0x140d227b0

class Actor;

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

namespace ActiveEffectFactory {
struct CheckTargetArgs {
    MagicTarget* pTarget;
};
}

class AIProcess;
class Actor {
public:
    virtual void vf_000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf_005(); virtual void vf_006(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void vf_032(); virtual void vf_033();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void vf_04C(); virtual void vf_04D(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void vf_070(); virtual void vf_071(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void vf_08B();
    virtual void vf_08C(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void vf_0A1(); virtual void vf_0A2(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void vf_0B3();
    virtual void vf_0B4(); virtual void vf_0B5(); virtual void vf_0B6(); virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh(); virtual void TryMoveToMiddleLow(); virtual void TryChangeSkyCellActorsProcessLevel(); virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime(); virtual void SaveGameTest(); virtual void GetSaveParentCell(); virtual void SetParentCell();
    virtual bool IsDead(bool b);
    int GetEnhanceSlot() { return (weaponInstance >> 1) & 7; }
    uint8_t pad_008[0x134 - 0x8];
    uint32_t weaponInstance;
    uint8_t pad_138[0x300 - 0x138];
    AIProcess* pCurrentProcess;
};

struct lambda_76cad91b02cd94bdcb604ac7f6bb98ce {
    bool* bresult;
    Actor** pactor;
};

void AIProcess_ForEachEquippedWeapon_lambda_76cad91b(void* process, lambda_76cad91b02cd94bdcb604ac7f6bb98ce& lam);

// `anonymous namespace'::CheckEnhanceWeaponTarget
bool CheckEnhanceWeaponTarget(ActiveEffectFactory::CheckTargetArgs& arArgs) {
    bool bresult = false;
    MagicTarget* ptarget = arArgs.pTarget;
    if (ptarget) {
        Actor* pactor = ptarget->GetTargetAsActor();
        if (pactor && !pactor->IsDead(false) && pactor->GetEnhanceSlot() >= 3) {
            lambda_76cad91b02cd94bdcb604ac7f6bb98ce lam;
            lam.bresult = &bresult;
            lam.pactor = &pactor;
            AIProcess_ForEachEquippedWeapon_lambda_76cad91b(pactor->pCurrentProcess, lam);
        }
    }
    return bresult;
}
}   // namespace ns_CheckEnhanceWeaponTarget

// @f4 0x140d22860  game/magic/EnhanceWeaponEffect.cpp:357
namespace ns_EnhanceWeaponEffect_lambda_76cad91b_operator_call {
extern "C" void* Actor_GetCurrentWeaponEnchantment(void* self, uint32_t id);

struct EquippedWeapon {
    uint64_t Item_pObject;
    uint64_t Item_spInstanceData;
    uint64_t pEquipSlot;
    uint32_t EquipIndex;
};

struct EnhanceWeaponEffect_lambda_76cad91b_operator_call_Struct {
    uint8_t* bresult;
    void** pactor;
};

extern "C" bool EnhanceWeaponEffect_lambda_76cad91b_operator_call(EnhanceWeaponEffect_lambda_76cad91b_operator_call_Struct* self, EquippedWeapon* arEquippedWeapon)
{
    void* result = Actor_GetCurrentWeaponEnchantment(*self->pactor, arEquippedWeapon->EquipIndex);
    *self->bresult = (result == nullptr);
    return *self->bresult == 0;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_76cad91b_operator_call

// @f4 0x140d228b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EnhanceWeaponEffect_lambda_2b6dd718_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool EnhanceWeaponEffect_lambda_2b6dd718_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_2b6dd718_operator_call

// @f4 0x140d22930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EnhanceWeaponEffect_lambda_4e7d4917_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool EnhanceWeaponEffect_lambda_4e7d4917_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_4e7d4917_operator_call

// @f4 0x140d229b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EnhanceWeaponEffect_lambda_8e444168_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool EnhanceWeaponEffect_lambda_8e444168_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_8e444168_operator_call

// @f4 0x140d22a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_82fab050_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EnhanceWeaponEffect_lambda_82fab050_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EnhanceWeaponEffect_lambda_82fab050_operator_call

// @f4 0x140d22a90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_82fab050_helper_func_cdecl {
struct QueuedEntry {
    char pad0[0xc];
    volatile uint32_t Ctrl;
};

struct PendingEntryQueue {
    void* pRootLocation;
};

struct EntryQueueOwner {
    char pad0[0x100];
    PendingEntryQueue pendingQueue;
};

extern EntryQueueOwner* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(PendingEntryQueue* queue, QueuedEntry* entry);

// Queues the entry when its state bits read 1 or 2
// src: reasoned name
bool EnhanceWeaponEffect_lambda_82fab050_helper_func_cdecl(QueuedEntry** aHandle)
{
    EntryQueueOwner* owner = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    QueuedEntry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&owner->pendingQueue, entry);
        state = entry->Ctrl;
    }
    return true;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_82fab050_helper_func_cdecl

// @f4 0x140d22b10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_2f74f30a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EnhanceWeaponEffect_lambda_2f74f30a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_2f74f30a_operator_call

// @f4 0x140d22b30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_2f74f30a_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool EnhanceWeaponEffect_lambda_2f74f30a_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_2f74f30a_helper_func_cdecl

// @f4 0x140d22b80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_863d5447_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EnhanceWeaponEffect_lambda_863d5447_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EnhanceWeaponEffect_lambda_863d5447_operator_call

// @f4 0x140d22bd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EnhanceWeaponEffect_lambda_863d5447_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EnhanceWeaponEffect_lambda_863d5447_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_EnhanceWeaponEffect_lambda_863d5447_helper_func_cdecl

// @f4 0x140d22c50  game/ai/AIProcess.h:1441
namespace ns_EnhanceWeaponEffect_lambda_c05d4c9a_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int EnhanceWeaponEffect_lambda_c05d4c9a_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_c05d4c9a_operator_call

// @f4 0x140d22c90  game/ai/AIProcess.h:1453
namespace ns_EnhanceWeaponEffect_lambda_7064ed5d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int EnhanceWeaponEffect_lambda_7064ed5d_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_7064ed5d_operator_call

// @f4 0x140d22cc0  game/ai/AIProcess.h:1453
namespace ns_EnhanceWeaponEffect_lambda_b872efcb_operator_call {
struct ResultFlagsRef
{
    uint8_t* ballEnchanted;
    uint8_t* pcasterActor;
    uint8_t* bfound;
};

struct LookupContext
{
    uint8_t* unk00;
    uint8_t* unk08;
};

struct EquippedItem
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t EquipIndex;
};

void* Actor_GetCurrentWeaponEnchantment(void* table, uint32_t key);

struct ResultState
{
    ResultFlagsRef* arFunctor;
};

bool EnhanceWeaponEffect_lambda_b872efcb_operator_call(ResultState* state, EquippedItem* arEquippedItem)
{
    ResultFlagsRef* refs = state->arFunctor;
    uint8_t** tableSlot = (uint8_t**)refs->pcasterActor;
    void* found = Actor_GetCurrentWeaponEnchantment(*tableSlot, arEquippedItem->EquipIndex);
    *refs->ballEnchanted = found != 0;
    *refs->bfound = 1;
    return *refs->ballEnchanted != 0;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_b872efcb_operator_call

// @f4 0x140d22d30  game/ai/AIProcess.h:1453
namespace ns_EnhanceWeaponEffect_lambda_b87a6658_operator_call {
struct lambda_83504d80 { Actor** ptargetActor; EnchantmentItem** penchantment; };   // the members used here
struct lambda_b87a6658 { const lambda_83504d80* arFunctor; };   // the members used here

uint64_t Actor_GetCurrentWeaponEnchantment(uint64_t, uint64_t);
void Actor_SetCurrentWeaponEnchantment(uint64_t, uint64_t, uint64_t);
uint64_t Actor_GetMagicCastingSource_BGSEquipIndex(uint64_t, uint64_t);
void Actor_SetSelectedSpell(uint64_t, uint64_t, uint64_t);

uint64_t EnhanceWeaponEffect_lambda_b87a6658_operator_call(lambda_b87a6658* self,EquippedItem* arEquippedItem)

{
  const lambda_83504d80* value1;
  uint32_t bGSEquipIndex;
  int64_t currentWeaponEnchantment;

  value1 = self->arFunctor;
  currentWeaponEnchantment = Actor_GetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)value1->ptargetActor),(uint64_t)(arEquippedItem->EquipIndex.uiIndex));
  if (currentWeaponEnchantment == *(int64_t *)value1->penchantment) {
    Actor_SetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)value1->ptargetActor),(uint64_t)(0),(uint64_t)(arEquippedItem->EquipIndex.uiIndex));
    bGSEquipIndex = (uint32_t)(Actor_GetMagicCastingSource_BGSEquipIndex((uint64_t)(*(uint64_t *)value1->ptargetActor),(uint64_t)(arEquippedItem->EquipIndex.uiIndex)));
    Actor_SetSelectedSpell((uint64_t)(*(uint64_t *)value1->ptargetActor),(uint64_t)(bGSEquipIndex),(uint64_t)(0));
  }
  return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_b87a6658_operator_call

// @f4 0x140d22db0  game/ai/AIProcess.h:1453
namespace ns_EnhanceWeaponEffect_lambda_24ea6ca6_operator_call {
uint64_t Actor_GetCurrentWeaponEnchantment(uint64_t, uint64_t);

bool EnhanceWeaponEffect_lambda_24ea6ca6_operator_call(uint64_t *self,EquippedItem* arEquippedItem)

{

  int64_t currentWeaponEnchantment;

  self = (uint64_t *)*self;

  currentWeaponEnchantment = Actor_GetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)self[1]),(uint64_t)(arEquippedItem->EquipIndex.uiIndex));

  *(bool *)*self = currentWeaponEnchantment == 0;

  return *(char *)*self == '\0';

}
}   // namespace ns_EnhanceWeaponEffect_lambda_24ea6ca6_operator_call

// @f4 0x140d22e10  game/ai/AIProcess.h:1441
namespace ns_EnhanceWeaponEffect_lambda_fe513496_operator_call {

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

uint32_t EnhanceWeaponEffect_lambda_fe513496_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_EnhanceWeaponEffect_lambda_fe513496_operator_call

// @f4 0x140d22e70  game/ai/AIProcess.h:1441
namespace ns_EnhanceWeaponEffect_lambda_56082231_operator_call {
struct lambda_af7db0ed { bool* ballEnchanted; Actor** pcasterActor; bool* bfound; };   // the members used here
struct lambda_b872efcb { const lambda_af7db0ed* arFunctor; };   // the members used here
struct lambda_56082231 { unsigned char* aeFormType; const lambda_b872efcb* arFunctor; };   // the members used here

extern uint64_t Actor_GetCurrentWeaponEnchantment(uint64_t, uint32_t);

int EnhanceWeaponEffect_lambda_56082231_operator_call(lambda_56082231* self,layout::EquippedItem* arEquippedItem)
{
  const lambda_af7db0ed* value1;
  int64_t currentWeaponEnchantment;

  if (static_cast<char>(arEquippedItem->Item.pObject->cFormType) == *(char *)self->aeFormType) {
    value1 = self->arFunctor->arFunctor;
    currentWeaponEnchantment = Actor_GetCurrentWeaponEnchantment((uint64_t)(*(uint64_t *)value1->pcasterActor), (uint32_t)((int)reinterpret_cast<int64_t*>(arEquippedItem)[3]));
    *(bool *)value1->ballEnchanted = currentWeaponEnchantment != 0;
    *(uint8_t *)value1->bfound = 1;
    return *(char *)value1->ballEnchanted != '\0';
  }
  return true;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_56082231_operator_call

// @f4 0x140d22fa0  game/ai/AIProcess.h:1441
namespace ns_EnhanceWeaponEffect_lambda_50f60f70_operator_call {
struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct Inner22 {
    void *ptr00;
};

struct Obj22 {
    uint8_t *bresult;
    Inner22 *pactor;
};

struct Slot22 {
    uint8_t *aeFormType;
    Obj22 **arFunctor;
};

struct EquippedItem {
    TESForm *Item_pObject;
    uint64_t Item_spInstanceData;
    uint64_t pEquipSlot;
    uint32_t EquipIndex;
};

void *Actor_GetCurrentWeaponEnchantment(void *p, uint32_t v);

int EnhanceWeaponEffect_lambda_50f60f70_operator_call(Slot22 *a, EquippedItem *arEquippedItem)
{
    uint8_t tag = *a->aeFormType;
    if (arEquippedItem->Item_pObject->cFormType == tag) {
        Obj22 *o = *a->arFunctor;
        void *r = Actor_GetCurrentWeaponEnchantment(o->pactor->ptr00, arEquippedItem->EquipIndex);
        *o->bresult = (r == nullptr);
        return *o->bresult == 0;
    }
    return BSContainer::Continue;
}
}   // namespace ns_EnhanceWeaponEffect_lambda_50f60f70_operator_call

// @f4 0x140d23000  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231 {
struct TESForm {
    char pad[0x1a];
    uint8_t cFormType;
};

struct EquippedItem {
    TESForm* Item_pObject;
    char pad[0x10];
    uint32_t EquipIndex;
    char pad2[12];
};

struct Out {
    uint8_t* ballEnchanted;
    void** pcasterActor;
    uint8_t* bfound;
};

struct Functor {
    uint8_t* aeFormType;
    Out** arFunctor;
};

struct BSTArray_EquippedItem {
    EquippedItem* pBuffer;
    uint32_t pad;
    uint32_t pad2;
    uint32_t iSize;

    EquippedItem* begin() { return iSize == 0 ? 0 : pBuffer; }
    EquippedItem* end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

void* Actor_GetCurrentWeaponEnchantment(void* table, uint32_t id);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231(BSTArray_EquippedItem* arr, Functor* functor)
{
    EquippedItem* it = arr->begin();
    EquippedItem* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->Item_pObject->cFormType == *functor->aeFormType)
        {
            Out* o = *functor->arFunctor;
            void* r = Actor_GetCurrentWeaponEnchantment(*o->pcasterActor, it->EquipIndex);
            *o->ballEnchanted = r != 0;
            *o->bfound = 1;
            result = *o->ballEnchanted != 0;
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231

// @f4 0x140d230d0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91 {
// addr: 0x140d230d0
// src: public symbol name, PC_PDB_2019 0x140d230d0
// BSTArray<EquippedItem>::ForEach with the lambda that filters equipped items by form type
// and clears the weapon enchantment that the effect had applied.

class EnchantmentItem;
class MagicItem;


enum CastingSource
{
    kLeftHand = 0
};

class LocalActor
{
public:
    // GetCurrentWeaponEnchantment
    EnchantmentItem* Actor_GetCurrentWeaponEnchantment(BGSEquipIndex aIndex) const;
    // SetCurrentWeaponEnchantment
    void Actor_SetCurrentWeaponEnchantment(EnchantmentItem* apEnchantment, BGSEquipIndex aIndex);
    // SetSelectedSpell
    void Actor_SetSelectedSpell(CastingSource aeSource, MagicItem* apSpell);
};

CastingSource Actor_GetMagicCastingSource_BGSEquipIndex(LocalActor* apActor, BGSEquipIndex aIndex);

struct TESForm
{
    char pad00[0x1a];
    uint8_t ucFormType;
};

struct LocalEquippedItem
{
    TESForm* pObject;     // 0x00
    char pad08[0x10];
    BGSEquipIndex equipIndex;       // 0x18
    char pad1c[0x0c];
};

enum ForEachResult
{
    Stop = 0,
    Continue = 1
};

// captures of the inner lambda: the actor and the enchantment to remove
struct ClearEnchantLambda
{
    LocalActor** ppActor;
    EnchantmentItem** ppEnchantment;

    ForEachResult operator()(LocalEquippedItem& arItem) const
    {
        if ((*ppActor)->Actor_GetCurrentWeaponEnchantment(arItem.equipIndex) == *ppEnchantment)
        {
            (*ppActor)->Actor_SetCurrentWeaponEnchantment(0, arItem.equipIndex);
            (*ppActor)->Actor_SetSelectedSpell(Actor_GetMagicCastingSource_BGSEquipIndex(*ppActor, arItem.equipIndex), 0);
        }
        return Continue;
    }
};

// captures of the outer lambda: the form type filter and the inner functor
struct FormTypeLambda
{
    uint8_t* peFormType;
    ClearEnchantLambda** ppFunctor;

    ForEachResult operator()(LocalEquippedItem& arItem) const
    {
        if (arItem.pObject->ucFormType == *peFormType)
            return (**ppFunctor)(arItem);
        return Continue;
    }
};

struct EquippedItemArray
{
    LocalEquippedItem* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;

    LocalEquippedItem* begin() { LocalEquippedItem* r = 0; if (uiSize) r = pData; return r; }
    LocalEquippedItem* end() { LocalEquippedItem* r = 0; if (uiSize) r = pData + uiSize; return r; }
    ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91(FormTypeLambda& arFunctor);
};

ForEachResult EquippedItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91(FormTypeLambda& functor)
{
    LocalEquippedItem* it = begin();
    LocalEquippedItem* itEnd = end();
    for (; it != itEnd; ++it)
    {
        if (functor(*it) == Stop)
            return Stop;
    }
    return Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91

// @f4 0x140d231a0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9315e400 {
// BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9315e400: hands each item of an array whose object has the filter's type to EnhanceWeaponEffect_lambda_1214fe9e_operator_call with the filter's
// target, stopping with that result when it is anything but 1 (continue); 1 otherwise. The array, its items and the
// filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

struct TESForm
{
    uint8_t unknown000[0x1a];
    uint8_t cFormType;
};

struct EquippedWeapon
{
    TESForm* Item_pObject;
    uint8_t unknown008[0x20];
};

class Target;

uint32_t EnhanceWeaponEffect_lambda_1214fe9e_operator_call(Target* target, EquippedWeapon* item);

struct TypeFilter
{
    uint32_t operator()(EquippedWeapon& item) const
    {
        return item.Item_pObject->cFormType == *type ? EnhanceWeaponEffect_lambda_1214fe9e_operator_call(*target, &item) : 1;
    }

    const uint8_t* type;
    Target** target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    EquippedWeapon* begin() { return empty() ? 0 : static_cast<EquippedWeapon*>(allocator.data); }
    EquippedWeapon* end() { return empty() ? 0 : static_cast<EquippedWeapon*>(allocator.data) + base.size; }

    uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9315e400(TypeFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9315e400(TypeFilter& functor)
{
    uint32_t result = 1;
    for (EquippedWeapon& item : *this)
    {
        result = functor(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_9315e400

// @f4 0x140d23240  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70 {
struct TESForm {
    char pad[0x1a];
    uint8_t cFormType;
};

struct EquippedItem {
    TESForm* Item_pObject;
    char pad[0x10];
    uint32_t EquipIndex;
    char pad2[12];
};

struct Out {
    uint8_t* bresult;
    void** pactor;
};

struct Functor {
    uint8_t* aeFormType;
    Out** arFunctor;
};

struct BSTArray_EquippedItem {
    EquippedItem* pBuffer;
    uint32_t pad;
    uint32_t pad2;
    uint32_t iSize;

    EquippedItem* begin() { return iSize == 0 ? 0 : pBuffer; }
    EquippedItem* end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

void* Actor_GetCurrentWeaponEnchantment(void* table, uint32_t id);

int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70(BSTArray_EquippedItem* arr, Functor* functor)
{
    EquippedItem* it = arr->begin();
    EquippedItem* last = arr->end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (it->Item_pObject->cFormType == *functor->aeFormType)
        {
            Out* o = *functor->arFunctor;
            void* r = Actor_GetCurrentWeaponEnchantment(*o->pactor, it->EquipIndex);
            *o->bresult = r == 0;
            result = *o->bresult == 0;
            if (result != 1)
                break;
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70

// @f4 0x140d23300  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_46c95da9 {
// addr: 0x140d23300
// src: public symbol name, PC_PDB_2019 0x140d23300
// AIProcess::ForEachEquippedItem<lambda>(aeFormType, arFunctor): walks the equipped
// items under the equip lock and calls the functor for every item of the given form type.

namespace BSContainer {
enum ForEachResult : __int32 {
	Stop = 0x0,
	Continue = 0x1,
	SkipChildren = 0x2,
};
}

struct LocalAIProcess;

struct TESForm {
	__int64 pad0;
	__int64 pad8;
	__int64 pad10;
	unsigned __int16 pad18;
	unsigned char cFormType;
};

struct EquippedItem {
	TESForm* pObject;
	__int64 pad8;
	__int64 pad10;
	__int64 pad18;
	__int64 pad20;
};

struct BSTArray_EquippedItem {
	EquippedItem* pBuffer;
	unsigned int iAllocSize;
	unsigned int pad0c;
	unsigned int iSize;
};

struct Lambda_1214fe9eccfa2beaaceb14232bf98925 {
};

struct Lambda_46c95da931c95f837b881d834a372dc9 {
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor;
};

BSSpinLock* __fastcall AIProcess_GetEquippedItemArrayLock(LocalAIProcess* thisPtr);
BSTArray_EquippedItem* __fastcall AIProcess_GetEquippedItemArray(LocalAIProcess* thisPtr);

BSContainer::ForEachResult __fastcall EnhanceWeaponEffect_lambda_1214fe9e_operator_call(
	const Lambda_1214fe9eccfa2beaaceb14232bf98925* arFunctor,
	EquippedItem* arItem);

BSContainer::ForEachResult __fastcall AIProcess_ForEachEquippedItem_lambda_46c95da9(
	LocalAIProcess* thisPtr,
	unsigned char aeFormType,
	const Lambda_46c95da931c95f837b881d834a372dc9& arFunctor)
{
	BSSpinLock* pLock = AIProcess_GetEquippedItemArrayLock(thisPtr);
	if (pLock) {
		pLock->Lock();
	}
	BSTArray_EquippedItem* pItems = AIProcess_GetEquippedItemArray(thisPtr);
	BSContainer::ForEachResult result;
	if (!pItems) {
		result = BSContainer::Continue;
	} else {
		result = BSContainer::Continue;
		EquippedItem* pIter = nullptr;
		if (pItems->iSize) {
			pIter = pItems->pBuffer;
		}
		EquippedItem* pEnd = pItems->iSize == 0 ? nullptr : pItems->pBuffer + pItems->iSize;
		for (; pIter != pEnd; ++pIter) {
			if (pIter->pObject->cFormType == aeFormType) {
				result = EnhanceWeaponEffect_lambda_1214fe9e_operator_call(arFunctor.arFunctor, pIter);
			} else {
				result = BSContainer::Continue;
			}
			if (result != BSContainer::Continue) {
				break;
			}
		}
	}
	if (pLock) {
		pLock->Unlock();
	}
	return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_46c95da9

// @f4 0x140d233f0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_24ea6ca6 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_24ea6ca6(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* parray = AIProcess_GetEquippedItemArray(object);
    if (parray) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70(parray, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_24ea6ca6

// @f4 0x140d234a0  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_b872efcb {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_b872efcb(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* target = AIProcess_GetEquippedItemArray(object);
    if (target) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231(target, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b872efcb

// @f4 0x140d23550  game/ai/AIProcess.h:1438
namespace ns_AIProcess_ForEachEquippedItem_lambda_b87a6658 {
BSSpinLock* AIProcess_GetEquippedItemArrayLock(void* object);
void* AIProcess_GetEquippedItemArray(void* object);
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91(void* object, PointerPair* pair);

uint32_t AIProcess_ForEachEquippedItem_lambda_b87a6658(void* object, FlagValue aeFormType, void* arFunctor)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(object);
    if (lock) {
        BSSpinLock_Lock(lock, NULL);
    }
    uint32_t result;
    void* parray = AIProcess_GetEquippedItemArray(object);
    if (parray) {
        PointerPair pair = { &aeFormType, arFunctor };
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91(parray, &pair);
    } else {
        result = 1;
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_b87a6658

// @f4 0x140d23600  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_1214fe9e {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_46c95da9(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_1214fe9e(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_46c95da9(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_1214fe9e

// @f4 0x140d23620  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_76cad91b {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_76cad91b(AIProcess* self, void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_50f60f70(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_76cad91b

// @f4 0x140d236c0  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_83504d80 {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_83504d80(AIProcess* self, void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_72db9b91(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_83504d80

// @f4 0x140d23760  game/ai/AIProcess.h:1452
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_af7db0ed {
// Stand-in (Q5 flagged until include/ has the class).
class AIProcess {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* AIProcess_GetEquippedItemArrayLock(void*);
extern void BSSpinLock_Lock(void*, int);
extern void* AIProcess_GetEquippedItemArray(void*);
extern int BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231(void*, void**);

int AIProcess_ForEachEquippedWeapon_lambda_af7db0ed(AIProcess* self, void* arFunctor)
{
    void* q = arFunctor;
    char c = '+';
    AIProcess* obj = (AIProcess*)AIProcess_GetEquippedItemArrayLock(self);
    if (obj) {
        BSSpinLock_Lock(obj, 0);
    }
    int res;
    void* t = AIProcess_GetEquippedItemArray(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_56082231(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_af7db0ed

// @f4 0x140d23810  game/magic/EnhanceWeaponEffect.cpp:65
namespace ns_EnhanceWeaponEffect_ctor {
struct EnhanceWeaponEffect
{
	void** pVtable;
	char pad08[0xb0];
	void** pVtableb8;
	unsigned __int64 pSecondaryActorValue;
};
extern void* EnhanceWeaponEffect_vftable_DualValueModifierEffect[];
void DualValueModifierEffect_ctor(EnhanceWeaponEffect* apThis, Actor*, MagicItem*, EffectItem*);
extern void* EnhanceWeaponEffect_vftable_BSTEventSink[];

EnhanceWeaponEffect* EnhanceWeaponEffect_ctor(EnhanceWeaponEffect* apThis, Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
{
	DualValueModifierEffect_ctor(apThis, apCaster, apSpell, apEffect);
	apThis->pVtable = EnhanceWeaponEffect_vftable_DualValueModifierEffect;
	apThis->pSecondaryActorValue = 0;
	apThis->pVtableb8 = EnhanceWeaponEffect_vftable_BSTEventSink;
	return apThis;
}
}   // namespace ns_EnhanceWeaponEffect_ctor

// @f4 0x140d23880
namespace ns_BSTEventSink_ActorInventoryEvent_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

struct ActorInventoryEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    BSTEventSink* BSTEventSink_ActorInventoryEvent_scalar_deleting_dtor(uint32_t deletionFlags);
};

template <>
BSTEventSink<ActorInventoryEvent>*
BSTEventSink<ActorInventoryEvent>::BSTEventSink_ActorInventoryEvent_scalar_deleting_dtor(uint32_t deletionFlags)
{
    this->BSTEventSink::~BSTEventSink();
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_ActorInventoryEvent_scalar_deleting_dtor

// @f4 0x140d238d0
namespace ns_EnhanceWeaponEffect_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct EnhanceWeaponEffect
{
	char pad00[0xb8];
	void** pVtableb8;
};
extern void* BSTEventSink_ActorInventoryEvent_vftable[];
void ActiveEffect_dtor(EnhanceWeaponEffect* apThis);

EnhanceWeaponEffect* EnhanceWeaponEffect_scalar_deleting_dtor(EnhanceWeaponEffect* apThis, unsigned int auiFlags)
{
	apThis->pVtableb8 = BSTEventSink_ActorInventoryEvent_vftable;
	ActiveEffect_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_EnhanceWeaponEffect_scalar_deleting_dtor

// @f4 0x140d23940  game/magic/EnhanceWeaponEffect.cpp:182

class EffectItem;
class MagicItem;
// addr: 0x140d23940
// src: PC_PDB_2019 0x140d23940
// src: reasoned from the PDB name EnhanceWeaponEffect::CheckCast, field layout reasoned from use

unsigned int AppendPointerAndGetId(void* apPointer);

struct LocalActor;
struct MagicCaster
{
    virtual void v00();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual LocalActor* GetCasterAsActor();
};

struct EnchantFunctor
{
    bool* ballEnchanted;
    LocalActor** pcasterActor;
    bool* bfound;
};

struct InventoryList;
void AIProcess_ForEachEquippedWeapon_lambda_af7db0ed(InventoryList* apList, EnchantFunctor* apFunctor);

struct LocalActor
{
    char pad0[0x134];
    unsigned int bFlag0 : 1;
    unsigned int uiState : 3;
    char pad1[0x300 - 0x138];
    InventoryList* pInventory;
};

const char* EnhanceWeaponEffect_GetWeaponEnchantedString();
const char* EnhanceWeaponEffect_GetNoWeaponString_address();

extern unsigned int uiWeaponEnchantedReason;
extern unsigned int uiNoWeaponReason;

bool EnhanceWeaponEffect::CheckCast(MagicCaster* apCaster, MagicItem* apItem, EffectItem* apEffect, unsigned int& auiReason)
{
    if (apCaster)
    {
        LocalActor* pcasterActor = apCaster->GetCasterAsActor();
        if (pcasterActor && pcasterActor->pInventory)
        {
            bool bfound = false;
            bool ballEnchanted = true;
            EnchantFunctor functor;
            functor.ballEnchanted = &ballEnchanted;
            functor.pcasterActor = &pcasterActor;
            functor.bfound = &bfound;
            AIProcess_ForEachEquippedWeapon_lambda_af7db0ed(pcasterActor->pInventory, &functor);
            if (bfound && (int)pcasterActor->uiState >= 3)
            {
                if (ballEnchanted)
                {
                    if (uiWeaponEnchantedReason == 0xFFFFFFFF)
                        uiWeaponEnchantedReason = AppendPointerAndGetId((void*)&EnhanceWeaponEffect_GetWeaponEnchantedString);
                    auiReason = uiWeaponEnchantedReason;
                    return false;
                }
                return true;
            }
            if (uiNoWeaponReason == 0xFFFFFFFF)
                uiNoWeaponReason = AppendPointerAndGetId((void*)&EnhanceWeaponEffect_GetNoWeaponString_address);
            auiReason = uiNoWeaponReason;
        }
    }
    return false;
}


// @f4 0x140d23a30  game/magic/EnhanceWeaponEffect.cpp:70
namespace ns_EnhanceWeaponEffect_ClearTargetImpl {
class Actor;
class AIProcess;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;


class AIProcess
{
public:
    void AIProcess_UnregisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent>* apSink);
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;          // 0x58
    char pad60[0xb8 - 0x60];

    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : 0; }
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

class ActorValueInfo;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void ClearTargetImpl();

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23a30
void EnhanceWeaponEffect::ClearTargetImpl()
{
    Actor* pactor = GetTargetActor();
    AIProcess* pprocess = pactor ? pactor->GetCurrentProcess() : 0;
    if (pprocess)
        pprocess->AIProcess_UnregisterActorInventoryEventSink(this);
    ValueModifierEffect::ClearTargetImpl();
}
}   // namespace ns_EnhanceWeaponEffect_ClearTargetImpl

// @f4 0x140d23a80  game/magic/EnhanceWeaponEffect.cpp:321
namespace ns_EnhanceWeaponEffect_ClearWeaponEnchantment {
struct EffectSetting;
struct TESForm;
struct EnhanceWeaponEffect;
struct Actor;

struct EffectSetting
{
    uint8_t pad0[0x78];
    TESForm* data_pAssociatedForm;
};

struct TESForm
{
    uint8_t pad0[0x1a];
    unsigned char cFormType;
};

class MagicTarget;
struct EnhanceWeaponEffect
{
    uint8_t pad0[0x58];
    MagicTarget* pTarget;
    void EnhanceWeaponEffect_ClearWeaponEnchantment();
};

struct Actor
{
    uint8_t pad0[0x300];
    void* pCurrentProcess;
};

struct StackObj20
{
    void* ptargetActor;
    void* __restrict penchantment;
};

EffectSetting* ActiveEffect_QEffectSetting(void*);
Actor* MagicTarget_GetTargetAsActor(void*);
void* AIProcess_ForEachEquippedWeapon_lambda_83504d80(void*, void*);

void EnhanceWeaponEffect::EnhanceWeaponEffect_ClearWeaponEnchantment()
{
    Actor* ptargetActor;
    void* penchantment;
    StackObj20 tmp3;
    void* value5 = 0;
    if ((ActiveEffect_QEffectSetting(this))->data_pAssociatedForm != 0)
    {
        void* value4 = 0;
        if ((ActiveEffect_QEffectSetting(this))->data_pAssociatedForm->cFormType == 0x18)
        {
            EffectSetting* result3;
            result3 = ActiveEffect_QEffectSetting(this);
            value4 = result3->data_pAssociatedForm;
            value5 = value4;
        }
    }
    void* value6;
    value6 = this->pTarget;
    penchantment = value5;
    if (value6 && value5 != 0)
    {
        Actor* result4 = MagicTarget_GetTargetAsActor(value6);
        ptargetActor = result4;
        if (result4 != 0)
        {
            tmp3.ptargetActor = &ptargetActor;
            tmp3.penchantment = &penchantment;
            AIProcess_ForEachEquippedWeapon_lambda_83504d80(result4->pCurrentProcess, &tmp3);
        }
    }
}
}   // namespace ns_EnhanceWeaponEffect_ClearWeaponEnchantment

// @f4 0x140d23b10  game/magic/EnhanceWeaponEffect.cpp:91
namespace ns_EnhanceWeaponEffect_Finish {
class TESForm
{
public:
    char pad00[0x1a];
    uint8_t cFormType;       // 0x1a
};

class EffectSetting
{
public:
    char pad00[0x78];
    TESForm* pAssociatedForm;   // 0x78
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void AdjustForPerks();
    virtual void OnAdd();
    virtual void OnRemove();
    virtual void GetVisualsTarget();
    virtual void Update();
    virtual void EvaluateConditions();
    virtual void EvaluateActiveStatus();
    virtual void IsCausingHealthDamage();
    virtual void IsCausingRadDamage();
    virtual void SetLocation();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void Compare();
    virtual void HandleEvent();
    virtual void SwitchAttachedRoot();
    virtual void HandleQueuedStart();
    virtual void ShouldDispelOnDeath();
    virtual void GetAllowMultipleCastingSourceStacking();
    virtual void ClearTargetImpl();
    virtual void Start();
    virtual void Finish();
    EffectSetting* QEffectSetting() const;

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;       // 0x58
    char pad60[0xb8 - 0x60];
};

class ValueModifierEffect : public ActiveEffect
{
protected:
    virtual void Finish();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

void AIProcess_UnregisterActorInventoryEventSink(AIProcess* apProcess, BSTEventSink<ActorInventoryEvent>* apSink);

struct EquippedWeaponFunctor
{
    Actor** ptargetActor;
    TESForm** penchantment;
};
void AIProcess_ForEachEquippedWeapon_lambda_83504d80(AIProcess* apProcess, EquippedWeaponFunctor* apFunctor);

static inline void ForEachEquippedWeapon(MagicTarget* apTarget, TESForm* apForm)
{
    if (apTarget && apForm)
    {
        Actor* pActor = apTarget->GetTargetAsActor();
        if (pActor)
        {
            EquippedWeaponFunctor kFunctor;
            kFunctor.ptargetActor = &pActor;
            kFunctor.penchantment = &apForm;
            AIProcess_ForEachEquippedWeapon_lambda_83504d80(pActor->pCurrentProcess, &kFunctor);
        }
    }
}

class ActorValueInfo;
class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void Finish();

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23b10
void EnhanceWeaponEffect::Finish()
{
    Actor* pactor = pTarget ? pTarget->GetTargetAsActor() : 0;
    AIProcess* pprocess = pactor ? pactor->pCurrentProcess : 0;
    TESForm* pForm = 0;
    if (pprocess)
        AIProcess_UnregisterActorInventoryEventSink(pprocess, this);

    if (QEffectSetting()->pAssociatedForm)
    {
        if (QEffectSetting()->pAssociatedForm->cFormType == 0x18)
            pForm = QEffectSetting()->pAssociatedForm;
    }

    ForEachEquippedWeapon(pTarget, pForm);
    ValueModifierEffect::Finish();
}
}   // namespace ns_EnhanceWeaponEffect_Finish

// @f4 0x140d23be0  game/magic/EnhanceWeaponEffect.cpp:105
namespace ns_EnhanceWeaponEffect_FinishLoadGame {
extern "C" bool EnhanceWeaponEffect_SetWeaponEnchantment(void* self);
extern "C" void ActiveEffect_Dispel(void* self, bool flag);
extern "C" void ActiveEffect_FinishLoadGame(void* self, void* arg);


extern "C" void EnhanceWeaponEffect_FinishLoadGame(EnhanceWeaponEffect* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint8_t v = static_cast<uint8_t>(self->uiFlags >> 0xf);
    uint8_t n = static_cast<uint8_t>(~v);
    if ((n & 1) != 0) {
        if (!EnhanceWeaponEffect_SetWeaponEnchantment(self)) {
            ActiveEffect_Dispel(self, true);
            return;
        }
    }
    ActiveEffect_FinishLoadGame(self, apLoadGameBuffer);
}
}   // namespace ns_EnhanceWeaponEffect_FinishLoadGame

// @f4 0x140d23c40  game/magic/EnhanceWeaponEffect.cpp:235
struct Obj {
    char m_pad_0x0[0xc0];
    void* pSecondaryActorValue;
};

void* EnhanceWeaponEffect_GetAdditionalActorValue(Obj* self) { return self->pSecondaryActorValue; }

// @f4 0x140d23c50  game/magic/EnhanceWeaponEffect.cpp:258
namespace ns_EnhanceWeaponEffect_GetAssociatedEnchantment {
layout::EffectSetting* ActiveEffect_QEffectSetting(uint64_t);

uint64_t EnhanceWeaponEffect_GetAssociatedEnchantment(uint64_t self)
{
    layout::EffectSetting* callResult91 = ActiveEffect_QEffectSetting(self);
    TESForm* value141 = callResult91->data.pAssociatedForm;
    if (!(value141 == 0)) {
        layout::EffectSetting* callResult241 = ActiveEffect_QEffectSetting(self);
        TESForm* value291 = callResult241->data.pAssociatedForm;
        const uint8_t value331 = value291->cFormType;
        if (!(value331 != 0x18)) {
            layout::EffectSetting* callResult421 = ActiveEffect_QEffectSetting(self);
            TESForm* value471 = callResult421->data.pAssociatedForm;
            return reinterpret_cast<uint64_t>(value471);
        } else {
            return static_cast<uint64_t>(0);
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_EnhanceWeaponEffect_GetAssociatedEnchantment

// @f4 0x140d23ca0  game/magic/EnhanceWeaponEffect.cpp:242
// Same code as 0x140043c10 (matched). Original name unknown.

extern void* sMagicEnhanceWeaponNoWeapon_uValue_str;

void* EnhanceWeaponEffect_GetNoWeaponString()
{
    return sMagicEnhanceWeaponNoWeapon_uValue_str;
}

// @f4 0x140d23cb0  game/magic/EnhanceWeaponEffect.cpp:228

float EnhanceWeaponEffect_GetSecondaryAVWeight()
{
    return 1.0f;
}

// @f4 0x140d23cc0  game/magic/EnhanceWeaponEffect.cpp:249
namespace ns_EnhanceWeaponEffect_GetWeaponEnchantedString {
extern void* sMagicEnhanceWeaponWeaponEnchanted_uValue_str;

void* EnhanceWeaponEffect_GetWeaponEnchantedString()
{
    return sMagicEnhanceWeaponWeaponEnchanted_uValue_str;
}
}   // namespace ns_EnhanceWeaponEffect_GetWeaponEnchantedString

// @f4 0x140d23db0  game/magic/EnhanceWeaponEffect.cpp:132
namespace ns_EnhanceWeaponEffect_ProcessEvent {
struct Object;
struct ActorInventoryEvent;
struct Object3;
struct Object4;
struct Object5;
struct Actor;

struct Object
{
    uint8_t pad0[0x40];
    void* m40;
    uint8_t pad48[0x70];
    void* mb8;
    uint8_t padc0[0x60];
    void* m120;
};

struct ActorInventoryEvent
{
    int eEvent;
};

struct Object3
{
    uint8_t pad0[0x130];
    void* pLEFT_WEAPON_SPEED_MULT;
};

struct Object4
{
    void* m0;
    uint8_t pad8[0x108];
    void* m110;
};

struct Object5
{
    uint32_t m0;
};

struct Actor
{
    uint8_t pad0[0x300];
    void* pCurrentProcess;
};

extern "C" uint64_t Actor_GetMagicEquipSlot(uint64_t, uint64_t);
extern "C" uint64_t TESObjectREFR_GetEquipIndex(uint64_t, uint64_t, uint64_t);
void* BSTSingletonImplicit_ActorValue_QInstance();
void ActiveEffect_Dispel(uint64_t, uint8_t);
Actor* MagicTarget_GetTargetAsActor(void*);
void Actor_SetCurrentWeaponEnchantment(int64_t, uint64_t, uint32_t);
void Actor_SetSelectedSpell(int64_t, uint32_t, uint64_t);

int EnhanceWeaponEffect_ProcessEvent(Object* apThis, const ActorInventoryEvent& apEvent, void* apSource)
{
    Actor* pactor;
    Object4* sink;
    ActorValueInfo* psecondaryActorValue;
    Object3* instance;
    bool bleft;
    uint64_t equipSlot;
    Object5* equipIndex;
    uint32_t equipIndexValue;
    uint64_t equipSlot2;
    Object5* equipIndex2;
    uint32_t equipIndexValue2;

    pactor = MagicTarget_GetTargetAsActor(*(void**)((uint8_t*)apThis - 0x60));
    uint8_t* base = (uint8_t*)apThis;
    sink = (Object4*)(base - 0xb8);
    psecondaryActorValue = (ActorValueInfo *)((EnhanceWeaponEffect *)sink)->GetAdditionalActorValue();
    instance = (Object3*)BSTSingletonImplicit_ActorValue_QInstance();
    if ((*(void**)(base - 0x20) == instance->pLEFT_WEAPON_SPEED_MULT) ||
        ((psecondaryActorValue != 0) && ((instance = (Object3*)BSTSingletonImplicit_ActorValue_QInstance(), psecondaryActorValue == instance->pLEFT_WEAPON_SPEED_MULT))))
    {
        bleft = true;
    }
    else
    {
        bleft = false;
    }

    if (apEvent.eEvent)
    {
        if (apEvent.eEvent != INVENTORY_EVENT_SHEATH)
        {
            return Continue;
        }
        if ((0 != pactor) && (pactor->pCurrentProcess != 0))
        {
            uint32_t source0 = 0;
            uint32_t source1 = bleft == 0 ? 1 : 0;
            Actor_SetSelectedSpell((int64_t)pactor, source1, source0);
            equipSlot = Actor_GetMagicEquipSlot((uint64_t)pactor, source1);
            equipIndex = (Object5*)TESObjectREFR_GetEquipIndex((uint64_t)pactor, (uint64_t)&equipIndexValue, equipSlot);
            Actor_SetCurrentWeaponEnchantment((int64_t)pactor, 0, equipIndex->m0);

            if (psecondaryActorValue != 0)
            {
                uint32_t source2 = bleft != 0 ? 1 : 0;
                Actor_SetSelectedSpell((int64_t)pactor, source2, 0);
                equipSlot2 = Actor_GetMagicEquipSlot((uint64_t)pactor, source2);
                equipIndex2 = (Object5*)TESObjectREFR_GetEquipIndex((uint64_t)pactor, (uint64_t)&equipIndexValue2, equipSlot2);
                Actor_SetCurrentWeaponEnchantment((int64_t)pactor, 0, equipIndex2->m0);
            }
        }
    }
    ActiveEffect_Dispel((uint64_t)sink, 1);
    return Continue;
}
}   // namespace ns_EnhanceWeaponEffect_ProcessEvent

// @f4 0x140d23ee0  game/magic/EnhanceWeaponEffect.cpp:116
namespace ns_EnhanceWeaponEffect_Revert {
class Actor;
class AIProcess;

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

struct ActorInventoryEvent;


class AIProcess
{
public:
    void AIProcess_UnregisterActorInventoryEventSink(BSTEventSink<ActorInventoryEvent>* apSink);
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;     // 0x300

    AIProcess* GetCurrentProcess() const { return pCurrentProcess; }
};


class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    char pad08[0x58 - 0x8];
    MagicTarget* pTarget;          // 0x58
    char pad60[0xb8 - 0x60];

    Actor* GetTargetActor() const { return pTarget ? pTarget->GetTargetAsActor() : 0; }
};

class ValueModifierEffect : public ActiveEffect
{
public:
    virtual void ClearTargetImpl();
};

class DualValueModifierEffect : public ValueModifierEffect
{
};

class ActorValueInfo;

class EnhanceWeaponEffect : public DualValueModifierEffect, public BSTEventSink<ActorInventoryEvent>
{
public:
    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);

    const ActorValueInfo* pSecondaryActorValue;   // 0xc0
};

// src: PC_PDB_2019 0x140d23ee0
void EnhanceWeaponEffect::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    ActiveEffect::Revert(apLoadGameBuffer);
    Actor* pactor = GetTargetActor();
    AIProcess* pprocess = pactor ? pactor->GetCurrentProcess() : 0;
    if (pprocess)
        pprocess->AIProcess_UnregisterActorInventoryEventSink(this);
}
}   // namespace ns_EnhanceWeaponEffect_Revert

// @f4 0x140d23f40  game/magic/EnhanceWeaponEffect.cpp:280
namespace ns_EnhanceWeaponEffect_SetWeaponEnchantment {
struct EffectSetting;
struct TESForm;
struct EnhanceWeaponEffect;
struct Actor;
struct ActorValue;

struct EffectSetting
{
    uint8_t pad0[0x78];
    TESForm* data_pAssociatedForm; // +0x78
};

struct TESForm
{
    uint8_t pad0[0x1a];
    unsigned char cFormType; // +0x1a
};

class MagicTarget;
class ActorValueInfo;
struct EnhanceWeaponEffect
{
    uint8_t pad0[0x58];
    MagicTarget* pTarget; // +0x58
    uint8_t pad60[0x38];
    void* pWhichActorValue; // +0x98
    uint8_t pada0[0x20];
    void* pSecondaryActorValue; // +0xc0
    uint8_t SetWeaponEnchantment();
};

struct Actor
{
    uint8_t pad0[0x300];
    void* pCurrentProcess; // +0x300
};

struct ActorValue
{
    uint8_t pad0[0x130];
    void* pLEFT_WEAPON_SPEED_MULT; // +0x130
    uint8_t pad138[0x158];
    void* pWEAPON_SPEED_MULT; // +0x290
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
EffectSetting* ActiveEffect_QEffectSetting(void*);
Actor* MagicTarget_GetTargetAsActor(void*);
void* AIProcess_ForEachEquippedItem_lambda_46c95da9(void*, unsigned char, void*);

uint8_t EnhanceWeaponEffect::SetWeaponEnchantment()
{
    void* penchantment;
    Actor* ptargetActor;
    unsigned int uiequipMask;
    void* tmp4;
    StackObj20 tmp5;
    void* value5 = 0;
    EffectSetting* result = ActiveEffect_QEffectSetting(this);
    if ((&result->data_pAssociatedForm)[0] != 0)
    {
        EffectSetting* result2 = ActiveEffect_QEffectSetting(this);
        void* value4 = 0;
        if (result2->data_pAssociatedForm->cFormType == 0x18)
        {
            EffectSetting* result3 = ActiveEffect_QEffectSetting(this);
            value4 = result3->data_pAssociatedForm;
            value5 = value4;
        }
    }
    void* value6 = pTarget;
    penchantment = value5;
    if (value6 != 0 && value5)
    {
        Actor* result4 = MagicTarget_GetTargetAsActor(value6);
        ptargetActor = result4;
        if (result4 != 0)
        {
            uiequipMask = 0;
            tmp5.m0 = &ptargetActor;
            tmp5.m8 = &penchantment;
            tmp5.m10 = &uiequipMask;
            tmp4 = &tmp5;
            AIProcess_ForEachEquippedItem_lambda_46c95da9((&result4->pCurrentProcess)[0], 0x2b, &tmp4);
            if (uiequipMask > 1)
            {
                if ((uiequipMask & 1) == 0)
                {
                    ActorValue* result6 = BSTSingletonImplicit_ActorValue_QInstance();
                    void* value10 = (&result6->pLEFT_WEAPON_SPEED_MULT)[0];
                    (&pSecondaryActorValue)[0] = 0;
                    pWhichActorValue = value10;
                    return true;
                }
            }
            if (1 == uiequipMask)
            {
                ActorValue* result7 = BSTSingletonImplicit_ActorValue_QInstance();
                void* value12 = result7->pWEAPON_SPEED_MULT;
                pSecondaryActorValue = 0;
                pWhichActorValue = value12;
                return true;
            }
            ActorValue* result8 = BSTSingletonImplicit_ActorValue_QInstance();
            void* value14 = (&result8->pLEFT_WEAPON_SPEED_MULT)[0];
            ActorValue* result9 = BSTSingletonImplicit_ActorValue_QInstance();
            void* value16 = result9->pWEAPON_SPEED_MULT;
            pSecondaryActorValue = value14;
            (&pWhichActorValue)[0] = value16;
            return true;
        }
    }
    return false;
}
}   // namespace ns_EnhanceWeaponEffect_SetWeaponEnchantment

// @f4 0x140d24080  game/magic/EnhanceWeaponEffect.cpp:81
namespace ns_EnhanceWeaponEffect_Start {
class EnhanceWeaponEffect;
void ActiveEffect_Dispel(void*, bool);
void ValueModifierEffect_Start(void*);
uint8_t EnhanceWeaponEffect_SetWeaponEnchantment(void*);

void EnhanceWeaponEffect_Start(EnhanceWeaponEffect* object)
{
    if (EnhanceWeaponEffect_SetWeaponEnchantment(object) == 0) {
        ActiveEffect_Dispel(object, true);
        return;
    }
    ValueModifierEffect_Start(object);
}
}   // namespace ns_EnhanceWeaponEffect_Start

// @f4 0x142a9edd0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EnhanceWeaponEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EnhanceWeaponEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EnhanceWeaponEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EnhanceWeaponEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_EnhanceWeaponEffect

// @f4 0x142a9ee00  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_EnhanceWeaponEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9ee10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect

// @f4 0x142a9ee20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect

// @f4 0x142a9ee30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect

// @f4 0x142a9ee40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect

// @f4 0x142a9ee50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_EnhanceWeaponEffect {
extern float DEG_1_EnhanceWeaponEffect;
extern float DEG_15_EnhanceWeaponEffect;

void init_DEG_15_EnhanceWeaponEffect()
{
	DEG_15_EnhanceWeaponEffect = 15.0f * DEG_1_EnhanceWeaponEffect;
}
}   // namespace ns_init_DEG_15_EnhanceWeaponEffect

// @f4 0x142a9ee70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_EnhanceWeaponEffect {
extern float DEG_TO_RAD_EnhanceWeaponEffect;
extern float DEG_1_EnhanceWeaponEffect;

void init_DEG_1_EnhanceWeaponEffect()
{
    DEG_1_EnhanceWeaponEffect = DEG_TO_RAD_EnhanceWeaponEffect;
}
}   // namespace ns_init_DEG_1_EnhanceWeaponEffect

// @f4 0x142a9ee90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_EnhanceWeaponEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_EnhanceWeaponEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_EnhanceWeaponEffect, 0);
}

// @f4 0x142a9eea0  game/magic/EnhanceWeaponEffect.cpp:369
namespace ns_init_enhanceWeaponRegistrar {
extern unsigned char enhanceWeaponRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), void (*)(), void (*)());
void CheckEnhanceWeaponTarget();
void EnhanceWeaponEffect_CheckCast();
void EnhanceWeaponEffect_Instantiate();

void init_enhanceWeaponRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(enhanceWeaponRegistrar, EffectArchetypes::ENHANCE_WEAPON, EnhanceWeaponEffect_Instantiate, EnhanceWeaponEffect_CheckCast, CheckEnhanceWeaponTarget);
}
}   // namespace ns_init_enhanceWeaponRegistrar

// @f4 0x142a9eee0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_EnhanceWeaponEffect {
extern float fHk2BSScaleSC_EnhanceWeaponEffect;
extern float fBS2HkScaleSC_EnhanceWeaponEffect;

void init_bhkConvert_fBS2HkScaleSC_EnhanceWeaponEffect()
{
    fBS2HkScaleSC_EnhanceWeaponEffect = 1.0f / fHk2BSScaleSC_EnhanceWeaponEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_EnhanceWeaponEffect

// @f4 0x142a9ef00  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EnhanceWeaponEffect {
extern float DEG_15_EnhanceWeaponEffect;
extern float fMaxAngleToConsiderForwardC_EnhanceWeaponEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_EnhanceWeaponEffect()
{
    fMaxAngleToConsiderForwardC_EnhanceWeaponEffect = DEG_15_EnhanceWeaponEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_EnhanceWeaponEffect

// @f4 0x142a9ef20  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_EnhanceWeaponEffect {
extern float DEG_15_EnhanceWeaponEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_EnhanceWeaponEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_EnhanceWeaponEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_EnhanceWeaponEffect = DEG_15_EnhanceWeaponEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_EnhanceWeaponEffect

// @f4 0x142a9ef40  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_EnhanceWeaponEffect {
extern float DEG_1_EnhanceWeaponEffect;
extern float fSmallAngleS_EnhanceWeaponEffect;

void init_Movement_Constants_fSmallAngleS_EnhanceWeaponEffect()
{
    fSmallAngleS_EnhanceWeaponEffect = DEG_1_EnhanceWeaponEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_EnhanceWeaponEffect

// @f4 0x142a9ef60  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EnhanceWeaponEffect {
extern float DEG_1_EnhanceWeaponEffect;
extern float fSmallAngleSpeedS_EnhanceWeaponEffect;

void init_Movement_Constants_fSmallAngleSpeedS_EnhanceWeaponEffect()
{
    fSmallAngleSpeedS_EnhanceWeaponEffect = DEG_1_EnhanceWeaponEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_EnhanceWeaponEffect

// @f4 0x142a9ef80  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_EnhanceWeaponEffect {
extern float fBS2HkScaleSC_EnhanceWeaponEffect;
extern float vBS2HkScaleSC_EnhanceWeaponEffect;
extern float vBS2HkScaleSC_m128_f32_1_EnhanceWeaponEffect;
extern float vBS2HkScaleSC_m128_f32_2_EnhanceWeaponEffect;

void init_bhkConvert_vBS2HkScaleSC_EnhanceWeaponEffect()
{
	vBS2HkScaleSC_EnhanceWeaponEffect = fBS2HkScaleSC_EnhanceWeaponEffect;
	vBS2HkScaleSC_m128_f32_1_EnhanceWeaponEffect = fBS2HkScaleSC_EnhanceWeaponEffect;
	vBS2HkScaleSC_m128_f32_2_EnhanceWeaponEffect = fBS2HkScaleSC_EnhanceWeaponEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_EnhanceWeaponEffect

// @f4 0x142a9efb0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_EnhanceWeaponEffect {
extern float fHk2BSScaleSC_EnhanceWeaponEffect;
extern float vHk2BSScaleSC_EnhanceWeaponEffect;
extern float vHk2BSScaleSC_m128_f32_1_EnhanceWeaponEffect;
extern float vHk2BSScaleSC_m128_f32_2_EnhanceWeaponEffect;

void init_bhkConvert_vHk2BSScaleSC_EnhanceWeaponEffect()
{
	vHk2BSScaleSC_EnhanceWeaponEffect = fHk2BSScaleSC_EnhanceWeaponEffect;
	vHk2BSScaleSC_m128_f32_1_EnhanceWeaponEffect = fHk2BSScaleSC_EnhanceWeaponEffect;
	vHk2BSScaleSC_m128_f32_2_EnhanceWeaponEffect = fHk2BSScaleSC_EnhanceWeaponEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_EnhanceWeaponEffect

// @f4 0x142bd9510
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

// @f4 0x142bd9570
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EnhanceWeaponEffect

// @f4 0x142bd9580
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_EnhanceWeaponEffect

// @f4 0x142bd9590
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_EnhanceWeaponEffect

// @f4 0x142bd95a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EnhanceWeaponEffect
