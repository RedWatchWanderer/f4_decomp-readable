// Functions of game/ai/PlayerCharacter_Combat in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"

// @f4 0x140efce90
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_PlayerCharacter_UseAmmo {
#define BSFIXEDSTRING_SPECIAL_MEMBERS

extern const unsigned BGSEquipIndex_DEFAULT;
class BGSEquipIndex {
public:
  unsigned uiIndex;
  BGSEquipIndex() : uiIndex(BGSEquipIndex_DEFAULT) {}
};
class TESBoundObject : public TESForm {};
class TESAmmo : public TESBoundObject {
public:
  char formData[0x168 - sizeof(TESBoundObject)];
  unsigned uiHealth;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP : public TESBoundObject {
public:
  struct InstanceData : TBO_InstanceData {
    char properties[0x68 - sizeof(TBO_InstanceData)];
    TESAmmo *pAmmo;
    char modifiers[0x110 - 0x70];
    unsigned uiFlags;
    char values[0x130 - 0x114];
    unsigned short usAmmoCapacity;
    unsigned short usAttackDamage;
    unsigned short usRank;
    unsigned char cAccuracyBonus;
    char eType;
  };
  char formData[0x198 - sizeof(TESBoundObject)];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *object;
  TBO_InstanceData *instanceData;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

namespace BGSInventoryListEvent {
struct Event {
  unsigned short changeType;
  ObjectRefHandle owner;
  void *objAffected;
  unsigned count;
  unsigned stackID;
  Event(unsigned short t, const ObjectRefHandle &h)
      : changeType(t), owner(h), objAffected(0), count(0), stackID(0) {}
};
}

class BGSAction;
class BGSAnimationSequencer;
struct ActionQueue;
class TESIdleForm;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      int iData;
      unsigned uiData;
    };
    Data(float value) : fData(value) {}
  };
  virtual ~ActionInput();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data);
};
class ActionOutput {
public:
  BSFixedString AnimEvent, TargetAnimEvent;
  int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data)
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager : public TESForm {
public:
  BGSAction *objects[394];
  BGSAction *GetReload() const { return objects[108]; }
};

class PlayerCharacter;

extern bool PlayerCharacter_IsGodMode();
extern unsigned Actor_UseAmmo(Actor *self,
                              const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                              BGSEquipIndex aEquipIndex, unsigned auiShotCount);
extern bool Actor_EquipAmmo(Actor *self, BGSEquipIndex aEquipIndex);
extern void PlayerCharacter_SetCurrentAmmoCount(PlayerCharacter *self, unsigned auiCount,
                          BGSEquipIndex aEquipIndex);
extern bool TESAmmo_GetReloadsWithAmmoRef(const TESAmmo *apAmmo);
// GetHandle receives the address of the return object after this.
extern ObjectRefHandle &TESObjectREFR_GetHandle(TESObjectREFR *self, ObjectRefHandle &result);
extern void BSTEventSource_BGSInventoryListEvent_Event_Notify(BGSInventoryList *self,
                          const BGSInventoryListEvent::Event &arEvent);
extern TESAmmo *Actor_GetCurrentAmmo(const Actor *self, BGSEquipIndex aEquipIndex);
namespace BGSEntryPoint { enum ENTRY_POINT { FillAmmo = 0x91 }; }
extern bool BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::ENTRY_POINT entryPoint, Actor *actor, ...);
extern float BSRandom_Float0To1();
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(void *self, bool a, bool b);
extern void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(void *self);

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> ExtraDataListPtr;
struct INSTANCE_FILTER;
// AddInventoryItem receives the smart pointer by address in its third argument.
extern void TESObjectREFR_AddInventoryItem(TESObjectREFR *self, TESBoundObject *apObj,
                          const ExtraDataListPtr &aspExtra, unsigned auiCount,
                          TESObjectREFR *apOldContainer, const INSTANCE_FILTER *apInstanceFilter,
                          const TESObjectREFR *apOverrideRef);
