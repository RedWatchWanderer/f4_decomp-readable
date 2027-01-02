// Functions of game/interface/menus/StatsMenuUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "Setting.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "BSTSingletonImplicit.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"

// @f4 0x140bc47e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StatsMenuUtils_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_3917b636_operator_call

// @f4 0x140bc4830  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StatsMenuUtils_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StatsMenuUtils_lambda_4b841932_operator_call

// @f4 0x140bc4b40  game/interface/menus/StatsMenuUtils.cpp:67
struct Value
{
    uint32_t BodyFlags;
    uint32_t HeadFlags;
};

bool nsStatsMenuUtils_ConditionBoyFunctor_operator_eq(const Value& left, const Value& arRHS)
{
    return (left.BodyFlags == arRHS.BodyFlags)
        && (left.HeadFlags == arRHS.HeadFlags);
}

// @f4 0x140bc4ba0  game/interface/menus/StatsMenuUtils.cpp:77
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& actorValue) const;
};

class PlayerCharacter {
public:
    const ActorValueOwner& GetActorValueOwner() const
    {
        return *reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

class ActorValue {
public:
    const ActorValueInfo& GetRads() const
    {
        return **reinterpret_cast<ActorValueInfo* const*>(reinterpret_cast<const char*>(this) + 0x1D0);
    }
};


extern PlayerCharacter* pPlayer;
extern SettingT<GameSettingCollection> fLethalRads;

namespace nsStatsMenuUtils {
    // src: PC_PDB_2019 0x140bc4ba0
    bool ShowConditionBoyIrradiated()
    {
        const PlayerCharacter* player = pPlayer;
        const float lethalRads = fLethalRads.uValue.f;
        const float currentRads = player->GetActorValueOwner().GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetRads());
        return currentRads >= lethalRads * 0.6f;
    }
}

// @f4 0x140bc4f60  game/interface/menus/StatsMenuUtils.cpp:49
namespace ns_StatsMenuUtils_lambda_c70783ff_operator_call {
// <lambda_c70783ff1bf9097540d4719b1f9a7c76>::operator()
// src: PC_PDB_2019 0x140bc4f60
namespace BSContainer { enum ForEachResult { Stop = 0, Continue = 1 }; }

class EffectSetting
{
public:
    char pad00[0x70];
    unsigned int uiFlagsLo : 15;
    unsigned int bFlag15 : 1; // +0x70 bit 15
    unsigned int uiFlagsHi : 16;
};

struct Target
{
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v28();
    virtual void v30();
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
    virtual void v190();
    virtual void v198();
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
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void v270();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void v290();
    virtual void IncRef();
    virtual void DecRef();
    virtual void LoadGraphics();
    virtual void CreateInstanceData();
    virtual void GetBaseInstanceData();
    virtual void GetAttachedMarkersVisible();
    virtual void SetAttachedMarkersVisible();
    virtual void QSupportsCountPerInstance();
    virtual void SetObjectVoiceType();
    virtual void GetObjectVoiceType();
    virtual void GetSoundForTag();
    virtual void v2f0();
    virtual void v2f8();
    virtual void GetActivateText();
    virtual void CalculateDoFavor();
    virtual void HandleRemoveItemFromContainer();
    virtual void OnRemove3D();
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    virtual int GetSpellType(); // slot 103 (+0x338)
    char pad08[0x1a8];
    void* p1b0; // +0x1b0
};

class ActiveEffect
{
public:
    EffectSetting* QEffectSetting() const;
    char pad00[0x48];
    struct Target* pTarget; // +0x48
    char pad50[0x34];
    unsigned int uiFlagsLo : 15;
    unsigned int bInactive : 1;       // +0x84 bit 15
    unsigned int uiFlagsHi : 16;
};

struct Lambda
{
    bool* drugged;
    bool* addicted;
    BSContainer::ForEachResult StatsMenuUtils_lambda_c70783ff_operator_call(ActiveEffect* const& arpEffect) const;
};

BSContainer::ForEachResult Lambda::StatsMenuUtils_lambda_c70783ff_operator_call(ActiveEffect* const& arspEffect) const
{
    if (arspEffect && (unsigned char)(arspEffect->bInactive ^ 1) & 1 && !(unsigned char)arspEffect->QEffectSetting()->bFlag15)
    {
        Target* pmagicItem = arspEffect->pTarget;
        *drugged = *drugged || (pmagicItem->GetSpellType() == 7 && pmagicItem->p1b0 != 0);
        *addicted = *addicted || pmagicItem->GetSpellType() == 10;
    }
    return (*drugged && *addicted) ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_StatsMenuUtils_lambda_c70783ff_operator_call

// @f4 0x140bc5040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StatsMenuUtils_lambda_d6f0c278_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_d6f0c278_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_d6f0c278_operator_call

// @f4 0x140bc50c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StatsMenuUtils_lambda_a4944182_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_a4944182_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_a4944182_operator_call

// @f4 0x140bc5140  bsmain/BSQueuedResourceCollection.h:216
namespace ns_StatsMenuUtils_lambda_ff0014fd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool StatsMenuUtils_lambda_ff0014fd_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_StatsMenuUtils_lambda_ff0014fd_operator_call

// @f4 0x140bc51d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StatsMenuUtils_lambda_cbd1e327_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool StatsMenuUtils_lambda_cbd1e327_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_StatsMenuUtils_lambda_cbd1e327_operator_call

// @f4 0x140bc5220  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StatsMenuUtils_lambda_cbd1e327_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_cbd1e327_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_StatsMenuUtils_lambda_cbd1e327_helper_func_cdecl

// @f4 0x140bc52a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StatsMenuUtils_lambda_22e71a94_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool StatsMenuUtils_lambda_22e71a94_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_StatsMenuUtils_lambda_22e71a94_operator_call

// @f4 0x140bc52c0  bsmain/BSQueuedResourceCollection.h:251
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool StatsMenuUtils_lambda_22e71a94_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}

// @f4 0x140bc5310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StatsMenuUtils_lambda_94b3dadf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_94b3dadf_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_StatsMenuUtils_lambda_94b3dadf_operator_call

// @f4 0x140bc5360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_StatsMenuUtils_lambda_94b3dadf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool StatsMenuUtils_lambda_94b3dadf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_StatsMenuUtils_lambda_94b3dadf_helper_func_cdecl

// @f4 0x140bc53c0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_c70783ff {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int StatsMenuUtils_lambda_c70783ff_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_c70783ff(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = StatsMenuUtils_lambda_c70783ff_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_c70783ff

// @f4 0x140bc5430  game/magic/MagicTarget.h:69
namespace ns_ActiveEffectList_ForEach_lambda_c70783ff {
class ActiveEffectList;

void BSTArray_ForEach_lambda_c70783ff(ActiveEffectList* list);

class ActiveEffectList {
public:
    void ActiveEffectList_ForEach_lambda_c70783ff();

