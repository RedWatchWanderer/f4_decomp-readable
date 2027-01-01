// Functions of game/ai/ActorEquipManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include "TESObjectREFR.h"
#include <atomic>
#include "BaseFormComponent.h"
#include "NiPoint3.h"
#include "shared/BSTArrayIterator.h"
#include "shared/Collector.h"
#include "shared/ContainerObject.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/Writer.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "shared/BGSObjectInstance.h"
#include "types/BGSEquipSlot.h"
#include "types/MagicEquipParams.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSKeyword.h"
#include "types/ExtraDataList.h"
#include "types/EquippedItem.h"
#include "types/ObjectEquipParams.h"
#include "enums/BSContainer.h"
#include "enums/MagicSystem.h"
#include "AIProcess.h"
#include "types/BGSInventoryEquipSlots.h"
#include "types/BGSInventoryItem.h"
#include "types/TESBoundObject.h"
#include "layout/BGSEquipSlot.h"
#include "layout/BGSObjectInstance.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_BSShaderData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSResource_RHandleType_Entry_NiTexture.h"
#include "layout/BSTArray_BGSEquipSlot.h"

// @f4 0x140e1b9b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorEquipManager_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_3917b636_operator_call

// @f4 0x140e1ba00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ActorEquipManager_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_4b841932_operator_call

// @f4 0x140e1ba50  game/ai/ActorEquipManager.cpp:62
namespace ns_ObjectEquipParams_SaveGame {
struct ObjectEquipParams
{
    uint32_t uiStackID;
    uint32_t uiNumber;
    BGSEquipSlot*    pEquipSlot;
    BGSEquipSlot*    pSlotBeingReplaced;
    uint8_t  bQueueEquip;
    uint8_t  bForceEquip;
    uint8_t  bPlayEquipSounds;
    uint8_t  bApplyNow;
    uint8_t  bLocked;
    uint8_t  bExtraWasDeleted;
    void SaveGame(Writer* writer);
};

void BGSSaveGameBuffer_SaveFormID_TESForm(void* writer, const void* value, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

inline void WriterU32(Writer* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte(Writer* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

void ObjectEquipParams::SaveGame(Writer* apSaveGameBuffer)
{
    WriterU32(apSaveGameBuffer, uiNumber);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pEquipSlot, false);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, pSlotBeingReplaced, false);
    WriterByte(apSaveGameBuffer, bQueueEquip);
    WriterByte(apSaveGameBuffer, bForceEquip);
    WriterByte(apSaveGameBuffer, bPlayEquipSounds);
    WriterByte(apSaveGameBuffer, bApplyNow);
    WriterByte(apSaveGameBuffer, bExtraWasDeleted);
}
}   // namespace ns_ObjectEquipParams_SaveGame

// @f4 0x140e1bb80  game/ai/ActorEquipManager.cpp:77
namespace ns_ObjectEquipParams_LoadGame {
TESForm* TESForm_GetFormByNumericID(unsigned);struct BGSLoadFormBuffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};struct ObjectEquipParams{unsigned uiStackID,uiNumber;BGSEquipSlot* pEquipSlot;BGSEquipSlot* pSlotBeingReplaced;unsigned char bQueueEquip,bForceEquip,bPlayEquipSounds,bApplyNow,bLocked,bExtraWasDeleted;void ObjectEquipParams_LoadGame(BGSLoadFormBuffer*);};
BGSEquipSlot* ReadSlot(BGSLoadFormBuffer*b){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);return dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(id));}
void ObjectEquipParams::ObjectEquipParams_LoadGame(BGSLoadFormBuffer*apLoadGameBuffer){apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&uiNumber,4,4);pEquipSlot=ReadSlot(apLoadGameBuffer);pSlotBeingReplaced=ReadSlot(apLoadGameBuffer);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bQueueEquip,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bForceEquip,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bPlayEquipSounds,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bApplyNow,1,1);apLoadGameBuffer->BGSLoadGameBuffer_LoadDataEndian(&bExtraWasDeleted,1,1);}
}   // namespace ns_ObjectEquipParams_LoadGame

// @f4 0x140e1bf80  game/ai/ActorEquipManager.cpp:264
namespace ns_ActorEquipManager_EquipSpell_BGSEquipSlot {
class SpellItem;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int flags);
    volatile long uiRefCount;

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;

    void BGSObjectInstance_ctor_TESForm(TESForm* apObject, TBO_InstanceData* apData) throw();
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData) throw() { BGSObjectInstance_ctor_TESForm(apObject, apData); }
    ~BGSObjectInstance()
    {
        if (spInstanceData)
            spInstanceData->DecRef();
    }
};


class ActorEquipManager
{
public:
    bool EquipSpell(Actor* apActor, SpellItem* apSpell, BGSEquipSlot const* apSlot);

protected:
    const BGSEquipSlot* GetDesiredEquipSlot(Actor* apActor, const BGSObjectInstance& arObject) throw();
    template <class T, class P>
    bool Equip(Actor* apActor, T apItem, P& arParams) throw();
};

// src: PC_PDB_2019 0x140e1bf80
bool ActorEquipManager::EquipSpell(Actor* apActor, SpellItem* apSpell, BGSEquipSlot const* apSlot)
{
    if (!apActor || !apSpell)
        return true;
    const BGSEquipSlot* slot = apSlot ? apSlot : GetDesiredEquipSlot(apActor, BGSObjectInstance((TESForm*)apSpell, 0));
    MagicEquipParams params;
    params.pEquipSlot = slot;
    params.bQueueEquip = false;
    params.bForceEquip = false;
    return Equip<SpellItem*, MagicEquipParams>(apActor, apSpell, params);
}
}   // namespace ns_ActorEquipManager_EquipSpell_BGSEquipSlot

// @f4 0x140e1c040  game/ai/ActorEquipManager.cpp:282
namespace ns_ActorEquipManager_EquipSpell_MagicSystem {
class Actor;
class ActorEquipManager;
class SpellItem;
extern "C" void* Actor_GetMagicEquipSlot(void* self, uint32_t arg);
extern "C" bool ActorEquipManager_EquipSpell_BGSEquipSlot(void* self, void* a, void* b, void* c);

extern "C" bool ActorEquipManager_EquipSpell_MagicSystem(ActorEquipManager* self, Actor* apActor, SpellItem* apSpell, uint32_t aeSource)
{
    if (apActor == nullptr || apSpell == nullptr) {
        return true;
    }
    void* pequipSlot = Actor_GetMagicEquipSlot(apActor, aeSource);
    return ActorEquipManager_EquipSpell_BGSEquipSlot(self, apActor, apSpell, pequipSlot);
}
}   // namespace ns_ActorEquipManager_EquipSpell_MagicSystem

// @f4 0x140e1c330  game/ai/ActorEquipManager.cpp:361
namespace ns_ActorEquipManager_UnequipSpell_MagicSystem {
class Actor;
class ActorEquipManager;
class SpellItem;
extern "C" void* Actor_GetMagicEquipSlot(void* self, uint32_t index);
extern "C" void ActorEquipManager_UnequipSpell_BGSEquipSlot(void* self, void* a, void* b, void* c);

extern "C" void ActorEquipManager_UnequipSpell_MagicSystem(ActorEquipManager* self, Actor* apActor, SpellItem* apSpell, uint32_t aeSource)
{
    if (apActor == nullptr) {
        return;
    }
    if (apSpell != nullptr) {
        void* pequipSlot = Actor_GetMagicEquipSlot(apActor, aeSource);
        ActorEquipManager_UnequipSpell_BGSEquipSlot(self, apActor, apSpell, pequipSlot);
    }
}
}   // namespace ns_ActorEquipManager_UnequipSpell_MagicSystem

// @f4 0x140e1c5e0  game/ai/ActorEquipManager.cpp:401
namespace ns_ActorEquipManager_UnequipItem {
struct EquippedItem;
struct TESForm;

struct EquippedItem
{
	TESForm* Item_pObject;
	char pad08[0x8];
	unsigned __int64 pEquipSlot;
};

struct TESForm
{
	char pad00[0x1a];
	unsigned char cFormType;
};

void ActorEquipManager_UnequipSpell_BGSEquipSlot(unsigned __int64, unsigned __int64, TESForm*, unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, EquippedItem*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void ActorEquipManager_UnequipItem(unsigned __int64 auiArg0, unsigned __int64 apActor, EquippedItem* arEquippedItem, unsigned int abQueueEquip)
{
	if (apActor)
	{
	TESForm* v0 = arEquippedItem->Item_pObject;
	if (arEquippedItem->Item_pObject->cFormType == SPEL_ID)
	{
	unsigned __int64 u102 = arEquippedItem->pEquipSlot;
	ActorEquipManager_UnequipSpell_BGSEquipSlot(auiArg0, apActor, v0, arEquippedItem->pEquipSlot);
	return;
	}
	unsigned __int64 u103 = arEquippedItem->pEquipSlot;
	ActorEquipManager_UnequipObject(auiArg0, apActor, arEquippedItem, (unsigned int)abQueueEquip | 0xffffffff, arEquippedItem->pEquipSlot, 0xffffffff, (unsigned char)abQueueEquip, 1, 0, 0, 0);
	}
}
}   // namespace ns_ActorEquipManager_UnequipItem

// @f4 0x140e1c650  game/ai/ActorEquipManager.cpp:416
extern "C" void BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(void* self, void* args);

extern "C" void ActorEquipManager_UnequipItems(void* self, void* apActor, void* arEquippedItemArray, uint8_t abQueueEquip)
{
    void* args[3];
    args[0] = self;
    args[1] = &apActor;
    args[2] = &abQueueEquip;
    BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(arEquippedItemArray, args);
}

// @f4 0x140e1cbc0  game/ai/ActorEquipManager.cpp:588
namespace ns_ActorEquipManager_ToggleEquipSpell {
struct Actor;
struct BGSObjectInstance;
class TBO_InstanceData;

struct Actor
{
	char pad00[0x3e8];
	unsigned __int64 a3e8[1];
};

struct BGSObjectInstance
{
	char pad00[0x8];
	TBO_InstanceData* spInstanceData;
};

class TBO_InstanceData
{

public:
	virtual void V0(unsigned int);
	volatile long uiRefCount;
};

void BGSObjectInstance_ctor_TESForm(void*, unsigned __int64, unsigned int);
unsigned __int64 ActorEquipManager_GetDesiredEquipSlot(unsigned __int64, Actor*, void*);
unsigned int Actor_GetMagicCastingSource_BGSEquipSlot(Actor*, unsigned __int64);
unsigned __int64 Actor_GetSelectedSpellPower(Actor*);
void ActorEquipManager_EquipSpell_BGSEquipSlot(unsigned __int64, Actor*, unsigned __int64, unsigned __int64);
void ActorEquipManager_UnequipSpell_BGSEquipSlot(unsigned __int64, Actor*, unsigned __int64, unsigned __int64);

void ActorEquipManager_ToggleEquipSpell(unsigned __int64 auiArg0, Actor* apActor, unsigned __int64 apSpell, unsigned __int64 apSlot)
{
	BGSObjectInstance kLocalm18;
	unsigned __int64 v1;
	v1 = apSlot;
	if (!apSlot)
	{
	BGSObjectInstance_ctor_TESForm(&kLocalm18, apSpell, 0);
	unsigned __int64 desiredEquipSlot = ActorEquipManager_GetDesiredEquipSlot(auiArg0, apActor, &kLocalm18);
	TBO_InstanceData* v0 = kLocalm18.spInstanceData;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->uiRefCount))
	{
	v0->V0(1);
	}
	}
	v1 = desiredEquipSlot;
	}
	unsigned int esource = Actor_GetMagicCastingSource_BGSEquipSlot(apActor, v1);
	if (apActor->a3e8[(int)((unsigned int)esource)] != apSpell)
	{
	unsigned __int64 selectedSpellPower = Actor_GetSelectedSpellPower(apActor);
	if (selectedSpellPower != apSpell)
	{
	ActorEquipManager_EquipSpell_BGSEquipSlot(auiArg0, apActor, apSpell, v1);
	return;
	}
	}
	ActorEquipManager_UnequipSpell_BGSEquipSlot(auiArg0, apActor, apSpell, v1);
}
}   // namespace ns_ActorEquipManager_ToggleEquipSpell

