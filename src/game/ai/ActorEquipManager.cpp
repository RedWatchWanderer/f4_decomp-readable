// Functions of game/ai/ActorEquipManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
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

// @f4 0x140e1b9b0
namespace ns_ActorEquipManager_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_3917b636_operator_call

// @f4 0x140e1ba00
namespace ns_ActorEquipManager_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ActorEquipManager_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_4b841932_operator_call

// @f4 0x140e1ba50
namespace ns_ObjectEquipParams_SaveGame {
struct Object
{
    uint32_t unk00;
    uint32_t unk04;
    void*    unk08;
    void*    unk10;
    uint8_t  unk18;
    uint8_t  unk19;
    uint8_t  unk1a;
    uint8_t  unk1b;
    uint8_t  unk1c;
    uint8_t  unk1d;
};

void BGSSaveGameBuffer_SaveFormID_TESForm(void* writer, const void* value, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

struct Writer
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;
    uint32_t capacity;
    uint32_t used;
};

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

void ObjectEquipParams_SaveGame(Object* location, Writer* writer)
{
    WriterU32(writer, location->unk04);
    BGSSaveGameBuffer_SaveFormID_TESForm(writer, location->unk08, false);
    BGSSaveGameBuffer_SaveFormID_TESForm(writer, location->unk10, false);
    WriterByte(writer, location->unk18);
    WriterByte(writer, location->unk19);
    WriterByte(writer, location->unk1a);
    WriterByte(writer, location->unk1b);
    WriterByte(writer, location->unk1d);
}
}   // namespace ns_ObjectEquipParams_SaveGame

// @f4 0x140e1bb80
namespace ns_ObjectEquipParams_LoadGame {
class BGSEquipSlot:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};struct Object{unsigned f0,f4;BGSEquipSlot* p8;BGSEquipSlot* p10;unsigned char f18,f19,f1a,f1b,f1c,f1d;void ObjectEquipParams_LoadGame(Buffer*);};
BGSEquipSlot* ReadSlot(Buffer*b){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);return dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(id));}
void Object::ObjectEquipParams_LoadGame(Buffer*b){b->BGSLoadGameBuffer_LoadDataEndian(&f4,4,4);p8=ReadSlot(b);p10=ReadSlot(b);b->BGSLoadGameBuffer_LoadDataEndian(&f18,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f19,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f1a,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f1b,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f1d,1,1);}
}   // namespace ns_ObjectEquipParams_LoadGame

// @f4 0x140e1bf80
namespace ns_ActorEquipManager_EquipSpell_BGSEquipSlot {
class TESForm;
class Actor;
class SpellItem;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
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

struct MagicEquipParams
{
    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bForceEquip;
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

// @f4 0x140e1c040
namespace ns_ActorEquipManager_EquipSpell_MagicSystem {
extern "C" void* Actor_GetMagicEquipSlot(void* self, uint32_t arg);
extern "C" bool ActorEquipManager_EquipSpell_BGSEquipSlot(void* self, void* a, void* b, void* c);

extern "C" bool ActorEquipManager_EquipSpell_MagicSystem(void* self, void* a, void* b, uint32_t arg)
{
    if (a == nullptr || b == nullptr) {
        return true;
    }
    void* r = Actor_GetMagicEquipSlot(a, arg);
    return ActorEquipManager_EquipSpell_BGSEquipSlot(self, a, b, r);
}
}   // namespace ns_ActorEquipManager_EquipSpell_MagicSystem

// @f4 0x140e1c330
namespace ns_ActorEquipManager_UnequipSpell_MagicSystem {
extern "C" void* Actor_GetMagicEquipSlot(void* self, uint32_t index);
extern "C" void ActorEquipManager_UnequipSpell_BGSEquipSlot(void* self, void* a, void* b, void* c);

extern "C" void ActorEquipManager_UnequipSpell_MagicSystem(void* self, void* rdx, void* r8, uint32_t r9d)
{
    if (rdx == nullptr) {
        return;
    }
    if (r8 != nullptr) {
        void* rax = Actor_GetMagicEquipSlot(rdx, r9d);
        ActorEquipManager_UnequipSpell_BGSEquipSlot(self, rdx, r8, rax);
    }
}
}   // namespace ns_ActorEquipManager_UnequipSpell_MagicSystem

// @f4 0x140e1c5e0
namespace ns_ActorEquipManager_UnequipItem {
struct Arg2;
struct Type1_0;

struct Arg2
{
	Type1_0* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Type1_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

void ActorEquipManager_UnequipSpell_BGSEquipSlot(unsigned __int64, unsigned __int64, Type1_0*, unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, Arg2*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void ActorEquipManager_UnequipItem(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned int auiArg3)
{
	if (auiArg1)
	{
	Type1_0* v0 = apArg2->p0;
	if (apArg2->p0->u1a == 0x19)
	{
	unsigned __int64 v1 = apArg2->u10;
	ActorEquipManager_UnequipSpell_BGSEquipSlot(auiArg0, auiArg1, v0, apArg2->u10);
	return;
	}
	unsigned __int64 v2 = apArg2->u10;
	ActorEquipManager_UnequipObject(auiArg0, auiArg1, apArg2, (unsigned int)auiArg3 | 0xffffffff, apArg2->u10, 0xffffffff, (unsigned char)auiArg3, 1, 0, 0, 0);
	}
}
}   // namespace ns_ActorEquipManager_UnequipItem

// @f4 0x140e1c650
namespace ns_ActorEquipManager_UnequipItems {
extern "C" void BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(void* self, void* args);

extern "C" void ActorEquipManager_UnequipItems(void* self, void* a2, void* a3, uint8_t a4)
{
    void* args[3];
    args[0] = self;
    args[1] = &a2;
    args[2] = &a4;
    BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(a3, args);
}
}   // namespace ns_ActorEquipManager_UnequipItems

// @f4 0x140e1cbc0
namespace ns_ActorEquipManager_ToggleEquipSpell {
struct Arg1;
struct Localm18;
class Type2_8;

struct Arg1
{
	char pad00[0x3e8];
	unsigned __int64 a3e8[1];
};

struct Localm18
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void BGSObjectInstance_ctor_TESForm(void*, unsigned __int64, unsigned int);
unsigned __int64 ActorEquipManager_GetDesiredEquipSlot(unsigned __int64, Arg1*, void*);
unsigned int Actor_GetMagicCastingSource_BGSEquipSlot(Arg1*, unsigned __int64);
unsigned __int64 Actor_GetSelectedSpellPower(Arg1*);
void ActorEquipManager_EquipSpell_BGSEquipSlot(unsigned __int64, Arg1*, unsigned __int64, unsigned __int64);
void ActorEquipManager_UnequipSpell_BGSEquipSlot(unsigned __int64, Arg1*, unsigned __int64, unsigned __int64);

void ActorEquipManager_ToggleEquipSpell(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Localm18 kLocalm18;
	unsigned __int64 v1;
	v1 = auiArg3;
	if (!auiArg3)
	{
	BGSObjectInstance_ctor_TESForm(&kLocalm18, auiArg2, 0);
	unsigned __int64 r1 = ActorEquipManager_GetDesiredEquipSlot(auiArg0, apArg1, &kLocalm18);
	Type2_8* v0 = (Type2_8*)kLocalm18.p8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	v1 = r1;
	}
	unsigned int r3 = Actor_GetMagicCastingSource_BGSEquipSlot(apArg1, v1);
	if (apArg1->a3e8[(int)((unsigned int)r3)] != auiArg2)
	{
	unsigned __int64 r4 = Actor_GetSelectedSpellPower(apArg1);
	if (r4 != auiArg2)
	{
	ActorEquipManager_EquipSpell_BGSEquipSlot(auiArg0, apArg1, auiArg2, v1);
	return;
	}
	}
	ActorEquipManager_UnequipSpell_BGSEquipSlot(auiArg0, apArg1, auiArg2, v1);
}
}   // namespace ns_ActorEquipManager_ToggleEquipSpell

// @f4 0x140e1cc90
namespace ns_ActorEquipManager_IsSlotCurrentlyBeingReplaced {
// src: PC_PDB_2019 0x140e1cc90

class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

class BGSEquipType
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSEquipSlot const* GetEquipSlot(TBO_InstanceData const* apData);

    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
};

class BGSEquipSlot
{
public:
    bool CheckForSlotConflict(BGSEquipSlot const* apOther) const;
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
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apForm);
    BGSEquipSlot const* pSlot = pEquipType ? pEquipType->GetEquipSlot(apData) : nullptr;

