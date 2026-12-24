// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x140ca5280
namespace ns_lambda_3917b636_operator_call_ActorUtils {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_ActorUtils(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ActorUtils

// @f4 0x140ca52d0
namespace ns_lambda_4b841932_operator_call_ActorUtils {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_ActorUtils(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_ActorUtils

// @f4 0x140ca5320
namespace ns_ActorUtils_IsDogmeat {
struct AnimationManager;
struct AnimationGraph;
struct GraphHolder;

struct AnimationGraphInterface
{
    virtual void ResetGraph();
    virtual bool TestGraph(AnimationManager* manager, AnimationGraph* graph);
};

struct AnimatedReference
{
    uint8_t referenceState[0x50];
    AnimationGraphInterface graphInterface;
    uint8_t graphState[0xa8];
    GraphHolder* holder;
};

extern AnimationManager* DogmeatKeyword_pForm;
AnimationGraph* ExtraDataList_GetInstanceData(GraphHolder* holder);

bool ActorUtils_IsDogmeat(AnimatedReference* reference)
{
    AnimationManager* manager = DogmeatKeyword_pForm;
    if (manager)
    {
        GraphHolder* holder = reference->holder;
        AnimationGraph* graph = ExtraDataList_GetInstanceData(holder);
        if (reference->graphInterface.TestGraph(manager, graph))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsDogmeat

// @f4 0x140ca5380
namespace ns_ActorUtils_IsLegendaryNPC {
// ActorUtils_IsLegendaryNPC: asks the object's part at +0x50 (its virtual at +8) about the global in LegendaryNPCKeyword_pForm and what
// ExtraDataList_GetInstanceData gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* LegendaryNPCKeyword_pForm;

EntryValue* ExtraDataList_GetInstanceData(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool unknown008(GlobalSubject* subject, EntryValue* value);
};

struct CheckedObject
{
    bool ActorUtils_IsLegendaryNPC();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* entry;
};

bool CheckedObject::ActorUtils_IsLegendaryNPC()
{
    GlobalSubject* subject = LegendaryNPCKeyword_pForm;
    if (subject)
    {
        EntryValue* value = ExtraDataList_GetInstanceData(entry);
        if (part.unknown008(subject, value))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsLegendaryNPC

// @f4 0x140ca53e0
namespace ns_ActorUtils_PlayerCanStimpak {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint64_t KeywordPlayerCanStimpak_pForm;
uint64_t ExtraDataList_GetInstanceData(uint64_t);
uint64_t ActorUtils_IsRobot(uint64_t);

uint8_t ActorUtils_PlayerCanStimpak(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  char value3;

  value2 = KeywordPlayerCanStimpak_pForm;
  if (KeywordPlayerCanStimpak_pForm != 0) {
    value1 = ExtraDataList_GetInstanceData((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(value2), (uint64_t)(value1)));
    if (value3 != '\0') {
      value3 = (char)(ActorUtils_IsRobot((uint64_t)(argument1)));
      if (value3 == '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace ns_ActorUtils_PlayerCanStimpak

// @f4 0x140ca5450
namespace ns_ActorUtils_IsRobot {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
uint64_t ExtraDataList_GetInstanceData(uint64_t);

uint8_t ActorUtils_IsRobot(int64_t argument1)

{
  int64_t value1;
  uint64_t value2;
  char value3;

  value1 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  value1 = *(int64_t *)(value1 + 0x850);
  if (value1 != 0) {
    value2 = ExtraDataList_GetInstanceData((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(value1), (uint64_t)(value2)));
    if (value3 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace ns_ActorUtils_IsRobot

// @f4 0x140ca54b0
namespace ns_ActorUtils_HasStimpaks {
struct TrackedForm;

// Virtual table of the tracked form; only the slot used here is named.
struct TrackedFormVtbl {
    void* earlierSlots[46];
    bool (*IsActive)(TrackedForm* form); // 170
};

// The globally tracked form.
struct TrackedForm {
    TrackedFormVtbl* vtable; // 00
    uint8_t unk08[0xc];               // 08
    uint32_t formID;                  // 14
};

extern TrackedForm* StimpakObject_pForm;
bool TESObjectREFR_HasObjectId(void* owner, uint32_t formID, void* extra);

// src: reasoned name (the tracked form is active and known to the owner)
bool IsTrackedFormActiveForOwner(void* owner)
{
    TrackedForm* form = StimpakObject_pForm;
    if (form && form->vtable->IsActive(form) && TESObjectREFR_HasObjectId(owner, form->formID, 0)) {
        return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_HasStimpaks

// @f4 0x140ca5510
namespace ns_ActorUtils_PlayerHasHealObjectForTargetActor {
struct CheckContext;
struct CheckTarget;
struct SelectionManager;
struct SelectionForm;
struct SelectionFilter;

struct SelectionFilterDispatch
{
    void (*destroy)(SelectionFilter* filter);
    bool (*accept)(SelectionFilter* filter, SelectionForm* form, CheckTarget* target);
};

struct SelectionFilter
{
    const SelectionFilterDispatch* dispatch;
};

struct SelectionFormDispatch
{
    void (*operations[46])();
    bool (*isAvailable)(SelectionForm* form);
};

struct SelectionForm
{
    const SelectionFormDispatch* dispatch;
    const void* sourceFile;
    uint32_t flags;
    uint32_t id;
};

struct SelectionCheck
{
    uint8_t baseState[0x50];
    SelectionFilter filter;
    uint8_t filterState[0xa8];
    CheckContext* context;

    bool ActorUtils_PlayerHasHealObjectForTargetActor();
};

extern SelectionForm* KeywordPlayerCanStimpak_pForm;
extern SelectionForm* StimpakObject_pForm;
extern SelectionManager* pPlayer_2;

CheckTarget* ExtraDataList_GetInstanceData(CheckContext* context);
bool ActorUtils_IsRobot(SelectionCheck* check);
bool ActorUtils_PlayerCanRepairKit(SelectionCheck* check);
bool ActorUtils_HasRepairKits(SelectionManager* manager);
bool TESObjectREFR_HasObjectId(SelectionManager* manager, uint32_t formId, bool allowInactive);

bool SelectionCheck::ActorUtils_PlayerHasHealObjectForTargetActor()
{
    SelectionForm* candidate = KeywordPlayerCanStimpak_pForm;
    if (candidate)
    {
        CheckTarget* target = ExtraDataList_GetInstanceData(context);
        if (filter.dispatch->accept(&filter, candidate, target) && !ActorUtils_IsRobot(this))
        {
            SelectionForm* form = StimpakObject_pForm;
            SelectionManager* manager = pPlayer_2;
            if (form && form->dispatch->isAvailable(form) && TESObjectREFR_HasObjectId(manager, form->id, false))
            {
                return true;
            }
            return false;
        }
    }
    if (ActorUtils_PlayerCanRepairKit(this))
    {
        return ActorUtils_HasRepairKits(pPlayer_2);
    }
    return false;
}
}   // namespace ns_ActorUtils_PlayerHasHealObjectForTargetActor

// @f4 0x140ca55d0
namespace ns_ActorUtils_PlayerCanCommandHealTarget {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
class PlayerCharacter;
class TESObjectREFR;
namespace ActorUtils { bool PlayerHasHealObjectForTargetActor(Actor const &); }
namespace ActorUtils { bool PlayerCanCommandHealTarget(Actor const & arActor); }
class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};
class Actor {
public:
    bool GetCanDoFavor(bool) const;
};
class PlayerCharacter {
public:
    bool CloseEnoughForPlayerToActivate(TESObjectREFR const *) const;
};

extern uint8_t * pPlayer_2;

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

inline uint8_t * acc_0x300_1(uint8_t *r) { return *(uint8_t * *)(r + 0x300); }

// src: PC_PDB_2019 0x140ca55d0
bool ActorUtils::PlayerCanCommandHealTarget(Actor const & arActor)
{
    uint8_t * a1 = (uint8_t *)&arActor;
    bool v1;
    uint32_t CVar2;

    v1 = ActorUtils::PlayerHasHealObjectForTargetActor(*(Actor const *)(a1));
    if ((v1) && ((*(uint32_t *)(a1 + 0x130) >> 0x11 & 0xf) - 7 <= 1)) {
        v1 = ((Actor *)(a1))->GetCanDoFavor(true);
        if ((v1) || (bit_26(*(uint32_t *)(a1 + 0x2d0)))) {
            v1 = ((PlayerCharacter *)(pPlayer_2))->CloseEnoughForPlayerToActivate((TESObjectREFR const *)((uint8_t *)a1));
            if (v1) {
                CVar2 = ((uint32_t)(((AIProcess *)(acc_0x300_1((uint8_t *)(pPlayer_2))))->QCommandType()));
                if (CVar2 == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_ActorUtils_PlayerCanCommandHealTarget

// @f4 0x140ca5660
namespace ns_ActorUtils_IsReconScopeTarget {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0xbf8];
    void* m_pFieldBF8;    // +0xbf8
};

// Looks the world object up.  src: traced callee
extern "C" Target* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void ActorUtils_IsReconScopeTarget(Self* self)
{
    Target* pTarget = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(self);

    SubObject* pSub = &self->m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pFieldBF8, 0);
}
}   // namespace ns_ActorUtils_IsReconScopeTarget

// @f4 0x140ca5690
namespace ns_ActorUtils_IsInRoboticsExpertCommandMode {
// ActorUtils_IsInRoboticsExpertCommandMode: asks the object's part at +0x50 (its virtual at +8) about the global in KeywordRoboticsExpertCommandMode_pForm and what
// ExtraDataList_GetInstanceData gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* KeywordRoboticsExpertCommandMode_pForm;

EntryValue* ExtraDataList_GetInstanceData(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool unknown008(GlobalSubject* subject, EntryValue* value);
};

struct CheckedObject
{
    bool ActorUtils_IsInRoboticsExpertCommandMode();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* entry;
};

bool CheckedObject::ActorUtils_IsInRoboticsExpertCommandMode()
{
    GlobalSubject* subject = KeywordRoboticsExpertCommandMode_pForm;
    if (subject)
    {
        EntryValue* value = ExtraDataList_GetInstanceData(entry);
        if (part.unknown008(subject, value))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsInRoboticsExpertCommandMode

// @f4 0x140ca56f0
namespace ns_ActorUtils_PlayerCanRepairKit {
class Checker
{
public:
    virtual void Slot0();
    virtual bool Check(void* target, void* context);
};

class Owner
{
public:
    bool ActorUtils_PlayerCanRepairKit();

    char pad00[0x50];
    Checker checker;      // 0x50
    char pad58[0x100 - 0x58];
    void* source;                   // 0x100
};

void* ExtraDataList_GetInstanceData(void* source);
bool ActorUtils_IsRobot(Owner* owner);

extern void* KeywordPlayerCanRepairKit_pForm;

bool Owner::ActorUtils_PlayerCanRepairKit()
{
    void* target = KeywordPlayerCanRepairKit_pForm;
    if (target)
    {
        void* context = ExtraDataList_GetInstanceData(source);
        if (checker.Check(target, context) && ActorUtils_IsRobot(this))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_PlayerCanRepairKit

// @f4 0x140ca5760
namespace ns_ActorUtils_HasRepairKits {
// src: reasoned (the current quest object: slot 46 says whether it is running, form id at 0x14)
class Quest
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
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual bool IsRunning(); // slot 46

    uint8_t  unk08[0xC];
    uint32_t formID; // 0x14
};

extern Quest* RepairKitObject_pForm;

// src: reasoned
struct Reference
{
    bool ActorUtils_HasRepairKits();
    bool TESObjectREFR_HasObjectId(uint32_t formID, void* unused);
};

// Whether the reference belongs to the running current quest.
bool Reference::ActorUtils_HasRepairKits()
{
    Quest* quest = RepairKitObject_pForm;
    if (quest && quest->IsRunning() && TESObjectREFR_HasObjectId(quest->formID, NULL))
        return true;
    return false;
}
}   // namespace ns_ActorUtils_HasRepairKits

// @f4 0x140ca57c0
namespace ns_ActorUtils_HasHealObject {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm
{
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168();
    virtual bool IsBoundObject() const;

    uint8_t pad08[0x0c];
    uint32_t uiFormID;
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x50];
    IKeywordFormBase KeywordForm;
    uint8_t pad58[0xa8];
    ExtraDataList* spExtraList;

    bool HasKeyword(const BGSKeyword* apKeyword) const
    {
        TBO_InstanceData* pInst = spExtraList->GetInstanceData();
        return KeywordForm.HasKeyword(apKeyword, pInst);
    }

    bool HasObjectId(uint32_t auiFormID, bool abCheckBase) const;
};

extern BGSKeyword* KeywordPlayerCanStimpak_pForm;
extern TESForm* StimpakObject_pForm;
extern BGSKeyword* KeywordPlayerCanRepairKit_pForm;
extern TESForm* RepairKitObject_pForm;

namespace ActorUtils
{
    bool IsRobot(const TESObjectREFR& arActor);

    // src: PC_PDB_2019 0x140ca57c0
    bool HasHealObject(const TESObjectREFR& arActor);
}

// src: PC_PDB_2019 0x140ca57c0
bool ActorUtils::HasHealObject(const TESObjectREFR& arActor)
{
    bool bResult = false;
    BGSKeyword* pKwStimpak = KeywordPlayerCanStimpak_pForm;
    if (pKwStimpak && arActor.HasKeyword(pKwStimpak) && !IsRobot(arActor))
    {
        TESForm* pStimpak = StimpakObject_pForm;
        if (pStimpak && pStimpak->IsBoundObject() && arActor.HasObjectId(pStimpak->uiFormID, false))
        {
            bResult = true;
        }
    }
    if (!bResult)
    {
        BGSKeyword* pKwRepair = KeywordPlayerCanRepairKit_pForm;
        if (pKwRepair && arActor.HasKeyword(pKwRepair) && IsRobot(arActor))
        {
            TESForm* pKit = RepairKitObject_pForm;
            if (pKit && pKit->IsBoundObject() && arActor.HasObjectId(pKit->uiFormID, false))
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ActorUtils_HasHealObject

// @f4 0x140ca58f0
namespace ns_ActorUtils_GetHealObjectForTarget {
struct ConditionTester
{
    virtual void Destroy();
    virtual bool Test(void* form, void* target);
};

struct ConditionOwner
{
    char header[0x50];
    ConditionTester tester;
    char body[0xa8];
    void* reference;
};

void* ExtraDataList_GetInstanceData(void* reference);
bool ActorUtils_IsRobot(ConditionOwner* owner);
bool ActorUtils_HasStimpaks(void* owner);
bool ActorUtils_HasRepairKits(void* owner);

extern void* KeywordPlayerCanStimpak_pForm;
extern void* KeywordPlayerCanRepairKit_pForm;
extern void* pPlayer_2;
extern void* StimpakObject_pForm;
extern void* RepairKitObject_pForm;

void* ActorUtils_GetHealObjectForTarget(ConditionOwner* owner, bool useOwner)
{
    void* firstForm = KeywordPlayerCanStimpak_pForm;
    if (firstForm)
    {
        void* target = ExtraDataList_GetInstanceData(owner->reference);
        if (owner->tester.Test(firstForm, target) && !ActorUtils_IsRobot(owner))
        {
            if ((useOwner && ActorUtils_HasStimpaks(owner)) || (!useOwner && ActorUtils_HasStimpaks(pPlayer_2)))
            {
                return StimpakObject_pForm;
            }
        }
    }
    void* secondForm = KeywordPlayerCanRepairKit_pForm;
    if (secondForm)
    {
        void* target = ExtraDataList_GetInstanceData(owner->reference);
        if (owner->tester.Test(secondForm, target) && ActorUtils_IsRobot(owner))
        {
            if ((useOwner && ActorUtils_HasRepairKits(owner)) || (!useOwner && ActorUtils_HasRepairKits(pPlayer_2)))
            {
                return RepairKitObject_pForm;
            }
        }
    }
    return nullptr;
}
}   // namespace ns_ActorUtils_GetHealObjectForTarget

// @f4 0x140ca5a10
namespace ns_ActorUtils_IsIncorrectHealObject {
// ActorUtils::IsIncorrectHealObject: whether a heal item is the wrong kind for the actor (a stimpak on a robot,
// a robot repair kit on anyone else).

class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class TESObjectREFR
{
public:
    IKeywordFormBase& QKeywordFormBase() const { return *const_cast<IKeywordFormBase*>(reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50)); }
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    __forceinline bool HasKeyword(const BGSKeyword* apKeyword) const { return QKeywordFormBase().HasKeyword(apKeyword, QExtraList()->GetInstanceData()); }
};

class Actor : public TESObjectREFR
{
};

extern TESBoundObject* StimpakObject_pForm;   // the stimpak
extern Actor* TESObjectREFR_pPlayerRefr;            // the actor allowed any heal item
extern TESBoundObject* RepairKitObject_pForm;   // the robot repair kit
extern BGSKeyword* KeywordPlayerCanRepairKit_pForm;       // the robot actor-type keyword

namespace ActorUtils
{
    bool IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor);
    bool PlayerCanStimpak(const TESObjectREFR& arRef);
    bool IsRobot(const TESObjectREFR& arRef);

    __forceinline int IsRobotWithKeyword(const TESObjectREFR& arRef)
    {
        const BGSKeyword* pKeyword = KeywordPlayerCanRepairKit_pForm;
        if (!pKeyword)
            return false;
        TBO_InstanceData* pInstance = arRef.QExtraList()->GetInstanceData();
        if (arRef.QKeywordFormBase().HasKeyword(pKeyword, pInstance) && IsRobot(arRef))
            return true;
        return false;
    }
}

// src: PC_PDB_2019 0x140ca5a10
bool ActorUtils::IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor)
{
    if (&arItemToEquip == StimpakObject_pForm)
    {
        if (&arActor != TESObjectREFR_pPlayerRefr && !PlayerCanStimpak(arActor))
            return true;
    }
    else if (&arItemToEquip == RepairKitObject_pForm)
    {
        return (unsigned char)IsRobotWithKeyword(arActor) ? false : true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsIncorrectHealObject

// @f4 0x140ca5ac0
namespace ns_ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool {
char* Actor_GetBodyPartData(char*);
void ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool(char* arg0, char* arg1, uint8_t arg2, uint8_t arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*, uint8_t)>(arg0))[139](arg0, arg2);
    if (result2 != 0) {
        char* result3 = Actor_GetBodyPartData(arg0);
        ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool(result3, result2, arg1, arg3);
    }
}
}   // namespace ns_ActorUtils_GetBodyPart3D_Actor_BGSBodyPartDefs_LIMB_ENUM_bool_bool

// @f4 0x140ca5b30
namespace ns_ActorUtils_GetBodyPart3D_Actor_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool {
extern "C" void* Actor_GetBodyPartData(void* self);
extern "C" void ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool(void* a, void* b, void* c, uint8_t d);

extern "C" void ActorUtils_GetBodyPart3D_Actor_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool(void* self, void* a2, void* a3, uint8_t a4)
{
    void* r = Actor_GetBodyPartData(self);
    ActorUtils_GetBodyPart3D_BGSBodyPartData_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool(r, a2, a3, a4);
}
}   // namespace ns_ActorUtils_GetBodyPart3D_Actor_NiAVObject_BGSBodyPartDefs_LIMB_ENUM_bool

// @f4 0x140ca5b80
namespace ns_ActorUtils_GetAttackAction_Actor {
struct RefCounted
{
    void** vtable;
    long count;
};

struct LocalState
{
    void* field00;
    RefCounted* field08;
    void* field10;
    RefCounted* field18;
};
void BGSObjectInstance_ctor_TESForm_TBO_InstanceData(void*,uint32_t,uint32_t);
uint32_t* Actor_GetWeaponEquipIndex(void* self, void* extra, LocalState* state);
void* Actor_GetCurrentWeapon(void* self, void* out, uint32_t code);
int ActorUtils_GetAttackAction_BGSObjectInstanceT_TESObjectWEAP(void* object);

int ActorUtils_GetAttackAction_Actor(void* self)
{
    LocalState state;
    uint64_t extra;

    BGSObjectInstance_ctor_TESForm_TBO_InstanceData((void*)&state, 0, 0);

    uint32_t* result = Actor_GetWeaponEquipIndex(self, &extra, &state);
    uint32_t code = *result;

    void* object = Actor_GetCurrentWeapon(self, &state.field10, code);
    int status = ActorUtils_GetAttackAction_BGSObjectInstanceT_TESObjectWEAP(object);

    RefCounted* first = state.field18;
    if (first != 0)
    {
        if (_InterlockedDecrement(&first->count) == 0)
            ((void (*)(RefCounted*, int))first->vtable[0])(first, 1);
    }

    RefCounted* second = state.field08;
    if (second != 0)
    {
        if (_InterlockedDecrement(&second->count) == 0)
            ((void (*)(RefCounted*, int))second->vtable[0])(second, 1);
    }

    return status;
}
}   // namespace ns_ActorUtils_GetAttackAction_Actor

// @f4 0x140ca5c10
namespace ns_ActorUtils_GetAttackAction_BGSObjectInstanceT_TESObjectWEAP {
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP
{
public:
    enum WEAPON_TYPE
    {
        kGun = 9
    };

    enum WEAPON_FLAGS
    {
        kChargingAttackBit = 9,
        kHoldInputToPowerBit = 11,
        kAutomaticBit = 15
    };

    class InstanceData
    {
    public:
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
        uint32_t flags;
        uint32_t unk114;
        uint32_t unk118;
        uint32_t unk11C;
        uint32_t unk120;
        uint32_t unk124;
        uint32_t unk128;
        uint32_t unk12C;
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        int8_t type;
    };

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
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData weaponData;
};

namespace ActorUtils
{
    inline bool HasWeaponFlag(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, uint32_t aBit)
    {
        const TESObjectWEAP::InstanceData* data = (const TESObjectWEAP::InstanceData*)arWeapon.instanceData;
        if (data)
            return ((data->flags >> aBit) & 1) != 0;
        return ((((const TESObjectWEAP*)arWeapon.object)->weaponData.flags >> aBit) & 1) != 0;
    }

    int GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

// src: PC_PDB_2019 0x140ca5c10
int ActorUtils::GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    int action = 0x25;
    const TESObjectWEAP* weapon = (const TESObjectWEAP*)arWeapon.object;
    if (weapon)
    {
        int8_t type = weapon->weaponData.type;
        // Melee types run from -1 (none) to 6 (two-handed axe); everything above is ranged.
        if ((unsigned int)(type + 1) > 7)
        {
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kHoldInputToPowerBit))
                return 0x73;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kChargingAttackBit))
                return 0x72;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kAutomaticBit))
                return 0x74;
            if (type == TESObjectWEAP::kGun)
                action = 0x71;
        }
    }
    return action;
}
}   // namespace ns_ActorUtils_GetAttackAction_BGSObjectInstanceT_TESObjectWEAP

// @f4 0x140ca5cc0
namespace ns_ActorUtils_GetKeywordForType {
extern "C" void BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(void* self, void* arg);
extern "C" uint8_t BGSKeyword_pTypedKeywordsA;

struct Cls {
    void* ptr;
    void* out;
};

extern "C" void* ActorUtils_GetKeywordForType(void* self, int index)
{
    void* result = nullptr;
    Cls local;
    local.ptr = self;
    local.out = &result;
    if (index < 0x13) {
        uint8_t* table = &BGSKeyword_pTypedKeywordsA + static_cast<int64_t>(index) * 0x18;
        BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(table, &local);
        return result;
    }
    return nullptr;
}
}   // namespace ns_ActorUtils_GetKeywordForType

// @f4 0x140ca5d20
namespace ns_ActorUtils_ChangeAnimArchetype {
class BGSKeyword : public TESForm {};

// The value AIProcess::SetArchetypeChangeType takes; 2 = the anim archetype changed.
enum ArchetypePendingChangeType : unsigned char {};

// IKeywordFormBase's virtual functions (slot 1 is HasKeyword).
class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData) const;
};

void TESObjectREFR_AddKeyword(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::AddKeyword
void TESObjectREFR_RemoveKeyword(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::RemoveKeyword
void BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> &arArray, void *apFunctor);
void ActorSounds_UpdateAwakeSound(Actor &arActor);                                                          // ActorSounds::UpdateAwakeSound
void Actor_HandleDefaultAnimationsSwitch(Actor &arActor);                                                          // Actor::HandleDefaultAnimationsSwitch
void Actor_HandleItemEquip(Actor &arActor, bool abAllowCulling);                                      // Actor::HandleItemEquip
void Actor_OnArchetypeChanged(Actor &arActor, const BSFixedString &arName);                              // Actor::OnArchetypeChanged
void AIProcess_SetArchetypeChangeType(AIProcess &arProcess, const ArchetypePendingChangeType &aeChange);          // AIProcess::SetArchetypeChangeType
BSFixedString &BSFixedString_ctor_char(BSFixedString &arString, const char *apChars);                   // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString &arString);                                                   // BSFixedString::~BSFixedString

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> BGSKeyword_pTypedKeywordsA_7_pBuffer;

// TESObjectREFR's bytes below its keyword form: TESForm up to 0x20 and the bases that follow it.
// The keyword form itself (IKeywordFormBase) starts at 0x50 and has its own vftable there.
class ActorBelowKeywords {
public:
    virtual ~ActorBelowKeywords();
    unsigned char pad_0008[0x48];
};

class ActorKeywordForm : public ActorBelowKeywords, public KeywordFormInterface {
};

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && reinterpret_cast<ActorKeywordForm *>(pActor)->HasKeyword(apKeyword, nullptr)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

static __forceinline BGSKeyword **FirstItem()
{
    return BGSKeyword_pTypedKeywordsA_7_pBuffer.size == 0 ? 0 : static_cast<BGSKeyword **>(BGSKeyword_pTypedKeywordsA_7_pBuffer.data);
}

static __forceinline BGSKeyword **EndItem()
{
    return BGSKeyword_pTypedKeywordsA_7_pBuffer.size == 0 ? 0 : static_cast<BGSKeyword **>(BGSKeyword_pTypedKeywordsA_7_pBuffer.data) + BGSKeyword_pTypedKeywordsA_7_pBuffer.size;
}

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(BGSKeyword_pTypedKeywordsA_7_pBuffer, &finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BGSKeyword **ppItem = FirstItem();
    BGSKeyword **ppEnd = EndItem();
    for (; ppItem != ppEnd; ++ppItem) {
        if (finder(*ppItem) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5d20
bool ActorUtils::ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !reinterpret_cast<ActorKeywordForm *>(&arActor)->HasKeyword(apKeyword, nullptr)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            TESObjectREFR_RemoveKeyword(arActor, pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword) {
            TESObjectREFR_AddKeyword(arActor, apKeyword);
            BSFixedString name;
            Actor_OnArchetypeChanged(arActor, BSFixedString_ctor_char(name, apKeyword->GetFormEditorID()));
            BSFixedString_dtor(name);
        }
        ActorSounds_UpdateAwakeSound(arActor);
        if (arActor.pCurrentProcess) {
            ArchetypePendingChangeType eChange = ArchetypePendingChangeType(2);
            AIProcess_SetArchetypeChangeType(*arActor.pCurrentProcess, eChange);
        }
        Actor_HandleDefaultAnimationsSwitch(arActor);
        Actor_HandleItemEquip(arActor, false);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_ActorUtils_ChangeAnimArchetype

// @f4 0x140ca5ed0
namespace ns_ActorUtils_ChangeAnimFlavor {
class Actor;
class AIProcess;
class TBO_InstanceData;

class BGSKeyword : public TESForm {};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};

enum ArchetypePendingChangeType : unsigned char {};

class AIProcess {
public:
    void SetArchetypeChangeType(const ArchetypePendingChangeType &aeAnimArchetypeChangeType);
};

// The bases of TESObjectREFR between TESForm (0x20) and IKeywordFormBase (0x50), as one block.
class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();
    unsigned char pad_0008[0x28];
};

class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase {
public:
    void RemoveKeyword(const BGSKeyword *apKeyword);
    void AddKeyword(const BGSKeyword *apKeyword);
};

class Actor : public TESObjectREFR {
public:
    unsigned char pad_0058[0x300 - 0x58];
    AIProcess *pCurrentProcess;
    void HandleDefaultAnimationsSwitch();
    void HandleItemEquip(bool aAllowCulling);
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T *pItem;
        Iterator(T *apItem) : pItem(apItem) {}
        T &operator*() const { return *pItem; }
        Iterator &operator++() { ++pItem; return *this; }
        bool operator!=(const Iterator &arOther) const { return pItem != arOther.pItem; }
    };
    Iterator begin() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data)); }
    Iterator end() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F &arFunctor) const;
};

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> BGSKeyword_pTypedKeywordsA_13_pBuffer;

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && pActor->HasKeyword(apKeyword, 0)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BGSKeyword_pTypedKeywordsA_13_pBuffer.ForEach(finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    for (BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::Iterator it = BGSKeyword_pTypedKeywordsA_13_pBuffer.begin(), itEnd = BGSKeyword_pTypedKeywordsA_13_pBuffer.end(); it != itEnd; ++it) {
        if (finder(*it) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5ed0
bool ActorUtils::ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !arActor.HasKeyword(apKeyword, 0)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            arActor.RemoveKeyword(pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword)
            arActor.AddKeyword(apKeyword);
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetArchetypeChangeType(ArchetypePendingChangeType(1));
        arActor.HandleDefaultAnimationsSwitch();
        arActor.HandleItemEquip(false);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_ActorUtils_ChangeAnimFlavor

// @f4 0x140ca8170
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Form base: the first 58 virtual slots are not used here.
class TESForm
{
public:
    virtual void FormVirtual00();
    virtual void FormVirtual01();
    virtual void FormVirtual02();
    virtual void FormVirtual03();
    virtual void FormVirtual04();
    virtual void FormVirtual05();
    virtual void FormVirtual06();
    virtual void FormVirtual07();
    virtual void FormVirtual08();
    virtual void FormVirtual09();
    virtual void FormVirtual10();
    virtual void FormVirtual11();
    virtual void FormVirtual12();
    virtual void FormVirtual13();
    virtual void FormVirtual14();
    virtual void FormVirtual15();
    virtual void FormVirtual16();
    virtual void FormVirtual17();
    virtual void FormVirtual18();
    virtual void FormVirtual19();
    virtual void FormVirtual20();
    virtual void FormVirtual21();
    virtual void FormVirtual22();
    virtual void FormVirtual23();
    virtual void FormVirtual24();
    virtual void FormVirtual25();
    virtual void FormVirtual26();
    virtual void FormVirtual27();
    virtual void FormVirtual28();
    virtual void FormVirtual29();
    virtual void FormVirtual30();
    virtual void FormVirtual31();
    virtual void FormVirtual32();
    virtual void FormVirtual33();
    virtual void FormVirtual34();
    virtual void FormVirtual35();
    virtual void FormVirtual36();
    virtual void FormVirtual37();
    virtual void FormVirtual38();
    virtual void FormVirtual39();
    virtual void FormVirtual40();
    virtual void FormVirtual41();
    virtual void FormVirtual42();
    virtual void FormVirtual43();
    virtual void FormVirtual44();
    virtual void FormVirtual45();
    virtual void FormVirtual46();
    virtual void FormVirtual47();
    virtual void FormVirtual48();
    virtual void FormVirtual49();
    virtual void FormVirtual50();
    virtual void FormVirtual51();
    virtual void FormVirtual52();
    virtual void FormVirtual53();
    virtual void FormVirtual54();
    virtual void FormVirtual55();
    virtual void FormVirtual56();
    virtual void FormVirtual57();
    virtual void* GetPrimaryKeywordForm();
};

class BGSKeyword : public TESForm
{
};

// Interface that answers whether a keyword is present.
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apCache) const;
};

// Owner whose keyword form sits at +0x50.
struct KeywordOwner
{
    uint8_t pad00[0x50];
    BGSKeywordForm keywordForm;
};

// The closure that records the first keyword the owner has.
struct FindOwnedKeyword
{
    KeywordOwner* pOwner;
    BGSKeyword** ppFound;

    BSContainer::ForEachResult operator()(BGSKeyword* const& rpKeyword) const
    {
        BGSKeyword* pKeyword = rpKeyword;
        if (pKeyword && pKeyword->GetPrimaryKeywordForm() && pOwner->keywordForm.HasKeyword(pKeyword, 0))
            *ppFound = pKeyword;
        return static_cast<BSContainer::ForEachResult>(*ppFound == 0);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ca8170
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSKeyword*, BSTArrayHeapAllocator>::ForEach<FindOwnedKeyword>(const FindOwnedKeyword& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSKeyword* const& rpKeyword : *this)
    {
        eResult = functor(rpKeyword);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694

// @f4 0x140ca8230
namespace ns_BSTObjectArena_ForEach_lambda_27bc849b {
struct Cls {
    uint8_t unk00[8];
    uint8_t* unk08;
    uint8_t unk10[0x20];
    uint8_t* unk30;
    uint32_t unk38;
};

struct Item {
    void* unk00;
    uint32_t unk08;
};

extern "C" int BSTObjectArena_ForEach_lambda_27bc849b(Cls* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    uint32_t esi = self->unk38;
    Item* rdi = reinterpret_cast<Item*>(self->unk30);
    uint8_t* rbp = rbx + 0x200;
    void* r14 = arg;
    if (esi != 0) {
        do {
            void** rcx = *reinterpret_cast<void***>(r14);
            void* rdx = rdi->unk00;
            float xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            void** vtbl = reinterpret_cast<void**>(rcx[0xb]);
            void* obj = reinterpret_cast<uint8_t*>(rcx) + 0x58;
            --esi;
            reinterpret_cast<void(*)(void*, void*, float)>(vtbl[5])(obj, rdx, xmm2);
            rdi = reinterpret_cast<Item*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            if (reinterpret_cast<uint8_t*>(rdi) >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x200);
                if (rbx != nullptr) {
                    rdi = reinterpret_cast<Item*>(rbx);
                    rbp = rbx + 0x200;
                }
            }
        } while (esi != 0);
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_lambda_27bc849b

// @f4 0x140ca8420
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_u_int(Element* element, int flags);
extern int DamageResistanceCollector_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_u_int(element, 0)) {
        return DamageResistanceCollector_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688

// @f4 0x140ca84b0
namespace ns_BGSInventoryList_ForEach_lambda_ba723688 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_ba723688(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_ba723688(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_ba723688

// @f4 0x140ca8500
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_u_int(Element* element, int flags);
extern int lambda_1d0727b0_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_u_int(element, 0)) {
        return lambda_1d0727b0_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb

// @f4 0x140ca8590
namespace ns_BGSInventoryList_ForEach_lambda_bfa7a2eb {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_bfa7a2eb(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_bfa7a2eb(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bfa7a2eb

// @f4 0x140ca85e0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16 {
// src: PC_PDB_2019 0x140ca85e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

extern "C" void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(void* a, void* b);

bool HasIndexedStackActivity(void const*, unsigned int);

class TBO_InstanceData {
public:
    char pad[0x30];
    void* pair;
};

struct ItemVTable {
    char pad[0x2b8];
    TBO_InstanceData* (*getInst)(void* self);
};

class TESBoundObject {
public:
    ItemVTable* vt;
    char pad[0x12];
    unsigned char type;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stackData;
    TBO_InstanceData* GetInstanceData(unsigned int) const;
};

class Functor {
public:
    void* target;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(BSTArrayT<BGSInventoryItem, BSTArrayHeapAllocator> const* self, Functor const& functor)
{
    BGSInventoryItem* it = self->begin();
    BGSInventoryItem* last = self->end();
    for (; it != last; ++it) {
        if (HasIndexedStackActivity(it, 0)) {
            TESBoundObject* obj = it->object;
            void* target = functor.target;
            if (obj && obj->type == 0x1d) {
                TBO_InstanceData* data = it->GetInstanceData(0);
                if (!data) {
                    data = ((ItemVTable*)obj->vt)->getInst(obj);
                }
                if (data) {
                    BGSTypedFormValuePair_ForEachPair_ResistanceCollection(target, data->pair);
                }
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16

// @f4 0x140ca86a0
namespace ns_BGSInventoryList_ForEach_lambda_b7a29f16 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct Collection {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b7a29f16(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_b7a29f16(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b7a29f16

// @f4 0x140ca86f0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_dfefadc8 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_dfefadc8(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_dfefadc8

// @f4 0x140ca8870
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef

// @f4 0x140ca8940
namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector {
// src: PC_PDB_2019 (BGSDamageType, a form of type 0xc)
class BGSDamageType : public TESForm
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// src: PC_PDB_2019 (TESObjectARMO::InstanceData: the damage types with their values at 0x30; other fields assumed)
struct TESObjectARMOInstanceData
{
    char cInstanceData[0x30];
    BSTArray<BSTTuple<BGSDamageType*, unsigned int> >* pDamageTypes;   // 0x30
};

namespace
{
    // src: PC_PDB_2019 (DamageResistanceCollector: sums the values of the damage types; fields assumed)
    struct DamageResistanceCollector
    {
        void operator()(const BGSDamageType* apDamageType, unsigned int auiValue)
        {
            if (apDamageType->cFormType == 0xc)   // a damage type
                fResistance += auiValue;
        }

        void* pUnknown00;
        float fResistance;   // 0x08
    };
}

namespace
{
    // Passes an entry to the caller's functor when it has a damage type and a value.
    template <class F>
    struct DamageTypeVisitor
    {
        explicit DamageTypeVisitor(F& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const BSTTuple<BGSDamageType*, unsigned int>& arEntry)
        {
            BGSDamageType* const pDamageType = arEntry.first;
            const unsigned int uiValue = arEntry.second;
            if (pDamageType && uiValue)
                rFunctor(pDamageType, uiValue);
            return BSContainer::Continue;
        }

        F& rFunctor;
    };
}

// TESObjectARMO::InstanceData::ForEachDamageType<DamageResistanceCollector> (the instance data is its first
// parameter): passes each damage type that has a value to the functor.
// src: PC_PDB_2019 0x140ca8940
void TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector(const TESObjectARMOInstanceData* apInstanceData, DamageResistanceCollector& arFunc)
{
    if (apInstanceData->pDamageTypes)
    {
        DamageTypeVisitor<DamageResistanceCollector> kVisitor(arFunc);
        apInstanceData->pDamageTypes->ForEach(kVisitor);
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector

// @f4 0x140ca89b0
namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_ResistanceCollection {
struct Obj {
    char m_pad_0[0x30];
    void* m_v;
};

extern "C" void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(unsigned __int64, void*);
void TESObjectARMO_InstanceData_ForEachDamageType_ResistanceCollection(Obj* self, unsigned __int64 a) { BGSTypedFormValuePair_ForEachPair_ResistanceCollection(a, self->m_v); }
}   // namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_ResistanceCollection

// @f4 0x140ca89c0
namespace ns_TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector {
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
struct Entry140ca89c0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry140ca89c0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry140ca89c0* Begin() { return !count ? 0 : entries; }
    inline Entry140ca89c0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry140ca89c0* entry, void* filter) throw();
uint32_t DamageResistanceCollector_operator_call(EntryVisitor* visitor, Entry140ca89c0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry140ca89c0* p; } it;
    it.p = list->Begin();
    Entry140ca89c0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (DamageResistanceCollector_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector

// @f4 0x140ca8a70
namespace ns_TESObjectREFR_ForEachEquippedItem_ResistanceCollection {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachEquippedItem_ResistanceCollection(TESObjectREFR_ForEachEquippedItem_FindEquippedObjFunctor_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_ResistanceCollection

// @f4 0x140ca8ac0
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_1d0727b0 {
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
struct Entry140ca8ac0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    Entry140ca8ac0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline Entry140ca8ac0* Begin() { return !count ? 0 : entries; }
    inline Entry140ca8ac0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_u_int(Entry140ca8ac0* entry, void* filter) throw();
uint32_t lambda_1d0727b0_operator_call(EntryVisitor* visitor, Entry140ca8ac0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { Entry140ca8ac0* p; } it;
    it.p = list->Begin();
    Entry140ca8ac0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_u_int(it.p, 0)) {
            if (lambda_1d0727b0_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_1d0727b0

// @f4 0x140ca8c40
namespace ns_AIProcess_ForEachEquippedWeapon_lambda_40e92ce6 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_ee49d3d5(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_40e92ce6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_ee49d3d5(process, 0x2b, &slot);
}
}   // namespace ns_AIProcess_ForEachEquippedWeapon_lambda_40e92ce6

// @f4 0x140ca8c60
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3150f22a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_3150f22a_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_3150f22a(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_3150f22a_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3150f22a

// @f4 0x140ca8d60
namespace ns_BGSTypedFormValuePair_ForEachPair_ResistanceCollection {
extern "C" int ResistanceCollection_operator_call_TESForm_u_int(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ResistanceCollection_operator_call_TESForm_u_int(self, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_ResistanceCollection

// @f4 0x140ca8dd0
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Owner
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda
{
    Owner* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(const Lambda& arFunc, const PairArray<SharedVal>* apArray)
{
    if (apArray)
    {
        for (SharedVal* it = apArray->begin(), *last = apArray->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d

// @f4 0x140ca8e90
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff {
// src: PC_PDB_2019 0x140ca8e90
struct PairVal { void* form; uint32_t value; };
template <class T, class Alloc> struct BSTArray { T* data; uint64_t _pad; uint32_t size; };
struct Lambda { void* p0; void* p8; };
struct FormHeader { char _pad[0x1a]; unsigned char formType; };
extern "C" { extern const float real_3f800000; extern const float real_bf800000; }
struct Range { PairVal* it; PairVal* end; };

// The target's indirect call takes four arguments: this(+0x58), 1, the form
// pointer, and the scaled value -- form lands in r8 and the float in xmm3.
void BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(Lambda const& arFunc, BSTArray<PairVal, BSTArrayHeapAllocator> const* apPairs)
{
    if (!apPairs) return;
    Range r; r.end = 0; r.it = r.end;
    if (apPairs->size) { r.it = apPairs->data; r.end = r.it + apPairs->size; }
    PairVal* it = r.it; PairVal* end = r.end;
    if (it != end) {
        float f0 = real_3f800000; float f1 = real_bf800000;
        do {
            void* form = it->form;
            uint32_t value = it->value;
            if (form && ((FormHeader*)form)->formType == 0x62 && value)
            {
                bool flag = *(unsigned char*)arFunc.p8 != 0;
                float factor = flag ? f0 : f1;
                void* obj = arFunc.p0;
                void** vtable = *(void***)((char*)obj + 0x58);
                float scaled = (float)value * factor;
                ((void (__fastcall *)(void*, int, void*, float))vtable[6])((char*)obj + 0x58, 1, form, scaled);
            }
            it = it + 1;
        } while (it != end);
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff

// @f4 0x140ca8f50
namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_821a44ef {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_lambda_821a44ef(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(a, Tag(), b);
}
}   // namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_821a44ef

// @f4 0x140ca8fc0
namespace ns_BSTScatterTableKernel_GetAt_ActorUtils {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_ActorUtils(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ActorUtils

// @f4 0x140ca9030
namespace ns_BSTScatterTableBase_KillTable_void_BGSDamageType_int_bool {
// BSTScatterTableBase_KillTable_void_BGSDamageType_int_bool: clears a hash table: runs a_destroy on every used entry and marks it free;
// with a_release, also returns the entry block to the allocator and forgets it. The free
// counts are reset to the capacity.

struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

typedef void (*EntryDestroy)(void* a_key, void* a_value);

void ScrapHeap_Deallocate(void* a_allocator, TableEntry* a_entries);

struct ClearableTable
{
    void BSTScatterTableBase_KillTable_void_BGSDamageType_int_bool(EntryDestroy a_destroy, bool a_release);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    unsigned char pad10[0x8];
    void* allocator;
    TableEntry* entries;
};

void ClearableTable::BSTScatterTableBase_KillTable_void_BGSDamageType_int_bool(EntryDestroy a_destroy, bool a_release)
{
    TableEntry* entry = entries;
    if (entry) {
        unsigned int remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BGSDamageType_int_bool

// @f4 0x140ca90d0
namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectARMO_InstanceData {
// Runs the visitor over the object's sub-record.  src: reasoned name
extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(void* aContext, void* aObject);

// Runs the visitor with the argument as its context.
// src: reasoned name
void ActorUtils_ModifyActorValueProperties_TESObjectARMO_InstanceData(void* a1, void* a2, unsigned char a3)
{
    if (a2 == NULL)
        return;

    void* context[2];
    context[0] = a1;
    context[1] = (void*)&a3;
    BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(context, *(void**)((char*)a2 + 0x38));
}
}   // namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectARMO_InstanceData

// @f4 0x140ca9110
namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectWEAP_InstanceData {
struct A2
{
    uint8_t m_auGap00[0xb8];
    void*   m_pFieldB8;
};

struct Ctx
{
    void*    m_pA1;
    uint8_t* m_pA3;
};

extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(void* ctx, void* arg);

void ActorUtils_ModifyActorValueProperties_TESObjectWEAP_InstanceData(void* a1, A2* a2, uint8_t a3)
{
    if (!a2)
        return;
    Ctx ctx;
    ctx.m_pA1 = a1;
    ctx.m_pA3 = &a3;
    BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(&ctx, a2->m_pFieldB8);
}
}   // namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectWEAP_InstanceData

// @f4 0x140ca9150
namespace ns_BSTScatterTableKernel_SetAt_ActorUtils {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_ActorUtils(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_ActorUtils(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ActorUtils(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ActorUtils

// @f4 0x140ca92c0
namespace ns_BSTScatterTableBase_SetAtImpl_ActorUtils {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_ActorUtils(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_ActorUtils(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_ActorUtils(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ActorUtils(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_ActorUtils(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ActorUtils

// @f4 0x140ca9380
namespace ns_BSTDefaultScrapScatterTable_BGSDamageType_int_ctor {
extern const char BSTScatterTableKernel_deadbeef_207[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BGSDamageType_int_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_207;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSDamageType_int_ctor

// @f4 0x140ca93e0
namespace ns_BSTHashMapBase_ctor_ActorUtils {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_207;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_ActorUtils(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_207;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_ActorUtils

// @f4 0x140ca9440
namespace ns_BSTObjectArena_ctor_ActorUtils {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_ActorUtils(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_ActorUtils

// @f4 0x140ca9480
namespace ns_BSTScatterTableBase_ctor_ActorUtils {
extern const char BSTScatterTableKernel_deadbeef_207[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_ActorUtils(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_207;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_ActorUtils

// @f4 0x140ca9540
namespace ns_BSTScatterTableScrapAllocator_ctor_ActorUtils {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ActorUtils(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ActorUtils

// @f4 0x140ca9580
namespace ns_BSTScrapHashMap_BGSDamageType_int_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_207;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BGSDamageType_int_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_207;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BGSDamageType_int_ctor

// @f4 0x140ca9600
namespace ns_DamageResistanceCollector_ctor {
void TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DamageResistanceCollector_ctor(char* arg0, char* arg1, char* arg2)
{
    *reinterpret_cast<char**>(arg0) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x300));
    if (value1 != 0) {
        TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector(arg1, arg0);
    }
    return arg0;
}
}   // namespace ns_DamageResistanceCollector_ctor

// @f4 0x140ca9780
namespace ns_BSTObjectArena_dtor_ActorUtils {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_ActorUtils(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_ActorUtils

// @f4 0x140ca98a0
namespace ns_BSTScatterTableBase_dtor_ActorUtils {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSDamageType_int(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_ActorUtils(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSDamageType_int(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ActorUtils

// @f4 0x140ca9a60
namespace ns_DamageResistanceCollector_operator_call {
extern "C" bool TESObjectARMO_Protects(void* self, void* a, int b);
extern "C" void* BGSInventoryItem_GetInstanceData(void* self, int a);
extern "C" void TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector(void* self, void* a);

struct Cls {
    void* unk00;
    float unk08;
};

struct Sub {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2a4 - 0x1b];
    uint16_t unk2a4;
};

struct Inner {
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" int DamageResistanceCollector_operator_call(Cls* self, void** value)
{
    Sub* sub = static_cast<Sub*>(*value);
    if (sub != nullptr && sub->unk1a == 0x1d) {
        if (TESObjectARMO_Protects(sub, self->unk00, 0)) {
            Inner* inner = static_cast<Inner*>(BGSInventoryItem_GetInstanceData(value, 0));
            uint16_t v;
            if (inner != nullptr) {
                v = inner->unk54;
            } else {
                v = sub->unk2a4;
            }
            float f = static_cast<float>(static_cast<int>(v));
            f = f + self->unk08;
            self->unk08 = f;
            if (inner != nullptr) {
                TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector(inner, self);
            }
        }
    }
    return 1;
}
}   // namespace ns_DamageResistanceCollector_operator_call

// @f4 0x140ca9b20
namespace ns_ResistanceCollection_operator_call_BGSInventoryItem {
struct Armor;
struct ArmorInstance;
struct ArmorVisitor;
struct ArmorData;

struct ArmorDispatch
{
    void (*operations[0x2b8 / sizeof(void*)])();
    ArmorInstance* (*getDefaultInstance)(Armor* armor);
};

struct Armor
{
    const ArmorDispatch* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ArmorInstance
{
    uint8_t instanceState[0x30];
    ArmorData* armorData;
};

struct InventoryEntry
{
    Armor* form;
};

ArmorInstance* BGSInventoryItem_GetInstanceData(const InventoryEntry* entry, uint32_t stackIndex);
void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(ArmorVisitor* visitor, ArmorData* armorData);

uint32_t ResistanceCollection_operator_call_BGSInventoryItem(ArmorVisitor* visitor, const InventoryEntry* entry)
{
    Armor* armor = entry->form;
    if (armor && armor->formType == 0x1d)
    {
        ArmorInstance* instance = BGSInventoryItem_GetInstanceData(entry, 0);
        if (!instance)
            instance = armor->dispatch->getDefaultInstance(armor);
        if (instance)
            BGSTypedFormValuePair_ForEachPair_ResistanceCollection(visitor, instance->armorData);
    }
    return 1;
}
}   // namespace ns_ResistanceCollection_operator_call_BGSInventoryItem

// @f4 0x140ca9b80
namespace ns_ResistanceCollection_operator_call_TESForm_u_int {
// src: PC_PDB_2019 return type, with enumerator names inferred from callback behavior.
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class Actor;
class BGSDamageType;
class ScrapHeap;

// src: reasoned layout from the scatter table lookup and PC_PDB_2019 SetAt signature.
struct ScatterEntry
{
    BGSDamageType const* key;
    int value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScatterEntry* sentinel;
    ScrapHeap* scrapHeap;
    ScatterEntry* entries;

    struct NoOpPreviousValueFunctor {};

    ScatterEntry const* GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const;
    void SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value);
};

// src: PC_PDB_2019 scatter table lookup and insertion names.
inline ScatterEntry const* ScatterTable::GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const
{
    if (!buffer)
        return nullptr;

    const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
    ScatterEntry const* entry = &buffer[index];
    // Q14: Keep the lookup result separate from the chain cursor.
    ScatterEntry const* found = nullptr;
    if (entry && entry->next)
    {
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
    }
    return found;
}

namespace
{
// src: PC_PDB_2019 0x140ca9670 and 0x140ca9b80, with member names inferred from use.
class ResistanceCollection
{
public:
    BSContainer::ForEachResult operator()(TESForm const* apForm, unsigned int auiValue) const;

private:
    Actor const* actor;
    mutable ScatterTable resistances;
};
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}
bool BSTScatterTableKernel_SetAt_ActorUtils(ScatterTable* table, ScatterEntry* entries, unsigned int hash,
                   BGSDamageType const* const& key, int const& value,
                   ScatterTable::NoOpPreviousValueFunctor& previousValue);
void BSTScatterTableBase_Rehash_ActorUtils(ScatterTable* table);

// src: PC_PDB_2019 scatter table hash policy name.
inline unsigned int Hash(TESForm const* form)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(form), 0);
    return hash;
}

inline void ScatterTable::SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value)
{
    NoOpPreviousValueFunctor previousValue;
    while (!BSTScatterTableKernel_SetAt_ActorUtils(this, entries, hash, key, value, previousValue))
        BSTScatterTableBase_Rehash_ActorUtils(this);
}

// src: PC_PDB_2019 0x140ca9b80
BSContainer::ForEachResult ResistanceCollection::operator()(TESForm const* apForm, unsigned int auiValue) const
{
    // src: modding community form type identifier for BGSDamageType.
    const unsigned char damageTypeForm = 0x0c;
    if (apForm && auiValue && apForm->cFormType == damageTypeForm)
    {
        ScatterTable* table = &resistances;
        BGSDamageType const* const pdamageType = reinterpret_cast<BGSDamageType const*>(apForm);
        int resistance = 0;
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apForm), 0);

            ScatterEntry const* found = table->GetAt(table->entries, hash, apForm);
            if (found)
                resistance = found->value;
        }

        const int value = resistance + static_cast<int>(auiValue);
        const unsigned int insertHash = Hash(apForm);
        table->SetAt(insertHash, pdamageType, value);
    }

    return BSContainer::kContinue;
}
}   // namespace ns_ResistanceCollection_operator_call_TESForm_u_int

// @f4 0x140ca9cc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ActorUtils {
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

void* BSTScatterTableEntry_scalar_deleting_dtor_ActorUtils(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ActorUtils

// @f4 0x140ca9db0
namespace ns_BSTObjectArena_Clear_ActorUtils {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_ActorUtils(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ActorUtils

// @f4 0x140ca9f00
namespace ns_BSTObjectArena_ClearFront_ActorUtils {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<ActorValueInfo&,float> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleActorValueInfoFloatItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleActorValueInfoFloatItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleActorValueInfoFloatItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_ActorUtils

// @f4 0x140ca9f90
namespace ns_BGSEquipSlot_ConditionRequired {
class ActorValueInfo;
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this function reads.
class BGSEquipSlot {
public:
    bool ConditionRequired(const ActorValueInfo* apActorValue) const;

    uint8_t pad00[0x20];
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> kParentSlots;   // 0x20
    uint32_t uiFlags;                                              // 0x38
    const ActorValueInfo* pConditionActorValue;                    // 0x40
};

// src: PC_PDB_2019 (functor roles).  Reasoned: the base-slot walk skips parents of slots flagged 0x2.
struct CheckSlotFunctor {
    bool operator()(const BGSEquipSlot* apSlot) const { return !((apSlot->uiFlags >> 1) & 1); }
};

struct ConditionSlotFunctor {
    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        return apSlot->pConditionActorValue != rpActorValue ? BSContainer::kContinue : BSContainer::kStop;
    }
    const ActorValueInfo* const& rpActorValue;
};

// The out-of-line instance of BGSEquipSlot::ForEachBaseSlot for these two functors.
extern BSContainer::ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit);

inline BSContainer::ForEachResult ForEachParent(const BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>& arSlots, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BGSEquipSlot* const* ppSlot = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data);
    BGSEquipSlot* const* ppEnd = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data) + arSlots.size;
    for (; ppSlot != ppEnd; ++ppSlot) {
        eResult = BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(*ppSlot, arCheck, arVisit);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

inline BSContainer::ForEachResult ForEachBaseSlot(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    if (apSlot->kParentSlots.size != 0) {
        if (!arCheck(apSlot)) {
            return BSContainer::kContinue;
        }
        return ForEachParent(apSlot->kParentSlots, arCheck, arVisit);
    }
    return arVisit(apSlot);
}

// src: PC_PDB_2019 0x140ca9f90
bool BGSEquipSlot::ConditionRequired(const ActorValueInfo* apActorValue) const {
    const ConditionSlotFunctor kVisit = {apActorValue};
    const CheckSlotFunctor kCheck = {};
    return ForEachBaseSlot(this, kCheck, kVisit) == BSContainer::kStop;
}
}   // namespace ns_BGSEquipSlot_ConditionRequired

// @f4 0x142a9ad90
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils

// @f4 0x142a9adc0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorUtils

// @f4 0x142a9add0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils

// @f4 0x142a9ade0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2

// @f4 0x142a9adf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3

// @f4 0x142a9ae00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4

// @f4 0x142a9ae10
namespace ns_init_DEG_15_ActorUtils {
extern float DEG_1_ActorUtils;
extern float real_41700000;
extern float DEG_15_ActorUtils;

void init_DEG_15_ActorUtils()
{
	DEG_15_ActorUtils = real_41700000 * DEG_1_ActorUtils;
}
}   // namespace ns_init_DEG_15_ActorUtils

// @f4 0x142a9ae30
namespace ns_init_DEG_1_ActorUtils {
extern float DEG_TO_RAD_ActorUtils;
extern float DEG_1_ActorUtils;

void init_DEG_1_ActorUtils()
{
    DEG_1_ActorUtils = DEG_TO_RAD_ActorUtils;
}
}   // namespace ns_init_DEG_1_ActorUtils

// @f4 0x142a9ae50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorUtils {
extern unsigned char EmptyIdentifierSC_ActorUtils[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorUtils()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_ActorUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorUtils

// @f4 0x142a9ae60
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorUtils {
extern float fHk2BSScaleSC_ActorUtils;
extern float fBS2HkScaleSC_ActorUtils;

float init_bhkConvert_fBS2HkScaleSC_ActorUtils()
{
    fBS2HkScaleSC_ActorUtils = 1.0f / fHk2BSScaleSC_ActorUtils;
    return 1.0f / fHk2BSScaleSC_ActorUtils;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorUtils

// @f4 0x142a9ae80
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorUtils {
extern float DEG_15_ActorUtils;
extern float fMaxAngleToConsiderForwardC_ActorUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorUtils()
{
    fMaxAngleToConsiderForwardC_ActorUtils = DEG_15_ActorUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorUtils

// @f4 0x142a9aea0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils {
extern float DEG_15_ActorUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils = DEG_15_ActorUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils

// @f4 0x142a9aec0
namespace ns_init_Movement_Constants_fSmallAngleS_ActorUtils {
extern float DEG_1_ActorUtils;
extern float fSmallAngleS_ActorUtils;

void init_Movement_Constants_fSmallAngleS_ActorUtils()
{
    fSmallAngleS_ActorUtils = DEG_1_ActorUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorUtils

// @f4 0x142a9aee0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorUtils {
extern float DEG_1_ActorUtils;
extern float fSmallAngleSpeedS_ActorUtils;

void init_Movement_Constants_fSmallAngleSpeedS_ActorUtils()
{
    fSmallAngleSpeedS_ActorUtils = DEG_1_ActorUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorUtils

// @f4 0x142a9afe0
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorUtils {
extern float fBS2HkScaleSC_ActorUtils;
extern float vBS2HkScaleSC_ActorUtils;
extern float vBS2HkScaleSC_m128_f32_1_ActorUtils;
extern float vBS2HkScaleSC_m128_f32_2_ActorUtils;

void init_bhkConvert_vBS2HkScaleSC_ActorUtils()
{
	vBS2HkScaleSC_ActorUtils = fBS2HkScaleSC_ActorUtils;
	vBS2HkScaleSC_m128_f32_1_ActorUtils = fBS2HkScaleSC_ActorUtils;
	vBS2HkScaleSC_m128_f32_2_ActorUtils = fBS2HkScaleSC_ActorUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorUtils

// @f4 0x142a9b010
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorUtils {
extern float fHk2BSScaleSC_ActorUtils;
extern float vHk2BSScaleSC_ActorUtils;
extern float vHk2BSScaleSC_m128_f32_1_ActorUtils;
extern float vHk2BSScaleSC_m128_f32_2_ActorUtils;

void init_bhkConvert_vHk2BSScaleSC_ActorUtils()
{
	vHk2BSScaleSC_ActorUtils = fHk2BSScaleSC_ActorUtils;
	vHk2BSScaleSC_m128_f32_1_ActorUtils = fHk2BSScaleSC_ActorUtils;
	vHk2BSScaleSC_m128_f32_2_ActorUtils = fHk2BSScaleSC_ActorUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorUtils

// @f4 0x142bd7420
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils

// @f4 0x142bd7480
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils

// @f4 0x142bd7490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_2

// @f4 0x142bd74a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_3

// @f4 0x142bd74b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ActorUtils_4

// @f4 0x142bd74c0
namespace ns_atexit_fVertibirdAvoidNodeSizeS {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fVertibirdAvoidNodeSize" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fVertibirdAvoidNodeSizeS;

void SettingDestructor_fVertibirdAvoidNodeSize()
{
    fVertibirdAvoidNodeSizeS = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fVertibirdAvoidNodeSizeS);

    Setting_dtor(&fVertibirdAvoidNodeSizeS);
}
}   // namespace ns_atexit_fVertibirdAvoidNodeSizeS

// @f4 0x142bd7500
namespace ns_atexit_fVertibirdAvoidNodeSpacingS {
class INISettingCollection {
public:
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void RegisterSetting(void* setting) = 0;
};

template <class Collection>
class SettingT {
public:
    SettingT() {}
    virtual void Reserved00();
};

extern SettingT<INISettingCollection> fVertibirdAvoidNodeSpacingS;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* object);

void atexit_fVertibirdAvoidNodeSpacingS() {
    new (&fVertibirdAvoidNodeSpacingS) SettingT<INISettingCollection>();
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->RegisterSetting(&fVertibirdAvoidNodeSpacingS);
    return Setting_dtor(&fVertibirdAvoidNodeSpacingS);
}
}   // namespace ns_atexit_fVertibirdAvoidNodeSpacingS