// @f4 0x140e1cc90  game/ai/ActorEquipManager.cpp:130
namespace ns_ActorEquipManager_IsSlotCurrentlyBeingReplaced {
// src: PC_PDB_2019 0x140e1cc90


class BGSEquipType
{
public:
    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSEquipSlot const* GetEquipSlot(TBO_InstanceData const* apData);

    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
};


extern "C" __declspec(thread) BGSEquipSlot const* pSlotCurrentlyBeingReplaced;

class ActorEquipManager
{
public:
    bool IsSlotCurrentlyBeingReplaced(TESForm* apForm, TBO_InstanceData const* apData) const;
};

// src: PC_PDB_2019 0x140e1cc90
bool ActorEquipManager::IsSlotCurrentlyBeingReplaced(TESForm* apForm, TBO_InstanceData const* apData) const
{
    BGSEquipType* pequipType = BGSEquipType::GetFormAsEquipType(apForm);
    BGSEquipSlot const* pSlot = pequipType ? pequipType->GetEquipSlot(apData) : nullptr;

    if (pSlotCurrentlyBeingReplaced && pSlotCurrentlyBeingReplaced->CheckForSlotConflict(pSlot))
        return true;

    return false;
}
}   // namespace ns_ActorEquipManager_IsSlotCurrentlyBeingReplaced

// @f4 0x140e1cd00  game/ai/ActorEquipManager.cpp:960
namespace ns_ActorEquipManager_CanEquip {
class ActorValueInfo;

class TESFileArray;
class TESForm {
public:
  virtual void Unk00();
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk05();
  virtual void Unk06();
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
  virtual void Unk32();
  virtual void Unk33();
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
  virtual void Unk4E();
  virtual void UnClone3D();
  virtual void IsMarker();
  virtual void IsOcclusionMarker();
  virtual void Unk52();
  virtual void IncRef();
  virtual void DecRef();
  virtual void LoadGraphics();
  virtual void CreateInstanceData();
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
  TESFileArray* sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  int GetFormType() const { return formType; }
  bool IsFlag7() const { return (formFlags >> 7) & 1; }
};
class TESBoundObject : public TESForm {};

template <class T> static inline T *FormCast(TESForm *apForm) {
  return apForm && apForm->GetFormType() == T::kTypeID ? static_cast<T *>(apForm) : 0;
}

class TESObjectARMO : public TESBoundObject {
public:
  enum { kTypeID = 0x1d };
  bool Protects(const ActorValueInfo &arCondition, bool abOnly) const throw();
};
class TESObjectMISC : public TESBoundObject {
public:
  enum { kTypeID = 0x23 };
};
class TESObjectWEAP : public TESBoundObject {
public:
  enum { kTypeID = 0x2b };
  class InstanceData {
  public:
    char data[0x137];
    signed char eType;
  };
};

class BGSKeywordForm {
public:
  static BGSKeywordForm *GetFormAsKeywordForm(TESForm *apForm) throw();
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    void *vtable;
    long uiRefCount;
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned uiCount;
    unsigned short usFlags;
    bool IsEquipped() const { return (usFlags >> 3) & 1; }
    bool HasKeyword(const BGSKeyword *apKeyword,
                    const BGSKeywordForm *apBaseKeywords) const throw();
  };
  TESBoundObject *pObject;
  Stack *spStackData;
  const Stack *GetStackAt(unsigned auiIndex) const throw();
};

class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &arHandleID) const
      throw();
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned uiID;
  };
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor) throw();
const ActorValueInfo *GetInternalHeadCondition(Actor &arActor) throw();
}
namespace ActorUtils {
bool IsIncorrectHealObject(const TESBoundObject &arItemToEquip,
                           const Actor &arActor) throw();
}
extern BGSKeyword *PowerArmor_GetArmorKeyword() throw();
extern bool ExtraDataList_IsBroken(const ExtraDataList *) throw();

extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSKeyword *PlayerCannotEquipKeyword_pForm;

class ActorEquipManager {
public:
  enum CanEquipResult {
    SUCCESS,
    INVALID_ITEM,
    NO_MOD_EQUIP,
    PA_WHILE_NOT_IN_PA,
    NON_PA_WHILE_IN_PA,
    EQUIP_STATE_LOCKED,
    ITEM_BROKEN,
    NO_EQUIP_KEYWORD
  };
  CanEquipResult CanEquip(Actor &arActor,
                          const InventoryInterface::Handle &arhItem,
                          unsigned auiStackID);
};

// src: PC_PDB_2019 0x140e1cd00
ActorEquipManager::CanEquipResult
ActorEquipManager::CanEquip(Actor &arActor,
                            const InventoryInterface::Handle &arhItem,
                            unsigned auiStackID) {
  CanEquipResult result = SUCCESS;
  const BGSInventoryItem *pitem = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arhItem.uiID);
  if (pitem) {
    const BGSInventoryItem::Stack *pstack = pitem->GetStackAt(auiStackID);
    if (pstack && pitem->pObject && pitem->pObject->GetFormType() != AMMO_ID) {
      BGSKeywordForm *pbaseKeywords = BGSKeywordForm::GetFormAsKeywordForm(pitem->pObject);
      bool wearingPowerArmor = PowerArmor::QActorInPowerArmor(arActor);
      if (pstack->IsEquipped())
        result = EQUIP_STATE_LOCKED;
      else if (ExtraDataList_IsBroken(pstack->spExtra))
        result = ITEM_BROKEN;
      else if (&arActor == TESObjectREFR_pPlayerRefr &&
               pstack->HasKeyword(PlayerCannotEquipKeyword_pForm, pbaseKeywords))
        result = NO_EQUIP_KEYWORD;
      TESBoundObject *object = pitem->pObject;
      switch (pitem->pObject->GetFormType()) {
      case ARMO_ID: {
        TESObjectARMO *armor = FormCast<TESObjectARMO>(object);
        bool bitemIsPowerArmorArmor = pstack->HasKeyword(PowerArmor_GetArmorKeyword(), pbaseKeywords);
        if (!wearingPowerArmor) {
          if (bitemIsPowerArmorArmor)
            result = PA_WHILE_NOT_IN_PA;
        } else if (!bitemIsPowerArmorArmor) {
          const ActorValueInfo *pheadCondition = PowerArmor::GetInternalHeadCondition(arActor);
          if (pheadCondition && armor->Protects(*pheadCondition, true))
            result = SUCCESS;
          else
            result = NON_PA_WHILE_IN_PA;
        }
        break;
      }
      case MISC_ID: {
        TESObjectMISC *misc = FormCast<TESObjectMISC>(object);
        if (misc->GetFormType() == MISC_ID && misc->IsFlag7())
          result = NO_MOD_EQUIP;
        break;
      }
      case WEAP_ID: {
        TESObjectWEAP *weapon = FormCast<TESObjectWEAP>(object);
        const TESObjectWEAP::InstanceData *pweapdata =
            reinterpret_cast<const TESObjectWEAP::InstanceData *>(
                weapon->GetBaseInstanceData());
        if (wearingPowerArmor && pweapdata && (pweapdata->eType == -1 || pweapdata->eType == 0))
          result = NON_PA_WHILE_IN_PA;
        break;
      }
      case ALCH_ID:
        if (ActorUtils::IsIncorrectHealObject(*object, arActor))
          result = INVALID_ITEM;
        break;
      }
    } else
      result = INVALID_ITEM;
  } else
    result = INVALID_ITEM;
  return result;
}
}   // namespace ns_ActorEquipManager_CanEquip

// @f4 0x140e1cee0  game/ai/ActorEquipManager.cpp:606
namespace ns_ActorEquipManager_GetDesiredEquipSlot {
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };

namespace MagicSystem {
enum SpellType { kSpell, kDisease, kPower, kLesserPower };
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

enum ENUM_FORM_ID { SPEL = 0x19, SCRL = 0x1a, ARMO = 0x1d, WEAP = 0x2b };

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long uiRefCount;
};

class TESFileArray;
class TESForm {
public:
    virtual void Unk00() throw();
    virtual void GetFormComponentType() throw();
    virtual void InitializeDataComponent() throw();
    virtual void ClearDataComponent() throw();
    virtual void InitComponent() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void InitializeData() throw();
    virtual void ClearData() throw();
    virtual void Load() throw();
    virtual void LoadPartial() throw();
    virtual void LoadEdit() throw();
    virtual void CreateDuplicateForm() throw();
    virtual void AddChange() throw();
    virtual void RemoveChange() throw();
    virtual void FindInFileFast() throw();
    virtual void CheckSaveGame() throw();
    virtual void SaveGame() throw();
    virtual void LoadGame() throw();
    virtual void InitLoadGame() throw();
    virtual void FinishLoadGame() throw();
    virtual void Revert() throw();
    virtual void InitItemImpl() throw();
    virtual void GetRevertFile() throw();
    virtual void GetDescriptionOwnerFile() throw();
    virtual void GetSavedFormType() throw();
    virtual void GetFormDetailedString() throw();
    virtual void GetKnown() throw();
    virtual void GetRandomAnim() throw();
    virtual void GetPlayable() throw();
    virtual void IsHeadingMarker() throw();
    virtual void IsHeadtrackMarker() throw();
    virtual void GetDangerous() throw();
    virtual void QHasCurrents() throw();
    virtual void GetObstacle() throw();
    virtual void QIsLODLandObject() throw();
    virtual void GetOnLocalMap() throw();
    virtual void GetMustUpdate() throw();
    virtual void SetOnLocalMap() throw();
    virtual void GetIgnoredBySandbox() throw();
    virtual void SetDelete() throw();
    virtual void SetAltered() throw();
    virtual void SaveObjectBound() throw();
    virtual void LoadObjectBound() throw();
    virtual void SavePreviewTransform() throw();
    virtual void LoadPreviewTransform() throw();
    virtual void IsBoundObject() throw();
    virtual void IsObject() throw();
    virtual void IsMagicItem() throw();
    virtual void IsWater() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void GetRefCount() throw();
    virtual void GetTextForParsedSubTag() throw();
    virtual void Copy() throw();
    virtual void BelongsInGroup() throw();
    virtual void CreateGroupData() throw();
    virtual void GetFormEditorIDLength() throw();
    virtual void GetFormEditorID() throw();
    virtual void SetFormEditorID() throw();
    virtual void IsParentForm() throw();
    virtual void IsParentFormTree() throw();
    virtual void IsFormTypeChild() throw();
    virtual void LoopingActivate() throw();
    virtual void Activate() throw();
    virtual void SetFormID() throw();
    virtual void GetObjectTypeName() throw();
    virtual void QAvailableInGame() throw();
    virtual void GetObjectTemplate() throw();
    virtual void GetPreviewTransform() throw();
    virtual void GetSoundTagComponent() throw();
    virtual void GetFilledSlots() throw();
    virtual void GetFilledSlotsImpl() throw();
    virtual void GetDesirability() throw();
    virtual void Unk4A() throw();
    virtual void Unk4B() throw();
    virtual void Unk4C() throw();
    virtual void Unk4D() throw();
    virtual void Unk4E() throw();
    virtual void Unk4F() throw();
    virtual void Unk50() throw();
    virtual void Unk51() throw();
    virtual void Unk52() throw();
    virtual void Unk53() throw();
    virtual void Unk54() throw();
    virtual void Unk55() throw();
    virtual void Unk56() throw();
    virtual void Unk57() throw();
    virtual void Unk58() throw();
    virtual void Unk59() throw();
    virtual void Unk5A() throw();
    virtual void Unk5B() throw();
    virtual void Unk5C() throw();
    virtual void Unk5D() throw();
    virtual void Unk5E() throw();
    virtual void Unk5F() throw();
    virtual void Unk60() throw();
    virtual void Unk61() throw();
    virtual void Unk62() throw();
    virtual void Unk63() throw();
    virtual void Unk64() throw();
    virtual void Unk65() throw();
    virtual void Unk66() throw();
    ENUM_FORM_ID GetFormType() const throw() { return static_cast<ENUM_FORM_ID>(cFormType); }