    if (pSlotCurrentlyBeingReplaced && pSlotCurrentlyBeingReplaced->CheckForSlotConflict(pSlot))
        return true;

    return false;
}
}   // namespace ns_ActorEquipManager_IsSlotCurrentlyBeingReplaced

// @f4 0x140e1cd00
namespace ns_ActorEquipManager_CanEquip {
class Actor;
class ActorValueInfo;
class BGSKeyword;
class ExtraDataList;
class TBO_InstanceData;

class TESForm {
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
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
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
  virtual void Unk1A();
  virtual void Unk1B();
  virtual void Unk1C();
  virtual void Unk1D();
  virtual void Unk1E();
  virtual void Unk1F();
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
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
  virtual void Unk2D();
  virtual void Unk2E();
  virtual void Unk2F();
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
  virtual void Unk3A();
  virtual void Unk3B();
  virtual void Unk3C();
  virtual void Unk3D();
  virtual void Unk3E();
  virtual void Unk3F();
  virtual void Unk40();
  virtual void Unk41();
  virtual void Unk42();
  virtual void Unk43();
  virtual void Unk44();
  virtual void Unk45();
  virtual void Unk46();
  virtual void Unk47();
  virtual void Unk48();
  virtual void Unk49();
  virtual void Unk4A();
  virtual void Unk4B();
  virtual void Unk4C();
  virtual void Unk4D();
  virtual void Unk4E();
  virtual void Unk4F();
  virtual void Unk50();
  virtual void Unk51();
  virtual void Unk52();
  virtual void Unk53();
  virtual void Unk54();
  virtual void Unk55();
  virtual void Unk56();
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
  void *sourceFiles;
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
    signed char type;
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
    long refCount;
    Stack *nextStack;
    ExtraDataList *extra;
    unsigned count;
    unsigned short flags;
    bool IsEquipped() const { return (flags >> 3) & 1; }
    bool HasKeyword(const BGSKeyword *apKeyword,
                    const BGSKeywordForm *apBaseKeywords) const throw();
  };
  TESBoundObject *object;
  Stack *stackData;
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
    unsigned id;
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
    kOK,
    kFail,
    kMiscFlagged,
    kNeedPowerArmor,
    kPowerArmorBlocked,
    kEquipped,
    kBroken,
    kKeyword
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
  CanEquipResult result = kOK;
  const BGSInventoryItem *item = BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface->RequestInventoryItem(arhItem.id);
  if (item) {
    const BGSInventoryItem::Stack *stack = item->GetStackAt(auiStackID);
    if (stack && item->object && item->object->GetFormType() != 0x2c) {
      BGSKeywordForm *keywords = BGSKeywordForm::GetFormAsKeywordForm(item->object);
      bool inPowerArmor = PowerArmor::QActorInPowerArmor(arActor);
      if (stack->IsEquipped())
        result = kEquipped;
      else if (ExtraDataList_IsBroken(stack->extra))
        result = kBroken;
      else if (&arActor == TESObjectREFR_pPlayerRefr &&
               stack->HasKeyword(PlayerCannotEquipKeyword_pForm, keywords))
        result = kKeyword;
      TESBoundObject *object = item->object;
      switch (item->object->GetFormType()) {
      case 0x1d: {
        TESObjectARMO *armor = FormCast<TESObjectARMO>(object);
        bool isFrame = stack->HasKeyword(PowerArmor_GetArmorKeyword(), keywords);
        if (!inPowerArmor) {
          if (isFrame)
            result = kNeedPowerArmor;
        } else if (!isFrame) {
          const ActorValueInfo *head = PowerArmor::GetInternalHeadCondition(arActor);
          if (head && armor->Protects(*head, true))
            result = kOK;
          else
            result = kPowerArmorBlocked;
        }
        break;
      }
      case 0x23: {
        TESObjectMISC *misc = FormCast<TESObjectMISC>(object);
        if (misc->GetFormType() == 0x23 && misc->IsFlag7())
          result = kMiscFlagged;
        break;
      }
      case 0x2b: {
        TESObjectWEAP *weapon = FormCast<TESObjectWEAP>(object);
        const TESObjectWEAP::InstanceData *data =
            reinterpret_cast<const TESObjectWEAP::InstanceData *>(
                weapon->GetBaseInstanceData());
        if (inPowerArmor && data && (data->type == -1 || data->type == 0))
          result = kPowerArmorBlocked;
        break;
      }
      case 0x30:
        if (ActorUtils::IsIncorrectHealObject(*object, arActor))
          result = kFail;
        break;
      }
    } else
      result = kFail;
  } else
    result = kFail;
  return result;
}
}   // namespace ns_ActorEquipManager_CanEquip

// @f4 0x140e1cee0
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
    long refCount;
};

class TESForm {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void Unk07() throw();
    virtual void Unk08() throw();
    virtual void Unk09() throw();
    virtual void Unk0A() throw();
    virtual void Unk0B() throw();
    virtual void Unk0C() throw();
    virtual void Unk0D() throw();
    virtual void Unk0E() throw();
    virtual void Unk0F() throw();
    virtual void Unk10() throw();
    virtual void Unk11() throw();
    virtual void Unk12() throw();
    virtual void Unk13() throw();
    virtual void Unk14() throw();
    virtual void Unk15() throw();
    virtual void Unk16() throw();
    virtual void Unk17() throw();
    virtual void Unk18() throw();
    virtual void Unk19() throw();
    virtual void Unk1A() throw();
    virtual void Unk1B() throw();
    virtual void Unk1C() throw();
    virtual void Unk1D() throw();
    virtual void Unk1E() throw();
    virtual void Unk1F() throw();
    virtual void Unk20() throw();
    virtual void Unk21() throw();
    virtual void Unk22() throw();
    virtual void Unk23() throw();
    virtual void Unk24() throw();
    virtual void Unk25() throw();
    virtual void Unk26() throw();
    virtual void Unk27() throw();
    virtual void Unk28() throw();
    virtual void Unk29() throw();
    virtual void Unk2A() throw();
    virtual void Unk2B() throw();
    virtual void Unk2C() throw();
    virtual void Unk2D() throw();
    virtual void Unk2E() throw();
    virtual void Unk2F() throw();
    virtual void Unk30() throw();
    virtual void Unk31() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void Unk34() throw();
    virtual void Unk35() throw();
    virtual void Unk36() throw();
    virtual void Unk37() throw();
    virtual void Unk38() throw();
    virtual void Unk39() throw();
    virtual void Unk3A() throw();
    virtual void Unk3B() throw();
    virtual void Unk3C() throw();
    virtual void Unk3D() throw();
    virtual void Unk3E() throw();
    virtual void Unk3F() throw();
    virtual void Unk40() throw();
    virtual void Unk41() throw();
    virtual void Unk42() throw();
    virtual void Unk43() throw();
    virtual void Unk44() throw();
    virtual void Unk45() throw();
    virtual void Unk46() throw();
    virtual void Unk47() throw();
    virtual void Unk48() throw();
    virtual void Unk49() throw();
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
    ENUM_FORM_ID GetFormType() const throw() { return static_cast<ENUM_FORM_ID>(formType); }

    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class MagicItem : public TESForm {
public:
    virtual MagicSystem::SpellType GetSpellType() const throw();
};
class SpellItem : public MagicItem {};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
};