    uint8_t pad0[0x18];
    uint8_t unk18;
};

void ActiveEffectList::ActiveEffectList_ForEach_lambda_c70783ff()
{
    unk18++;
    BSTArray_ForEach_lambda_c70783ff(this);
    unk18--;
}
}   // namespace ns_ActiveEffectList_ForEach_lambda_c70783ff

// @f4 0x140bc5450  game/magic/MagicTarget.h:260
namespace ns_MagicTarget_ForEachActiveEffect_lambda_c70783ff {
// A node with a nesting counter at +0x18.  src: PDB 1.10.155 (name)
struct ActiveEffectList {
    char unknown000[0x18];
    uint8_t ucIterating;
};

struct Arg;
// Hands out its current node.  src: reasoned name
struct MagicTarget {
    virtual void Unknown00();
    virtual void AddTarget();
    virtual void GetTargetStatsObject();
    virtual void MagicTargetIsActor();
    virtual void IsInvulnerable();
    virtual void InvalidateCommandedActorEffect();
    virtual void CanAddActiveEffect();
    virtual ActiveEffectList* GetActiveEffectList() = 0;  // vtable +0x38
    void ForEachActiveEffect(Arg* arg);
};

void BSTArray_ForEach_lambda_c70783ff(ActiveEffectList* node, Arg* arg);

// Visits the current node with its busy counter raised.
void MagicTarget::ForEachActiveEffect(Arg* arFunc)
{
    if (ActiveEffectList* plist = GetActiveEffectList()) {
        ++plist->ucIterating;
        BSTArray_ForEach_lambda_c70783ff(plist, arFunc);
        --plist->ucIterating;
    }
}
}   // namespace ns_MagicTarget_ForEachActiveEffect_lambda_c70783ff

// @f4 0x140bc5490  shared/ai/ActorValue.h:228
namespace ns_ActorValue_QLEFT_MOBILITY_CONDITION {
// Record whose pointer at 0x128 is read here.
struct LookupRecord
{
    uint8_t header[0x128];
    void* value;  // 0x128
};

LookupRecord* BSTSingletonImplicit_ActorValue_QInstance(void* key);

// Looks the record up and returns its value at 0x128.
void* ActorValue_QLEFT_MOBILITY_CONDITION(void* key)
{
    return BSTSingletonImplicit_ActorValue_QInstance(key)->value;
}
}   // namespace ns_ActorValue_QLEFT_MOBILITY_CONDITION

// @f4 0x140bc54b0  shared/ai/ActorValue.h:257
namespace ns_ActorValue_QRIGHT_MOBILITY_CONDITION {
// ActorValue_QRIGHT_MOBILITY_CONDITION: the pointer at +0x208 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
// src: PDB 1.10.155 (name); layout src: reasoned
struct ActorValue {
    uint64_t pABSORB_CHANCE;  // 00
    uint64_t pACTION_POINTS;  // 08
    uint64_t pAGGRESSION;  // 10
    uint64_t pAGILITY;  // 18
    uint64_t pAIM_STABILITY;  // 20
    uint64_t pALCHEMY;  // 28
    uint64_t pANIMATION_MULT;  // 30
    uint64_t pARMOR_PERKS;  // 38
    uint64_t pASSISTANCE;  // 40
    uint64_t pATTACK_DAMAGE_MULT;  // 48
    uint64_t pBLINDNESS;  // 50
    uint64_t pBLOCK;  // 58
    uint64_t pBLOODY_MESS;  // 60
    uint64_t pBOW_SPEED_BONUS;  // 68
    uint64_t pBOW_STAGGER_BONUS;  // 70
    uint64_t pBRAIN_CONDITION;  // 78
    uint64_t pCARRY_WEIGHT;  // 80
    uint64_t pCHARISMA;  // 88
    uint64_t pCOMBAT_HEALTH_REGEN_MULT;  // 90
    uint64_t pCONFIDENCE;  // 98
    uint64_t pCRITICAL_CHANCE;  // A0
    uint64_t pDAMAGE_RESISTANCE;  // A8
    uint64_t pDEAFNESS;  // B0
    uint64_t pENCHANTING;  // B8
    uint64_t pENDURANCE;  // C0
    uint64_t pENDURANCE_CONDITION;  // C8
    uint64_t pEXPERIENCE;  // D0
    uint64_t pHEALTH;  // D8
    uint64_t pHEAL_RATE_MULT;  // E0
    uint64_t pIDLE_CHATTER_TIME_MIN;  // E8
    uint64_t pIDLE_CHATTER_TIME_MAX;  // F0
    uint64_t pIGNORE_CRIPPLED_LIMBS;  // F8
    uint64_t pINTELLIGENCE;  // 100
    uint64_t pINVISIBILITY;  // 108
    uint64_t pKARMA;  // 110
    uint64_t pLEFT_ATTACK_CONDITION;  // 118
    uint64_t pLEFT_ITEM_CHARGE;  // 120
    uint64_t pLEFT_MOBILITY_CONDITION;  // 128
    uint64_t pLEFT_WEAPON_SPEED_MULT;  // 130
    uint64_t pLOCKPICKING;  // 138
    uint64_t pLUCK;  // 140
    uint64_t pMASS;  // 148
    uint64_t pMELEE_DAMAGE;  // 150
    uint64_t pMORALITY;  // 158
    uint64_t pMOVEMENT_NOISE_MULT;  // 160
    uint64_t pNIGHT_EYE_BONUS;  // 168
    uint64_t pPERCEPTION;  // 170
    uint64_t pPERCEPTION_CONDITION;  // 178
    uint64_t pPICKPOCKET;  // 180
    uint64_t pPOISON_RESISTANCE;  // 188
    uint64_t pPOWER_ARMOR_BATTERY;  // 190
    uint64_t pPOWER_ARMOR_HEAD_CONDITION;  // 198
    uint64_t pPOWER_ARMOR_TORSO_CONDITION;  // 1A0
    uint64_t pPOWER_ARMOR_LEFT_ARM_CONDITION;  // 1A8
    uint64_t pPOWER_ARMOR_RIGHT_ARM_CONDITION;  // 1B0
    uint64_t pPOWER_ARMOR_LEFT_LEG_CONDITION;  // 1B8
    uint64_t pPOWER_ARMOR_RIGHT_LEG_CONDITION;  // 1C0
    uint64_t pRAD_HEALTH_MAX;  // 1C8
    uint64_t pRADS;  // 1D0
    uint64_t pFATIGUE_AP_MAX;  // 1D8
    uint64_t pFATIGUE;  // 1E0
    uint64_t pREFLECT_DAMAGE;  // 1E8
    uint64_t pRESTORE_CONDITION_RATE;  // 1F0
    uint64_t pRIGHT_ATTACK_CONDITION;  // 1F8
    uint64_t pRIGHT_ITEM_CHARGE;  // 200
    void*    pRIGHT_MOBILITY_CONDITION;  // 208
};

ActorValue* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QRIGHT_MOBILITY_CONDITION()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->pRIGHT_MOBILITY_CONDITION;
}
}   // namespace ns_ActorValue_QRIGHT_MOBILITY_CONDITION

// @f4 0x142a8bc00  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_StatsMenuUtils

// @f4 0x142a8bc30  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_StatsMenuUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a8bc40  bsresource/BSResourceEntryDB.h:534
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

// @f4 0x142a8bc90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils

// @f4 0x142a8bca0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils

// @f4 0x142a8bcb0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils);
}