    TESFileArray* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class MagicItem : public TESForm {
public:
    virtual MagicSystem::SpellType GetSpellType() const throw();
};
class SpellItem : public MagicItem {};


class BGSEquipSlot : public TESForm {
public:
    struct ParentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        BGSEquipSlot *operator[](unsigned int auiIndex) const throw() { return static_cast<BGSEquipSlot **>(data)[auiIndex]; }
    };
    ParentArray ParentSlotA;
    unsigned int uiFlags;
};

class BGSEquipType : public BaseFormComponent {
public:
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *apData) const throw();
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData) throw();
    BGSEquipSlot *pEquipSlot;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool TestBodyPartByIndex(BIPED_OBJECT aeIndex) const throw();
};

class TESObjectWEAPPrefix : public TESForm {
    char pad20[0xf0 - 0x20];
};
class TESObjectWEAP : public TESObjectWEAPPrefix, public BGSEquipType {};

class TESObjectARMOPrefix : public TESForm {
    char pad20[0x1e0 - 0x20];
};
class TESObjectARMO : public TESObjectARMOPrefix, public BGSBipedObjectForm {};

class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(const BGSObjectInstance &) throw();
    ~BGSObjectInstance() throw() {
        TBO_InstanceData *pdata = spInstanceData;
        if (pdata && _InterlockedDecrement(&pdata->uiRefCount) == 0)
            delete pdata;
    }
};

class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot *apSlot) const throw();
};

class TESObjectREFR {
public:
    char refrData[0x300];
};
extern BIPED_OBJECT TESObjectREFR_GetShieldObject(TESObjectREFR *self) throw();

class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot *GetMagicEquipSlot(MagicSystem::CastingSource aeSource) const throw();
    AIProcess *pCurrentProcess;
};

class ActorEquipManager {
protected:
    const BGSEquipSlot *GetDesiredEquipSlot(Actor *apEquipper, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x140e1cee0
const BGSEquipSlot *ActorEquipManager::GetDesiredEquipSlot(Actor *apEquipper, const BGSObjectInstance &arItem) {
    const BGSEquipSlot *pSlot = 0;
    switch (arItem.pObject->GetFormType()) {
    case WEAP:
        pSlot = static_cast<TESObjectWEAP *>(arItem.pObject)->GetEquipSlot(arItem.spInstanceData);
        break;
    case ARMO: {
        BIPED_OBJECT eshieldObj = TESObjectREFR_GetShieldObject(apEquipper);
        if (static_cast<TESObjectARMO *>(arItem.pObject)->TestBodyPartByIndex(eshieldObj))
            pSlot = BGSEquipType::GetEquipSlotForForm(arItem.pObject, arItem.spInstanceData);
        break;
    }
    case SPEL:
        if (static_cast<SpellItem *>(arItem.pObject)->GetSpellType() == MagicSystem::kPower ||
            static_cast<SpellItem *>(arItem.pObject)->GetSpellType() == MagicSystem::kLesserPower) {
            pSlot = apEquipper->GetMagicEquipSlot(MagicSystem::kOther);
            if (pSlot)
                break;
        }
    case SCRL:
        pSlot = BGSEquipType::GetEquipSlotForForm(arItem.pObject, 0);
        if (pSlot->ParentSlotA.size > 1 && !(pSlot->uiFlags & 1)) {
            const BGSEquipSlot *pitemSlot = pSlot;
            bool bEmpty = false;
            for (int i = pitemSlot->ParentSlotA.size - 1; i >= 0; --i) {
                pSlot = pitemSlot->ParentSlotA[i];
                bEmpty = !apEquipper->pCurrentProcess->GetEquippedItem(pSlot).pObject;
                if (bEmpty)
                    break;
            }
            if (!bEmpty || pSlot == pitemSlot)
                pSlot = pitemSlot->ParentSlotA[pitemSlot->ParentSlotA.size - 1];
        }
        break;
    }
    return pSlot;
}
}   // namespace ns_ActorEquipManager_GetDesiredEquipSlot

// @f4 0x140e1d070  game/ai/ActorEquipManager.cpp:672
namespace ns_ActorEquipManager_GetDesiredUnequipSlot {
uint64_t Actor_GetSelectedSpellPower(Actor*);
uint64_t AIProcess_ForEachEquippedItem_lambda_3891cba9(AIProcess*, uint64_t);
uint64_t Actor_GetMagicEquipSlot(Actor*, uint32_t);

uint64_t ActorEquipManager_GetDesiredUnequipSlot(uint64_t self, Actor* apEquipper, layout::BGSObjectInstance* arItem)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t pslot;
    pslot = 0;
    if (!(apEquipper == 0)) {
        const uint64_t value2 = reinterpret_cast<uint64_t>(apEquipper->pCurrentProcess);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = Actor_GetSelectedSpellPower(apEquipper);
            TESForm* value4 = arItem->pObject;
            if (!(callResult1 != reinterpret_cast<uint64_t>(value4))) {
                const uint64_t callResult2 = Actor_GetMagicEquipSlot(apEquipper, MagicSystem::OTHER);
                return callResult2;
            }
            AIProcess* value5 = apEquipper->pCurrentProcess;
            localState1.value2 = reinterpret_cast<uintptr_t>(&pslot);
            localState1.value1 = reinterpret_cast<uint64_t>(arItem);
            const uint64_t callResult2 = AIProcess_ForEachEquippedItem_lambda_3891cba9(value5, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value9 = pslot;
            return value9;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_ActorEquipManager_GetDesiredUnequipSlot

// @f4 0x140e1d100  game/ai/ActorEquipManager.cpp:151
namespace ns_ActorEquipManager_UseObject {

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};


class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

class BGSObjectInstance
{
public:
    TESForm*          pObject;        // +0x00
    TBO_InstanceData* spInstanceData; // +0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};



class ActorState
{
public:
    virtual ~ActorState();
    friend class ActorEquipManager;
    uint64_t unk08;

protected:
    bool DoGetMoveModeBits(uint16_t auiBits) const;
};

class AIProcess;
class Actor;

enum DEFAULT_OBJECT
{
    DO_ACTION_ACTIVATE = 0x2b
};

class AIProcess
{
public:
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeIdle, TESBoundObject* apObject, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint8_t    unk138[0x1c8];
    AIProcess* pCurrentProcess;  // +0x300
};

class PipboyManager
{
public:
    bool QPipboyActive() const;
    void PlayPipboyCloseAnim(bool abNoAnim);

    uint8_t  unk000[0x1a8];
    uint32_t eLoweringReason;              // +0x1a8
    uint8_t  unk1ac[0x4];
    TESForm* pItemAnimOnClose;          // +0x1b0
    uint8_t  unk1b8[0xe];
    bool     bPipboyOpening;              // +0x1c6
    bool     bPipboyClosing;              // +0x1c7
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
    static UIMessageQueue* GetSingleton();
};

namespace InterfaceStrings
{
    const BSFixedString& QFavoritesMenu();
}

class ActorEquipManager
{
public:
    bool UseObject(Actor* apActor, const BGSObjectInstanceT<TESBoundObject>& arObject, ObjectEquipParams&);
};

extern BGSKeyword*     PlayAnimOnActivateKeyword_pForm;
extern Actor*          TESObjectREFR_pPlayerRefr;
extern PipboyManager*  BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern TESForm*        StimpakObject_pForm;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return BSTSingletonSDMBase_pinstanceS_UIMessageQueue; }

// src: PC_PDB_2019 0x140e1d100
bool ActorEquipManager::UseObject(Actor* apActor, const BGSObjectInstanceT<TESBoundObject>& arObject, ObjectEquipParams&)
{
    bool preventItemUse = false;
    if (apActor && !apActor->DoGetMoveModeBits(0x400))
    {
        BGSKeywordForm* pkeywords = BGSKeywordForm::GetFormAsKeywordForm(arObject.pObject);
        if (pkeywords && PlayAnimOnActivateKeyword_pForm && pkeywords->HasKeyword(PlayAnimOnActivateKeyword_pForm, arObject.spInstanceData))
        {
            if (apActor == TESObjectREFR_pPlayerRefr &&
                (BSTSingletonSDMBase_pinstanceS_PipboyManager->QPipboyActive() || BSTSingletonSDMBase_pinstanceS_PipboyManager->bPipboyOpening || BSTSingletonSDMBase_pinstanceS_PipboyManager->bPipboyClosing || BSTSingletonSDMBase_pinstanceS_PipboyManager->eLoweringReason != 0))
            {
                BSTSingletonSDMBase_pinstanceS_PipboyManager->pItemAnimOnClose = arObject.pObject;
                preventItemUse = StimpakObject_pForm != arObject.pObject;
            }
            else
            {
                AIProcess* pProcess = apActor->pCurrentProcess;
                if (pProcess)
                    preventItemUse = pProcess->FindSpecialIdletoPlay(*apActor, DO_ACTION_ACTIVATE, (TESBoundObject*)arObject.pObject, 0);
            }

            if (preventItemUse && apActor == TESObjectREFR_pPlayerRefr)
            {
                BSTSingletonSDMBase_pinstanceS_PipboyManager->PlayPipboyCloseAnim(false);
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFavoritesMenu(), UI_MESSAGE_HIDE);
            }
        }
    }
    return preventItemUse;
}
}   // namespace ns_ActorEquipManager_UseObject

// @f4 0x140e1d250  game/ai/ActorEquipManager.cpp:928
namespace ns_ActorEquipManager_RestoreLastOneHandItem {
unsigned char TESObjectREFR_WearingObject(__int64, __int64, int);
int TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
int TESObjectREFR_GetInventoryItemStack(__int64, __int64);
int Actor_GetMagicCastingSource_BGSEquipSlot(__int64, __int64);
void ActorEquipManager_EquipObject(__int64, __int64, __int64, int, int, __int64, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void ActorEquipManager_EquipSpell_MagicSystem(__int64, __int64, __int64, int);

void ActorEquipManager_RestoreLastOneHandItem(__int64 self, Actor* apEquipper, layout::BGSObjectInstance* arLastHandItem, __int64 apSlot)
{
    struct { __int64 q[1]; } lframe;
    Actor* v1006;
    TESForm* v1007;
    __int64 v1008;
    layout::BGSObjectInstance* v1009;
    __int64 v1010;
    __int64 v1011;
    Actor* v1012;
    unsigned int esource;
    TESForm* v1026;
    Actor* v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1043;
    Actor* v1044;
    unsigned char bequipped;
    TESForm* v1058;
    Actor* v1059;
    unsigned int v1060;
    int iitemCount;
    layout::BGSObjectInstance* v1074;
    Actor* v1075;
    unsigned int uistack;
    unsigned int v1089;
    layout::BGSObjectInstance* v1090;
    unsigned int v1091;
    Actor* v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v_w_rsp;
    if ((__int64)(apEquipper) != (__int64)0) {
        v1006 = apEquipper;
        v1007 = arLastHandItem->pObject;
        v1008 = (__int64)((__int64)(apSlot));
        v1009 = arLastHandItem;
        v1010 = (__int64)((__int64)(self));
        if (v1007 != (__int64)0) {
            if ((__int64)(apSlot) != (__int64)0) {
                if ((unsigned char)v1007->cFormType == (unsigned char)25) {
                    v1011 = (__int64)((__int64)(apSlot));
                    v1012 = v1006;
                    esource = (int)Actor_GetMagicCastingSource_BGSEquipSlot((__int64)(v1012), (__int64)(v1011));
                    v1026 = v1009->pObject;
                    v1027 = v1006;
                    v1028 = (unsigned int)(esource);
                    v1029 = (__int64)(v1010);
                    ActorEquipManager_EquipSpell_MagicSystem((__int64)(v1029), (__int64)(v1027), (__int64)(v1026), (int)((int)(v1028)));
                    goto LCopy;
                }
                if ((__int64)v1006->pInventoryList != (__int64)0) {
                    v1043 = (unsigned int)((unsigned int)0);
                    v1044 = v1006;
                    bequipped = (unsigned char)TESObjectREFR_WearingObject((__int64)(v1044), (__int64)(v1007), (int)((int)(v1043)));
                    v1058 = v1009->pObject;
                    v1059 = v1006;
                    v1060 = (unsigned int)(bequipped);
                    iitemCount = TESObjectREFR_GetInventoryObjectCount((__int64)(v1059), (__int64)(v1058));
                    if ((int)(iitemCount) > (int)0) {
                        if ((unsigned char)(v1060) != (unsigned char)0) {
                            if ((int)(iitemCount) <= (int)1) goto LocalL;
                        }
                        v1074 = v1009;
                        v1075 = v1006;
                        uistack = (int)TESObjectREFR_GetInventoryItemStack((__int64)(v1075), (__int64)(v1074));
                        v1089 = (unsigned int)((unsigned int)0);
                        v1090 = v1009;
                        v1091 = (unsigned int)((uistack == (unsigned int)(-1)) ? v1089 : uistack);
                        v1092 = v1006;
                        v1093 = (__int64)(v1010);
                        v1094 = (unsigned int)(v1091);
                        ActorEquipManager_EquipObject((__int64)(v1093), (__int64)(v1092), (__int64)(v1090), (int)((int)(v1094)), (int)((int)1), (__int64)(v1008), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)1), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)(v1089)));
                    }
                    LocalL:;
                }
            }
        }
        LCopy:;
        v1109 = (__int64)((__int64)&lframe);
        v1110 = (__int64)(*(__int64*)((char*)(v1109) + 24));
        v1111 = (__int64)(*(__int64*)((char*)(v1109) + 32));
        v1112 = (__int64)(*(__int64*)((char*)(v1109) + 40));
        v_w_rsp = (__int64)(v1109);
    }
    return;
}
}   // namespace ns_ActorEquipManager_RestoreLastOneHandItem