class BGSEquipSlot : public TESForm {
public:
    struct ParentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        BGSEquipSlot *operator[](unsigned int auiIndex) const throw() { return static_cast<BGSEquipSlot **>(data)[auiIndex]; }
    };
    ParentArray ParentSlotsA;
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
        if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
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
    AIProcess *currentProcess;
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
        BIPED_OBJECT ePipboy = TESObjectREFR_GetShieldObject(apEquipper);
        if (static_cast<TESObjectARMO *>(arItem.pObject)->TestBodyPartByIndex(ePipboy))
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
        if (pSlot->ParentSlotsA.size > 1 && !(pSlot->uiFlags & 1)) {
            const BGSEquipSlot *pEquipSlot = pSlot;
            bool bEmpty = false;
            for (int i = pEquipSlot->ParentSlotsA.size - 1; i >= 0; --i) {
                pSlot = pEquipSlot->ParentSlotsA[i];
                bEmpty = !apEquipper->currentProcess->GetEquippedItem(pSlot).pObject;
                if (bEmpty)
                    break;
            }
            if (!bEmpty || pSlot == pEquipSlot)
                pSlot = pEquipSlot->ParentSlotsA[pEquipSlot->ParentSlotsA.size - 1];
        }
        break;
    }
    return pSlot;
}
}   // namespace ns_ActorEquipManager_GetDesiredEquipSlot

// @f4 0x140e1d070
namespace ns_ActorEquipManager_GetDesiredUnequipSlot {
uint64_t Actor_GetSelectedSpellPower(uint64_t);
uint64_t AIProcess_ForEachEquippedItem_lambda_3891cba9(uint64_t, uint64_t);
uint64_t Actor_GetMagicEquipSlot(uint64_t, uint32_t);

uint64_t ActorEquipManager_GetDesiredUnequipSlot(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = 0;
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = Actor_GetSelectedSpellPower(arg2);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3);
            if (!(callResult1 != value4)) {
                const uint64_t callResult2 = Actor_GetMagicEquipSlot(arg2, 2);
                return callResult2;
            }
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
            localState1.value1 = arg3;
            const uint64_t callResult2 = AIProcess_ForEachEquippedItem_lambda_3891cba9(value5, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value9 = localState2;
            return value9;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_ActorEquipManager_GetDesiredUnequipSlot

// @f4 0x140e1d100
namespace ns_ActorEquipManager_UseObject {
class TESForm;
class BGSKeyword;
class TBO_InstanceData;
class BSFixedString;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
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

struct ObjectEquipParams
{
    uint32_t uiStackID;
    uint32_t uiNumber;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unk008[0x10];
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
    DEFAULT_OBJECT_IDLE_USE_ITEM = 0x2b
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
    uint32_t unk1a8;              // +0x1a8
    uint8_t  unk1ac[0x4];
    TESForm* pItemToUse;          // +0x1b0
    uint8_t  unk1b8[0xe];
    bool     unk1c6;              // +0x1c6
    bool     unk1c7;              // +0x1c7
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
    bool bUsed = false;
    if (apActor && !apActor->DoGetMoveModeBits(0x400))
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arObject.pObject);
        if (pKeywordForm && PlayAnimOnActivateKeyword_pForm && pKeywordForm->HasKeyword(PlayAnimOnActivateKeyword_pForm, arObject.spInstanceData))
        {
            if (apActor == TESObjectREFR_pPlayerRefr &&
                (BSTSingletonSDMBase_pinstanceS_PipboyManager->QPipboyActive() || BSTSingletonSDMBase_pinstanceS_PipboyManager->unk1c6 || BSTSingletonSDMBase_pinstanceS_PipboyManager->unk1c7 || BSTSingletonSDMBase_pinstanceS_PipboyManager->unk1a8 != 0))
            {
                BSTSingletonSDMBase_pinstanceS_PipboyManager->pItemToUse = arObject.pObject;
                bUsed = StimpakObject_pForm != arObject.pObject;
            }
            else
            {
                AIProcess* pProcess = apActor->pCurrentProcess;
                if (pProcess)
                    bUsed = pProcess->FindSpecialIdletoPlay(*apActor, DEFAULT_OBJECT_IDLE_USE_ITEM, (TESBoundObject*)arObject.pObject, 0);
            }

            if (bUsed && apActor == TESObjectREFR_pPlayerRefr)
            {
                BSTSingletonSDMBase_pinstanceS_PipboyManager->PlayPipboyCloseAnim(false);
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFavoritesMenu(), UI_MESSAGE_HIDE);
            }
        }
    }
    return bUsed;
}
}   // namespace ns_ActorEquipManager_UseObject

// @f4 0x140e1d250
namespace ns_ActorEquipManager_RestoreLastOneHandItem {
unsigned char TESObjectREFR_WearingObject(__int64, __int64, int);
int TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
int TESObjectREFR_GetInventoryItemStack(__int64, __int64);
int Actor_GetMagicCastingSource_BGSEquipSlot(__int64, __int64);
void ActorEquipManager_EquipObject(__int64, __int64, __int64, int, int, __int64, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void ActorEquipManager_EquipSpell_MagicSystem(__int64, __int64, __int64, int);

void ActorEquipManager_RestoreLastOneHandItem(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[1]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1043;
    __int64 v1044;
    unsigned char v1049;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1065;
    __int64 v1074;
    __int64 v1075;
    unsigned int v1080;
    unsigned int v1089;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v_w_rsp;
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)((__int64)(a1));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
        v1008 = (__int64)((__int64)(a3));
        v1009 = (__int64)((__int64)(a2));
        v1010 = (__int64)((__int64)(a0));
        if (v1007 != (__int64)0) {
            if ((__int64)(a3) != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1007) + 26) == (unsigned char)25) {
                    v1011 = (__int64)((__int64)(a3));
                    v1012 = (__int64)(v1006);
                    v1017 = (int)Actor_GetMagicCastingSource_BGSEquipSlot((__int64)(v1012), (__int64)(v1011));
                    v1026 = (__int64)(*(__int64*)((char*)(v1009)));
                    v1027 = (__int64)(v1006);
                    v1028 = (unsigned int)(v1017);
                    v1029 = (__int64)(v1010);
                    ActorEquipManager_EquipSpell_MagicSystem((__int64)(v1029), (__int64)(v1027), (__int64)(v1026), (int)((int)(v1028)));
                    goto LCopy;
                }
                if ((__int64)*(__int64*)((char*)(v1006) + 248) != (__int64)0) {
                    v1043 = (unsigned int)((unsigned int)0);
                    v1044 = (__int64)(v1006);
                    v1049 = (unsigned char)TESObjectREFR_WearingObject((__int64)(v1044), (__int64)(v1007), (int)((int)(v1043)));
                    v1058 = (__int64)(*(__int64*)((char*)(v1009)));
                    v1059 = (__int64)(v1006);
                    v1060 = (unsigned int)(v1049);
                    v1065 = (int)TESObjectREFR_GetInventoryObjectCount((__int64)(v1059), (__int64)(v1058));
                    if ((int)(v1065) > (int)0) {
                        if ((unsigned char)(v1060) != (unsigned char)0) {
                            if ((int)(v1065) <= (int)1) goto LocalL;
                        }
                        v1074 = (__int64)(v1009);
                        v1075 = (__int64)(v1006);
                        v1080 = (int)TESObjectREFR_GetInventoryItemStack((__int64)(v1075), (__int64)(v1074));
                        v1089 = (unsigned int)((unsigned int)0);
                        v1090 = (__int64)(v1009);
                        v1091 = (unsigned int)((v1080 == (unsigned int)(-1)) ? v1089 : v1080);
                        v1092 = (__int64)(v1006);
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

// @f4 0x140e1d370
namespace ns_ActorEquipManager_lambda_78001456_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorEquipManager_lambda_78001456_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_78001456_operator_call

// @f4 0x140e1d3a0
namespace ns_ActorEquipManager_lambda_3de4ed3c_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorEquipManager_lambda_3de4ed3c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_3de4ed3c_operator_call

// @f4 0x140e1d410
namespace ns_ActorEquipManager_lambda_cc268e97_operator_call {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint64_t);

uint64_t ActorEquipManager_lambda_cc268e97_operator_call(uint64_t *argument1,int64_t *argument2)

{
  char value1;

  if (*argument2 == *(int64_t *)*argument1) {
    value1 = (char)(BGSInventoryItem_IsEquipped_uint((uint64_t)(argument2),(uint64_t)(0)));
    if (value1 != '\0') {
      (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)argument1[1] + 0x390)))((uint64_t)(*(int64_t **)argument1[1]), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(*(uint8_t *)argument1[2]));
      return 0;
    }
  }
  return 1;
}
}   // namespace ns_ActorEquipManager_lambda_cc268e97_operator_call