class PlayerCharacter : public Actor {
public:
  char pad[0xba0 - sizeof(Actor)];
  float fAutoReloadTimer;
  char padba4[0xda0 - 0xba4];
  TESObjectWEAP *pLastUsedThrownWeapon;
  char padda8[0xe01 - 0xda8];
  enum { AutoReload = 2, UsingScopeWithOverlay = 4 };
  unsigned char controlFlags;
  class ScopedInventoryChangeMessageContext {
  public:
    char data[8];
  };
  virtual unsigned UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                           BGSEquipIndex aEquipIndex, unsigned auiShotCount);
};
extern PlayerCharacter *pPlayer_2;

static __forceinline bool HasFlagImpl(unsigned flags, unsigned bit) { return ((flags >> bit) & 1) != 0; }
static __forceinline bool WeaponBit3(const BGSObjectInstanceT<TESObjectWEAP> &w) {
  return w.instanceData
      ? HasFlagImpl(static_cast<TESObjectWEAP::InstanceData *>(w.instanceData)->uiFlags, 3)
      : HasFlagImpl(w.object->WeaponData.uiFlags, 3);
}

// src: PC_PDB_2019 0x140efce90
unsigned PlayerCharacter::UseAmmo(const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                                  BGSEquipIndex aEquipIndex,
                                  unsigned auiShotCount) {
  if (PlayerCharacter_IsGodMode())
    return 100;
  unsigned remaining;
  {
    ScopedInventoryChangeMessageContext scopedMessageContext;
    PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(&scopedMessageContext, true, false);
    remaining = Actor_UseAmmo(this, arWeapon, aEquipIndex, auiShotCount);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
  }
  if (arWeapon.object && (unsigned char)(arWeapon.object->WeaponData.eType - 10) <= 1) {
    if (remaining == 0)
      pLastUsedThrownWeapon = arWeapon.object;
    return remaining;
  }
  Actor_EquipAmmo(this, aEquipIndex);
  PlayerCharacter_SetCurrentAmmoCount(this, remaining, aEquipIndex);
  if (arWeapon.object) {
    TESAmmo *weaponAmmo = arWeapon.instanceData
        ? static_cast<TESObjectWEAP::InstanceData *>(arWeapon.instanceData)->pAmmo
        : arWeapon.object->WeaponData.pAmmo;
    bool reloadsWithAmmoRef = TESAmmo_GetReloadsWithAmmoRef(weaponAmmo);
    if (reloadsWithAmmoRef) {
      ObjectRefHandle owner;
      BGSInventoryListEvent::Event event(5, TESObjectREFR_GetHandle(this, owner));
      BSTEventSource_BGSInventoryListEvent_Event_Notify(pInventoryList, event);
    }
    TESAmmo *ammo = Actor_GetCurrentAmmo(this, BGSEquipIndex());
    if (aEquipIndex.uiIndex == BGSEquipIndex().uiIndex && remaining == 0 &&
        !reloadsWithAmmoRef && ammo && ammo->uiHealth == 0) {
      float ffillAmmoChance = 0;
      BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::FillAmmo, pPlayer_2, &arWeapon, &ffillAmmoChance);
      float chance = ffillAmmoChance;
      if (BSRandom_Float0To1() <= chance) {
        unsigned short count = arWeapon.instanceData
            ? static_cast<TESObjectWEAP::InstanceData *>(arWeapon.instanceData)->usAmmoCapacity
            : arWeapon.object->WeaponData.usAmmoCapacity;
        ExtraDataListPtr extra = { 0 };
        TESObjectREFR_AddInventoryItem(this, ammo, extra, count, 0, 0, 0);
      }
    }
    const unsigned char controls = controlFlags;
    if ((controls & AutoReload) && remaining == 0 && !WeaponBit3(arWeapon)) {
      if (controls & UsingScopeWithOverlay) {
        fAutoReloadTimer = 0;
      } else {
        TESActionData reloadAction(ActionInput::Normal, this,
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().GetReload(),
            0, 0.0f);
        reloadAction.DoIt();
      }
    }
  }
  return remaining;
}
}   // namespace ns_PlayerCharacter_UseAmmo
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