// @f4 0x140e1d370  game/ai/AIProcess.h:1380
namespace ns_ActorEquipManager_lambda_78001456_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorEquipManager_lambda_78001456_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_78001456_operator_call

// @f4 0x140e1d3a0  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorEquipManager_lambda_3de4ed3c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140e1d410  game/ai/ActorEquipManager.cpp:239
namespace ns_ActorEquipManager_lambda_cc268e97_operator_call {
struct lambda_cc268e97 { const layout::BGSObjectInstance* arObject; Actor** apActor; bool* abLocked; };   // the members used here

typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint64_t);

uint64_t ActorEquipManager_lambda_cc268e97_operator_call(lambda_cc268e97* self,BGSInventoryItem* arInventoryItem)

{
  char uint;

  if (reinterpret_cast<int64_t>(arInventoryItem->pObject) == reinterpret_cast<int64_t>(self->arObject->pObject)) {
    uint = (char)(BGSInventoryItem_IsEquipped_uint((uint64_t)(arInventoryItem),(uint64_t)(0)));
    if (uint != '\0') {
      (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)self->apActor + 0x390)))((uint64_t)(*(int64_t **)self->apActor), (uint64_t)(self->arObject->pObject), (uint64_t)(*(uint8_t *)self->abLocked));
      return BSContainer::Stop;
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_cc268e97_operator_call

// @f4 0x140e1d480  game/ai/ActorEquipManager.cpp:387
namespace ns_ActorEquipManager_lambda_bcb6ee27_operator_call {
struct ActorEquipManager_lambda_bcb6ee27_operator_call_A;
struct EquippedItem
{
    uint8_t unk00[0x10];
    void*   pEquipSlot; // 0x10
};
bool TESObjectREFR_CanUnequipObject(ActorEquipManager_lambda_bcb6ee27_operator_call_A* a, EquippedItem* item, void* value);

// Reasoned: predicate; whether the item (with its value at 0x10) matches.
int32_t ActorEquipManager_lambda_bcb6ee27_operator_call(ActorEquipManager_lambda_bcb6ee27_operator_call_A*** a, EquippedItem* arEquippedItem)
{
    return TESObjectREFR_CanUnequipObject(**a, arEquippedItem, arEquippedItem->pEquipSlot) != 0;
}
}   // namespace ns_ActorEquipManager_lambda_bcb6ee27_operator_call

// @f4 0x140e1d4d0  game/ai/ActorEquipManager.cpp:417
namespace ns_ActorEquipManager_lambda_3a54c598_operator_call {
// addr: 0x140e1d4d0
// src: public symbols PC_PDB_2019 0x140e1d4d0 (lambda operator() taking arEquippedItem)

struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;  // 0x1a
};

struct BGSObjectInstance
{
    TESForm* pObject;  // 0x00
    TBO_InstanceData* spInstanceData;         // 0x08
};

struct EquippedItem
{
    BGSObjectInstance Item;  // 0x00
    const BGSEquipSlot* pEquipSlot;             // 0x10
};

struct Closure
{
    void* __this;   // 0x00
    void** apActor;         // 0x08
    bool* abQueueEquip;   // 0x10
};

enum ForEachResult
{
    Stop = 0,
    Continue = 1
};

// ActorEquipManager::UnequipSpell
extern void ActorEquipManager_UnequipSpell_BGSEquipSlot(void* equipManager, void* actor, void* spell, const void* slot);
// ActorEquipManager::UnequipObject
extern bool ActorEquipManager_UnequipObject(void* equipManager, void* actor, const BGSObjectInstance& object, uint32_t number, const void* slot, uint32_t stackID, bool queueUnequip, bool forceUnequip, bool playSounds, bool applyNow, const void* slotBeingReplaced);

ForEachResult ActorEquipManager_lambda_3a54c598_operator_call(const Closure* closure, const EquippedItem& arEquippedItem)
{
    bool queueUnequip = *closure->abQueueEquip;
    void* actor = *closure->apActor;
    void* equipManager = closure->__this;
    if (actor) {
        if (arEquippedItem.Item.pObject->cFormType == 0x19) {
            ActorEquipManager_UnequipSpell_BGSEquipSlot(equipManager, actor, arEquippedItem.Item.pObject, arEquippedItem.pEquipSlot);
        } else {
            ActorEquipManager_UnequipObject(equipManager, actor, arEquippedItem.Item, 0xffffffff, arEquippedItem.pEquipSlot, 0xffffffff, queueUnequip, true, false, false, 0);
        }
    }
    return Continue;
}
}   // namespace ns_ActorEquipManager_lambda_3a54c598_operator_call

// @f4 0x140e1d580  game/ai/ActorEquipManager.cpp:482
namespace ns_ActorEquipManager_lambda_33b29fcc_operator_call {
// The object holding the pointer-to-pointer and the counter pointer.  src: reasoned name
struct Object
{
    void** spdesiredStack;   // +0x00
    int*   newStackID;   // +0x08
};

// Tests the argument against the stored pointer.  src: reasoned name
extern "C" bool BGSInventoryItem_Stack_operator_eq(void* arg2, void* p);

// Returns the negated result and counts failures.  src: reasoned name
int ActorEquipManager_lambda_33b29fcc_operator_call(Object* self, void* arStack)
{
    void* p = *self->spdesiredStack;
    bool foundStack = BGSInventoryItem_Stack_operator_eq(arStack, p);
    if (!foundStack)
        ++*self->newStackID;
    return !foundStack;
}
}   // namespace ns_ActorEquipManager_lambda_33b29fcc_operator_call

// @f4 0x140e1d5f0  game/ai/ActorEquipManager.cpp:539
namespace ns_ActorEquipManager_lambda_919b325d_operator_call {
struct Object;
struct Type1_20;
struct Type2_28;
struct Type3_18;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	unsigned __int64 u10;
	Type3_18* p18;
	Type1_20* p20;
	Type2_28* p28;
};

struct Type1_20
{
	unsigned __int64 u0;
};

struct Type2_28
{
	unsigned char u0;
};

struct Type3_18
{
	unsigned int u0;
};

struct Type4_8
{
	unsigned __int64 u0;
};

unsigned __int64 BGSEquipSlot_GetBaseSlot(unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int ActorEquipManager_lambda_919b325d_operator_call(Object* apThis)
{
	Type2_28* p282 = apThis->p28;
	unsigned __int64 r0 = BGSEquipSlot_GetBaseSlot(apThis->p20->u0);
	ActorEquipManager_UnequipObject(apThis->u0, apThis->p8->u0, apThis->u10, apThis->p18->u0, r0, 0xffffffff, (unsigned char)p282->u0, 0, 1, 0, 0);
	return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_919b325d_operator_call

// @f4 0x140e1d6d0  game/ai/ActorEquipManager.cpp:1040
namespace ns_ActorEquipManager_DoEquip {
struct ObjectEquipParams;
struct BGSObjectInstanceT_TESBoundObject;
struct Type2_0;
struct Local10;
class TBO_InstanceData;

struct ObjectEquipParams
{
	char pad00[0x8];
	unsigned __int64 pEquipSlot;
	char pad10[0x8];
	unsigned char bQueueEquip;
};

struct BGSObjectInstanceT_TESBoundObject
{
	Type2_0* pObject;
	TBO_InstanceData* spInstanceData;
};

struct Type2_0
{
	char pad00[0x1a];
	unsigned char cFormType;
};

struct Local10
{
	char pad00[0x8];
};

class TBO_InstanceData
{

public:
	virtual ~TBO_InstanceData();
	volatile long uiRefCount;
};

void Actor_QueueEquipObject(unsigned __int64, Type2_0*, ObjectEquipParams*);
void Actor_EquipObject(unsigned __int64, BGSObjectInstanceT_TESBoundObject*, ObjectEquipParams*);
unsigned int Actor_GetMagicCastingSource_BGSEquipSlot(unsigned __int64, unsigned __int64);
void Actor_SetSelectedSpell(unsigned __int64, unsigned int, Type2_0*);
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
void SendUIMessage_SendInventoryUpdateMessage(unsigned __int64, Type2_0*);

void ActorEquipManager_DoEquip(void*, unsigned __int64 auiArg1, BGSObjectInstanceT_TESBoundObject* aObject, ObjectEquipParams* arParams)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	if (arParams->bQueueEquip)
	{
	Actor_QueueEquipObject(auiArg1, aObject->pObject, arParams);
	}
	else
	{
	Actor_EquipObject(auiArg1, aObject, arParams);
	}
	if (aObject->pObject->cFormType == 0x1a)
	{
	unsigned __int64 v0 = arParams->pEquipSlot;
	if (v0)
	{
	unsigned int esource = Actor_GetMagicCastingSource_BGSEquipSlot(auiArg1, v0);
	Actor_SetSelectedSpell(auiArg1, (unsigned int)esource, aObject->pObject);
	}
	}
	Type2_0* v1 = aObject->pObject;
	unsigned __int64 handle = TESObjectREFR_GetHandle(auiArg1, &kLocal10);
	SendUIMessage_SendInventoryUpdateMessage(handle, v1);
	}
	TBO_InstanceData* v2 = aObject->spInstanceData;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->uiRefCount))
	{
	delete v2;
	}
	}
}
}   // namespace ns_ActorEquipManager_DoEquip