// @f4 0x140e1d480
namespace ns_ActorEquipManager_lambda_bcb6ee27_operator_call {
struct ActorEquipManager_lambda_bcb6ee27_operator_call_A;
struct ActorEquipManager_lambda_bcb6ee27_operator_call_Item
{
    uint8_t unk00[0x10];
    void*   value; // 0x10
};
bool TESObjectREFR_CanUnequipObject(ActorEquipManager_lambda_bcb6ee27_operator_call_A* a, ActorEquipManager_lambda_bcb6ee27_operator_call_Item* item, void* value);

// Reasoned: predicate; whether the item (with its value at 0x10) matches.
int32_t ActorEquipManager_lambda_bcb6ee27_operator_call(ActorEquipManager_lambda_bcb6ee27_operator_call_A*** a, ActorEquipManager_lambda_bcb6ee27_operator_call_Item* item)
{
    return TESObjectREFR_CanUnequipObject(**a, item, item->value) != 0;
}
}   // namespace ns_ActorEquipManager_lambda_bcb6ee27_operator_call

// @f4 0x140e1d4d0
namespace ns_ActorEquipManager_lambda_3a54c598_operator_call {
// addr: 0x140e1d4d0
// src: public symbols PC_PDB_2019 0x140e1d4d0 (lambda operator() taking arEquippedItem)

struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct BGSObjectInstance
{
    TESForm* object;  // 0x00
    void* instanceData;         // 0x08
};

struct EquippedItem
{
    BGSObjectInstance item;  // 0x00
    const void* equipSlot;             // 0x10
};

struct Closure
{
    void* equipManager;   // 0x00
    void** actor;         // 0x08
    bool* queueUnequip;   // 0x10
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// ActorEquipManager::UnequipSpell
extern void ActorEquipManager_UnequipSpell_BGSEquipSlot(void* equipManager, void* actor, void* spell, const void* slot);
// ActorEquipManager::UnequipObject
extern bool ActorEquipManager_UnequipObject(void* equipManager, void* actor, const BGSObjectInstance& object, uint32_t number, const void* slot, uint32_t stackID, bool queueUnequip, bool forceUnequip, bool playSounds, bool applyNow, const void* slotBeingReplaced);

ForEachResult ActorEquipManager_lambda_3a54c598_operator_call(const Closure* closure, const EquippedItem& arEquippedItem)
{
    bool queueUnequip = *closure->queueUnequip;
    void* actor = *closure->actor;
    void* equipManager = closure->equipManager;
    if (actor) {
        if (arEquippedItem.item.object->formType == 0x19) {
            ActorEquipManager_UnequipSpell_BGSEquipSlot(equipManager, actor, arEquippedItem.item.object, arEquippedItem.equipSlot);
        } else {
            ActorEquipManager_UnequipObject(equipManager, actor, arEquippedItem.item, 0xffffffff, arEquippedItem.equipSlot, 0xffffffff, queueUnequip, true, false, false, 0);
        }
    }
    return kContinue;
}
}   // namespace ns_ActorEquipManager_lambda_3a54c598_operator_call

// @f4 0x140e1d580
namespace ns_ActorEquipManager_lambda_33b29fcc_operator_call {
// The object holding the pointer-to-pointer and the counter pointer.  src: reasoned name
struct Object
{
    void** field0;   // +0x00
    int*   field8;   // +0x08
};

// Tests the argument against the stored pointer.  src: reasoned name
extern "C" bool BGSInventoryItem_Stack_operator_eq(void* arg2, void* p);

// Returns the negated result and counts failures.  src: reasoned name
int ActorEquipManager_lambda_33b29fcc_operator_call(Object* self, void* arg2)
{
    void* p = *self->field0;
    bool ok = BGSInventoryItem_Stack_operator_eq(arg2, p);
    if (!ok)
        ++*self->field8;
    return !ok;
}
}   // namespace ns_ActorEquipManager_lambda_33b29fcc_operator_call

// @f4 0x140e1d5f0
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
	Type2_28* v0 = apThis->p28;
	unsigned __int64 r0 = BGSEquipSlot_GetBaseSlot(apThis->p20->u0);
	ActorEquipManager_UnequipObject(apThis->u0, apThis->p8->u0, apThis->u10, apThis->p18->u0, r0, 0xffffffff, (unsigned char)v0->u0, 0, 1, 0, 0);
	return 1;
}
}   // namespace ns_ActorEquipManager_lambda_919b325d_operator_call

// @f4 0x140e1d6d0
namespace ns_ActorEquipManager_DoEquip {
struct Arg3;
struct Arg2;
struct Type2_0;
struct Local10;
class Type4_8;

struct Arg3
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned char u18;
};

struct Arg2
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local10
{
	char pad00[0x8];
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void Actor_QueueEquipObject(unsigned __int64, Type2_0*, Arg3*);
void Actor_EquipObject(unsigned __int64, Arg2*, Arg3*);
unsigned int Actor_GetMagicCastingSource_BGSEquipSlot(unsigned __int64, unsigned __int64);
void Actor_SetSelectedSpell(unsigned __int64, unsigned int, Type2_0*);
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
void SendUIMessage_SendInventoryUpdateMessage(unsigned __int64, Type2_0*);

void ActorEquipManager_DoEquip(void*, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	if (apArg3->u18)
	{
	Actor_QueueEquipObject(auiArg1, apArg2->p0, apArg3);
	}
	else
	{
	Actor_EquipObject(auiArg1, apArg2, apArg3);
	}
	if (apArg2->p0->u1a == 0x1a)
	{
	unsigned __int64 v0 = apArg3->u8;
	if (v0)
	{
	unsigned int r2 = Actor_GetMagicCastingSource_BGSEquipSlot(auiArg1, v0);
	Actor_SetSelectedSpell(auiArg1, (unsigned int)r2, apArg2->p0);
	}
	}
	Type2_0* v1 = apArg2->p0;
	unsigned __int64 r4 = TESObjectREFR_GetHandle(auiArg1, &kLocal10);
	SendUIMessage_SendInventoryUpdateMessage(r4, v1);
	}
	Type4_8* v2 = apArg2->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
}
}   // namespace ns_ActorEquipManager_DoEquip

// @f4 0x140e1d850
namespace ns_ActorEquipManager_DoEquip_SpellItem_MagicEquipParams {
uint64_t Actor_GetMagicCastingSource_BGSEquipSlot(uint64_t, uint64_t);
uint64_t Actor_SetSelectedSpell(uint64_t, uint32_t, uint64_t);
uint64_t UIUtils_PlayMenuSound_char(uint64_t);

extern uint64_t TESObjectREFR_pPlayerRefr;
extern unsigned char str_UIMagicSelect[];

void ActorEquipManager_DoEquip_SpellItem_MagicEquipParams(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg4);
            if (!(value261 == 0)) {
                const uint64_t callResult371 = Actor_GetMagicCastingSource_BGSEquipSlot(arg2, value261);
                Actor_SetSelectedSpell(arg2, static_cast<uint32_t>(callResult371), arg3);
                const uint64_t value551 = TESObjectREFR_pPlayerRefr;
                if (!(arg2 != value551)) {
                    UIUtils_PlayMenuSound_char(reinterpret_cast<uintptr_t>(str_UIMagicSelect));
                }
            }
        }
    }
}
}   // namespace ns_ActorEquipManager_DoEquip_SpellItem_MagicEquipParams