// @f4 0x142a8bcc0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils

// @f4 0x142a8bcd0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_StatsMenuUtils {
extern float DEG_1_StatsMenuUtils;
extern float DEG_15_StatsMenuUtils;

// Derives one global setting from another at startup.
void init_DEG_15_StatsMenuUtils()
{
    DEG_15_StatsMenuUtils = DEG_1_StatsMenuUtils * 15.0f;
}
}   // namespace ns_init_DEG_15_StatsMenuUtils

// @f4 0x142a8bcf0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_StatsMenuUtils {
extern float DEG_TO_RAD_StatsMenuUtils;
extern float DEG_1_StatsMenuUtils;

void init_DEG_1_StatsMenuUtils()
{
    DEG_1_StatsMenuUtils = DEG_TO_RAD_StatsMenuUtils;
}
}   // namespace ns_init_DEG_1_StatsMenuUtils

// @f4 0x142a8bd10  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_StatsMenuUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_StatsMenuUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_StatsMenuUtils, 0);
}

// @f4 0x142a8bd20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_StatsMenuUtils {
extern float fHk2BSScaleSC_StatsMenuUtils;
extern float fBS2HkScaleSC_StatsMenuUtils;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_StatsMenuUtils()
{
    fBS2HkScaleSC_StatsMenuUtils = 1.0f / fHk2BSScaleSC_StatsMenuUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_StatsMenuUtils

// @f4 0x142a8bd40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StatsMenuUtils {
extern float DEG_15_StatsMenuUtils;
extern float fMaxAngleToConsiderForwardC_StatsMenuUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_StatsMenuUtils()
{
    fMaxAngleToConsiderForwardC_StatsMenuUtils = DEG_15_StatsMenuUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_StatsMenuUtils

// @f4 0x142a8bd60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_StatsMenuUtils {
extern float DEG_1_StatsMenuUtils;
extern float fSmallAngleS_StatsMenuUtils;

void init_Movement_Constants_fSmallAngleS_StatsMenuUtils()
{
    fSmallAngleS_StatsMenuUtils = DEG_1_StatsMenuUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_StatsMenuUtils

// @f4 0x142a8bd80  bspathfinding/MovementDefines.h:208
extern float DEG_1_StatsMenuUtils;
extern float fSmallAngleSpeedS_StatsMenuUtils;

void init_Movement_Constants_fSmallAngleSpeedS_StatsMenuUtils()
{
    fSmallAngleSpeedS_StatsMenuUtils = DEG_1_StatsMenuUtils;
}

// @f4 0x142a8bda0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_StatsMenuUtils {
extern float fBS2HkScaleSC_StatsMenuUtils;
extern float vBS2HkScaleSC_StatsMenuUtils;
extern float vBS2HkScaleSC_m128_f32_1_StatsMenuUtils;
extern float vBS2HkScaleSC_m128_f32_2_StatsMenuUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_StatsMenuUtils()
{
    vBS2HkScaleSC_StatsMenuUtils = fBS2HkScaleSC_StatsMenuUtils;
    vBS2HkScaleSC_m128_f32_1_StatsMenuUtils = fBS2HkScaleSC_StatsMenuUtils;
    vBS2HkScaleSC_m128_f32_2_StatsMenuUtils = fBS2HkScaleSC_StatsMenuUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_StatsMenuUtils

// @f4 0x142a8bdd0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_StatsMenuUtils {
extern float fHk2BSScaleSC_StatsMenuUtils;
extern float vHk2BSScaleSC_StatsMenuUtils;
extern float vHk2BSScaleSC_m128_f32_1_StatsMenuUtils;
extern float vHk2BSScaleSC_m128_f32_2_StatsMenuUtils;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_StatsMenuUtils()
{
    vHk2BSScaleSC_StatsMenuUtils = fHk2BSScaleSC_StatsMenuUtils;
    vHk2BSScaleSC_m128_f32_1_StatsMenuUtils = fHk2BSScaleSC_StatsMenuUtils;
    vHk2BSScaleSC_m128_f32_2_StatsMenuUtils = fHk2BSScaleSC_StatsMenuUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_StatsMenuUtils

// @f4 0x142bd0ab0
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

// @f4 0x142bd0b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_StatsMenuUtils

// @f4 0x142bd0b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_StatsMenuUtils

// @f4 0x142bd0b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_StatsMenuUtils

// @f4 0x142bd0b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_StatsMenuUtils