// @f4 0x140e1d850  game/ai/ActorEquipManager.cpp:1092
namespace ns_ActorEquipManager_DoEquip_SpellItem_MagicEquipParams {
uint64_t Actor_GetMagicCastingSource_BGSEquipSlot(uint64_t, uint64_t);
uint64_t Actor_SetSelectedSpell(uint64_t, uint32_t, uint64_t);
uint64_t UIUtils_PlayMenuSound_char(uint64_t);

extern uint64_t TESObjectREFR_pPlayerRefr;

void ActorEquipManager_DoEquip_SpellItem_MagicEquipParams(uint64_t self, uint64_t apEquipper, uint64_t apSpell, MagicEquipParams* arParams)
{
    if (!(apEquipper == 0)) {
        if (!(apSpell == 0)) {
            const BGSEquipSlot* value261 = arParams->pEquipSlot;
            if (!(value261 == 0)) {
                const uint64_t callResult371 = Actor_GetMagicCastingSource_BGSEquipSlot(apEquipper, reinterpret_cast<uint64_t>(value261));
                Actor_SetSelectedSpell(apEquipper, static_cast<uint32_t>(callResult371), apSpell);
                const uint64_t value551 = TESObjectREFR_pPlayerRefr;
                if (!(apEquipper != value551)) {
                    UIUtils_PlayMenuSound_char(reinterpret_cast<uintptr_t>("UIMagicSelect"));
                }
            }
        }
    }
}
}   // namespace ns_ActorEquipManager_DoEquip_SpellItem_MagicEquipParams

// @f4 0x140e1d8b0  game/ai/ActorEquipManager.cpp:1108
namespace ns_ActorEquipManager_DoUnequip_SpellItem_MagicEquipParams {
// src: reasoned name (from what it does and the "UIMagicUnselect" string). Unequips a magic item from an actor and,
// for the player outside the TLS-guarded case, plays the "UIMagicUnselect" sound.

struct Actor;
struct MagicItem;

extern Actor* TESObjectREFR_pPlayerRefr;                      // the player
extern __declspec(thread) void* pSlotCurrentlyBeingReplaced;

uint32_t Actor_GetMagicCastingSource_BGSEquipSlot(Actor* actor, MagicItem* item);
void Actor_SetSelectedSpell(Actor* actor, uint32_t slot, bool flag);
void UIUtils_PlayMenuSound_char(const char* soundName);

void UnequipMagicItemCallback(void* context, Actor* apEquipper, void* unused, MagicItem** arParams)
{
    if (apEquipper && *arParams) {
        Actor_SetSelectedSpell(apEquipper, Actor_GetMagicCastingSource_BGSEquipSlot(apEquipper, *arParams), false);
        if (!pSlotCurrentlyBeingReplaced && apEquipper == TESObjectREFR_pPlayerRefr)
            UIUtils_PlayMenuSound_char("UIMagicUnselect");
    }
}
}   // namespace ns_ActorEquipManager_DoUnequip_SpellItem_MagicEquipParams

// @f4 0x140e1d930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorEquipManager_lambda_6bb8fcea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_6bb8fcea_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_6bb8fcea_operator_call

// @f4 0x140e1d9b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_657411ee_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* appObject)
{
	if (appObject->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, appObject->pEntry, *apValue);
	return false;
}

// @f4 0x140e1da30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorEquipManager_lambda_84eab142_operator_call {
struct Item;

// Manager singleton with an item registry at 0x200.
struct ItemManager
{
    uint8_t header[0x200];
    uint8_t registry[0x8];  // 0x200
};

extern ItemManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* registry, Item* item, uint32_t id);

// Visitor: registers each present item under the visitor's id; never stops the walk.
bool ActorEquipManager_lambda_84eab142_operator_call(const uint32_t* id, Item* const* aHandle)
{
    Item* item = *aHandle;
    if (item)
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->registry, item, *id);
    return false;
}
}   // namespace ns_ActorEquipManager_lambda_84eab142_operator_call

// @f4 0x140e1dab0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorEquipManager_lambda_3d32b4e4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_3d32b4e4_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_NiTexture* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_3d32b4e4_operator_call

// @f4 0x140e1db30  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorEquipManager_lambda_4ef7885c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_4ef7885c_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSShaderData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_4ef7885c_operator_call

// @f4 0x140e1dbe0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_0d679f4f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorEquipManager_lambda_0d679f4f_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_0d679f4f_operator_call

// @f4 0x140e1dc00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorEquipManager_lambda_0d679f4f_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e1dc50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_3fd66d13_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_3fd66d13_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorEquipManager_lambda_3fd66d13_operator_call

// @f4 0x140e1dca0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_3fd66d13_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_3fd66d13_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_ActorEquipManager_lambda_3fd66d13_helper_func_cdecl

// @f4 0x140e1dd40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_90722ac7_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_90722ac7_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_ActorEquipManager_lambda_90722ac7_operator_call

// @f4 0x140e1dd90  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_90722ac7_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x140e1ddf0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_b258a645_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ActorEquipManager_lambda_b258a645_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_b258a645_operator_call

// @f4 0x140e1de10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_b258a645_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorEquipManager_lambda_b258a645_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, aHandle);
	return true;
}
}   // namespace ns_ActorEquipManager_lambda_b258a645_helper_func_cdecl

// @f4 0x140e1de40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorEquipManager_lambda_2c431e29_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool ActorEquipManager_lambda_2c431e29_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, aHandle);
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_2c431e29_operator_call

// @f4 0x140e1de60  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorEquipManager_lambda_2c431e29_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, apArg);
	return true;
}

// @f4 0x140e1deb0  game/ai/AIProcess.h:1441
namespace ns_ActorEquipManager_lambda_b97f6098_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ActorEquipManager_lambda_b97f6098_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_b97f6098_operator_call

// @f4 0x140e1def0  game/ai/AIProcess.h:1453
namespace ns_ActorEquipManager_lambda_c0685737_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorEquipManager_lambda_c0685737_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_c0685737_operator_call

// @f4 0x140e1df80  game/ai/ActorEquipManager.cpp:713
namespace ns_ActorEquipManager_lambda_0dd7b510_operator_call {
struct Owner;
bool Actor_IsCrippled(Owner* owner, void* package);
bool ActorUtils_InCanUseForCombatFurniture(Owner* owner);

struct BGSEquipSlot {
    uint8_t unk00[0x40];
    void* pConditionActorValue;
};

struct PackageCheckFunctor {
    uint32_t ActorEquipManager_lambda_0dd7b510_operator_call(BGSEquipSlot* item);

    bool* bcrippled;
    Owner** apEquipper;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::ActorEquipManager_lambda_0dd7b510_operator_call(BGSEquipSlot* apEquipSlot) {
    void* package = apEquipSlot->pConditionActorValue;
    *bcrippled = package && Actor_IsCrippled(*apEquipper, package) && !ActorUtils_InCanUseForCombatFurniture(*apEquipper);
    return *bcrippled == false;
}
}   // namespace ns_ActorEquipManager_lambda_0dd7b510_operator_call

// @f4 0x140e1e000  game/ai/ActorEquipManager.cpp:733
namespace ns_ActorEquipManager_lambda_7324d07e_operator_call {
struct ConditionTarget;

// Visitor result.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Item visited by the functor; its parameter is at 0x10.
struct EquippedItem
{
    uint8_t pad00[0x10];
    void* pEquipSlot;  // 0x10
};

bool TESObjectREFR_CanUnequipObject(ConditionTarget* target, EquippedItem* item, void* parameter);

// Visitor that keeps checking items against a target while all checks pass.
struct AllItemsPassFunctor
{
    bool* ballowEquip;
    ConditionTarget** apEquipper;  // 0x08