// @f4 0x140e1d8b0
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

void UnequipMagicItemCallback(void* context, Actor* actor, void* unused, MagicItem** item)
{
    if (actor && *item) {
        Actor_SetSelectedSpell(actor, Actor_GetMagicCastingSource_BGSEquipSlot(actor, *item), false);
        if (!pSlotCurrentlyBeingReplaced && actor == TESObjectREFR_pPlayerRefr)
            UIUtils_PlayMenuSound_char("UIMagicUnselect");
    }
}
}   // namespace ns_ActorEquipManager_DoUnequip_SpellItem_MagicEquipParams

// @f4 0x140e1d930
namespace ns_ActorEquipManager_lambda_6bb8fcea_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_6bb8fcea_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_6bb8fcea_operator_call

// @f4 0x140e1d9b0
namespace ns_ActorEquipManager_lambda_657411ee_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_657411ee_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_657411ee_operator_call

// @f4 0x140e1da30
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
bool ActorEquipManager_lambda_84eab142_operator_call(const uint32_t* id, Item* const* itemSlot)
{
    Item* item = *itemSlot;
    if (item)
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->registry, item, *id);
    return false;
}
}   // namespace ns_ActorEquipManager_lambda_84eab142_operator_call

// @f4 0x140e1dab0
namespace ns_ActorEquipManager_lambda_3d32b4e4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_Streamer_RescheduleEntry_NiTexture(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_3d32b4e4_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiTexture(BSTSingletonSDMBase_pinstanceS_BSTextureDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_3d32b4e4_operator_call

// @f4 0x140e1db30
namespace ns_ActorEquipManager_lambda_4ef7885c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_Streamer_RescheduleEntry_BSShaderData(void* apList, void* apObject, unsigned int auiValue);

bool ActorEquipManager_lambda_4ef7885c_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSShaderData(BSTSingletonSDMBase_pinstanceS_BSMaterialDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ActorEquipManager_lambda_4ef7885c_operator_call

// @f4 0x140e1dbe0
namespace ns_ActorEquipManager_lambda_0d679f4f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorEquipManager_lambda_0d679f4f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_0d679f4f_operator_call

// @f4 0x140e1dc00
namespace ns_ActorEquipManager_lambda_0d679f4f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorEquipManager_lambda_0d679f4f_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_ActorEquipManager_lambda_0d679f4f_helper_func_cdecl

// @f4 0x140e1dc50
namespace ns_ActorEquipManager_lambda_3fd66d13_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_3fd66d13_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ActorEquipManager_lambda_3fd66d13_operator_call

// @f4 0x140e1dca0
namespace ns_ActorEquipManager_lambda_3fd66d13_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_3fd66d13_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ActorEquipManager_lambda_3fd66d13_helper_func_cdecl

// @f4 0x140e1dd40
namespace ns_ActorEquipManager_lambda_90722ac7_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorEquipManager_lambda_90722ac7_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ActorEquipManager_lambda_90722ac7_operator_call

// @f4 0x140e1dd90
namespace ns_ActorEquipManager_lambda_90722ac7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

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
}   // namespace ns_ActorEquipManager_lambda_90722ac7_helper_func_cdecl

// @f4 0x140e1ddf0
namespace ns_ActorEquipManager_lambda_b258a645_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool ActorEquipManager_lambda_b258a645_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, handle);
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_b258a645_operator_call

// @f4 0x140e1de10
namespace ns_ActorEquipManager_lambda_b258a645_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSTextureDB;
void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorEquipManager_lambda_b258a645_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSTextureDB, apArg);
	return true;
}
}   // namespace ns_ActorEquipManager_lambda_b258a645_helper_func_cdecl

// @f4 0x140e1de40
namespace ns_ActorEquipManager_lambda_2c431e29_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool ActorEquipManager_lambda_2c431e29_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, handle);
    return true;
}
}   // namespace ns_ActorEquipManager_lambda_2c431e29_operator_call

// @f4 0x140e1de60
namespace ns_ActorEquipManager_lambda_2c431e29_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSMaterialDB;
void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorEquipManager_lambda_2c431e29_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_BSMaterialDB, apArg);
	return true;
}
}   // namespace ns_ActorEquipManager_lambda_2c431e29_helper_func_cdecl

// @f4 0x140e1deb0
namespace ns_ActorEquipManager_lambda_b97f6098_operator_call {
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
int ActorEquipManager_lambda_b97f6098_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_b97f6098_operator_call

// @f4 0x140e1def0
namespace ns_ActorEquipManager_lambda_c0685737_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorEquipManager_lambda_c0685737_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_c0685737_operator_call

// @f4 0x140e1df80
namespace ns_ActorEquipManager_lambda_0dd7b510_operator_call {
struct Owner;
bool Actor_IsCrippled(Owner* owner, void* package);
bool ActorUtils_InCanUseForCombatFurniture(Owner* owner);

struct PackageItem {
    uint8_t unk00[0x40];
    void* package;
};

struct PackageCheckFunctor {
    uint32_t ActorEquipManager_lambda_0dd7b510_operator_call(PackageItem* item);

    bool* result;
    Owner** owner;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::ActorEquipManager_lambda_0dd7b510_operator_call(PackageItem* item) {
    void* package = item->package;
    *result = package && Actor_IsCrippled(*owner, package) && !ActorUtils_InCanUseForCombatFurniture(*owner);
    return *result == false;
}
}   // namespace ns_ActorEquipManager_lambda_0dd7b510_operator_call

// @f4 0x140e1e000
namespace ns_ActorEquipManager_lambda_7324d07e_operator_call {
struct ConditionTarget;

// Visitor result.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Item visited by the functor; its parameter is at 0x10.
struct VisitedItem
{
    uint8_t pad00[0x10];
    void* parameter;  // 0x10
};

bool TESObjectREFR_CanUnequipObject(ConditionTarget* target, VisitedItem* item, void* parameter);

// Visitor that keeps checking items against a target while all checks pass.
struct AllItemsPassFunctor
{
    bool* allPass;
    ConditionTarget** target;  // 0x08

    VisitResult ActorEquipManager_lambda_7324d07e_operator_call(VisitedItem* item);
};

// Checks one item; keeps visiting while every item so far has passed.
VisitResult AllItemsPassFunctor::ActorEquipManager_lambda_7324d07e_operator_call(VisitedItem* item)
{
    *allPass = *allPass && TESObjectREFR_CanUnequipObject(*target, item, item->parameter);
    return *allPass ? kContinue : kStop;
}
}   // namespace ns_ActorEquipManager_lambda_7324d07e_operator_call

// @f4 0x140e1e060
namespace ns_ActorEquipManager_lambda_1b1d7206_operator_call {
extern void* pPlayer_2;
void PlayerCharacter_AddLastOneHandItem(void*);

int ActorEquipManager_lambda_1b1d7206_operator_call()
{
    PlayerCharacter_AddLastOneHandItem(pPlayer_2);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_1b1d7206_operator_call

// @f4 0x140e1e080
namespace ns_ActorEquipManager_lambda_1b1d7206_helper_func_cdecl {
extern void* pPlayer_2;
void PlayerCharacter_AddLastOneHandItem(void*, void*);

int ActorEquipManager_lambda_1b1d7206_helper_func_cdecl(void* apArg1)
{
    PlayerCharacter_AddLastOneHandItem(pPlayer_2, apArg1);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_1b1d7206_helper_func_cdecl

// @f4 0x140e1e0e0
namespace ns_ActorEquipManager_lambda_49ed00ed_operator_call {
// addr: 0x140e1e0e0
// src: public symbols, PC_PDB_2019 0x140e1e0e0 (lambda call operator, param apContObj)

struct Holder {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Target {
    void* object;
    Holder* holder;
};

struct Source {
    uint32_t value;
    void* pointer;
};

struct DispatchObject {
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
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72(void* apObject, bool abFlag);
};


bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

struct Captures {
    void** ppObject;
    DispatchObject** ppDispatch;
    bool* pFlag;

    uint32_t operator()(Target* apItem) const
    {
        uint32_t uiResult = 1;
        if (apItem->object == *ppObject && HasIndexedStackActivity(apItem, 0))
        {
            (*ppDispatch)->Unk72(*ppObject, *pFlag);
            uiResult = 0;
        }
        return uiResult;
    }
};

struct Lambda {
    Target* pTarget;
    Captures* pCaptures;

    uint32_t ActorEquipManager_lambda_49ed00ed_operator_call(Source* apContObj) const;
};

uint32_t Lambda::ActorEquipManager_lambda_49ed00ed_operator_call(Source* apContObj) const
{
    uint32_t uiResult = 1;
    if (apContObj)
    {
        Target* pItem = pTarget;
        uint32_t uiCount = apContObj->value;
        pItem->object = apContObj->pointer;
        if (pItem->holder)
            pItem->holder->count = uiCount < 1 ? 1 : uiCount;
        uiResult = (*pCaptures)(pTarget);
    }
    return uiResult;
}
}   // namespace ns_ActorEquipManager_lambda_49ed00ed_operator_call

// @f4 0x140e1e190
namespace ns_ActorEquipManager_lambda_5a997000_operator_call {
struct Owner;
bool Actor_IsCrippled(Owner* owner, void* package);
bool ActorUtils_InCanUseForCombatFurniture(Owner* owner);

struct PackageItem {
    uint8_t unk00[0x40];
    void* package;
};

struct PackageCheckFunctor {
    uint32_t ActorEquipManager_lambda_5a997000_operator_call(PackageItem* item);

    bool* result;
    Owner** owner;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::ActorEquipManager_lambda_5a997000_operator_call(PackageItem* item) {
    void* package = item->package;
    *result = package && Actor_IsCrippled(*owner, package) && !ActorUtils_InCanUseForCombatFurniture(*owner);
    return *result == false;
}
}   // namespace ns_ActorEquipManager_lambda_5a997000_operator_call

// @f4 0x140e1e210
namespace ns_ActorEquipManager_lambda_910ab8cb_operator_call {
struct Target
{
    void* data;
};

struct Event
{
    char pad00[0x10];
    void* key;          // 0x10
};

bool TESObjectREFR_CanUnequipObject(Target* target, Event* event, void* key);

// Lambda closure: captures an accumulated flag and the target by reference.
struct Closure
{
    bool* ok;
    Target** target;
    int ActorEquipManager_lambda_910ab8cb_operator_call(Event* event);
};
int Closure::ActorEquipManager_lambda_910ab8cb_operator_call(Event* event)
{
    *ok = *ok && TESObjectREFR_CanUnequipObject(*target, event, event->key);
    return *ok != 0;
}
}   // namespace ns_ActorEquipManager_lambda_910ab8cb_operator_call

// @f4 0x140e1e270
namespace ns_ActorEquipManager_lambda_59e4fc32_operator_call {
extern void* pPlayer_2;
void PlayerCharacter_AddLastOneHandItem(void*);

int ActorEquipManager_lambda_59e4fc32_operator_call()
{
    PlayerCharacter_AddLastOneHandItem(pPlayer_2);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_59e4fc32_operator_call

// @f4 0x140e1e290
namespace ns_ActorEquipManager_lambda_59e4fc32_helper_func_cdecl {
extern void* pPlayer_2;
void PlayerCharacter_AddLastOneHandItem(void*, void*);

int ActorEquipManager_lambda_59e4fc32_helper_func_cdecl(void* apArg1)
{
    PlayerCharacter_AddLastOneHandItem(pPlayer_2, apArg1);
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_59e4fc32_helper_func_cdecl

// @f4 0x140e1e2e0
namespace ns_ActorEquipManager_lambda_66e60d31_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int UnequipFormTypeFunctor_operator_call(void*, void*);
int ActorEquipManager_lambda_66e60d31_operator_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped_uint(arg2, 0)) {
        return UnequipFormTypeFunctor_operator_call(*self, arg2);
    }
    return 1;
}
}   // namespace ns_ActorEquipManager_lambda_66e60d31_operator_call

// @f4 0x140e1e350
namespace ns_ActorEquipManager_lambda_9d242117_operator_call {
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

uint32_t ActorEquipManager_lambda_9d242117_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_ActorEquipManager_lambda_9d242117_operator_call

// @f4 0x140e1f180
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0ca8c5cb {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(void* element, void* first, void* second);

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
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0ca8c5cb(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_0ca8c5cb

// @f4 0x140e1f200
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1b1d7206 {
class EquippedItem { public: char data[0x28]; };

class PlayerCharacter
{
public:
    void AddLastOneHandItem(const EquippedItem& item);
};
extern PlayerCharacter* pPlayer_2;

struct ScrapArray
{
    void* heap;
    EquippedItem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    EquippedItem* begin() { return size == 0 ? 0 : data; }
    EquippedItem* end() { return size == 0 ? 0 : data + size; }
};

struct ForEachFunctor {};

// src: PC_PDB_2019 0x140e1f200
int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1b1d7206(ScrapArray* arr, const ForEachFunctor& functor)
{
    EquippedItem* it = arr->begin();
    EquippedItem* last = arr->end();
    for (; it != last; ++it)
        pPlayer_2->AddLastOneHandItem(*it);
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_1b1d7206

// @f4 0x140e1f260
namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9 {
// addr: 0x140e1f260
// src: reasoned from PC_PDB_2019 0x140e1f260

class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct BGSObjectInstance {
    bool operator==(const BGSObjectInstance& arRhs) const {
        return pObject == arRhs.pObject && pInstanceData == arRhs.pInstanceData;
    }

    TESForm* pObject;                   // +0x00
    TBO_InstanceData* pInstanceData;    // +0x08
};

struct EquippedItem {
    BGSObjectInstance item;             // +0x00
    const BGSEquipSlot* pEquipSlot;     // +0x10
    char rest[0x10];                              // +0x18
};

// Records the equip slot of the entry holding the wanted item. An entry also
// counts when the wanted item carries no instance data and the base object agrees.
struct SlotFinder {
    ForEachResult operator()(EquippedItem& arEntry) const {
        if (rWanted == arEntry.item)
            rpSlot = arEntry.pEquipSlot;
        else if (!rWanted.pInstanceData && arEntry.item.pObject == rWanted.pObject)
            rpSlot = arEntry.pEquipSlot;
        return kContinue;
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

ForEachResult LocalBSTArray::BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9(SlotFinder& arFunctor)
{
    EquippedItem* pIter;
    EquippedItem* pEnd;
    if (uiSize == 0) pIter = 0; else pIter = pData;
    if (uiSize == 0) pEnd = 0; else pEnd = pData + uiSize;
    for (; pIter != pEnd; ++pIter)
        arFunctor(*pIter);
    return kContinue;
}
}   // namespace ns_BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3891cba9

// @f4 0x140e1f2d0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598 {
struct BGSObjectInstance
{
    int unused;
};

struct Entry
{
    void* object;
    uint8_t pad8[0x8];
    void* slot;
    uint8_t pad18[0x8];
    uint64_t pad;
};

struct Functor
{
    void* actor;
    void** spell;
    bool* flag;
};

struct Array
{
    void* heap;
    Entry* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint32_t count;

    Entry* begin() const
    {
        return !count ? 0 : data;
    }

    Entry* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }

    int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(const Functor& functor) const;
};

extern "C" void ActorEquipManager_UnequipSpell_BGSEquipSlot(void* actor, void* spell, void* object, const void* slot);
extern "C" bool ActorEquipManager_UnequipObject(void* actor, void* spell, const BGSObjectInstance& item, uint32_t arg4, const void* slot, uint32_t arg6, bool flag, bool arg8, bool arg9, bool arg10, const void* arg11);

int Array::BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598(const Functor& functor) const
{
    Entry* it = this->begin();
    Entry* end = this->end();
    for (; it != end; ++it)
    {
        bool* flagSlot = functor.flag;
        void* actor = functor.actor;
        bool flag = *flagSlot;
        void* spell = *functor.spell;
        if (spell != 0)
        {
            void* object = it->object;
            if (*(uint8_t*)((uint8_t*)object + 0x1a) == 0x19)
            {
                ActorEquipManager_UnequipSpell_BGSEquipSlot(actor, spell, object, it->slot);
            }
            else
            {
                void* slot = it->slot;
                ActorEquipManager_UnequipObject(actor, spell, *(BGSObjectInstance*)it, 0xffffffff, slot, 0xffffffff, flag, true, false, false, 0);
            }
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_3a54c598

// @f4 0x140e1f3a0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_55d3c39f {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(void* element, void* first, void* second);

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
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_55d3c39f(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_55d3c39f

// @f4 0x140e1f420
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
extern Manager* pPlayer_2;

void PlayerCharacter_AddLastOneHandItem(Manager* mgr, Item* item);

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_59e4fc32(ItemList* list)
{
    Item* it = list->begin();
    Item* last = list->end();
    for (; it != last; ++it)
        PlayerCharacter_AddLastOneHandItem(pPlayer_2, it);
    return 1;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_59e4fc32

// @f4 0x140e1f480
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_6453dabd {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(void* element, void* first, void* second);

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
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_6453dabd(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_6453dabd

// @f4 0x140e1f500
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31 {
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

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int UnequipFormTypeFunctor_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return UnequipFormTypeFunctor_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31

// @f4 0x140e1f590
namespace ns_BGSInventoryList_ForEach_lambda_66e60d31 {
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

    void BGSInventoryList_ForEach_lambda_66e60d31(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31 on the items under the read lock.
void Collection::BGSInventoryList_ForEach_lambda_66e60d31(void* argument)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_66e60d31(items, argument);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_66e60d31

// @f4 0x140e1f5e0
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_7324d07e {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object2
{
    Object3* m0;
    Object5* m8;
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

int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_7324d07e(Object* apArg1, Object2* apArg2)
{
    void* value;
    if (apArg1->m18 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m8;
    }
    void* value3;
    if (apArg1->m18 == 0)
    {
        value3 = 0;
    }
    else
    {
        value3 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m18) * 5) * 8;
    }
    int result = 1;
    if ((void*)value != (void*)value3)
    {
        Object4* cur = (Object4*)value;
        do
        {
            int value5;
            if (apArg2->m0->m0 != 0 && (TESObjectREFR_CanUnequipObject(apArg2->m8->m0, cur, cur->m10)) != 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            apArg2->m0->m0 = (unsigned char)value5;
            result = (apArg2->m0->m0 != 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object4*)((uint8_t*)cur + 0x28);
        } while (((void*)(cur)) != (void*)value3);
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_7324d07e

// @f4 0x140e1f690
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
int ElementArray::BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_910ab8cb(AllVisitor& visit)
{
    Element* it = begin();
    Element* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(*it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_910ab8cb

// @f4 0x140e1f740
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_bcb6ee27 {
// src: PC_PDB_2019 0x140e1f740
struct TESObjectREFR;
struct EquippedItem { char instance[0x10]; const void* slot; char pad[0x10]; };
struct EquipArray { void* pad; EquippedItem* data; char pad2[8]; unsigned int size; };
struct Holder { TESObjectREFR* ref; };
struct Lambda { Holder* h; };
bool TESObjectREFR_CanUnequipObject(TESObjectREFR* self, const void* inst, const void* slot);
int BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_bcb6ee27(EquipArray* arr, const Lambda* f) {
    EquippedItem* it;
    EquippedItem* end;
    if (arr->size == 0) it = 0; else it = arr->data;
    if (arr->size == 0) end = 0; else end = arr->data + arr->size;
    int r = 1;
    for (; it != end; ++it) {
        r = TESObjectREFR_CanUnequipObject(f->h->ref, it, it->slot) ? 1 : 0;
        if (r != 1) break;
    }
    return r;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ForEach_lambda_bcb6ee27

// @f4 0x140e1f7d0
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Elem {
    void* key;
    void* extra;
};

struct Target {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void Notify(void* key, uint8_t flag);
};

struct Ctx {
    void** match;
    Target** target;
    uint8_t* flag;
};

struct Array {
    Elem* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(Ctx* ctx);
};

int Array::BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(Ctx* ctx)
{
    Elem* it = begin();
    Elem* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->key == *ctx->match && HasIndexedStackActivity(it, 0)) {
            (*ctx->target)->Notify(*ctx->match, *ctx->flag);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97

// @f4 0x140e1f890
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

struct Owner {
    void BGSInventoryList_ForEach_lambda_cc268e97(void* arg);

    char pad00[0x58];
    Inner inner;      // 0x58
    char pad59[0x78 - 0x58 - 1];
    BSSpinLock lock;            // 0x78
};

void Owner::BGSInventoryList_ForEach_lambda_cc268e97(void* arg)
{
    AutoLock guard(&lock);
    inner.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_cc268e97(arg);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_cc268e97

// @f4 0x140e1f8e0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35 {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_2bab6d5d_lambda_e19f0b35

// @f4 0x140e1f9b0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510 {
bool ActorUtils_InCanUseForCombatFurniture(__int64);
unsigned char Actor_IsCrippled(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char v1049;
    __int64 v1058;

    unsigned char v1064;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((int)*(int*)((char*)((__int64)(a0)) + 48) != (int)0) {
        v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 48));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                LocalL:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = (__int64)(v1005);
                v1018 = (__int64)(v1006);
                v1023 = (int)BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510((__int64)(v1016), (__int64)(v1018), (__int64)(v1017));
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
    v1041 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 64));
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 8));

        v1049 = (unsigned char)Actor_IsCrippled((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (v1049 != (unsigned char)0) {
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 8));

            v1064 = (unsigned char)ActorUtils_InCanUseForCombatFurniture((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (v1064 == (unsigned char)0) goto LCopy;
        }
    }
    v1073 = (unsigned int)(v1042);
    LCopy:;
    v1074 = (__int64)(*(__int64*)((char*)(v1005)));
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(*(__int64*)((char*)(v1005)));
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510

// @f4 0x140e1fab0
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000 {
bool ActorUtils_InCanUseForCombatFurniture(__int64);
unsigned char Actor_IsCrippled(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char v1049;
    __int64 v1058;

    unsigned char v1064;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((int)*(int*)((char*)((__int64)(a0)) + 48) != (int)0) {
        v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 48));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                LocalL:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = (__int64)(v1005);
                v1018 = (__int64)(v1006);
                v1023 = (int)BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000((__int64)(v1016), (__int64)(v1018), (__int64)(v1017));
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
    v1041 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 64));
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 8));

        v1049 = (unsigned char)Actor_IsCrippled((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (v1049 != (unsigned char)0) {
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 8));

            v1064 = (unsigned char)ActorUtils_InCanUseForCombatFurniture((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (v1064 == (unsigned char)0) goto LCopy;
        }
    }
    v1073 = (unsigned int)(v1042);
    LCopy:;
    v1074 = (__int64)(*(__int64*)((char*)(v1005)));
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(*(__int64*)((char*)(v1005)));
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000

// @f4 0x140e1fbb0
namespace ns_TESContainer_ForEachContainerObject_lambda_49ed00ed {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool BGSInventoryItem_IsEquipped_uint(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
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
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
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
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_49ed00ed86db59c26d0ea940226bf5e2>(const lambda_49ed00ed86db59c26d0ea940226bf5e2& arFunc);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_49ed00ed

// @f4 0x140e1fc90
namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d {
struct Source_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d {
    void* unk00;
};

struct Context_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d {
    void* target;
    void** second;
    void* third;
    uint32_t* count;
    Source_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d** source;
    uint8_t* mode;
};

void* BGSEquipSlot_GetBaseSlot(Source_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d* source, uint32_t index);
void ActorEquipManager_UnequipObject(void* target, void* second, void* third, uint32_t count, void* item, int32_t slot, uint8_t mode, uint8_t flagA, uint8_t flagB, uint8_t flagC, void* extra);

int BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d(uint32_t* flags, Context_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d* ctx) {
    for (uint32_t i = 0; i < 3; ++i) {
        if (*flags & (1 << i)) {
            uint8_t* mode = ctx->mode;
            void* item = BGSEquipSlot_GetBaseSlot(*ctx->source, i);
            ActorEquipManager_UnequipObject(ctx->target, *ctx->second, ctx->third, *ctx->count, item, -1, *mode, 0, 1, 0, 0);
        }
    }
    return 1;
}
}   // namespace ns_BGSInventoryEquipSlots_ForEachEquipSlotIndex_lambda_919b325d

// @f4 0x140e1fde0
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
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t UnequipFormTypeFunctor_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* visitor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (UnequipFormTypeFunctor_operator_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_UnequipFormTypeFunctor

// @f4 0x140e1ff20
namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_0dd7b510 {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_lambda_0dd7b510(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_4e09f749_lambda_0dd7b510(a, Tag(), b);
}
}   // namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_0dd7b510

// @f4 0x140e1ff40
namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_5a997000 {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_lambda_5a997000(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_b46c7991_lambda_5a997000(a, Tag(), b);
}
}   // namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_5a997000

// @f4 0x140e1ff60
namespace ns_BGSInventoryItem_ForEachStack_lambda_33b29fcc {
struct SearchNode
{
    void* value;
    void* unknown08;
    SearchNode* next;
};

struct SearchData
{
    void** value;
    int* count;
};

struct SearchList
{
    void* unknown00;
    SearchNode* head;
};

extern bool BGSInventoryItem_Stack_operator_eq(SearchNode* node, void* value);

int BGSInventoryItem_ForEachStack_lambda_33b29fcc(SearchList* list, SearchData* search)
{
    SearchNode* node = list->head;
    int missing = 1;
    while (missing == 1 && node)
    {
        void* value = *search->value;
        bool found = BGSInventoryItem_Stack_operator_eq(node, value);
        if (!found)
        {
            ++*search->count;
        }
        node = node->next;
        missing = !found;
    }
    return missing;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_33b29fcc

// @f4 0x140e1ffd0
namespace ns_ObjectEquipParams_GetInstanceData_BGSObjectInstanceT_TESBoundObject {
// src: PC_PDB_2019 0x140e1ffd0
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long refCount; };
struct BGSObjectInstanceT { void* field00; TBO_InstanceData* instance; };
struct ObjectEquipParams { const TBO_InstanceData* GetInstanceData(const BGSObjectInstanceT& aEquipItem); };
struct P { TBO_InstanceData* ptr; };
const TBO_InstanceData* ObjectEquipParams::GetInstanceData(const BGSObjectInstanceT& aEquipItem)
{
    P h = { aEquipItem.instance };
    if (h.ptr != nullptr && _InterlockedDecrement(&h.ptr->refCount) == 0) delete h.ptr;
    return h.ptr;
}
}   // namespace ns_ObjectEquipParams_GetInstanceData_BGSObjectInstanceT_TESBoundObject

// @f4 0x140e20000
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSEquipSlot {
// src: RTTI
class BGSEquipSlot : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSEquipSlot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSEquipSlot(Reader* reader, BGSEquipSlot** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSEquipSlot

// @f4 0x140e206e0
namespace ns_BGSObjectInstanceT_TESBoundObject_ctor_ActorEquipManager {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_TESBoundObject_ctor_ActorEquipManager(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESBoundObject_ctor_ActorEquipManager

// @f4 0x140e20700
namespace ns_BGSObjectInstanceT_TESBoundObject_ctor_TBO_InstanceData {
void BGSObjectInstance_ctor_TESForm(void* apThis);

void* BGSObjectInstanceT_TESBoundObject_ctor_TBO_InstanceData(void* apThis)
{
	BGSObjectInstance_ctor_TESForm(apThis);
	return apThis;
}
}   // namespace ns_BGSObjectInstanceT_TESBoundObject_ctor_TBO_InstanceData

// @f4 0x140e20a60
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

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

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

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorEquipManagerEvent_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorEquipManagerEvent_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorEquipManagerEvent_Event_Notify

// @f4 0x142aa7400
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

// @f4 0x142aa7430
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorEquipManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorEquipManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorEquipManager

// @f4 0x142aa7440
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActorEquipManager {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_ActorEquipManager

// @f4 0x142aa7490
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorEquipManager

// @f4 0x142aa74a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_ActorEquipManager

// @f4 0x142aa74b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager

// @f4 0x142aa74c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_ActorEquipManager

// @f4 0x142aa74d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorEquipManager

// @f4 0x142aa74e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_ActorEquipManager

// @f4 0x142aa74f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager

// @f4 0x142aa7500
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager

// @f4 0x142aa7510
namespace ns_init_DEG_15_ActorEquipManager {
extern float DEG_1_ActorEquipManager;
extern float real_41700000;
extern float DEG_15_ActorEquipManager;

void init_DEG_15_ActorEquipManager()
{
	DEG_15_ActorEquipManager = real_41700000 * DEG_1_ActorEquipManager;
}
}   // namespace ns_init_DEG_15_ActorEquipManager

// @f4 0x142aa7530
namespace ns_init_DEG_1_ActorEquipManager {
extern float DEG_TO_RAD_ActorEquipManager;
extern float DEG_1_ActorEquipManager;

void init_DEG_1_ActorEquipManager()
{
    DEG_1_ActorEquipManager = DEG_TO_RAD_ActorEquipManager;
}
}   // namespace ns_init_DEG_1_ActorEquipManager

// @f4 0x142aa7550
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorEquipManager {
extern unsigned char EmptyIdentifierSC_ActorEquipManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorEquipManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorEquipManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorEquipManager

// @f4 0x142aa7560
namespace ns_init_EquipLock {
extern int EquipLock_uiLockCount;

void init_EquipLock()
{
    EquipLock_uiLockCount = 0;
}
}   // namespace ns_init_EquipLock

// @f4 0x142aa7570
namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorEquipManager {
extern float fHk2BSScaleSC_ActorEquipManager;
extern float fBS2HkScaleSC_ActorEquipManager;

float init_bhkConvert_fBS2HkScaleSC_ActorEquipManager()
{
    fBS2HkScaleSC_ActorEquipManager = 1.0f / fHk2BSScaleSC_ActorEquipManager;
    return 1.0f / fHk2BSScaleSC_ActorEquipManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ActorEquipManager

// @f4 0x142aa7590
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorEquipManager {
extern float DEG_15_ActorEquipManager;
extern float fMaxAngleToConsiderForwardC_ActorEquipManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorEquipManager()
{
    fMaxAngleToConsiderForwardC_ActorEquipManager = DEG_15_ActorEquipManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorEquipManager

// @f4 0x142aa75b0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager {
extern float DEG_15_ActorEquipManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager = DEG_15_ActorEquipManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorEquipManager

// @f4 0x142aa75d0
namespace ns_init_Movement_Constants_fSmallAngleS_ActorEquipManager {
extern float DEG_1_ActorEquipManager;
extern float fSmallAngleS_ActorEquipManager;

void init_Movement_Constants_fSmallAngleS_ActorEquipManager()
{
    fSmallAngleS_ActorEquipManager = DEG_1_ActorEquipManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorEquipManager

// @f4 0x142aa75f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorEquipManager {
extern float DEG_1_ActorEquipManager;
extern float fSmallAngleSpeedS_ActorEquipManager;

void init_Movement_Constants_fSmallAngleSpeedS_ActorEquipManager()
{
    fSmallAngleSpeedS_ActorEquipManager = DEG_1_ActorEquipManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ActorEquipManager

// @f4 0x142aa7610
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

// @f4 0x142aa7640
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorEquipManager {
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
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorEquipManager

// @f4 0x142bdf020
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorEquipManager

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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorEquipManager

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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_ActorEquipManager

// @f4 0x142bdf0f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_ActorEquipManager