    VisitResult ActorEquipManager_lambda_7324d07e_operator_call(EquippedItem* item);
};

// Checks one item; keeps visiting while every item so far has passed.
VisitResult AllItemsPassFunctor::ActorEquipManager_lambda_7324d07e_operator_call(EquippedItem* arEquippedItem)
{
    *ballowEquip = *ballowEquip && TESObjectREFR_CanUnequipObject(*apEquipper, arEquippedItem, arEquippedItem->pEquipSlot);
    return *ballowEquip ? kContinue : kStop;
}
}   // namespace ns_ActorEquipManager_lambda_7324d07e_operator_call

// @f4 0x140e1e060  game/ai/ActorEquipManager.cpp:789
namespace ns_ActorEquipManager_lambda_1b1d7206_operator_call {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*);

int ActorEquipManager_lambda_1b1d7206_operator_call()
{
    PlayerCharacter_AddLastOneHandItem(pPlayer);
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_1b1d7206_operator_call

// @f4 0x140e1e080  game/ai/ActorEquipManager.cpp:789
namespace ns_ActorEquipManager_lambda_1b1d7206_helper_func_cdecl {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*, void*);

int ActorEquipManager_lambda_1b1d7206_helper_func_cdecl(void* arEquippedItem)
{
    PlayerCharacter_AddLastOneHandItem(pPlayer, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_1b1d7206_helper_func_cdecl

// @f4 0x140e1e0e0  shared/tesforms/world/TESObjectREFR.h:1042
namespace ns_ActorEquipManager_lambda_49ed00ed_operator_call {
// addr: 0x140e1e0e0
// src: public symbols, PC_PDB_2019 0x140e1e0e0 (lambda call operator, param apContObj)

struct BGSInventoryItem_Stack {
    uint8_t unk00[0x20];
    uint32_t uiCount;
};

struct BGSInventoryItem {
    void* pObject;
    BGSInventoryItem_Stack* spStackData;
};

struct ContainerObject {
    uint32_t i_count;
    void* pObj;
};

struct Actor {
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void Unk70();
    virtual void Unk71();
    virtual void SetEquipStateLocked(void* apObject, bool abFlag);
};


bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

struct Captures {
    void** arObject;
    Actor** apActor;
    bool* abLocked;

    uint32_t operator()(BGSInventoryItem* apItem) const
    {
        uint32_t uiResult = 1;
        if (apItem->pObject == *arObject && HasIndexedStackActivity(apItem, 0))
        {
            (*apActor)->SetEquipStateLocked(*arObject, *abLocked);
            uiResult = 0;
        }
        return uiResult;
    }
};

struct Lambda {
    BGSInventoryItem* ritem;
    Captures* arFunctor;

    uint32_t ActorEquipManager_lambda_49ed00ed_operator_call(ContainerObject* apContObj) const;
};

uint32_t Lambda::ActorEquipManager_lambda_49ed00ed_operator_call(ContainerObject* apContObj) const
{
    uint32_t uiResult = 1;
    if (apContObj)
    {
        BGSInventoryItem* pItem = ritem;
        uint32_t uiCount = apContObj->i_count;
        pItem->pObject = apContObj->pObj;
        if (pItem->spStackData)
            pItem->spStackData->uiCount = uiCount < 1 ? 1 : uiCount;
        uiResult = (*arFunctor)(ritem);
    }
    return uiResult;
}
}   // namespace ns_ActorEquipManager_lambda_49ed00ed_operator_call

// @f4 0x140e1e190  game/ai/ActorEquipManager.cpp:713
namespace ns_ActorEquipManager_lambda_5a997000_operator_call {
struct Owner;
bool Actor_IsCrippled(Owner* owner, void* package);
bool ActorUtils_InCanUseForCombatFurniture(Owner* owner);

struct BGSEquipSlot {
    uint8_t unk00[0x40];
    void* pConditionActorValue;
};

struct PackageCheckFunctor {
    uint32_t ActorEquipManager_lambda_5a997000_operator_call(BGSEquipSlot* item);

    bool* bcrippled;
    Owner** apEquipper;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::ActorEquipManager_lambda_5a997000_operator_call(BGSEquipSlot* apEquipSlot) {
    void* package = apEquipSlot->pConditionActorValue;
    *bcrippled = package && Actor_IsCrippled(*apEquipper, package) && !ActorUtils_InCanUseForCombatFurniture(*apEquipper);
    return *bcrippled == false;
}
}   // namespace ns_ActorEquipManager_lambda_5a997000_operator_call

// @f4 0x140e1e210  game/ai/ActorEquipManager.cpp:733
namespace ns_ActorEquipManager_lambda_910ab8cb_operator_call {
struct Target
{
    void* data;
};

struct EquippedItem
{
    char pad00[0x10];
    void* pEquipSlot;          // 0x10
};

bool TESObjectREFR_CanUnequipObject(Target* target, EquippedItem* event, void* key);

// Lambda closure: captures an accumulated flag and the target by reference.
struct Closure
{
    bool* ballowEquip;
    Target** apEquipper;
    int ActorEquipManager_lambda_910ab8cb_operator_call(EquippedItem* event);
};
int Closure::ActorEquipManager_lambda_910ab8cb_operator_call(EquippedItem* arEquippedItem)
{
    *ballowEquip = *ballowEquip && TESObjectREFR_CanUnequipObject(*apEquipper, arEquippedItem, arEquippedItem->pEquipSlot);
    return *ballowEquip != 0;
}
}   // namespace ns_ActorEquipManager_lambda_910ab8cb_operator_call

// @f4 0x140e1e270  game/ai/ActorEquipManager.cpp:789
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*);

int ActorEquipManager_lambda_59e4fc32_operator_call()
{
    PlayerCharacter_AddLastOneHandItem(pPlayer);
    return 1;
}

// @f4 0x140e1e290  game/ai/ActorEquipManager.cpp:789
namespace ns_ActorEquipManager_lambda_59e4fc32_helper_func_cdecl {
class PlayerCharacter;
extern PlayerCharacter* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*, void*);

int ActorEquipManager_lambda_59e4fc32_helper_func_cdecl(void* arEquippedItem)
{
    PlayerCharacter_AddLastOneHandItem(pPlayer, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_59e4fc32_helper_func_cdecl

// @f4 0x140e1e2e0  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_ActorEquipManager_lambda_66e60d31_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int UnequipFormTypeFunctor_operator_call(void*, void*);
int ActorEquipManager_lambda_66e60d31_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return UnequipFormTypeFunctor_operator_call(*self, arItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ActorEquipManager_lambda_66e60d31_operator_call

// @f4 0x140e1e350  game/ai/AIProcess.h:1441
namespace ns_ActorEquipManager_lambda_9d242117_operator_call {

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

uint32_t ActorEquipManager_lambda_9d242117_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ActorEquipManager_lambda_9d242117_operator_call

// @f4 0x140e1f180  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0ca8c5cb {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0ca8c5cb(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0ca8c5cb

// @f4 0x140e1f200  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1b1d7206 {

class PlayerCharacter
{
public:
    void AddLastOneHandItem(const EquippedItem& item);
};
extern PlayerCharacter* pPlayer;

struct BSTArray_EquippedItem_BSScrapArrayAllocator
{
    void* pScrapHeap;
    EquippedItem* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad;
    uint32_t iSize;

    EquippedItem* begin() { return iSize == 0 ? 0 : pBuffer; }
    EquippedItem* end() { return iSize == 0 ? 0 : pBuffer + iSize; }
};

struct ForEachFunctor {};

// src: PC_PDB_2019 0x140e1f200
int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1b1d7206(BSTArray_EquippedItem_BSScrapArrayAllocator* arr, const ForEachFunctor& functor)
{
    EquippedItem* it = arr->begin();
    EquippedItem* last = arr->end();
    for (; it != last; ++it)
        pPlayer->AddLastOneHandItem(*it);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1b1d7206

// @f4 0x140e1f260  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9 {
// addr: 0x140e1f260
// src: reasoned from PC_PDB_2019 0x140e1f260


enum ForEachResult {
    Stop = 0,
    Continue = 1
};

struct BGSObjectInstance {
    bool operator==(const BGSObjectInstance& arRhs) const {
        return pObject == arRhs.pObject && spInstanceData == arRhs.spInstanceData;
    }

    TESForm* pObject;                   // +0x00
    TBO_InstanceData* spInstanceData;    // +0x08
};

struct EquippedItem {
    BGSObjectInstance Item;             // +0x00
    const BGSEquipSlot* pEquipSlot;     // +0x10
    char rest[0x10];                              // +0x18
};

// Records the equip slot of the entry holding the wanted item. An entry also
// counts when the wanted item carries no instance data and the base object agrees.
struct SlotFinder {
    ForEachResult operator()(EquippedItem& arEntry) const {
        if (rWanted == arEntry.Item)
            rpSlot = arEntry.pEquipSlot;
        else if (!rWanted.spInstanceData && arEntry.Item.pObject == rWanted.pObject)
            rpSlot = arEntry.pEquipSlot;
        return Continue;
    }

    const BGSObjectInstance& rWanted;   // +0x00
    const BGSEquipSlot*& rpSlot;        // +0x08
};

class LocalBSTArray {
public:
    // ForEach
    ForEachResult BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(SlotFinder& arFunctor);

private:
    EquippedItem* pData;                // +0x00
    unsigned int uiCapacity;                      // +0x08
    unsigned int uiPad;                           // +0x0c
    unsigned int uiSize;                          // +0x10
};

ForEachResult LocalBSTArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(SlotFinder& functor)
{
    EquippedItem* pIter;
    EquippedItem* pEnd;
    if (uiSize == 0) pIter = 0; else pIter = pData;
    if (uiSize == 0) pEnd = 0; else pEnd = pData + uiSize;
    for (; pIter != pEnd; ++pIter)
        functor(*pIter);
    return Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9

// @f4 0x140e1f2d0  bscore/BSTArray.h:712
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598 {

struct EquippedItem
{
    void* Item_pObject;
    uint8_t pad8[0x8];
    void* pEquipSlot;
    uint8_t pad18[0x8];
    uint64_t pad;
};

struct Functor
{
    void* __this;
    void** apActor;
    bool* abQueueEquip;
};

struct BSTArray_EquippedItem_BSScrapArrayAllocator
{
    void* pScrapHeap;
    EquippedItem* pBuffer;
    uint32_t uiAllocSize;
    uint8_t pad14[0x4];
    uint32_t iSize;

    EquippedItem* begin() const
    {
        return !iSize ? 0 : pBuffer;
    }

    EquippedItem* end() const
    {
        if (!iSize)
            return 0;
        return pBuffer + iSize;
    }

    int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(const Functor& functor) const;
};

extern "C" void ActorEquipManager_UnequipSpell_BGSEquipSlot(void* actor, void* spell, void* object, const void* slot);
extern "C" bool ActorEquipManager_UnequipObject(void* actor, void* spell, const BGSObjectInstance& item, uint32_t arg4, const void* slot, uint32_t arg6, bool flag, bool arg8, bool arg9, bool arg10, const void* arg11);

int BSTArray_EquippedItem_BSScrapArrayAllocator::BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(const Functor& functor) const
{
    EquippedItem* it = this->begin();
    EquippedItem* end = this->end();
    for (; it != end; ++it)
    {
        bool* flagSlot = functor.abQueueEquip;
        void* actor = functor.__this;
        bool flag = *flagSlot;
        void* spell = *functor.apActor;
        if (spell != 0)
        {
            void* object = it->Item_pObject;
            if (*(uint8_t*)((uint8_t*)object + 0x1a) == 0x19)
            {
                ActorEquipManager_UnequipSpell_BGSEquipSlot(actor, spell, object, it->pEquipSlot);
            }
            else
            {
                void* slot = it->pEquipSlot;
                ActorEquipManager_UnequipObject(actor, spell, *(BGSObjectInstance*)it, 0xffffffff, slot, 0xffffffff, flag, true, false, false, 0);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598

// @f4 0x140e1f3a0  bscore/BSTArray.h:712
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_55d3c39f(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x140e1f420  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_59e4fc32 {
struct Item
{
    uint8_t data[0x28];
};

struct ItemList
{
    uint64_t pad0;
    Item* items;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Item* begin() { return size == 0 ? 0 : items; }
    Item* end() { return size == 0 ? 0 : items + size; }
};

struct Manager;
extern Manager* pPlayer;

void PlayerCharacter_AddLastOneHandItem(Manager* mgr, Item* item);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_59e4fc32(ItemList* list)
{
    Item* it = list->begin();
    Item* last = list->end();
    for (; it != last; ++it)
        PlayerCharacter_AddLastOneHandItem(pPlayer, it);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_59e4fc32

// @f4 0x140e1f480  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_6453dabd {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_6453dabd(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_6453dabd

// @f4 0x140e1f500  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31 {
struct Element {
    uint64_t pObject;
    uint64_t spStackData;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int UnequipFormTypeFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return UnequipFormTypeFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31

// @f4 0x140e1f590  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_66e60d31 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock RWLock;  // 78

    void BGSInventoryList_ForEach_lambda_66e60d31(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_66e60d31(void* arFunctor)
{
    ReadLockGuard guard(&RWLock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_66e60d31

// @f4 0x140e1f5e0  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_7324d07e {
struct BSTArray_EquippedItem_BSScrapArrayAllocator;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct BSTArray_EquippedItem_BSScrapArrayAllocator
{
    uint8_t pad0[0x8];
    void* pBuffer;
    uint8_t pad10[0x8];
    int iSize;
};

struct Object2
{
    Object3* ballowEquip;
    Object5* apEquipper;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object5
{
    void* m0;
};

extern "C" unsigned char TESObjectREFR_CanUnequipObject(void*, void*, void*);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_7324d07e(BSTArray_EquippedItem_BSScrapArrayAllocator* apArg1, Object2* functor)
{
    void* value;
    if (apArg1->iSize == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->pBuffer;
    }
    void* value3;
    if (apArg1->iSize == 0)
    {
        value3 = 0;
    }
    else
    {
        value3 = (uint8_t*)apArg1->pBuffer + (((unsigned __int64)(unsigned int)apArg1->iSize) * 5) * 8;
    }
    int result = 1;
    if (value != value3)
    {
        Object4* cur = (Object4*)value;
        do
        {
            int value5;
            if (functor->ballowEquip->m0 != 0 && (TESObjectREFR_CanUnequipObject(functor->apEquipper->m0, cur, cur->m10)) != 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            functor->ballowEquip->m0 = (unsigned char)value5;
            result = (functor->ballowEquip->m0 != 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object4*)((uint8_t*)cur + 0x28);
        } while (((void*)(cur)) != value3);
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_7324d07e

// @f4 0x140e1f690  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_910ab8cb {
struct Element
{
    char pad00[0x10];
    void* value;                // 0x10
    char pad18[0x10];
};

bool TESObjectREFR_CanUnequipObject(void* context, Element* element, void* value);

struct AllVisitor
{
    bool* result;               // 0x00
    void** context;             // 0x08

    int operator()(Element& element)
    {
        *result = *result && TESObjectREFR_CanUnequipObject(*context, &element, element.value);
        return *result ? 1 : 0;
    }
};

struct ElementArray
{
    char pad00[0x8];
    Element* data;    // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_910ab8cb(AllVisitor& visit);
};

// ForEach for the all-of visitor (the result flag stays true while TESObjectREFR_CanUnequipObject accepts every element):
// stops at the first visitor result other than 1 and returns it.
int ElementArray::BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_910ab8cb(AllVisitor& functor)
{
    Element* it = begin();
    Element* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = functor(*it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_910ab8cb

// @f4 0x140e1f740  bscore/BSTArray.h:700
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_bcb6ee27 {
// src: PC_PDB_2019 0x140e1f740
struct EquippedItem { char Item[0x10]; const void* pEquipSlot; char pad[0x10]; };
struct BSTArray_EquippedItem_BSScrapArrayAllocator { void* pad; EquippedItem* pBuffer; char pad2[8]; unsigned int iSize; };
struct Holder { TESObjectREFR* ref; };
struct Lambda { Holder* apActor; };
bool TESObjectREFR_CanUnequipObject(TESObjectREFR* self, const void* inst, const void* slot);
int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_bcb6ee27(BSTArray_EquippedItem_BSScrapArrayAllocator* arr, const Lambda* functor) {
    EquippedItem* it;
    EquippedItem* end;
    if (arr->iSize == 0) it = 0; else it = arr->pBuffer;
    if (arr->iSize == 0) end = 0; else end = arr->pBuffer + arr->iSize;
    int r = 1;
    for (; it != end; ++it) {
        r = TESObjectREFR_CanUnequipObject(functor->apActor->ref, it, it->pEquipSlot) ? 1 : 0;
        if (r != 1) break;
    }
    return r;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_bcb6ee27

// @f4 0x140e1f7d0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct BGSInventoryItem {
    void* pObject;
    void* spStackData;
};

struct Actor {
    virtual void v0() {}
    virtual void GetFormComponentType() {}
    virtual void InitializeDataComponent() {}
    virtual void ClearDataComponent() {}
    virtual void InitComponent() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual void Load() {}
    virtual void LoadPartial() {}
    virtual void LoadEdit() {}
    virtual void CreateDuplicateForm() {}
    virtual void AddChange() {}
    virtual void RemoveChange() {}
    virtual void FindInFileFast() {}
    virtual void CheckSaveGame() {}
    virtual void SaveGame() {}
    virtual void LoadGame() {}
    virtual void InitLoadGame() {}
    virtual void FinishLoadGame() {}
    virtual void Revert() {}
    virtual void InitItemImpl() {}
    virtual void GetRevertFile() {}
    virtual void GetDescriptionOwnerFile() {}
    virtual void GetSavedFormType() {}
    virtual void GetFormDetailedString() {}
    virtual void GetKnown() {}
    virtual void GetRandomAnim() {}
    virtual void GetPlayable() {}
    virtual void IsHeadingMarker() {}
    virtual void IsHeadtrackMarker() {}
    virtual void GetDangerous() {}
    virtual void QHasCurrents() {}
    virtual void GetObstacle() {}
    virtual void QIsLODLandObject() {}
    virtual void GetOnLocalMap() {}
    virtual void GetMustUpdate() {}
    virtual void SetOnLocalMap() {}
    virtual void GetIgnoredBySandbox() {}
    virtual void SetDelete() {}
    virtual void SetAltered() {}
    virtual void SaveObjectBound() {}
    virtual void LoadObjectBound() {}
    virtual void SavePreviewTransform() {}
    virtual void LoadPreviewTransform() {}
    virtual void IsBoundObject() {}
    virtual void IsObject() {}
    virtual void IsMagicItem() {}
    virtual void IsWater() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void GetRefCount() {}
    virtual void GetTextForParsedSubTag() {}
    virtual void Copy() {}
    virtual void BelongsInGroup() {}
    virtual void CreateGroupData() {}
    virtual void GetFormEditorIDLength() {}
    virtual void GetFormEditorID() {}
    virtual void SetFormEditorID() {}
    virtual void IsParentForm() {}
    virtual void IsParentFormTree() {}
    virtual void IsFormTypeChild() {}
    virtual void LoopingActivate() {}
    virtual void Activate() {}
    virtual void SetFormID() {}
    virtual void GetObjectTypeName() {}
    virtual void QAvailableInGame() {}
    virtual void GetObjectTemplate() {}
    virtual void GetPreviewTransform() {}
    virtual void GetSoundTagComponent() {}
    virtual void GetFilledSlots() {}
    virtual void GetFilledSlotsImpl() {}
    virtual void GetDesirability() {}
    virtual void Predestroy() {}
    virtual void PreModelLoaderQueueing() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void IsTalking() {}
    virtual void ForceEditorLocation() {}
    virtual void Update3DPosition() {}
    virtual void UpdateSoundCallBack() {}
    virtual void SetDialoguewithPlayer() {}
    virtual void AddDynamicIdleCRC() {}
    virtual void GetPreviousDynamicIdleCRCS() {}
    virtual void GetFullLODRef() {}
    virtual void SetFullLODRef() {}
    virtual void GetSequencer() {}
    virtual void QCanUpdateSync() {}
    virtual void GetAllowPromoteToPersistent() {}
    virtual void DoesFloat() {}
    virtual void CheckForCurrentAliasPackage() {}
    virtual void GetCurrentScene() {}
    virtual void SetCurrentScene() {}
    virtual void UpdateInDialogue() {}
    virtual void GetExclusiveBranch() {}
    virtual void SetExclusiveBranch() {}
    virtual void StopCurrentDialogue() {}
    virtual void FadeCurrentDialogue() {}
    virtual void PauseCurrentDialogue() {}
    virtual void ResumeCurrentDialogue() {}
    virtual void SetActorCause() {}
    virtual void GetActorCause() {}
    virtual void GetActorWidthOrRefDiameter() {}
    virtual void GetActorHeightOrRefBound() {}
    virtual void GetStartingAngle() {}
    virtual void GetStartingLocation() {}
    virtual void SetStartingPosition() {}
    virtual void UpdateRefLight() {}
    virtual void RemoveItem() {}
    virtual void AddWornOutfitImpl() {}
    virtual void AddWornItem() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void SetEquipStateLocked(void* key, uint8_t flag);
};

struct Ctx {
    void** arObject;
    Actor** apActor;
    uint8_t* abLocked;
};

struct Array {
    BGSInventoryItem* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    BGSInventoryItem* begin() { return size == 0 ? 0 : data; }
    BGSInventoryItem* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(Ctx* ctx);
};

int Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(Ctx* functor)
{
    BGSInventoryItem* it = begin();
    BGSInventoryItem* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->pObject == *functor->arObject && HasIndexedStackActivity(it, 0)) {
            (*functor->apActor)->SetEquipStateLocked(*functor->arObject, *functor->abLocked);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97

// @f4 0x140e1f890  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_cc268e97 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSSpinLock* lock) throw();

struct AutoLock {
    explicit AutoLock(BSSpinLock* lock) throw() : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~AutoLock() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSSpinLock* lock;
};

struct Inner {
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(void* arg) throw();
};

struct BGSInventoryList {
    void BGSInventoryList_ForEach_lambda_cc268e97(void* arg);

    char pad00[0x58];
    Inner inner;      // 0x58
    char pad59[0x78 - 0x58 - 1];
    BSSpinLock RWLock;            // 0x78
};

void BGSInventoryList::BGSInventoryList_ForEach_lambda_cc268e97(void* arFunctor)
{
    AutoLock guard(&RWLock);
    inner.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_cc268e97

// @f4 0x140e1f8e0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35 {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35

// @f4 0x140e1f9b0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510 {
struct lambda_0dd7b510 { bool* bcrippled; Actor** apEquipper; };   // the members used here

bool ActorUtils_InCanUseForCombatFurniture(__int64);
unsigned char Actor_IsCrippled(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(layout::BGSEquipSlot* self, __int64 arCheckSlotFunctor, lambda_0dd7b510* arFunctor)
{
    lambda_0dd7b510* v1005;
    __int64 v1006;
    layout::BGSEquipSlot* v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    lambda_0dd7b510* v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    layout::ActorValueInfo* v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char crippled;
    __int64 v1058;

    unsigned char inCanUseForCombatFurniture;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = arFunctor;
    v1006 = (__int64)((__int64)(arCheckSlotFunctor));
    v1007 = self;
    if ((int)self->ParentSlotA.iSize != (int)0) {
        v1008 = (unsigned int)(static_cast<int>(self->uiFlags));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(static_cast<int>(self->ParentSlotA.iSize));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(self)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(self)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                LocalL:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = v1005;
                v1018 = (__int64)(v1006);
                v1023 = (int)BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(reinterpret_cast<layout::BGSEquipSlot*>((__int64)(v1016)), (__int64)(v1018), v1017);
                v1013 = (unsigned int)(v1023);
                if (v1023 == (unsigned int)1) {
                    v1014 = (__int64)(v1014 + (__int64)8);
                    if (v1014 != v1012) goto LocalL;
                }
            }
            v1032 = (unsigned int)(v1013);
            return (int)((int)(v1032));
        }
        v1037 = (unsigned int)((int)1);
        return (int)((int)(v1037));
    }
    v1041 = self->pConditionActorValue;
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(arFunctor->apEquipper);

        crippled = (unsigned char)Actor_IsCrippled((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (crippled != (unsigned char)0) {
            v1058 = (__int64)(v1005->apEquipper);

            inCanUseForCombatFurniture = (unsigned char)ActorUtils_InCanUseForCombatFurniture((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (inCanUseForCombatFurniture == (unsigned char)0) goto LCopy;
        }
    }
    v1073 = (unsigned int)(v1042);
    LCopy:;
    v1074 = (__int64)(v1005->bcrippled);
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(v1005->bcrippled);
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510

// @f4 0x140e1fab0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000 {
struct lambda_5a997000 { bool* bcrippled; Actor** apEquipper; };   // the members used here

bool ActorUtils_InCanUseForCombatFurniture(__int64);
unsigned char Actor_IsCrippled(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(layout::BGSEquipSlot* self, __int64 arCheckSlotFunctor, lambda_5a997000* arFunctor)
{
    lambda_5a997000* v1005;
    __int64 v1006;
    layout::BGSEquipSlot* v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    lambda_5a997000* v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    layout::ActorValueInfo* v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char crippled;
    __int64 v1058;

    unsigned char inCanUseForCombatFurniture;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = arFunctor;
    v1006 = (__int64)((__int64)(arCheckSlotFunctor));
    v1007 = self;
    if ((int)self->ParentSlotA.iSize != (int)0) {
        v1008 = (unsigned int)(static_cast<int>(self->uiFlags));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(static_cast<int>(self->ParentSlotA.iSize));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(self)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(self)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                LocalL:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = v1005;
                v1018 = (__int64)(v1006);
                v1023 = (int)BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(reinterpret_cast<layout::BGSEquipSlot*>((__int64)(v1016)), (__int64)(v1018), v1017);
                v1013 = (unsigned int)(v1023);
                if (v1023 == (unsigned int)1) {
                    v1014 = (__int64)(v1014 + (__int64)8);
                    if (v1014 != v1012) goto LocalL;
                }
            }
            v1032 = (unsigned int)(v1013);
            return (int)((int)(v1032));
        }
        v1037 = (unsigned int)((int)1);
        return (int)((int)(v1037));
    }
    v1041 = self->pConditionActorValue;
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(arFunctor->apEquipper);

        crippled = (unsigned char)Actor_IsCrippled((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (crippled != (unsigned char)0) {
            v1058 = (__int64)(v1005->apEquipper);

            inCanUseForCombatFurniture = (unsigned char)ActorUtils_InCanUseForCombatFurniture((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (inCanUseForCombatFurniture == (unsigned char)0) goto LCopy;
        }
    }
    v1073 = (unsigned int)(v1042);
    LCopy:;
    v1074 = (__int64)(v1005->bcrippled);
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(v1005->bcrippled);
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000

// @f4 0x140e1fbb0  shared/formcomponents/TESContainer.h:183
namespace ns_TESContainer_ForEachContainerObject_lambda_49ed00ed {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int uiCount;
    };

    bool BGSInventoryItem_IsEquipped_uint(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PC_PDB_2019 (Actor: SetEquipStateLocked in vtable slot 114)
class Actor
{
public:
    virtual ~Actor();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);   // slot 114 (+0x390)
};

// The lambda in ActorEquipManager.cpp that locks or unlocks the equip state of the object when it is equipped.
struct LockEquipStateFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rpObject && arItem.BGSInventoryItem_IsEquipped_uint(0))
        {
            rpActor->SetEquipStateLocked(rpObject, rbLocked);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject*& rpObject;
    Actor*& rpActor;
    bool& rbLocked;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_49ed00ed86db59c26d0ea940226bf5e2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.spStackData)
                rItem.spStackData->uiCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const LockEquipStateFunctor& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x140e1fbb0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eresult = arFunc(pContainerObjectsA[i]);
        if (eresult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eresult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_49ed00ed86db59c26d0ea940226bf5e2>(const lambda_49ed00ed86db59c26d0ea940226bf5e2& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_49ed00ed

// @f4 0x140e1fc90  shared/misc/BGSInventoryEquipSlots.h:80
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d {
struct BGSEquipSlot {
    void* unk00;
};

struct Context_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d {
    void* __this;
    void** apActor;
    void* equippedItemData;
    uint32_t* iamount;
    BGSEquipSlot** pitemEquipSlot;
    uint8_t* shouldQueueEquip;
};

void* BGSEquipSlot_GetBaseSlot(BGSEquipSlot* source, uint32_t index);
void ActorEquipManager_UnequipObject(void* target, void* second, void* third, uint32_t count, void* item, int32_t slot, uint8_t mode, uint8_t flagA, uint8_t flagB, uint8_t flagC, void* extra);

int BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d(BGSInventoryEquipSlots* flags, Context_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d* arFunctor) {
    for (uint32_t i = 0; i < 3; ++i) {
        if (flags->uiSlots & (1 << i)) {
            uint8_t* mode = arFunctor->shouldQueueEquip;
            void* item = BGSEquipSlot_GetBaseSlot(*arFunctor->pitemEquipSlot, i);
            ActorEquipManager_UnequipObject(arFunctor->__this, *arFunctor->apActor, arFunctor->equippedItemData, *arFunctor->iamount, item, -1, *mode, 0, 1, 0, 0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d

// @f4 0x140e1fde0  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_UnequipFormTypeFunctor {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* pObject;
    void* spStackData;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct BGSInventoryList {
    uint8_t unk00[0x58];
    LocalEntry* DataA_pBuffer;
    uint32_t DataA_iAllocSize;
    uint32_t pad64;
    uint32_t DataA_iSize;
    uint8_t unk6C[0xc];
    EntryLock RWLock;

    inline LocalEntry* Begin() { return !DataA_iSize ? 0 : DataA_pBuffer; }
    inline LocalEntry* End() { return !DataA_iSize ? 0 : DataA_pBuffer + DataA_iSize; }
};

struct TESObjectREFR {
    uint8_t unk00[0xf8];
    BGSInventoryList* pInventoryList;
};

struct UnequipFormTypeFunctor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t UnequipFormTypeFunctor_operator_call(UnequipFormTypeFunctor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(TESObjectREFR* owner, UnequipFormTypeFunctor* arFunctor)
{
    BGSInventoryList* list = owner->pInventoryList;
    if (!list)
        return;
    ReadLockGuard guard(&list->RWLock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (UnequipFormTypeFunctor_operator_call(arFunctor, it.p) != BSContainer::Continue)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_UnequipFormTypeFunctor

// @f4 0x140e1ff20  shared/tesforms/character/BGSEquipSlot.h:79
namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_0dd7b510 {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_lambda_0dd7b510(void* a, void* arFunctor)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(a, Tag(), arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_0dd7b510

// @f4 0x140e1ff40  shared/tesforms/character/BGSEquipSlot.h:79
namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_5a997000 {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_lambda_5a997000(void* a, void* arFunctor)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(a, Tag(), arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_5a997000

// @f4 0x140e1ff60  shared/misc/BGSInventoryItem.h:265
namespace ns_BGSInventoryItem_ForEachStack_lambda_33b29fcc {
struct Stack
{
    void* value;
    void* unknown08;
    Stack* spNextStack;
};

struct SearchData
{
    void** spdesiredStack;
    int* newStackID;
};

class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;
    int ForEachStack(SearchData* search);
};

extern bool BGSInventoryItem_Stack_operator_eq(Stack* node, void* value);

int BGSInventoryItem::ForEachStack(SearchData* arFunctor)
{
    Stack* pstack = spStackData;
    int missing = 1;
    while (missing == 1 && pstack)
    {
        void* value = *arFunctor->spdesiredStack;
        bool found = BGSInventoryItem_Stack_operator_eq(pstack, value);
        if (!found)
        {
            ++*arFunctor->newStackID;
        }
        pstack = pstack->spNextStack;
        missing = !found;
    }
    return missing;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_33b29fcc

// @f4 0x140e1ffd0  game/ai/ActorEquipManager.h:71
namespace ns_ObjectEquipParams_GetInstanceData_BGSObjectInstanceT_TESBoundObject {
// src: PC_PDB_2019 0x140e1ffd0
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long uiRefCount; };
struct BGSObjectInstanceT { void* pObject; TBO_InstanceData* spInstanceData; };
struct ObjectEquipParams { const TBO_InstanceData* GetInstanceData(const BGSObjectInstanceT& aEquipItem); };
struct P { TBO_InstanceData* ptr; };
const TBO_InstanceData* ObjectEquipParams::GetInstanceData(const BGSObjectInstanceT& aEquipItem)
{
    P h = { aEquipItem.spInstanceData };
    if (h.ptr != nullptr && _InterlockedDecrement(&h.ptr->uiRefCount) == 0) delete h.ptr;
    return h.ptr;
}
}   // namespace ns_ObjectEquipParams_GetInstanceData_BGSObjectInstanceT_TESBoundObject

// @f4 0x140e20000  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSEquipSlot {

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSEquipSlot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSEquipSlot(Reader* reader, BGSEquipSlot** arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(reader, &iformID);
    *arpForm = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSEquipSlot

// @f4 0x140e206e0
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_TESBoundObject_ctor_ActorEquipManager(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}

// @f4 0x140e20700  shared/tesforms/objects/BGSObjectInstance.h:63
namespace ns_BGSObjectInstanceT_TESBoundObject_ctor_TBO_InstanceData {
void BGSObjectInstance_ctor_TESForm(void* apThis);

void* BGSObjectInstanceT_TESBoundObject_ctor_TBO_InstanceData(void* apThis)
{
	BGSObjectInstance_ctor_TESForm(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESBoundObject_ctor_TBO_InstanceData

// @f4 0x140e20a60  bscore/bstevent.h:207
namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

namespace ActorEquipManagerEvent {
class Event;
}
class BSTEventSource_ActorEquipManagerEvent_Event;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const ActorEquipManagerEvent::Event* event, BSTEventSource_ActorEquipManagerEvent_Event* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class BSTEventSource_ActorEquipManagerEvent_Event {
public:
    BSSpinLock mLock;
    BSTArray<UnknownSink*> pSinksA;
    BSTArray<UnknownSink*> pPendingRegistersA;
    BSTArray<UnknownSink*> pPendingUnregistersA;
    int8_t cNotifying;

    void BSTEventSource_ActorEquipManagerEvent_Event_Notify(const ActorEquipManagerEvent::Event* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void BSTEventSource_ActorEquipManagerEvent_Event::BSTEventSource_ActorEquipManagerEvent_Event_Notify(const ActorEquipManagerEvent::Event* arEvent)
{
    BSSpinLock_Lock(&mLock, nullptr);
    if (!cNotifying && pPendingRegistersA.size) {
        for (auto& sink : pPendingRegistersA) {
            if (pSinksA.GetItemIndex(sink) == (uint32_t)-1) {
                pSinksA.Add(sink);
            }
        }
        pPendingRegistersA.Clear();
    }
    ++cNotifying;
    for (auto& sink : pSinksA) {
        if (!pPendingUnregistersA.size || pPendingUnregistersA.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--cNotifying && pPendingUnregistersA.size) {
        for (auto& sink : pPendingUnregistersA) {
            uint32_t index = pSinksA.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                pSinksA.RemoveFast(index);
            }
        }
        pPendingUnregistersA.Clear();
    }
    mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_Notify

// @f4 0x142aa7400  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager {
struct RegistrySlot
{
    void* entry;
    uint64_t state;
};

extern RegistrySlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager()
{
    int32_t remaining = 0x1fffff;
    RegistrySlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --remaining;
        slot->entry = 0;
        ++slot;
    } while (remaining >= 0);

    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager

// @f4 0x142aa7430  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorEquipManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa7440  bscore/bstsingleton.h:138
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

// @f4 0x142aa7490  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager

// @f4 0x142aa74a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager

// @f4 0x142aa74b0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager);
}

// @f4 0x142aa74c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager

// @f4 0x142aa74d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager

// @f4 0x142aa74e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager

// @f4 0x142aa74f0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager);
}

// @f4 0x142aa7500  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager

// @f4 0x142aa7510  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorEquipManager {
extern float DEG_1_ActorEquipManager;
extern float DEG_15_ActorEquipManager;

void init_DEG_15_ActorEquipManager()
{
	DEG_15_ActorEquipManager = 15.0f * DEG_1_ActorEquipManager;
}
}   // namespace ns_init_DEG_15_ActorEquipManager

// @f4 0x142aa7530  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActorEquipManager {
extern float DEG_TO_RAD_ActorEquipManager;
extern float DEG_1_ActorEquipManager;

void init_DEG_1_ActorEquipManager()
{
    DEG_1_ActorEquipManager = DEG_TO_RAD_ActorEquipManager;
}
}   // namespace ns_init_DEG_1_ActorEquipManager

// @f4 0x142aa7550  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_ActorEquipManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorEquipManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorEquipManager, 0);
}

// @f4 0x142aa7560  game/ai/ActorEquipManager.cpp:55
extern int EquipLock_uiLockCount;

void init_EquipLock()
{
    EquipLock_uiLockCount = 0;
}

// @f4 0x142aa7570  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorEquipManager {
extern float fHk2BSScaleSC_ActorEquipManager;
extern float fBS2HkScaleSC_ActorEquipManager;

void init_bhkConvert_fBS2HkScaleSC_ActorEquipManager()
{
    fBS2HkScaleSC_ActorEquipManager = 1.0f / fHk2BSScaleSC_ActorEquipManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorEquipManager

// @f4 0x142aa7590  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorEquipManager {
extern float DEG_15_ActorEquipManager;
extern float fMaxAngleToConsiderForwardC_ActorEquipManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorEquipManager()
{
    fMaxAngleToConsiderForwardC_ActorEquipManager = DEG_15_ActorEquipManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorEquipManager

// @f4 0x142aa75b0  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_ActorEquipManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager = DEG_15_ActorEquipManager;
}

// @f4 0x142aa75d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorEquipManager {
extern float DEG_1_ActorEquipManager;
extern float fSmallAngleS_ActorEquipManager;

void init_Movement_Constants_fSmallAngleS_ActorEquipManager()
{
    fSmallAngleS_ActorEquipManager = DEG_1_ActorEquipManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorEquipManager

// @f4 0x142aa75f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorEquipManager {
extern float DEG_1_ActorEquipManager;
extern float fSmallAngleSpeedS_ActorEquipManager;

void init_Movement_Constants_fSmallAngleSpeedS_ActorEquipManager()
{
    fSmallAngleSpeedS_ActorEquipManager = DEG_1_ActorEquipManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorEquipManager

// @f4 0x142aa7610  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorEquipManager {
extern float fBS2HkScaleSC_ActorEquipManager;
extern float vBS2HkScaleSC_ActorEquipManager;
extern float vBS2HkScaleSC_m128_f32_1_ActorEquipManager;
extern float vBS2HkScaleSC_m128_f32_2_ActorEquipManager;

void init_bhkConvert_vBS2HkScaleSC_ActorEquipManager()
{
	vBS2HkScaleSC_ActorEquipManager = fBS2HkScaleSC_ActorEquipManager;
	vBS2HkScaleSC_m128_f32_1_ActorEquipManager = fBS2HkScaleSC_ActorEquipManager;
	vBS2HkScaleSC_m128_f32_2_ActorEquipManager = fBS2HkScaleSC_ActorEquipManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorEquipManager

// @f4 0x142aa7640  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_ActorEquipManager;
extern NiPoint3 vHk2BSScaleSC_ActorEquipManager;

// Dynamic initializer: sets every component of the vector to the shared value.
void init_bhkConvert_vHk2BSScaleSC_ActorEquipManager()
{
    float value = fHk2BSScaleSC_ActorEquipManager;
    vHk2BSScaleSC_ActorEquipManager.x = value;
    vHk2BSScaleSC_ActorEquipManager.y = value;
    vHk2BSScaleSC_ActorEquipManager.z = value;
}

// @f4 0x142bdf020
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

// @f4 0x142bdf080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager

// @f4 0x142bdf090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager

// @f4 0x142bdf0a0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager()
{
}

// @f4 0x142bdf0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager

// @f4 0x142bdf0c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager

// @f4 0x142bdf0d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager

// @f4 0x142bdf0e0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager()
{
}

// @f4 0x142bdf0f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager
