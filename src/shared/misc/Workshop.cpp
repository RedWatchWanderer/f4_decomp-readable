// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <functional>
#include "MemoryManager.h"
#include "ActorValueOwner.h"
#include <type_traits>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSScrapArray.h"
#include <atomic>
#include <xutility>
#include "BSFixedString.h"

// @f4 0x1401ee010
namespace ns_lambda_3917b636_operator_call_Workshop {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_Workshop(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Workshop

// @f4 0x1401ee060
namespace ns_lambda_4b841932_operator_call_Workshop {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Workshop(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_Workshop

// @f4 0x1401ee0d0
namespace ns_lambda_b4f61d57_operator_call_Workshop {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_operator_call_Workshop(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_lambda_b4f61d57_operator_call_Workshop

// @f4 0x1401ee130
namespace ns_lambda_8070c6ed_operator_call_Workshop {
// lambda_8070c6ed_operator_call_Workshop: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t lambda_8070c6ed_operator_call_Workshop(void* a_key, Item* a_item);
};

uint32_t Callback::lambda_8070c6ed_operator_call_Workshop(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_Workshop

// @f4 0x1401ee670
namespace ns_Workshop_FindNearbyWorkshop {
class TESObjectREFR;

class Workshop
{
public:
    enum StartWorkshopStatus : uint8_t
    {
        kNone = 0,
        kStarted = 1,
        kAlreadyOwned = 2,
        kBlocked = 3
    };

    static TESObjectREFR* FindNearbyWorkshop(StartWorkshopStatus& arStatus);
};

extern TESObjectREFR* pPlayer_2;
extern uint8_t Workshop_bEnabled;

extern "C" TESObjectREFR* Workshop_FindNearestValidWorkshop(const TESObjectREFR& object);
extern "C" bool TESObjectREFR_IsActivationBlocked(const TESObjectREFR* object);
extern "C" bool PlayerCharacter_IsGodMode();

// src: PC_PDB_2019 0x1401ee670
TESObjectREFR* Workshop::FindNearbyWorkshop(StartWorkshopStatus& arStatus)
{
    arStatus = kStarted;
    TESObjectREFR* workshop = Workshop_FindNearestValidWorkshop(*pPlayer_2);
    if (workshop) {
        if (Workshop_bEnabled != 0) {
            arStatus = kAlreadyOwned;
        } else if (TESObjectREFR_IsActivationBlocked(workshop) && !PlayerCharacter_IsGodMode()) {
            arStatus = kBlocked;
        } else {
            arStatus = kNone;
        }
    }
    return workshop;
}
}   // namespace ns_Workshop_FindNearbyWorkshop

// @f4 0x1401ee6f0
namespace ns_Workshop_StartNearbyWorkshop {
extern uint64_t pPlayer_2;
extern uint8_t Workshop_bEnabled;
extern uint8_t Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;

void* Workshop_FindNearbyWorkshop();
void Workshop_ContextData_ctor(void* buffer, uint64_t value);
void Workshop_StartWorkshop(void* object);

struct Header
{
    uint8_t flag;
};

void* Workshop_StartNearbyWorkshop(Header* header)
{
    void* object = Workshop_FindNearbyWorkshop();
    if (object != 0 && header->flag == 0)
    {
        uint8_t buffer[0x30];
        Workshop_ContextData_ctor(buffer, pPlayer_2);
        if (Workshop_bEnabled == 0)
        {
            Workshop_StartWorkshop(object);
        }
        else
        {
            Workshop_ExitSignaled = 1;
            Workshop_AllowReentryOnExit = 1;
        }
        return object;
    }
    return object;
}
}   // namespace ns_Workshop_StartNearbyWorkshop

// @f4 0x1401ee7d0
namespace ns_Workshop_GetGeneratedPower {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[832];
    uint64_t m_uField0x340;  // 0x340
};

// src: reasoned name
int Workshop_GetGeneratedPower(Self* self)
{
    Object* object = (Object*)BSTSingletonImplicit_ActorValue_QInstance(self);
    return (int)self->m_kField58.Method(object->m_uField0x340);
}
}   // namespace ns_Workshop_GetGeneratedPower

// @f4 0x1401ee810
namespace ns_Workshop_GetFood {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[856];
    uint64_t m_uField0x358;  // 0x358
};

// src: reasoned name
int Workshop_GetFood(Self* self)
{
    Object* object = (Object*)BSTSingletonImplicit_ActorValue_QInstance(self);
    return (int)self->m_kField58.Method(object->m_uField0x358);
}
}   // namespace ns_Workshop_GetFood

// @f4 0x1401ee850
namespace ns_Workshop_GetWater {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* self);

// src: reasoned name
struct Interface
{
    virtual void  Unused();
    virtual float Method(uint64_t value);
};

// src: reasoned name
struct Self
{
    uint8_t   m_auGap00[0x58];
    Interface m_kField58;  // 0x58
};

// src: reasoned name
struct Object
{
    uint8_t  m_auGap000[864];
    uint64_t m_uField0x360;  // 0x360
};

// src: reasoned name
int Workshop_GetWater(Self* self)
{
    Object* object = (Object*)BSTSingletonImplicit_ActorValue_QInstance(self);
    return (int)self->m_kField58.Method(object->m_uField0x360);
}
}   // namespace ns_Workshop_GetWater

// @f4 0x1401ee890
namespace ns_Workshop_GetBeds {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x18];
    float (*m_pfn18)(void* aSelf, void* aArg);  // 0x18
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x370];
    void* m_p370;  // 0x370
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Workshop_GetBeds(Self* self)
{
    Object* obj = (Object*)BSTSingletonImplicit_ActorValue_QInstance(self);
    float value = self->m_inner.m_pVtbl->m_pfn18(&self->m_inner, obj->m_p370);
    return (int)value;
}
}   // namespace ns_Workshop_GetBeds

// @f4 0x1401ee8d0
namespace ns_Workshop_GetSafety {
// Returns the object owning the argument.  src: reasoned name
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance(void* aSelf);

// The part of the inner object's virtual table this routine reaches.  src: reasoned name
struct InnerVtbl
{
    char pad000[0x08];
    float (*m_pfn8)(void* aSelf, void* aArg);  // 0x08
};

// The inner object at 0x58.  src: reasoned name
struct Inner
{
    InnerVtbl* m_pVtbl;  // 0x00
};

// The object holding the inner object.  src: reasoned name
struct Self
{
    char pad000[0x58];
    Inner m_inner;  // 0x58
};

// The object returned by the lookup.  src: reasoned name
struct Object
{
    char pad000[0x368];
    void* m_p368;  // 0x368
};

// Computes the inner object's value for the looked-up argument.
// src: reasoned name
int Workshop_GetSafety(Self* self)
{
    Object* obj = (Object*)BSTSingletonImplicit_ActorValue_QInstance(self);
    float value = self->m_inner.m_pVtbl->m_pfn8(&self->m_inner, obj->m_p368);
    return (int)value;
}
}   // namespace ns_Workshop_GetSafety

// @f4 0x1401ee910
namespace ns_Workshop_GetPopulation {
class ValueSource {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual float GetValue(void* context);
};

extern void* WorkshopPopulation_DO_pForm;

struct ValueHolder {
    int32_t Workshop_GetPopulation();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Reads the value for the current context as an integer.
int32_t ValueHolder::Workshop_GetPopulation() {
    void* context = WorkshopPopulation_DO_pForm;
    if (context) {
        return static_cast<int32_t>(source.GetValue(context));
    }
    return 0;
}
}   // namespace ns_Workshop_GetPopulation

// @f4 0x1401ee950
namespace ns_Workshop_GetHappiness {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* WorkshopHappiness_DO_pForm;

int Workshop_GetHappiness(Object* object)
{
    void* callbackData = WorkshopHappiness_DO_pForm;
    if (callbackData != NULL)
    {
        return (int)object->unknown058.unknown008(callbackData);
    }
    return 0;
}
}   // namespace ns_Workshop_GetHappiness

// @f4 0x1401ee990
namespace ns_Workshop_GetHappinessRatingTarget {
struct Callback
{
    virtual void unknown000();
    virtual float unknown008(void* value);
};

struct Object
{
    uint8_t unknown000[0x58];
    Callback unknown058;
};

extern void* WorkshopRatingHappinessTarget_DO_pForm;

int Workshop_GetHappinessRatingTarget(Object* object)
{
    void* callbackData = WorkshopRatingHappinessTarget_DO_pForm;
    if (callbackData != NULL)
    {
        return (int)object->unknown058.unknown008(callbackData);
    }
    return 0;
}
}   // namespace ns_Workshop_GetHappinessRatingTarget

// @f4 0x1401ee9d0
namespace ns_Workshop_GetHappinessTarget {
extern void* WorkshopRatingHappinessTarget_DO_pForm;
extern void* WorkshopHappiness_DO_pForm;

class Source
{
public:
    virtual void Dummy0();
    virtual float GetValue(void* key);
};

class Owner
{
public:
    int Workshop_GetHappinessTarget();

    char pad[0x58];
    Source source;    // 0x58
};

int Owner::Workshop_GetHappinessTarget()
{
    int b = 0;
    int a = b;
    if (WorkshopRatingHappinessTarget_DO_pForm)
        a = (int)source.GetValue(WorkshopRatingHappinessTarget_DO_pForm);
    if (WorkshopHappiness_DO_pForm)
        b = (int)source.GetValue(WorkshopHappiness_DO_pForm);
    return a - b;
}
}   // namespace ns_Workshop_GetHappinessTarget

// @f4 0x1401eea40
namespace ns_Workshop_GetHappinessRating {
struct ActorValueInfo;

extern ActorValueInfo* WorkshopRatingHappinessTarget_DO_pForm;
extern ActorValueInfo* WorkshopHappiness_DO_pForm;

// src: modding community (ActorValueOwner)
struct ActorValueOwner
{
    virtual void  unk00();
    virtual float GetValue(ActorValueInfo* info); // slot 1
};

struct Actor
{
    int32_t Workshop_GetHappinessRating();

    uint8_t         unk00[0x58];
    ActorValueOwner values; // 0x58
};

// Returns the difference between two of the actor's values, each truncated to a whole number.
int32_t Actor::Workshop_GetHappinessRating()
{
    int32_t second = 0;
    int32_t first = 0;
    if (WorkshopRatingHappinessTarget_DO_pForm)
    {
        first = static_cast<int32_t>(values.GetValue(WorkshopRatingHappinessTarget_DO_pForm));
    }
    if (WorkshopHappiness_DO_pForm)
    {
        second = static_cast<int32_t>(values.GetValue(WorkshopHappiness_DO_pForm));
    }
    return first - second;
}
}   // namespace ns_Workshop_GetHappinessRating

// @f4 0x1401eeb10
namespace ns_Workshop_GetFoodRating {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class ValueOwner {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* Workshop_WorkshopMissingFoodAVObject_pForm;

int Workshop_GetFoodRating(ValueOwner* self)
{
    ValueContext* context = Workshop_WorkshopMissingFoodAVObject_pForm;
    float value = context ? self->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace ns_Workshop_GetFoodRating

// @f4 0x1401eeb70
namespace ns_Workshop_GetWaterRating {
// The engine tests a global context pointer and, when it is set, asks the
// source object carried at +0x58 for its value, passing that context along.

class ValueContext;

class ValueSource {
public:
    virtual ~ValueSource();
    virtual float GetValue(ValueContext* context);   // slot 1
};

class ValueOwner {
public:
    uint8_t leading[0x58];
    ValueSource source;
};

extern ValueContext* Workshop_WorkshopMissingWaterAVObject_pForm;

int Workshop_GetWaterRating(ValueOwner* self)
{
    ValueContext* context = Workshop_WorkshopMissingWaterAVObject_pForm;
    float value = context ? self->source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace ns_Workshop_GetWaterRating

// @f4 0x1401eebd0
namespace ns_Workshop_GetSafetyRating {
extern void* Workshop_WorkshopMissingSafetyAVObject_pForm;

class ValueSource {
public:
    virtual void v00();
    virtual float GetValue(void* context);
};

struct ValueOwner {
    int32_t Workshop_GetSafetyRating();

    uint8_t unk00[0x58];
    ValueSource source;
};

// Returns -1 when the current value is positive, else 0.
int32_t ValueOwner::Workshop_GetSafetyRating() {
    void* context = Workshop_WorkshopMissingSafetyAVObject_pForm;
    float value = context ? source.GetValue(context) : 0.0f;
    return value > 0.0f ? -1 : 0;
}
}   // namespace ns_Workshop_GetSafetyRating

// @f4 0x1401eec30
namespace ns_Workshop_GetBedsRating {
bool Workshop_HasEnoughBeds();

// 0 on success, -1 on failure.
int Workshop_GetBedsRating()
{
    return Workshop_HasEnoughBeds() ? 0 : -1;
}
}   // namespace ns_Workshop_GetBedsRating

// @f4 0x1401eec50
namespace ns_Workshop_IsTurret_Workshop {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
};

struct KeywordQuery
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    KeywordQuery keywordQuery;
};

extern Form* WorkshopArmorRackKeyword_DO_pForm;
bool Actor_IsImmobile(Actor* actor);

inline Actor* AsActor(Form* reference)
{
    return reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
}

inline bool HasExcludedKeyword(Form* reference)
{
    Actor* actor = AsActor(reference);
    if (actor && Actor_IsImmobile(actor))
    {
        Form* keyword = WorkshopArmorRackKeyword_DO_pForm;
        if (!keyword || keyword->formType != 4)
            keyword = 0;
        return actor->keywordQuery.HasKeyword(keyword, false);
    }
    return false;
}

Actor* Workshop_IsTurret_Workshop(Form* reference)
{
    if (reference)
    {
        Actor* actor = AsActor(reference);
        if (actor && Actor_IsImmobile(actor) && !HasExcludedKeyword(reference))
            return actor;
    }
    return 0;
}
}   // namespace ns_Workshop_IsTurret_Workshop

// @f4 0x1401eecf0
namespace ns_Workshop_IsMannequin {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
};

struct KeywordQuery
{
    virtual void Release();
    virtual bool HasKeyword(Form* keyword, bool includeInherited);
};

struct Actor : Form
{
    uint8_t referenceState[0x30];
    KeywordQuery keywordQuery;
};

extern Form* WorkshopArmorRackKeyword_DO_pForm;
bool Actor_IsImmobile(Actor* actor);

bool Workshop_IsMannequin(Form* reference)
{
    if (reference)
    {
        Actor* actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : 0;
        if (actor && Actor_IsImmobile(actor))
        {
            Form* keyword = WorkshopArmorRackKeyword_DO_pForm;
            if (!keyword || keyword->formType != 4)
                keyword = 0;
            if (actor->keywordQuery.HasKeyword(keyword, false))
                return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_IsMannequin

// @f4 0x1401eed60
namespace ns_Workshop_Repair {
class BSFixedString {
public:
  const char *data;
  BSFixedString(const char *apString) throw();
  ~BSFixedString() throw();
};

class Actor;
class ActorValueInfo;
class BGSKeyword;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

struct RefCountBase {
  virtual ~RefCountBase();
  virtual void DeleteThis();
  long refs;
  void Release() throw() { DeleteThis(); }
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() { return NotifyAnimationGraphImpl(arEventName); }
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESForm {
public:
  void **methods;
  void *pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  void SetDestroyed(bool abVal) throw();
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
class TESObjectREFR : public TESForm {
public:
  RefCountBase handleRef;
  char eventSinks[0x18];
  IAnimationGraphManagerHolder animGraphHolder;
  char keywordBase[8];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
};

enum ACTOR_LIFE_STATE { kAlive, kDying, kDead, kUnconscious, kReanimate, kRecycle, kRestrained, kEssentialDown };
struct ActorState {
  void *movementStateVtable;
  unsigned int moveMode : 14;
  unsigned int flyState : 3;
  ACTOR_LIFE_STATE lifeState : 4;
  unsigned int knockState : 4;
  unsigned int otherStates : 7;
  ACTOR_LIFE_STATE GetLifeState() const { return lifeState; }
  void SetLifeStateBits(ACTOR_LIFE_STATE aeState) { lifeState = aeState; }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x20];
  ActorState actorState;

  bool IsImmobile() const throw();
  void SetEssentialDown(bool abValue) throw();
  void SetUnconscious(bool abFlag) throw();
  void UpdateAfterRevive() throw() {
    typedef void (*Fn)(Actor *);
    reinterpret_cast<Fn>(methods[256])(this);
  }
};

class BGSDestructibleObjectForm {
public:
  static void ClearDestruction(TESObjectREFR *apRef) throw();
};
namespace PowerUtils {
bool ItemCanBePowered(const TESObjectREFR &arRefr) throw();
void SetInitialState(TESObjectREFR &arRefr) throw();
}

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *apObject) throw() : ptr(apObject) {
    if (ptr)
      _InterlockedIncrement(&ptr->handleRef.refs);
  }
  ~NiPointer() throw() {
    if (ptr) {
      RefCountBase *base = &ptr->handleRef;
      long count = _InterlockedExchangeAdd(&base->refs, -1) - 1;
      if ((count & 0x3ff) == 0)
        base->Release();
    }
  }
};

template <class E> class BSTEventSource {
public:
  void Notify(const E &arEvent) throw();
};

extern BGSKeyword *Workshop_WorkshopItemKeyword_pForm;

namespace Workshop {
struct ItemRepairedEvent {
  NiPointer<TESObjectREFR> workshop, item;
  ItemRepairedEvent(TESObjectREFR *apWorkshop, TESObjectREFR *apItem) : workshop(apWorkshop), item(apItem) {}
};
template <class E> BSTEventSource<E> &QSource() throw();
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();
bool IsPowered(TESObjectREFR &arRefr) throw();
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) throw();
void QueueResourceRecalculation(TESObjectREFR &arWorkshop) throw();

static inline bool IsLifeState(ACTOR_LIFE_STATE aeState, ACTOR_LIFE_STATE aeTarget) { return aeState == aeTarget; }

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

// src: PC_PDB_2019 0x1401eed60
void Repair(TESObjectREFR &arRepairRef) {
  BGSDestructibleObjectForm::ClearDestruction(&arRepairRef);
  arRepairRef.SetDestroyed(false);
  Actor *pActor = AsActor(&arRepairRef);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arRepairRef)) {
    const Actor *pTurret = IsTurret(&arRepairRef);
    if (pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f)) {
      if (IsLifeState(pActor->actorState.GetLifeState(), kUnconscious))
        pActor->actorState.SetLifeStateBits(kEssentialDown);
      pActor->SetEssentialDown(false);
      pActor->UpdateAfterRevive();
      if (PowerUtils::ItemCanBePowered(*pActor)) {
        bool bPowered = IsPowered(*pActor);
        if (bPowered)
          pActor->actorState.SetLifeStateBits(kUnconscious);
        pActor->SetUnconscious(!bPowered);
      }
      HandleTurretLifeStateChange(*pActor);
    }
  }
  TESObjectREFR *pWorkshop = arRepairRef.pExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
  if (pWorkshop)
    QSource<ItemRepairedEvent>().Notify(ItemRepairedEvent(pWorkshop, &arRepairRef));
  BSFixedString resetEvent("Reset");
  arRepairRef.animGraphHolder.NotifyAnimationGraph(resetEvent);
  PowerUtils::SetInitialState(arRepairRef);
  if (pWorkshop && !((arRepairRef.formFlags >> 24) & 1))
    QueueResourceRecalculation(*pWorkshop);
}
} // namespace Workshop
}   // namespace ns_Workshop_Repair

// @f4 0x1401eef60
namespace ns_Workshop_UpdateOffline {
// Clear while the work is still pending.
extern bool Workshop_bEnabled;
void Workshop_ProcessResourceRecalculations();

void Workshop_UpdateOffline()
{
    if (!Workshop_bEnabled)
    {
        Workshop_ProcessResourceRecalculations();
    }
}
}   // namespace ns_Workshop_UpdateOffline

// @f4 0x1401f2c20
namespace ns_Workshop_UpdateForegroundReferenceJob {
extern uint8_t Workshop_bEnabled;
extern uint8_t Workshop_bEditMode;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t Workshop_hPlacementItem;
extern uint8_t Workshop_bActiveEdit;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Result {
    uint32_t val;
    Result() {}
};

Result Workshop_UpdateForegroundReference_Workshop_FindWorkshopEditItem(void*, bool);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void**);
bool TESObjectREFR_IsSpline(void*);
Result Workshop_UpdateForegroundReference_Workshop_FindCurrentPowerGenerator(void*, bool);

void Workshop_UpdateForegroundReferenceJob(void* arg)
{
    void* out;
    if (Workshop_bEnabled != 0)
    {
        if (Workshop_bEditMode != 0)
        {
            if (Workshop_hPlacementItem == BSUntypedPointerHandle_21_5_hNull || Workshop_bActiveEdit == 0)
            {
                Workshop_UpdateForegroundReference_Workshop_FindWorkshopEditItem(arg, true);
            }
        }
        out = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &out);
        void* obj = out;
        if (obj != nullptr)
        {
            if (TESObjectREFR_IsSpline(obj))
            {
                Workshop_UpdateForegroundReference_Workshop_FindCurrentPowerGenerator(arg, false);
            }
            Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
            if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
            {
                ((void(*)(Inner*))inner->vtbl[1])(inner);
            }
        }
    }
}
}   // namespace ns_Workshop_UpdateForegroundReferenceJob

// @f4 0x1401f2ce0
namespace ns_Workshop_IsWorkshopActi {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* pointer, uint32_t value);
};

struct Object
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* Workshop_WorkshopKeyword_pForm;

bool Workshop_IsWorkshopActi(Object* object)
{
    void* pointer = Workshop_WorkshopKeyword_pForm;
    if (pointer != NULL && object->unknown050.unknown008(pointer, 0))
        return true;
    return false;
}
}   // namespace ns_Workshop_IsWorkshopActi

// @f4 0x1401f2e00
namespace ns_Workshop_IsWorkshopItem {
class BGSKeyword;
class ExtraDataList;
class TESObjectREFR;

extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;
extern BGSKeyword* Workshop_WorkshopKeyword_pForm;

extern TESObjectREFR* ExtraDataList_GetLinkedRef(const ExtraDataList* list, BGSKeyword* keyword, bool allowEmpty);

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* keyword, void* instanceData) const;
};

class TESObjectREFR {
public:
    virtual void VFunc000() {}
    virtual void VFunc001() {}
    virtual void VFunc002() {}
    virtual void VFunc003() {}
    virtual void VFunc004() {}
    virtual void VFunc005() {}
    virtual void VFunc006() {}
    virtual void VFunc007() {}
    virtual void VFunc008() {}
    virtual void VFunc009() {}
    virtual void VFunc00A() {}
    virtual void VFunc00B() {}
    virtual void VFunc00C() {}
    virtual void VFunc00D() {}
    virtual void VFunc00E() {}
    virtual void VFunc00F() {}
    virtual void VFunc010() {}
    virtual void VFunc011() {}
    virtual void VFunc012() {}
    virtual void VFunc013() {}
    virtual void VFunc014() {}
    virtual void VFunc015() {}
    virtual void VFunc016() {}
    virtual void VFunc017() {}
    virtual void VFunc018() {}
    virtual void VFunc019() {}
    virtual void VFunc01A() {}
    virtual void VFunc01B() {}
    virtual void VFunc01C() {}
    virtual void VFunc01D() {}
    virtual void VFunc01E() {}
    virtual void VFunc01F() {}
    virtual void VFunc020() {}
    virtual void VFunc021() {}
    virtual void VFunc022() {}
    virtual void VFunc023() {}
    virtual void VFunc024() {}
    virtual void VFunc025() {}
    virtual void VFunc026() {}
    virtual void VFunc027() {}
    virtual void VFunc028() {}
    virtual void VFunc029() {}
    virtual void VFunc02A() {}
    virtual void VFunc02B() {}
    virtual void VFunc02C() {}
    virtual void VFunc02D() {}
    virtual void VFunc02E() {}
    virtual void VFunc02F() {}
    virtual void VFunc030() {}
    virtual void VFunc031() {}
    virtual void VFunc032() {}
    virtual void VFunc033() {}
    virtual void VFunc034() {}
    virtual void VFunc035() {}
    virtual void VFunc036() {}
    virtual void VFunc037() {}
    virtual void VFunc038() {}
    virtual void VFunc039() {}
    virtual void VFunc03A() {}
    virtual void VFunc03B() {}
    virtual void VFunc03C() {}
    virtual void VFunc03D() {}
    virtual void VFunc03E() {}
    virtual void VFunc03F() {}
    virtual void VFunc040() {}
    virtual void VFunc041() {}
    virtual void VFunc042() {}
    virtual void VFunc043() {}
    virtual void VFunc044() {}
    virtual void VFunc045() {}
    virtual void VFunc046() {}
    virtual void VFunc047() {}
    virtual void VFunc048() {}
    virtual void VFunc049() {}
    virtual void VFunc04A() {}
    virtual void VFunc04B() {}
    virtual void VFunc04C() {}
    virtual void VFunc04D() {}
    virtual void VFunc04E() {}
    virtual void VFunc04F() {}
    virtual void VFunc050() {}
    virtual void VFunc051() {}
    virtual void VFunc052() {}
    virtual void VFunc053() {}
    virtual void VFunc054() {}
    virtual void VFunc055() {}
    virtual void VFunc056() {}
    virtual void VFunc057() {}
    virtual void VFunc058() {}
    virtual void VFunc059() {}
    virtual void VFunc05A() {}
    virtual void VFunc05B() {}
    virtual void VFunc05C() {}
    virtual void VFunc05D() {}
    virtual void VFunc05E() {}
    virtual void VFunc05F() {}
    virtual void VFunc060() {}
    virtual void VFunc061() {}
    virtual void VFunc062() {}
    virtual void VFunc063() {}
    virtual void VFunc064() {}
    virtual void VFunc065() {}
    virtual void VFunc066() {}
    virtual void VFunc067() {}
    virtual void VFunc068() {}
    virtual void VFunc069() {}
    virtual void VFunc06A() {}
    virtual void VFunc06B() {}
    virtual void VFunc06C() {}
    virtual void VFunc06D() {}
    virtual void VFunc06E() {}
    virtual void VFunc06F() {}
    virtual void VFunc070() {}
    virtual void VFunc071() {}
    virtual void VFunc072() {}
    virtual void VFunc073() {}
    virtual void VFunc074() {}
    virtual void VFunc075() {}
    virtual void VFunc076() {}
    virtual void VFunc077() {}
    virtual void VFunc078() {}
    virtual void VFunc079() {}
    virtual void VFunc07A() {}
    virtual void VFunc07B() {}
    virtual void VFunc07C() {}
    virtual void VFunc07D() {}
    virtual void VFunc07E() {}
    virtual void VFunc07F() {}
    virtual void VFunc080() {}
    virtual void VFunc081() {}
    virtual void VFunc082() {}
    virtual void VFunc083() {}
    virtual void VFunc084() {}
    virtual void VFunc085() {}
    virtual void VFunc086() {}
    virtual void VFunc087() {}
    virtual void VFunc088() {}
    virtual void VFunc089() {}
    virtual void VFunc08A() {}
    virtual void VFunc08B() {}
    virtual void VFunc08C() {}
    virtual void VFunc08D() {}
    virtual void VFunc08E() {}
    virtual void VFunc08F() {}
    virtual void VFunc090() {}
    virtual void VFunc091() {}
    virtual void VFunc092() {}
    virtual void VFunc093() {}
    virtual void VFunc094() {}
    virtual void VFunc095() {}
    virtual void VFunc096() {}
    virtual void VFunc097() {}
    virtual void VFunc098() {}
    virtual void VFunc099() {}
    virtual void VFunc09A() {}
    virtual void VFunc09B() {}
    virtual void VFunc09C() {}
    virtual void VFunc09D() {}
    virtual void VFunc09E() {}
    virtual void VFunc09F() {}
    virtual void VFunc0A0() {}
    virtual void VFunc0A1() {}
    virtual void VFunc0A2() {}
    virtual void VFunc0A3() {}
    virtual void VFunc0A4() {}
    virtual void VFunc0A5() {}
    virtual void VFunc0A6() {}
    virtual void VFunc0A7() {}
    virtual void VFunc0A8() {}
    virtual void VFunc0A9() {}
    virtual void VFunc0AA() {}
    virtual void VFunc0AB() {}
    virtual void VFunc0AC() {}
    virtual void VFunc0AD() {}
    virtual void VFunc0AE() {}
    virtual void VFunc0AF() {}
    virtual void VFunc0B0() {}
    virtual void VFunc0B1() {}
    virtual void VFunc0B2() {}
    virtual void VFunc0B3() {}
    virtual void VFunc0B4() {}
    virtual void VFunc0B5() {}
    virtual void VFunc0B6() {}
    virtual void VFunc0B7() {}
    virtual void VFunc0B8() {}
    virtual void VFunc0B9() {}
    virtual void VFunc0BA() {}
    virtual void VFunc0BB() {}
    virtual void VFunc0BC() {}
    virtual void VFunc0BD() {}
    virtual void VFunc0BE() {}
    virtual void VFunc0BF() {}
    virtual bool IsDead(bool notEssential) const;

    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x35];
    IKeywordFormBase keywordBase;
    uint8_t pad58[0xa8];
    ExtraDataList* extraList;

    bool HasKeyword(const BGSKeyword* keyword) const {
        return keyword && keywordBase.HasKeyword(keyword, 0);
    }
};

namespace Workshop {
// src: PC_PDB_2019 0x1401f2e00
bool IsWorkshopItem(const TESObjectREFR& arRefr) {
    bool isWorkshop = true;
    const TESObjectREFR* actor = (arRefr.formType == 0x41) ? &arRefr : 0;
    if (actor) {
        isWorkshop = !arRefr.IsDead(true);
    }
    if (isWorkshop) {
        TESObjectREFR* linked = ExtraDataList_GetLinkedRef(arRefr.extraList, Workshop_WorkshopItemKeyword_pForm, true);
        if (linked) {
            isWorkshop = linked->HasKeyword(Workshop_WorkshopKeyword_pForm);
        } else {
            isWorkshop = false;
        }
    }
    return isWorkshop;
}
}
}   // namespace ns_Workshop_IsWorkshopItem

// @f4 0x1401f2e80
namespace ns_Workshop_IsInventoryItem {
extern "C" bool TESContainer_ContainerCanHoldForm(void* self);

struct Cls {
    void** vtable;
    uint8_t unk08[0xd8];
    void* ptr0e0;
};

extern "C" bool Workshop_IsInventoryItem(Cls* self)
{
    void* result = reinterpret_cast<void*(*)(Cls*)>(self->vtable[0x5a8 / 8])(self);
    bool flag = (result == nullptr);
    bool other = TESContainer_ContainerCanHoldForm(self->ptr0e0);
    if (other && flag) {
        return true;
    }
    return false;
}
}   // namespace ns_Workshop_IsInventoryItem

// @f4 0x1401f2ee0
namespace ns_Workshop_IsActiveEditItem {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char Workshop_bActiveEdit;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern unsigned int Workshop_hPlacementItem;
Result0* TESObjectREFR_GetHandle(unsigned __int64, void*);

unsigned char Workshop_IsActiveEditItem(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	if (Workshop_bActiveEdit)
	{
	if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull)
	{
	Result0* r0 = TESObjectREFR_GetHandle(auiArg0, &kLocal10);
	if (Workshop_hPlacementItem == r0->u0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Workshop_IsActiveEditItem

// @f4 0x1401f2f30
namespace ns_Workshop_IsSelectedWorkshopItem {
extern uint32_t Workshop_hPlacementItem;

uint32_t* TESObjectREFR_GetHandle(void* object, uint32_t* handle);

// True when the handle TESObjectREFR_GetHandle produces for the object equals Workshop_hPlacementItem.
bool Workshop_IsSelectedWorkshopItem(void* object)
{
    uint32_t handle;
    return *TESObjectREFR_GetHandle(object, &handle) == Workshop_hPlacementItem;
}
}   // namespace ns_Workshop_IsSelectedWorkshopItem

// @f4 0x1401f30f0
namespace ns_Workshop_DumpPowerGrids {
// Always false (a trivial override).
bool Workshop_DumpPowerGrids()
{
    return false;
}
}   // namespace ns_Workshop_DumpPowerGrids

// @f4 0x1401f3b50
namespace ns_Workshop_UnstackItem {
extern "C" {
    extern void* WorkshopStackedItemParentObject_pForm;
    extern void TESObjectREFR_SetLinkedRef(void* rcx, uint32_t rdx, void* r8);
}

extern "C" void Workshop_UnstackItem(void* rcx, uint32_t rdx, void* r8)
{
    void* ptr = WorkshopStackedItemParentObject_pForm;

    if (ptr != nullptr)
    {
        TESObjectREFR_SetLinkedRef(rcx, 0, ptr);
    }
}
}   // namespace ns_Workshop_UnstackItem

// @f4 0x1401f3be0
namespace ns_Workshop_GetWorkshopPickRef {
extern uint32_t Workshop_hPlacementItem; // the default value

struct Object
{
    Object* Workshop_GetWorkshopPickRef();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Workshop_GetWorkshopPickRef()
{
    value = Workshop_hPlacementItem;
    return this;
}
}   // namespace ns_Workshop_GetWorkshopPickRef

// @f4 0x1401f3dd0
namespace ns_Workshop_RegisterForItemPlaced {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemPlacedEvent(Object* object);
void BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemPlaced(Object* object)
{
    BSTEventSource_Workshop_ItemPlacedEvent_RegisterSink(Workshop_QSource_Workshop_ItemPlacedEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForItemPlaced

// @f4 0x1401f3e00
namespace ns_Workshop_UnregisterForItemPlaced {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemPlacedEvent(Object* object);
void BSTEventSource_Workshop_ItemPlacedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemPlaced(Object* object)
{
    BSTEventSource_Workshop_ItemPlacedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemPlacedEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForItemPlaced

// @f4 0x1401f3e30
namespace ns_Workshop_RegisterForItemRepaired {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemRepairedEvent(Object* object);
void BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemRepaired(Object* object)
{
    BSTEventSource_Workshop_ItemRepairedEvent_RegisterSink(Workshop_QSource_Workshop_ItemRepairedEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForItemRepaired

// @f4 0x1401f3e60
namespace ns_Workshop_UnregisterForItemRepaired {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemRepairedEvent(Object* object);
void BSTEventSource_Workshop_ItemRepairedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemRepaired(Object* object)
{
    BSTEventSource_Workshop_ItemRepairedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemRepairedEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForItemRepaired

// @f4 0x1401f3e90
namespace ns_Workshop_RegisterForItemDestroyed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemDestroyedEvent(Object* object);
void BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemDestroyed(Object* object)
{
    BSTEventSource_Workshop_ItemDestroyedEvent_RegisterSink(Workshop_QSource_Workshop_ItemDestroyedEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForItemDestroyed

// @f4 0x1401f3ec0
namespace ns_Workshop_UnregisterForItemDestroyed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemDestroyedEvent(Object* object);
void BSTEventSource_Workshop_ItemDestroyedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemDestroyed(Object* object)
{
    BSTEventSource_Workshop_ItemDestroyedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemDestroyedEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForItemDestroyed

// @f4 0x1401f3ef0
namespace ns_Workshop_RegisterForItemMoved {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemMovedEvent(Object* object);
void BSTEventSource_Workshop_ItemMovedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemMoved(Object* object)
{
    BSTEventSource_Workshop_ItemMovedEvent_RegisterSink(Workshop_QSource_Workshop_ItemMovedEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForItemMoved

// @f4 0x1401f3f20
namespace ns_Workshop_UnregisterForItemMoved {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemMovedEvent(Object* object);
void BSTEventSource_Workshop_ItemMovedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemMoved(Object* object)
{
    BSTEventSource_Workshop_ItemMovedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemMovedEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForItemMoved

// @f4 0x1401f3f50
namespace ns_Workshop_RegisterForItemGrabbed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemGrabbedEvent(Object* object);
void BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForItemGrabbed(Object* object)
{
    BSTEventSource_Workshop_ItemGrabbedEvent_RegisterSink(Workshop_QSource_Workshop_ItemGrabbedEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForItemGrabbed

// @f4 0x1401f3f80
namespace ns_Workshop_UnregisterForItemGrabbed {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_ItemGrabbedEvent(Object* object);
void BSTEventSource_Workshop_ItemGrabbedEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForItemGrabbed(Object* object)
{
    BSTEventSource_Workshop_ItemGrabbedEvent_UnregisterSink(Workshop_QSource_Workshop_ItemGrabbedEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForItemGrabbed

// @f4 0x1401f3fb0
namespace ns_Workshop_RegisterForPowerOn {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOnEvent(Object* object);
void BSTEventSource_Workshop_PowerOnEvent_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_RegisterForPowerOn(Object* object)
{
    BSTEventSource_Workshop_PowerOnEvent_RegisterSink(Workshop_QSource_Workshop_PowerOnEvent(object), object);
}
}   // namespace ns_Workshop_RegisterForPowerOn

// @f4 0x1401f3fe0
namespace ns_Workshop_UnregisterForPowerOn {
struct Object;
struct Owner;
Owner* Workshop_QSource_Workshop_PowerOnEvent(Object* object);
void BSTEventSource_Workshop_PowerOnEvent_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void Workshop_UnregisterForPowerOn(Object* object)
{
    BSTEventSource_Workshop_PowerOnEvent_UnregisterSink(Workshop_QSource_Workshop_PowerOnEvent(object), object);
}
}   // namespace ns_Workshop_UnregisterForPowerOn

// @f4 0x1401f5330
namespace ns_Workshop_RequestScrapPlacementItem {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool Workshop_WorkshopCanScrapRef(void* self, uint32_t flags);
extern "C" void Workshop_RequestScrapRef(void* self, void* arg);
extern "C" char Workshop_hPlacementItem;
extern "C" uint8_t Workshop_MultiSelect;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool Workshop_RequestScrapPlacementItem(void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (Workshop_MultiSelect == 0) {
            if (Workshop_WorkshopCanScrapRef(ptr, 0)) {
                Workshop_RequestScrapRef(ptr, arg);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return false;
}
}   // namespace ns_Workshop_RequestScrapPlacementItem

// @f4 0x1401f54f0
namespace ns_Workshop_AdjustScrapComponentCount_TESObjectREFR_TESForm_u_int {
// The fallback getter.  src: traced callee
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* p);

// The forwarding target.  src: traced callee
extern "C" void Workshop_AdjustScrapComponentCount_TESBoundObject_TESForm_u_int(void* x, void* a2, uint32_t a3);

// The effect.  src: reasoned name
struct Effect {
    uint8_t m_pad000[0x1a];
    uint8_t m_ucKind1a;     // +0x1a
    uint8_t m_pad01b[0xc5];
    void* m_pField0e0;      // +0xe0
};

// Resolves the effect and forwards the arguments.  src: reasoned name
void Workshop_AdjustScrapComponentCount_TESObjectREFR_TESForm_u_int(Effect* self, void* a2, uint32_t a3)
{
    Effect* p = (self->m_ucKind1a == 0x41) ? self : 0;
    void* x;

    if (p)
        x = TESObjectREFR_GetOriginalObjectReference(self);
    else
        x = self->m_pField0e0;

    Workshop_AdjustScrapComponentCount_TESBoundObject_TESForm_u_int(x, a2, a3);
}
}   // namespace ns_Workshop_AdjustScrapComponentCount_TESObjectREFR_TESForm_u_int

// @f4 0x1401f5540
namespace ns_Workshop_AdjustScrapComponentCount_TESBoundObject_TESForm_u_int {
extern unsigned char Workshop_ScrappableItemsMap_uiSize[];
extern unsigned char Workshop_ScrappableItemsMap_pTerminator[];
extern unsigned char Workshop_ScrappableItemsMap_pTable[];
unsigned char TESContainer_ContainerCanHoldForm();
unsigned int GamePlayFormulas_GetAdjustedScrapCount(TESForm const&, unsigned int, bool, bool);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(void*, int, int);

static __forceinline void Help_1(__int64& v1044, __int64& v1043, __int64& v1042, __int64& v1045)
{
    v1044 = (__int64)(v1043 & v1042);
    v1045 = (__int64)(v1044 << (unsigned char)4);
}

unsigned int Workshop_AdjustScrapComponentCount_TESBoundObject_TESForm_u_int(__int64 a0, __int64 a1, int a2)
{
    unsigned int v1006;
    unsigned char v1013;
    unsigned int v1022;
    bool v1053;
    bool v1050;
    __int64 v1007;
    __int64 v1008;

    v1006 = (unsigned int)(a2);
    v1007 = a1;
    {
        __int64& v1008_in1 = v1008;
        __int64 a0_in1 = a0;
        unsigned char& v1013_in1 = v1013;
        unsigned int& v1022_in1 = v1022;
        v1008_in1 = a0_in1;
        v1013_in1 = (unsigned char)TESContainer_ContainerCanHoldForm();
        v1022_in1 = (unsigned int)v1013_in1;
    }
    if (v1008 != 0) {
        int v_lh2;
        __int64 v1040;
        unsigned int v1023;

        unsigned int v1041;
        __int64 v1042;
        __int64 v1043;
        __int64 v1044;
        __int64 v1045;
        __int64 v1046;

        unsigned int v1048;

        v1023 = *(unsigned int*)((char*)(v1008) + 20);
        BSCRC32_GenerateCRC_u_int_u_int_u_int((void*)&v_lh2, (int)v1023, 0);
        v1040 = *(__int64*)Workshop_ScrappableItemsMap_pTable;
        __int64 v1047;
        if (v1040 != 0) {
            v1041 = *(unsigned int*)Workshop_ScrappableItemsMap_uiSize;
            v1042 = (__int64)(unsigned int)v_lh2;
            v1043 = (__int64)(unsigned int)(v1041 - 1);
            Help_1(v1044, v1043, v1042, v1045);
            v1046 = (__int64)(v1045 + v1040);
            if (v1046 != 0) {
                if (*(__int64*)((char*)(v1046) + 8) != 0) {
                    v1047 = *(__int64*)Workshop_ScrappableItemsMap_pTerminator;
                    Lloop:;
                    if (*(int*)((char*)(v1046)) == (int)(v1023)) goto Lfound;
                    v1046 = (__int64)(*(__int64*)((char*)(v1046) + 8));
                    if (v1046 != 0) {
                        if (v1046 != v1047) goto Lloop;
                    }
                }
            }
        }
        if ((unsigned char)(v1022) == (unsigned char)0) goto LsetTrue;
        Lfound:;
        v1053 = false;
        if ((unsigned char)(v1022) == (unsigned char)0) goto Ldone;
        v1048 = (unsigned int)(*(unsigned char*)((char*)(v1008) + 26));
        if ((unsigned char)(v1048) != (unsigned char)43) {
            if ((unsigned char)(v1048) != (unsigned char)29) goto Ldone;
        }
        LsetTrue:;
        v1053 = true;
        Ldone:;
        v1050 = (*(unsigned char*)((char*)(v1008) + 26) == (unsigned char)35);
    } else {
        v1053 = false;
        v1050 = false;
    }
    return GamePlayFormulas_GetAdjustedScrapCount(*(TESForm const*)(v1007), v1006, v1053, v1050);
}
}   // namespace ns_Workshop_AdjustScrapComponentCount_TESBoundObject_TESForm_u_int

// @f4 0x1401f5610
namespace ns_Workshop_FindNearestValidWorkshop {
struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};

struct Object;

struct Inner
{
    Vec3* pos;
    float* radius;
    Object* self;
    void** result;
};

struct Outer
{
    void** target;
    Inner* inner;
};

extern void* tes_2;
extern float real_7f7fffff;

void TES_ForEachLoadedCell_lambda_1b331e43(void* manager, Outer* functor, int flags);

struct Object
{
    char pad[0xb8];
    void* target;       // 0xb8
    char padc0[0x10];
    Vec3 pos; // 0xd0
    void* Workshop_FindNearestValidWorkshop();
};

void* Object::Workshop_FindNearestValidWorkshop()
{
    void* result = 0;
    void* target = this->target;
    if (target) {
        Vec3 position(pos);
        float radius = real_7f7fffff;
        Inner inner = { &position, &radius, this, &result };
        Outer outer = { &target, &inner };
        TES_ForEachLoadedCell_lambda_1b331e43(tes_2, &outer, 0);
    }
    return result;
}
}   // namespace ns_Workshop_FindNearestValidWorkshop

// @f4 0x1401f56c0
namespace ns_Workshop_EnumerateLoadedWorkshops {
struct Record
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t type;
};

struct Object
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct Manager
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Object* collection;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Record* target;
};

extern Manager* tes_2;

Record** GridCellArray_Get(Object* collection, uint32_t index, uint32_t subIndex);
Record* TES_GetSkyCell(Manager* manager);
void TESObjectCELL_ForEachReference_lambda_1ffa9604(Record* record, void** output);

void Workshop_EnumerateLoadedWorkshops(void* arg)
{
    Manager* manager = tes_2;
    void* collected = arg;

    if (manager->target != 0)
    {
        TESObjectCELL_ForEachReference_lambda_1ffa9604(manager->target, &collected);
        return;
    }

    Object* collection = manager->collection;
    for (uint32_t index = 0; index < collection->count; ++index)
    {
        for (uint32_t subIndex = 0; subIndex < collection->count; ++subIndex)
        {
            Record* candidate = *GridCellArray_Get(collection, index, subIndex);
            if (candidate != 0 && candidate->type == 8)
                TESObjectCELL_ForEachReference_lambda_1ffa9604(candidate, &collected);
        }
    }

    Record* result = TES_GetSkyCell(manager);
    if (result != 0 && result->type == 8)
        TESObjectCELL_ForEachReference_lambda_1ffa9604(result, &collected);
}
}   // namespace ns_Workshop_EnumerateLoadedWorkshops

// @f4 0x1401f5770
namespace ns_Workshop_SetIsWorkshopItem {
// Workshop_SetIsWorkshopItem: 127 bytes.
// Real name (PC_PDB_2019): Workshop::SetIsWorkshopItem
// Declaration: void Workshop::SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
// Decorated: ?SetIsWorkshopItem@Workshop@@YAXAEAVTESObjectREFR@@_NPEAV2@@Z
// Original source file: Shared/misc/Workshop.cpp
// Tag it: // src: PC_PDB_2019 0x1401f5770   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1401f5770` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

class BGSKeyword;
class BGSLocationRefType;
class BGSLocation;

class TESObjectREFR
{
public:
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);
    BGSLocationRefType* GetBaseLocationRefType() const;
    BGSLocation* GetCurrentLocation() const;
};

class BGSLocation
{
public:
    void AddNewSpecialRef(TESObjectREFR* apRef, BGSLocationRefType* apType);
};

extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

namespace Workshop
{
    // src: PC_PDB_2019 0x1401f5770
    void SetIsWorkshopItem(TESObjectREFR& arRefr, bool abValue, TESObjectREFR* apWorkshop)
    {
        if (abValue && apWorkshop) {
            arRefr.SetLinkedRef(apWorkshop, Workshop_WorkshopItemKeyword_pForm);
        } else {
            arRefr.SetLinkedRef(nullptr, Workshop_WorkshopItemKeyword_pForm);
        }
        if (apWorkshop) {
            BGSLocationRefType* pRefType = arRefr.GetBaseLocationRefType();
            if (pRefType) {
                apWorkshop->GetCurrentLocation()->AddNewSpecialRef(&arRefr, abValue ? pRefType : nullptr);
            }
        }
    }
}
}   // namespace ns_Workshop_SetIsWorkshopItem

// @f4 0x1401f5800
namespace ns_Workshop_GetWorkshop {
extern "C" void* Workshop_WorkshopItemKeyword_pForm;
extern "C" void ExtraDataList_GetLinkedRef(void* rcx, void* rdx, uint8_t r8b);

void Workshop_GetWorkshop(void* rcx) {
    void* rdx = Workshop_WorkshopItemKeyword_pForm;
    void* ptr_100 = *(void**)((uint8_t*)rcx + 0x100);
    uint8_t r8b = 1;

    ExtraDataList_GetLinkedRef(ptr_100, rdx, r8b);
}
}   // namespace ns_Workshop_GetWorkshop

// @f4 0x1401f5860
namespace ns_Workshop_GetMapMarkerFromWorkshop {
// Finds the object registered for the host.  src: reasoned name
extern "C" void* TESObjectREFR_GetCurrentLocation(void* host);

// Hands the found object to the callback with the result slot.  src: reasoned name
extern "C" void BGSLocation_ForEachSpecialRef_lambda_420da21a(void* object, int** result);

// A global registration table that must exist before the check runs.  src: reasoned name
extern "C" void* Workshop_WorkshopKeyword_pForm;

// The virtual table of the sub-object at 0x50.  src: reasoned name
struct SubVTable {
    void* unused00;                                          // 0x00
    bool (*check)(void* sub, void* table, int32_t mode);     // 0x08
};

// A sub-object embedded at 0x50 of the host.  src: reasoned name
struct SubObject {
    SubVTable* vtable;  // 0x00
};

// The host owning the sub-object.  src: reasoned name
struct Host {
    uint8_t pad000[0x50];
    SubObject sub;  // 0x50
};

// Looks the host's object up and stores the result through the caller's slot when the
// sub-object accepts the registration table.  src: reasoned name
int* Workshop_GetMapMarkerFromWorkshop(int* result, Host* host)
{
    void* object = TESObjectREFR_GetCurrentLocation(host);
    *result = 0;

    if (object != NULL && Workshop_WorkshopKeyword_pForm != NULL) {
        if (host->sub.vtable->check(&host->sub, Workshop_WorkshopKeyword_pForm, 0)) {
            int* slot = result;
            BGSLocation_ForEachSpecialRef_lambda_420da21a(object, &slot);
        }
    }
    return result;
}
}   // namespace ns_Workshop_GetMapMarkerFromWorkshop

// @f4 0x1401f58e0
namespace ns_Workshop_QSharedWorkshopContainer {
extern uint32_t Workshop_hSharedWorkshopContainer; // the default value

struct Object
{
    Object* Workshop_QSharedWorkshopContainer();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Workshop_QSharedWorkshopContainer()
{
    value = Workshop_hSharedWorkshopContainer;
    return this;
}
}   // namespace ns_Workshop_QSharedWorkshopContainer

// @f4 0x1401f5b80
namespace ns_Workshop_GetRecipeDisplayName {
extern void *pSplineEndpointMarker;
extern void *sWireDisplayName_uValue_str;
extern void *TESFullName_GetFullName_TESForm(void *state);
// src: reasoned — resolves an object's state, using the shared default when
// selected.
void *ResolveObjectStateOrDefault(const void *object) {
  void *state = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(object) + 0x60);
  if (pSplineEndpointMarker != state) {
    return TESFullName_GetFullName_TESForm(state);
  }
  return sWireDisplayName_uValue_str;
}
}   // namespace ns_Workshop_GetRecipeDisplayName

// @f4 0x1401f5ba0
namespace ns_Workshop_GetRecipe_TESObjectREFR {
struct Obj
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uField14;
};

struct Self
{
    uint8_t  m_auGap00[0x1a];
    uint8_t  m_byte1a;
    uint8_t  m_auGap1b[0xc5];
    Obj*     m_pFieldE0;
};

extern "C" Obj* TESObjectREFR_GetOriginalObjectReference(Self* self);
extern "C" void* Workshop_GetRecipe_u_int(uint32_t x);

void* Workshop_GetRecipe_TESObjectREFR(Self* self)
{
    Self* q = (self->m_byte1a == 0x41) ? self : NULL;
    Obj* p = q ? TESObjectREFR_GetOriginalObjectReference(self) : self->m_pFieldE0;
    return Workshop_GetRecipe_u_int(p->m_uField14);
}
}   // namespace ns_Workshop_GetRecipe_TESObjectREFR

// @f4 0x1401f5be0
namespace ns_Workshop_GetRecipe_u_int {
// src: PC_PDB_2019 0x1401f5be0
// Shared/misc/Workshop.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// TESForm, only the members these functions read.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char cFormType;
};

class BGSConstructibleObject : public TESForm
{
};

namespace Workshop
{
    BGSConstructibleObject* GetRecipe(unsigned int aFormID);
}

// the recipe form ID of each workshop object, by form ID
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> Workshop_BuildableItemsMap;

BGSConstructibleObject* Workshop::GetRecipe(unsigned int aFormID)
{
    BGSConstructibleObject* pRecipe = 0;
    unsigned int uiRecipeID;
    if (Workshop_BuildableItemsMap.GetValue(aFormID, uiRecipeID))
        pRecipe = static_cast<BGSConstructibleObject*>(TESForm::GetFormByNumericID(uiRecipeID));
    return pRecipe;
}
}   // namespace ns_Workshop_GetRecipe_u_int

// @f4 0x1401f5c70
namespace ns_Workshop_IsRecalculateResourcesQueued {
// addr: 0x1401f5c70
// src: reasoned


struct BSReadWriteLock
{
	uint32_t writerThread;
	uint32_t lockValue;
};

extern void BSReadWriteLock_LockForRead(BSReadWriteLock* a_lock) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* a_lock) throw();

struct BSAutoReadLock
{
	explicit BSAutoReadLock(BSReadWriteLock* a_lock) : lock(a_lock)
	{
		if (lock) {
			BSReadWriteLock_LockForRead(lock);
		}
	}

	~BSAutoReadLock()
	{
		if (lock) {
			BSReadWriteLock_UnlockRead(lock);
		}
	}

	BSReadWriteLock* lock;
};

struct IDList
{
	BSReadWriteLock lock;
	BSTArrayHeapAllocator alloc;
	BSTArrayBase base;
};

extern IDList Workshop_RecalculateResourcesALock;

class Form
{
public:
	const uint32_t* TESObjectREFR_GetHandle(uint32_t& a_buffer) throw();
	bool Workshop_IsRecalculateResourcesQueued();
};

bool Form::Workshop_IsRecalculateResourcesQueued()
{
	BSAutoReadLock guard(&Workshop_RecalculateResourcesALock.lock);
	uint32_t buffer;
	const uint32_t* key = TESObjectREFR_GetHandle(buffer);
	uint32_t index = static_cast<uint32_t>(-1);
	const uint32_t count = Workshop_RecalculateResourcesALock.base.size;
	for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
		if (static_cast<const uint32_t*>(Workshop_RecalculateResourcesALock.alloc.data)[i] == *key) {
			index = i;
		}
	}
	return index < static_cast<uint32_t>(-1);
}
}   // namespace ns_Workshop_IsRecalculateResourcesQueued

// @f4 0x1401f5cf0
namespace ns_Workshop_IsRecalculateResourcesProcessing {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

class TESObjectREFR;
extern BSSpinLock Workshop_RecalculateResourcesALock;
extern uint32_t Workshop_RecalculateResourcesCurrentlyProcessing;
uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* reference, uint32_t* handle);

// src: locked comparison of a reference handle with the stored handle.
bool MatchesStoredReferenceHandle(TESObjectREFR* reference)
{
    BSReadWriteLock_LockForRead(&Workshop_RecalculateResourcesALock);
    uint32_t handle;
    bool matches = Workshop_RecalculateResourcesCurrentlyProcessing == *TESObjectREFR_GetHandle(reference, &handle);
    BSReadWriteLock_UnlockRead(&Workshop_RecalculateResourcesALock);
    return matches;
}
}   // namespace ns_Workshop_IsRecalculateResourcesProcessing

// @f4 0x1401f6170
namespace ns_Workshop_CalculatePowerRating {
// Lock guarding an extra-data list; its count is volatile in the engine.  src: PDB 1.10.155
struct BSReadWriteLock
{
    unsigned int writerThread;
    volatile unsigned int lock;
};

// Base of every extra-data record.  src: PDB 1.10.155
struct BSExtraData
{
    void* vtable;
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// The head/tail of an extra-data chain.  src: PDB 1.10.155
struct BaseExtraList
{
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// Reference-counted list of extras attached to a reference.  src: PDB 1.10.155
struct ExtraDataList
{
    unsigned int refCount;
    BaseExtraList extraData;
    BSReadWriteLock extraRWLock;
};

struct TESObjectREFR
{
    char pad[0x100];
    ExtraDataList* spExtraList;
};

// A power grid records the capacity available to it and the load on it.  src: PDB 1.10.155
struct PowerGrid
{
    char pad[0x68];
    float fCapacity;
    float fLoad;
};

struct GridCursor
{
    PowerGrid** pCurrent;
};

struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

namespace Workshop
{

struct ExtraData : BSExtraData
{
    void* pCurrentPowerGrid;
    PowerGridArray PowerGridA;
    PowerGridArray DeletedItemA;
    int PowerRating;
    bool OffGridItems;
};

// Captures the two values the linked-ref visitor writes back.  src: PDB 1.10.155
struct PowerRatingVisitor
{
    bool* allReceiversPowered;
    ExtraData** pworkbenchExtra;
};

} // namespace Workshop

extern "C" void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
extern "C" Workshop::ExtraData* BaseExtraList_GetExtraData(BaseExtraList* list, unsigned char type);
extern "C" void ExtraDataList_ForEachLinkedRefChild_lambda_62556a53(ExtraDataList* list, Workshop::PowerRatingVisitor* visitor, unsigned __int64 keyword);

extern unsigned __int64 Workshop_WorkshopItemKeyword_pForm;

// Holds the extra-data lock for the duration of the lookup.
struct ReadGuard
{
    BSReadWriteLock* pLock;
    explicit ReadGuard(BSReadWriteLock* lock) : pLock(lock) { BSReadWriteLock_LockForRead(pLock); }
    ~ReadGuard() { if (pLock != nullptr) BSReadWriteLock_UnlockRead(pLock); }
};

namespace Workshop
{

// Recomputes a workshop's power rating from the grids linked to its workbench.  // src: PC_PDB_2019 0x1401f6170
void CalculatePowerRating(const TESObjectREFR& arWorkshop)
{
    ExtraDataList* pExtra = arWorkshop.spExtraList;
    BSReadWriteLock* pLock = &pExtra->extraRWLock;
    bool allReceiversPowered = true;
    float gridExcessOrOverload = 0.0f;
    ExtraData* pExtraData;
    ExtraData* pworkbenchExtra;
    {
        ReadGuard guard(pLock);
        pExtraData = BaseExtraList_GetExtraData(&pExtra->extraData, 0xBF);
    }
    pworkbenchExtra = pExtraData;
    if (pExtraData != nullptr)
    {
        PowerGrid** end = nullptr;
        GridCursor begin = { nullptr };
        if (pExtraData->PowerGridA.size == 0)
            begin.pCurrent = nullptr;
        else
            begin.pCurrent = static_cast<PowerGrid**>(pExtraData->PowerGridA.data);
        if (pExtraData->PowerGridA.size == 0)
            end = nullptr;
        else
            end = static_cast<PowerGrid**>(pExtraData->PowerGridA.data) + pExtraData->PowerGridA.size;
        PowerGrid* grid;
        if (begin.pCurrent != end)
        {
            do
            {
                grid = *begin.pCurrent;
                if (grid != nullptr)
                    gridExcessOrOverload += grid->fCapacity - grid->fLoad;
                if (!(gridExcessOrOverload > 0.0f))
                    break;
                ++begin.pCurrent;
            } while (begin.pCurrent != end);
        }
        if (gridExcessOrOverload >= 0.0f)
        {
            PowerRatingVisitor visitor;
            visitor.allReceiversPowered = &allReceiversPowered;
            visitor.pworkbenchExtra = &pworkbenchExtra;
            ExtraDataList_ForEachLinkedRefChild_lambda_62556a53(arWorkshop.spExtraList, &visitor, Workshop_WorkshopItemKeyword_pForm);
            pExtraData = pworkbenchExtra;
        }
        pExtraData->PowerRating = static_cast<int>(gridExcessOrOverload);
        pworkbenchExtra->OffGridItems = !allReceiversPowered;
    }
}

} // namespace Workshop
}   // namespace ns_Workshop_CalculatePowerRating

// @f4 0x1401f6510
namespace ns_Workshop_CheckWire {
class TESForm;
class BGSConstructibleObject {
public:
    TESForm* GetCreatedItem() const {
        return *reinterpret_cast<TESForm* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }
};
extern TESForm* pSplineEndpointMarker;
namespace Workshop {
// src: PC_PDB_2019 0x1401f6510
bool CheckWire(BGSConstructibleObject* object) {
    TESForm* createdItem = object ? object->GetCreatedItem() : 0;
    return createdItem && createdItem == pSplineEndpointMarker;
}
}
}   // namespace ns_Workshop_CheckWire

// @f4 0x1401f6540
namespace ns_Workshop_GetIsWireArt {
extern void *WorkshopIconWire_pForm;
// src: reasoned — dispatches an optional object's embedded observer interface.
bool DispatchOptionalObjectObserver(void *object) {
  if (object) {
    void *component = static_cast<uint8_t *>(object) + 0x70;
    typedef bool (*Dispatch)(void *, void *, uint32_t);
    Dispatch *methods = *static_cast<Dispatch **>(component);
    return methods[1](component, WorkshopIconWire_pForm, 0);
  }
  return false;
}
}   // namespace ns_Workshop_GetIsWireArt

// @f4 0x1401f6570
namespace ns_Workshop_GetWorkshopLinkedRefKeyword {
extern void* Workshop_WorkshopItemKeyword_pForm;

void* Workshop_GetWorkshopLinkedRefKeyword()
{
    return Workshop_WorkshopItemKeyword_pForm;
}
}   // namespace ns_Workshop_GetWorkshopLinkedRefKeyword

// @f4 0x1401f6580
namespace ns_Workshop_InitWorkshopItem {
extern "C" bool TESForm_IsCreated(void* self);
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void AddUnique_Workshop_2(void* a, void* b);
extern "C" void* Workshop_WorkshopKeyword_pForm;
extern "C" char AllWorkshopsA;

struct Cls {
    uint8_t unk00[0x50];
    void* vtable50;
};

extern "C" void Workshop_InitWorkshopItem(Cls* self)
{
    if (TESForm_IsCreated(self)) {
        return;
    }
    void* p = Workshop_WorkshopKeyword_pForm;
    if (p == nullptr) {
        return;
    }
    void* vt = self->vtable50;
    if (!reinterpret_cast<bool(__fastcall*)(void*, void*, uint32_t)>(reinterpret_cast<void**>(vt)[1])(&self->vtable50, p, 0)) {
        return;
    }
    uint8_t buf[8];
    void* r = TESObjectREFR_GetHandle(self, buf);
    AddUnique_Workshop_2(&AllWorkshopsA, r);
}
}   // namespace ns_Workshop_InitWorkshopItem

// @f4 0x1401f65e0
namespace ns_Workshop_QAllWorkshopsArray {
// src: reasoned name

extern unsigned char AllWorkshopsA[];

void* Workshop_QAllWorkshopsArray()
{
    return AllWorkshopsA;
}
}   // namespace ns_Workshop_QAllWorkshopsArray

// @f4 0x1401f65f0
namespace ns_Workshop_GetStoredItemCount {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
};

// Holds a read lock for its scope.
// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const throw();

    void* pHead;
    void* ppTail;
    void* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList: the base list at 0x8, its lock at 0x20)
class ExtraDataList
{
public:
    virtual ~ExtraDataList();

    BaseExtraList kList;                    // 0x08
    mutable BSReadWriteLock kExtraRWLock;   // 0x20
};

// src: PC_PDB_2019 (TESObjectREFR: the handle reference object at 0x20, the extra data at 0x100)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // The extra data of a type, read under the list's lock.
    BSExtraData* GetExtraDataLocked(unsigned char aucType) const
    {
        ExtraDataList* pList = pExtraList;
        BSAutoReadLock kLock(&pList->kExtraRWLock);
        return pList->kList.GetExtraData(aucType);
    }

    char cRefData30[0x100 - 0x30];
    ExtraDataList* pExtraList;   // 0x100
};

// src: modding community (BSTArray of pointers: data at 0x00, size at 0x10)
template <class T>
class BSTArray
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : data + size); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& arFunctor) const
    {
        const_iterator it = begin();
        const_iterator& rit = it;   // Q14: the loop runs through a reference to the iterator, which keeps it in its stack slot as in the game
        for (const_iterator itEnd = end(); rit != itEnd; ++rit)
        {
            if (arFunctor(*rit) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

    T* data;                  // 0x00
    unsigned int capacity;    // 0x08
    unsigned int pad0C;       // 0x0c
    unsigned int size;        // 0x10
};

namespace Workshop
{
    // A stored (scrapped) item: its form and how many are stored.
    struct DeletedItemInfo
    {
        unsigned int uiFormID;   // 0x00
        unsigned int uiCount;    // 0x04
    };

    // src: PC_PDB_2019 (Workshop::ExtraData: the stored items at 0x38)
    class ExtraData
    {
    public:
        enum { EXTRA_TYPE = 0xbf };

        char cData00[0x38];
        BSTArray<DeletedItemInfo*> kDeletedItems;   // 0x38
    };

    unsigned int GetStoredItemCount(const TESForm& arForm);
}

extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;   // the current workshop
extern TESForm* pSplineEndpointMarker;
extern TESForm* Workshop_WorkshopSplineObject_pForm;

// How many of the form the current workshop has stored.
// src: PC_PDB_2019 0x1401f65f0
unsigned int Workshop::GetStoredItemCount(const TESForm& arForm)
{
    unsigned int uiCount = 0;
    {
        NiPointer<TESObjectREFR> spWorkshop;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Workshop_hCurrentWorkshop, spWorkshop);
        if (spWorkshop)
        {
            const ExtraData* pExtra = reinterpret_cast<const ExtraData*>(spWorkshop->GetExtraDataLocked(ExtraData::EXTRA_TYPE));
            if (pExtra)
            {
                const TESForm* pForm = &arForm == pSplineEndpointMarker ? Workshop_WorkshopSplineObject_pForm : &arForm;
                unsigned int uiFormID = pForm ? pForm->iFormID : arForm.iFormID;
                pExtra->kDeletedItems.ForEach([&](DeletedItemInfo* const& arpItem) -> BSContainer::ForEachResult
                {
                    if (arpItem && arpItem->uiFormID == uiFormID)
                    {
                        uiCount = arpItem->uiCount;
                        if (uiCount != 0)
                            return BSContainer::Stop;
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
    return uiCount;
}
}   // namespace ns_Workshop_GetStoredItemCount

// @f4 0x1401f6720
namespace ns_Workshop_AddStoredItem {
void* AllocateDefaultAlignedBytes(size_t size);

struct ExtraEntry;
struct ExtraDataList;

// Component at 0x50 of a reference; slot 1 answers a keyword-style query.
class ReferenceQuery
{
public:
    virtual void Slot00();
    virtual bool Matches(void* key, void* context);
};

struct Reference
{
    uint8_t unk00[0x50];
    ReferenceQuery query;      // 0x50
    uint8_t unk58[0xa8];
    ExtraDataList* extraList;  // 0x100
};

struct CountedForm
{
    uint8_t unk00[0x14];
    uint32_t formID;  // 0x14
};

extern void* Workshop_WorkshopKeyword_pForm;

ExtraEntry* TESObjectREFR_GetExtraData(Reference* reference, uint8_t type);
ExtraEntry* Workshop_ExtraData_ctor(void* memory);
void ExtraDataList_AddExtra(ExtraDataList* list, ExtraEntry* entry);
void Workshop_ExtraData_AddDeletedItem_u_int_u_int(ExtraEntry* entry, uint32_t formID, uint32_t count);

// Records count (at least 1) of form in the reference's 0xbf extra data, creating the entry when missing.
void Workshop_AddStoredItem(Reference* reference, CountedForm* form, uint32_t count)
{
    if (reference && Workshop_WorkshopKeyword_pForm && reference->query.Matches(Workshop_WorkshopKeyword_pForm, 0) && form) {
        ExtraEntry* entry = TESObjectREFR_GetExtraData(reference, 0xbf);
        if (!entry) {
            void* memory = AllocateDefaultAlignedBytes(0x58);
            entry = memory ? Workshop_ExtraData_ctor(memory) : 0;
            ExtraDataList_AddExtra(reference->extraList, entry);
        }
        Workshop_ExtraData_AddDeletedItem_u_int_u_int(entry, form->formID, count < 1 ? 1 : count);
    }
}
}   // namespace ns_Workshop_AddStoredItem

// @f4 0x1401f67e0
namespace ns_Workshop_ExtraData_dtor {
// addr: 0x1401f67e0
// src: reasoned teardown of an extra-data object through member destructors.

extern void ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(void *p, bool b);
extern void ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(void *p, bool b);
extern void BSTArrayBase_dtor(void *p);
extern void BSTArrayHeapAllocator_dtor(void *p);

struct ExtraDataRoot {};

class BSExtraData : public ExtraDataRoot {
public:
  virtual ~BSExtraData() {}
protected:
  void *next;
  uint16_t flags;
  uint8_t type;
};

struct ArrayStorage {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
  ~ArrayStorage() {
    if (allocator.data) {
      allocator.Deallocate();
      elements.size = 0;
    }
    BSTArrayBase_dtor(&elements);
    BSTArrayHeapAllocator_dtor(&allocator);
  }
};

namespace Workshop {
class ExtraData final : public BSExtraData {
public:
  __forceinline ~ExtraData() throw() {
    ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(&grids, true);
    ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(&deleted, true);
  }
private:
  uint8_t pad18[8];
  ArrayStorage grids;
  ArrayStorage deleted;
};

}

void Workshop_ExtraData_dtor(Workshop::ExtraData *object) {
  object->Workshop::ExtraData::~ExtraData();
}
}   // namespace ns_Workshop_ExtraData_dtor

// @f4 0x1401f77d0
namespace ns_Workshop_ExtraData_AreDirectlyConnected {
struct EntryGroup;
struct GroupDirectory;
struct GroupKey;

EntryGroup* Workshop_ExtraData_GetPowerGrid(GroupDirectory* directory, const GroupKey* key);
bool PowerUtils_PowerGrid_AreDirectlyConnected(EntryGroup* group, const GroupKey* first, const GroupKey* second);

bool Workshop_ExtraData_AreDirectlyConnected(GroupDirectory* directory, const GroupKey* first, const GroupKey* second)
{
    EntryGroup* firstGroup = Workshop_ExtraData_GetPowerGrid(directory, first);
    EntryGroup* secondGroup = Workshop_ExtraData_GetPowerGrid(directory, second);
    bool result;
    if (firstGroup && firstGroup == secondGroup)
        result = PowerUtils_PowerGrid_AreDirectlyConnected(firstGroup, first, second);
    else
        result = false;
    return result;
}
}   // namespace ns_Workshop_ExtraData_AreDirectlyConnected

// @f4 0x1401f7950
namespace ns_Workshop_ExtraData_GetPowerGrid_Workshop {
class TESObjectREFR;

namespace PowerUtils {
class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apRefr);
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned char type;
};

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& arRefr);
    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*> PowerGridA;
};
}

// src: PC_PDB_2019 0x1401f7950
PowerUtils::PowerGrid* Workshop::ExtraData::GetPowerGrid(TESObjectREFR& arRefr)
{
    PowerUtils::PowerGrid* pResult = 0;
    for (PowerUtils::PowerGrid* pGrid : PowerGridA) {
        if (pGrid && pGrid->ContainsNode(&arRefr)) {
            pResult = pGrid;
            break;
        }
    }
    return pResult;
}
}   // namespace ns_Workshop_ExtraData_GetPowerGrid_Workshop

// @f4 0x1401f79f0
namespace ns_Workshop_ExtraData_GetPowerGrid_Workshop_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESObjectREFR;

namespace PowerUtils {
class PowerGrid {
public:
    bool ContainsNode(TESObjectREFR* apRefr);
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }
};

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned char type;
};

namespace Workshop {
class ExtraData : public BSExtraData {
public:
    PowerUtils::PowerGrid* GetPowerGrid(TESObjectREFR& arRefr);
    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*> PowerGridA;
};
}

// src: PC_PDB_2019 0x1401f79f0
PowerUtils::PowerGrid* Workshop::ExtraData::GetPowerGrid(TESObjectREFR& arRefr)
{
    PowerUtils::PowerGrid* pResult = 0;
    for (PowerUtils::PowerGrid* pGrid : PowerGridA) {
        if (pGrid && pGrid->ContainsNode(&arRefr)) {
            pResult = pGrid;
            break;
        }
    }
    return pResult;
}
}   // namespace ns_Workshop_ExtraData_GetPowerGrid_Workshop_2

// @f4 0x1401f7a90
namespace ns_Workshop_ExtraData_UpdateWirelessConnection {
// Workshop::ExtraData::UpdateWirelessConnection  // src: PDB 1.10.155

struct PowerGrid;  // PowerUtils::PowerGrid  // src: PDB 1.10.155
struct ExtraDataList;
struct BGSKeyword;

extern unsigned char Workshop_hCurrentWorkshop[];  // Workshop::hCurrentWorkshop  // src: PDB 1.10.155
extern void* Workshop_WorkshopItemKeyword_pForm;             // Workshop::WorkshopItemKeyword.pForm  // src: PDB 1.10.155

struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: PDB 1.10.155
    unsigned int m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ExtraDataListSmartPointer  // BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
{
    ExtraDataList* pPtr;
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    unsigned char pad0[0x20];
    BSHandleRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad1[0xD0];
    ExtraDataListSmartPointer spExtraList;  // src: PDB 1.10.155
};

// BSTArrayIterator<PowerUtils::PowerGrid *>  // src: PDB 1.10.155
struct PowerGridIterator
{
    PowerGrid* const* pCurrent;
};

struct PowerGridArray : BSTArrayHeapAllocator, BSTArrayBase  // BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>  // src: PDB 1.10.155
{
    PowerGridIterator begin() const
    {
        PowerGridIterator it;
        it.pCurrent = size == 0 ? nullptr : reinterpret_cast<PowerGrid* const*>(data);
        return it;
    }

    PowerGrid* const* end() const
    {
        return size == 0 ? nullptr : reinterpret_cast<PowerGrid* const*>(data) + size;
    }
};

struct WorkshopExtraData  // Workshop::ExtraData  // src: PDB 1.10.155
{
    unsigned char pad0[0x18];
    PowerGrid* pCurrentPowerGrid;  // src: PDB 1.10.155
    PowerGridArray PowerGridA;     // src: PDB 1.10.155
};

struct UpdateWirelessConnectionFunc  // UpdateWirelessConnection::<lambda>  // src: PDB 1.10.155
{
    WorkshopExtraData* __this;
    TESObjectREFR* arRefr;
    TESObjectREFR** ppowerRadiator;
};

struct WorkshopSmartPointerBase
{
    WorkshopSmartPointerBase() {}
    WorkshopSmartPointerBase(const WorkshopSmartPointerBase&) {}
};

struct WorkshopSmartPointer : WorkshopSmartPointerBase  // BSPointerHandleSmartPointer<TESObjectREFR,...>  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* arRefr);  // PowerUtils::ItemIsPowerReceiver  // src: PDB 1.10.155
bool Workshop_IsPowered(TESObjectREFR* arRefr);  // Workshop::IsPowered  // src: PDB 1.10.155
TESObjectREFR* PowerUtils_PowerGrid_FindRadiatorToPowerItem(PowerGrid* apGrid, TESObjectREFR* arRefr);  // PowerUtils::PowerGrid::FindRadiatorToPowerItem  // src: PDB 1.10.155
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, WorkshopSmartPointer* spOut);  // BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer  // src: PDB 1.10.155
void ExtraDataList_ForEachLinkedRefChild_lambda_c37305b3(ExtraDataList* pExtraData, UpdateWirelessConnectionFunc* apFunc, void* apKeyword);  // ExtraDataList::ForEachLinkedRefChild  // src: PDB 1.10.155
void PowerUtils_ConnectToRadiator(TESObjectREFR* apRadiator, TESObjectREFR* arRefr, WorkshopExtraData* apExtra);  // PowerUtils::ConnectToRadiator  // src: PDB 1.10.155

// Finds the power radiator feeding arRefr through this workshop's power grids,
// then through the workshop's linked children when the grids have none.
bool Workshop_ExtraData_UpdateWirelessConnection(WorkshopExtraData* extraData, TESObjectREFR* arRefr)
{
    if (!PowerUtils_ItemIsPowerReceiver(arRefr) || Workshop_IsPowered(arRefr))
        return false;

    TESObjectREFR* ppowerRadiator = nullptr;
    WorkshopSmartPointer spworkshop;
    PowerGridIterator it[1];
    it[0] = extraData->PowerGridA.begin();
    PowerGrid* const* itEnd = extraData->PowerGridA.end();

    for (; it[0].pCurrent != itEnd; ++it[0].pCurrent)
    {
        if (*it[0].pCurrent != nullptr)
        {
            ppowerRadiator = PowerUtils_PowerGrid_FindRadiatorToPowerItem(*it[0].pCurrent, arRefr);
            if (ppowerRadiator != nullptr)
                goto connectToRadiator;
        }
    }

    spworkshop.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, &spworkshop);

    TESObjectREFR* m_pObject;
    m_pObject = spworkshop.m_pObject;
    if (m_pObject != nullptr)
    {
        UpdateWirelessConnectionFunc func;
        func.ppowerRadiator = &ppowerRadiator;
        func.__this = extraData;
        func.arRefr = arRefr;
        ExtraDataList_ForEachLinkedRefChild_lambda_c37305b3(m_pObject->spExtraList.pPtr, &func, Workshop_WorkshopItemKeyword_pForm);
        m_pObject->BSHandleRefObject.DecRefHandle();
    }

    if (ppowerRadiator != nullptr)
    {
connectToRadiator:
        PowerUtils_ConnectToRadiator(ppowerRadiator, arRefr, extraData);
        return true;
    }
    return false;
}
}   // namespace ns_Workshop_ExtraData_UpdateWirelessConnection

// @f4 0x1401f7d20
namespace ns_Workshop_ExtraData_AddDeletedItem_TESObjectREFR {
extern "C" void* TESObjectREFR_GetOriginalObjectReference(void* self);
extern "C" void Workshop_ExtraData_AddDeletedItem_u_int_u_int(void* self, uint32_t value, int flag);

struct Obj {
    uint8_t unk00[0x1a];
    uint8_t type;
};

extern "C" void Workshop_ExtraData_AddDeletedItem_TESObjectREFR(void* self, Obj* obj)
{
    void* p = (obj->type == 0x41) ? obj : nullptr;
    if (p != nullptr) {
        p = TESObjectREFR_GetOriginalObjectReference(obj);
    } else {
        p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0xE0);
    }
    uint32_t value = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x14);
    Workshop_ExtraData_AddDeletedItem_u_int_u_int(self, value, 1);
}
}   // namespace ns_Workshop_ExtraData_AddDeletedItem_TESObjectREFR

// @f4 0x1401f7d70
namespace ns_Workshop_ExtraData_FindDeletedItem_u_int {
struct Entry {
    uint32_t id;
};

struct EntryArray {
    Entry** data;
    uint64_t capacity;
    uint32_t size;
};

struct Owner {
    void* base;
    uint8_t pad[0x38 - 0x8];
    EntryArray entries;
};

uint32_t Workshop_ExtraData_FindDeletedItem_u_int(Owner* self, uint32_t id)
{
    uint32_t index = 0;
    EntryArray* arr = &self->entries;
    Entry** it = arr->size == 0 ? 0 : arr->data;
    Entry** last = arr->size == 0 ? 0 : arr->data + arr->size;
    for (; it != last; ++it, ++index) {
        if ((*it)->id == id) {
            return index;
        }
    }
    return (uint32_t)-1;
}
}   // namespace ns_Workshop_ExtraData_FindDeletedItem_u_int

// @f4 0x1401f7dc0
namespace ns_Workshop_ExtraData_FindDeletedItem_TESObjectREFR {
// A read-only position in a BSTArray (the array's const_iterator).
template <class T>
class BSTArrayConstIterator
{
public:
    explicit BSTArrayConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayConstIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    const T& operator*() const { return *pItem; }

private:
    const T* pItem;
};

// BSTArray::begin() and end().
template <class T, class Allocator>
inline BSTArrayConstIterator<T> ArrayBegin(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data));
}

template <class T, class Allocator>
inline BSTArrayConstIterator<T> ArrayEnd(const BSTArray<T, Allocator>& arArray)
{
    return BSTArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.data) + arArray.size);
}

void* ResolveExtraOrBaseReferenceData(const void* apReference);

namespace PowerUtils
{
    class PowerGrid;
}

namespace Workshop
{
    // src: modding community (Workshop::DeletedItemInfo: a form ID and a count)
    struct DeletedItemInfo
    {
        unsigned int uiFormID;   // 0x00
        unsigned int uiCount;    // 0x04
    };

    // src: PC_PDB_2019 (Workshop::ExtraData: the power grids at 0x20, the deleted items at 0x38)
    class ExtraData
    {
    public:
        unsigned int FindDeletedItem(const TESObjectREFR& arRefr) const;

        char cData00[0x20];
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGrids;          // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItems;              // 0x38
    };
}

// The base object of a reference (an actor's comes through its extra data).
inline const TESForm* GetBaseObject(const TESObjectREFR& arRef)
{
    const TESObjectREFR* pActor = arRef.cFormType == 0x41 ? &arRef : 0;   // an actor
    if (pActor)
        return static_cast<const TESForm*>(ResolveExtraOrBaseReferenceData(&arRef));
    return reinterpret_cast<const TESForm*>(arRef.data.pObjectReference);
}

// The index of the deleted item recorded for the reference's base object, or -1.
// src: PC_PDB_2019 0x1401f7dc0
unsigned int Workshop::ExtraData::FindDeletedItem(const TESObjectREFR& arRefr) const
{
    const unsigned int uiFormID = GetBaseObject(arRefr)->iFormID;
    unsigned int uiIndex = 0;
    for (BSTArrayConstIterator<DeletedItemInfo*> it = ArrayBegin(DeletedItems), itEnd = ArrayEnd(DeletedItems); it != itEnd; ++it, ++uiIndex)
    {
        if ((*it)->uiFormID == uiFormID)
            return uiIndex;
    }
    return (unsigned int)-1;
}
}   // namespace ns_Workshop_ExtraData_FindDeletedItem_TESObjectREFR

// @f4 0x1401f7e50
namespace ns_Workshop_ExtraData_UseDeletedItem {
// A slot in the reference table: the key it stands for and how many references are still held.
struct RefEntry {
    uint32_t key;
    uint32_t refCount;
};

// Owner of the reference table. The pointers live at +0x38; the companion BSTArrayBase,
// whose size is decremented when a slot is removed, starts at +0x48.
struct RefTable {
    uint8_t reserved[0x38];
    RefEntry** entries;
    uint64_t reserved2;
    BSTArrayBase base;
};

// Returns the slot holding key, or -1 when the key is not in the table.
uint32_t Workshop_ExtraData_FindDeletedItem_TESObjectREFR(RefTable* table, void* key);

// Releases one reference to key. The slot is dropped from the table when its count reaches zero,
// by overwriting it with the last slot and shrinking the array.
// src: reasoned name (table layout and refcount/size updates at the two call sites).
bool ReleaseReference(RefTable* table, void* key)
{
    bool released = false;
    uint32_t index = Workshop_ExtraData_FindDeletedItem_TESObjectREFR(table, key);
    if (index != 0xFFFFFFFFu) {
        RefEntry* entry = table->entries[index];
        if (entry->refCount != 0) {
            --entry->refCount;
            released = true;
        }
        if (entry->refCount == 0) {
            uint32_t count = table->base.size;
            uint32_t moveCount = 1;
            uint32_t tail = count - index - 1;
            if (tail < moveCount)
                moveCount = tail;
            table->base.MoveItems(table->entries, index, count - moveCount, moveCount, sizeof(void*));
            --table->base.size;
        }
    }
    return released;
}
}   // namespace ns_Workshop_ExtraData_UseDeletedItem

// @f4 0x1401f7ef0
namespace ns_Workshop_ExtraData_SaveGame {
// Workshop::ExtraData::SaveGame: saves the power grid count and every grid, then the deleted item
// count and every deleted item's form id and count, into the save buffer.

// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)


class TESForm;
class TESObjectREFR;
class Actor;

class BGSSaveFormBuffer;

// src: PDB 1.10.155 (class and members)
class BSExtraData
{
public:
    virtual ~BSExtraData();
    virtual bool CompareImpl(const BSExtraData& arOther) const;
    virtual bool CompareForUI(const BSExtraData* apOther) const;

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    virtual TESForm* GetForm();
    virtual TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    void ExpandBuffer(unsigned int auiMinSize);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(unsigned int aiFormID, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
        {
            unsigned int uiValue = *apData;
            unsigned int uiNewPosition = iBufferPosition + auiSize;
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<unsigned int*>(Buffer.pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
        }
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

struct BGSSaveLoadFormHeader
{
    uint8_t unknown000[0x9];
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveLoadFormHeader Header;
    uint8_t unknown021[0x7];
    TESForm* pForm;
};

template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

public:
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool QEmpty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(QEmpty() ? 0 : static_cast<T*>(data) + size); }
};

namespace PowerUtils
{
class PowerGrid
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t unknown000[0x70];
};
}

namespace Workshop
{
struct DeletedItemInfo
{
    unsigned int uiFormID;
    unsigned int uiCount;
};

class ExtraData : public BSExtraData
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;
    int PowerRating;
    bool OffGridItems;
};

// src: PC_PDB_2019 0x1401f7ef0
void ExtraData::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    unsigned int uinumGrids = PowerGridA.size;
    apSaveGameBuffer->SaveData(&uinumGrids, 4, 0);
    for (PowerUtils::PowerGrid* pGrid : PowerGridA)
        pGrid->SaveGame(apSaveGameBuffer);
    unsigned int uinumDeletedItems = DeletedItemA.size;
    apSaveGameBuffer->SaveData(&uinumDeletedItems, 4, 0);
    for (DeletedItemInfo* pItem : DeletedItemA)
    {
        apSaveGameBuffer->SaveFormID(pItem->uiFormID, 0);
        apSaveGameBuffer->SaveData(&pItem->uiCount, 4, 0);
    }
}
}
}   // namespace ns_Workshop_ExtraData_SaveGame

// @f4 0x1401f8020
namespace ns_Workshop_ExtraData_LoadGame {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors, and BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer members)
class BGSLoadGameBuffer {
public:
    virtual void Unk_00();
    virtual uint8_t GetVersion();

    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// The save game buffer of one form.  src: PC_PDB_2019 0x1401f8020 (parameter type)
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The end marker of an empty scatter table.
extern uint8_t BSTScatterTableKernel_deadbeef_47;

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    T* Data() { return static_cast<T*>(allocator.data); }

    bool SetAllocSize(uint32_t auiCount)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        return BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, auiCount, sizeof(T));
    }

    // src: f4decomp_symbols.json (Workshop_DeletedItemInfoPtrArray::AddUninitialized)
    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }

    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (Data() + index) T(aValue);
        }
        return index;
    }

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;
    BSTArrayBase base;
};


// A hash map: BSTHashMap<unsigned int, BSTSet<PowerUtils::GridConnection>*>.  src: PC_PDB_2019 (layout)
struct Unknown_HashMap {
    Unknown_HashMap()
    {
        uiSize = 0;
        uiFree = 0;
        uiGood = 0;
        pSentinel = &BSTScatterTableKernel_deadbeef_47;
        pEntries = nullptr;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const void* pSentinel;
    uint64_t unk20;
    void* pEntries;
};

namespace PowerUtils {

// One element of a power grid's load data.  src: PC_PDB_2019 PowerUtils::GridSaveLoadData
struct GridSaveLoadData;

// A power grid of a workshop.  src: PC_PDB_2019 PowerUtils::PowerGrid (layout)
class PowerGrid {
public:
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    PowerGrid() : fCapacity(0.0f), fLoad(0.0f) {}

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    Unknown_HashMap AdjacencyMap;
    BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> LoadGameDataA;
    uint32_t LoadElement;
    BSTArray<uint32_t, BSTArrayHeapAllocator> CurrentlyPoweredA;
    float fCapacity;
    float fLoad;
};

}  // namespace PowerUtils

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

namespace Workshop {

// An item deleted from a workshop.  src: PC_PDB_2019 Workshop::DeletedItemInfo
struct DeletedItemInfo {
    static void* operator new(size_t auiSize) throw() { return MemoryManager::GlobalAllocate(auiSize); }

    DeletedItemInfo(uint32_t auiFormID, uint32_t auiCount) : uiFormID(auiFormID), uiCount(auiCount) {}

    uint32_t uiFormID;
    uint32_t uiCount;
};

// The workshop data of a workshop reference.  src: PC_PDB_2019 Workshop::ExtraData (layout)
class ExtraData : public BSExtraData {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    PowerUtils::PowerGrid* pCurrentPowerGrid;
    BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;
    BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;
    int32_t PowerRating;
    bool OffGridItems;
};

// Reads the power grids and the deleted items from a save game.  src: PC_PDB_2019 0x1401f8020
void ExtraData::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t uinumGrids = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumGrids, 4, 4);
    PowerGridA.Clear();
    if (uinumGrids) {
        PowerGridA.SetAllocSize(uinumGrids);
    }
    for (uint32_t i = 0; i < uinumGrids; ++i) {
        PowerUtils::PowerGrid* pgrid = new PowerUtils::PowerGrid;
        pgrid->LoadGame(apLoadGameBuffer);
        PowerGridA.Add(pgrid);
    }
    uint32_t uinumDeletedItems = 0;
    apLoadGameBuffer->LoadDataEndian(&uinumDeletedItems, 4, 4);
    if (uinumDeletedItems) {
        DeletedItemA.SetAllocSize(uinumDeletedItems);
    }
    for (uint32_t i = 0; i < uinumDeletedItems; ++i) {
        uint32_t uiformID = 0;
        uint32_t uicount = 0;
        if (apLoadGameBuffer->GetVersion() >= 66) {
            apLoadGameBuffer->LoadFormID(uiformID);
        } else {
            apLoadGameBuffer->LoadDataEndian(&uiformID, 4, 4);
        }
        apLoadGameBuffer->LoadDataEndian(&uicount, 4, 4);
        DeletedItemInfo* pitem = new DeletedItemInfo(uiformID, uicount);
        uint32_t index = DeletedItemA.AddUninitialized();
        new (DeletedItemA.Data() + index) DeletedItemInfo*(pitem);
    }
}

}  // namespace Workshop
}   // namespace ns_Workshop_ExtraData_LoadGame

// @f4 0x1401f8300
namespace ns_Workshop_ExtraData_FinishLoadGame {
// addr: 0x1401f8300
// src: reasoned

void PowerUtils_PowerGrid_InitLoadGameData(void* item);

struct Array
{
    void**   data;     // 0x20
    uint32_t capacity; // 0x28
    uint32_t pad2C;
    uint32_t size;     // 0x30

    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct Object
{
    uint8_t unk00[0x20];
    Array items; // 0x20

    void Workshop_ExtraData_FinishLoadGame();
};

void Object::Workshop_ExtraData_FinishLoadGame()
{
    for (void* item : items)
    {
        PowerUtils_PowerGrid_InitLoadGameData(item);
    }
}
}   // namespace ns_Workshop_ExtraData_FinishLoadGame

// @f4 0x1401f8350
namespace ns_Workshop_ExtraData_Revert {
uint64_t ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(uint64_t, uint8_t);
uint64_t ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(uint64_t, uint8_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint32_t Workshop_hLastWorkshop;

uint64_t Workshop_ExtraData_Revert(uint64_t arg1)
{
    const uint32_t value1 = BSUntypedPointerHandle_21_5_hNull;
    Workshop_hLastWorkshop = value1;
    ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator((arg1 + 0x20), 1);
    return ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(arg1 + 0x38, 1);
}
}   // namespace ns_Workshop_ExtraData_Revert

// @f4 0x1401f8390
namespace ns_Workshop_ExtraData_Load {
// src: PC_PDB_2019 0x1401f8390
// Shared/misc/Workshop.cpp

enum CHUNK_ID
{
    CHUNK_ID_XWPG = 0x47505758,
    CHUNK_ID_XWPN = 0x4e505758
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);
    void* MemoryManager_Allocate(char* apBuffer, unsigned long long auiSize, unsigned int auiAlignment, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

template <class T, class Allocator>
class BSTArray
{
public:
    T* GetData() { return static_cast<T*>(allocator.data); }

    T& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }

    bool SetSize(unsigned int auiCount);

    __forceinline T* Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(&allocator);
        unsigned int uiIndex = base.AddUninitialized(functor, allocator.capacity, sizeof(T));
        if (uiIndex == 0xFFFFFFFF)
            return nullptr;
        T* pElement = GetData() + uiIndex;
        if (pElement)
            *pElement = arItem;
        return pElement;
    }

    void Release()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    Allocator allocator;   // 0x00
    BSTArrayBase base;     // 0x10
};

class TESFile
{
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace PowerUtils
{
    struct GridSaveLoadData
    {
        unsigned int uiData0;  // 0x00
        unsigned int uiData1;  // 0x04
        unsigned int uiData2;  // 0x08
    };

    class PowerGrid
    {
    public:
        PowerGrid();

        void* pUnk00;  // 0x00
        void* pUnk08;  // 0x08
        void* pUnk10;  // 0x10
        void* pUnk18;  // 0x18
        void* pUnk20;  // 0x20
        void* pUnk28;  // 0x28
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> GridNodes;  // 0x30
        int iNodeIndex;  // 0x48
        int iUnk4C;      // 0x4c
        void* pUnk50;    // 0x50
        void* pUnk58;    // 0x58
        void* pUnk60;    // 0x60
        void* pUnk68;    // 0x68
    };
}

extern "C" PowerUtils::PowerGrid* PowerUtils_PowerGrid_ctor(PowerUtils::PowerGrid* apGrid);

namespace Workshop
{
    class DeletedItemInfo;

    class ExtraData
    {
    public:
        void Load(TESFile* apFile);

        void* pUnk00;  // 0x00
        void* pUnk08;  // 0x08
        void* pUnk10;  // 0x10
        PowerUtils::PowerGrid* pCurrentPowerGrid;                              // 0x18
        BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator> PowerGridA;    // 0x20
        BSTArray<DeletedItemInfo*, BSTArrayHeapAllocator> DeletedItemA;        // 0x38
        int PowerRating;    // 0x50
        bool OffGridItems;  // 0x54
    };
}

void Workshop::ExtraData::Load(TESFile* apFile)
{
    switch (apFile->GetTESChunk())
    {
    case CHUNK_ID_XWPN:
        {
            PowerUtils::PowerGrid* pGrid = pCurrentPowerGrid;
            if (pGrid)
            {
                apFile->GetChunkData(&pGrid->GridNodes[pGrid->iNodeIndex],
                                     sizeof(PowerUtils::GridSaveLoadData));
                ++pGrid->iNodeIndex;
            }
        }
        break;
    case CHUNK_ID_XWPG:
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            PowerUtils::PowerGrid* pGrid = static_cast<PowerUtils::PowerGrid*>(
                MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(PowerUtils::PowerGrid), 0, false));
            if (pGrid)
                pGrid = PowerUtils_PowerGrid_ctor(pGrid);
            pCurrentPowerGrid = pGrid;
            PowerGridA.Add(pCurrentPowerGrid);

            PowerUtils::PowerGrid* pLoadedGrid = pCurrentPowerGrid;
            unsigned int uiCount = 0;
            apFile->GetChunkData(&uiCount, 4);
            pLoadedGrid->GridNodes.Release();
            if (uiCount)
                pLoadedGrid->GridNodes.SetSize(uiCount);
            pLoadedGrid->iNodeIndex = 0;
        }
        break;
    }
}
}   // namespace ns_Workshop_ExtraData_Load

// @f4 0x1401f84f0
namespace ns_Workshop_ExtraData_InitItem {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

namespace PowerUtils {
// The power network of one workshop.  src: modding community (Buffout 4 PDB)
class PowerGrid {
public:
    // PowerUtils::PowerGrid::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem(TESForm* item);
};
}

namespace Workshop {
// The workshop data of a reference.  src: modding community (Buffout 4 PDB)
class ExtraData {
public:
    // Workshop::ExtraData::InitItem  // src: modding community (Buffout 4 PDB)
    void InitItem(TESForm* item);

    uint8_t pad000[0x20];  // src: reasoned (the power grids start at +0x20)
    PointerArray<PowerUtils::PowerGrid> powerGrids;
};

// Gives an item to every power grid.
void ExtraData::InitItem(TESForm* item)
{
    for (PowerUtils::PowerGrid* grid : powerGrids) {
        grid->InitItem(item);
    }
}
}
}   // namespace ns_Workshop_ExtraData_InitItem

// @f4 0x1401f8830
namespace ns_Workshop_ContextData_ctor {
struct SpatialQuery;
struct SpatialSource;
struct Cell;
struct WorldSpace;

struct Point3
{
    float x;
    float y;
    float z;
};

struct SpatialDispatch
{
    const void* inheritedMethods[0x738 / sizeof(void*)];
    void (*getBounds)(SpatialSource*, Point3*, Point3*, bool);
};

struct SpatialSource
{
    const SpatialDispatch* dispatch;
    unsigned char referenceState[0xb0];
    Cell* cell;
    void* extraData;
    uint32_t referenceFlags;
};

extern const float NiPoint3_ZERO_2, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern const float NiPoint3_UNIT_Y, NiPoint3_UNIT_Y_y, NiPoint3_UNIT_Y_z;
WorldSpace* TESObjectREFR_GetWorldSpace(SpatialSource* source);

struct SpatialQuery
{
    Point3 minimum;
    Point3 maximum;
    uint32_t referenceFlags;
    Cell* cell;
    WorldSpace* world;

    SpatialQuery* Workshop_ContextData_ctor(SpatialSource* source);
};

SpatialQuery* SpatialQuery::Workshop_ContextData_ctor(SpatialSource* source)
{
    minimum.x = NiPoint3_ZERO_2;
    minimum.y = NiPoint3_ZERO_y;
    minimum.z = NiPoint3_ZERO_z;
    maximum.x = NiPoint3_UNIT_Y;
    maximum.y = NiPoint3_UNIT_Y_y;
    maximum.z = NiPoint3_UNIT_Y_z;
    referenceFlags = source->referenceFlags;
    cell = source->cell;
    world = TESObjectREFR_GetWorldSpace(source);
    source->dispatch->getBounds(source, &minimum, &maximum, false);
    return this;
}
}   // namespace ns_Workshop_ContextData_ctor

// @f4 0x1401f8940
namespace ns_Workshop_WorkshopMenuNode_Clear {
uint64_t ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(uint64_t, uint8_t);

uint64_t Workshop_WorkshopMenuNode_Clear(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x48) = static_cast<uint8_t>(0);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x20);
    if (value6 <= 0) {
        return static_cast<uint64_t>(0);
    }
    return ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator((arg1 + 16), 1);
}
}   // namespace ns_Workshop_WorkshopMenuNode_Clear

// @f4 0x1401f8970
namespace ns_Workshop_WorkshopMenuNode_AddFormList {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

// A list of forms.  src: RTTI
class BGSListForm {
public:
    uint8_t pad000[0x20];  // src: reasoned (the forms start at +0x20)
    PointerArray<TESForm> forms;
};

namespace Workshop {
// A node of the workshop build menu.  src: modding community (Buffout 4 PDB)
class WorkshopMenuNode {
public:
    // The step run on each form of the list (a lambda of the game, called as its own function).  src: reasoned
    struct AddForm {
        // _lambda_73129c84541bfde391f8dbef643cbd40_::operator()  // src: modding community (Buffout 4 PDB)
        int32_t lambda_73129c84_operator_call(TESForm* form);

        WorkshopMenuNode* node;
        uint16_t& depth;
    };

    // Workshop::WorkshopMenuNode::AddFormList  // src: modding community (Buffout 4 PDB)
    void AddFormList(BGSListForm& list, uint16_t depth);
};

// Adds every form of the list under this node.
void WorkshopMenuNode::AddFormList(BGSListForm& list, uint16_t depth)
{
    AddForm add = { this, depth };
    for (TESForm* form : list.forms) {
        if (!add.lambda_73129c84_operator_call(form)) {
            break;
        }
    }
}
}
}   // namespace ns_Workshop_WorkshopMenuNode_AddFormList

// @f4 0x1401f89e0
namespace ns_Workshop_WorkshopMenuNode_RenumberWorkshopNodes {
struct Node
{
    char pad00[0x10];
    Node** children;      // 0x10
    char pad18[0x8];
    uint32_t childCount;            // 0x20
    char pad24[0x44 - 0x24];
    uint16_t depth;                 // 0x44
    uint16_t index;                 // 0x46

    void Workshop_WorkshopMenuNode_RenumberWorkshopNodes(uint16_t value);
};

void Node::Workshop_WorkshopMenuNode_RenumberWorkshopNodes(uint16_t value)
{
    for (uint16_t i = 0; i < childCount; ++i)
    {
        children[i]->Workshop_WorkshopMenuNode_RenumberWorkshopNodes(value + 1);
        children[i]->depth = value;
        children[i]->index = i;
    }
}
}   // namespace ns_Workshop_WorkshopMenuNode_RenumberWorkshopNodes

// @f4 0x1401f8a70
namespace ns_Workshop_WorkshopMenuNode_CheckForValidChildren {
// The form's type as the engine's enum.
inline ENUM_FORM_ID GetFormTypeOf(const TESForm* apForm) { return static_cast<ENUM_FORM_ID>(apForm->cFormType); }

class BGSKeyword : public TESForm
{
};

class BGSConstructibleObject : public TESForm
{
};

// A form list: only its forms (PC_PDB_2019 layout: ArrayOfForms at 0x20, its size at 0x30).
class BGSListForm : public TESForm
{
public:
    TESForm* const* begin() const { return uiCount == 0 ? 0 : ppForms; }
    TESForm* const* end() const { return uiCount == 0 ? 0 : ppForms + uiCount; }

    TESForm** ppForms;              // 0x20
    unsigned int uiCapacity;        // 0x28
    unsigned int uiPad2C;
    unsigned int uiCount;           // 0x30
};

// The constructible object (recipe) form type; ENUM_FORM_ID's enumerators are not shared yet.
const ENUM_FORM_ID ENUM_FORM_ID_COBJ = static_cast<ENUM_FORM_ID>(0x8F);

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// The default objects: only the one compared here (at 0xC10).
class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    char cPad000[0xC10];
    TESForm* pWorkshopDefaultKeyword;   // 0xC10
};

namespace Workshop
{
bool WorkshopCanShowRecipe(BGSConstructibleObject* apRecipe, BGSKeyword* apFilter);
}

// The functor CheckForValidChildren hands to ForEachFormOfType (a lambda in the game; the shared map names its type
// WorkshopRecipeFilterFunctor): whether any recipe the keyword filters for can be shown.
struct WorkshopRecipeFilterFunctor
{
    void operator()(TESForm* apForm) const
    {
        if (apForm && *ppKeyword && !((*ppKeyword)->iFormFlags >> 5 & 1))
        {
            TESForm* pKeyword = *ppKeyword;
            if (BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pWorkshopDefaultKeyword == pKeyword)
                pKeyword = 0;
            if (Workshop::WorkshopCanShowRecipe(static_cast<BGSConstructibleObject*>(apForm), static_cast<BGSKeyword*>(pKeyword)))
                *pbFound = true;
        }
    }

    TESForm** ppKeyword;
    bool* pbFound;
};

// The form tables (PC_PDB_2019 layout: one BSTArray<TESForm*> of 0x18 bytes per form type from 0x68).
class TESDataHandler
{
public:
    struct FormArray
    {
        TESForm** ppForms;
        unsigned int uiCapacity;
        unsigned int uiPad0C;
        unsigned int uiCount;
        unsigned int uiPad14;
    };

    // Hands every form of a type to the functor. The game compiles this template member out of line in the file and
    // the caller's code depends on its body being visible; this body follows the game's function but is not checked
    // byte for byte here.
    template <class T>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const T& arFunctor)
    {
        FormArray& rArray = kFormArrays[aeType];
        TESForm** ppEnd = rArray.uiCount ? rArray.ppForms + rArray.uiCount : 0;
        for (TESForm** ppForm = rArray.uiCount ? rArray.ppForms : 0; ppForm != ppEnd; ++ppForm)
            arFunctor(*ppForm);
    }

    char cPad00[0x68];
    FormArray kFormArrays[0x9F];    // 0x68
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

namespace Workshop
{
// One node of the workshop menu: only the filter keyword is read here.  src: PC_PDB_2019 (layout)
class WorkshopMenuNode
{
public:
    bool CheckForValidChildren(BGSListForm* apList);

    BGSKeyword* pFilterKeyword;     // 0x00
};
}

// src: PC_PDB_2019 0x1401f8a70
// Whether a form list holds anything the menu can show: a keyword (other than the node's own filter) with a
// showable recipe, or a nested list that does.
bool Workshop::WorkshopMenuNode::CheckForValidChildren(BGSListForm* apList)
{
    Workshop::WorkshopMenuNode* pThis = this;
    bool bValid = false;
    for (TESForm* const* ppIter = apList->begin(), *const* ppEnd = apList->end(); ppIter != ppEnd; ++ppIter)
    {
        TESForm* pForm = *ppIter;
        if (!pForm)
            continue;
        switch (GetFormTypeOf(pForm))
        {
        case 4:
            if (pForm == pThis->pFilterKeyword)
                continue;
            {
                WorkshopRecipeFilterFunctor kFilter = { &pForm, &bValid };
                BSTSingletonSDMBase_pinstanceS_17->ForEachFormOfType(ENUM_FORM_ID_COBJ, kFilter);
            }
            break;
        case 0x5E:
            bValid |= pThis->CheckForValidChildren(static_cast<BGSListForm*>(pForm));
            break;
        default:
            continue;
        }
        if (bValid)
            break;
    }
    return bValid;
}
}   // namespace ns_Workshop_WorkshopMenuNode_CheckForValidChildren

// @f4 0x1401f8b50
namespace ns_Workshop_WorkshopMenuNode_FindAndSetSelectedNode {
struct SizedForm
{
    uint8_t unk00[0x14];
    int32_t size;
};

struct SearchNode
{
    SizedForm* parent;
    uint8_t unk08[8];
    SearchNode** children;
    uint8_t unk18[8];
    uint32_t childCount;
    uint8_t unk24[0x14];
    SizedForm* owner;
    uint8_t unk40[4];
    uint16_t slot;
    uint16_t unk46;
    bool visited;

    bool Workshop_WorkshopMenuNode_FindAndSetSelectedNode(uint16_t depth, int32_t expected, uint16_t* result);
    SearchNode* GetChild(uint16_t index) const { return children[index]; }
    bool Record(uint16_t* result)
    {
        if (*result == 0)
        {
            *result = slot;
        }
        visited = true;
        return true;
    }
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(int32_t* value, int32_t arg, int32_t flags);

// Looks for the expected value in this node's subtree and records the slot of the match.
bool SearchNode::Workshop_WorkshopMenuNode_FindAndSetSelectedNode(uint16_t depth, int32_t expected, uint16_t* result)
{
    bool found = false;
    uint16_t index = 0;
    while (!found && index < childCount)
    {
        SearchNode** list = children;
        found = list[index]->Workshop_WorkshopMenuNode_FindAndSetSelectedNode(depth + 1, expected, result);
        index = index + 1;
    }
    if (!found)
    {
        int32_t value = 0;
        int32_t ownerSize = owner ? owner->size : 0;
        int32_t parentSize = parent ? parent->size : 0;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&value, slot + parentSize + ownerSize, 0);
        if (value != expected)
        {
            return false;
        }
    }
    return Record(result);
}
}   // namespace ns_Workshop_WorkshopMenuNode_FindAndSetSelectedNode

// @f4 0x1401f8c20
namespace ns_Workshop_WorkshopMenuNode_FindLocation {
// A node of a tree whose children are kept in a BSTArray of node pointers.
struct TreeNode {
    void* unk00;
    void* unk08;
    BSTArrayHeapAllocator children;
    BSTArrayBase childCount;
    uint32_t unk24;
    void* unk28;
    void* unk30;
    void* unk38;
    uint32_t id;
    uint16_t valueA;
    uint16_t valueB;

    TreeNode** GetChildren() const { return static_cast<TreeNode**>(children.data); }
    bool Workshop_WorkshopMenuNode_FindLocation(uint32_t searchId, uint16_t* outA, uint16_t* outB);
};

// Searches this node and its subtree, depth first, for the node with the given id; when found, copies that node's
// two values out and returns true.
bool TreeNode::Workshop_WorkshopMenuNode_FindLocation(uint32_t searchId, uint16_t* outA, uint16_t* outB)
{
    bool found = false;
    if (id == searchId) {
        *outA = valueA;
        *outB = valueB;
        found = true;
    } else {
        for (uint16_t i = 0; !found && i < childCount.size; ++i) {
            found = GetChildren()[i]->Workshop_WorkshopMenuNode_FindLocation(searchId, outA, outB);
        }
    }
    return found;
}
}   // namespace ns_Workshop_WorkshopMenuNode_FindLocation

// @f4 0x1401f8dc0
namespace ns_Workshop_GetPathTextToWorkshopMenuNode {
// candidate for Workshop::GetPathTextToWorkshopMenuNode (0x1401f8dc0)

enum { MAX_PATH_LENGTH = 260 };

extern "C" __declspec(dllimport) errno_t __cdecl strncpy_s(char* apDest, size_t auiDestSize, const char* apSrc, size_t auiCount);
extern "C" __declspec(dllimport) errno_t __cdecl strcat_s(char* apDest, size_t auiDestSize, const char* apSrc);

class TESForm;
class BGSKeyword;
class BGSConstructibleObject;

class TESFullName {
public:
    static const char* GetFullName(const TESForm* apForm);
};

namespace Workshop {
class WorkshopMenuNode;
}

// cursor over a BSTArray; begin() and end() hand out these objects
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}

    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arRhs) const { return pEntry != arRhs.pEntry; }

    T* pEntry;
};

// an empty array keeps a null cursor
template <>
class BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<Workshop::WorkshopMenuNode*> iterator;

    iterator begin()
    {
        Workshop::WorkshopMenuNode** first;
        if (!size)
            first = 0;
        else
            first = static_cast<Workshop::WorkshopMenuNode**>(this->data);
        return iterator(first);
    }

    iterator end()
    {
        Workshop::WorkshopMenuNode** last;
        if (!size)
            last = 0;
        else
            last = static_cast<Workshop::WorkshopMenuNode**>(this->data) + size;
        return iterator(last);
    }

    Workshop::WorkshopMenuNode*& operator[](uint32_t auiIndex) { return static_cast<Workshop::WorkshopMenuNode**>(this->data)[auiIndex]; }
};

namespace Workshop {

class WorkshopMenuNode {
public:
    bool GetSelectedChild(WorkshopMenuNode*& arpChild)
    {
        for (WorkshopMenuNode* pChild : ChildA) {
            arpChild = pChild;
            if (arpChild->bSelected)
                return true;
        }
        ChildA[0]->bSelected = true;
        arpChild = ChildA[0];
        return false;
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};

bool GetPathTextToWorkshopMenuNode(char* pPath, char const* pDelimiter);
}

// The workshop menu's root node and its current depth
extern Workshop::WorkshopMenuNode Workshop_RootNode;
extern unsigned short Workshop_uiCurrentRow;
extern const char string_100[];

__forceinline void AppendNodeName(char* apPath, const char* apDelimiter, const Workshop::WorkshopMenuNode* apNode)
{
    if (strlen(apPath) > 0)
        strcat_s(apPath, MAX_PATH_LENGTH, apDelimiter);
    strcat_s(apPath, MAX_PATH_LENGTH, TESFullName::GetFullName((const TESForm*)apNode->pFilterKeyword));
}

// src: PC_PDB_2019 0x1401f8dc0
bool Workshop::GetPathTextToWorkshopMenuNode(char* pPath, char const* pDelimiter)
{
    strncpy_s(pPath, MAX_PATH_LENGTH + 1, string_100, MAX_PATH_LENGTH);

    WorkshopMenuNode* pNode;
    Workshop_RootNode.GetSelectedChild(pNode);

    unsigned int uiDepth = 0;
    while (uiDepth < Workshop_uiCurrentRow && pNode && pNode->ChildA.size > 0) {
        if (pNode->pFilterKeyword && pPath && pDelimiter)
            AppendNodeName(pPath, pDelimiter, pNode);
        if (pNode->GetSelectedChild(pNode))
            ++uiDepth;
    }

    if (pNode && pNode->ChildA.size > 0 && pNode->pFilterKeyword && pPath && pDelimiter)
        AppendNodeName(pPath, pDelimiter, pNode);

    if (uiDepth == Workshop_uiCurrentRow)
        return true;
    return false;
}
}   // namespace ns_Workshop_GetPathTextToWorkshopMenuNode

// @f4 0x1401f8fb0
namespace ns_Workshop_GetSelectedNodeInRowHasChildren {
struct Local10;
struct Result0;

struct Local10
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x20];
	unsigned int u20;
};

Result0* Workshop_GetSelectedWorkshopMenuNode(unsigned __int64, void*);

unsigned char Workshop_GetSelectedNodeInRowHasChildren(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	kLocal10.u0 = 0;
	Result0* r0 = Workshop_GetSelectedWorkshopMenuNode(auiArg0, &kLocal10);
	if (r0)
	{
	if (r0->u20 > 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Workshop_GetSelectedNodeInRowHasChildren

// @f4 0x1401fc230
namespace ns_PowerUtils_CheckLogicGate {
// Compares two values according to a comparison mode (1..6).
int PowerUtils_CheckLogicGate(int aMode, unsigned int aValue, unsigned int aTest)
{
	int result = 0;
	switch (aMode) {
	case 1: result = aValue == aTest; break;
	case 2: result = aTest >= 1; break;
	case 4: result = aValue != aTest; break;
	case 5: result = aTest == 0; break;
	case 3: result = aTest == 1; break;
	case 6: if (aTest == 0 || aTest == aValue) result = 1; break;
	}
	return result;
}
}   // namespace ns_PowerUtils_CheckLogicGate

// @f4 0x1401fc2c0
namespace ns_PowerUtils_CheckConnectionType {
// True unless the id is set and equals the other.
bool PowerUtils_CheckConnectionType(int id, int other)
{
    if (id && id == other)
        return false;
    return true;
}
}   // namespace ns_PowerUtils_CheckConnectionType

// @f4 0x1401fc2e0
namespace ns_PowerUtils_GetLogicOperation {
struct ActorValueOwner;
struct ActorValueOwnerTable {
  const void *unknown00;
  float (*GetValue)(ActorValueOwner *owner, const void *value);
};
struct ActorValueOwner {
  const ActorValueOwnerTable *vtable;
};
extern const void *BSTSingletonImplicit_ActorValue_QInstance();
// src: reasoned integer value query through the embedded actor-value owner.
int32_t QueryEmbeddedActorValue(void *actor) {
  if (actor) {
    const uint8_t *definitions = static_cast<const uint8_t *>(BSTSingletonImplicit_ActorValue_QInstance());
    const void *value = *reinterpret_cast<void *const *>(definitions + 0x408);
    ActorValueOwner *owner = reinterpret_cast<ActorValueOwner *>(
        static_cast<uint8_t *>(actor) + 0x58);
    return static_cast<int32_t>(owner->vtable->GetValue(owner, value));
  }
  return 0;
}
}   // namespace ns_PowerUtils_GetLogicOperation

// @f4 0x1401fc360
namespace ns_PowerUtils_ItemInterruptsPower {
class TESForm;
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0x408];
    ActorValueInfo* pAV1;       // 0x408
    ActorValueInfo* pAV2;       // 0x410
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo* apInfo);
};

class TESObjectREFR
{
public:
    char pad00[0x58];
    ActorValueOwner actorValueOwner;    // 0x58
    char pad60[0xe0 - 0x60];
    TESForm* pBaseForm;                 // 0xe0
};

class TESObjectACTI
{
public:
    static bool IsSwitch(const TESForm* apForm);
};

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE { OPEN_STATE_NONE = 0, OPEN_STATE_OPEN = 1 };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

namespace Workshop { bool ItemNeedsRepair(const TESObjectREFR* apRef); }

namespace PowerUtils {
bool ItemIsPowerReceiver(const TESObjectREFR& arRefr);
bool ItemInterruptsPower(TESObjectREFR& arRefr);
}

static float getPowerValue(TESObjectREFR& ref, bool first) {
    ActorValue& values = BSTSingletonImplicit<ActorValue>::QInstance();
    ActorValueInfo* info = first ? values.pAV1 : values.pAV2;
    return ref.actorValueOwner.GetValue(info);
}
// src: PC_PDB_2019 0x1401fc360
bool PowerUtils::ItemInterruptsPower(TESObjectREFR& arRefr) {
    return !ItemIsPowerReceiver(arRefr) && ((TESObjectACTI::IsSwitch(arRefr.pBaseForm) && BGSOpenCloseForm::GetOpenState(&arRefr) == BGSOpenCloseForm::OPEN_STATE_OPEN) || Workshop::ItemNeedsRepair(&arRefr) || (static_cast<int>(getPowerValue(arRefr, true)) && !(getPowerValue(arRefr, false) > 0.0f)));
}
}   // namespace ns_PowerUtils_ItemInterruptsPower

// @f4 0x1401fc4b0
namespace ns_RemoveHavok {
struct RemoveHavok_Part;
void bhkWorld_RemoveObjects(RemoveHavok_Part* part, bool a, bool b);

// Reasoned: applies the flag to this object's part (virtual at 0x460).
class RemoveHavok_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();    virtual RemoveHavok_Part* GetPart(); // 0x460

    void RemoveHavok(bool flag);
};

void RemoveHavok_Object::RemoveHavok(bool flag)
{
    bhkWorld_RemoveObjects(GetPart(), true, flag);
}
}   // namespace ns_RemoveHavok

// @f4 0x1401fc4e0
namespace ns_IsValidSnapPoint {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int S26_Workshop;
extern void* FixedStrings_strAttachLight;
extern void* FixedStrings_strOriginPointString;
extern void* FixedStrings_strRotationPointString;
extern void* FixedStrings_strSinkMaxPointString;
extern void* FixedStrings_strForwardCastPointString;
extern void* FixedStrings_strWorkshopSnapPointString;
extern void* parentNameStr_Workshop;
void* BSFixedString_ctor_char(void*, const char*);
void* atexit_atonexit(void (*)());
void atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr();

bool IsValidSnapPoint_Workshop(Object* apArg1)
{
    if ((S26_Workshop & 1) == 0)
    {
        S26_Workshop = S26_Workshop | 1;
        BSFixedString_ctor_char(&parentNameStr_Workshop, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_IsValidSnapPoint_parentNameStr);
    }
    if (((((((apArg1->m0 != 0 && (void*)apArg1->m0->m10 != (void*)FixedStrings_strOriginPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strRotationPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strSinkMaxPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strForwardCastPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strWorkshopSnapPointString) && (void*)apArg1->m0->m10 != (void*)FixedStrings_strAttachLight) && (void*)apArg1->m0->m8 == (void*)parentNameStr_Workshop)
    {
        return true;
    }
    return false;
}
}   // namespace ns_IsValidSnapPoint

// @f4 0x1401fc580
namespace ns_SetVATShaderColor {
extern const unsigned char SwitchByteTable[0x1fc6b4] = {1};

extern void* pPlayer_2;
extern int BSUntypedPointerHandle_21_5_hNull;
extern float fWorkshopShaderSolidBurstAmount_uValue_str;
extern uint8_t bWorkshopShaderOutlineByDefault_uValue_str;
extern float fWorkshopShaderOutlineBurstAmount_uValue_str;
extern float ImageSpaceEffectVatsTarget_fBurstAmount;
extern uint8_t bWorkshopForceGreenDefaultShader_uValue_str;
extern float real_3ed70a3d;
extern float real_3f7d70a4;
extern float real_3efae148;
extern float fWireConnectEffectColorG_uValue_str;
extern float fWireConnectEffectColorR_uValue_str;
extern float fWireConnectEffectColorB_uValue_str;
extern float real_3dcccccd;
extern float real_3e5ce076;
extern float real_3eac8b44;
extern float real_3f6e147b;
extern float real_3f57ced9;
extern float real_3f800000;
extern unsigned char lambda_1472f570_operator_call_helper[];
void ImageSpaceEffectVatsTarget_SetOverrideColor(float, float, float);
void ImageSpaceEffectVatsTarget_ClearOverrideColor();

void SetVATShaderColor_VS_COLOR(int aeColor)
{
    int color = aeColor;
    float f0 = fWorkshopShaderSolidBurstAmount_uValue_str;
    if (*(int*)((uint8_t*)pPlayer_2 + 0xb1c) != BSUntypedPointerHandle_21_5_hNull)
        color = 1;
    uint8_t flag = bWorkshopShaderOutlineByDefault_uValue_str;
    float f1 = fWorkshopShaderOutlineBurstAmount_uValue_str;
    ImageSpaceEffectVatsTarget_fBurstAmount = flag != 0 ? f1 : f0;

    switch (color) {
    case 1:
        ImageSpaceEffectVatsTarget_fBurstAmount = flag != 0 ? f0 : f1;

    case 0:
        if (bWorkshopForceGreenDefaultShader_uValue_str != 0) {
            ImageSpaceEffectVatsTarget_SetOverrideColor(real_3efae148, real_3f7d70a4, real_3ed70a3d);
            return;
        }
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        return;
    case 2:
        ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
        return;
    case 4:
        {
            float sub = real_3dcccccd;
            float blue = fWireConnectEffectColorB_uValue_str;
            float green = fWireConnectEffectColorG_uValue_str;
            float red = fWireConnectEffectColorR_uValue_str;
            ImageSpaceEffectVatsTarget_SetOverrideColor(red - sub, green - sub, blue - sub);
            return;
        }
    case 3:
        ImageSpaceEffectVatsTarget_SetOverrideColor(real_3f6e147b, real_3eac8b44, real_3e5ce076);
        return;
    case 5:
        {
            float green = real_3f57ced9;
            float red = real_3f800000;
            float blue = 0.0f;
            ImageSpaceEffectVatsTarget_SetOverrideColor(red, green, blue);
            return;
        }
    default:
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
        return;
    }
}
}   // namespace ns_SetVATShaderColor

// @f4 0x1401fc6e0
namespace ns_ClearHighlightedItem {
extern void VatsEffectControl_Disable(bool flag);
void ClearHighlightedItem()
{
    VatsEffectControl_Disable(true);
}
}   // namespace ns_ClearHighlightedItem

// @f4 0x1401fc6f0
namespace ns_SetHightlightedItem {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

struct NiAVObject;

struct VatsEffectTarget
{
    volatile long refCount;
};

struct BSTSmartPointerVatsEffectTarget
{
    VatsEffectTarget* ptr;
};

void VatsEffectControl_Enable(bool a, bool b);
void MemoryManager_UpdateInitState(void* pool, int* state);
void* MemoryManager_Allocate(void* pool, size_t size, uint32_t flags, bool aligned);
VatsEffectTarget* VatsEffectTarget_ctor(VatsEffectTarget* target, NiAVObject* object);
void VatsEffectControl_AddTarget(const BSTSmartPointerVatsEffectTarget& target);
void VatsEffectTarget_dtor(VatsEffectTarget* target);
void MemoryManager_Deallocate(void* pool, void* block, bool aligned);

namespace {

// src: PC_PDB_2019 0x1401fc6f0
void SetHightlightedItem(NiAVObject* apObject)
{
    VatsEffectControl_Enable(false, true);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    VatsEffectTarget* sptarget = static_cast<VatsEffectTarget*>(
        MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xA8u, 0, false));

    if (sptarget)
        sptarget = VatsEffectTarget_ctor(sptarget, apObject);

    BSTSmartPointerVatsEffectTarget smartTarget;
    smartTarget.ptr = sptarget;

    if (smartTarget.ptr)
        _InterlockedIncrement(&smartTarget.ptr->refCount);

    VatsEffectControl_AddTarget(smartTarget);

    sptarget = smartTarget.ptr;
    if (sptarget) {
        if (_InterlockedDecrement(&sptarget->refCount) == 0) {
            VatsEffectTarget_dtor(sptarget);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, sptarget, false);
        }
    }
}

}
}   // namespace ns_SetHightlightedItem

// @f4 0x1401fc7d0
namespace ns_EvaluateRequiredItems {
int lambda_0c7c8bb8_operator_call(__int64, __int64, int);

struct RequiredItem
{
    void* form;
    uint32_t count;
};

class RequiredItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    RequiredItem* begin() const { return empty() ? 0 : static_cast<RequiredItem*>(data); }
    RequiredItem* end() const { return empty() ? 0 : static_cast<RequiredItem*>(data) + size; }
};

struct ConstructibleObject
{
    uint8_t pad0[0x50];
    RequiredItemArray* pRequiredItemA;
};

struct ItemCheckContext
{
    bool* abRepair;
    void* arspWorkshopCont;
    bool* bhasAll;
    unsigned int* uiminimumBuildCount;
};

bool EvaluateRequiredItems(__int64 arRecipe, __int64 arspWorkshopCont, bool abRepair, unsigned int* aruiBuildCount)
{
    bool bhasAll = true;
    *aruiBuildCount = 0;
    unsigned int uiminimumBuildCount = (unsigned int)-1;
    if (*(void**)arspWorkshopCont != 0) {
        ItemCheckContext ctx = { &abRepair, (void*)arspWorkshopCont, &bhasAll, &uiminimumBuildCount };
        RequiredItemArray* items = (&((ConstructibleObject*)arRecipe)->pRequiredItemA)[0];
        if (items != 0) {
            for (RequiredItem& item : *items) {
                if (lambda_0c7c8bb8_operator_call((__int64)&ctx, (__int64)item.form, (int)item.count) == 0) {
                    break;
                }
            }
        }
    }
    if (bhasAll && uiminimumBuildCount < 0xffffffffu) {
        *aruiBuildCount = uiminimumBuildCount;
    }
    return bhasAll;
}
}   // namespace ns_EvaluateRequiredItems

// @f4 0x1401fc8a0
namespace ns_UpdateReferenceTransform {
// For a reference: applies the given object (TESObjectREFR_SetLocationOnReference) and angle (TESObjectREFR_SetAngleOnReferenceZ), then adds the reference's
// handle to one of two global handle lists depending on the flag. Real name unknown.

struct ObjectRefHandle
{
    uint32_t handle;
};

struct HandleList;
extern HandleList Workshop_UpdatePositionItemsA;
extern HandleList Workshop_UpdatePositionAndMakeStaticItemsA;
void AddUnique_Workshop_2(HandleList* list, const ObjectRefHandle& handle);

struct TESObjectREFR;
void TESObjectREFR_SetLocationOnReference(TESObjectREFR* ref, void* object);
void TESObjectREFR_SetAngleOnReferenceZ(TESObjectREFR* ref, float angle);
const ObjectRefHandle& TESObjectREFR_GetHandle(TESObjectREFR* ref, ObjectRefHandle* handle);   // CreateRefHandle

void UpdateReferenceTransform(TESObjectREFR* ref, void* object, float angle, bool useSecondList)
{
    if (ref) {
        TESObjectREFR_SetLocationOnReference(ref, object);
        TESObjectREFR_SetAngleOnReferenceZ(ref, angle);
        ObjectRefHandle handle;
        const ObjectRefHandle& h = TESObjectREFR_GetHandle(ref, &handle);
        if (useSecondList)
            AddUnique_Workshop_2(&Workshop_UpdatePositionAndMakeStaticItemsA, h);
        else
            AddUnique_Workshop_2(&Workshop_UpdatePositionItemsA, h);
    }
}
}   // namespace ns_UpdateReferenceTransform

// @f4 0x1401fcdd0
namespace ns_lambda_a927b49a_operator_call {
class Part
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Apply(const void* what, void* value);   // 0x30
};

struct Object;

Part* bhkNPCollisionObject_GetShape(Object* object);
bool bhkNPCollisionObject_GetAabb(Object* object, void* key);
extern char g_vectorfConstants_29_m128_f32_0;

struct Functor
{
    void* key;              // 0x00
    void* value;            // 0x08

    int lambda_a927b49a_operator_call(Object* object);
};

int Functor::lambda_a927b49a_operator_call(Object* object)
{
    uint8_t applied = 0;
    if (object)
    {
        Part* part = bhkNPCollisionObject_GetShape(object);
        if (part && bhkNPCollisionObject_GetAabb(object, key))
        {
            part->Apply(&g_vectorfConstants_29_m128_f32_0, value);
            applied = 1;
        }
    }
    return applied != 0;
}
}   // namespace ns_lambda_a927b49a_operator_call

// @f4 0x1401ff360
namespace ns_GetSnappedReference_TESObjectREFR_NiPoint3_bhkWorld_float {
struct WorkshopReference;
struct ConnectionPoint;
struct ConnectionFilter;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FixedString
{
    const void* entry;
};

void BSFixedString_dtor(FixedString* string);

struct ConnectionNames
{
    long references;
    FixedString source;
    FixedString destination;
};

struct ConnectionResult
{
    uint32_t status;
    ConnectionNames* names;

    ConnectionResult() : status(4), names(0) {}

    void ReleaseNames()
    {
        ConnectionNames* previous = names;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            BSFixedString_dtor(&previous->destination);
            BSFixedString_dtor(&previous->source);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
};

WorkshopReference* GetSnappedReference_Workshop(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, ConnectionResult& result, float radius);

WorkshopReference* GetSnappedReference_TESObjectREFR_NiPoint3_bhkWorld_float(WorkshopReference* source, const ConnectionPoint& point,
                                const ConnectionFilter& filter, float radius)
{
    ConnectionResult result;
    WorkshopReference* target = GetSnappedReference_Workshop(source, point, filter, result, radius);
    result.ReleaseNames();
    return target;
}
}   // namespace ns_GetSnappedReference_TESObjectREFR_NiPoint3_bhkWorld_float

// @f4 0x1401ff4e0
namespace ns_lambda_4b299c8a_operator_call {
uint64_t IsValidSnapPoint_Workshop(uint64_t);

bool lambda_4b299c8a_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = IsValidSnapPoint_Workshop(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint8_t*>(value2) = static_cast<uint8_t>(callResult1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value4);
    return value5 == static_cast<uint8_t>(0);
}
}   // namespace ns_lambda_4b299c8a_operator_call

// @f4 0x1401ff750
namespace ns_lambda_9dace970_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual void s62();
    virtual void s63();
    virtual void s64();
    virtual void s65();
    virtual void s66();
    virtual void s67();
    virtual void s68();
    virtual void s69();
    virtual void s70();
    virtual void s71();
    virtual void s72();
    virtual void s73();
    virtual void s74();
    virtual void s75();
    virtual void s76();
    virtual void s77();
    virtual void s78();
    virtual void s79();
    virtual void s80();
    virtual void s81();
    virtual void s82();
    virtual void s83();
    virtual void s84();
    virtual void s85();
    virtual void s86();
    virtual void s87();
    virtual void s88();
    virtual void s89();
    virtual void s90();
    virtual void s91();
    virtual void s92();
    virtual void s93();
    virtual void s94();
    virtual void s95();
    virtual void s96();
    virtual void s97();
    virtual void s98();
    virtual void s99();
    virtual void s100();
    virtual void s101();
    virtual void s102();
    virtual void s103();
    virtual void s104();
    virtual void s105();
    virtual void s106();
    virtual void s107();
    virtual void s108();
    virtual void s109();
    virtual void s110();
    virtual void s111();
    virtual void s112();
    virtual void s113();
    virtual void s114();
    virtual void s115();
    virtual void s116();
    virtual void s117();
    virtual void s118();
    virtual void s119();
    virtual void s120();
    virtual void s121();
    virtual void s122();
    virtual void s123();
    virtual void s124();
    virtual void s125();
    virtual void s126();
    virtual void s127();
    virtual void s128();
    virtual void s129();
    virtual void s130();
    virtual void s131();
    virtual void s132();
    virtual void s133();
    virtual void s134();
    virtual void s135();
    virtual void s136();
    virtual void s137();
    virtual void s138();
    virtual void s139();
    virtual __int64 s140();
};

extern unsigned char atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_6[];
extern unsigned char string_93[];
extern unsigned char anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr[];
extern unsigned char anonymous_namespace_ForEachConnectPoint_local_static_guard_4[];
extern unsigned char BSConnectPoint_Parents_TagS[];
unsigned char IsValidSnapPoint_Workshop(__int64);
void BSTArray_ForEach_lambda_aad38bcc(__int64, __int64);
void BSFixedString_ctor_char(__int64, __int64);
__int64 NiObjectNET_GetExtraData(__int64, __int64);
void atexit_atonexit(__int64);

int lambda_9dace970_operator_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[14]; } lframe;
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    unsigned char v1011;
    __int64 v1020;
    __int64 v1021;
    __int64 v1022;
    __int64 v1023;
    __int64 v1024;
    __int64 v_lh0;
    __int64 v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1030;
    __int64 v1031;
    __int64 v1032;
    __int64 v1037;
    __int64 v1046;
    __int64 v1047;
    __int64 v1052;
    __int64 v1061;
    unsigned int v1062;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1079;
    __int64 v1093;
    __int64 v1094;
    __int64 v1095;
    __int64 v1096;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v1113;
    unsigned int v1114;
    unsigned int v1115;
    __int64 v_l8;
    unsigned char t9;
    __int64 v_w_rsp;
    v1004 = (__int64)((__int64)(a0));
    v1005 = (__int64)((__int64)(a1));
    v1006 = (__int64)((__int64)(a1));
    v1011 = (unsigned char)IsValidSnapPoint_Workshop((__int64)(v1005));
    v1020 = (unsigned int)((unsigned int)0);
    if (v1011 != (unsigned char)0) {
        v1021 = (__int64)(*(__int64*)((char*)(v1004) + 8));
        v1022 = (__int64)(*(__int64*)((char*)(v1004)));
        *(__int64*)((char*)((__int64)&lframe) + 48) = (__int64)(v1006);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1021);
        v1023 = (__int64)(*(__int64*)((char*)(v1004) + 16));
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1022);
        *(__int64*)((char*)((__int64)&lframe) + 32) = (__int64)(v1023);
        v1024 = (__int64)(*(__int64*)((char*)(v1004) + 24));
        v_lh0 = (__int64)(v1020);
        *(__int64*)((char*)((__int64)&lframe) + 40) = (__int64)(v1024);
        v1025 = (__int64)(*(__int64*)((char*)(v1004) + 32));
        *(__int64*)((char*)((__int64)&lframe) + 56) = (__int64)(v1025);
        v1026 = (__int64)(*(__int64*)((char*)(v1004) + 40));
        *(__int64*)((char*)((__int64)&lframe) + 64) = (__int64)(v1026);
        v1027 = (__int64)(*(__int64*)((char*)(v1004) + 48));
        *(__int64*)((char*)((__int64)&lframe) + 72) = (__int64)(v1027);
        v1028 = (__int64)(*(__int64*)((char*)(v1004) + 56));
        *(__int64*)((char*)((__int64)&lframe) + 80) = (__int64)(v1028);
        v1029 = (__int64)(*(__int64*)((char*)(v1004) + 64));
        *(__int64*)((char*)((__int64)&lframe) + 88) = (__int64)(v1029);
        v1030 = (__int64)(*(__int64*)((char*)(v1004) + 72));
        *(__int64*)((char*)((__int64)&lframe) + 96) = (__int64)(v1030);
        v1031 = (__int64)(*(__int64*)((char*)(v1004) + 80));
        *(__int64*)((char*)((__int64)&lframe) + 104) = (__int64)(v1031);
        if (v1022 != (__int64)0) {
            v1032 = (__int64)(*(__int64*)((char*)(v1022)));
            v1037 = (__int64)((vc0*)(v1022))->s140();
            if (v1037 != (__int64)0) {
                v1046 = (__int64)((__int64)BSConnectPoint_Parents_TagS);
                v1047 = (__int64)(v1037);
                v1052 = (__int64)NiObjectNET_GetExtraData((__int64)(v1047), (__int64)(v1046));
                v1061 = (__int64)(v1052);
                if (v1052 != (__int64)0) {
                    v1062 = (unsigned int)((int)(*(int*)anonymous_namespace_ForEachConnectPoint_local_static_guard_4));
                    t9 = (unsigned char)((unsigned char)(v1062) & (unsigned char)1);
                    if (t9 == (unsigned char)0) {
                        v1063 = (unsigned int)(v1062 | (unsigned int)1);
                        v1064 = (__int64)((__int64)string_93);
                        *(int*)anonymous_namespace_ForEachConnectPoint_local_static_guard_4 = (int)(v1063);
                        v1065 = (__int64)((__int64)anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr);
                        BSFixedString_ctor_char((__int64)(v1065), (__int64)(v1064));
                        v1079 = (__int64)((__int64)atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_6);
                        atexit_atonexit((__int64)(v1079));
                    }
                    v1093 = (__int64)((__int64)&v_lh0);
                    v1094 = (__int64)(v1061 + (__int64)24);
                    v1095 = (__int64)((__int64)&lframe);
                    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1093);
                    v1096 = (__int64)((__int64)&lframe + (__int64)16);
                    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1096);
                    BSTArray_ForEach_lambda_aad38bcc((__int64)(v1094), (__int64)(v1095));
                }
            }
        }
    }
    v1110 = (__int64)(*(__int64*)((char*)(v1004) + 56));
    v1111 = (__int64)((__int64)&v_l8);
    v1112 = (__int64)(*(__int64*)((char*)(v1111) + 24));
    v1113 = (__int64)(*(__int64*)((char*)(v1111) + 32));
    v1114 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1110)) == (unsigned char)(v1020));
    v1115 = (unsigned int)(v1114);
    v_w_rsp = (__int64)(v1111);
    return (int)((int)(v1115));
}
}   // namespace ns_lambda_9dace970_operator_call

// @f4 0x1401fff20
namespace ns_SplineUtils_AddPowerLink {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xf8];
	unsigned __int64 u100;
};

void ExtraDataList_AddPowerLink(unsigned __int64);

void SplineUtils_AddPowerLink(Object* apThis)
{
	ExtraDataList_AddPowerLink(apThis->u100);
	apThis->V13(0x200);
}
}   // namespace ns_SplineUtils_AddPowerLink

// @f4 0x1401fffc0
namespace ns_SplineUtils_RebuildBendableSpline {
extern unsigned __int64 TaskQueueInterface_pInstance;
void TaskQueueInterface_QueueRebuildBendableSpline(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

void SplineUtils_RebuildBendableSpline(unsigned __int64 auiArg0, unsigned char auiArg1, unsigned __int64 auiArg2)
{
	TaskQueueInterface_QueueRebuildBendableSpline(TaskQueueInterface_pInstance, auiArg0, (unsigned char)auiArg1, auiArg2);
}
}   // namespace ns_SplineUtils_RebuildBendableSpline

// @f4 0x1401fffe0
namespace ns_SplineUtils_GetLinkTypeForSnapPoint {
// The first accepted kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopPowerInputString;

// The second accepted kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopPowerOutputString;

// The default kind.  src: reasoned name
extern "C" void* FixedStrings_strWorkshopSnapPointString;

// The classified object.  src: reasoned name
struct ClassifiedObject {
    uint8_t m_pad000[0x10];
    void* m_pField10;   // +0x10
};

// Classifies the object and reports whether it is usable.  src: reasoned name
bool SplineUtils_GetLinkTypeForSnapPoint(ClassifiedObject** self, uint32_t* out)
{
    void* kind = (*self)->m_pField10;
    uint32_t v;

    if (kind == FixedStrings_strWorkshopPowerInputString)
        v = 1;
    else if (kind == FixedStrings_strWorkshopPowerOutputString)
        v = 2;
    else
        v = 0;

    *out = v;
    return v != 0 || (*self)->m_pField10 == FixedStrings_strWorkshopSnapPointString;
}
}   // namespace ns_SplineUtils_GetLinkTypeForSnapPoint

// @f4 0x140200030
namespace ns_SplineUtils_SnapPointMatchesLinkType {
// addr: 0x140200030
// src: reasoned

extern void* FixedStrings_strWorkshopSnapPointString;
extern void* FixedStrings_strWorkshopPowerInputString;
extern void* FixedStrings_strWorkshopPowerOutputString;

struct Object
{
    uint8_t unk00[0x10];
    void*   type;
};

bool SplineUtils_SnapPointMatchesLinkType(Object* const* object, int kind)
{
    void* type = (*object)->type;
    int k = 0;
    if (type == FixedStrings_strWorkshopPowerInputString)
    {
        k = 1;
    }
    else
    {
        k = (type == FixedStrings_strWorkshopPowerOutputString) ? 2 : 0;
    }
    if (k || type == FixedStrings_strWorkshopSnapPointString)
    {
        if (k == kind)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_SplineUtils_SnapPointMatchesLinkType

// @f4 0x140200080
namespace ns_SplineUtils_GetSplineSnapPointLocation {
// src: PC_PDB_2019 0x140200080

struct BSFixedString_200080 { const char* data; };
struct NiTransform_200080 { float rot[12]; float trans[3]; float scale; };

class TESObjectREFR
{
public:
    void** vtbl;
    unsigned char pad[0xc8];
    unsigned int fD0, fD4, fD8;
};

extern BSFixedString_200080 BSConnectPoint_Parents_TagS;
extern unsigned int anonymous_namespace_ForEachConnectPoint_local_static_guard_5;
extern BSFixedString_200080 anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;
extern unsigned char atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_4[];

void TESObjectREFR_GetTransform(TESObjectREFR* obj, NiTransform_200080* out);
void* NiObjectNET_GetExtraData(void* obj, const BSFixedString_200080* name);
void BSFixedString_ctor_char(BSFixedString_200080* str, const char* text);
void atexit_atonexit(void* fn);
void BSTArray_ForEach_lambda_303ce1ae(void* target, void** args);

void SplineUtils_GetSplineSnapPointLocation(TESObjectREFR* obj, unsigned int linkType, unsigned int* out)
{
    out[0] = obj->fD0;
    out[1] = obj->fD4;
    out[2] = obj->fD8;

    TESObjectREFR* parent = ((TESObjectREFR* (*)())obj->vtbl[0x8c])();
    if (parent == 0)
        return;

    NiTransform_200080 transform;
    transform.scale = 1.0f;
    TESObjectREFR_GetTransform(obj, &transform);

    void* holder;
    void** args[5];
    args[0] = (void**)&linkType;
    args[1] = (void**)&parent;
    args[2] = (void**)obj;
    args[3] = (void**)out;
    args[4] = (void**)&transform;

    (&holder)[0] = 0;
    TESObjectREFR* parent2 = ((TESObjectREFR* (*)(TESObjectREFR*))obj->vtbl[0x8c])(obj);
    if (parent2 == 0)
        return;

    void* extra = NiObjectNET_GetExtraData(parent2, &BSConnectPoint_Parents_TagS);
    if (extra == 0)
        return;

    if ((anonymous_namespace_ForEachConnectPoint_local_static_guard_5 & 1) == 0) {
        anonymous_namespace_ForEachConnectPoint_local_static_guard_5 |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr, "WorkshopConnectPoints");
        atexit_atonexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_Workshop_4);
    }

    void** indirect[2];
    indirect[0] = &holder;
    indirect[1] = (void**)args;
    BSTArray_ForEach_lambda_303ce1ae((void*)((unsigned char*)extra + 0x18), (void**)indirect);
}
}   // namespace ns_SplineUtils_GetSplineSnapPointLocation

// @f4 0x1402009a0
namespace ns_SplineUtils_HasSplineBetweenReferences {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void ReleaseObject();

    long countAndFlags;
};

struct LinkedReferenceList;
struct WorldReference
{
    void* dispatch;
    uint64_t formFlags;
    uint64_t formId;
    uint64_t formState;
    ReferenceCounter counter;
    unsigned char referenceData[0xd0];
    LinkedReferenceList* linkedReferences;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct ReferencePointer
{
    WorldReference* reference;

    ReferencePointer() : reference(0) {}

    static void Release(WorldReference* object)
    {

        if (object)
        {
            ReferenceCounter* counter = &object->counter;
            if (!(_InterlockedDecrement(&counter->countAndFlags) & 0x3ff))
            {
                counter->ReleaseObject();
            }
        }
    }
};

struct LinkedReferenceQuery
{
    const ReferenceHandle* source;
    const ReferenceHandle* target;
    uint32_t* matches;
    uint32_t* visited;
    bool* found;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, ReferencePointer* resolved);
void ExtraDataList_ForEachPowerLink_lambda_086cbaef(LinkedReferenceList* list, const LinkedReferenceQuery* query);

bool SplineUtils_HasSplineBetweenReferences(const ReferenceHandle& source, const ReferenceHandle& target, uint32_t requiredMatches)
{
    uint32_t matches = 0;
    uint32_t visited = 0;
    bool found = false;
    ReferenceHandle targetHandle = target;
    ReferenceHandle sourceHandle = source;
    ReferencePointer reference;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&sourceHandle, &reference);
    WorldReference* object = reference.reference;
    if (object)
    {
        LinkedReferenceList* list = object->linkedReferences;
        LinkedReferenceQuery query = { &sourceHandle, &targetHandle, &matches, &visited, &found };
        ExtraDataList_ForEachPowerLink_lambda_086cbaef(list, &query);
    }
    const bool hasMatch = found;
    ReferencePointer::Release(object);
    if (hasMatch && (!requiredMatches || matches == requiredMatches))
    {
        return true;
    }
    return false;
}
}   // namespace ns_SplineUtils_HasSplineBetweenReferences

// @f4 0x140200a90
namespace ns_SplineUtils_GetEndPointsForSpline {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void ExtraDataList_ForEachPowerLink_lambda_f072903c(void* self, void* args);

extern "C" void SplineUtils_GetEndPointsForSpline(void* self, uint32_t* out1, uint32_t* out2, uint32_t* out3, uint64_t arg5)
{
    uint32_t value = BSUntypedPointerHandle_21_5_hNull;
    uint64_t args[4];
    args[0] = reinterpret_cast<uint64_t>(out1);
    args[1] = reinterpret_cast<uint64_t>(out2);
    *out3 = value;
    args[2] = reinterpret_cast<uint64_t>(out3);
    *out1 = BSUntypedPointerHandle_21_5_hNull;
    args[3] = arg5;
    void* target = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x100);
    ExtraDataList_ForEachPowerLink_lambda_f072903c(target, args);
}
}   // namespace ns_SplineUtils_GetEndPointsForSpline

// @f4 0x140200e50
namespace ns_SplineUtils_ConnectSpline {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback4)(uint64_t, uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
extern uint64_t Workshop_WorkshopItemKeyword_pForm;
void ExtraDataList_AddPowerLink(uint64_t, uint64_t, uint32_t);
uint64_t ExtraDataList_GetLinkedRef(uint64_t, uint64_t, uint8_t);

void SplineUtils_ConnectSpline(int64_t *argument1,uint32_t argument2,int64_t *argument3,uint32_t argument4,
                  int64_t *argument5)

{
  int64_t *value1;

  ExtraDataList_AddPowerLink((uint64_t)(argument1[0x20]),(uint64_t)(argument5),(uint32_t)(argument2));
  (*reinterpret_cast<const StoredCallback1*>((*argument1 + 0x68)))((uint64_t)(argument1), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(argument3[0x20]),(uint64_t)(argument5),(uint32_t)(argument4));
  (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x68)))((uint64_t)(argument3), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(argument5[0x20]),(uint64_t)(argument1),(uint32_t)(argument2));
  (*reinterpret_cast<const StoredCallback3*>((*argument5 + 0x68)))((uint64_t)(argument5), (uint64_t)(0x200));
  ExtraDataList_AddPowerLink((uint64_t)(argument5[0x20]),(uint64_t)(argument3),(uint32_t)(argument4));
  (*reinterpret_cast<const StoredCallback4*>((*argument5 + 0x68)))((uint64_t)(argument5), (uint64_t)(0x200));
  value1 = (int64_t *)ExtraDataList_GetLinkedRef((uint64_t)(argument1[0x20]),(uint64_t)(Workshop_WorkshopItemKeyword_pForm),(uint8_t)(1));
  if (value1 != (int64_t *)0x0) {
    (*reinterpret_cast<const StoredCallback5*>((*value1 + 0x68)))((uint64_t)(value1), (uint64_t)(0x200));
  }
  return;
}
}   // namespace ns_SplineUtils_ConnectSpline

// @f4 0x140200f50
namespace ns_SplineUtils_DisconnectSpline {
struct InventoryOwner;
struct ExtraDataList;
struct InventoryEntry;
struct Reference;
struct SpinLock;

void ExtraDataList_ForEachPowerLink_lambda_29e03b88(InventoryOwner* owner, Reference* const* reference);
void BSReadWriteLock_LockForWrite(SpinLock* lock);
void BSReadWriteLock_UnlockWrite(SpinLock* lock);
void BaseExtraList_RemoveExtra_u_char(ExtraDataList* list, uint8_t type);
Reference* ExtraDataList_GetLinkedRef(InventoryOwner* owner, InventoryEntry* entry, bool create);
extern InventoryEntry* Workshop_WorkshopItemKeyword_pForm;

struct ExtraDataList
{
    void* head;
    void* presence;
    void* allocator;
};

struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

struct InventoryOwner
{
    void* vtable;
    ExtraDataList extraData;
    SpinLock lock;
};

struct ExtraDataGuard
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForWrite(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
};

struct ReferenceChanges
{
    void (*precedingMethods[13])(Reference*);
    void (*MarkChanged)(Reference*, uint32_t);
};

struct Reference
{
    ReferenceChanges* methods;
    uint8_t referenceData[0xf8];
    InventoryOwner* inventory;
};

void SplineUtils_DisconnectSpline(Reference* reference)
{
    Reference* trackedReference = reference;
    ExtraDataList_ForEachPowerLink_lambda_29e03b88(reference->inventory, &trackedReference);

    InventoryOwner* inventory = reference->inventory;
    ExtraDataGuard guard;
    guard.Enter(&inventory->lock);
    BaseExtraList_RemoveExtra_u_char(&inventory->extraData, 0xd0);
    guard.Leave();

    reference->methods->MarkChanged(reference, 0x200);
    Reference* related = ExtraDataList_GetLinkedRef(reference->inventory, Workshop_WorkshopItemKeyword_pForm, true);
    if (related)
        related->methods->MarkChanged(related, 0x200);
}
}   // namespace ns_SplineUtils_DisconnectSpline

// @f4 0x140201010
namespace ns_lambda_29e03b88_operator_call {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count
};

class Reference
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void SetFlags(uint32_t flags);   // 0x68

    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
    char pad030[0x100 - 0x30];
    void* parent;                            // 0x100
};

struct Visitor_140201010
{
    void* argument;

    int lambda_29e03b88_operator_call(const uint32_t* handle, void* unused);
};

struct ReferencePtr
{
    Reference* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, ReferencePtr* reference);
void ExtraDataList_RemovePowerLink(void* parent, void* argument);

// Visitor: for a handle that resolves, runs ExtraDataList_RemovePowerLink on its parent and sets flag 0x200. Always continues.
int Visitor_140201010::lambda_29e03b88_operator_call(const uint32_t* handle, void* unused)
{
    ReferencePtr found;
    found.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &found);
    Reference* reference = found.pointer;
    if (reference)
    {
        ExtraDataList_RemovePowerLink(reference->parent, argument);
        reference->SetFlags(0x200);
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace ns_lambda_29e03b88_operator_call

// @f4 0x140201090
namespace ns_PowerUtils_SetInitialState_TESObjectREFR_bool {
extern uint8_t SendPoweredOnC;
extern uint8_t SendPoweredOffC;
// src: reasoned — selects one of two shared notifications for the embedded
// interface.
void DispatchSelectedNotification(void *object, bool first) {
  void *component = static_cast<uint8_t *>(object) + 0x48;
  typedef void (*Dispatch)(void *, const void *);
  Dispatch *methods = *static_cast<Dispatch **>(component);
  if (first) {
    methods[1](component, &SendPoweredOnC);
  } else {
    methods[1](component, &SendPoweredOffC);
  }
}
}   // namespace ns_PowerUtils_SetInitialState_TESObjectREFR_bool

// @f4 0x1402010c0
namespace ns_PowerUtils_SetInitialState_TESObjectREFR {
typedef uint64_t (*MemberCallback_35)(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_53)(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback_69)(uint64_t, uint64_t);

extern uint64_t PowerUtils_WorkshopStartPoweredOffObject_pForm;
extern uint64_t PowerUtils_WorkshopStartPoweredOnObject_pForm;
extern unsigned char SendPoweredOffC[];
extern unsigned char SendPoweredOnC[];

void PowerUtils_SetInitialState_TESObjectREFR(uint64_t arg1)
{
    const uint64_t value101 = PowerUtils_WorkshopStartPoweredOffObject_pForm;
    const uint64_t value171 = PowerUtils_WorkshopStartPoweredOnObject_pForm;
    if (!(value101 == 0)) {
        if (!(value171 == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
            const uint64_t callResult531 = (*reinterpret_cast<const MemberCallback_35*>(value371 + 0x8))((arg1 + 0x50), value171, 0);
            if (!(static_cast<uint8_t>(callResult531) == 0)) {
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                const uint64_t callResult1051 = (*reinterpret_cast<const MemberCallback_69*>(value971 + 0x8))(arg1 + 0x48, reinterpret_cast<uintptr_t>(SendPoweredOnC));
            } else {
                const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg1 + 0x50);
                const uint64_t callResult831 = (*reinterpret_cast<const MemberCallback_53*>(value691 + 0x8))(arg1 + 0x50, value101, 0);
                if (!(static_cast<uint8_t>(callResult831) == 0)) {
                    const uint64_t value971 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
                    const uint64_t callResult1051 = (*reinterpret_cast<const MemberCallback_69*>(value971 + 0x8))(arg1 + 0x48, reinterpret_cast<uintptr_t>(SendPoweredOffC));
                }
            }
        }
    }
}
}   // namespace ns_PowerUtils_SetInitialState_TESObjectREFR

// @f4 0x140201210
namespace ns_PowerUtils_ItemGeneratesPower {
char *BSTSingletonImplicit_ActorValue_QInstance(void *object);

struct VirtualObject {
  virtual void U00();
  virtual void U08();
  virtual void U10();
  virtual float Slot18(void *value);
};

bool PowerUtils_ItemGeneratesPower(void *object) {
  char *global = BSTSingletonImplicit_ActorValue_QInstance(object);
  VirtualObject *nested =
      reinterpret_cast<VirtualObject *>(static_cast<char *>(object) + 0x58);
  void *value = *reinterpret_cast<void **>(global + 0x340);
  return nested->Slot18(value) > 0.0f;
}
}   // namespace ns_PowerUtils_ItemGeneratesPower

// @f4 0x140201250
namespace ns_PowerUtils_ItemRadiatesPower {
extern void *BSTSingletonImplicit_ActorValue_QInstance();

// src: reasoned positive-value test for a registry property.
bool HasPositiveRegistryScalar(void *object) {
  void *registry = BSTSingletonImplicit_ActorValue_QInstance();
  void *property = *reinterpret_cast<void **>(
      static_cast<uint8_t *>(registry) + 0x348);
  void *component = static_cast<uint8_t *>(object) + 0x58;
  typedef float (*Query)(void *, void *);
  return (*static_cast<Query **>(component))[3](component, property) > 0.0f;
}
}   // namespace ns_PowerUtils_ItemRadiatesPower

// @f4 0x140201290
namespace ns_PowerUtils_IsConnectedToOutput {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x100];
    void* m100;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj38
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
    void* m20;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* ExtraDataList_ForEachPowerLink_lambda_086cbaef(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);

bool PowerUtils_IsConnectedToOutput(void* apThis, void* arLogicGate)
{
    unsigned char tmp[4];
    int tmp2;
    int tmp3;
    unsigned char tmp4[4];
    Object* tmp5;
    unsigned char tmp6;
    StackObj38 tmp7;
    tmp2 = 0;
    tmp3 = 0;
    void* result = TESObjectREFR_GetHandle(arLogicGate, tmp);
    void* result2 = TESObjectREFR_GetHandle(apThis, tmp4);
    tmp6 = 0;
    tmp5 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(result2, &tmp5);
    void* value10 = tmp5;
    if (tmp5 != 0)
    {
        void* value4 = tmp5->m100;
        tmp7.m10 = &tmp2;
        tmp7.m0 = result2;
        tmp7.m18 = &tmp3;
        tmp7.m8 = result;
        tmp7.m20 = &tmp6;
        Object2* value5 = (Object2*)tmp5;
        ExtraDataList_ForEachPowerLink_lambda_086cbaef(value4, &tmp7);
        Object3* sub = (Object3*)&value5->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value10 = value5;
    }
    return (tmp2 == 2);
}
}   // namespace ns_PowerUtils_IsConnectedToOutput

// @f4 0x140201390
namespace ns_lambda_0befc65d_operator_call {
class DispatchInterface_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t lambda_0befc65d_operator_call(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (!(value2 != 0)) {
        std::_Xbad_function_call();
    }
    return reinterpret_cast<DispatchInterface_1e*>(value2)->Invoke();
}
}   // namespace ns_lambda_0befc65d_operator_call

// @f4 0x1402013c0
namespace ns_PowerUtils_EnableSparks {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
class ExtraDataList;
extern void ExtraDataList_dtor(ExtraDataList*) throw();
class ExtraDataList {
public:
    long refCount;
    void release() {
        if (!_InterlockedDecrement(&refCount)) {
            ExtraDataList_dtor(this);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(this, false);
        }
    }
};
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long refCount;
    void Release() {
        unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    unsigned flags;
    unsigned formID;
    char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void Enable(bool aResetInventory) throw();
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    NiPointer& operator=(T* apObject) {
        T* pold = ptr;
        if (pold != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->refCount);
            ptr = apObject;
            if (pold)
                pold->Release();
        }
        return *this;
    }
};
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template<class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& spSmartPointerOut) throw() {
    const unsigned iBits = aHandle.value;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
            aHandle.value = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
struct TESObjectCELL;
struct TESWorldSpace;
class TESBoundObject;
struct NEW_REFR_DATA {
    NEW_REFR_DATA(const NiPoint3& arLocation, const NiPoint3& arDirection, TESBoundObject* apObject, TESObjectCELL* apInterior, TESWorldSpace* apWorld)
        : location(arLocation), direction(arDirection), object(apObject), interior(apInterior), world(apWorld), reference(0), addPrimitive(0), additionalData(0), instanceFilter(0),
          modExtra(0), maxLevel(0), forcePersist(false), clearStillLoadingFlag(true), initializeScripts(true),
          initiallyDisabled(false) {}
    virtual void HandlePre3D(TESObjectREFR*) {}
    NiPoint3 location, direction;
    TESBoundObject* object;
    TESObjectCELL* interior;
    TESWorldSpace* world;
    TESObjectREFR* reference;
    void* addPrimitive;
    void* additionalData;
    struct ExtraOwner { ExtraDataList* ptr; ExtraOwner() : ptr(0) {} ~ExtraOwner() { if (ptr) ptr->release(); } } extra;
    void* instanceFilter;
    void* modExtra;
    unsigned short maxLevel;
    bool forcePersist, clearStillLoadingFlag, initializeScripts, initiallyDisabled;
};
class TESDataHandler { public: ObjectRefHandle CreateReferenceAtLocation(NEW_REFR_DATA&) throw(); };
class TaskQueueInterface { public: void QueueDisableReference(TESObjectREFR* apReference) throw(); };
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern ObjectRefHandle PowerUtils_hSparksRefr;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern TESBoundObject* PowerUtils_PowerSparks_pForm;
extern NiPoint3 NiPoint3_ZERO_2;

namespace Workshop {
struct ContextData {
    NiPoint3 kPosition;
    NiPoint3 kDirection;
    char pad18[8];
    TESObjectCELL* pInterior;
    TESWorldSpace* pWorld;
};
}
namespace PowerUtils {
void EnableSparks(bool abEnable, const Workshop::ContextData& arContext);
}

// src: PC_PDB_2019 0x1402013c0
void PowerUtils::EnableSparks(bool abEnable, const Workshop::ContextData& arContext)
{
    if (PowerUtils_hSparksRefr.value == BSUntypedPointerHandle_21_5_hNull.value && PowerUtils_PowerSparks_pForm) {
        NEW_REFR_DATA refData(arContext.kPosition, NiPoint3_ZERO_2, PowerUtils_PowerSparks_pForm, arContext.pInterior, arContext.pWorld);
        PowerUtils_hSparksRefr = BSTSingletonSDMBase_pinstanceS_17->CreateReferenceAtLocation(refData);
    }
    NiPointer<TESObjectREFR> spsparksRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(PowerUtils_hSparksRefr, spsparksRef);
    if (spsparksRef) {
        if (abEnable)
            spsparksRef->Enable(true);
        else
            TaskQueueInterface_pInstance->QueueDisableReference(spsparksRef);
    }
}
}   // namespace ns_PowerUtils_EnableSparks

// @f4 0x140201570
namespace ns_PowerUtils_SyncSparks {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char Workshop_UpdatePositionItemsA[];
extern unsigned char PowerUtils_hSparksRefr[];
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* AddUnique_Workshop_2(void*, void*);
void* TESObjectREFR_SetAngleOnReferenceZ(void*, float);
void* TESObjectREFR_SetLocationOnReference(void*, void*);
void* TESObjectREFR_GetHandle(void*, void*);

void PowerUtils_SyncSparks(void* apArg1, float apArg2)
{
    void* tmp;
    int tmp2;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(PowerUtils_hSparksRefr, &tmp);
    void* value10 = tmp;
    if (tmp != 0)
    {
        Object* value2 = (Object*)tmp;
        TESObjectREFR_SetLocationOnReference(tmp, apArg1);
        TESObjectREFR_SetAngleOnReferenceZ(value2, apArg2);
        void* result4 = TESObjectREFR_GetHandle(value2, &tmp2);
        AddUnique_Workshop_2(Workshop_UpdatePositionItemsA, result4);
        Object2* sub = (Object2*)&value2->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value10 = value2;
    }
}
}   // namespace ns_PowerUtils_SyncSparks

// @f4 0x140201930
namespace ns_PowerUtils_IsWithinRadiatorRange {
class SubObject {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual float unk18(void* arg);
};

struct Entity {
    uint8_t unk00[0x58];
    SubObject unk58;
    uint8_t unk60[0x70];
    __m128 unkd0;
};

struct QueryResult {
    uint8_t unk00[0x348];
    void* unk348;
};

QueryResult* BSTSingletonImplicit_ActorValue_QInstance(Entity* entity);
float TESObjectREFR_GetModelBoundSize(Entity* entity);

bool PowerUtils_IsWithinRadiatorRange(Entity* first, Entity* second)
{
    QueryResult* result = BSTSingletonImplicit_ActorValue_QInstance(first);
    float radius = first->unk58.unk18(result->unk348);
    if (radius > 0.0f) {
        __m128 delta = _mm_sub_ps(first->unkd0, second->unkd0);
        float reach = TESObjectREFR_GetModelBoundSize(second) + radius;
        float dy = delta.m128_f32[1];
        float dx = delta.m128_f32[0];
        float dz = delta.m128_f32[2];
        float distanceSquared = dx * dx + dy * dy + dz * dz;
        return reach * reach >= distanceSquared ? true : false;
    }
    return false;
}
}   // namespace ns_PowerUtils_IsWithinRadiatorRange

// @f4 0x1402019e0
namespace ns_PowerUtils_UpdatePowerOnItems {
struct Object;

struct Capture1
{
    Object* other;
    void** extra;
};

struct Functor1
{
    Capture1* capture;
};

struct Capture2
{
    Object* self;
    void** extra;
};

struct Functor2
{
    Capture2* capture;
};

void BSTBTreePolicy_IterateNode_Workshop_6(void* list, Functor1* functor);
void BSTBTreePolicy_IterateNode_Workshop_3(void* list, Functor2* functor);

struct Object
{
    char pad[0x10];
    void* list;     // 0x10
    void PowerUtils_UpdatePowerOnItems(Object* other, void* extra);
};

void Object::PowerUtils_UpdatePowerOnItems(Object* other, void* extra)
{
    {
        Capture1 capture = { other, &extra };
        Functor1 functor = { &capture };
        if (list)
            BSTBTreePolicy_IterateNode_Workshop_6(list, &functor);
    }
    {
        Capture2 capture = { this, &extra };
        Functor2 functor = { &capture };
        if (other->list)
            BSTBTreePolicy_IterateNode_Workshop_3(other->list, &functor);
    }
}
}   // namespace ns_PowerUtils_UpdatePowerOnItems

// @f4 0x140201a60
namespace ns_PowerUtils_MakeConnectionsForRadiator {
struct TESObjectREFR;
struct WorkshopExtraData;

struct PowerRoot {
    TESObjectREFR* entries[6];
    TESObjectREFR* nodes[7];
    uint32_t uiUsedEntries;
};

struct PowerSet {
    char pad0[0x10];
    PowerRoot* pRoot;
};

struct RadiatorCapture {
    TESObjectREFR* radiator;
    WorkshopExtraData* extra;
};

struct IterateFunctor {
    RadiatorCapture* capture;
};

extern "C" {
int BSTBTreePolicy_IterateNode_Workshop_4(TESObjectREFR* node, IterateFunctor* functor);
void PowerUtils_ConnectToRadiator(TESObjectREFR* radiator, TESObjectREFR* item, WorkshopExtraData* extra);
}

// Connects every item in the potentially-powered set to the radiator.
namespace PowerUtils {
void MakeConnectionsForRadiator(TESObjectREFR* arPowerRadiator,
                                const PowerSet* arPotentiallyPoweredSet,
                                WorkshopExtraData* arExtra) // src: PDB 1.10.155
{
    RadiatorCapture capture;
    capture.radiator = arPowerRadiator;
    capture.extra = arExtra;

    IterateFunctor functor;
    functor.capture = &capture;

    PowerRoot* pRoot = arPotentiallyPoweredSet->pRoot;
    if (pRoot == nullptr)
        return;

    uint32_t uiUsedEntries = pRoot->uiUsedEntries;
    if (uiUsedEntries == 0)
        return;

    TESObjectREFR** pEntries = pRoot->entries;
    TESObjectREFR** pNodes = pRoot->nodes;
    while (true) {
        TESObjectREFR* node = *pNodes;
        if (node != nullptr) {
            if (BSTBTreePolicy_IterateNode_Workshop_4(node, &functor) != 1)
                return;
        }
        PowerUtils_ConnectToRadiator(functor.capture->radiator, *pEntries, functor.capture->extra);
        ++pNodes;
        ++pEntries;
        if (--uiUsedEntries == 0)
            break;
    }

    TESObjectREFR* last = *pNodes;
    if (last != nullptr)
        BSTBTreePolicy_IterateNode_Workshop_4(last, &functor);
}
} // namespace PowerUtils
}   // namespace ns_PowerUtils_MakeConnectionsForRadiator

// @f4 0x140202050
namespace ns_lambda_f84b8c60_operator_call {
// One chained slot of the scatter table: a 32-bit key, a value pointer and the
// link to the next slot in the chain.
struct GridTableEntry {
    unsigned int key;            // +0x00
    unsigned int pad;            // +0x04
    void* value;                 // +0x08
    GridTableEntry* next;        // +0x10
};

// The kernel of the scatter table: the bucket count is a power of two, so the
// bucket index is the CRC masked with capacity-1.  src: modding community
struct GridTableKernel {
    unsigned int unk00;          // +0x00
    unsigned int capacity;       // +0x04
    unsigned int freeCount;      // +0x08
    unsigned int goodIndex;      // +0x0c
    void* sentinel;              // +0x10  end-of-chain marker
    unsigned long long unk18;    // +0x18
    GridTableEntry* buckets;     // +0x20

    bool Contains(unsigned int hash, unsigned int key) const
    {
        GridTableEntry* b = buckets;
        if (!b) return false;
        GridTableEntry* e = b + (hash & (capacity - 1));
        if (!e || !e->next) return false;
        do {
            if (e->key == key) return true;
            e = e->next;
        } while (e && e != sentinel);
        return false;
    }
};

// A holder with an eight byte prefix before the scatter table kernel.
struct GridTableHolder {
    void* unk00;                 // +0x00
    GridTableKernel table;       // +0x08
};

// A grid connection node as handed to the visitor.
struct GridConnectionNode {
    unsigned int id;             // +0x00
    unsigned int pad;            // +0x04
    void* gridSet;               // +0x08
};

struct GridVisitor {
    GridTableHolder* holder;     // +0x00
};

// The three shared functions, addressed by their bound placeholders.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int& crc, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_Workshop(GridTableKernel* kernel, GridTableEntry* slot, unsigned int hash,
                   const unsigned int& key, void* const& value, unsigned int& previous);
void BSTScatterTableBase_Rehash_Workshop(GridTableKernel* kernel);

// src: PC_PDB_2019 0x140202050
int lambda_f84b8c60_operator_call(GridVisitor* self, GridConnectionNode* arNode)
{
    unsigned int id = arNode->id;
    GridTableHolder* holder = self->holder;

    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, id, 0);

    if (holder->table.Contains(crc, id))
        return 1;

    void* value = arNode->gridSet;
    const unsigned int key = arNode->id;
    GridTableKernel* kernel = &self->holder->table;

    unsigned int hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key, 0);
    id = hash;

    GridTableEntry* freeSlot = kernel->buckets;

    if (!BSTScatterTableKernel_SetAt_Workshop(kernel, freeSlot, id, key, value, crc)) {
        do {
            BSTScatterTableBase_Rehash_Workshop(kernel);
            freeSlot = kernel->buckets;
        } while (!BSTScatterTableKernel_SetAt_Workshop(kernel, freeSlot, id, key, value, crc));
    }
    return 1;
}
}   // namespace ns_lambda_f84b8c60_operator_call

// @f4 0x1402021c0
namespace ns_lambda_e509066e_operator_call {
// src: reasoned
struct Item
{
    uint8_t  unk00[0x14];
    uint32_t id; // 0x14
};

void AddUnique_unsigned_int_BSTArrayHeapAllocator(void* list, const uint32_t* id);

// src: reasoned
struct Target
{
    bool PowerUtils_PowerGrid_ContainsNode(Item* item);

    uint8_t unk00[0x50];
    uint8_t list[0x10]; // 0x50
};

// src: reasoned
struct Visitor
{
    int32_t lambda_e509066e_operator_call(Item* item);

    Target* target; // 0x00
};

// Adds the item's id to the target's list when the target accepts it. Always continues.
int32_t Visitor::lambda_e509066e_operator_call(Item* item)
{
    if (item && target->PowerUtils_PowerGrid_ContainsNode(item))
    {
        uint32_t id = item->id;
        AddUnique_unsigned_int_BSTArrayHeapAllocator(target->list, &id);
    }
    return 1;
}
}   // namespace ns_lambda_e509066e_operator_call

// @f4 0x1402022e0
namespace ns_lambda_b5d9fab4_operator_call {
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Holder
{
    ScrapArray* array;
};

int lambda_b5d9fab4_operator_call(Holder* holder, void** value)
{
    ScrapArray* array = holder->array;
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
        new (array->data + index) void*(*value);
    return 1;
}
}   // namespace ns_lambda_b5d9fab4_operator_call

// @f4 0x1402024d0
namespace ns_lambda_26acf42a_operator_call {
struct FormProcessingContext {
  TESForm **cachedForm;
  bool *cachedResult;
  void *target;
};
extern bool PowerUtils_ItemInterruptsPower(TESForm *form);
extern void lambda_58352a7c_operator_call(void *target, TESForm *form);
// src: reasoned — reuses the cached processing decision for the same form
// identifier.
void ProcessUncachedForm(FormProcessingContext *context, TESForm *form) {
  TESForm *cached = *context->cachedForm;
  bool processed;
  if (cached && cached->iFormID == form->iFormID)
    processed = *context->cachedResult;
  else
    processed = PowerUtils_ItemInterruptsPower(form);
  if (!processed)
    lambda_58352a7c_operator_call(context->target, form);
}
}   // namespace ns_lambda_26acf42a_operator_call

// @f4 0x1402029c0
namespace ns_lambda_5067e6c8_operator_call {
struct ActorValue;
struct BSScrapArrayRefr;
struct BSTScrapSetRefr;

// src: PDB 1.10.155 BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_ActorValue_QInstance();
// src: PDB 1.10.155 TESForm::GetFormByNumericID
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
// src: PDB 1.10.155 PowerUtils::ItemIsPowerReceiver
bool PowerUtils_ItemIsPowerReceiver(TESObjectREFR* apRefr);
// src: PDB 1.10.155 PowerUtils::IsConnectedToOutput
bool PowerUtils_IsConnectedToOutput(TESObjectREFR* apSource, TESObjectREFR* apTarget);
// src: PDB 1.10.155 AddUnique<TESObjectREFR *, BSScrapArrayAllocator>
void AddUnique_TESObjectREFR_BSScrapArrayAllocator(BSScrapArrayRefr* pArray, TESObjectREFR** ppItem);

// src: PDB 1.10.155
struct ActorValue
{
    unsigned char pad0[0x408];
    ActorValueInfo* pLOGIC_OPERATION;
};

// src: PDB 1.10.155 the B-tree of BSTScrapSet<TESObjectREFR *>
struct BSTScrapSetRefr
{
    struct Node
    {
        TESObjectREFR* pEntries[6];
        Node* pNodes[7];
        unsigned int uiUsedEntries;
    };

    void* pArena;
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

namespace PowerUtils
{
// src: PDB 1.10.155
struct GridConnection
{
    unsigned int uiConnection;
    unsigned int uiConnector;
};
}

// src: PDB 1.10.155 the lambda inside PowerUtils::PowerGrid::GatherPowered
struct lambda_5067e6c8fd51c7001eb0ce0bf29ff504
{
    __int64 operator()(const PowerUtils::GridConnection* apConnection);

    TESObjectREFR** prefr;
    BSTScrapSetRefr* processedNodeSet;
    BSScrapArrayRefr* nodeQueue;
};

// src: PC_PDB_2019 0x1402029c0
__int64 lambda_5067e6c8fd51c7001eb0ce0bf29ff504::operator()(const PowerUtils::GridConnection* apConnection)
{
    TESObjectREFR* pForm = (TESObjectREFR*)TESForm_GetFormByNumericID(apConnection->uiConnection);
    TESObjectREFR* pconnection = pForm;

    if (pconnection)
    {
        TESObjectREFR* prefr = *this->prefr;
        int iRefPower;
        if (prefr != nullptr)
        {
            ActorValue* pRefActorValues = BSTSingletonImplicit_ActorValue_QInstance();
            iRefPower = (int)prefr->GetActorValue(*pRefActorValues->pLOGIC_OPERATION);
        }
        else
        {
            iRefPower = 0;
        }

        bool bRefHasPower = iRefPower != 0;

        ActorValue* pActorValues = BSTSingletonImplicit_ActorValue_QInstance();
        int iPower = (int)pForm->GetActorValue(*pActorValues->pLOGIC_OPERATION);
        bool bHasPower = iPower != 0;

        bool bConnected;
        if (bRefHasPower)
            bConnected = PowerUtils_IsConnectedToOutput(*this->prefr, pForm);
        else if (bHasPower)
            bConnected = !PowerUtils_IsConnectedToOutput(pForm, *this->prefr);
        else
            bConnected = false;

        BSTScrapSetRefr::Node* pNode = this->processedNodeSet->pRoot;
        while (pNode != nullptr)
        {
            unsigned int uiUsed = pNode->uiUsedEntries;
            unsigned int uiLower = 0;
            unsigned int uiUpper = uiUsed;
            while (uiLower < uiUpper)
            {
                unsigned int uiMiddle = (uiLower + uiUpper) >> 1;
                if (pForm <= pNode->pEntries[uiMiddle])
                    uiUpper = uiMiddle;
                else
                    uiLower = uiMiddle + 1;
            }
            if (uiUpper < uiUsed && pNode->pEntries[uiUpper] == pForm)
                return 1;
            pNode = pNode->pNodes[uiUpper];
        }

        if ((bRefHasPower || bHasPower) && !bConnected)
            return 1;

        if (PowerUtils_ItemIsPowerReceiver(*this->prefr))
            return 1;

        AddUnique_TESObjectREFR_BSScrapArrayAllocator(this->nodeQueue, &pconnection);

        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_5067e6c8_operator_call

// @f4 0x140202d30
namespace ns_lambda_1e2e2f32_operator_call {
// src: PC_PDB_2019 0x140202d30 (Shared/misc/Workshop.cpp)
// <lambda>::operator(): looks up the reference with the given form ID; if it is within radiator range of the
// captured reference and its form ID is in the captured ID list, it becomes the result. Keeps going until a
// result is found.

// src: PC_PDB_2019 (TESForm, the fields used here)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    void* pVtable;          // 00
    void* pSourceFiles;     // 08
    uint32_t iFormFlags;    // 10
    uint32_t iFormID;       // 14
};

class TESObjectREFR : public TESForm
{
};

namespace PowerUtils
{
    bool IsWithinRadiatorRange(TESObjectREFR& arRadiator, TESObjectREFR& arTarget);
}

// src: PC_PDB_2019 (BSTArray<uint32_t>, the parts used here)
struct RefIDArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t* GetData() const { return (uint32_t*)data; }
    uint32_t GetSize() const { return size; }

    uint32_t Find(uint32_t auiID) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < GetSize() && uiIndex == (uint32_t)-1; ++i)
        {
            if (GetData()[i] == auiID)
                uiIndex = i;
        }
        return uiIndex;
    }

};

// src: PC_PDB_2019 (the captured object: a list of reference form IDs at +0x50)
struct WorkshopRefIDList
{
    TESForm* pOwner;          // 00
    char cHeader[0x48];       // 08
    RefIDArray IDs;           // 50
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// src: PC_PDB_2019 (the lambda's captures)
struct RadiatorTargetCaptures
{
    TESObjectREFR* pRadiator;        // 00 (captured by reference)
    WorkshopRefIDList* pIDList;      // 08 (captured by reference)
    TESObjectREFR** ppResult;        // 10 (captured by reference)
};

// src: PC_PDB_2019 0x140202d30
ForEachResult lambda_1e2e2f32_operator_call(const RadiatorTargetCaptures* apCaptures, const uint32_t& auiFormID)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(auiFormID));
    if (pRef && PowerUtils::IsWithinRadiatorRange(*pRef, *apCaptures->pRadiator))
    {
        uint32_t uiID = pRef->iFormID;
        const WorkshopRefIDList& rList = *apCaptures->pIDList;
        bool bInList = rList.IDs.GetSize() ? rList.IDs.Find(uiID) < (uint32_t)-1 : false;
        if (bInList)
            *apCaptures->ppResult = pRef;
    }
    return *apCaptures->ppResult == 0 ? kContinue : kStop;
}
}   // namespace ns_lambda_1e2e2f32_operator_call

// @f4 0x140202de0
namespace ns_lambda_6c7925db_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

bool lambda_6c7925db_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(value3) = callResult1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5);
    return value6 == static_cast<uint64_t>(0);
}
}   // namespace ns_lambda_6c7925db_operator_call

// @f4 0x140202e30
namespace ns_lambda_054c0f92_operator_call {
class ActorValueInfo;

struct ActorValueBlock64
{
    uint64_t f00, f08, f10, f18, f20, f28, f30, f38;
};

class ActorValue
{
public:
    ActorValueBlock64 b000, b040, b080, b0C0;
    ActorValueBlock64 b100, b140, b180, b1C0;
    ActorValueBlock64 b200, b240, b280, b2C0;
    ActorValueBlock64 b300;
    ActorValueInfo* pPowerGenerated;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arAV);
    virtual float GetPermanentActorValue(const ActorValueInfo& arAV);
    virtual float GetBaseActorValue(const ActorValueInfo& arAV);
};

class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t iFormID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class TESObjectREFR : public TESForm, public ActorValueOwner
{
public:
};

namespace PowerUtils
{
    bool ItemInterruptsPower(TESObjectREFR& arRef);
}

struct PowerNode
{
    uint32_t uiFormID;
};

struct PowerAccumLambda
{
    TESForm* pSourceForm;
    float* pfTotalPower;
};

// Accumulates base generated power from connected workshop references that do not interrupt power.
// src: PC_PDB_2019 0x140202e30
int lambda_054c0f92_operator_call(PowerAccumLambda* apThis, const PowerNode& arNode)
{
    TESObjectREFR* pRef = static_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(arNode.uiFormID));
    if (pRef)
    {
        if (pRef->iFormID != apThis->pSourceForm->iFormID)
        {
            ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
            if (!(pRef->GetBaseActorValue(*pPowerAV) > 0.0f))
                return 1;
            if (PowerUtils::ItemInterruptsPower(*pRef))
                return 1;
        }
        ActorValueInfo* pPowerAV = BSTSingletonImplicit<ActorValue>::QInstance().pPowerGenerated;
        *apThis->pfTotalPower += pRef->GetBaseActorValue(*pPowerAV);
    }
    return 1;
}
}   // namespace ns_lambda_054c0f92_operator_call

// @f4 0x140202ec0
namespace ns_lambda_e0e04721_operator_call {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" float real_bf800000;

extern "C" int32_t lambda_e0e04721_operator_call(void* self, uint32_t* idPtr)
{
    void* obj = TESForm_GetFormByNumericID(*idPtr);
    if (obj != nullptr) {
        void* mgr = BSTSingletonImplicit_ActorValue_QInstance();
        uint64_t* vtable = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
        float result = reinterpret_cast<float(*)(void*, void*)>(vtable[1])(
            reinterpret_cast<uint8_t*>(obj) + 0x58,
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr) + 0x408));
        if (static_cast<int32_t>(result) != 0) {
            void* mgr2 = BSTSingletonImplicit_ActorValue_QInstance();
            uint64_t* vtable2 = *reinterpret_cast<uint64_t**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
            reinterpret_cast<void(*)(void*, void*, float)>(vtable2[9])(
                reinterpret_cast<uint8_t*>(obj) + 0x58,
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(mgr2) + 0x410),
                real_bf800000);
        }
    }
    return 1;
}
}   // namespace ns_lambda_e0e04721_operator_call

// @f4 0x140202f30
namespace ns_lambda_e0e04721_helper_func_cdecl {
// src: RTTI (class name)
class ActorValueOwner
{
public:
    virtual void Unknown00();
    virtual float GetValue(void* actorValue);                 // 0x08
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void ModValue(void* actorValue, float value);     // 0x48
};

struct Actor
{
    char pad00[0x58];
    ActorValueOwner owner;      // 0x58
};

struct ActorValues
{
    char pad00[0x408];
    void* first;                // 0x408
    void* second;               // 0x410
};

extern float real_bf800000;

Actor* TESForm_GetFormByNumericID(uint32_t handle);
ActorValues* BSTSingletonImplicit_ActorValue_QInstance();

int lambda_e0e04721_helper_func_cdecl(uint32_t* handle)
{
    Actor* actor = TESForm_GetFormByNumericID(*handle);
    if (actor)
    {
        void* first = BSTSingletonImplicit_ActorValue_QInstance()->first;
        if ((int)actor->owner.GetValue(first) != 0)
        {
            void* second = BSTSingletonImplicit_ActorValue_QInstance()->second;
            actor->owner.ModValue(second, real_bf800000);
        }
    }
    return true;
}
}   // namespace ns_lambda_e0e04721_helper_func_cdecl

// @f4 0x140202fc0
namespace ns_lambda_8ecb0e8b_operator_call {
struct SettingKey;

struct SettingCatalog
{
    enum Index
    {
        PrimaryValue = 0x68,
        SecondaryValue = 0x6a
    };

    SettingKey* keys[0x6b];
};

struct SettingReader
{
    virtual ~SettingReader();
    virtual bool HasSetting(const SettingKey* key) const;
    virtual void ClearSetting(const SettingKey* key);
    virtual float ReadSetting(const SettingKey* key) const;
};

struct SettingProvider
{
    std::aligned_storage<0x58, 8>::type providerState;
    SettingReader reader;
};

struct Totals
{
    std::aligned_storage<0x68, 8>::type aggregateState;
    float primaryTotal;
    float secondaryTotal;
};

struct TotalsVisitor
{
    Totals* totals;
    uint32_t lambda_8ecb0e8b_operator_call(const uint32_t& providerId);
};

SettingProvider* TESForm_GetFormByNumericID(uint32_t providerId);
bool PowerUtils_ItemInterruptsPower(SettingProvider* provider);
SettingCatalog* BSTSingletonImplicit_ActorValue_QInstance();
bool PowerUtils_ItemCanBePowered(SettingProvider* provider);

uint32_t TotalsVisitor::lambda_8ecb0e8b_operator_call(const uint32_t& providerId)
{
    SettingProvider* provider = TESForm_GetFormByNumericID(providerId);
    if (provider && !PowerUtils_ItemInterruptsPower(provider))
    {
        const SettingKey* primary = BSTSingletonImplicit_ActorValue_QInstance()->keys[SettingCatalog::PrimaryValue];
        totals->primaryTotal += provider->reader.ReadSetting(primary);

        if (PowerUtils_ItemCanBePowered(provider))
        {
            const SettingKey* secondary = BSTSingletonImplicit_ActorValue_QInstance()->keys[SettingCatalog::SecondaryValue];
            totals->secondaryTotal += provider->reader.ReadSetting(secondary);
        }
    }
    return 1;
}
}   // namespace ns_lambda_8ecb0e8b_operator_call

// @f4 0x140203090
namespace ns_lambda_582241a6_operator_call {
class DispatchInterface_28 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t lambda_582241a6_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = static_cast<uint32_t>(arg2);
    localState1.value2 = arg3;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    if (!(value4 != 0)) {
        std::_Xbad_function_call();
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_28*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace ns_lambda_582241a6_operator_call

// @f4 0x1402030e0
namespace ns_lambda_a3113fde_operator_call {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace PowerUtils {
struct GridConnection;
struct GridAdjacencyMapNode;
}

struct GridConnectionCallback;

struct GridConnectionCallbackVTable {
    GridConnectionCallback* (*copy)(const GridConnectionCallback*, void*);
    GridConnectionCallback* (*move)(GridConnectionCallback*, void*);
    BSContainer::ForEachResult (*invoke)(GridConnectionCallback*, const PowerUtils::GridConnection&);
    const std::type_info& (*targetType)(const GridConnectionCallback*);
    void (*destroy)(GridConnectionCallback*, bool);
};

struct GridConnectionCapture {
    PowerUtils::GridAdjacencyMapNode& node;
    void* context;

    GridConnectionCapture(PowerUtils::GridAdjacencyMapNode& node, void* context) : node(node), context(context) {}
};

struct GridConnectionCallback {
    const GridConnectionCallbackVTable* operations;
    GridConnectionCapture capture;

    GridConnectionCallback(const GridConnectionCallbackVTable& table, const GridConnectionCapture& capture)
        : operations(&table), capture(capture.node, capture.context)
    {
    }
};

struct GridCallbackStorage {
    std::aligned_storage<sizeof(GridConnectionCallback), __alignof(GridConnectionCallback)>::type buffer;
    GridConnectionCallback* callback;
};

struct GridSetConstVisitor {
    const GridCallbackStorage& callback;
};

struct GridSetShimFunctor {
    const GridSetConstVisitor& visitor;
};

class GridScatterTable {
public:
    void ForEachImpl(const GridSetShimFunctor& visitor) const;
};

namespace PowerUtils {
struct GridConnections {
    uintptr_t header;
    GridScatterTable table;
};

struct GridAdjacencyMapNode {
    uintptr_t key;
    GridConnections* connections;
};
}

extern char MemoryManager_Instance_cbuffer; // src: PC_PDB_2019 cbuffer
extern unsigned MemoryManager_Instance_uiinitFence; // src: PC_PDB_2019 uiinitFence
extern const GridConnectionCallbackVTable std_Func_impl_vftable_9;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        return *reinterpret_cast<MemoryManager*>(&MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned alignment, bool aligned);

protected:
    static void UpdateInitState(char* buffer, unsigned* fence);
};

struct GridAdjacencyVisitor {
    void* context;

    BSContainer::ForEachResult lambda_a3113fde_operator_call(PowerUtils::GridAdjacencyMapNode& arNode) const;
};

// src: PC_PDB_2019 0x1402030e0
BSContainer::ForEachResult GridAdjacencyVisitor::lambda_a3113fde_operator_call(PowerUtils::GridAdjacencyMapNode& arNode) const
{
    GridConnectionCapture capture(arNode, context);
    void* memory = MemoryManager::GetSingleton().Allocate(32, 0, false);
    if (!memory)
        std::_Xbad_alloc();

    GridConnectionCallback* callback =
        new (memory) GridConnectionCallback(std_Func_impl_vftable_9, capture);
    GridCallbackStorage storage;
    PowerUtils::GridConnections* connections = arNode.connections;
    storage.callback = callback;
    if (connections) {
        GridSetConstVisitor visitor = {storage};
        GridSetShimFunctor shim = {visitor};
        connections->table.ForEachImpl(shim);
    }

    if (storage.callback)
        storage.callback->operations->destroy(storage.callback, storage.callback != static_cast<void*>(&storage.buffer));

    return BSContainer::kContinue;
}
}   // namespace ns_lambda_a3113fde_operator_call

// @f4 0x1402031f0
namespace ns_lambda_a291ff69_operator_call {
struct Form;
struct Target;
struct Source;

Form* TESForm_GetFormByNumericID(uint32_t formID);
bool PowerUtils_PowerGrid_CollectNodesExcludingEdge(Target* target, Form* form, Source* source, Form* previous, Form* current, bool flag);

// Visitor state: compares each looked-up form against the current one and records the result.
struct FormVisitor
{
    Form** first;     // 0x00
    Form** second;    // 0x08
    Form** current;   // 0x10
    bool* result;     // 0x18
    Target* target;   // 0x20
    Source* source;   // 0x28
    bool* flag;       // 0x30

    bool lambda_a291ff69_operator_call(const uint32_t* formID);
};

// Looks up the form and evaluates it unless nothing changed; keeps visiting while the result is false.
bool FormVisitor::lambda_a291ff69_operator_call(const uint32_t* formID)
{
    Form* form = TESForm_GetFormByNumericID(*formID);
    if (*first != *second || form != *current)
        *result = PowerUtils_PowerGrid_CollectNodesExcludingEdge(target, form, source, *second, *current, *flag);
    return !*result;
}
}   // namespace ns_lambda_a291ff69_operator_call

// @f4 0x140203280
namespace ns_lambda_191f9eff_operator_call {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_10[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void BSTScatterTableBase_ForEachImpl_Workshop(void*, void*);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

enum ForEachResult { Stop = 0, Continue = 1, SkipChildren = 2 };

struct GridAdjacencyMapNode
{
    uint32_t uiFormID;
    uint8_t pad4[0x4];
    void* pConnectionSet;
};

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

struct Capture
{
    uint8_t* pFlag;
    void* state;
    void* arNode;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

struct GridSetShimFunctor
{
    FuncClass** ppfn;
};

struct CheckConsistencyLambda
{
    uint8_t* m0;
    uint64_t m8;

    ForEachResult lambda_191f9eff_operator_call(GridAdjacencyMapNode& arNode) const;
};

ForEachResult CheckConsistencyLambda::lambda_191f9eff_operator_call(GridAdjacencyMapNode& arNode) const
{
    Capture capture;
    capture.pFlag = m0;
    capture.state = (uint8_t*)this + 8;
    capture.arNode = &arNode;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if ((&impl)[0] == nullptr)
        std::_Xbad_alloc();

    ((void**)impl)[0] = (void*)&std_Func_impl_vftable_10;
    (&impl->capture.pFlag)[0] = capture.pFlag;
    (&impl->capture.state)[0] = capture.state;
    (&impl->capture.arNode)[0] = capture.arNode;

    FuncClass fn;
    void* connectionSet = arNode.pConnectionSet;
    fn.impl = (FuncVt*)impl;
    if (connectionSet != nullptr)
    {
        FuncClass* pfn = &fn;
        GridSetShimFunctor shim;
        shim.ppfn = &pfn;
        BSTScatterTableBase_ForEachImpl_Workshop((uint8_t*)connectionSet + 8, &shim);
    }

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return *m0 ? Continue : Stop;
}
}   // namespace ns_lambda_191f9eff_operator_call

// @f4 0x140203380
namespace ns_lambda_99b9e662_operator_call {
// src: PC_PDB_2019 0x140203380 (parameter type arGridConnection)
struct arGridConnection {
    uint32_t first;   // src: reasoned
    uint32_t second;  // src: reasoned
};

// src: reasoned
struct ConnectionGraph;

void PowerUtils_PowerGrid_AddEdgeToNode(ConnectionGraph* graph, uint32_t from, uint32_t to, uint32_t data);

// Captures of the Workshop.cpp lambda (by reference). src: reasoned
struct Lambda {
    uint32_t* node;                          // src: reasoned
    ConnectionGraph** graph;       // src: reasoned

    uint32_t lambda_99b9e662_operator_call(const arGridConnection& connection) const;
};

// src: PC_PDB_2019 0x140203380 (<lambda>::operator())
uint32_t Lambda::lambda_99b9e662_operator_call(const arGridConnection& connection) const {
    uint32_t self = *node;
    uint32_t other = connection.first;
    uint32_t data = connection.second;
    ConnectionGraph* target = *graph;
    if (self != other) {
        PowerUtils_PowerGrid_AddEdgeToNode(target, self, other, data);
        PowerUtils_PowerGrid_AddEdgeToNode(target, other, self, data);
    }
    return 1;
}
}   // namespace ns_lambda_99b9e662_operator_call

// @f4 0x1402034a0
namespace ns_lambda_8ba356db_operator_call {
struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xd4];
    void* extraData;
};

struct RefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long refs;
};

struct Handle
{
    int value;
};

class GridSaveArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct LinkVisitor
{
    Handle* firstEndpoint;
    volatile int* firstType;
    Handle* secondEndpoint;
    volatile int* secondType;
};

struct Scratch
{
    volatile int linkType1;
    volatile int linkType2;
    Handle currentHandle;
    Object* spconnector;
    Object* spinputItem;
    Object* __restrict itemArgument;
    LinkVisitor visitor;
};

struct VisitPowerLink
{
    Object** input;
    GridSaveArray** output;

    int lambda_8ba356db_operator_call(void* connector, int linkType) const;
};

extern float real_bf800000;
extern int BSUntypedPointerHandle_21_5_hNull;

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* BSTArray_Add_Workshop_2(void*, void*, float, int);
void* ExtraDataList_ForEachPowerLink_lambda_f072903c(void*, void*);
unsigned char TESObjectREFR_IsSpline(void*) throw();
Handle* TESObjectREFR_GetHandle(void*, void*);

int VisitPowerLink::lambda_8ba356db_operator_call(void* connector, int linkType) const
{
    Scratch scratch;
    Handle hendpoint2;
    Handle hendpoint1;

    if (linkType == 1)
    {
        scratch.spconnector = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(connector, &scratch.spconnector);
        Object* object = scratch.spconnector;
        if (object != 0)
        {
            unsigned char spline = TESObjectREFR_IsSpline(object);
            Object* releaseConnector = object;
            if (spline != 0)
            {
                int emptyHandle = BSUntypedPointerHandle_21_5_hNull;
                scratch.linkType1 = 0;
                scratch.linkType2 = 0;
                hendpoint2.value = emptyHandle;
                hendpoint1.value = emptyHandle;
                void* extraData = object->extraData;
                scratch.visitor.firstEndpoint = &hendpoint1;
                scratch.visitor.firstType = &scratch.linkType1;
                scratch.visitor.secondEndpoint = &hendpoint2;
                scratch.visitor.secondType = &scratch.linkType2;
                ExtraDataList_ForEachPowerLink_lambda_f072903c(extraData, &scratch.visitor);

                Handle* current = TESObjectREFR_GetHandle(*input, &scratch.currentHandle);
                Handle* first = &hendpoint1;
                Handle* second = &hendpoint2;
                int value = current->value;
                Handle* endpoint = hendpoint1.value == value ? second : first;
                (&scratch.spinputItem)[0] = 0;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(endpoint, &scratch.spinputItem);

                Object* original = object;
                if (scratch.spinputItem != 0)
                {
                    _InterlockedIncrement(&scratch.spinputItem->refs);
                    GridSaveArray** __restrict array = (&output)[0];
                    Object* item = scratch.spinputItem;
                    float weight = real_bf800000;
                    GridSaveArray* saveArray = *array;
                    (&scratch.itemArgument)[0] = item;
                    BSTArray_Add_Workshop_2(saveArray, &scratch.itemArgument, weight, 0);

                    RefObject* ref = (RefObject*)&item->handleRef;
                    long remaining = _InterlockedDecrement(&ref->refs);
                    if ((remaining & 0x3ff) == 0)
                        ref->DeleteThis();

                    original = scratch.spconnector;
                }
                releaseConnector = original;
            }

            RefObject* ref = (RefObject*)&releaseConnector->handleRef;
            long remaining = _InterlockedDecrement(&ref->refs);
            if ((remaining & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace ns_lambda_8ba356db_operator_call

// @f4 0x140203630
namespace ns_lambda_0fbe6c20_operator_call {
// addr: 0x140203630
// src: PC_PDB_2019 0x140203630
// src: public symbol name, PC_PDB_2019 0x140203630

namespace PowerUtils {

struct GridSaveLoadData {
    unsigned int first;
    unsigned int second;
    unsigned int third;
};

struct GridConnection {
    unsigned int first;
    unsigned int second;
};

} // namespace PowerUtils

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct BSTObjectArenaScrapAlloc {};

template <class T, class Alloc, int N>
class BSTObjectArena {
public:
    struct Page {
        T entries[N];
        Page* next;
    };

    struct iterator {
        T* item;
        Page* page;

        iterator(T* i, Page* p) : item(i), page(p) {}
        iterator(const iterator& rhs) : item(rhs.item), page(rhs.page) {}
        T& operator*() const { return *item; }
        bool operator!=(const iterator& rhs) const { return item != rhs.item; }
        iterator& operator++()
        {
            ++item;
            if (item >= page->entries + N) {
                page = page->next;
                if (page) {
                    item = page->entries;
                }
            }
            return *this;
        }
    };

    iterator begin()
    {
        return head == tail ? end() : iterator(firstPage ? head : 0, firstPage);
    }

    iterator end()
    {
        return iterator(Normalize(tail), 0);
    }

    T* Normalize(T* p)
    {
        if (lastPage && p >= lastPage->entries + N) {
            Page* n = lastPage->next;
            if (n) {
                p = n->entries;
            }
        }
        return p;
    }

    void* allocator;
    Page* firstPage;
    void* unk10;
    Page* lastPage;
    void* unk20;
    T* tail;
    T* head;
};

typedef BSTObjectArena<PowerUtils::GridSaveLoadData, BSTObjectArenaScrapAlloc, 32> GridSaveLoadArena;

// reserve a slot in the arena
void* BSTObjectArena_Reserve_Workshop(GridSaveLoadArena* arena);

struct GridConnectionLambda {
    unsigned int* id;
    GridSaveLoadArena* arena;

    BSContainer::ForEachResult lambda_0fbe6c20_operator_call(const PowerUtils::GridConnection& conn) const;
};

BSContainer::ForEachResult GridConnectionLambda::lambda_0fbe6c20_operator_call(const PowerUtils::GridConnection& conn) const
{
    unsigned int key = *id;
    unsigned int other = conn.first;
    unsigned int extra = conn.second;
    GridSaveLoadArena& arena = *this->arena;
    int index = 0;
    const GridSaveLoadArena::iterator& first = arena.begin();
    for (GridSaveLoadArena::iterator it = first, e = arena.end(); it != e; ++it) {
        PowerUtils::GridSaveLoadData& d = *it;
        if ((d.first == key && d.second == other) || (d.first == other && d.second == key)) {
            goto found;
        }
        ++index;
    }
    index = -1;
found:
    if (index == -1) {
        PowerUtils::GridSaveLoadData* added = static_cast<PowerUtils::GridSaveLoadData*>(BSTObjectArena_Reserve_Workshop(&arena));
        if (added) {
            added->first = key;
            added->second = other;
            added->third = extra;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_0fbe6c20_operator_call

// @f4 0x140203760
namespace ns_lambda_929d9fe2_operator_call {
// PowerUtils::GridConnection  // src: PDB 1.10.155
struct GridConnection {
    uint32_t uiConnection;   // +0x00 - the powered object
    uint32_t uiConnector;    // +0x04 - how the object is connected
};

// BSTScatterTableEntry<GridConnection, GridConnection, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct GridConnectionEntry {
    uint32_t uiConnection;              // +0x00
    uint32_t uiConnector;               // +0x04
    GridConnectionEntry* pNext;         // +0x08
};

// BSTScatterTableEntry<unsigned int, BSTSet<GridConnection> *, BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct GridConnectionMapEntry;

// BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>  // src: PDB 1.10.155
struct GridConnectionSet {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionEntry* pTerminator;   // +0x18
    uint8_t pad20[8];
    GridConnectionEntry* pTable;        // +0x28
};

struct GridConnectionMapEntry {
    uint32_t Key;                       // +0x00
    uint32_t pad04;
    GridConnectionSet* Value;           // +0x08
    GridConnectionMapEntry* pNext;      // +0x10
};

// BSTHashMap<unsigned int, BSTSet<GridConnection> *, BSTDefaultScatterTable>  // src: PDB 1.10.155
struct GridAdjacencyMap {
    uint8_t pad00[0xc];
    uint32_t uiSize;                    // +0x0c
    uint32_t uiFree;                    // +0x10
    uint32_t uiLastFree;                // +0x14
    GridConnectionMapEntry* pTerminator;// +0x18
    uint8_t pad20[8];
    GridConnectionMapEntry* pTable;     // +0x28
};

// PowerUtils::PowerGrid, of which only the adjacency map is read here.  // src: PDB 1.10.155
struct PowerGrid {
    GridAdjacencyMap AdjacencyMap;      // +0x00
};

// Return type of the container functor this lambda is: BSContainer::ForEachResult,
// a four-byte enum.  // src: PDB 1.10.155
typedef unsigned int ForEachResult;

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* apCRC, uint32_t auiValue, uint32_t auiInitialCRC);
unsigned int* BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* apCRC, unsigned __int64 auiValue, uint32_t auiInitialCRC);

// Chain walk of the adjacency map: the set connected to one powered object.
struct GridAdjacencyMapLookup {
    static bool Find(GridAdjacencyMap* apMap, uint32_t auiHash, const uint32_t& aruiKey,
                     GridConnectionMapEntry*& apOut)
    {
        GridConnectionMapEntry* result = 0;
        GridConnectionMapEntry* entries = apMap->pTable;
        if (entries) {
            GridConnectionMapEntry* entry = &entries[auiHash & (apMap->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->Key == aruiKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != apMap->pTerminator);
            }
        }
        apOut = result;
        return result != 0;
    }
};

// Chain walk of one adjacency set: is this connection listed for the object?
struct GridConnectionSetLookup {
    static unsigned int Contains(GridConnectionSet* apSet, uint32_t auiHash, const GridConnection& arConnection)
    {
        GridConnectionEntry* entries = apSet->pTable;
        if (entries) {
            GridConnectionEntry* entry = &entries[auiHash & (apSet->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->uiConnection == arConnection.uiConnection
                        && entry->uiConnector == arConnection.uiConnector)
                        return 1;
                    entry = entry->pNext;
                } while (entry && entry != apSet->pTerminator);
            }
        }
        return 0;
    }
};

// Closure of the inner lambda of PowerUtils::PowerGrid::CheckConsistency.
struct GridConnectionChecker {
    unsigned char* pFound;              // +0x00
    PowerGrid** ppGrid;                 // +0x08
    uint32_t* pGridID;                  // +0x10

    // src: PC_PDB_2019 0x140203760
    ForEachResult lambda_929d9fe2_operator_call(const GridConnection* apConnection);
};

// Reports whether the powered object of this grid is joined to the one the connection
// names, and leaves the answer in the captured flag.
ForEachResult GridConnectionChecker::lambda_929d9fe2_operator_call(const GridConnection* apConnection)
{
    PowerGrid* pGrid = *this->ppGrid;
    uint32_t uiConnHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&uiConnHash, apConnection->uiConnection, 0);

    GridConnectionMapEntry* pMapEntry = NULL;
    bool hasEntry = GridAdjacencyMapLookup::Find(&pGrid->AdjacencyMap, uiConnHash,
                                                 apConnection->uiConnection, pMapEntry);
    unsigned int connected;
    GridConnectionSet* pSet;
    if ((hasEntry & hasEntry) != 0 && (pSet = pMapEntry->Value) != 0) {
        GridConnection connection;
        connection.uiConnection = *this->pGridID;
        connection.uiConnector = apConnection->uiConnector;
        uint32_t uiPairHash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&uiPairHash, *reinterpret_cast<unsigned __int64*>(&connection), 0);
        connected = GridConnectionSetLookup::Contains(pSet, uiPairHash, connection);
    }
    else {
        connected = 0;
    }

    *this->pFound = (unsigned char)connected;
    return *this->pFound != 0;
}
}   // namespace ns_lambda_929d9fe2_operator_call

// @f4 0x140203b40
namespace ns_lambda_da5f5823_operator_call {
struct Node {
    uint64_t keys[6];
    Node* children[1];
};

struct Root {
    uint8_t pad0[0x10];
    Node* head;
};

extern "C" void PowerUtils_UpdateReferencePower(uint64_t key, uint8_t flag);

struct Tree {
    Root* root;
    uint64_t* last;
    uint32_t Visit(uint64_t key);
};

uint32_t Tree::Visit(uint64_t key)
{
    if (key) {
        Node* node = *(Node**)((uint8_t*)root + 0x10);
        while (node) {
            uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi) {
                uint32_t mid = (hi + lo) >> 1;
                if (!(key > ((uint64_t*)node)[mid])) {
                    hi = mid;
                } else {
                    lo = mid + 1;
                }
            }
            if (hi < count) {
                if (((uint64_t*)node)[hi] == key) {
                    return 1;
                }
            }
            node = *(Node**)((uint8_t*)node + (uint64_t)hi * 8 + 0x30);
        }
        if (key != *last) {
            PowerUtils_UpdateReferencePower(key, 1);
        }
    }
    return 1;
}
}   // namespace ns_lambda_da5f5823_operator_call

// @f4 0x140203bf0
namespace ns_lambda_7d192be0_operator_call {
struct Resource;

struct ResourceTreeNode
{
    Resource* keys[6];
    ResourceTreeNode* children[7];
    uint32_t count;
};

struct ResourceTree
{
    ResourceTreeNode* firstLeaf;
    ResourceTreeNode* lastLeaf;
    ResourceTreeNode* root;

    bool Contains(Resource* key) const
    {
        for (const ResourceTreeNode* node = root; node;)
        {
            const uint32_t count = node->count;
            uint32_t first = 0;
            uint32_t last = count;

            while (first < last)
            {
                const uint32_t middle = (first + last) / 2;
                if (key <= node->keys[middle])
                    last = middle;
                else
                    first = middle + 1;
            }

            if (last < count && node->keys[last] == key)
                return true;
            node = node->children[last];
        }
        return false;
    }
};

struct ResourceSlot
{
    Resource* resource;
};

struct ReleaseVisitor
{
    ResourceTree* retained;
    const ResourceSlot* exempt;
};

void PowerUtils_UpdateReferencePower(Resource* resource, bool deferred);

uint32_t lambda_7d192be0_operator_call(const ReleaseVisitor* visitor, Resource* resource)
{
    if (resource && !visitor->retained->Contains(resource) && resource != visitor->exempt->resource)
        PowerUtils_UpdateReferencePower(resource, false);
    return 1;
}
}   // namespace ns_lambda_7d192be0_operator_call

// @f4 0x140203c80
namespace ns_PowerUtils_ConnectToRadiator {
struct TESForm;
struct BGSKeyword;
struct BGSLocation;
struct BGSLocationRefType;
struct TESObjectREFR;
struct ActorValue;
struct ExtraDataList;

namespace Workshop
{
    struct ExtraData;
}

namespace PowerUtils
{
    void ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra);
}

struct ActorValue
{
    uint8_t pad0[0x348];
    uint64_t m348;
};

struct TESObjectREFR
{
    uint8_t pad0[0x58];
    void* m58;
    uint8_t pad60[0xa0];
    ExtraDataList* m100;
};

struct ExtraDataList
{
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword, bool abIncludeDisabled) const;
};

extern "C" ActorValue* BSTSingletonImplicit_ActorValue_QInstance(void);
extern "C" bool Workshop_IsWorkshopItem(const TESObjectREFR& arRef);
extern "C" bool Workshop_IsPowered(TESObjectREFR& arRef);
extern "C" void Workshop_ExtraData_AddConnection(Workshop::ExtraData& arExtra, TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, BGSLocationRefType* apRefType);
extern "C" bool PowerUtils_ItemIsPowerReceiver(const TESObjectREFR& arRef);
extern "C" void BGSLocation_AddNewSpecialRef(BGSLocation* apLocation, TESObjectREFR* apRef, BGSLocationRefType* apRefType);
extern "C" BGSLocation* TESObjectREFR_GetCurrentLocation(const TESObjectREFR& arRef);
extern "C" BGSLocationRefType* TESObjectREFR_GetBaseLocationRefType(const TESObjectREFR& arRef);
extern "C" void TESObjectREFR_SetLinkedRef(TESObjectREFR& arRef, TESObjectREFR* apLinkedRef, BGSKeyword* apKeyword);
extern "C" TESObjectREFR* ExtraDataList_GetLinkedRef(const ExtraDataList* apList, BGSKeyword* apKeyword, bool abIncludeDisabled);

extern BGSKeyword* Workshop_WorkshopItemKeyword_pForm;

// src: PC_PDB_2019 0x140203c80
void PowerUtils::ConnectToRadiator(TESObjectREFR& arPowerRadiator, TESObjectREFR& arReceiver, Workshop::ExtraData& arExtra)
{
    ActorValue* value = BSTSingletonImplicit_ActorValue_QInstance();
    float power = ((float(__cdecl**)(void*, uint64_t))arPowerRadiator.m58)[3](&arPowerRadiator.m58, value->m348);
    if (power > 0.0f && PowerUtils_ItemIsPowerReceiver(arReceiver) && !Workshop_IsPowered(arReceiver))
    {
        if (!Workshop_IsWorkshopItem(arReceiver))
        {
            TESObjectREFR* linked = ExtraDataList_GetLinkedRef(arPowerRadiator.m100, Workshop_WorkshopItemKeyword_pForm, true);
            if (linked != 0)
            {
                TESObjectREFR_SetLinkedRef(arReceiver, linked, Workshop_WorkshopItemKeyword_pForm);
                BGSLocationRefType* refType = TESObjectREFR_GetBaseLocationRefType(arReceiver);
                if (refType != 0)
                {
                    BGSLocation* location = TESObjectREFR_GetCurrentLocation(*linked);
                    BGSLocation_AddNewSpecialRef(location, &arReceiver, refType);
                }
            }
            else
            {
                TESObjectREFR_SetLinkedRef(arReceiver, 0, Workshop_WorkshopItemKeyword_pForm);
            }
        }
        Workshop_ExtraData_AddConnection(arExtra, arPowerRadiator, arReceiver, 0);
    }
}
}   // namespace ns_PowerUtils_ConnectToRadiator

// @f4 0x140203db0
namespace ns_lambda_9c9d2e4e_operator_call {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void PowerUtils_ConnectToRadiator(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int lambda_9c9d2e4e_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	PowerUtils_ConnectToRadiator(apThis->u0, auiArg1, apThis->u8);
	return 1;
}
}   // namespace ns_lambda_9c9d2e4e_operator_call

// @f4 0x140203df0
namespace ns_lambda_9fa51917_operator_call {
struct TESForm
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
};

struct FormCount
{
    uint32_t formId;
    uint32_t count;
};

struct FormCounts
{
    const void* vtable;
    FormCount* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

};

struct FormCollection;

struct MissingFormVisitor
{
    FormCounts* tracked;
    FormCollection* destination;

    uint32_t lambda_9fa51917_operator_call(TESForm* form);
};

void BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(FormCollection* collection, TESForm** key, TESForm** value);

uint32_t MissingFormVisitor::lambda_9fa51917_operator_call(TESForm* form)
{
    if (form)
    {
        FormCounts* counts = tracked;
        const uint32_t formId = form->formId;
        const uint32_t count = counts->size;
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t found = notFound;
        for (uint32_t index = 0; index < count && found == notFound; ++index)
        {
            const FormCount& entry = counts->entries[index];
            if (entry.formId == formId && entry.count == 0)
            {
                found = index;
            }
        }
        if (found == notFound)
        {
            BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(destination, &form, &form);
        }
    }
    return 1;
}
}   // namespace ns_lambda_9fa51917_operator_call

// @f4 0x140203e90
namespace ns_lambda_06d9d0e3_operator_call {
uint64_t Workshop_ExtraData_RemoveConnection(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t lambda_06d9d0e3_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (arg2 == 0) {
        return 1;
    }
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    Workshop_ExtraData_RemoveConnection(value2, value1, arg2, 0, 1);
    return 1;
}
}   // namespace ns_lambda_06d9d0e3_operator_call

// @f4 0x140203ec0
namespace ns_SoundUtils_PlaySound {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct StackObj40
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

void* BSSoundHandle_Play(void*);
void* BSSoundHandle_SetPosition(void*, void*);
void* BSAudioManager_QInstance(Object*, void*);
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void SoundUtils_PlaySound(Object* apArg1, void* apArg2)
{
    StackObj40 tmp;
    if (apArg1 != 0)
    {
        tmp.m0 = 0xffffffff;
        tmp.m4 = 0x0; (&tmp.m4_hi)[0] = 0x0;
        BSAudioManager_GetSoundHandle((BSAudioManager_QInstance(apArg1, apArg2)), &tmp, &apArg1->m20, 0.0f, 0x10, 0);
        BSSoundHandle_SetPosition(&tmp, apArg2);
        BSSoundHandle_Play(&tmp);
    }
}
}   // namespace ns_SoundUtils_PlaySound

// @f4 0x140203f90
namespace ns_SoundUtils_DisableAcousticSpaceForRef {
class TESForm {
public:
    uint8_t GetFormType() const { return formType; }

    void* vtable;
    uint8_t unk08[0x12];
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

class TESObjectREFR {
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
};

class ExtraDataList;

extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

TESObjectREFR* ExtraDataList_GetLinkedRefChild(ExtraDataList* extraList, BGSKeyword* keyword, uint32_t index);

inline BGSKeyword* AsKeyword(TESForm* form) {
    return (form && form->GetFormType() == 4) ? static_cast<BGSKeyword*>(form) : 0;
}

class LinkedRefHolder {
public:
    void SoundUtils_DisableAcousticSpaceForRef();

    uint8_t unk00[0x100];
    ExtraDataList* extraList;
};

void LinkedRefHolder::SoundUtils_DisableAcousticSpaceForRef() {
    BGSKeyword* keyword = AsKeyword(WorkshopAcousticSpaceKeyword_DO_pForm);
    if (keyword) {
        TESObjectREFR* linked = ExtraDataList_GetLinkedRefChild(extraList, keyword, 0);
        if (linked)
            linked->V176();
    }
}
}   // namespace ns_SoundUtils_DisableAcousticSpaceForRef

// @f4 0x140203fe0
namespace ns_SoundUtils_EnableAcousticSpaceForRef {
class BGSKeyword;

class TESForm
{
public:
    char pad00[0x10];
    uint32_t flags;                 // 0x10
    char pad14[6];
    uint8_t formType;               // 0x1a
    char pad1b[0xc0 - 0x1b];
};

class BGSKeyword : public TESForm {};

extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

class TESObjectREFR;

class ExtraDataList
{
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class TESObjectREFR : public TESForm
{
public:
    NiPoint3& GetObjectCenter(NiPoint3& aOut) const;
    void SetAngleOnReference(const NiPoint3& akAngle);
    void SetLocationOnReference(const NiPoint3& akLocation);
    void Enable(bool abResetInventory);
    bool IsDisabled() const { return (flags >> 11) & 1; }

    NiPoint3 angle;                 // 0xc0
    char padCC[0x100 - 0xcc];
    ExtraDataList* spExtraList;     // 0x100
};

namespace SoundUtils
{
    void EnableAcousticSpaceForRef(TESObjectREFR& arRef);
}

// src: PC_PDB_2019 0x140203fe0
void SoundUtils::EnableAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* keyword = WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->formType == 4 ? (BGSKeyword*)WorkshopAcousticSpaceKeyword_DO_pForm : 0;
    if (keyword)
    {
        TESObjectREFR* linked = arRef.spExtraList->GetLinkedRefChild(keyword, 0);
        if (linked && linked->IsDisabled())
        {
            NiPoint3 center;
            arRef.GetObjectCenter(center);
            linked->SetLocationOnReference(center);
            linked->SetAngleOnReference(arRef.angle);
            linked->Enable(true);
        }
    }
}
}   // namespace ns_SoundUtils_EnableAcousticSpaceForRef

// @f4 0x140204070
namespace ns_SoundUtils_DestroyAcousticSpaceForRef {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}
};

class BGSKeyword : public TESForm {
};

class TESObjectREFR;

class ExtraDataList {
public:
    TESObjectREFR* GetLinkedRefChild(BGSKeyword* apKeyword, TESObjectREFR* apParent);
};

class TESObjectREFR : public TESForm {
public:
    void SetLinkedRef(TESObjectREFR* apTarget, BGSKeyword* apKeyword);
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t uiUnknown20;          // meaning unknown
    uint64_t uiUnknown28;          // meaning unknown
    uint64_t uiUnknown30;          // meaning unknown
    uint64_t uiUnknown38;          // meaning unknown
    uint64_t uiUnknown40;          // meaning unknown
    uint64_t uiUnknown48;          // meaning unknown
    uint64_t uiUnknown50;          // meaning unknown
    uint64_t uiUnknown58;          // meaning unknown
    uint64_t uiUnknown60;          // meaning unknown
    uint64_t uiUnknown68;          // meaning unknown
    uint64_t uiUnknown70;          // meaning unknown
    uint64_t uiUnknown78;          // meaning unknown
    uint64_t uiUnknown80;          // meaning unknown
    uint64_t uiUnknown88;          // meaning unknown
    uint64_t uiUnknown90;          // meaning unknown
    uint64_t uiUnknown98;          // meaning unknown
    uint64_t uiUnknownA0;          // meaning unknown
    uint64_t uiUnknownA8;          // meaning unknown
    uint64_t uiUnknownB0;          // meaning unknown
    void* pParentCell;              // +B8
    uint64_t uiDataC0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataC8;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataD0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataD8;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataE0;             // OBJ_REFR data, meaning unknown
    uint64_t uiDataE8;             // OBJ_REFR data, meaning unknown
    void* pLoadedData;              // +F0
    void* pInventoryList;           // +F8
    ExtraDataList* spExtraList;     // +100
};

namespace DeferredDeleter {
    void Add(const BSPointerHandle<TESObjectREFR>& ahHandle);
}

extern TESForm* WorkshopAcousticSpaceKeyword_DO_pForm;

namespace SoundUtils {

// src: PC_PDB_2019 0x140204070
void DestroyAcousticSpaceForRef(TESObjectREFR& arRef)
{
    BGSKeyword* pKeyword = WorkshopAcousticSpaceKeyword_DO_pForm && WorkshopAcousticSpaceKeyword_DO_pForm->cFormType == 4 ? static_cast<BGSKeyword*>(WorkshopAcousticSpaceKeyword_DO_pForm) : 0;
    if (pKeyword) {
        TESObjectREFR* pChild = arRef.spExtraList->GetLinkedRefChild(pKeyword, 0);
        if (pChild) {
            pChild->SetLinkedRef(0, pKeyword);
            DeferredDeleter::Add(pChild->GetHandle());
        }
    }
}

}
}   // namespace ns_SoundUtils_DestroyAcousticSpaceForRef

// @f4 0x140204390
namespace ns_TerminalUtils_IsTerminalLinkKeyword {
struct TerminalUtils_IsTerminalLinkKeyword_Object {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual const char* GetName();
};

extern const char* sTerminalLinkKeywordPrefix_uValue_str;

// Tests whether the object's name begins with a fixed prefix string (case-insensitive).
bool TerminalUtils_IsTerminalLinkKeyword(TerminalUtils_IsTerminalLinkKeyword_Object* object)
{
    if (object) {
        const char* prefix = sTerminalLinkKeywordPrefix_uValue_str;
        if (_strnicmp(object->GetName(), prefix, strlen(prefix)) == 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TerminalUtils_IsTerminalLinkKeyword

// @f4 0x140204400
namespace ns_TerminalUtils_GetTerminalLinkKeyword {
// addr: 0x140204400
// src: reasoned from PC_PDB_2019 0x140204400
// TerminalUtils::GetTerminalLinkKeyword(TESObjectREFR const& arRefr)

extern const char* sTerminalLinkKeywordPrefix_uValue_str;
extern "C" __declspec(dllimport) int _strnicmp(const char*, const char*, unsigned long long);
extern "C" void BSTArrayBase_ctor(void* base);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSScrapArrayAllocator_Deallocate(void* array);

struct Keyword {
    unsigned char pad[0x20];
};

struct LocalArray {
    void* data;              // +0
    void* capacity;          // +8
    unsigned int pad10;          // +0x10
    unsigned int pad14;
    unsigned int size;           // +0x18
    unsigned char unused[4];
};

struct KeywordOwner {
    void** vtable;
};

struct ObjectRef {
    unsigned char pad00[0x50];
    KeywordOwner keywordSource;  // +0x50
};

void* TerminalUtils_GetTerminalLinkKeyword(ObjectRef& refr)
{
    int zero = 0;
    Keyword* found = nullptr;
    LocalArray keywords;
    keywords.data = nullptr;
    keywords.capacity = nullptr;
    keywords.pad10 = (unsigned int)zero;
    BSTArrayBase_ctor(&keywords.size);

    void** vtable = *(void***)&refr.keywordSource;
    ((void(__fastcall*)(void*, void*, int))vtable[2])(&refr.keywordSource, &keywords, 0);

    Keyword** begin = (Keyword**)keywords.capacity;
    if (keywords.size == 0)
        begin = nullptr;
    Keyword** end = nullptr;
    if (keywords.size != 0)
        end = (Keyword**)keywords.capacity + keywords.size;
    (void)zero;
    for (; begin != end; ++begin) {
        Keyword* keyword = *begin;
        if (keyword == nullptr)
            continue;
        const char* prefix = sTerminalLinkKeywordPrefix_uValue_str;
        unsigned long long length = strlen(prefix);
        const unsigned long long& lengthRef = length;
        void** kvtable = *(void***)keyword;
        const char* name = ((const char*(__fastcall*)(Keyword*))kvtable[0x1d0 / 8])(keyword);
        if (_strnicmp(name, prefix, lengthRef) == 0) {
            found = keyword;
            break;
        }
    }

    if (keywords.capacity != nullptr) {
        BSScrapArrayAllocator_Deallocate(&keywords);
        keywords.size = 0;
    }
    BSTArrayBase_dtor(&keywords.size);
    return found;
}
}   // namespace ns_TerminalUtils_GetTerminalLinkKeyword

// @f4 0x140204520
namespace ns_TerminalUtils_IsTerminalLink {
struct Object;
struct Result0;

struct Object
{
	char pad00[0xe0];
	unsigned __int64 ue0;
};

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* TESForm_GetFormComponent_TESForm_2(unsigned __int64, unsigned int);

unsigned char TerminalUtils_IsTerminalLink(Object* apThis)
{
	Result0* r0 = TESForm_GetFormComponent_TESForm_2(apThis->ue0, 0x52544e43);
	Result0* v0 = r0;
	if (v0)
	{
	if (v0->u8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_TerminalUtils_IsTerminalLink

// @f4 0x140204580
namespace ns_TerminalUtils_LinkToTerminal {
struct BGSKeyword;
struct TESObjectCELL;
struct ActorValueSink;

struct FormHeader
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct SinkStorage
{
    ActorValueSink** entries;
    uint32_t capacity;
};

struct SinkArray
{
    SinkStorage storage;
    uint32_t count;
};

struct ActorValueEventSource
{
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    uint32_t lockOwner;
    uint32_t lockCount;
    bool notifying;
};

struct __declspec(align(16)) Point3A
{
    float x;
    float y;
    float z;
};

struct TESObjectREFR
{
    FormHeader form;
    const void* handleVtable;
    uint32_t packedRefCount;
    const void* activeGraphSinkVtable;
    const void* animationGraphSinkVtable;
    const void* inventorySinkVtable;
    const void* animationManagerVtable;
    const void* keywordVtable;
    const void* actorValueVtable;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    Point3A rotation;
    Point3A position;
    FormHeader* baseObject;
};

BGSKeyword* TerminalUtils_GetTerminalLinkKeyword(TESObjectREFR* reference);
void TESObjectREFR_SetLinkedRef(TESObjectREFR* source, TESObjectREFR* target, BGSKeyword* keyword);

void TerminalUtils_LinkToTerminal(TESObjectREFR* target, TESObjectREFR* source)
{
    BGSKeyword* keyword = TerminalUtils_GetTerminalLinkKeyword(source);
    if (target->baseObject->type == 0x37 && keyword)
    {
        TESObjectREFR_SetLinkedRef(source, target, keyword);
    }
}
}   // namespace ns_TerminalUtils_LinkToTerminal

// @f4 0x1402045d0
namespace ns_TerminalUtils_UnlinkFromTerminal {
void* TerminalUtils_GetTerminalLinkKeyword(void*);
void TESObjectREFR_SetLinkedRef(void*, int, void*);

void TerminalUtils_UnlinkFromTerminal(void* object)
{
    void* result = TerminalUtils_GetTerminalLinkKeyword(object);
    if (result != 0) {
        TESObjectREFR_SetLinkedRef(object, 0, result);
    }
}
}   // namespace ns_TerminalUtils_UnlinkFromTerminal

// @f4 0x140204b30
namespace ns_lambda_f54552cd_operator_call {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct BaseForm
{
    char pad00[0x1A];
    uint8_t formType;
};

struct Reference
{
    char pad000[0x20];
    HandleRefObject handleRef;   // 0x20
    char pad30[0xE0 - 0x30];
    BaseForm* baseForm;          // 0xE0
};

struct Component
{
    uint64_t unk00;
    void* data;
};


struct RefList {};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, Reference** reference);
void* Workshop_ExtraData_GetPowerGrid(void* inner, Reference* reference);
Component* TESForm_GetFormComponent_TESForm_2(void* form, uint32_t type);
void AddUnique_TESObjectREFR_BSScrapArrayAllocator(RefList* list, Reference** reference);

class Visitor
{
public:
    int lambda_f54552cd_operator_call(const uint32_t* handle);

    void** context;
    RefList* listA;
    RefList* listB;
};

int Visitor::lambda_f54552cd_operator_call(const uint32_t* handle)
{
    Reference* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &found);
    Reference* reference = found;
    if (reference)
    {
        if (Workshop_ExtraData_GetPowerGrid(*context, reference))
        {
            if (reference->baseForm->formType == 0x37)
            {
                Reference* r = reference;
                AddUnique_TESObjectREFR_BSScrapArrayAllocator(listA, &r);
            }
            else
            {
                Component* component = TESForm_GetFormComponent_TESForm_2(reference->baseForm, 'RTNC');
                if (component && component->data)
                    {
                        Reference* r = reference;
                        AddUnique_TESObjectREFR_BSScrapArrayAllocator(listB, &r);
                    }
            }
        }
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace ns_lambda_f54552cd_operator_call

// @f4 0x140204d90
namespace ns_Workshop_StartBuildTimer {
extern float Workshop_fWorkshopBuildBaseTimer_uValue_str;
extern float Workshop_fWorkshopBuildResourceTimer_uValue_str;
extern float Workshop_BuildTimer;

uint8_t Workshop_IsResourceObject();

void Workshop_StartBuildTimer()
{
    if (Workshop_IsResourceObject() != 0) {
        Workshop_BuildTimer = Workshop_fWorkshopBuildResourceTimer_uValue_str;
        return;
    }
    Workshop_BuildTimer = Workshop_fWorkshopBuildBaseTimer_uValue_str;
}
}   // namespace ns_Workshop_StartBuildTimer

// @f4 0x140204e80
namespace ns_lambda_09033b36_operator_call {
extern "C" bool IsValidSnapPoint_Workshop(void* self, void* arg);
extern "C" void BSTArray_Add_BipedAnim(void* self, void* arg);

extern "C" int lambda_09033b36_operator_call(void* self, void* arg)
{
    if (IsValidSnapPoint_Workshop(arg, arg)) {
        void* p = *reinterpret_cast<void**>(self);
        BSTArray_Add_BipedAnim(reinterpret_cast<uint8_t*>(p) + 0x38, arg);
    }
    return 1;
}
}   // namespace ns_lambda_09033b36_operator_call

// @f4 0x140204ed0
namespace ns_Workshop_Budget_Count {
struct SettingReader;
struct SettingKey;

struct NumericSettingRequest
{
    float* result;
    const SettingKey* key;
};

void BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(SettingReader* reader, NumericSettingRequest* request);

void Workshop_Budget_Count(SettingReader* reader, uint32_t* result, const SettingKey* key)
{
    float value = 0.0f;
    NumericSettingRequest request = { &value, key };
    BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(reader, &request);
    const float zero = 0.0f;
    float rounded = static_cast<float>(static_cast<int32_t>(value));
    if (!(rounded - value >= zero))
    {
        rounded += 1.0f;
    }
    *result = static_cast<uint32_t>(!(rounded >= zero) ? zero : rounded);
}
}   // namespace ns_Workshop_Budget_Count

// @f4 0x140204f70
namespace ns_lambda_0ea8e36a_operator_call {
// src: reasoned name unknown; kept as the placeholder.

extern float Workshop_Budget_fEffectShaderDrawCountPerGeometry_uValue_str;

// The object whose mode decides the weight.
class Mode {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual int GetMode();
};

struct Holder {
    uint8_t unk00[0x58];
    Mode* pMode;
};

class Item {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void* GetBase();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual int GetValue(int aiKind);

    uint32_t QType() const { return ucType; }

    uint8_t unk008[0x108 - 0x008];
    uint8_t ucFlags;
    uint8_t unk109[0x138 - 0x109];
    Holder* pHolder;
    uint8_t unk140[0x158 - 0x140];
    uint32_t ucType : 8;
    uint32_t unk159 : 24;
    uint8_t unk15c[0x160 - 0x15c];
    int iValue;
};

// Totals of a pass over items: a weighted count and a value sum.
struct Totals140204f70 {
    float* pfWeight;
    int* piValue;

    uint32_t lambda_0ea8e36a_operator_call(Item* apItem);
};

// Adds one item to the totals; disabled items are skipped. Always continues.
uint32_t Totals140204f70::lambda_0ea8e36a_operator_call(Item* apItem)
{
    if (apItem && !(apItem->ucFlags & 1)) {
        if (apItem->pHolder && apItem->pHolder->pMode->GetMode() == 1)
            *pfWeight = Workshop_Budget_fEffectShaderDrawCountPerGeometry_uValue_str + *pfWeight;
        else
            *pfWeight += 1.0f;
        bool bOwnValue = false;
        if (apItem->GetBase()) {
            switch (apItem->ucType) {
            case 5:
            case 6:
            case 10:
                break;
            default:
                bOwnValue = true;
                break;
            }
        }
        if (bOwnValue)
            *piValue += apItem->iValue;
        else
            *piValue += apItem->GetValue(3);
    }
    return 0;
}
}   // namespace ns_lambda_0ea8e36a_operator_call

// @f4 0x140205040
namespace ns_Workshop_Budget_Initialize {
struct SettingKey;

struct SettingKeys
{
    enum Index
    {
        SecondValue = 0x79,
        FirstValue = 0x7a,
        FourthValue = 0x7b,
        ThirdValue = 0x7c
    };

    SettingKey* entries[0x7d];
};

struct SettingReader
{
    virtual bool HasSetting(SettingKey* key);
    virtual float ReadSetting(SettingKey* key);
};

struct SettingOwner
{
    std::aligned_storage<0x58, 8>::type ownerState;
    SettingReader reader;
};

SettingKeys* BSTSingletonImplicit_ActorValue_QInstance();
extern uint32_t Workshop_uWorkshopBudgetDrawCount_uValue_str;
extern uint32_t Workshop_uWorkshopBudgetTriangleCount_uValue_str;
extern uint32_t Workshop_Budget_MaxDraws;
extern uint32_t Workshop_Budget_MaxTriangles;
extern uint32_t Workshop_Budget_DrawCount;
extern uint32_t Workshop_Budget_TriangleCount;

void Workshop_Budget_Initialize(SettingOwner* owner)
{
    SettingKey* firstKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::FirstValue];
    uint32_t first = static_cast<uint32_t>(owner->reader.ReadSetting(firstKey));
    if (first == 0)
        first = Workshop_uWorkshopBudgetDrawCount_uValue_str;
    Workshop_Budget_MaxDraws = first;

    SettingKey* secondKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::SecondValue];
    uint32_t second = static_cast<uint32_t>(owner->reader.ReadSetting(secondKey));
    if (second == 0)
        second = Workshop_uWorkshopBudgetTriangleCount_uValue_str;
    Workshop_Budget_MaxTriangles = second;

    SettingKey* thirdKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::ThirdValue];
    Workshop_Budget_DrawCount = static_cast<uint32_t>(owner->reader.ReadSetting(thirdKey));

    SettingKey* fourthKey = BSTSingletonImplicit_ActorValue_QInstance()->entries[SettingKeys::FourthValue];
    Workshop_Budget_TriangleCount = static_cast<uint32_t>(owner->reader.ReadSetting(fourthKey));
}
}   // namespace ns_Workshop_Budget_Initialize

// @f4 0x140205250
namespace ns_Workshop_Budget_RemoveObject {
class NiAVObject;
class TESObjectREFR;

// src: PC_PDB_2019 (TESForm, reduced: the form type and the virtual slots up to TESObjectREFR::Get3D)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void VirtualSlot001();
    virtual void VirtualSlot002();
    virtual void VirtualSlot003();
    virtual void VirtualSlot004();
    virtual void VirtualSlot005();
    virtual void VirtualSlot006();
    virtual void VirtualSlot007();
    virtual void VirtualSlot008();
    virtual void VirtualSlot009();
    virtual void VirtualSlot010();
    virtual void VirtualSlot011();
    virtual void VirtualSlot012();
    virtual void VirtualSlot013();
    virtual void VirtualSlot014();
    virtual void VirtualSlot015();
    virtual void VirtualSlot016();
    virtual void VirtualSlot017();
    virtual void VirtualSlot018();
    virtual void VirtualSlot019();
    virtual void VirtualSlot020();
    virtual void VirtualSlot021();
    virtual void VirtualSlot022();
    virtual void VirtualSlot023();
    virtual void VirtualSlot024();
    virtual void VirtualSlot025();
    virtual void VirtualSlot026();
    virtual void VirtualSlot027();
    virtual void VirtualSlot028();
    virtual void VirtualSlot029();
    virtual void VirtualSlot030();
    virtual void VirtualSlot031();
    virtual void VirtualSlot032();
    virtual void VirtualSlot033();
    virtual void VirtualSlot034();
    virtual void VirtualSlot035();
    virtual void VirtualSlot036();
    virtual void VirtualSlot037();
    virtual void VirtualSlot038();
    virtual void VirtualSlot039();
    virtual void VirtualSlot040();
    virtual void VirtualSlot041();
    virtual void VirtualSlot042();
    virtual void VirtualSlot043();
    virtual void VirtualSlot044();
    virtual void VirtualSlot045();
    virtual void VirtualSlot046();
    virtual void VirtualSlot047();
    virtual void VirtualSlot048();
    virtual void VirtualSlot049();
    virtual void VirtualSlot050();
    virtual void VirtualSlot051();
    virtual void VirtualSlot052();
    virtual void VirtualSlot053();
    virtual void VirtualSlot054();
    virtual void VirtualSlot055();
    virtual void VirtualSlot056();
    virtual void VirtualSlot057();
    virtual void VirtualSlot058();
    virtual void VirtualSlot059();
    virtual void VirtualSlot060();
    virtual void VirtualSlot061();
    virtual void VirtualSlot062();
    virtual void VirtualSlot063();
    virtual void VirtualSlot064();
    virtual void VirtualSlot065();
    virtual void VirtualSlot066();
    virtual void VirtualSlot067();
    virtual void VirtualSlot068();
    virtual void VirtualSlot069();
    virtual void VirtualSlot070();
    virtual void VirtualSlot071();
    virtual void VirtualSlot072();
    virtual void VirtualSlot073();
    virtual void VirtualSlot074();
    virtual void VirtualSlot075();
    virtual void VirtualSlot076();
    virtual void VirtualSlot077();
    virtual void VirtualSlot078();
    virtual void VirtualSlot079();
    virtual void VirtualSlot080();
    virtual void VirtualSlot081();
    virtual void VirtualSlot082();
    virtual void VirtualSlot083();
    virtual void VirtualSlot084();
    virtual void VirtualSlot085();
    virtual void VirtualSlot086();
    virtual void VirtualSlot087();
    virtual void VirtualSlot088();
    virtual void VirtualSlot089();
    virtual void VirtualSlot090();
    virtual void VirtualSlot091();
    virtual void VirtualSlot092();
    virtual void VirtualSlot093();
    virtual void VirtualSlot094();
    virtual void VirtualSlot095();
    virtual void VirtualSlot096();
    virtual void VirtualSlot097();
    virtual void VirtualSlot098();
    virtual void VirtualSlot099();
    virtual void VirtualSlot100();
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void VirtualSlot103();
    virtual void VirtualSlot104();
    virtual void VirtualSlot105();
    virtual void VirtualSlot106();
    virtual void VirtualSlot107();
    virtual void VirtualSlot108();
    virtual void VirtualSlot109();
    virtual void VirtualSlot110();
    virtual void VirtualSlot111();
    virtual void VirtualSlot112();
    virtual void VirtualSlot113();
    virtual void VirtualSlot114();
    virtual void VirtualSlot115();
    virtual void VirtualSlot116();
    virtual void VirtualSlot117();
    virtual void VirtualSlot118();
    virtual void VirtualSlot119();
    virtual void VirtualSlot120();
    virtual void VirtualSlot121();
    virtual void VirtualSlot122();
    virtual void VirtualSlot123();
    virtual void VirtualSlot124();
    virtual void VirtualSlot125();
    virtual void VirtualSlot126();
    virtual void VirtualSlot127();
    virtual void VirtualSlot128();
    virtual void VirtualSlot129();
    virtual void VirtualSlot130();
    virtual void VirtualSlot131();
    virtual void VirtualSlot132();
    virtual void VirtualSlot133();
    virtual void VirtualSlot134();
    virtual void VirtualSlot135();
    virtual void VirtualSlot136();
    virtual void VirtualSlot137();
    virtual void VirtualSlot138();
    virtual void VirtualSlot139();
    virtual NiAVObject* Get3D() const;            // slot 140

    void* pSourceFiles;                           // 08
    unsigned int iFormFlags;                      // 10
    unsigned int iFormID;                         // 14
    unsigned short sInGameFormFlags;              // 18
    unsigned char cFormType;                      // 1a
};

// src: PC_PDB_2019 (NiRefObject / BSHandleRefObject, reduced)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long uiRefCount;                     // 08
};

// src: PC_PDB_2019 (ActorValueInfo, opaque here)
class ActorValueInfo;

// src: PC_PDB_2019 (ActorValueOwner, reduced)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo) const;
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void SetActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (the event-sink and holder bases of TESObjectREFR, reduced to their vtables)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    class Event;
}

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner
{
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor : public TESObjectREFR
{
public:
    bool IsImmobile() const;
};

enum ENUM_FORM_ID
{
    kACHR = 0x41
};

// src: PC_PDB_2019 (NiPointer<T>, reduced)
template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    struct Adopt
    {
        explicit Adopt(T* apObject) : pObject(apObject) {}
        T* pObject;
    };
    NiPointer(const Adopt& arAdopt) : pObject(arAdopt.pObject) {}
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle / BSPointerHandle / HandleManager)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle hHandle;
};

// src: PC_PDB_2019 (ActorValue singleton, reduced)
class ActorValue
{
public:
    char pad000[0x3d8];
    ActorValueInfo* pWorkshopCurrentDraws;        // 3d8, reasoned
    ActorValueInfo* pWorkshopCurrentTriangles;    // 3e0, reasoned
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace Workshop
{
    bool IsMannequin(const TESObjectREFR* apObject);
}

// The capture block of the geometry counting lambda in RemoveObject.
struct GeometryCounter
{
    float* pTriangles;
    unsigned int* pDraws;
};

int BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(NiAVObject* apAVObject, GeometryCounter& arFunctor);   // BSVisit::TraverseScenegraphGeometries<lambda>

extern unsigned int Workshop_Budget_DrawCount;                // current workshop triangles
extern unsigned int Workshop_Budget_TriangleCount;                // current workshop draws
extern BSPointerHandle<TESObjectREFR> Workshop_hCurrentWorkshop;   // the workshop being edited
extern float real_3f800000;

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer, taking the raw out-pointer it fills.
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle<TESObjectREFR>& arHandle, TESObjectREFR*& arpObject) throw();

// Resolves the workshop handle, handing over the reference GetSmartPointer took.  Reasoned helper.
inline NiPointer<TESObjectREFR>::Adopt GetCurrentWorkshop()
{
    TESObjectREFR* pWorkshop = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, pWorkshop);
    return NiPointer<TESObjectREFR>::Adopt(pWorkshop);
}                       // 1.0f

namespace Workshop
{
namespace Budget
{

// src: PC_PDB_2019 0x140205250
void RemoveObject(TESObjectREFR& arObject) throw()
{
    Actor* pActor = arObject.cFormType == kACHR ? static_cast<Actor*>(&arObject) : 0;
    if (pActor && (!pActor->IsImmobile() || Workshop::IsMannequin(&arObject)))
        return;

    unsigned int draws = 0;
    NiAVObject* p3D = arObject.Get3D();
    float triangles = 0.0f;
    GeometryCounter counter = { &triangles, &draws };
    BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(p3D, counter);

    float fCeil = (float)(int)triangles;
    if (!(fCeil - triangles >= 0.0f))
        fCeil += real_3f800000;
    float fTriangles = 0.0f;
    if (fCeil >= 0.0f)
        fTriangles = fCeil;

    int iTriangles = Workshop_Budget_DrawCount - (unsigned int)fTriangles;
    if (iTriangles < 0)
        iTriangles = 0;
    Workshop_Budget_DrawCount = iTriangles;
    int iDraws = Workshop_Budget_TriangleCount - draws;
    if (iDraws < 0)
        iDraws = 0;
    Workshop_Budget_TriangleCount = iDraws;

    NiPointer<TESObjectREFR> spworkshop(GetCurrentWorkshop());
    if (spworkshop)
    {
        const ActorValueInfo& rDraws = *BSTSingletonImplicit<ActorValue>::QInstance().pWorkshopCurrentDraws;
        spworkshop->SetActorValue(rDraws, (float)Workshop_Budget_TriangleCount);
        const ActorValueInfo& rTriangles = *BSTSingletonImplicit<ActorValue>::QInstance().pWorkshopCurrentTriangles;
        spworkshop->SetActorValue(rTriangles, (float)Workshop_Budget_DrawCount);
    }
}

}
}
}   // namespace ns_Workshop_Budget_RemoveObject

// @f4 0x140205440
namespace ns_Workshop_IsStacked {
struct TESObjectREFR;
struct BGSKeyword;

extern "C" BGSKeyword* WorkshopStackedItemParentObject_pForm;
extern "C" TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* arChild, BGSKeyword* aKeyword);

bool Workshop_IsStacked(TESObjectREFR* arChild)
{
    BGSKeyword* keyword = WorkshopStackedItemParentObject_pForm;
    return (keyword ? 0 != (TESObjectREFR_GetLinkedRef(arChild, keyword)) : false);
}
}   // namespace ns_Workshop_IsStacked

// @f4 0x140205470
namespace ns_Workshop_IsDirectlyStackedOn {
class BGSKeyword;

// src: RTTI
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    bool Workshop_IsDirectlyStackedOn(TESObjectREFR* other);
};

// The keyword the link is looked up under; null until the game data is loaded.
extern BGSKeyword* WorkshopStackedItemParentObject_pForm;

// Whether the reference's linked reference under the keyword is the given one.
bool TESObjectREFR::Workshop_IsDirectlyStackedOn(TESObjectREFR* other)
{
    BGSKeyword* keyword = WorkshopStackedItemParentObject_pForm;
    return keyword ? GetLinkedRef(keyword) == other : false;
}
}   // namespace ns_Workshop_IsDirectlyStackedOn

// @f4 0x1402054b0
namespace ns_Workshop_IsValidMultiSelectItem {
// src: reasoned name - Workshop::IsValidMultiSelectItem
struct Keyword {};
bool Workshop_IsWorkshopItem(const TESObjectREFR& ref);
bool TESObjectREFR_IsSpline(TESObjectREFR* self);
TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* self, Keyword* key);
bool Actor_IsImmobile(Actor* self);
bool Workshop_IsMannequin(const TESObjectREFR* ref);
bool Workshop_WorkshopCanCreateRef(const TESObjectREFR* a, const TESObjectREFR* b);
extern Keyword* WorkshopStackedItemParentObject_pForm;

bool IsValidMultiSelectItem(TESObjectREFR* item)
{
    if (!item) goto fail;
    if (!Workshop_IsWorkshopItem(*item)) goto fail;
    if (TESObjectREFR_IsSpline(item)) goto fail;
    if (WorkshopStackedItemParentObject_pForm && TESObjectREFR_GetLinkedRef(item, WorkshopStackedItemParentObject_pForm)) goto fail;
    Actor* actor = item->cFormType == 0x41 ? (Actor*)item : nullptr;
    if (actor)
    {
        if (!Actor_IsImmobile(actor)) goto fail;
        if (Workshop_IsMannequin(item)) goto fail;
    }
    bool ok = Workshop_WorkshopCanCreateRef(nullptr, item);
    if (ok) return true;
    goto fail;
fail:
    return false;
}
}   // namespace ns_Workshop_IsValidMultiSelectItem

// @f4 0x140205540
namespace ns_Workshop_GetRestrictedBuildRadius {
class Actor;
struct TESForm;
struct TESObjectREFR;

extern unsigned __int64 Workshop_WorkshopUseMinimumBuildRadiusKW_pForm;
extern float Workshop_fWorkshopRestrictedBuildMaxFloraRadius_uValue_str;
extern float Workshop_fWorkshopRestrictedBuildMaxKeywordRadius_uValue_str;
extern float Workshop_fWorkshopRestrictedBuildMaxTurretRadius_uValue_str;

bool Workshop_IsMannequin(TESObjectREFR* apRef);

class Actor
{
public:
    bool IsImmobile() const;
};

struct NiBound
{
    char pad[0xbc];
    float radius;
};

struct REFRVTable
{
    char pad[0x460];
    NiBound* (*Get3D)(TESObjectREFR* apRef);
};

struct KeywordVTable
{
    void (*Unk00)();
    bool (*HasKeyword)(void* apSelf, unsigned __int64 apKeyword, bool abCheckParents);
};

struct KeywordForm
{
    KeywordVTable* vtbl;
};

struct TESForm
{
    char pad[0x1a];
    unsigned char formType;
};

struct TESObjectREFR
{
    REFRVTable* vtbl;
    char pad0[0x12];
    unsigned char formType;
    char pad1[0x35];
    KeywordForm keywords;
    char pad2[0x88];
    TESForm* baseForm;
};

// Workshop::GetRestrictedBuildRadius
// src: PC_PDB_2019 0x140205540
float Workshop_GetRestrictedBuildRadius(TESObjectREFR* apRef)
{
    Actor* pActor;
    if (apRef == nullptr)
        goto clearActor;
    pActor = apRef->formType == 0x41 ? reinterpret_cast<Actor*>(apRef) : nullptr;
    if (pActor == nullptr)
        goto clearActor;
    if (!pActor->IsImmobile() || Workshop_IsMannequin(apRef))
        goto clearActor;
    goto haveActor;

clearActor:
    pActor = nullptr;

haveActor:
    bool bStatic = pActor != nullptr;
    float fLimit;
    if (!bStatic)
    {
        if (!apRef->keywords.vtbl->HasKeyword(&apRef->keywords, Workshop_WorkshopUseMinimumBuildRadiusKW_pForm, bStatic))
        {
            if (apRef->baseForm->formType == 0x29)
                fLimit = Workshop_fWorkshopRestrictedBuildMaxFloraRadius_uValue_str;
            else
                return 0.0f;
        }
        else
            fLimit = Workshop_fWorkshopRestrictedBuildMaxKeywordRadius_uValue_str;
    }
    else
        fLimit = Workshop_fWorkshopRestrictedBuildMaxTurretRadius_uValue_str;

    float radius = apRef->vtbl->Get3D(apRef)->radius;
    if (radius >= fLimit)
        radius = fLimit;
    return radius;
}
}   // namespace ns_Workshop_GetRestrictedBuildRadius

// @f4 0x140206c80
namespace ns_Workshop_GetBuildCount {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    long refCount;
    void Release() throw() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) DeleteThis();
    }
};
class TESForm {
public:
    virtual ~TESForm() throw();
    char record[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
template <class T> class NiPointer {
public:
    T *ptr;
    NiPointer() throw() : ptr(0) {}
    ~NiPointer() throw() { if (ptr) ptr->Release(); }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &, NiPointer<T> &) throw();
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

struct Component { TESForm *form; unsigned count; };
struct ComponentArray {
    Component *entries;
    unsigned capacity, storage, size;
    bool empty() const { return size==0; }
    Component *begin() const { return empty() ? 0 : entries; }
    Component *end() const { return empty() ? 0 : entries+size; }
};
class BGSConstructibleObject {
public:
    char form[0x50];
    ComponentArray *components;
};
struct CountAvailable {
    bool *repair;
    NiPointer<TESObjectREFR> *container;
    bool *enough;
    unsigned *buildCount;
};
extern int lambda_0c7c8bb8_operator_call(CountAvailable*, TESForm*, unsigned) throw();

class PlayerCharacter { public: static bool IsGodMode() throw(); };
namespace Workshop {
bool FreeBuild() throw();
unsigned int GetStoredItemCount(const TESForm &) throw();
class WorkshopMenuNode {
public:
    TESForm *filterKeyword;
    WorkshopMenuNode *parent;
    char children[0x18];
    BGSConstructibleObject *recipe, *sourceFormListRecipe;
    TESForm *form;
};
}
extern Workshop::WorkshopMenuNode Workshop_WireNode;
extern RefHandle Workshop_hSharedWorkshopContainer;

namespace Workshop {
// src: PC_PDB_2019 0x140206c80
unsigned int GetBuildCount(const WorkshopMenuNode &arNode, unsigned int &arStoredCount) {
    if (PlayerCharacter::IsGodMode() || FreeBuild() || &arNode == &Workshop_WireNode)
        return 999;
    unsigned int count = 0;
    arStoredCount = 0;
    NiPointer<TESObjectREFR> spworkshopsharedcont;
    RefManager::GetSmartPointer(RefHandle(Workshop_hSharedWorkshopContainer), spworkshopsharedcont);
    bool repair = false;
    bool enough = true;
    unsigned buildCount = ~0u;
    if (spworkshopsharedcont.ptr) {
        CountAvailable visit = {&repair, &spworkshopsharedcont, &enough, &buildCount};
        if (arNode.recipe->components) {
            ComponentArray &list = *arNode.recipe->components;
            for (Component *it = list.begin(), *end = list.end(); it != end; ++it)
                if (!lambda_0c7c8bb8_operator_call(&visit, it->form, it->count)) break;
            if (enough && buildCount < ~0u) count = buildCount;
        }
    }
    if (arNode.form) {
        arStoredCount = GetStoredItemCount(*arNode.form);
        count += arStoredCount;
    }
    return count;
}
}
}   // namespace ns_Workshop_GetBuildCount

// @f4 0x140206e10
namespace ns_Workshop_CollectLinkedWorkshopContainers {
struct Form
{
    uint8_t pad0[0x1a];
    uint8_t type;
};

struct Object
{
    uint8_t pad0[0x20];
    uint8_t handleRef;
    uint8_t pad21[0x7];
    long refs;
    uint8_t pad2c[0xb4];
    Form* baseForm;
};

struct RefObject
{
    virtual void Destroy();
    virtual void DeleteThis();
    long refs;
};

struct Handle
{
    uint32_t value;
};

struct ReferencePointer
{
    Object* object;
};

class ContainerArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

struct AllocatorFunctor
{
    void* table;
    BSScrapArrayAllocator* allocator;
};

struct AddScratch
{
    ReferencePointer player;
    AllocatorFunctor functor;
};

extern Object* pPlayer_2;
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char Workshop_hCurrentWorkshop[];
extern void* Workshop_WorkshopContainerLinkKeyword_pForm;

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t*, ReferencePointer&);
void* Workshop_AddOtherContainers(void*, void*, int);
void* Workshop_FindLocation();
void* BSTArray_Add_NiPointer_PlayerCharacter_Workshop(void*, void*);
Handle* TESObjectREFR_GetHandle(void*, void*);
Object* TESObjectREFR_GetLinkedRef(void*, void*);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

void Workshop_CollectLinkedWorkshopContainers(ContainerArray& arOutContainersA, bool aSkipPlayer)
{
    ReferencePointer spworkshop;
    ReferencePointer spcont;
    Handle handle;
    AddScratch scratch;

    spcont.object = 0;
    spworkshop.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, &spworkshop);

    Object* container = 0;
    Object* workshop = spworkshop.object;
    if (workshop != 0)
    {
        if (workshop->baseForm->type == 0x1f)
        {
            Handle* resolved = TESObjectREFR_GetHandle(workshop, &handle);
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&resolved->value, spcont);
            container = spcont.object;
        }
        else
        {
            Object* linked = TESObjectREFR_GetLinkedRef(workshop, Workshop_WorkshopContainerLinkKeyword_pForm);
            if (linked == 0)
                goto FindLocation;

            _InterlockedIncrement(&linked->refs);
            workshop = (&spworkshop.object)[0];
            container = linked;
            (&spcont.object)[0] = linked;
        }

        if (container != 0)
        {
            uint32_t capacity = arOutContainersA.capacity;
            scratch.functor.table = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            scratch.functor.allocator = &arOutContainersA;
            uint32_t index = BSTArrayBase_AddUninitialized(
                static_cast<BSTArrayBase*>(&arOutContainersA), &scratch.functor, capacity, 8);
            if (index != static_cast<uint32_t>(-1))
            {
                Object** slot = static_cast<Object**>(arOutContainersA.data) + index;
                if (slot != 0)
                {
                    slot[0] = container;
                    _InterlockedIncrement(&container->refs);
                    container = spcont.object;
                    workshop = (&spworkshop.object)[0];
                    slot[0] = container;
                }
            }
        }
    }

FindLocation:
    void* location = Workshop_FindLocation();
    if (location != 0)
    {
        Workshop_AddOtherContainers(&arOutContainersA, location, aSkipPlayer);
    }
    else if (!aSkipPlayer)
    {
        Object* player = pPlayer_2;
        if (player != 0)
        {
            _InterlockedIncrement(&player->refs);
            container = spcont.object;
            workshop = spworkshop.object;
        }
        scratch.player.object = player;
        BSTArray_Add_NiPointer_PlayerCharacter_Workshop(&arOutContainersA, &scratch.player);
    }

    if (workshop != 0)
    {
        RefObject* ref = (RefObject*)&workshop->handleRef;
        long remaining = _InterlockedDecrement(&ref->refs);
        if ((remaining & 0x3ff) == 0)
            ref->DeleteThis();
        container = spcont.object;
    }

    if (container != 0)
    {
        RefObject* ref = (RefObject*)&container->handleRef;
        long remaining = _InterlockedDecrement(&ref->refs);
        if ((remaining & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_Workshop_CollectLinkedWorkshopContainers

// @f4 0x140206fa0
namespace ns_Workshop_RemoveItemFromWorkshopContainers {
struct TESBoundObject;
struct TESObjectREFR;

struct WorkshopContainersFilter;

struct NiRefObject {
    void** methods;
    volatile long references;

    void AddRef() {
        _InterlockedIncrement(&references);
    }
    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(NiRefObject*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct WorkshopContainer {
    void** methods;
    char pad08[0x18];
    NiRefObject base;

    void AddRef() {
        base.AddRef();
    }
    void Release() {
        base.Release();
    }
    void Visit(void* output, WorkshopContainersFilter& filter) {
        typedef void (*Callback)(WorkshopContainer*, void*, WorkshopContainersFilter*);
        reinterpret_cast<Callback>(methods[0x368 / sizeof(void*)])(
            this, output, &filter);
    }
};

struct WorkshopContainerList {
    void* heap;
    WorkshopContainer** data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
};

struct WorkshopContainersFilter {
    uint32_t flags;
    uint32_t unk04;
    void* heap;
    void* unk10;
    BSTArrayBase base;
    TESBoundObject* object;
    uint32_t count;
    uint32_t unk2c;
    void* unk30;
    void* unk38;
    void* unk40;
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(WorkshopContainersFilter*);
extern void Workshop_CollectLinkedWorkshopContainers(WorkshopContainerList*, bool);
extern void BSScrapArrayAllocator_Deallocate(WorkshopContainerList*);
extern unsigned int TESObjectREFR_GetInventoryObjectCount(const WorkshopContainer*, const TESBoundObject*);

struct Workshop {
    static void RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount);
};

// src: PC_PDB_2019 0x140206fa0
void Workshop::RemoveItemFromWorkshopContainers(TESBoundObject* apObj, unsigned int auiCount)
{
    if (!apObj || auiCount == 0)
        return;

    WorkshopContainerList sharedcontA;
    sharedcontA.heap = 0;
    sharedcontA.data = 0;
    sharedcontA.capacity = 0;
    BSTArrayBase_ctor(&sharedcontA.base);
    Workshop_CollectLinkedWorkshopContainers(&sharedcontA, false);

    WorkshopContainer** first = sharedcontA.data;
    if (sharedcontA.base.size == 0)
        first = 0;
    WorkshopContainer** pCur = first;
    WorkshopContainer**& pIter = pCur;
    WorkshopContainer** last = 0;
    if (sharedcontA.base.size)
        last = sharedcontA.data + sharedcontA.base.size;

    for (; pIter != last; ++pIter) {
        WorkshopContainer* pRefr = *pIter;
        if (pRefr) {
            pRefr->AddRef();
            unsigned int found = TESObjectREFR_GetInventoryObjectCount(pRefr, apObj);
            unsigned int used = auiCount;
            if (found < auiCount)
                used = found;
            if (used) {
                WorkshopContainersFilter remdata;
                uint32_t& flags = remdata.flags;
                flags &= 0x80000000u;
                flags |= 0x80000000u;
                BSTArrayBase_ctor(&remdata.base);
                remdata.object = apObj;
                remdata.count = used;
                remdata.unk2c = 0;
                remdata.unk30 = 0;
                remdata.unk38 = 0;
                remdata.unk40 = 0;
                uint32_t output;
                pRefr->Visit(&output, remdata);
                auiCount -= used;
                if (!(remdata.flags & 0x80000000u) && !remdata.heap) {
                    BSTArrayBase_dtor(&remdata.base);
                } else {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(&remdata);
                    remdata.base.size = 0;
                    BSTArrayBase_dtor(&remdata.base);
                }
            }
        }
        if (!auiCount) {
            if (pRefr)
                pRefr->Release();
            break;
        }
        if (pRefr)
            pRefr->Release();
    }

    if (sharedcontA.data) {
        WorkshopContainer** pItem = sharedcontA.data;
        if (sharedcontA.base.size != 0) {
            size_t uiLeft = sharedcontA.base.size;
            do {
                WorkshopContainer* pRefr = *pItem;
                if (pRefr)
                    pRefr->Release();
                ++pItem;
            } while (--uiLeft != 0);
        }
        BSScrapArrayAllocator_Deallocate(&sharedcontA);
        sharedcontA.base.size = 0;
    }
    BSTArrayBase_dtor(&sharedcontA.base);
}
}   // namespace ns_Workshop_RemoveItemFromWorkshopContainers

// @f4 0x140207a20
namespace ns_Workshop_SetPowerConnectionItem {
extern uint32_t Workshop_hCurrentPowerConnection;

// Stores the value globally.
void Workshop_SetPowerConnectionItem(const uint32_t* value)
{
    Workshop_hCurrentPowerConnection = *value;
}
}   // namespace ns_Workshop_SetPowerConnectionItem

// @f4 0x140207a30
namespace ns_Workshop_DeleteWorkshopItem {
extern void* BSTSingletonSDMBase_pinstanceS_55;
extern void* TaskQueueInterface_pInstance;

struct Tmp
{
    void* value;
};

class TESObjectREFR
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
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
    virtual void FUN_Wants(bool flag);   // 0x140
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
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void FUN_Final();            // 0x580

    char pad08[0x12];
    uint8_t formType;       // 0x1a
};

void DynamicNavmesh_RemoveNavmeshesForObject(void* manager, TESObjectREFR* ref);
void TaskQueueInterface_QueueSet3DNull(void* manager, TESObjectREFR* ref);
bool TESForm_IsCreated(TESObjectREFR* ref);
void SoundUtils_DestroyAcousticSpaceForRef(TESObjectREFR* ref);
void SetReferenceWantsDelete(TESObjectREFR* ref, bool value);
bool TESObjectREFR_GetRefPersists(TESObjectREFR* ref);
void* TESObjectREFR_GetHandle(TESObjectREFR* ref, Tmp* out);
void DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void* value);

void Workshop_DeleteWorkshopItem(TESObjectREFR* ref)
{
    if (ref)
    {
        TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
        if (!actor)
            DynamicNavmesh_RemoveNavmeshesForObject(BSTSingletonSDMBase_pinstanceS_55, ref);
        TaskQueueInterface_QueueSet3DNull(TaskQueueInterface_pInstance, ref);
        if (TESForm_IsCreated(ref))
        {
            SoundUtils_DestroyAcousticSpaceForRef(ref);
            SetReferenceWantsDelete(ref, true);
            actor = ref->formType == 0x41 ? ref : 0;
            if (actor)
                ref->FUN_Wants(true);
            if (TESObjectREFR_GetRefPersists(ref))
            {
                ref->FUN_Final();
            }
            else
            {
                Tmp tmp;
                DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(TESObjectREFR_GetHandle(ref, &tmp));
            }
        }
        else
            ref->FUN_Wants(true);
    }
}
}   // namespace ns_Workshop_DeleteWorkshopItem

// @f4 0x140208c20
namespace ns_Workshop_HighlightAssignedReferences {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Table
{
    char pad00[8];
    char entries[0x18];         // 0x08
    BSReadWriteLock lock;     // 0x20
};

struct Target
{
    char pad00[0x100];
    Table* table;     // 0x100
};

struct Player
{
    char pad00[0xb1c];
    uint32_t state;             // 0xb1c
};

struct Found
{
    char pad00[0x18];
    char member[8];             // 0x18
};

extern Player* pPlayer_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern void* Workshop_WorkshopItemKeyword_pForm;

struct Owner
{
    char pad00[0x100];
    void* reference;            // 0x100

    void Workshop_HighlightAssignedReferences();
};

Target* ExtraDataList_GetLinkedRef(void* reference, void* type, bool flag) throw();
Found* BaseExtraList_GetExtraData(void* entries, uint8_t kind) throw();
void BSTArray_ForEach_lambda_f87b9cb6(void* member, Owner** owner) throw();

void Owner::Workshop_HighlightAssignedReferences()
{
    if (pPlayer_2->state == BSUntypedPointerHandle_21_5_hNull)
    {
        Target* target = ExtraDataList_GetLinkedRef(reference, Workshop_WorkshopItemKeyword_pForm, true);
        if (target)
        {
            Table* t = target->table;
            Found* found;
            {
                BSAutoWriteLock guard(&t->lock);
                found = BaseExtraList_GetExtraData(t->entries, 0x51);
            }
            if (found)
            {
                Owner* self = this;
                BSTArray_ForEach_lambda_f87b9cb6(found->member, &self);
            }
        }
    }
}
}   // namespace ns_Workshop_HighlightAssignedReferences

// @f4 0x140209520
namespace ns_Workshop_ChangeVATSShaderBasedOnNewSelection {
struct SelectionOwner {
    char state[0x60];
    void *target;
};
struct SelectionEntry {
    char state[0x28];
    SelectionOwner *owner;
};
struct WorkshopState {
    char state[0xb1c];
    unsigned contextID;
};
struct WorkshopHighlightController;
extern unsigned short Workshop_uiCurrentRow;
extern void *pSplineEndpointMarker;
extern WorkshopState *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern bool bWorkshopShaderOutlineByDefault_uValue_str, bWorkshopForceGreenDefaultShader_uValue_str;
extern float fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str;
extern float fWorkshopShaderSolidBurstAmount_uValue_str, fWorkshopShaderOutlineBurstAmount_uValue_str, ImageSpaceEffectVatsTarget_fBurstAmount;
extern SelectionEntry *Workshop_GetSelectedWorkshopMenuNode(unsigned short, unsigned *);
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float, float, float);
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor();
extern void VatsEffectControl_Disable(bool);
extern void Workshop_HighlightPowerConnections(WorkshopHighlightController *);

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    ImageSpaceEffectVatsTarget_fBurstAmount = alternate ? fWorkshopShaderOutlineBurstAmount_uValue_str : fWorkshopShaderSolidBurstAmount_uValue_str;
}
static inline void setDefaultColor() {
    if (bWorkshopForceGreenDefaultShader_uValue_str)
        ImageSpaceEffectVatsTarget_SetOverrideColor(.49f, .99f, .42f);
    else
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
}

void Workshop_ChangeVATSShaderBasedOnNewSelection(WorkshopHighlightController *controller) {
    void *target;
    {
        unsigned index = 0;
        SelectionEntry *entry = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, &index);
        target = entry && entry->owner ? entry->owner->target : 0;
    }
    if (target == pSplineEndpointMarker) {
        HighlightMode mode = Wire;
        if (pPlayer_2->contextID != BSUntypedPointerHandle_21_5_hNull)
            mode = Alternate;
        setBurstAmount(bWorkshopShaderOutlineByDefault_uValue_str);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault_uValue_str ? fWorkshopShaderSolidBurstAmount_uValue_str : fWorkshopShaderOutlineBurstAmount_uValue_str;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str - .1f, fWireConnectEffectColorG_uValue_str - .1f, fWireConnectEffectColorB_uValue_str - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        Workshop_HighlightPowerConnections(controller);
    } else {
        VatsEffectControl_Disable(true);
        HighlightMode mode = Default;
        if (pPlayer_2->contextID != BSUntypedPointerHandle_21_5_hNull)
            mode = Alternate;
        setBurstAmount(bWorkshopShaderOutlineByDefault_uValue_str);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault_uValue_str ? fWorkshopShaderSolidBurstAmount_uValue_str : fWorkshopShaderOutlineBurstAmount_uValue_str;
            // Fall through to the default color after reversing the outline setting.
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str - .1f, fWireConnectEffectColorG_uValue_str - .1f, fWireConnectEffectColorB_uValue_str - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
    }
}
}   // namespace ns_Workshop_ChangeVATSShaderBasedOnNewSelection

// @f4 0x14020a3a0
namespace ns_Workshop_StartWorkshop {
// Enters workshop mode at a workbench: resets the workshop state, sets up the workshop input layer, stores the
// workbench handle, makes sure the workbench carries its workshop extra data, then notifies the workshop systems.

// Reference count shared by handle-addressable objects (vtable at +0, count at +8).
class BSHandleRefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount; // 08
};

// The read/write lock guarding an extra data list.
struct BSReadWriteLock
{
    uint32_t writerThread; // 00
    uint32_t lockCount;    // 04
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock); // lock for read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock); // unlock read
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock); // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock); // unlock write

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : m_lock(lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~BSAutoReadLock()
    {
        if (m_lock)
            BSReadWriteLock_UnlockRead(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : m_lock(lock) { BSReadWriteLock_LockForWrite(m_lock); }
    ~BSAutoWriteLock()
    {
        if (m_lock)
            BSReadWriteLock_UnlockWrite(m_lock);
    }

private:
    BSReadWriteLock* m_lock;
};

class BSExtraData;

struct BaseExtraList
{
    void* head;    // 00
    void* tail;    // 08
    void* presence; // 10
};

bool BaseExtraList_HasExtra(BaseExtraList* list, uint8_t type);
BSExtraData* BaseExtraList_AddExtra(BaseExtraList* list, BSExtraData* extra);

struct ExtraDataList
{
    void* vtable;           // 00
    BaseExtraList extra;    // 08
    BSReadWriteLock lock;   // 20
};

enum
{
    kExtraType_Workshop = 0xBF,
};

class TESForm
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D(uint32_t flag); // 68

    void* sourceFiles;        // 08
    uint32_t flags;           // 10
    uint32_t formID;          // 14
    uint16_t inGameFormFlags; // 18
    uint8_t formType;         // 1A
};

class ObjectRefHandle
{
public:
    ObjectRefHandle() : handle(0) {}

    uint32_t handle;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle GetHandle();

    void* unk30;                // 30
    void* unk38;                // 38
    void* unk40;                // 40
    void* unk48;                // 48
    void* unk50;                // 50
    void* unk58;                // 58
    void* unk60;                // 60
    void* unk68;                // 68
    void* unk70;                // 70
    void* unk78;                // 78
    void* unk80;                // 80
    void* unk88;                // 88
    void* unk90;                // 90
    void* unk98;                // 98
    void* unkA0;                // A0
    void* unkA8;                // A8
    void* unkB0;                // B0
    void* unkB8;                // B8
    void* unkC0;                // C0
    void* unkC8;                // C8
    void* unkD0;                // D0
    void* unkD8;                // D8
    void* unkE0;                // E0
    void* unkE8;                // E8
    void* unkF0;                // F0
    void* unkF8;                // F8
    ExtraDataList* extraList;   // 100
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_object(0) {}
    NiPointer(T* object) : m_object(object)
    {
        if (m_object)
            m_object->IncRefCount();
    }
    NiPointer(const NiPointer& other) : m_object(other.m_object)
    {
        if (m_object)
            m_object->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_object)
            m_object->DecRefCount();
    }

    T* operator->() const { return m_object; }
    operator T*() const { return m_object; }

private:
    T* m_object;
};

// A BSTArray of the workshop's: heap block, then the element count.
struct WorkshopArray
{
    BSTArrayHeapAllocator allocator; // 00
    BSTArrayBase base;               // 10
};

// The event sent when workshop mode starts or ends.
struct WorkshopModeEvent
{
    WorkshopModeEvent(TESObjectREFR* a_workshop, bool a_start) : workshop(a_workshop), start(a_start) {}

    NiPointer<TESObjectREFR> workshop; // 00
    bool start;                        // 08
};

// Sets a flag through a pointer for each item visited.
struct SetFlagFunctor
{
    explicit SetFlagFunctor(bool* a_flag) : flag(a_flag) {}

    bool* flag;
};

class WorkshopEventSource;

extern void* BSTSingletonSDMBase_pinstanceS_6;
extern void* BSTSingletonSDMBase_pinstanceS_20;
extern void* Workshop_spInputLayer;
extern void* Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
extern bool Workshop_ExitSignaled;
extern bool Workshop_AllowReentryOnExit;
extern bool Workshop_bFirstPerson;
extern bool Workshop_ExpandActiveEditRequested;
extern bool Workshop_bEnabled;
extern bool BSShaderManager_St_bEffectShaderVATSHighlight;
extern bool Workshop_bEditMode;
extern float Workshop_BuildTimer;
extern float fPlayerOutsideBuildAreaTimer;
extern WorkshopArray Workshop_MovingStackedItemsA;
extern WorkshopArray Workshop_MovingStackedWiresA;
extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hLastWorkshop;
extern float Workshop_PlacementItemTranslLS;
extern float Workshop_PlacementItemTranslLS_y;
extern float Workshop_PlacementItemTranslLS_z;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_z;
extern const float real_43960000;
extern char MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

bool PlayerCamera_QCameraEquals(void* manager, bool enable);
void PlayerCamera_Force1stPerson(void* manager);
void PlayerCamera_SetAllowAutoVanityMode(void* manager, bool enable);
void VatsEffectControl_Enable(void* reference, bool enable);
void BSInputEnableManager_AllocateNewLayer(void* manager, void** layer, const char* name);
void BSInputEnableManager_EnableUserEvent(void* manager, uint32_t layerIndex, uint32_t flags, bool enable, int32_t context);
void Workshop_BuildWorkShopMenuNodeTree();
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ObjectRefHandle& handle, NiPointer<TESObjectREFR>& reference);
void MemoryManager_UpdateInitState(void* memoryManager, int32_t* initState);
void* MemoryManager_Allocate(void* memoryManager, size_t size, uint32_t alignment, bool aligned);
BSExtraData* Workshop_ExtraData_ctor(void* memory);
void ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(ExtraDataList* list, SetFlagFunctor& functor, void* data);

// Runs the flag-setting visit over an extra data list.
inline void VisitSetFlag(ExtraDataList* list, bool* flag, void* data)
{
    SetFlagFunctor functor(flag);
    ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(list, functor, data);
}
void Workshop_CopyLinkedContainerContents(TESObjectREFR* workshop);
void Workshop_CreateSharedWorkshopContainer(TESObjectREFR* workshop);
void Workshop_Budget_Initialize(TESObjectREFR* workshop);
void WorkshopMenu_ShowWorkshopMenu();
void Workshop_CalculatePowerRating(TESObjectREFR* workshop);
void Workshop_RecalculateResources(TESObjectREFR* workshop);
WorkshopEventSource* Workshop_QSource_Workshop_WorkshopModeEvent();
void BSTEventSource_Workshop_WorkshopModeEvent_Notify(WorkshopEventSource* source, const WorkshopModeEvent& event);
void Workshop_CreatePhysicsForScrappableWorkshopReferences(NiPointer<TESObjectREFR>& workshop);

void Workshop_StartWorkshop(TESObjectREFR* workbench) throw()
{
    Workshop_ExitSignaled = false;
    Workshop_AllowReentryOnExit = false;
    Workshop_BuildTimer = 0.0f;
    Workshop_ExpandActiveEditRequested = false;
    Workshop_bFirstPerson = PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_6, false);
    PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_6);
    PlayerCamera_SetAllowAutoVanityMode(BSTSingletonSDMBase_pinstanceS_6, false);

    if (Workshop_MovingStackedItemsA.allocator.data) {
        Workshop_MovingStackedItemsA.allocator.Deallocate();
        Workshop_MovingStackedItemsA.base.size = 0;
    }
    if (Workshop_MovingStackedWiresA.allocator.data) {
        Workshop_MovingStackedWiresA.allocator.Deallocate();
        Workshop_MovingStackedWiresA.base.size = 0;
    }

    VatsEffectControl_Enable(0, true);
    BSShaderManager_St_bEffectShaderVATSHighlight = false;

    BSInputEnableManager_AllocateNewLayer(BSTSingletonSDMBase_pinstanceS_20, &Workshop_spInputLayer, "Workshop Input Layer");
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0xFFFFFFFF, false, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x1, true, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x2, true, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x8, true, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x10, true, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x100, false, 2);
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_20, *static_cast<uint32_t*>(Workshop_spInputLayer), 0x400, true, 2);

    Workshop_hCurrentWorkshop = workbench ? workbench->GetHandle() : Workshop_hLastWorkshop;
    Workshop_BuildWorkShopMenuNodeTree();
    Workshop_hLastWorkshop = Workshop_hCurrentWorkshop;

    NiPointer<TESObjectREFR> workshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, workshop);
    workshop->Unk_0D(0x80000000);
    workshop->Unk_0D(0x200);

    bool hasWorkshopExtra;
    {
        ExtraDataList* list = workshop->extraList;
        BSAutoReadLock locker(&list->lock);
        hasWorkshopExtra = BaseExtraList_HasExtra(&list->extra, kExtraType_Workshop);
    }
    if (!hasWorkshopExtra) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x58, 0, false);
        BSExtraData* extra = memory ? Workshop_ExtraData_ctor(memory) : 0;
        ExtraDataList* list = workshop->extraList;
        BSAutoWriteLock locker(&list->lock);
        BaseExtraList_AddExtra(&list->extra, extra);
    }

    bool flag = true;
    if (Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm) {
        VisitSetFlag(workshop->extraList, &flag, Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm);
    }

    Workshop_CopyLinkedContainerContents(workshop);
    Workshop_CreateSharedWorkshopContainer(workshop);
    Workshop_Budget_Initialize(workshop);
    WorkshopMenu_ShowWorkshopMenu();
    Workshop_CalculatePowerRating(workshop);
    Workshop_RecalculateResources(workshop);

    Workshop_bEditMode = true;
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO_2;
    Workshop_PlacementItemTranslLS_z = NiPoint3_ZERO_z;
    Workshop_PlacementItemTranslLS_y = real_43960000;
    Workshop_bEnabled = true;
    fPlayerOutsideBuildAreaTimer = 0.0f;

    BSTEventSource_Workshop_WorkshopModeEvent_Notify(Workshop_QSource_Workshop_WorkshopModeEvent(), WorkshopModeEvent(workshop, true));
    Workshop_CreatePhysicsForScrappableWorkshopReferences(workshop);
}
}   // namespace ns_Workshop_StartWorkshop

// @f4 0x14020a7b0
namespace ns_Workshop_RequestExitWorkshop {

extern bool Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;

void Workshop_RequestExitWorkshop(uint8_t value)
{
    Workshop_ExitSignaled = true;
    Workshop_AllowReentryOnExit = value;
}
}   // namespace ns_Workshop_RequestExitWorkshop

// @f4 0x14020b0a0
namespace ns_Workshop_ToggleEditMode {
namespace Workshop {
    struct ContextData;
    void CancelActiveEdit(const ContextData& arContext) throw();
    void DestroyCurrentItem(const ContextData& arContext, bool aPreExisting) throw();
    void CreateNewReference(const ContextData& arContext, bool aPreExisting) throw();
    void ToggleEditMode(const ContextData& arContext);
}

struct PlayerCharacter {
    char pad[0xb1c];
    unsigned actorDoingPlayerCommand;
};

extern bool Workshop_bEditMode;
extern bool Workshop_bActiveEdit;
extern unsigned Workshop_hPlacementItem;
extern PlayerCharacter *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern bool bWorkshopShaderOutlineByDefault_uValue_str, bWorkshopForceGreenDefaultShader_uValue_str;
extern float fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str;
extern float fWorkshopShaderSolidBurstAmount_uValue_str, fWorkshopShaderOutlineBurstAmount_uValue_str, ImageSpaceEffectVatsTarget_fBurstAmount;
extern void ImageSpaceEffectVatsTarget_SetOverrideColor(float aRed, float aGreen, float aBlue) throw();
extern void ImageSpaceEffectVatsTarget_ClearOverrideColor() throw();
extern void VatsEffectControl_Disable(bool abClearTargets) throw();

enum HighlightMode { Default, Alternate, Wire, Blue, DimmedWire, Yellow };

static inline void setBurstAmount(bool alternate) {
    ImageSpaceEffectVatsTarget_fBurstAmount = alternate ? fWorkshopShaderOutlineBurstAmount_uValue_str : fWorkshopShaderSolidBurstAmount_uValue_str;
}
static inline void setDefaultColor() {
    if (bWorkshopForceGreenDefaultShader_uValue_str)
        ImageSpaceEffectVatsTarget_SetOverrideColor(.49f, .99f, .42f);
    else
        ImageSpaceEffectVatsTarget_ClearOverrideColor();
}

// src: PC_PDB_2019 0x14020b0a0
void Workshop::ToggleEditMode(const ContextData& arContext)
{
    bool bWasPlacing = Workshop_bActiveEdit;
    Workshop_bEditMode = !Workshop_bEditMode;
    CancelActiveEdit(arContext);
    if (Workshop_bEditMode) {
        HighlightMode mode = Default;
        const unsigned& invalid = BSUntypedPointerHandle_21_5_hNull;
        if (pPlayer_2->actorDoingPlayerCommand != invalid)
            mode = Alternate;
        setBurstAmount(bWorkshopShaderOutlineByDefault_uValue_str);
        switch (mode) {
        case Alternate:
            ImageSpaceEffectVatsTarget_fBurstAmount = bWorkshopShaderOutlineByDefault_uValue_str ? fWorkshopShaderSolidBurstAmount_uValue_str : fWorkshopShaderOutlineBurstAmount_uValue_str;
        case Default:
            setDefaultColor();
            break;
        case Wire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str, fWireConnectEffectColorG_uValue_str, fWireConnectEffectColorB_uValue_str);
            break;
        case DimmedWire:
            ImageSpaceEffectVatsTarget_SetOverrideColor(fWireConnectEffectColorR_uValue_str - .1f, fWireConnectEffectColorG_uValue_str - .1f, fWireConnectEffectColorB_uValue_str - .1f);
            break;
        case Blue:
            ImageSpaceEffectVatsTarget_SetOverrideColor(.93f, .337f, .2157f);
            break;
        case Yellow:
            ImageSpaceEffectVatsTarget_SetOverrideColor(1.f, .843f, 0.f);
            break;
        default:
            ImageSpaceEffectVatsTarget_ClearOverrideColor();
            break;
        }
        VatsEffectControl_Disable(true);
        DestroyCurrentItem(arContext, false);
        Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Workshop_hPlacementItem = !bWasPlacing ? BSUntypedPointerHandle_21_5_hNull : Workshop_hPlacementItem;
        CreateNewReference(arContext, false);
    }
}
}   // namespace ns_Workshop_ToggleEditMode

// @f4 0x14020b310
namespace ns_Workshop_UpdateItemPanDistance {
// Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
struct ContextData;

extern float Workshop_fItemHoldDistantSpeed_uValue_str;              // Workshop::fItemHoldDistantSpeed  // src: PDB 1.10.155
extern float Workshop_PlacementItemTranslLS;              // Workshop::PlacementItemTranslLS.x  // src: PDB 1.10.155

bool Workshop_CheckFreeMovePosition(const ContextData* arContext);  // Workshop::CheckFreeMovePosition  // src: PDB 1.10.155

void __fastcall Workshop_UpdateItemPanDistance(const ContextData* arContext, bool abLeft, float afGain) // Workshop::UpdateItemPanDistance  // src: PDB 1.10.155
{
    float oldX = Workshop_PlacementItemTranslLS;
    float delta = Workshop_fItemHoldDistantSpeed_uValue_str;
    delta = delta * afGain;
    if (!abLeft)
        delta = -delta;
    Workshop_PlacementItemTranslLS = delta + oldX;
    if (!Workshop_CheckFreeMovePosition(arContext))
        Workshop_PlacementItemTranslLS = oldX;
}
}   // namespace ns_Workshop_UpdateItemPanDistance

// @f4 0x14020b370
namespace ns_Workshop_UpdateItemVerticalDistance {
extern float Workshop_fItemHoldDistantSpeed_uValue_str;
extern float Workshop_PlacementItemTranslLS_z;
bool Workshop_CheckFreeMovePosition();

void Workshop_UpdateItemVerticalDistance(void* self, bool increase, float delta) {
    float previous = Workshop_PlacementItemTranslLS_z;
    float step = Workshop_fItemHoldDistantSpeed_uValue_str * delta;
    if (!increase)
        step = -step;
    Workshop_PlacementItemTranslLS_z = previous + step;
    if (!Workshop_CheckFreeMovePosition())
        Workshop_PlacementItemTranslLS_z = previous;
}
}   // namespace ns_Workshop_UpdateItemVerticalDistance

// @f4 0x14020b3d0
namespace ns_Workshop_ResetItemLocalSpaceTransl {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_z;
extern float real_43960000;
extern float Workshop_PlacementItemTranslLS;
extern float Workshop_PlacementItemTranslLS_z;
extern float Workshop_PlacementItemTranslLS_y;

void Workshop_ResetItemLocalSpaceTransl()
{
    Workshop_PlacementItemTranslLS = NiPoint3_ZERO_2;
    Workshop_PlacementItemTranslLS_z = NiPoint3_ZERO_z;
    Workshop_PlacementItemTranslLS_y = real_43960000;
}
}   // namespace ns_Workshop_ResetItemLocalSpaceTransl

// @f4 0x14020b410
namespace ns_Workshop_SetAdjustmentMode {
// src: PC_PDB_2019 0x14020b410

struct TESObjectCELL;
struct TESWorldSpace;

namespace Workshop
{
struct ContextData
{
    NiPoint3 LookPos;
    NiPoint3 LookDir;
    float fZAngle;
    TESObjectCELL* pParentCell;
    TESWorldSpace* pWorldSpace;
};

void SetAdjustmentMode(ContextData const& arContext, bool abUseAdjust);
void UpdatePlacementItemTransl(NiPoint3 const& arTransl, ContextData const& arContext);
}

// The reference-count block a handle-referenced object carries at +0x20.
struct BSHandleRefObject
{
    void** vtable;
    std::atomic<long> refCount;

    // Drops one reference; every 0x400th release deletes the object.
    void DecRefCount()
    {
        long count = refCount.fetch_sub(1) - 1;
        if ((count & 0x3ff) == 0)
        {
            void** vt = vtable;
            ((void (*)(BSHandleRefObject*))vt[1])(this);
        }
    }
};

struct TESForm
{
    void** vtable;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
};

struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;  // 0x20
};

extern bool Workshop_bAdjustMode;    // adjustment mode flag
extern void* Workshop_hPlacementItem;   // handle of the reference being grabbed
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* apHandle, void** appOut);
extern "C" void CalcPreferredGrabPtWS_TESObjectREFR_NiPoint3(TESObjectREFR* apRef, NiPoint3* apOut);

// Stores the adjustment mode, then moves the placement item to the preferred grab point of the grabbed reference.
void Workshop::SetAdjustmentMode(Workshop::ContextData const& arContext, bool abUseAdjust)
{
    Workshop_bAdjustMode = abUseAdjust;

    TESObjectREFR* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, (void**)&spref);
    TESObjectREFR* ref = spref;
    if (ref)
    {
        NiPoint3 grabPtWS;
        CalcPreferredGrabPtWS_TESObjectREFR_NiPoint3(ref, &grabPtWS);
        Workshop::UpdatePlacementItemTransl(grabPtWS, arContext);
        ref->handleRef.DecRefCount();
    }
}
}   // namespace ns_Workshop_SetAdjustmentMode

// @f4 0x14020b490
namespace ns_Workshop_CanGoDown {
extern uint16_t Workshop_uiCurrentRow;

// Reasoned: whether the global 16-bit counter is nonzero.
bool Workshop_CanGoDown()
{
    return Workshop_uiCurrentRow > 0;
}
}   // namespace ns_Workshop_CanGoDown

// @f4 0x14020b4b0
namespace ns_Workshop_CanGoUp {
uint64_t Workshop_GetSelectedWorkshopMenuNode(uint32_t, uint64_t);

extern uint16_t Workshop_uiCurrentRow;

bool Workshop_CanGoUp()
{
    uint32_t outputValue1;
    const uint16_t value1 = Workshop_uiCurrentRow;
    outputValue1 = 0;
    const uint64_t callResult1 = Workshop_GetSelectedWorkshopMenuNode((static_cast<uint32_t>(value1) + 1), reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1 != 0;
}
}   // namespace ns_Workshop_CanGoUp

// @f4 0x14020b4f0
namespace ns_Workshop_CanGoLeft {
extern "C" uint16_t Workshop_uiCurrentRow;
extern "C" void* Workshop_GetSelectedWorkshopMenuNode(uint32_t id, uint32_t* out);

extern "C" bool Workshop_CanGoLeft()
{
    uint32_t value = 0;
    void* result = Workshop_GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, &value);
    if (result != nullptr && value > 0) {
        return true;
    }
    return false;
}
}   // namespace ns_Workshop_CanGoLeft

// @f4 0x14020b530
namespace ns_Workshop_CanGoRight {
struct Local8;
struct Result0;
struct Type2_8;

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

struct Result0
{
	char pad00[0x8];
	Type2_8* p8;
};

struct Type2_8
{
	char pad00[0x20];
	unsigned int u20;
};

extern unsigned short Workshop_uiCurrentRow;
Result0* Workshop_GetSelectedWorkshopMenuNode(unsigned int, void*);

unsigned char Workshop_CanGoRight()
{
	Local8 kLocal8;
	unsigned int v0 = Workshop_uiCurrentRow;
	kLocal8.u0 = 0;
	Result0* r0 = Workshop_GetSelectedWorkshopMenuNode(v0, &kLocal8);
	if (r0)
	{
	Type2_8* v1 = r0->p8;
	if (kLocal8.u0 < (r0->p8->u20 - 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Workshop_CanGoRight

// @f4 0x14020b580
namespace ns_Workshop_ChangeFocusedRowSelection {
class TESObjectCELL;

namespace Workshop {

// src: PC_PDB_2019 (struct name). Reasoned layout for the cell field used here.
struct ContextData {
    uint8_t pad00[0x20];
    TESObjectCELL* pCell;  // 0x20
};

// src: PC_PDB_2019 (class name). Reasoned layout for parent, children array, count, and selection flag.
class WorkshopMenuNode {
public:
    uint8_t pad00[0x08];
    WorkshopMenuNode* pParent;     // 0x08
    WorkshopMenuNode** pChildren;  // 0x10
    uint8_t pad18[0x08];
    uint32_t uiChildCount;         // 0x20
    uint8_t pad24[0x24];
    bool bSelected;                // 0x48
};

// src: PC_PDB_2019 (class and member names).
class PlacementItemData {
public:
    void Clear();
};

WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int& aruiSelectedIndex);
bool GetAvailableCount(unsigned int& aruiCount, unsigned int auiRow, unsigned int auiIndex);
void CreateNewReference(const ContextData& arContext, bool abForce);
bool CanScrapPlacementRef(bool abCheck);
void ChangeVATSShaderBasedOnNewSelection(TESObjectCELL* apCell);

} // namespace Workshop

extern uint16_t Workshop_uiCurrentRow;                       // currently focused workshop menu row
extern Workshop::PlacementItemData Workshop_CurrentPlacementItemData;    // active placement item data
extern bool Workshop_bEditMode;                           // suppresses automatic reference creation when set
extern uint32_t BSUntypedPointerHandle_21_5_hNull;                       // invalid ObjectRefHandle sentinel
extern uint32_t Workshop_hPlacementItem;                       // current placement reference handle

namespace Workshop {

// Moves selection left or right within the focused workshop row and updates the preview reference and VATS shader.
bool ChangeFocusedRowSelection(bool abLeft, const ContextData& arContext)
{
    bool bChanged = false;
    unsigned int uiIndex = 0;
    WorkshopMenuNode* pNode = GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, uiIndex);
    if (pNode) {
        if ((!abLeft && uiIndex < pNode->pParent->uiChildCount - 1) || (abLeft && 0 != uiIndex)) {
            bChanged = true;
            unsigned int uiNewIndex = uiIndex + (abLeft ? -1 : 1);
            pNode->bSelected = false;
            pNode->pParent->pChildren[uiNewIndex]->bSelected = true;

            Workshop_CurrentPlacementItemData.Clear();

            uiIndex = 0;
            bool bHasAvailable = GetAvailableCount(uiIndex, Workshop_uiCurrentRow, uiNewIndex) && uiIndex > 0;
            if (!Workshop_bEditMode && bHasAvailable) {
                CreateNewReference(arContext, false);
            }

            if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull && (bHasAvailable || !CanScrapPlacementRef(true))) {
                ChangeVATSShaderBasedOnNewSelection(arContext.pCell);
            }
        }
    }

    return bChanged;
}

} // namespace Workshop
}   // namespace ns_Workshop_ChangeFocusedRowSelection

// @f4 0x14020b690
namespace ns_Workshop_HasActiveEditItem {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern uint8_t Workshop_bActiveEdit;
extern uint32_t Workshop_hPlacementItem;

bool Workshop_HasActiveEditItem()
{
    if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull) {
        if (Workshop_bActiveEdit != 0) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_Workshop_HasActiveEditItem

// @f4 0x14020b6c0
namespace ns_Workshop_HasPlacementItem {
// Compares two global counters for inequality. // src: reasoned name

extern "C" {
    extern int BSUntypedPointerHandle_21_5_hNull;
    extern int Workshop_hPlacementItem;
}

bool CountersDiffer()
{
    return Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_Workshop_HasPlacementItem

// @f4 0x14020cc70
namespace ns_Workshop_CanPlaceItem {
class RefObject
{
public:
    virtual void v0();
    virtual void Destroy();

    uint32_t refCount;      // 0x08
};

struct Entry
{
    char pad[0x20];
    RefObject object;     // 0x20
};

extern char Workshop_hPlacementItem;
extern uint8_t Workshop_ExternalPlacementStatus;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* table, Entry** result) throw();

struct Ptr
{
    Ptr() throw() : entry(0) {}
    ~Ptr() throw()
    {
        if (entry)
        {
            RefObject* object = &entry->object;
            if (((_InterlockedExchangeAdd((long*)&object->refCount, -1) - 1) & 0x3ff) == 0)
                object->Destroy();
        }
    }
    Entry* entry;
};

bool Workshop_CanPlaceItem()
{
    Ptr p;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &p.entry);
    bool result = false;
    if (p.entry)
        result = Workshop_ExternalPlacementStatus == 1;
    return result;
}
}   // namespace ns_Workshop_CanPlaceItem

// @f4 0x14020cce0
namespace ns_Workshop_DestroyCurrentItem {
extern "C" void Workshop_PlacementItemData_Clear(void* self);
extern "C" void VatsEffectControl_Disable(char flag);
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void Workshop_FindAndRemoveHolotapeFromTerminal(void* self);
extern "C" void Workshop_DestroyItem(void* self, void* a, uint8_t b, uint32_t c, uint8_t d);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" uint32_t Workshop_hPlacementItem;
extern "C" uint8_t Workshop_CurrentPlacementItemData;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Workshop_DestroyCurrentItem(void* self, uint8_t flag)
{
    Workshop_PlacementItemData_Clear(&Workshop_CurrentPlacementItemData);
    if (Workshop_hPlacementItem != BSUntypedPointerHandle_21_5_hNull) {
        VatsEffectControl_Disable(1);
        void* result = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hPlacementItem, &result);
        void* ptr = result;
        if (ptr != nullptr) {
            Workshop_FindAndRemoveHolotapeFromTerminal(ptr);
            Workshop_DestroyItem(self, &result, flag, 0, 0);
            Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
            }
        }
    }
}
}   // namespace ns_Workshop_DestroyCurrentItem

// @f4 0x14020d7f0
namespace ns_Workshop_GetAvailableCount {
struct BSHandleRefObject {
    void* vtable;
    volatile long m_uiRefCount;
};

struct TESCondition;
struct TESObjectREFR;
struct WorkshopMenuNode;

struct WorkshopMenuNode {
    char pad0[8];                        // +0x00
    WorkshopMenuNode* pParent;          // +0x08
    WorkshopMenuNode** ChildA_pBuffer;  // +0x10
    char pad18[8];                      // +0x18
    uint32_t ChildA_iSize;              // +0x20
    char pad24[4];                      // +0x24
    TESCondition* pRecipe;              // +0x28
};

struct BSPointerHandleSmartPointer {
    TESObjectREFR* m_pObject;
};

struct BSPointerHandleManagerInterface;

struct TESCondition {
    char pad0[0x58];
    void* Conditions;  // offset 0x58 from pRecipe
};

extern "C" WorkshopMenuNode Workshop_WireNode;  // Workshop::WireNode
extern "C" __int64 Workshop_hCurrentWorkshop;            // Workshop::hCurrentWorkshop
extern "C" TESObjectREFR* pPlayer_2;     // pPlayer.m_pObject

WorkshopMenuNode* Workshop_GetSelectedWorkshopMenuNode(unsigned int auiRow, unsigned int* auiColumn);
unsigned int Workshop_GetBuildCount(WorkshopMenuNode* pNode, unsigned int* storedCount);
char TESCondition_IsTrue_TESObjectREFR_TESObjectREFR(void* pConditions, void* pSubject, void* pTarget);
char PlayerCharacter_IsGodMode();
char Workshop_FreeBuild();
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* pHandle, BSPointerHandleSmartPointer* pSmartPtr);

bool Workshop_GetAvailableCount(unsigned int* auiTotalAvailable, unsigned int auiRow, unsigned int auiColumn)  // src: PC_PDB_2019 0x14020d7f0
{
    unsigned int uicolumn = auiColumn;
    WorkshopMenuNode* pSelected = Workshop_GetSelectedWorkshopMenuNode(auiRow, &uicolumn);
    if (pSelected == &Workshop_WireNode) {
        *auiTotalAvailable = 999;
        return true;
    }
    if (pSelected == nullptr)
        return false;
    WorkshopMenuNode* pParent = pSelected->pParent;
    if (auiColumn >= pParent->ChildA_iSize)
        return false;
    WorkshopMenuNode* pChild = pParent->ChildA_pBuffer[auiColumn];
    if (pChild == nullptr || pChild->pRecipe == nullptr)
        return false;
    unsigned int storedCount = 0;
    unsigned int BuildCount = Workshop_GetBuildCount(pChild, &storedCount);
    *auiTotalAvailable = BuildCount;
    if (storedCount == 0) {
        void* pConditions = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(pChild->pRecipe) + 0x58);
        if (!TESCondition_IsTrue_TESObjectREFR_TESObjectREFR(pConditions, pPlayer_2, pPlayer_2)) {
            *auiTotalAvailable = 0;
        }
    }
    BSPointerHandleSmartPointer spworkshop;
    spworkshop.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hCurrentWorkshop, &spworkshop);
    if (PlayerCharacter_IsGodMode() || Workshop_FreeBuild()) {
        *auiTotalAvailable = 999;
    }
    if (spworkshop.m_pObject == nullptr)
        return true;
    BSHandleRefObject* pRefObj = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(spworkshop.m_pObject) + 0x20);
    long refCount = _InterlockedDecrement(&pRefObj->m_uiRefCount);
    if ((refCount & 0x3FF) != 0)
        return true;
    void** pVtable = reinterpret_cast<void**>(pRefObj->vtable);
    typedef void (__fastcall* DeleteThisFn)(void*);
    DeleteThisFn pDeleteThis = reinterpret_cast<DeleteThisFn>(pVtable[1]);
    pDeleteThis(pRefObj);
    return true;
}
}   // namespace ns_Workshop_GetAvailableCount

// @f4 0x14020d930
namespace ns_Workshop_UpdateAttachedSplines {
// addr: 0x14020d930
// src: reasoned structure

struct Owner;
struct List;

// A 32-bit handle value.
struct Handle {
    uint32_t value;
};

struct Source {
    char unknown000[0x100];
    List* list;
};

// Arguments and result for the visit.
struct Pack {
    Owner* owner;
    Handle id;
    bool result;
};

Handle* TESObjectREFR_GetHandle(Source* source, Handle* out);
void ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc(List* list, Pack* pack);

// Visits the source's list with its handle; returns the visit result.
bool Workshop_UpdateAttachedSplines(Owner* owner, Source* source)
{
    Handle handle;
    Handle h = *TESObjectREFR_GetHandle(source, &handle);
    Pack pack = { owner, h, true };
    ExtraDataList_ForEachPowerLink_Workshop_UpdateAllSplinesFunc(source->list, &pack);
    return pack.result;
}
}   // namespace ns_Workshop_UpdateAttachedSplines

// @f4 0x14020d990
namespace ns_Workshop_SetFurnitureUsed {
extern "C" bool TESObjectREFR_IsFurniture(void* self);
extern "C" void TESObjectREFR_FreeUpAllMarkers(void* self);
extern "C" void* TESObjectREFR_GetOriginalObjectReference(const void* self);
extern "C" void TESObjectREFR_SetMarkerUsed(void* self, uint32_t index, void* a, uint8_t b, uint8_t c);
extern "C" void* pPlayer_2;

struct Cls {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0xc5];
    void* unk_e0;
};

struct Sub {
    uint8_t unk00[0x198];
    uint32_t unk198;
};

extern "C" void Workshop_SetFurnitureUsed(Cls* self, uint8_t flag)
{
    if (!TESObjectREFR_IsFurniture(self)) {
        return;
    }
    TESObjectREFR_FreeUpAllMarkers(self);
    uint32_t i = 0;
    void* resolved = (self->unk1a == 0x41) ? static_cast<void*>(self) : nullptr;
    Sub* sub;
    if (resolved != nullptr) {
        sub = static_cast<Sub*>(TESObjectREFR_GetOriginalObjectReference(self));
    } else {
        sub = static_cast<Sub*>(self->unk_e0);
    }
    if (sub->unk198 > 0) {
        do {
            void* r8 = pPlayer_2;
            TESObjectREFR_SetMarkerUsed(self, i, r8, flag, 1);
            ++i;
        } while (i < sub->unk198);
    }
}
}   // namespace ns_Workshop_SetFurnitureUsed

// @f4 0x14020e120
namespace ns_lambda_02b4f902_operator_call {
uint64_t TESObjectREFR_CopyInventoryList_TESObjectREFR_bool_bool(uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t lambda_02b4f902_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    TESObjectREFR_CopyInventoryList_TESObjectREFR_bool_bool(value1, value3, 0, 1);
    return 1;
}
}   // namespace ns_lambda_02b4f902_operator_call

// @f4 0x14020e150
namespace ns_Workshop_CreateSharedWorkshopContainer {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void* vf170(void*);
};

struct Object2
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
    void Workshop_CreateSharedWorkshopContainer();
};

struct Object3
{
    int m0; // +0x0
};

extern int MemoryManager_Instance_uiinitFence;
extern uint32_t Workshop_hSharedWorkshopContainer;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESForm_SetTemporary(Object*);
void Workshop_RefillSharedWorkshopContainer(int);
Object* TESObjectREFR_ctor(void*);
Object3* TESObjectREFR_GetHandle(Object*, void*);
void* MemoryManager_Allocate(void*, int32_t, int, bool);
void* MemoryManager_UpdateInitState(void*, void*);

void Object2::Workshop_CreateSharedWorkshopContainer()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x110, 0x10, 1);
    Object* value5;
    if (result2)
    {
        value5 = ((Object*)TESObjectREFR_ctor(result2));
    }
    else
    {
        value5 = 0;
    }
    TESForm_SetTemporary(value5);
    value5->vf170(this->me0);
    Object3* __restrict result6;
    {
        __int64 tmp;
        result6 = (Object3*)(TESObjectREFR_GetHandle(value5, &tmp));
    }
    Workshop_hSharedWorkshopContainer = result6->m0;
    auto t1 = result6->m0;
    Workshop_RefillSharedWorkshopContainer(t1);
}
}   // namespace ns_Workshop_CreateSharedWorkshopContainer

// @f4 0x14020e260
namespace ns_Workshop_ItemHasScrapComponents {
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
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F aFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: form type at 0x1a)
class TESForm
{
public:
    char cData[0x1a];
    unsigned char cFormType;
};

// src: PC_PDB_2019 (BGSComponent: its scrap item at 0x98)
class BGSComponent : public TESForm
{
public:
    char cData2[0x98 - 0x1b];
    TESForm* pScrapItem;
};

// A component and its count.  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, 16 bytes)
struct ComponentEntry
{
    TESForm* pComponent;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (TESObjectMISC: its components at 0x158)
class TESObjectMISC : public TESForm
{
public:
    char cData2[0x158 - 0x1b];
    BSTArray<ComponentEntry>* pComponents;
};

// src: PC_PDB_2019 (TESObjectREFR: data.objectReference at 0xe0)
class TESObjectREFR
{
public:
    char cData[0xe0];
    TESForm* pObjectReference;
};

// The lambda of ItemHasScrapComponents: notes a component that can be scrapped into an item.
struct HasScrapComponentFunctor
{
    explicit HasScrapComponentFunctor(bool& arbResult) : rbResult(arbResult) {}
    HasScrapComponentFunctor(const HasScrapComponentFunctor& arOther) : rbResult(arOther.rbResult) {}

    BSContainer::ForEachResult operator()(const ComponentEntry& arEntry) const
    {
        const TESForm* pComponent = arEntry.pComponent;
        if (pComponent->cFormType == 8 && static_cast<const BGSComponent*>(pComponent)->pScrapItem)
            rbResult = true;
        return BSContainer::Continue;
    }

    bool& rbResult;
};

namespace Workshop
{
    bool ItemHasScrapComponents(const TESObjectREFR& arRef);
}

// Whether the reference's base object is a misc object with a component that scraps into an item.
// src: PC_PDB_2019 0x14020e260
bool Workshop::ItemHasScrapComponents(const TESObjectREFR& arRef)
{
    bool result = false;
    TESForm* pBase = arRef.pObjectReference;
    TESObjectMISC* pMisc = pBase && pBase->cFormType == 0x23 ? static_cast<TESObjectMISC*>(pBase) : 0;
    if (pMisc)
    {
        BSTArray<ComponentEntry>* pComponents = pMisc->pComponents;
        if (pComponents)
            pComponents->ForEach(HasScrapComponentFunctor(result));
    }
    return result;
}
}   // namespace ns_Workshop_ItemHasScrapComponents

// @f4 0x14020e2e0
namespace ns_lambda_aef25697_ctor {
void* lambda_aef25697_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_lambda_aef25697_ctor

// @f4 0x14020e2f0
namespace ns_lambda_aef25697_operator_call {
bool lambda_aef25697_operator_call(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t value51 = *reinterpret_cast<const uint64_t*>(arg2 + 0x98);
        if (!(value51 == 0)) {
            const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
            *reinterpret_cast<uint8_t*>(value151) = 1;
        }
    }
    const uint64_t value211 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value261 = *reinterpret_cast<const uint8_t*>(value211);
    return value261 == static_cast<uint8_t>(0);
}
}   // namespace ns_lambda_aef25697_operator_call

// @f4 0x14020e320
namespace ns_Workshop_QueueResourceRecalculation {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
    uint32_t data[2];
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

struct HandleArray
{
    void* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

uint32_t AddUnique_Workshop_2(HandleArray& arArray, const BSPointerHandle<TESObjectREFR>& arHandle);

extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern HandleArray Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float Workshop_fRecalculateResourcesMaxTime_uValue_str;

namespace Workshop {
void QueueResourceRecalculation(TESObjectREFR& arWorkshop);

// src: PC_PDB_2019 0x14020e320
void QueueResourceRecalculation(TESObjectREFR& arWorkshop)
{
    Workshop_RecalculateResourcesALock.LockForWrite();
    if (Workshop_RecalculateResourcesA.uiSize == 0)
        Workshop_RecalculateResourcesTimer = Workshop_fRecalculateResourcesMaxTime_uValue_str;
    AddUnique_Workshop_2(Workshop_RecalculateResourcesA, arWorkshop.GetHandle());
    Workshop_RecalculateResourcesALock.UnlockWrite();
}
}
}   // namespace ns_Workshop_QueueResourceRecalculation

// @f4 0x14020e4d0
namespace ns_Workshop_ItemCanBeMoved {
// Minimal game layouts used by this function.  src: PDB 1.10.155
struct TESBoundObject {
    char pad[0x14];
    unsigned int formID; // 0x14
};

struct OBJ_REFR {
    char pad[0x20];
    TESBoundObject* pObjectReference; // 0x20
};

class TESObjectREFR {
public:
    char pad0[0x1a];
    unsigned char cFormType; // 0x1a
    char pad1[0xa5];
    OBJ_REFR data; // 0xc0
};

// A hash-table entry: the key and the next entry in the bucket chain.
struct ScatterEntry {
    unsigned int key; // 0x00
    char pad[4];
    ScatterEntry* next; // 0x08
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& hash, unsigned int value, unsigned int seed);
}

void* ResolveExtraOrBaseReferenceData(const void* reference);

extern "C" unsigned Workshop_ScrappableItemsMap_uiSize;
extern "C" unsigned __int64 Workshop_ScrappableItemsMap_pTerminator;
extern "C" unsigned __int64 Workshop_ScrappableItemsMap_pTable;
extern "C" unsigned Workshop_BuildableItemsMap_uiSize;
extern "C" unsigned __int64 Workshop_BuildableItemsMap_pTerminator;
extern "C" unsigned __int64 Workshop_BuildableItemsMap_pTable;

namespace Workshop {

bool ItemHasScrapComponents(const TESObjectREFR& arItem);

static __forceinline bool InScrappableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(Workshop_ScrappableItemsMap_pTable);
    ScatterEntry* entry = table ? &table[hash & (Workshop_ScrappableItemsMap_uiSize - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(Workshop_ScrappableItemsMap_pTerminator);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

static __forceinline bool InBuildableMap(unsigned int formID)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);

    ScatterEntry* table = reinterpret_cast<ScatterEntry*>(Workshop_BuildableItemsMap_pTable);
    ScatterEntry* entry = table ? &table[hash & (Workshop_BuildableItemsMap_uiSize - 1)] : nullptr;
    bool found = false;
    if (entry && entry->next) {
        ScatterEntry* terminator = reinterpret_cast<ScatterEntry*>(Workshop_BuildableItemsMap_pTerminator);
        do {
            if (entry->key == formID) {
                found = true;
                break;
            }
            entry = entry->next;
        } while (entry && entry != terminator);
    }
    return found;
}

bool ItemCanBeMoved(TESObjectREFR& arItem) // src: PC_PDB_2019 0x14020e4d0
{
    TESObjectREFR* ref = (arItem.cFormType == 0x41) ? &arItem : nullptr;

    TESBoundObject* original = ref ? static_cast<TESBoundObject*>(ResolveExtraOrBaseReferenceData(&arItem))
                                   : arItem.data.pObjectReference;

    unsigned int formID = original->formID;

    return InScrappableMap(formID) || InBuildableMap(formID) || ItemHasScrapComponents(arItem);
}

} // namespace Workshop
}   // namespace ns_Workshop_ItemCanBeMoved

// @f4 0x14020eaa0
namespace ns_Workshop_IsMovingStackedItem {
template <uint32_t Bits, uint32_t Mask>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle();
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct StackedItemData {
    uint64_t field00;
    uint64_t field08;
    uint64_t field10;
    uint64_t field18;
    uint64_t field20;
    uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint64_t field40;
    uint64_t field48;
    uint64_t field50;
    uint64_t field58;
    uint32_t itemHandle;
    uint32_t field64;
    uint64_t field68;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

extern StackedItemData* Workshop_MovingStackedItemsA;
extern uint32_t Workshop_MovingStackedItemsA_iSize;

static inline bool EqualHandle(RefHandle handle, uint32_t itemHandle)
{
    return itemHandle == (&handle.handle.handle)[0];
}

static inline uint32_t FindStackedItem(const RefHandle& arHandle)
{
    uint32_t count = Workshop_MovingStackedItemsA_iSize;
    uint32_t index = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFFu; ++i) {
        if (EqualHandle(arHandle, Workshop_MovingStackedItemsA[i].itemHandle)) {
            index = i;
        }
    }
    return index;
}

namespace Workshop {
// src: PC_PDB_2019 0x14020eaa0
bool IsMovingStackedItem(TESObjectREFR& arItem)
{
    return FindStackedItem(arItem.GetHandle()) < 0xFFFFFFFFu;
}
}
}   // namespace ns_Workshop_IsMovingStackedItem

// @f4 0x14020eb00
namespace ns_Workshop_ClearMovingStackedItems {
// A BSTArray: the heap block first, then the element count.  src: modding community (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

struct Element;

extern BSTArray<Element*> Workshop_MovingStackedItemsA;

// Frees the global array's block at shutdown.
void Workshop_ClearMovingStackedItems()
{
    if (Workshop_MovingStackedItemsA.data) {
        Workshop_MovingStackedItemsA.Deallocate();
        Workshop_MovingStackedItemsA.size = 0;
    }
}
}   // namespace ns_Workshop_ClearMovingStackedItems

// @f4 0x14020ecf0
namespace ns_Workshop_CommitMovingStackedItems {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    unsigned remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class NiTransform {
public:
  __declspec(align(16)) float m_Rotate[3][4];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
};
class BSExtraData {};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
};

class BSAutoReadLock {
public:
  BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
  ~BSAutoReadLock() {
    if (pLock)
      pLock->UnlockRead();
  }
  BSReadWriteLock *pLock;
};

class BaseExtraList {
public:
  BSExtraData *GetExtraData(unsigned char acType) const throw();
  char data[0x18];
};

class ExtraDataList {
public:
  BSExtraData *GetByType(unsigned char acType) {
    BSAutoReadLock lock(&ExtraRWLock);
    return ExtraData.GetExtraData(acType);
  }
  void *vtable;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  BSUntypedPointerHandle(const BSUntypedPointerHandle &h) : value(h.value) {}
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList* spExtraList;
  bool HasGameFlag(unsigned bit) const {
    unsigned char flags = static_cast<unsigned char>(sInGameFormFlags >> bit);
    return (flags & 1) != 0;
  }
  void GetTransform(NiTransform&) const;
  void RegisterWithPrecomputedVisibility() const;
  void StoreRefAttachNodeInitialPosition();
  void Enable(bool aResetInventory);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T& object) : ptr(&object) { _InterlockedIncrement(&object.refCount); }
  void ReleaseHeld() {
    if (ptr)
      ptr->Release();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
  NiPointer &operator=(T *apObject) {
    T *pold = ptr;
    if (pold != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      ptr = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  T* begin() const {
    T *first = static_cast<T *>(data);
    if (!size)
      first = nullptr;
    return first;
  }
  T* end() const {
    T *last;
    if (!size)
      last = nullptr;
    else
      last = static_cast<T *>(data) + size;
    return last;
  }
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
struct MovingStackedItem {
  NiPoint3 location;
  NiPoint3 angle;
  NiTransform childTransform;
  RefHandle hItem;
};
extern HeapArray<MovingStackedItem> Workshop_MovingStackedItemsA;
extern HeapArray<RefHandle> Workshop_MovingStackedWiresA;
class Actor : public TESObjectREFR {};
class DynamicNavmesh {
public:
  void UpdateNavmeshTransformsForObject(const TESObjectREFR* const, const NiTransform&, unsigned char);
};
extern DynamicNavmesh* BSTSingletonSDMBase_pinstanceS_55;
namespace Workshop {
struct ContextData;
class ExtraData : public BSExtraData {};
void MakeReferenceStatic(TESObjectREFR&);
void SetFurnitureUsed(TESObjectREFR&, bool);
unsigned char GetNavmeshLayer(TESObjectREFR* const);
struct ItemMovedEvent {
  NiPointer<TESObjectREFR> spWorkshop, spItem;
  ItemMovedEvent(TESObjectREFR& workshop, TESObjectREFR& item) : spWorkshop(workshop), spItem(item) {}
};
}
template<class T> class BSTEventSource {
public:
  void Notify(const T&);
};
namespace Workshop {
template<class T> BSTEventSource<T>& QSource();
}
namespace PowerUtils { void UpdateMovingWirelessItem(TESObjectREFR&, Workshop::ExtraData&); }
namespace SplineUtils { bool UpdateSpline(const Workshop::ContextData*, TESObjectREFR&); }
extern void Workshop_DestroyItem(const Workshop::ContextData&, NiPointer<TESObjectREFR>&, bool, bool, bool);
namespace Workshop {
// src: PC_PDB_2019 0x14020ecf0
void CommitMovingStackedItems(const ContextData& arContext, TESObjectREFR& arWorkshop) {
  ExtraData* extra = static_cast<ExtraData*>(arWorkshop.spExtraList->GetByType(0xbf));
  for (BSTArrayIterator<MovingStackedItem> cursor(Workshop_MovingStackedItemsA.begin()), end(Workshop_MovingStackedItemsA.end()); cursor != end; ++cursor) {
    MovingStackedItem& item = *cursor;
    NiPointer<TESObjectREFR> spitemRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(item.hItem, spitemRef);
    if (spitemRef) {
      TESObjectREFR* ref = spitemRef.ptr;
      MakeReferenceStatic(*ref);
      SetFurnitureUsed(*ref, false);
      Actor* actor = ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
      if (!actor) {
        NiTransform parentXF;
        ref->GetTransform(parentXF);
        DynamicNavmesh* navmesh = BSTSingletonSDMBase_pinstanceS_55;
        navmesh->UpdateNavmeshTransformsForObject(ref, parentXF, GetNavmeshLayer(ref));
      }
      ref->RegisterWithPrecomputedVisibility();
      if (ref->HasGameFlag(2))
        ref->StoreRefAttachNodeInitialPosition();
      {
        ItemMovedEvent event(arWorkshop, *spitemRef);
        QSource<ItemMovedEvent>().Notify(event);
        event.spItem.ReleaseHeld();
        event.spWorkshop.ReleaseHeld();
      }
      if (extra)
        PowerUtils::UpdateMovingWirelessItem(*spitemRef, *extra);
      spitemRef.ReleaseHeld();
    }
  }
  Workshop_MovingStackedItemsA.Clear();
  for (BSTArrayIterator<RefHandle> cursor(Workshop_MovingStackedWiresA.begin()), end(Workshop_MovingStackedWiresA.end()); cursor != end; ++cursor) {
    RefHandle& handle = *cursor;
    NiPointer<TESObjectREFR> spitem;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spitem);
    TESObjectREFR* spline = spitem.ptr;
    if (spline) {
      spline->Enable(true);
      if (!SplineUtils::UpdateSpline(&arContext, *spline))
        Workshop_DestroyItem(arContext, spitem, true, false, true);
      spline->Release();
    }
  }
  Workshop_MovingStackedWiresA.Clear();
}
}
}   // namespace ns_Workshop_CommitMovingStackedItems

// @f4 0x1402100f0
namespace ns_Workshop_IsMovingItem {
extern "C" uint8_t Workshop_bEnabled;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" uint32_t Workshop_hPlacementItem;
extern "C" bool Workshop_IsWorkshopItem();
extern "C" uint32_t* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" bool Workshop_IsMovingStackedItem(void* self);

extern "C" bool Workshop_IsMovingItem(void* self)
{
    uint32_t tmp;
    if (Workshop_bEnabled == 0) {
        goto fail;
    }
    if (!Workshop_IsWorkshopItem()) {
        goto fail;
    }
    if (Workshop_hPlacementItem == BSUntypedPointerHandle_21_5_hNull) {
        goto fail;
    }
    {
        uint32_t* p = TESObjectREFR_GetHandle(self, &tmp);
        if (*p != Workshop_hPlacementItem) {
            if (!Workshop_IsMovingStackedItem(self)) {
                goto fail;
            }
        }
    }
    return true;
fail:
    return false;
}
}   // namespace ns_Workshop_IsMovingItem

// @f4 0x140210160
namespace ns_Workshop_IsInteractionBlocked {
struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* pointer, uint32_t value);
};

struct Object
{
    uint8_t unknown000[0x50];
    Interface unknown050;
};

extern void* Workshop_WorkshopBlockInteractionKeyword_pForm;

bool Workshop_IsInteractionBlocked(Object* object)
{
    void* pointer = Workshop_WorkshopBlockInteractionKeyword_pForm;
    if (pointer != NULL && object->unknown050.unknown008(pointer, 0))
        return true;
    return false;
}
}   // namespace ns_Workshop_IsInteractionBlocked

// @f4 0x1402101a0
namespace ns_Workshop_HasEnoughBeds {
// What a rate is asked about. Only pointers to it are passed around and nothing here reads
// through them, so it stays opaque.
struct RateSubject;

// The part of the object that answers for a subject, reached through its own vtable; the slot
// at +0x18 is the one asked for a rate. The three slots above it are not called here (Q5).
struct RateConsumer
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual float rate(RateSubject* subject); // +0x18
};

// The object this runs for, with that part at +0x58.
struct RateOwner
{
    uint8_t gap00[0x58];  // +0x00
    RateConsumer consumer; // +0x58
};

// The shared object the accessor underneath hands back; the subject it currently works for is
// at +0x370, and only that field is read here (Q5).
struct RateService
{
    uint8_t gap00[0x370]; // +0x00
    RateSubject* subject; // +0x370
};

// The shared service, waiting while another thread is still building it.
extern RateService* BSTSingletonImplicit_ActorValue_QInstance();

// The two subjects weighed against the service's own; either can be unset.
extern RateSubject* WorkshopPopulation_DO_pForm;
extern RateSubject* WorkshopPopulationNoBed_DO_pForm;

// Whether the service's own subject is at least as good as the difference between the first
// of the two subjects and the second. Without the first subject there is nothing to compare,
// and without a difference - which needs the second subject to be set at all - there is
// nothing to clear, so both cases are satisfied.
bool Workshop_HasEnoughBeds(RateOwner* owner)
{
    RateService* service = BSTSingletonImplicit_ActorValue_QInstance();
    float own = owner->consumer.rate(service->subject);

    if (WorkshopPopulation_DO_pForm != 0) {
        float difference = owner->consumer.rate(WorkshopPopulation_DO_pForm);
        if (WorkshopPopulationNoBed_DO_pForm != 0) {
            difference -= owner->consumer.rate(WorkshopPopulationNoBed_DO_pForm);
        }

        if (difference > 0.0f) {
            return own >= difference;
        }
    }
    return true;
}
}   // namespace ns_Workshop_HasEnoughBeds

// @f4 0x140210240
namespace ns_Workshop_HandleTurretLifeStateChange {
class Actor;
class ActorValueInfo;
class BGSKeyword;
class TESObjectREFR;

class ActorValue {
public:
  char earlierInfos[0xd8];
  ActorValueInfo *pHealth;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
  float GetValue(const ActorValueInfo &arInfo) const throw() { return GetActorValue(arInfo); }
};

class TESForm {
public:
  void **methods;
  void *pSourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ActorValueInfo : public TESForm {
public:
  char infoData[0x14c];
  unsigned int uFlags;
  bool GetFlag(unsigned int auMask) const { return (uFlags & auMask) != 0; }
  int eAVType;
};
class ExtraDataList {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *apKeyword, bool abWarn) const throw();
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Storage {
public:
  BSPointerHandle() {}
};
class TESObjectREFR : public TESForm {
public:
  char refBases[0x38];
  ActorValueOwner avOwner;
  char refData[0xa0];
  ExtraDataList *pExtraList;
  BSPointerHandle<TESObjectREFR> GetHandle() throw();
};
class Actor : public TESObjectREFR {
public:
  bool IsImmobile() const throw();
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *begin() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(this->data);
    return first;
  }
  T *end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(this->data) + size;
    return last;
  }
};

class TESDataHandler {
public:
  char earlierArrays[0x998];
  BSTArray<ActorValueInfo *> actorValueInfos;
};

class BSReadWriteLock {
public:
  void LockForWrite() throw();
  void UnlockWrite() throw();
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator> &arArray, const T &arValue) throw();

extern BGSKeyword *Workshop_WorkshopItemKeyword_pForm;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern BSReadWriteLock Workshop_RecalculateResourcesALock;
extern BSTArray<BSPointerHandle<TESObjectREFR> > Workshop_RecalculateResourcesA;
extern float Workshop_RecalculateResourcesTimer;
extern float Workshop_fRecalculateResourcesMaxTime_uValue_str;

struct TurretLifeStateFunctor {
  TESObjectREFR &rTurret;
  bool &rDestroyed;
};
extern int lambda_fda6ddcd_operator_call(TurretLifeStateFunctor *self, ActorValueInfo *apInfo) throw();

namespace Workshop {
bool IsMannequin(const TESObjectREFR *apItem) throw();
const Actor *IsTurret(const TESObjectREFR *apItem) throw();

static inline Actor *AsActor(TESObjectREFR *apRef) {
  if (!apRef)
    return 0;
  return apRef->formType == 0x41 ? static_cast<Actor *>(apRef) : 0;
}

template <class F> static inline void ForEachResourceValue(F &arFunctor) {
  BSTArray<ActorValueInfo *> &rInfos = BSTSingletonSDMBase_pinstanceS_17->actorValueInfos;
  for (ActorValueInfo **pIter = rInfos.begin(), **pEnd = rInfos.end(); pIter != pEnd; ++pIter) {
    ActorValueInfo *pInfo = *pIter;
    if (pInfo && pInfo->eAVType == 9 && !pInfo->GetFlag(2)) {
      if (!lambda_fda6ddcd_operator_call(&arFunctor, pInfo))
        break;
    }
  }
}

// src: PC_PDB_2019 0x140210240
void HandleTurretLifeStateChange(TESObjectREFR &arTurret) {
  Actor *pActor = AsActor(&arTurret);
  if (pActor && pActor->IsImmobile() && !IsMannequin(&arTurret)) {
    TESObjectREFR *pWorkshop = arTurret.pExtraList->GetLinkedRef(Workshop_WorkshopItemKeyword_pForm, true);
    if (pWorkshop) {
      const Actor *pTurret = IsTurret(&arTurret);
      bool destroyed = pTurret && !(pTurret->avOwner.GetValue(*BSTSingletonImplicit<ActorValue>::QInstance().pHealth) > 0.0f);
      TurretLifeStateFunctor functor = {arTurret, destroyed};
      ForEachResourceValue(functor);
      Workshop_RecalculateResourcesALock.LockForWrite();
      if (!Workshop_RecalculateResourcesA.size)
        Workshop_RecalculateResourcesTimer = Workshop_fRecalculateResourcesMaxTime_uValue_str;
      AddUnique(Workshop_RecalculateResourcesA, pWorkshop->GetHandle());
      Workshop_RecalculateResourcesALock.UnlockWrite();
    }
  }
}
} // namespace Workshop
}   // namespace ns_Workshop_HandleTurretLifeStateChange

// @f4 0x140210750
namespace ns_Workshop_SetSnapInfo {
extern uint32_t Workshop_hSnappedReference;
uint32_t* TESObjectREFR_GetHandle(void*, void*);

void Workshop_SetSnapInfo(void* a, void* b, void* c)
{
    uint32_t d;
    Workshop_hSnappedReference = *TESObjectREFR_GetHandle(a, &d);
}
}   // namespace ns_Workshop_SetSnapInfo

// @f4 0x1402107a0
namespace ns_Workshop_GetPlayerInPlayableArea {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool Workshop_IsReferenceWithinBuildableArea(void* self, void* arg);
extern "C" void* Workshop_hLastWorkshop;
extern "C" void* pPlayer_2;

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" bool Workshop_GetPlayerInPlayableArea()
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&Workshop_hLastWorkshop, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        bool r = Workshop_IsReferenceWithinBuildableArea(ptr, pPlayer_2);
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
        return r;
    }
    return false;
}
}   // namespace ns_Workshop_GetPlayerInPlayableArea

// @f4 0x140210950
namespace ns_lambda_4ff8b408_operator_call {
// src: reasoned name unknown; kept as the placeholder.

class ActorValueInfo;

// The actor value interface of an actor.
class ValueOwner140210950 {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void SetValue(ActorValueInfo* apInfo, float afValue);
    virtual void V05(); virtual void V06();
    virtual float GetModifier(int aiModifier, ActorValueInfo* apInfo);
    virtual void ModValue(ActorValueInfo* apInfo, float afDelta);
};

struct Actor {
    uint8_t unk00[0x58];
    ValueOwner140210950 ValueOwner;
};

// Clears one actor value on the actor: removes its damage modifier, then zeroes it. Always continues.
struct ResetValue {
    Actor* pActor;

    uint32_t lambda_4ff8b408_operator_call(ActorValueInfo* apInfo);
};

uint32_t ResetValue::lambda_4ff8b408_operator_call(ActorValueInfo* apInfo)
{
    pActor->ValueOwner.ModValue(apInfo, -pActor->ValueOwner.GetModifier(2, apInfo));
    pActor->ValueOwner.SetValue(apInfo, 0.0f);
    return 1;
}
}   // namespace ns_lambda_4ff8b408_operator_call

// @f4 0x1402109f0
namespace ns_lambda_b936e10c_operator_call {
struct TESBoundObject;
struct BGSKeyword;
struct BGSKeywordForm;
struct InventoryStack;

struct InventoryItem
{
    TESBoundObject* object;
    InventoryStack* stacks;
};

struct KeywordCounts
{
    const BGSKeyword* const* primaryKeyword;
    uint32_t* primaryCount;
    const BGSKeyword* const* secondaryKeyword;
    uint32_t* secondaryCount;
};

struct StackKeywordVisitor
{
    BGSKeywordForm** keywordForm;
    KeywordCounts counts;
};

BGSKeywordForm* BGSKeywordForm_GetFormAsKeywordForm(TESBoundObject* object);
uint32_t BGSInventoryItem_ForEachStack_lambda_2a35e3c5(InventoryItem* item, StackKeywordVisitor* visitor);

uint32_t lambda_b936e10c_operator_call(const KeywordCounts* counts, InventoryItem* item)
{
    BGSKeywordForm* keywordForm = BGSKeywordForm_GetFormAsKeywordForm(item->object);
    if (keywordForm)
    {
        StackKeywordVisitor visitor = { &keywordForm, *counts };
        BGSInventoryItem_ForEachStack_lambda_2a35e3c5(item, &visitor);
    }
    return 1;
}
}   // namespace ns_lambda_b936e10c_operator_call

// @f4 0x140210aa0
namespace ns_lambda_2a35e3c5_operator_call {
struct Matcher
{
    virtual uint64_t unk00();
    virtual bool unk08(void* first, void* second);
};

struct Node
{
    uint64_t unk00;
    Matcher matcher;
};

struct Source
{
    Node* node;
};

struct Value
{
    void* value;
};

struct Target
{
    Source* unk00;
    Value* unk08;
    uint32_t* unk10;
    Value* unk18;
    uint32_t* unk20;
};

struct Context
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint32_t amount;
};

void* ExtraDataList_GetInstanceData(void* key, void* scope);

int lambda_2a35e3c5_operator_call(Target* target, Context* context)
{
    uint32_t* destination;
    if (target->unk00->node->matcher.unk08(
            target->unk08->value,
            ExtraDataList_GetInstanceData(context->unk18, context)))
        destination = target->unk10;
    else if (target->unk00->node->matcher.unk08(
            target->unk18->value,
            ExtraDataList_GetInstanceData(context->unk18, target->unk00->node)))
        destination = target->unk20;
    else
        return 1;

    *destination += context->amount;
    return 1;
}
}   // namespace ns_lambda_2a35e3c5_operator_call

// @f4 0x140210b60
namespace ns_lambda_cd295c8a_operator_call {
struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;             // 0x08 in this base: low 10 bits are the count
};

class Component
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual float GetValue(uint32_t kind, void* argument);   // 0x38
};

class Reference
{
public:
    virtual void Unknown00();

    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
    char pad030[0x58 - 0x30];
    Component component;           // 0x58
};

struct Visitor
{
    float* total;
    void* argument;

    int lambda_cd295c8a_operator_call(const uint32_t* handle);
};

struct ReferencePtr
{
    Reference* pointer;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t* handle, ReferencePtr* reference);

int Visitor::lambda_cd295c8a_operator_call(const uint32_t* handle)
{
    ReferencePtr found;
    found.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &found);
    Reference* reference = found.pointer;
    if (reference)
    {
        float value = reference->component.GetValue(2, argument);
        *total += value < 0.0f ? -value : value;
        HandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return 1;
}
}   // namespace ns_lambda_cd295c8a_operator_call

// @f4 0x140211870
namespace ns_Workshop_RunBedChecks {
struct Object;
struct Local8;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local8
{
	char pad00[0x8];
};

extern unsigned char Workshop_PerformBedChecksG;
extern unsigned __int64 Workshop_WorkshopItemKeyword_pForm;
void ExtraDataList_ForEachLinkedRefChild_Workshop_RunBedChecksLinkedRefChildVisitor_BGSKeyword(unsigned __int64, void*, unsigned __int64);
void Workshop_RecalculateResources(Object*);

void Workshop_RunBedChecks(Object* apThis)
{
	Local8 kLocal8;
	if (apThis)
	{
	if (Workshop_PerformBedChecksG)
	{
	ExtraDataList_ForEachLinkedRefChild_Workshop_RunBedChecksLinkedRefChildVisitor_BGSKeyword(apThis->u100, &kLocal8, Workshop_WorkshopItemKeyword_pForm);
	Workshop_RecalculateResources(apThis);
	Workshop_PerformBedChecksG = 0;
	}
	}
}
}   // namespace ns_Workshop_RunBedChecks

// @f4 0x140211bf0
namespace ns_lambda_5fc654ea_operator_call {
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(uint64_t);
uint64_t Workshop_WorkshopCanShowRecipe(uint64_t, uint64_t);
uint64_t lambda_4835b2d0_operator_call(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
uint64_t BGSListForm_ForEachInList_lambda_42820167(uint64_t, uint64_t);

uint32_t lambda_5fc654ea_operator_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    struct LocalHelperState2 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState2 localState2;
    uint64_t localState3;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value121 = *reinterpret_cast<const uint64_t*>(value61);
    if (!((value121 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(value121 + 0x10)) >> 5)) & 1) != 0))) {
        localState3 = arg2;
        const uint64_t callResult431 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(value121);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(callResult431 + 0xc10);
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value581 = *reinterpret_cast<const uint64_t*>(value551);
        const uint64_t value661 = localState3;
        const uint64_t callResult751 = Workshop_WorkshopCanShowRecipe(value661, (value481 == value581) ? static_cast<uint64_t>(0) : value581);
        if (!(static_cast<uint8_t>(callResult751) == 0)) {
            const uint64_t value841 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            *reinterpret_cast<uint8_t*>(value841) = 1;
            const uint64_t value911 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
            const uint64_t value951 = localState3;
            localState1.value1 = value911;
            const uint64_t value1051 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
            localState1.value2 = value1051;
            const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(value951 + 0x60);
            if ((value1141 == 0) || ((*reinterpret_cast<const uint8_t*>(value1141 + 0x1a)) != 0x5e)) {
                lambda_4835b2d0_operator_call(reinterpret_cast<uintptr_t>(&localState1), value951, 0, 0, value1141);
            } else {
                localState2.value1 = reinterpret_cast<uintptr_t>(&localState1);
                localState2.value2 = reinterpret_cast<uintptr_t>(&localState3);
                BGSListForm_ForEachInList_lambda_42820167(value1141, reinterpret_cast<uintptr_t>(&localState2));
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_5fc654ea_operator_call

// @f4 0x140211ea0
namespace ns_lambda_42820167_operator_call {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FormRegistry;
struct FormOwner;
void lambda_4835b2d0_operator_call(FormRegistry* registry, FormOwner* owner, TESForm* typed, FormOwner* source, TESForm* other);

struct RegisterFormFunctor {
    uint32_t lambda_42820167_operator_call(TESForm* form);

    FormRegistry* registry;
    FormOwner** owner;
};

// Registers the form under the matching slot.
uint32_t RegisterFormFunctor::lambda_42820167_operator_call(TESForm* form) {
    if (form->formType == 4) {
        lambda_4835b2d0_operator_call(registry, *owner, form, *owner, 0);
    } else {
        lambda_4835b2d0_operator_call(registry, *owner, 0, *owner, form);
    }
    return 1;
}
}   // namespace ns_lambda_42820167_operator_call

// @f4 0x140211ef0
namespace ns_lambda_2225447f_operator_call {
struct TESForm;
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {};
extern const char *TESFullName_GetFullName_TESForm(TESForm *);
extern int BGSListForm_GetItemIndex(TESForm *, TESForm *);
struct BGSConstructibleObject {
  char recordData[0x60];
  TESForm *createdItem;
  struct BGSKeyword *benchKeyword;
  unsigned short numConstructed;
  unsigned short workshopPriority;
};
struct WorkshopMenuNode {
  TESForm *filterKeyword;
  WorkshopMenuNode *parent;
  WorkshopChildren children;
  BGSConstructibleObject *recipe, *sourceFormListRecipe;
  TESForm *form;

  void copyName(char (&buffer)[1024]) const {
    if (recipe) {
      const char *name = TESFullName_GetFullName_TESForm(recipe->createdItem);
      if (name && *name) {
        TESForm *item = recipe->createdItem;
        strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(item));
      }
    } else if (form)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(form));
    else if (filterKeyword)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(filterKeyword));
  }
};
int lambda_2225447f_operator_call(void *, const WorkshopMenuNode &left,
                  const WorkshopMenuNode &right) {
  TESForm *a =
      left.sourceFormListRecipe ? left.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      right.sourceFormListRecipe ? right.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = right.sourceFormListRecipe->workshopPriority,
                     x = left.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *first = TESFullName_GetFullName_TESForm(a);
        const char *second = TESFullName_GetFullName_TESForm(b);
        if (!first || !*first)
          return -1;
        if (!second || !*second)
          return 1;
        comparison = strcmp(first, second);
      }
    } else {
      unsigned short x = left.recipe->workshopPriority,
                     y = right.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = BGSListForm_GetItemIndex(a, left.form);
    int y = BGSListForm_GetItemIndex(b, right.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (left.recipe && right.recipe) {
    unsigned x = left.recipe->workshopPriority,
             y = right.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char first[1024] = "\0";
  left.copyName(first);
  char second[1024] = "\0";
  right.copyName(second);
  return strncmp(first, second, sizeof(first));
}
}   // namespace ns_lambda_2225447f_operator_call

// @f4 0x1402130f0
namespace ns_Workshop_CanScrapPlacementRef_TESObjectREFR_TESObjectREFR_bool {
struct Entity;
extern bool Workshop_MultiSelect;

bool Workshop_IsReferenceWithinBuildableArea(Entity* entity);
bool Workshop_IsActiveEditItem(Entity* entity);
bool Workshop_WorkshopCanScrapRef(Entity* entity, bool includeDisabled);
bool Workshop_WorkshopCanSelectRef(Entity* entity);

bool Workshop_CanScrapPlacementRef(Entity* source, Entity* candidate, bool applyExtraFilter)
{
    if (source && !Workshop_MultiSelect && candidate
        && (Workshop_IsReferenceWithinBuildableArea(source) || Workshop_IsActiveEditItem(candidate))
        && Workshop_WorkshopCanScrapRef(candidate, false))
    {
        if (!applyExtraFilter || !Workshop_WorkshopCanSelectRef(candidate))
            return true;
    }
    return false;
}
}   // namespace ns_Workshop_CanScrapPlacementRef_TESObjectREFR_TESObjectREFR_bool

// @f4 0x140213720
namespace ns_Workshop_CanStoreRef {
class BGSKeyword;
class TESForm;

class TESBoundObject {
public:
  char header[0x14];
  unsigned formID;
};

class TESObjectREFR {
public:
  struct Methods {
    void *before[0xc0];
    bool (*IsDead)(const TESObjectREFR *, bool);
  };
  Methods *vtbl;
  char formFields[0x8];
  unsigned formFlags;
  unsigned formID;
  char pad18[2];
  unsigned char formType;
  char pad1b[0xe0 - 0x1b];
  TESBoundObject *objectReference;
  bool IsDestroyed() const { return (formFlags >> 23) & 1; }
  bool IsDead(bool abNotEssential) const { return vtbl->IsDead(this, abNotEssential); }
  bool IsSpline() const;
};

extern TESBoundObject *TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR *self);

static __forceinline TESBoundObject *GetObjectReference(const TESObjectREFR &arRef) {
  if ((arRef.formType == 0x41 ? &arRef : 0) != 0)
    return TESObjectREFR_GetOriginalObjectReference(&arRef);
  return arRef.objectReference;
}

struct ConditionCheckParams {
  char data[0x70];
  ConditionCheckParams(TESObjectREFR *apActionRef, TESObjectREFR *apTargetRef, const TESForm *apForm);
};

class TESCondition {
public:
  void *head;
  bool IsTrueForAllButFunction(ConditionCheckParams &aParamData, unsigned aiFunction) const;
};

template <int T> class BGSTypedKeywordValueArray {
public:
  bool HasKeyword(BGSKeyword *apKeyword) const;
};

class BGSConstructibleObject {
public:
  char header[0x58];
  TESCondition conditions;
  char pad60[0x78 - 0x60];
  BGSTypedKeywordValueArray<9> keywords;
};

namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}

struct FormIDEntry {
  unsigned key;
  FormIDEntry *next;
};

struct FormIDSet {
  void *header;
  unsigned flags;
  unsigned capacity;
  unsigned freeCount;
  unsigned freeIdx;
  FormIDEntry *sentinel;
  void *allocator;
  FormIDEntry *entries;
  __forceinline bool Contains(unsigned key) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    if (entries) {
      FormIDEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key)
            return true;
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return false;
  }
};

extern TESObjectREFR *pPlayer_2;
extern BGSKeyword *WorkshopAlwaysShowIcon_pForm;
extern FormIDSet Workshop_BuildableItemsMap;

namespace Workshop {
bool IsActiveExplosive(TESObjectREFR &arRef);
BGSConstructibleObject *GetRecipe(unsigned aFormID);
bool IsInventoryItem(const TESObjectREFR &arRefr);
bool IsWorkshopItem(const TESObjectREFR &arRefr);
bool CanStoreRef(TESObjectREFR &arRef);
}

// src: PC_PDB_2019 0x140213720
bool Workshop::CanStoreRef(TESObjectREFR &arRef) {
  bool bExplosive = IsActiveExplosive(arRef);
  BGSConstructibleObject *pRecipe = GetRecipe(GetObjectReference(arRef)->formID);
  ConditionCheckParams params(pPlayer_2, pPlayer_2, 0);
  bool bScrappable = !pRecipe || pRecipe->conditions.IsTrueForAllButFunction(params, 0x12b3) ||
                     pRecipe->keywords.HasKeyword(WorkshopAlwaysShowIcon_pForm);
  bool bDead = arRef.IsDestroyed() || arRef.IsDead(false);
  return !bExplosive && !bDead && bScrappable &&
         (IsInventoryItem(arRef) || Workshop_BuildableItemsMap.Contains(GetObjectReference(arRef)->formID) ||
          (arRef.IsSpline() && IsWorkshopItem(arRef)));
}
}   // namespace ns_Workshop_CanStoreRef

// @f4 0x1402138c0
namespace ns_lambda_74f91fcb_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Target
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
    virtual const char* GetName();
};

struct Request
{
    Target* target;   // 0x00
    uint32_t count;             // 0x08
};

extern bool Workshop_bWorkshopShowItemsUsedMessage_uValue_str;
extern const char* Workshop_sWorkshopItemsUsed_uValue_str;
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;

void SendHUDMessage_ShowHUDMessage(const char* text, int a, bool b, bool c);
void Workshop_RemoveItemFromWorkshopContainers(Target* target, int64_t value);

int lambda_74f91fcb_operator_call(void* unused, Request* req)
{
    if (Workshop_bWorkshopShowItemsUsedMessage_uValue_str) {
        const char* prefix = Workshop_sWorkshopItemsUsed_uValue_str;
        if (prefix && *prefix) {
            char text[0x104];
            FormatTextBuffer(text, sizeof(text), "%s %s %u", prefix, req->target->GetName(), req->count);
            SendHUDMessage_ShowHUDMessage(text, 0, true, true);
        }
    }
    float seconds = (float)req->count * Workshop_fWorkshopRepairComponentMult_uValue_str;
    float minimum = 1.0f;
    if (seconds >= minimum)
        minimum = seconds;
    Workshop_RemoveItemFromWorkshopContainers(req->target, (int64_t)minimum);
    return 1;
}
}   // namespace ns_lambda_74f91fcb_operator_call

// @f4 0x140213e10
namespace ns_lambda_c8d4f21b_operator_call {
class TESForm;

extern "C" __declspec(dllimport) int strcat_s(char* dst, size_t size, const char* src);

int BSsprintf_char_u_int64_char(char* apBuffer, size_t aSize, const char* apFormat, ...);   // BSsprintf
const char* TESFullName_GetFullName_TESForm(const TESForm* apForm);                              // TESFullName::GetFullName

extern const char string_102[];
extern float real_3f800000;
extern float Workshop_fWorkshopRepairComponentMult_uValue_str;

struct WorkshopLambda
{
    const bool* pHideCount;
    char* pText;

    int lambda_c8d4f21b_operator_call(TESForm* apForm, unsigned int auiCount) const;
};

// src: PC_PDB_2019 0x140213e10
int WorkshopLambda::lambda_c8d4f21b_operator_call(TESForm* apForm, unsigned int auiCount) const
{
    if (apForm && auiCount)
    {
        uint32_t count;
        if (*pHideCount)
            count = 0;
        else
        {
            float scaled = (float)auiCount * Workshop_fWorkshopRepairComponentMult_uValue_str;
            float value = real_3f800000;
            if (scaled >= value)
                value = scaled;
            count = (uint32_t)value;
        }
        char cbuffer[0x100];
        BSsprintf_char_u_int64_char(cbuffer, 0x100, string_102, TESFullName_GetFullName_TESForm(apForm), count);
        strcat_s(pText, 0x400, cbuffer);
    }
    return 1;
}
}   // namespace ns_lambda_c8d4f21b_operator_call

// @f4 0x140213ee0
namespace ns_lambda_6ce5cb09_operator_call {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual bool IsBoundObject() const;    // 46
    virtual bool IsObject() const;         // 47
    virtual bool IsMagicItem() const;      // 48
    virtual bool IsWater() const;          // 49

    uint64_t sourceFiles;   // 08
    uint32_t formFlags;     // 10
    uint32_t formID;        // 14
    uint16_t inGameFormFlags;  // 18
    uint8_t formType;       // 1a
};

// src: PC_PDB_2019 (TESBoundObject)
class TESBoundObject : public TESForm
{
};

// src: PC_PDB_2019 (BGSComponent, form type 8 = CMPO)
class BGSComponent : public TESBoundObject
{
};

// src: PC_PDB_2019 (TESObjectREFR, reduced)
class TESObjectREFR
{
public:
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
    uint32_t GetComponentItemCount(BGSComponent* apComponent, bool abIncludeScrap) const;
};

// src: PC_PDB_2019 (TESFullName)
class TESFullName
{
public:
    static const char* GetFullName(const TESForm* apForm);
};

// src: PC_PDB_2019 (FormatTextBuffer)
int FormatTextBuffer(char* apBuffer, size_t auiSize, const char* apFormat, ...);

extern const float Workshop_fWorkshopRepairComponentMult_uValue_str;   // required-count scale
extern const float real_3f800000;   // minimum required count
extern const char string_103[];  // "name: have/need" line format

// src: PC_PDB_2019 (the Workshop.cpp lambda that appends one "have/need" line per required item)
struct WorkshopRequirementLineFunctor
{
    TESObjectREFR** ppContainer;    // 00
    char* pText;                    // 08

    // src: PC_PDB_2019 0x140213ee0 (<lambda_6ce5cb09dd1a0b48004079e4ef2cf62c>::operator())
    BSContainer::ForEachResult lambda_6ce5cb09_operator_call(TESBoundObject* apObject, uint32_t auiRequired) const;
};

BSContainer::ForEachResult WorkshopRequirementLineFunctor::lambda_6ce5cb09_operator_call(TESBoundObject* apObject, uint32_t auiRequired) const
{
    if (apObject && auiRequired) {
        float fRequired = auiRequired * Workshop_fWorkshopRepairComponentMult_uValue_str;
        float fMin = real_3f800000;
        if (fRequired >= fMin)
            fMin = fRequired;
        uint32_t uiRequired = (uint32_t)fMin;
        uint32_t uiCount = 0;
        if (apObject->IsBoundObject()) {
            const TESObjectREFR* pContainer = *ppContainer;
            uiCount = pContainer->GetInventoryObjectCount(apObject);
        }
        if (apObject->formType == 8)
            uiCount += (*ppContainer)->GetComponentItemCount(static_cast<BGSComponent*>(apObject), true);
        char cbuffer[256];
        FormatTextBuffer(cbuffer, 256, string_103, TESFullName::GetFullName(apObject), uiCount, uiRequired);
        strcat_s(pText, 1024, cbuffer);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_6ce5cb09_operator_call

// @f4 0x140213fe0
namespace ns_Workshop_SetPowerConnectionType {
extern int32_t Workshop_CurrentPowerConnectionType; // current value
extern int32_t BSUntypedPointerHandle_21_5_hNull;

// The change notification.
struct Message
{
    int32_t value;  // 0x00
    uint8_t unk04;  // 0x04
    uint8_t unk05;  // 0x05
    uint8_t notify; // 0x06
};

void* Workshop_QSource_PickRefUpdateEvent();
void  BSTEventSource_PickRefUpdateEvent_Notify(void* target, Message* message);

// Sets the value and sends a notification when it changed.
void Workshop_SetPowerConnectionType(int32_t value)
{
    int32_t old = Workshop_CurrentPowerConnectionType;
    Workshop_CurrentPowerConnectionType = value;
    if (value != old)
    {
        Message message;
        message.value = BSUntypedPointerHandle_21_5_hNull;
        message.unk04 = 0;
        message.unk05 = 0;
        message.notify = 1;
        BSTEventSource_PickRefUpdateEvent_Notify(Workshop_QSource_PickRefUpdateEvent(), &message);
    }
}
}   // namespace ns_Workshop_SetPowerConnectionType

// @f4 0x140214030
namespace ns_Workshop_IsMatchingMaterial {
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
class TESForm : public BaseFormComponent {
public:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

enum FormType { kFormList = 0x5e, kMaterialType = 0x66 };
class BGSMaterialType : public TESForm {
public:
    static BGSMaterialType* GetMaterialFromID(unsigned int id);
    bool IsDescendant(const BGSMaterialType* parent) const;
};
namespace Workshop { struct MatchMaterial; }
class BGSListForm : public TESForm {
public:
    // Walk the list in order, stopping when the visitor finds a match.
    void ForEachInList(const Workshop::MatchMaterial& visit);
};
class BGSDefaultObject : public TESForm {
public:
    TESForm* form;
};

namespace Workshop {
struct MatchMaterial {
    bool& matched;
    BGSMaterialType*& material;

    bool operator()(const TESForm* entry) const
    {
        const BGSMaterialType* parent = entry && entry->formType == kMaterialType ?
            static_cast<const BGSMaterialType*>(entry) : 0;
        matched = material->IsDescendant(parent);
        return !matched;
    }
};

// src: PC_PDB_2019 0x140214030
bool IsMatchingMaterial(unsigned int materialID, const BGSDefaultObject& defaultObject)
{
    bool matched = false;
    BGSMaterialType* material = BGSMaterialType::GetMaterialFromID(materialID);
    if (defaultObject.form && material) {
        if (defaultObject.form->formType == kFormList) {
            MatchMaterial visit = { matched, material };
            static_cast<BGSListForm*>(defaultObject.form)->ForEachInList(visit);
        } else {
            TESForm* form = defaultObject.form;
            return material->IsDescendant(form->formType == kMaterialType ? static_cast<BGSMaterialType*>(form) : 0);
        }
    }
    return matched;
}
}
}   // namespace ns_Workshop_IsMatchingMaterial

// @f4 0x1402140d0
namespace ns_lambda_eeac59fc_operator_call {
struct Form
{
    char pad00[0x1a];
    uint8_t type;       // 0x1a
};

struct Target
{
    bool BGSMaterialType_IsDescendant(Form* form);
};

struct Closure
{
    bool* result;                   // 0x00
    Target** target;      // 0x08

    int lambda_eeac59fc_operator_call(Form* form);
};

int Closure::lambda_eeac59fc_operator_call(Form* form)
{
    Form* typed = form && form->type == 0x66 ? form : 0;
    *result = (*target)->BGSMaterialType_IsDescendant(typed);
    return *result == 0;
}
}   // namespace ns_lambda_eeac59fc_operator_call

// @f4 0x140214120
namespace ns_Workshop_SkipHit {
class hknpBSWorld;
struct hknpCollisionResult;

extern void* TESObjectREFR_pPlayerRefr;
TESObjectREFR* TESHavokUtilities_FindBodyIdRef(const hknpBSWorld&, uint32_t);
bool Workshop_IsMovingStackedItem(TESObjectREFR&);

bool Workshop_SkipHit(const hknpBSWorld& arWorld, const hknpCollisionResult& arHit, bool aHitActors, TESObjectREFR** apHitReference)
{
    const uint8_t* hitBytes = (const uint8_t*)&arHit;
    uint32_t typeA = *(const uint32_t*)(hitBytes + 0x34);
    uint32_t typeB = *(const uint32_t*)(hitBytes + 0x4c);
    TESObjectREFR** hitReferenceOut = apHitReference;
    bool result = true;

    if (!aHitActors)
    {
        std::atomic_signal_fence(std::memory_order_seq_cst);
        typeA &= 0x7f;
        if (typeA == 8 ||
            (uint32_t)(typeA - 0x20) <= 1 ||
            ((typeA - 0x16) & 0xfffffff7) == 0)
        {
            goto Done;
        }

        typeB &= 0x7f;
        if (typeB == 8 ||
            (uint32_t)(typeB - 0x20) <= 1 ||
            ((typeB - 0x16) & 0xfffffff7) == 0)
        {
            goto Done;
        }
    }

    {
        uint32_t bodyId = *(const uint32_t*)(hitBytes + 0x40);
        TESObjectREFR* hitReference = TESHavokUtilities_FindBodyIdRef(arWorld, bodyId);

        if (hitReferenceOut != 0)
        {
            *hitReferenceOut = hitReference;
        }

        if (hitReference != 0)
        {
            TESForm* baseForm = *(TESForm**)((uint8_t*)hitReference + 0xe0);
            uint32_t formType = baseForm->cFormType;
            {
                uint32_t& formType_in1 = formType;
                TESObjectREFR* hitReference_in1 = hitReference;
                bool& result_in1 = result;
                formType_in1 += (uint32_t)-0x27;

                if ((formType_in1 & 0xfffffffd) != 0)
                {
                    if (Workshop_IsMovingStackedItem(*hitReference_in1) ||
                        hitReference_in1 == TESObjectREFR_pPlayerRefr)
                    {
                        result_in1 = true;
                }
                else
                {
                    result_in1 = false;
                    }
                }
            }
        }
        else
        {
            result = false;
        }
    }

Done:
    return result;
}
}   // namespace ns_Workshop_SkipHit

// @f4 0x140214220
namespace ns_lambda_f4853aa7_operator_call {
struct Obj;
int* bhkNPCollisionObject_GetBodyId(Obj* obj, int* out);

class ChunkedQueue
{
public:
    uint32_t* AddEntry();
};

struct Owner
{
    char pad00[0x90];
    ChunkedQueue queue;    // 0x90
};

struct Sink
{
    Owner* owner;

    int lambda_f4853aa7_operator_call(Obj* obj);
};

int Sink::lambda_f4853aa7_operator_call(Obj* obj)
{
    if (obj)
    {
        int status;
        int* value = bhkNPCollisionObject_GetBodyId(obj, &status);
        uint32_t* entry = owner->queue.AddEntry();
        if (entry)
            *entry = *value;
    }
    return 0;
}
}   // namespace ns_lambda_f4853aa7_operator_call

// @f4 0x140214e10
namespace ns_Workshop_CheckSplineConnectionDistance {
struct Point3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08
	float pad0C;  // 0C
};

struct Object;

void SplineUtils_GetSplineSnapPointLocation(Object* a_object, void* a_arg, Point3& a_position);  // position

extern float fWorkshopWireMaxLength_uValue_str;  // range

bool Workshop_CheckSplineConnectionDistance(Object* a_lhs, Object* a_rhs)
{
	Point3 lhs;
	SplineUtils_GetSplineSnapPointLocation(a_lhs, 0, lhs);
	Point3 rhs;
	SplineUtils_GetSplineSnapPointLocation(a_rhs, 0, rhs);
	float dx = lhs.x - rhs.x;
	float dy = lhs.y - rhs.y;
	float dz = lhs.z - rhs.z;
	float distanceSq = dx * dx + dy * dy + dz * dz;
	return distanceSq <= fWorkshopWireMaxLength_uValue_str * fWorkshopWireMaxLength_uValue_str;
}
}   // namespace ns_Workshop_CheckSplineConnectionDistance

// @f4 0x140214f60
namespace ns_lambda_67ebf12b_operator_call {
void TESObjectCELL_ForEachReference_lambda_d1f6400f(void*, void*);

int lambda_67ebf12b_operator_call(void* apArg1, void* apArg2)
{
    TESObjectCELL_ForEachReference_lambda_d1f6400f(apArg2, *(void**)apArg1);
    return 1;
}
}   // namespace ns_lambda_67ebf12b_operator_call

// @f4 0x140214fa0
namespace ns_lambda_f87b9cb6_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void* ExtraDataList_GetOwnerAsRef(const void* extraData);
extern "C" void SetHightlightedItem_NiAVObject(void* self);
extern "C" void* Workshop_WorkshopItemKeyword_pForm;

struct Cls {
    uint8_t unk00[8];
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Extra {
    uint8_t unk00[0x100];
    void* unk100;
};

extern "C" int lambda_f87b9cb6_operator_call(void** self, Cls* obj)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&obj->unk00[8], &result);
    void* ptr = result;
    if (ptr != nullptr) {
        if (*reinterpret_cast<void**>(obj) == Workshop_WorkshopItemKeyword_pForm) {
            Extra* extra = reinterpret_cast<Extra*>(ptr);
            void* resolved = ExtraDataList_GetOwnerAsRef(extra->unk100);
            if (*self == resolved) {
                void** vtbl = *reinterpret_cast<void***>(ptr);
                void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x8c])(ptr);
                if (r != nullptr) {
                    SetHightlightedItem_NiAVObject(r);
                }
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl2 = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_lambda_f87b9cb6_operator_call

// @f4 0x140215210
namespace ns_Workshop_GetNavcutCollisionLayer {
// The engine string used as the lookup key.  src: reasoned name (BSFixedString)
struct BSFixedString
{
    void* data;   // 0x00

    BSFixedString(const char* text);
    ~BSFixedString();
};

// The cached lookup result and the manager that resolves the key.
extern "C" int layer_Workshop;
extern "C" void* BSTSingletonSDMBase_pinstanceS_53;

// Looks the key up and stores the resolved value in the cache.
extern "C" bool bhkCollisionFilter_FindLayerByName(void* manager, BSFixedString* key, int* result);

// Returns the cached "L_NAVCUT" value, resolving it on first use.
extern "C" bool Workshop_GetNavcutCollisionLayer(int* result)
{
    if (layer_Workshop == 0)
    {
        void* manager = BSTSingletonSDMBase_pinstanceS_53;
        bool found = bhkCollisionFilter_FindLayerByName(manager, &BSFixedString("L_NAVCUT"), &layer_Workshop);
        if (found)
            *result = layer_Workshop;
    }
    else
    {
        *result = layer_Workshop;
    }
    return layer_Workshop != 0;
}
}   // namespace ns_Workshop_GetNavcutCollisionLayer

// @f4 0x140216b10
namespace ns_lambda_e42b014b_operator_call {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

extern uint64_t bhkNPCollisionObject_GetBody(uint64_t);

uint64_t lambda_e42b014b_operator_call(uint64_t *argument1,int64_t argument2)
{
  int64_t value1;

  if (((argument2 == 0) || (value1 = bhkNPCollisionObject_GetBody((uint64_t)(argument2)), !value1)) ||
     (value1 = bhkNPCollisionObject_GetBody((uint64_t)(argument2)), ((*(uint32_t *)(value1 + 0x44) & 0x7f) - 2) != 0)) {
    ++*(int *)*argument1;
    return 0;
  }
  return 0;
}
}   // namespace ns_lambda_e42b014b_operator_call

// @f4 0x140216e90
namespace ns_Workshop_GetDefaultWaterMaterialID {
extern uint32_t uicrc_Workshop;
extern uint32_t S150_Workshop;

uint32_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, uint32_t, int);

uint32_t Workshop_GetDefaultWaterMaterialID()
{
    if ((S150_Workshop & 1) == 0) {
        S150_Workshop |= 1;
        uicrc_Workshop = BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uicrc_Workshop, "Water", 1, 0);
    }
    return uicrc_Workshop;
}
}   // namespace ns_Workshop_GetDefaultWaterMaterialID

// @f4 0x140217250
namespace ns_Workshop_InitAssignmentCategoryActorValuePointers {
struct Singleton
{
    char pad000[0x358];
    void* first;                // 0x358
    char pad360[0x368 - 0x360];
    void* second;               // 0x368
};

Singleton* BSTSingletonImplicit_ActorValue_QInstance();

extern void* Workshop_ppAssignmentCategoryActorValueFormsA_1;
extern void* Workshop_ppAssignmentCategoryActorValueFormsA_2;

// Caches two pointers from the singleton in globals.
void Workshop_InitAssignmentCategoryActorValuePointers()
{
    Workshop_ppAssignmentCategoryActorValueFormsA_1 = BSTSingletonImplicit_ActorValue_QInstance()->first;
    Workshop_ppAssignmentCategoryActorValueFormsA_2 = BSTSingletonImplicit_ActorValue_QInstance()->second;
}
}   // namespace ns_Workshop_InitAssignmentCategoryActorValuePointers

// @f4 0x140217550
namespace ns_Workshop_SetBuildableAreaVisible {
struct Object;
struct Local18;

struct Object
{
	char pad00[0x100];
	unsigned __int64 u100;
};

struct Local18
{
	void* p0;
};

extern unsigned __int64 Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
void ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(unsigned __int64, void*, unsigned __int64);

void Workshop_SetBuildableAreaVisible(Object* apThis, unsigned char auiArg1)
{
	Local18 kLocal18;
	unsigned __int64 v0 = Workshop_WorkshopLinkedBuildAreaEdgeKeyword_pForm;
	if (v0)
	{
	unsigned __int64 v1 = apThis->u100;
	kLocal18.p0 = &auiArg1;
	ExtraDataList_ForEachLinkedRefChild_lambda_7de2ebf9(v1, &kLocal18, v0);
	}
}
}   // namespace ns_Workshop_SetBuildableAreaVisible

// @f4 0x1402175a0
namespace ns_lambda_7de2ebf9_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void TESObjectREFR_Enable(void* self, bool flag);

struct Cls {
    uint8_t* unk00;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_7de2ebf9_operator_call(Cls* self, void* arg)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arg, &result);
    void* rbx = result;
    if (rbx != nullptr) {
        uint8_t* rax = self->unk00;
        if (*rax != 0) {
            TESObjectREFR_Enable(rbx, true);
        } else {
            void** vtbl = *reinterpret_cast<void***>(rbx);
            reinterpret_cast<void(*)(void*)>(vtbl[0xb0])(rbx);
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_lambda_7de2ebf9_operator_call

// @f4 0x140217620
namespace ns_Workshop_CreatePhysicsForScrappableWorkshopReferences {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t unk40;
    uint8_t kind;
};

struct Table
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
};

struct Global
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Table* table;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Item* handler;
};

extern "C" Global* tes_2;

int TESObjectCELL_ForEachReference_lambda_e6d372fb(Item* item, void** target);
Item** GridCellArray_Get(Table* table, uint32_t outer, uint32_t inner);
Item* TES_GetSkyCell(Global* global);

void Workshop_CreatePhysicsForScrappableWorkshopReferences(void* target)
{
    Global* global = tes_2;
    void* slot = target;
    if (global->handler != 0)
    {
        TESObjectCELL_ForEachReference_lambda_e6d372fb(global->handler, &slot);
        return;
    }

    Table* table = global->table;
    int result = 1;
    uint32_t outer = 0;
    for (; outer < table->count; ++outer)
    {
        if (result != 1)
            break;
        for (uint32_t inner = 0; inner < table->count; ++inner)
        {
            if (result != 1)
                break;
            Item* item = *GridCellArray_Get(table, outer, inner);
            if (item != 0 && item->kind == 8)
                result = TESObjectCELL_ForEachReference_lambda_e6d372fb(item, &slot);
        }
    }
    if (result != 1)
        return;

    Item* item = TES_GetSkyCell(global);
    if (item != 0 && item->kind == 8)
        TESObjectCELL_ForEachReference_lambda_e6d372fb(item, &slot);
}
}   // namespace ns_Workshop_CreatePhysicsForScrappableWorkshopReferences

// @f4 0x140217bf0
namespace ns_Workshop_RemovePhysicsForScrappableWorkshopReferences {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int Workshop_CreatedPhysicsA_part;
extern void* Workshop_CreatedPhysicsA;
void BSTArray_ForEach_lambda_b5da8133(void*, void*);
void BSTArrayHeapAllocator_Deallocate(void*);

void Workshop_RemovePhysicsForScrappableWorkshopReferences()
{
    char tmp;
    BSTArray_ForEach_lambda_b5da8133(&Workshop_CreatedPhysicsA, &tmp);
    Object* value10 = (Object*)Workshop_CreatedPhysicsA;
    if (Workshop_CreatedPhysicsA != 0)
    {
        Object* value8 = (Object*)Workshop_CreatedPhysicsA;
        if (Workshop_CreatedPhysicsA_part != 0)
        {
            int value2 = Workshop_CreatedPhysicsA_part;
            void* value3 = Workshop_CreatedPhysicsA;
            Object* cur = (Object*)value3;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    Object2* value6 = cur->m0;
                    long count0 = _InterlockedDecrement((long*)&cur->m0->m8);
                    if (count0 == 0)
                    {
                        value6->vf1();
                    }
                }
                cur = (Object*)((uint8_t*)cur + 0x8);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value8 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(&Workshop_CreatedPhysicsA);
        Workshop_CreatedPhysicsA_part = 0;
        value10 = value8;
    }
}
}   // namespace ns_Workshop_RemovePhysicsForScrappableWorkshopReferences

// @f4 0x140217c70
namespace ns_lambda_b5da8133_operator_call {
extern "C" long _InterlockedDecrement(volatile long* addend);

struct NiAVObject;

// Refcounted object held by an NiPointer slot in a scene graph object.
struct CollisionObject {
    void** vtable;               // 0x00
    long refCount;               // 0x08
    NiAVObject* m_pkSceneObject; // 0x10
};

struct NiAVObject {
    void** vtable; // 0x00
    char pad08[0xF8];
    CollisionObject* m_spCollisionObject; // 0x100
};

struct BhkNPCollisionObject {
    void** vtable; // 0x00
    char pad08[8];
    NiAVObject* m_pkSceneObject; // 0x10
};

void bhkNPCollisionObject_ReleaseSystemInstance(BhkNPCollisionObject* collision);

// src: PDB 1.10.155 -- <lambda_b5da813330e64efcd03d6070dc13b667>::operator()
__int64 lambda_b5da8133_operator_call(void* apLambda, BhkNPCollisionObject** a2)
{
    ((void (*)(BhkNPCollisionObject*))(*a2)->vtable[47])(*a2);

    bhkNPCollisionObject_ReleaseSystemInstance(*a2);

    NiAVObject* sceneObject = (*a2)->m_pkSceneObject;
    if (sceneObject != nullptr)
    {
        CollisionObject* collisionObject = sceneObject->m_spCollisionObject;
        if (collisionObject != nullptr)
        {
            sceneObject->m_spCollisionObject = nullptr;
            if (_InterlockedDecrement(&collisionObject->refCount) == 0)
                ((void (*)(CollisionObject*))collisionObject->vtable[1])(collisionObject);
        }

        CollisionObject* currentCollision = sceneObject->m_spCollisionObject;
        if (currentCollision != nullptr && currentCollision->m_pkSceneObject != sceneObject)
            ((void (*)(CollisionObject*, NiAVObject*))currentCollision->vtable[40])(currentCollision,
                                                                                    sceneObject);

        ((void (*)(BhkNPCollisionObject*, void*))(*a2)->vtable[40])(*a2, nullptr);
    }
    return 1;
}
}   // namespace ns_lambda_b5da8133_operator_call

// @f4 0x140217d30
namespace ns_Workshop_ForceCloseWorkshop {
struct Params_Workshop_Update
{
    float a[3];             // 0x00
    float b[3];             // 0x0c
    float scale;            // 0x18
    uint32_t pad1c;
    void* ref;              // 0x20
    void* extra;            // 0x28
    ~Params_Workshop_Update() throw();
};

class Actor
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
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void Apply(Params_Workshop_Update* params, float* b, void* unused) throw();
    char pad[0xb8 - 8];
    void* ref;              // 0xb8
    char padc0[8];
    float scale;            // 0xc8
};

void* TESObjectREFR_GetWorldSpace(void* actor) throw();

extern Actor* pPlayer_2;
extern uint8_t Workshop_ExitSignaled;
extern uint8_t Workshop_AllowReentryOnExit;
extern const float NiPoint3_ZERO_2;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern const float NiPoint3_UNIT_Y;
extern const float NiPoint3_UNIT_Y_y;
extern const float NiPoint3_UNIT_Y_z;

void Workshop_ForceCloseWorkshop() throw()
{
    Actor* actor = pPlayer_2;
    Workshop_ExitSignaled = 1;
    Workshop_AllowReentryOnExit = 0;
    Params_Workshop_Update p;
    p.a[0] = NiPoint3_ZERO_2;
    p.a[1] = NiPoint3_ZERO_y;
    p.a[2] = NiPoint3_ZERO_z;
    p.b[0] = NiPoint3_UNIT_Y;
    p.b[1] = NiPoint3_UNIT_Y_y;
    p.b[2] = NiPoint3_UNIT_Y_z;
    p.scale = actor->scale;
    p.ref = actor->ref;
    p.extra = TESObjectREFR_GetWorldSpace(actor);
    actor->Apply(&p, p.b, 0);
}
}   // namespace ns_Workshop_ForceCloseWorkshop

// @f4 0x140218210
namespace ns_Workshop_UpdateItemZRot {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_hSnappedReference;
extern unsigned int Workshop_SnapCandidateCount;
extern int Workshop_CurrentSnapCandidate;
extern bool Workshop_bRotateOutsideUpdate;
extern bool Workshop_bSnapMode;
extern float Workshop_fItemRotationSpeed_uValue_str;
extern float DEG_TO_RAD_Workshop;
extern float Workshop_fItemZRotation;
extern float Workshop_fItemZRotDelta;
extern float DEG_360_Workshop;

float fmodf_2(float value, float divisor);

// Steps the selection index when a list is active, otherwise rotates the angle by the
// scaled input amount and wraps it into [0, DEG_360_Workshop).
void Workshop_UpdateItemZRot(bool positive, float amount, bool stepped)
{
    if (Workshop_hSnappedReference != BSUntypedPointerHandle_21_5_hNull) {
        unsigned int count = Workshop_SnapCandidateCount;
        if (count > 1) {
            if (stepped) {
                int index = Workshop_CurrentSnapCandidate + (positive ? 1 : -1);
                if (index < 0) {
                    Workshop_bRotateOutsideUpdate = false;
                    Workshop_CurrentSnapCandidate = count - 1;
                    return;
                }
                Workshop_CurrentSnapCandidate = index < (int)count ? index : 0;
            }
            Workshop_bRotateOutsideUpdate = false;
            return;
        }
    }

    if (amount > 1.0f) {
        amount = 1.0f;
    } else if (!(amount >= 0.0f)) {
        amount = 0.0f;
    }
    if (Workshop_bSnapMode) {
        amount = 1.0f;
    }

    float speed = DEG_TO_RAD_Workshop * Workshop_fItemRotationSpeed_uValue_str;
    if (!positive) {
        speed = -speed;
    }
    float delta = speed * amount;
    Workshop_fItemZRotDelta = delta;

    float angle = fmodf_2(Workshop_fItemZRotation + delta, DEG_360_Workshop);
    if (!(angle >= 0.0f)) {
        angle += DEG_360_Workshop;
    }
    Workshop_fItemZRotation = angle;
    Workshop_bRotateOutsideUpdate = true;
}
}   // namespace ns_Workshop_UpdateItemZRot

// @f4 0x1402186d0
namespace ns_lambda_de8d0b38_operator_call {
extern "C" {
    void PowerUtils_PowerGrid_GatherCurrentlyPowered(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t lambda_de8d0b38_operator_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        PowerUtils_PowerGrid_GatherCurrentlyPowered(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace ns_lambda_de8d0b38_operator_call

// @f4 0x140218710
namespace ns_lambda_fe03292a_operator_call {
extern "C" {
    void PowerUtils_PowerGrid_GatherAndCachePowered(void* param_rcx, void* param_rdx);
}

struct TargetObject {
    void* unk_field_0;
};

int32_t lambda_fe03292a_operator_call(TargetObject* self, void* value) {
    if (value != nullptr) {
        PowerUtils_PowerGrid_GatherAndCachePowered(value, self->unk_field_0);
    }

    return 1;
}
}   // namespace ns_lambda_fe03292a_operator_call

// @f4 0x140218fd0
namespace ns_lambda_9ba8b5ee_operator_call {
struct CommandContext;
struct Form
{
    typedef const char* (*GetNameMethod)(Form* form);

    const char* GetName()
    {
        return reinterpret_cast<GetNameMethod>(methods[58])(this);
    }

    const void* const* methods;
};

struct FormCommand
{
    Form* form;
    uint32_t value;
};

extern bool Workshop_bWorkshopShowItemsUsedMessage_uValue_str;
extern const char* Workshop_sWorkshopItemsUsed_uValue_str;

int BSsprintf_char_u_int64_char(char* buffer, size_t capacity, const char* format, ...);
void SendHUDMessage_ShowHUDMessage(const char* command, void* target, bool silent, bool immediate);
void Workshop_RemoveItemFromWorkshopContainers(Form* form, uint32_t value);

int lambda_9ba8b5ee_operator_call(CommandContext* context, FormCommand* request)
{
    if (Workshop_bWorkshopShowItemsUsedMessage_uValue_str)
    {
        const char* commandName = Workshop_sWorkshopItemsUsed_uValue_str;
        if (commandName && commandName[0])
        {
            char command[260];
            BSsprintf_char_u_int64_char(command, sizeof(command), "%s %s %u",
                          commandName, request->form->GetName(), request->value);
            SendHUDMessage_ShowHUDMessage(command, 0, true, true);
        }
    }
    Workshop_RemoveItemFromWorkshopContainers(request->form, request->value);
    return 1;
}
}   // namespace ns_lambda_9ba8b5ee_operator_call

// @f4 0x14021a8d0
namespace ns_lambda_c8f80208_operator_call {
extern "C" void BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(void* arg1, void* arg2, void* arg3);

int lambda_c8f80208_operator_call(void* self, void* arg) {
    BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(*(void**)self, &arg, &arg);
    return 1;
}
}   // namespace ns_lambda_c8f80208_operator_call

// @f4 0x14021a910
namespace ns_lambda_0dd64cbf_operator_call {
extern "C" void BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(void* self, void* ptr);

extern "C" int lambda_0dd64cbf_operator_call(void* self, void* obj)
{
    if (obj != nullptr) {
        void* v = *reinterpret_cast<void**>(self);
        void** vtbl = *reinterpret_cast<void***>(obj);
        typedef void* (*Fn)(void*);
        void* r = reinterpret_cast<Fn>(vtbl[0x8C])(obj);
        BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(r, &v);
    }
    return 1;
}
}   // namespace ns_lambda_0dd64cbf_operator_call

// @f4 0x14021a970
namespace ns_lambda_e48c2df3_operator_call {
// src: PC_PDB_2019 0x14021a970

extern void* WorkshopStackedItemParentObject_pForm;
extern char Workshop_CurrentPlacementItemData_BodyA_pBuffer;

void Workshop_AddMovingStackedItem(void*, void*, float);
void ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(void*, void*, void*);
void SetHightlightedItem_NiAVObject(void*);
void BSTObjectArenaScrapAllocBase_ctor(void*);
void bhkUtilFunctions_GatherNPCollisionObjects(void*, void*);
void BSTObjectArena_AppendTo_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator(void*, void*);
void BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor(void*);

struct LambdaState {
    void* position;
    float* magnitude;
};

struct Visitor {
    LambdaState* state;
    int* flag;
};

struct VTableStub {
    char pad[0x460];
    void* (*getCollision)(void*);
};

struct RefrStub {
    VTableStub* vtbl;
    char pad[0xf8];
    void* extraData;
};

struct ArrayPart {
    void* data;
    ArrayPart* selfRef;
    void* spare;
    int zeroInt[4];
    void* spare2;
    uint32_t count;
};

struct Arena {
    void* allocBase;
    ArrayPart array;
};

int lambda_e48c2df3_operator_call(LambdaState* self, RefrStub* apRefr)
{
    if (!apRefr)
        return 1;

    Workshop_AddMovingStackedItem(apRefr, self->position, *self->magnitude);

    LambdaState copy = *self;
    int flag = 0;
    if (void* keyword = WorkshopStackedItemParentObject_pForm) {
        Visitor visitor = { &copy, &flag };
        ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(apRefr->extraData, &visitor, keyword);
    }

    SetHightlightedItem_NiAVObject(apRefr->vtbl->getCollision(apRefr));

    Arena arena;
    BSTObjectArenaScrapAllocBase_ctor(&arena);
    arena.array.selfRef = &arena.array;
    arena.array.data = nullptr;
    arena.array.zeroInt[0]=0;
    arena.array.zeroInt[1]=0;
    arena.array.zeroInt[2]=0;
    arena.array.zeroInt[3]=0;
    arena.array.spare = nullptr;
    arena.array.spare2 = nullptr;
    arena.array.count = 0;

    bhkUtilFunctions_GatherNPCollisionObjects(apRefr->vtbl->getCollision(apRefr), &arena);
    BSTObjectArena_AppendTo_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator(&arena, &Workshop_CurrentPlacementItemData_BodyA_pBuffer);
    BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor(&arena);
    return 1;
}
}   // namespace ns_lambda_e48c2df3_operator_call

// @f4 0x14021aaa0
namespace ns_lambda_c99006e5_operator_call {
struct Vec4Pair
{
    __m128 min;
    __m128 max;
};

struct Vec4PairArray
{
    Vec4Pair* data;
    int32_t size;
    uint32_t capacityBits;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
extern const __m128 xmm_3dcccccd3dcccccd3dcccccd3dcccccd;

bool bhkNPCollisionObject_GetAabb(void* source, Vec4Pair* out);

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

int lambda_c99006e5_operator_call(Vec4PairArray** arrayPtr, void* source)
{
    Vec4Pair bounds;
    if (!bhkNPCollisionObject_GetAabb(source, &bounds))
        return 0;

    bounds.max = _mm_add_ps(bounds.max, xmm_3dcccccd3dcccccd3dcccccd3dcccccd);
    bounds.min = _mm_sub_ps(bounds.min, xmm_3dcccccd3dcccccd3dcccccd3dcccccd);

    Vec4PairArray* array = *arrayPtr;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Vec4Pair* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->min = bounds.min;
        slot->max = bounds.max;
    }

    array->size++;
    return 0;
}
}   // namespace ns_lambda_c99006e5_operator_call

// @f4 0x14021ab60
namespace ns_lambda_842672ac_operator_call {
struct Holder
{
    void* first;
    float* second;
};

void Workshop_PrepareToMoveStackedItem(void* object, void* source, float value);

int lambda_842672ac_operator_call(Holder* object, void* source)
{
    float* value = object->second;
    Workshop_PrepareToMoveStackedItem(source, object->first, *value);
    return 1;
}
}   // namespace ns_lambda_842672ac_operator_call

// @f4 0x14021af60
namespace ns_Workshop_QNewItemMode {
extern uint8_t Workshop_bEditMode;

bool Workshop_QNewItemMode() { return Workshop_bEditMode == 0; }
}   // namespace ns_Workshop_QNewItemMode

// @f4 0x14021af80
namespace ns_Workshop_IsNewWorkshopItem {
struct Local10;
struct Result0;

struct Local10
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

extern unsigned char Workshop_bEditMode;
extern unsigned char Workshop_bEnabled;
extern unsigned int Workshop_hPlacementItem;
Result0* TESObjectREFR_GetHandle(unsigned __int64, void*);

unsigned char Workshop_IsNewWorkshopItem(unsigned __int64 auiArg0)
{
	Local10 kLocal10;
	if (!Workshop_bEditMode)
	{
	if (Workshop_bEnabled)
	{
	Result0* r0 = TESObjectREFR_GetHandle(auiArg0, &kLocal10);
	if (r0->u0 == Workshop_hPlacementItem)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_Workshop_IsNewWorkshopItem

// @f4 0x14021afc0
namespace ns_Workshop_IsPlacementItem {
struct Reference;
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() : value(0) {}
};

struct Reference
{
    ReferenceHandle TESObjectREFR_GetHandle() const;
};

extern bool Workshop_bEnabled;
extern uint32_t Workshop_hPlacementItem;
extern bool Workshop_bEditMode;
extern bool Workshop_bActiveEdit;

bool Workshop_IsPlacementItem(const Reference* reference)
{
    if (Workshop_bEnabled && reference->TESObjectREFR_GetHandle().value == Workshop_hPlacementItem)
    {
        if (!Workshop_bEditMode || Workshop_bActiveEdit)
            return true;
    }
    return false;
}
}   // namespace ns_Workshop_IsPlacementItem

// @f4 0x14021b0a0
namespace ns_lambda_9b3c5070_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" bool TESFurniture_IsWorkbench(void* self, int a);
extern "C" void TESObjectREFR_RemoveAllItems(void* self, void* a, int b);

struct Cls {
    uint8_t unk00[0xe0];
    uint8_t* unk_e0;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_9b3c5070_operator_call(void** self, void* a)
{
    void* result = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(a, &result);
    void* ptr = result;
    if (ptr != nullptr) {
        uint8_t* inner = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(ptr) + 0xe0);
        if (inner[0x1a] == 0x2a) {
            if (TESFurniture_IsWorkbench(inner, 0)) {
                void* v = *self;
                TESObjectREFR_RemoveAllItems(ptr, *reinterpret_cast<void**>(v), 0);
            }
        }
        RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return 1;
}
}   // namespace ns_lambda_9b3c5070_operator_call

// @f4 0x14021b150
namespace ns_lambda_c4c3ab25_operator_call {
// src: modding community (scene object name and reference count)
struct NiAVObject {
    const void* vtable;
    uint32_t refCount;
    const char* name;
};

// src: modding community (form layout and actor reference type)
struct TESForm {
    const void* vtable;
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

enum { kActorReference = 0x41 };

// src: reasoned names for the scene traversal context and its two totals
struct SceneTotals {
    const void** filter;
    uint32_t* roundedTotal;
    uint32_t* countTotal;
};

struct SceneMeasurements {
    float* amount;
    uint32_t* count;
};

const char* BSFixedString_QString(const char* const* name);
TESForm* TESObjectREFR_FindReferenceFor3D(NiAVObject* object);
bool Workshop_IsReferenceWithinBuildableArea(const void* filter, TESForm* form);
void BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(NiAVObject* object, SceneMeasurements* measurements);

extern const float real_3f800000;

// src: reasoned name from the filtering and accumulation of scene measurements
uint32_t AccumulateSceneObjectMeasurements(SceneTotals* totals, NiAVObject* object) {
    if (!object || _stricmp(BSFixedString_QString(&object->name), "ActorNode") == 0) {
        return 0;
    }

    TESForm* form = TESObjectREFR_FindReferenceFor3D(object);
    if (!form || !Workshop_IsReferenceWithinBuildableArea(*totals->filter, form)) {
        return 0;
    }
    TESForm* actor = form->formType == kActorReference ? form : nullptr;
    if (actor) {
        return 0;
    }

    float amount;
    uint32_t count = 0;
    amount = 0.0f;
    SceneMeasurements measurements = {&amount, &count};
    BSVisit_TraverseScenegraphGeometries_lambda_0ea8e36a(object, &measurements);

    float rounded = static_cast<float>(static_cast<int32_t>(amount));
    if (!(rounded - amount >= 0.0f)) {
        rounded += real_3f800000;
    }
    float nonnegative = 0.0f;
    if (rounded >= 0.0f) {
        nonnegative = rounded;
    }
    *totals->roundedTotal += static_cast<uint32_t>(nonnegative);
    *totals->countTotal += count;
    return 0;
}
}   // namespace ns_lambda_c4c3ab25_operator_call

// @f4 0x14021b3e0
namespace ns_lambda_f7600202_operator_call {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct TESForm {
    uint8_t pad00[0x14];
    uint32_t formID;
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct TESObjectREFR {
    uint8_t pad00[0x20];
    BSHandleRefObject handleRef;
    uint8_t pad30[0xb0];
    TESForm* baseObject;
};

template <class T>
struct NiPointerHolder {
    T* ptr;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, TESObjectREFR*& outRef);

struct RefCountFunctor {
    TESForm* targetForm;
    uint32_t* countOut;

    uint32_t lambda_f7600202_operator_call(uint32_t& handle) const;
};

uint32_t RefCountFunctor::lambda_f7600202_operator_call(uint32_t& handle) const {
    if (handle != BSUntypedPointerHandle_21_5_hNull) {
        TESObjectREFR* resolvedRef = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, resolvedRef);
        NiPointerHolder<TESObjectREFR> refHolder = { resolvedRef };
        if (refHolder.ptr) {
            if (refHolder.ptr->baseObject->formID == targetForm->formID) {
                ++(*countOut);
            }
            refHolder.ptr->handleRef.DecRefCount();
        }
    }
    return 1;
}
}   // namespace ns_lambda_f7600202_operator_call

// @f4 0x14021b470
namespace ns_lambda_21945b2c_operator_call {
extern "C" {
    struct lambda_21945b2c_operator_call_VTable {
        uint8_t unk00[0x168];
        void (*func_168)(void* param_r8, void* param_rdx);
    };

    struct lambda_21945b2c_operator_call_Base {
        void* ptr_to_vtable;
    };
}

int32_t lambda_21945b2c_operator_call(lambda_21945b2c_operator_call_Base* self, void* param_rdx)
{
    lambda_21945b2c_operator_call_VTable* vtable = *(lambda_21945b2c_operator_call_VTable**)param_rdx;
    void* r8 = param_rdx;

    void* rdx_val = *(void**)self;
    void* rdx_deref = *(void**)rdx_val;

    vtable->func_168(r8, rdx_deref);

    return 0;
}
}   // namespace ns_lambda_21945b2c_operator_call

// @f4 0x14021b570
namespace ns_SetKeywordValue {
// Nothing names this function: it reads no data and no string, it has no symbol
// of its own, and neither has the routine it hands the work to, so it keeps its
// address.
//
// It answers whether the thing it was given is there.  When it is, the routine
// that works on it is given the object this function came with, the thing itself,
// and the byte this function came with; when it is not, nothing is done.  Only
// the presence is reported - whatever the routine returns is not used, and the
// answer stays true whether or not the routine did anything with it.
//
// The object is only handed along and is never looked at here, so nothing is
// claimed about what it is.  The byte is likewise only handed along; the routine
// it reaches simply tests it for zero, so a flag is all that is known of it.
extern void TESObjectREFR_ModifyKeyword(void* context, void* target, unsigned char flag);

bool SetKeywordValue(void* context, unsigned char flag, void* target)
{
    bool present = (target != 0);
    if (present)
    {
        TESObjectREFR_ModifyKeyword(context, target, flag);
    }
    return present;
}
}   // namespace ns_SetKeywordValue

// @f4 0x14021b5b0
namespace ns_lambda_420da21a_operator_call {
struct Arg1;
struct Result0;
struct Local18;
struct Object;
struct Result1;
struct Type5_0;

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};

struct Result0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local18
{
	char pad00[0x8];
};

struct Object
{
	Type5_0* p0;
};

struct Result1
{
	unsigned int u0;
};

struct Type5_0
{
	unsigned int u0;
};

extern unsigned __int64 MapMarkerRefType_DO_pForm;
Result0* TESForm_GetFormByNumericID(unsigned int);
Result1* TESObjectREFR_GetHandle(Result0*, void*);

unsigned int lambda_420da21a_operator_call(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	unsigned __int64 v0 = MapMarkerRefType_DO_pForm;
	if (v0)
	{
	if (apArg1->u0 == v0)
	{
	Result0* r0 = TESForm_GetFormByNumericID(apArg1->u8);
	if (r0)
	{
	if (r0->u1a == 0x40)
	{
	Result1* r1 = TESObjectREFR_GetHandle(r0, &kLocal18);
	unsigned int v1 = r1->u0;
	apThis->p0->u0 = v1;
	}
	}
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_lambda_420da21a_operator_call

// @f4 0x14021b620
namespace ns_lambda_7a779191_operator_call {
// src: PC_PDB_2019 0x14021b620

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils
{
    class PowerGrid
    {
    public:
        ~PowerGrid();
        static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
        unsigned int QSize() const { return uiCapacity - uiFree; }

        unsigned __int64 unk00;
        unsigned int unk08;
        volatile unsigned int uiCapacity;
        unsigned int uiFree;
    };
}

struct lambda_7a779191_operator_call_Lambda
{
    BSContainer::ForEachResult lambda_7a779191_operator_call(PowerUtils::PowerGrid*& arGrid, bool& abRemove) const;
};

BSContainer::ForEachResult lambda_7a779191_operator_call_Lambda::lambda_7a779191_operator_call(PowerUtils::PowerGrid*& arGrid, bool& abRemove) const
{
    abRemove = arGrid->QSize() == 0;
    if (abRemove)
        delete arGrid;
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_7a779191_operator_call

// @f4 0x14021b6a0
namespace ns_lambda_7a779191_helper_func_cdecl {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
void PowerUtils_PowerGrid_dtor(__int64, __int64, unsigned char);
void MemoryManager_Deallocate(__int64, __int64, unsigned int);
void MemoryManager_UpdateInitState(__int64, __int64) throw();
static __forceinline void Help_1(__int64& v1037, __int64 v1005, __int64 v1035, unsigned int v1036)
{
    v1037 = (__int64)(v1005);
    MemoryManager_Deallocate((__int64)(v1035), (__int64)(v1037), (int)((int)(v1036)));
}

static __forceinline void Help_2(unsigned int& v1003, __int64 v1002, unsigned char& v1004)
{
    v1003 = (unsigned int)(*(int*)((char*)(v1002) + 12));
    v1004 = (bool)(v1003 == (unsigned int)*(int*)((char*)(v1002) + 16));
}

int lambda_7a779191_helper_func_cdecl(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1002;
    unsigned int v1003;

    __int64 v1005;
    __int64 v1006;
    __int64 v1020;
    __int64 v1021;
    __int64 v1035;
    unsigned int v1036;
    __int64 v1037;
    unsigned int v1051;
    unsigned char v1004;
    {
    unsigned int v1053;
    v1002 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    {
          unsigned int& v1003_in1 = v1003;
          __int64 v1002_in1 = v1002;
          unsigned char& v1004_in1 = v1004;
          v1003_in1 = (unsigned int)(*(int*)((char*)(v1002_in1) + 12));
          v1004_in1 = (bool)(v1003_in1 == (unsigned int)*(int*)((char*)(v1002_in1) + 16));
      }
    *(unsigned char*)((char*)((__int64)(a1))) = (unsigned char)(v1004);
    if (v1004 != (unsigned char)0) {
        v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
        if (v1005 != (__int64)0) {
            v1006 = (__int64)(v1005);
            PowerUtils_PowerGrid_dtor((__int64)(v1006), (__int64)((__int64)(a1)), (unsigned char)(v1004));
            if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
                v1020 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
                v1021 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
                MemoryManager_UpdateInitState((__int64)(v1021), (__int64)(v1020));
            }
            v1035 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            v1036 = (unsigned int)((unsigned int)0);
            v1037 = (__int64)(v1005);
            MemoryManager_Deallocate((__int64)(v1035), (__int64)(v1037), (int)((int)(v1036)));
        }
    }
    return 1;
    }
}
}   // namespace ns_lambda_7a779191_helper_func_cdecl

// @f4 0x14021b750
namespace ns_lambda_c37305b3_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
extern "C" void* Workshop_ExtraData_GetPowerGrid(void* a, void* b);
extern "C" bool PowerUtils_IsWithinRadiatorRange(void* a, void* b);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Cls {
    void* unk00;
    void* unk08;
    void** unk10;
};

struct Other {
    uint32_t unk00;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t lambda_c37305b3_operator_call(Cls* self, Other* other)
{
    uint32_t result = 0;
    uint32_t key = BSUntypedPointerHandle_21_5_hNull;
    if (other->unk00 != key) {
        void* ptr = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(other, &ptr);
        void* rbx = ptr;
        if (rbx != nullptr) {
            void* rax = BSTSingletonImplicit_ActorValue_QInstance();
            void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(rbx) + 0x58);
            float f = reinterpret_cast<float(*)(uint8_t*, void*)>(vtbl[3])(reinterpret_cast<uint8_t*>(rbx) + 0x58, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0x348));
            if (f > 0.0f) {
                void* r = Workshop_ExtraData_GetPowerGrid(self->unk00, rbx);
                if (r == nullptr) {
                    if (PowerUtils_IsWithinRadiatorRange(rbx, self->unk08)) {
                        *self->unk10 = rbx;
                    }
                }
            }
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(rbx) + 0x20);
            long old = _InterlockedExchangeAdd(&rc->refCount, -1);
            long val = old - 1;
            if ((val & 0x3ff) == 0) {
                void** vtbl2 = *reinterpret_cast<void***>(rc);
                reinterpret_cast<void(*)(void*)>(vtbl2[1])(rc);
            }
        }
    }
    void* p = *self->unk10;
    result = (p == nullptr) ? 1U : 0U;
    return result;
}
}   // namespace ns_lambda_c37305b3_operator_call

// @f4 0x14021b820
namespace ns_WriteReference {
extern unsigned char real_3f800000_global[];
void TESObjectREFR_GetTransform(__int64, __int64);
__int64 TESObjectREFR_GetWorldSpace(__int64);

void WriteReference_BSFile_TESObjectREFR(__int64 a0, __int64 a1)
{
    struct { __int64 q[10]; } lframe;
    __int64 v1010;
    __int64 v1019;
    __int64 v1024;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1036;
    __int64 v1037;
    unsigned int v1038;
    int v_lh3;
    unsigned int v1039;
    unsigned int v1040;
    int v_lh1;
    __int64 v1041;
    int v_lh2;
    __int64 v1042;
    __int64 v1047;
    __int64 v1056;
    unsigned int v1057;
    __int64 v1058;
    __int64 v1059;
    __int64 v1064;
    __int64 v1073;
    unsigned int v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1081;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    __int64 v1098;
    __int64 v1107;
    __int64 v1108;
    float v1109;
    __int64 v1123;
    __int64 v1124;
    unsigned int v1125;
    __int64 v1126;
    __int64 v1131;
    if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 224) != (__int64)0) {
        if ((__int64)*(__int64*)((char*)((__int64)(a1)) + 184) != (__int64)0) {
            v1010 = (__int64)TESObjectREFR_GetWorldSpace((__int64)(a1));
            if (v1010 != (__int64)0) {
                v1019 = (__int64)(a1);
                v1024 = (__int64)TESObjectREFR_GetWorldSpace((__int64)(v1019));
                v1033 = (unsigned int)(*(int*)((char*)(v1024) + 20));
            } else {
                v1033 = (unsigned int)((unsigned int)0);
            }
            v1034 = (__int64)(*(__int64*)((char*)(a1) + 184));
            *(int*)((char*)((__int64)&lframe)) = (int)(v1033);
            v1035 = (__int64)((__int64)&v_lh1);
            v1036 = (unsigned int)(*(int*)((char*)(v1034) + 20));
            v1037 = (__int64)(*(__int64*)((char*)(a1) + 224));
            v1038 = (unsigned int)((int)4);
            v_lh3 = (int)(v1036);
            v1039 = (unsigned int)(*(int*)((char*)(v1037) + 20));
            v1040 = (unsigned int)(*(int*)((char*)(a1) + 20));
            v_lh1 = (int)(v1040);
            v1041 = (__int64)(*(__int64*)((char*)(a0)));
            v_lh2 = (int)(v1039);
            v1042 = (__int64)(a0);
            v1047 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1041) + 48)))((__int64)(v1042), (__int64)(v1035), (int)((int)(v1038)));
            v1056 = (__int64)((__int64)&v_lh2);
            v1057 = (unsigned int)((int)4);
            *(__int64*)((char*)(a0) + 8) += v1047;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1047);
            v1058 = (__int64)(*(__int64*)((char*)(a0)));
            v1059 = (__int64)(a0);
            v1064 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1058) + 48)))((__int64)(v1059), (__int64)(v1056), (int)((int)(v1057)));
            v1073 = (__int64)((__int64)&v_lh3);
            v1074 = (unsigned int)((int)4);
            *(__int64*)((char*)(a0) + 8) += v1064;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1064);
            v1075 = (__int64)(*(__int64*)((char*)(a0)));
            v1076 = (__int64)(a0);
            v1081 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1075) + 48)))((__int64)(v1076), (__int64)(v1073), (int)((int)(v1074)));
            v1090 = (__int64)((__int64)&lframe);
            v1091 = (unsigned int)((int)4);
            *(__int64*)((char*)(a0) + 8) += v1081;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1081);
            v1092 = (__int64)(*(__int64*)((char*)(a0)));
            v1093 = (__int64)(a0);
            v1098 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1092) + 48)))((__int64)(v1093), (__int64)(v1090), (int)((int)(v1091)));
            v1107 = (__int64)((__int64)&lframe + (__int64)16);
            v1108 = (__int64)(a1);
            v1109 = (float)((float)(*(float*)real_3f800000_global));
            *(float*)((char*)((__int64)&lframe) + 76) = (float)(v1109);
            *(__int64*)((char*)(a0) + 8) += v1098;
            *(__int64*)((char*)(a0) + 368) = (__int64)(v1098);
            TESObjectREFR_GetTransform((__int64)(v1108), (__int64)(v1107));
            v1123 = (__int64)(*(__int64*)((char*)(a0)));
            v1124 = (__int64)((__int64)&lframe + (__int64)16);
            v1125 = (unsigned int)((int)64);
            v1126 = (__int64)(a0);
            v1131 = (__int64)((__int64 (*)(__int64, __int64, int))(*(__int64*)((char*)(v1123) + 48)))((__int64)(v1126), (__int64)(v1124), (int)((int)(v1125)));
            *(__int64*)((char*)(a0) + 8) += v1131;
        }
    }
    return;
}
}   // namespace ns_WriteReference

// @f4 0x14021b970
namespace ns_ReadReference {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_3e {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_5b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};
class DispatchInterface_99 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t ReadReference(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_21*>(arg1)->Invoke(arg2, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult1;
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_3e*>(arg1)->Invoke(arg3, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult2;
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface_5b*>(arg1)->Invoke(arg4, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult3;
    const uint64_t callResult4 = reinterpret_cast<DispatchInterface_7a*>(arg1)->Invoke(arg5, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult4;
    const uint64_t callResult5 = reinterpret_cast<DispatchInterface_99*>(arg1)->Invoke(arg6, 0x40);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult5);
    return callResult5;
}
}   // namespace ns_ReadReference

// @f4 0x14021ba50
namespace ns_lambda_189f0dc7_operator_call {
struct MemoryManager;
struct GridNode;
struct ForEachFunctionImpl;
struct ForEachFunctionTable;
extern const ForEachFunctionTable std_Func_impl_vftable_11;
extern void (*imp_Xbad_alloc_std_YAXXZ)(void);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct ForEachFunctionTable
{
    void* slot0;
    void* slot1;
    void* slot2;
    void* slot3;
    void (*DeleteThis)(ForEachFunctionImpl* impl, bool freeMemory);
};

struct ForEachFunctionImpl
{
    const ForEachFunctionTable* table;
    void* capturedFirst;
    void* capturedSecond;
};

struct ForEachFunction
{
    void* inlineStorage0;
    void* inlineStorage1;
    void* inlineStorage2;
    ForEachFunctionImpl* impl;
};

struct ForEachVisitor
{
    ForEachFunction* function;
};

void BSTScatterTableBase_ForEachImpl_lambda_582241a6(void* list, ForEachVisitor* visitor);

struct VisitContext
{
    void* first;
    void* second;
    int32_t* visitedCount;
};

struct GridNode
{
    void* unk00;
    uint8_t list[1];
};

inline void* AllocateImpl(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// src: PC_PDB_2019 0x14021ba50
int32_t lambda_189f0dc7_operator_call(VisitContext* context, GridNode* node)
{
    if (node)
    {
        ForEachVisitor visitor;
        ForEachFunction function;
        void* first = context->first;
        void* second = context->second;
        void* memory = AllocateImpl(0x20);
        if (!memory)
        {
            imp_Xbad_alloc_std_YAXXZ();
            __assume(0);
        }
        ForEachFunctionImpl* impl = static_cast<ForEachFunctionImpl*>(memory);
        impl->table = &std_Func_impl_vftable_11;
        (&impl->capturedFirst)[0] = first;
        impl->capturedSecond = second;
        function.impl = impl;
        visitor.function = &function;
        BSTScatterTableBase_ForEachImpl_lambda_582241a6(node->list, &visitor);
        if (function.impl)
        {
            function.impl->table->DeleteThis(function.impl, function.impl != (ForEachFunctionImpl*)&function);
        }
        ++*context->visitedCount;
    }
    return 1;
}
}   // namespace ns_lambda_189f0dc7_operator_call

// @f4 0x14021bb50
namespace ns_lambda_1066354e_operator_call {
struct HandleBase {
  virtual ~HandleBase();
  virtual void DeleteThis();
  volatile long refs;
  void Release() {
    if (!(_InterlockedDecrement(&refs) & 1023))
      DeleteThis();
  }
};
class ActorValueInfo;
struct ActorValueOwner {
  virtual ~ActorValueOwner();
  virtual float GetValue(const ActorValueInfo &) const;
  virtual float GetPermanentValue(const ActorValueInfo &) const;
  virtual float GetBaseValue(const ActorValueInfo &) const;
};
class ActorValue {
public:
  char actorValues[0x340];
  ActorValueInfo *powerGenerated, *powerRadiation;
};
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
class TESObjectREFR {
public:
  char objectData[0x20];
  HandleBase handle;
  char formData[0x28];
  ActorValueOwner values;
  float GetPower(ActorValueInfo *ActorValue::*member) {
    ActorValueInfo *info = BSTSingletonImplicit_ActorValue_QInstance().*member;
    return values.GetBaseValue(*info);
  }
};
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(unsigned &, TESObjectREFR *&);
extern bool PowerUtils_ItemIsPowerConnection(const TESObjectREFR &);
extern bool PowerUtils_ItemIsPowerReceiver(const TESObjectREFR &);
struct ItemArena {
  void *allocator;
  typedef TESObjectREFR *Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};
extern ItemArena::Value *BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(ItemArena *);
struct CollectPowerItems {
  const ItemArena &visited;
  ItemArena &powerItems;
  unsigned operator()(unsigned &arhItem) const;
};
// src: PC_PDB_2019 0x14021bb50
unsigned CollectPowerItems::operator()(unsigned &arhItem) const {
  TESObjectREFR *resolved = 0;
  BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arhItem, resolved);
  TESObjectREFR *spitem = resolved;
  if (spitem) {
    const ItemArena &seen = visited;
    unsigned index = 0, found = ~0u;
    ItemArena::Iterator it = seen.begin(), end = seen.end();
    for (; it.value != end.value; ++index, it.advance()) {
      if (*it.value == spitem) {
        found = index;
        break;
      }
    }
    bool absent = found == ~0u;
    if (absent && (spitem->GetPower(&ActorValue::powerGenerated) > 0 ||
                   spitem->GetPower(&ActorValue::powerRadiation) > 0 ||
                   PowerUtils_ItemIsPowerConnection(*spitem) || PowerUtils_ItemIsPowerReceiver(*spitem))) {
      ItemArena &items = powerItems;
      unsigned index = 0, found = ~0u;
      ItemArena::Iterator it = items.begin(), end = items.end();
      for (; it.value != end.value; ++index, it.advance()) {
        if (*it.value == spitem) {
          found = index;
          break;
        }
      }
      if (found == ~0u) {
        TESObjectREFR **slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(&items);
        if (slot)
          *slot = spitem;
      }
    }
    spitem->handle.Release();
  }
  return 1;
}
}   // namespace ns_lambda_1066354e_operator_call

// @f4 0x14021bde0
namespace ns_lambda_94b78796_operator_call {
class BSTObjectArenaScrapAllocBase {
  void *scrapHeap;

public:
  BSTObjectArenaScrapAllocBase();
};
namespace PowerUtils {
struct GridConnection {
  unsigned uiConnection, uiConnector;
};
struct GridSaveLoadData {
  unsigned uiNode;
  GridConnection kConnection;
};
} // namespace PowerUtils
class ChunkQueue : private BSTObjectArenaScrapAllocBase {
public:
  typedef PowerUtils::GridSaveLoadData Value;
  struct Page {
    Value entries[32];
    Page *next;
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  Value *endPos;
  Value *beginPos;
  unsigned size;
  ~ChunkQueue();
  ChunkQueue()
      : head(0), next(&head), tail(0), freePages(0), endPos(0), beginPos(0),
        size(0) {}
  struct Iterator {
    Value *value;
    Page *page;
    Iterator(Value *value, Page *page) : value(value), page(page) {}
    Iterator(const Iterator &other) : value(other.value), page(other.page) {}
    void advance() {
      if (++value >= page->entries + 32) {
        page = page->next;
        if (page)
          value = page->entries;
      }
    }
  };
  Iterator end() const {
    Value *current = endPos;
    if (tail && current >= tail->entries + 32 && tail->next)
      current = tail->next->entries;
    return Iterator(current, 0);
  }
  Iterator begin() const {
    return beginPos == endPos ? end() : Iterator(head ? beginPos : 0, head);
  }
};

struct EdgeCollector;
struct CollectorMethods {
  void *invokeMethods[4];
  void (*dispose)(EdgeCollector *, bool);
};
extern const CollectorMethods std_Func_impl_vftable_7;
struct EdgeCollector {
  const CollectorMethods *methods;
  ChunkQueue *edges;
};
struct CollectEdges {
  EdgeCollector storage;
  void *allocator;
  EdgeCollector *active;
  explicit CollectEdges(ChunkQueue &edges) {
    storage.methods = &std_Func_impl_vftable_7;
    storage.edges = &edges;
    active = &storage;
  }
  ~CollectEdges() {
    if (active)
      active->methods->dispose(active, active != &storage);
  }
};
struct GridAdjacencyMap {
  void *allocator;
  char table[40];
};
extern void BSTScatterTableBase_ForEachImpl_lambda_582241a6(const void *, CollectEdges *const &);

class NiBinaryStream {
public:
  virtual ~NiBinaryStream();
  virtual void Seek();
  virtual void GetPosition();
  virtual void GetSize();
  virtual void Read();
  virtual void Flush();
  virtual size_t DoWrite(const void *, size_t) = 0;
  size_t m_uiAbsoluteCurrentPos;
  size_t WriteRaw(const void *data, size_t bytes) {
    size_t written = DoWrite(data, bytes);
    m_uiAbsoluteCurrentPos += written;
    return written;
  }
};
class BSFile : public NiBinaryStream {
public:
  unsigned char streamData[0x160];
  size_t uiResult;
  void WriteSize(unsigned count) { Write(count); }
  __forceinline void Write(const unsigned &value) {
    uiResult = WriteRaw(&value, sizeof(value));
  }
};
extern const char string_104[], string_105[];
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
extern ConsoleLog *BSTSingletonSDMBase_pinstanceS_54;
namespace PowerUtils {
class PowerGrid {
public:
  GridAdjacencyMap AdjacencyMap;
};
} // namespace PowerUtils
struct lambda_94b787967fe2d7d204d47a634238ce1f {
  BSFile &stream;
  int operator()(PowerUtils::PowerGrid *apGrid) const
      throw(); // Q14: export has no exception frame
};

// src: PC_PDB_2019 0x14021bde0
int lambda_94b787967fe2d7d204d47a634238ce1f::operator()(
    PowerUtils::PowerGrid *apGrid) const throw() {
  if (apGrid) {
    ChunkQueue edgesA;
    {
      CollectEdges collect(edgesA);
      BSTScatterTableBase_ForEachImpl_lambda_582241a6(apGrid->AdjacencyMap.table, &collect);
    }
    stream.WriteSize(edgesA.size);
    ChunkQueue::Iterator it = edgesA.begin();
    ChunkQueue::Iterator end = edgesA.end();
    for (; it.value != end.value; it.advance()) {
      BSFile &output = stream;
      const PowerUtils::GridSaveLoadData &edge = *it.value;
      output.Write(edge.uiNode);
      output.Write(edge.kConnection.uiConnection);
      output.Write(edge.kConnection.uiConnector);
      if (edge.kConnection.uiConnector)
        BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_104, edge.uiNode,
                                 edge.kConnection.uiConnection,
                                 edge.kConnection.uiConnector);
      else
        BSTSingletonSDMBase_pinstanceS_54->PrintLine(string_105, edge.uiNode,
                                 edge.kConnection.uiConnection);
    }
  }
  return 1;
}
}   // namespace ns_lambda_94b78796_operator_call

// @f4 0x14021c1e0
namespace ns_lambda_9656ec23_operator_call {
// src: PC_PDB_2019 0x14021c1e0

class TESForm;
class TESObjectREFR;

extern TESForm* TESForm_GetFormByNumericID(uint32_t auiFormID);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR* apRef);

struct BSTObjectArenaScrapAlloc;

template <class T, class Alloc, uint32_t Size>
class BSTObjectArena {
public:
    struct Page {
        T aData[Size];
        Page* pNext;
    };

    struct iterator {
        T* pCurrent;
        Page* pPage;

        iterator(T* apCurrent, Page* apPage)
            : pCurrent(apPage ? apCurrent : 0)
            , pPage(apPage)
        {
        }

        iterator(T* apEnd)
            : pCurrent(apEnd)
            , pPage(0)
        {
        }

        bool operator!=(const iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }

        T& operator*() const {
            return *pCurrent;
        }

        iterator& operator++() {
            ++pCurrent;
            if (pCurrent >= &pPage->aData[Size]) {
                pPage = pPage->pNext;
                if (pPage) {
                    pCurrent = pPage->aData;
                }
            }
            return *this;
        }
    };

    iterator begin() const {
        return (pFirst == pNext) ? end() : iterator(static_cast<T*>(pFirst), pHead);
    }

    iterator end() const {
        Page* pPage = pCurrentPage;
        T* pEnd = static_cast<T*>(pNext);
        if (pPage && pEnd >= &pPage->aData[Size]) {
            if (pPage->pNext) {
                pEnd = pPage->pNext->aData;
            }
        }
        return iterator(pEnd);
    }

    void* pAllocator;
    Page* pHead;
    Page* pFree;
    Page* pCurrentPage;
    uint32_t uiAllocated;
    uint32_t uiPad24;
    void* pNext;
    void* pFirst;
};

extern void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* apArena);

struct GridConnection {
    uint32_t uiNodeID;
    uint32_t uiFormID;
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct SplineCollector {
    BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSplines;

    ForEachResult lambda_9656ec23_operator_call(const GridConnection& arGridConnection);
};

ForEachResult SplineCollector::lambda_9656ec23_operator_call(const GridConnection& arGridConnection) {
    TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(arGridConnection.uiFormID));
    if (pRef && TESObjectREFR_IsSpline(pRef)) {
        typedef BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32> Arena;
        Arena* pArena = pSplines;
        int32_t iFound = -1;
        int32_t iIndex = 0;
        Arena::iterator it = pArena->begin();
        Arena::iterator itEnd = pArena->end();
        for (; it != itEnd; ++it) {
            if (*it == pRef) {
                iFound = iIndex;
                break;
            }
            ++iIndex;
        }
        if (iFound == -1) {
            void* pSlot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(pArena);
            if (pSlot) {
                *static_cast<TESObjectREFR**>(pSlot) = pRef;
            }
        }
    }
    return kContinue;
}
}   // namespace ns_lambda_9656ec23_operator_call

// @f4 0x14021c300
namespace ns_lambda_bc3de99d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_bc3de99d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_bc3de99d_operator_call

// @f4 0x14021c380
namespace ns_lambda_7eb145ea_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7eb145ea_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_7eb145ea_operator_call

// @f4 0x14021c400
namespace ns_lambda_0bc19485_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_0bc19485_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_0bc19485_operator_call

// @f4 0x14021c480
namespace ns_lambda_8d6556a1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_23;

void BSResource_Streamer_RescheduleEntry_TES_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8d6556a1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_TES_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_23) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_8d6556a1_operator_call

// @f4 0x14021c500
namespace ns_lambda_cb12c6b5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_16;

void BSResource_Streamer_RescheduleEntry_TES(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_cb12c6b5_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_TES(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_16) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_cb12c6b5_operator_call

// @f4 0x14021c570
namespace ns_lambda_3f23b66f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3f23b66f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_3f23b66f_operator_call

// @f4 0x14021c5c0
namespace ns_lambda_3f23b66f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3f23b66f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_3f23b66f_helper_func_cdecl

// @f4 0x14021c640
namespace ns_lambda_c65fb5ce_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_c65fb5ce_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_c65fb5ce_operator_call

// @f4 0x14021c660
namespace ns_lambda_c65fb5ce_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_c65fb5ce_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_c65fb5ce_helper_func_cdecl

// @f4 0x14021c6d0
namespace ns_lambda_156586a5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_156586a5_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_156586a5_operator_call

// @f4 0x14021c720
namespace ns_lambda_156586a5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_156586a5_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_156586a5_helper_func_cdecl

// @f4 0x14021c7c0
namespace ns_lambda_10b961a4_operator_call {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_10b961a4_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_10b961a4_operator_call

// @f4 0x14021c7e0
namespace ns_lambda_10b961a4_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_23;
extern void BSResource_EntryDB_BSTextureDB_DBTraits_Force(void* database, void** handle);

bool lambda_10b961a4_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSTextureDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_23, handle);
    return true;
}
}   // namespace ns_lambda_10b961a4_helper_func_cdecl

// @f4 0x14021c810
namespace ns_lambda_2060867f_operator_call {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_2060867f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_2060867f_operator_call

// @f4 0x14021c830
namespace ns_lambda_2060867f_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_16;
extern void BSResource_EntryDB_BSMaterialDB_DBTraits_Force(void* database, void** handle);

bool lambda_2060867f_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSMaterialDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_16, handle);
    return true;
}
}   // namespace ns_lambda_2060867f_helper_func_cdecl

// @f4 0x14021c880
namespace ns_lambda_71967b72_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_lambda_71967b72_operator_call

// @f4 0x14021c8c0
namespace ns_lambda_18a48d49_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_18a48d49_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_18a48d49_operator_call

// @f4 0x14021c940
namespace ns_lambda_6406f82a_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* instance, void* payload);
extern int lambda_5a6045c1_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr;

int lambda_6406f82a_operator_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_5a6045c1_parentNameStr &&
          ConnectPointNamesMatch_BSFixedString_BSFixedString(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_5a6045c1_operator_call(state->context, reference);
        return 1;
    }
    return lambda_5a6045c1_operator_call(state->context, reference);
}
}   // namespace ns_lambda_6406f82a_operator_call

// @f4 0x14021c9c0
namespace ns_lambda_2489579b_operator_call {
struct TrackedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct SourceHandle
{
    TrackedObject* object;
};

struct ResultSlot
{
    uint8_t* target;
};

struct ResultHolder
{
    ResultSlot* slot;
};

extern void* FixedStrings_strWorkshopSnapPointString;

extern "C" uint8_t IsValidSnapPoint_Workshop(SourceHandle* handle);

int lambda_2489579b_operator_call(ResultHolder* resultHolder, SourceHandle* handle)
{
    TrackedObject* object = handle->object;
    if (object->unk10 == FixedStrings_strWorkshopSnapPointString) {
        ResultSlot* slot = resultHolder->slot;
        uint32_t compared = IsValidSnapPoint_Workshop(handle);
        *slot->target = static_cast<uint8_t>(compared);
        return *slot->target == 0;
    }
    return 1;
}
}   // namespace ns_lambda_2489579b_operator_call

// @f4 0x14021ca30
namespace ns_lambda_e2140722_operator_call {
// addr: 0x14021ca30
// src: reasoned predicate callback with two captured references

struct Item {
    void* vtable;
    void* type;
    char key[8];
};

struct Closure {
    void** filter;
    bool** result;
};

extern void* anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr;
extern bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* filter, void* key);
extern bool IsValidSnapPoint_Workshop(Item** item);

uint32_t lambda_e2140722_operator_call(Closure* self, Item** item)
{
    void* filter = *self->filter;
    if ((filter && (*item)->type == anonymous_namespace_ForEachConnectPoint_lambda_4b299c8a_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(filter, (*item)->key)) || !*self->filter) {
        bool** result = self->result;
        **result = IsValidSnapPoint_Workshop(item);
        return **result == 0;
    }
    return 1;
}
}   // namespace ns_lambda_e2140722_operator_call

// @f4 0x14021cb10
namespace ns_lambda_a3ebd9f7_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* instance, void* payload);
extern int lambda_9dace970_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;

int lambda_a3ebd9f7_operator_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr &&
          ConnectPointNamesMatch_BSFixedString_BSFixedString(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_9dace970_operator_call(state->context, reference);
        return 1;
    }
    return lambda_9dace970_operator_call(state->context, reference);
}
}   // namespace ns_lambda_a3ebd9f7_operator_call

// @f4 0x14021cbe0
namespace ns_lambda_aad38bcc_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* instance, void* payload);
extern int lambda_251b328c_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr;

int lambda_aad38bcc_operator_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_251b328c_parentNameStr &&
          ConnectPointNamesMatch_BSFixedString_BSFixedString(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_251b328c_operator_call(state->context, reference);
        return 1;
    }
    return lambda_251b328c_operator_call(state->context, reference);
}
}   // namespace ns_lambda_aad38bcc_operator_call

// @f4 0x14021ccb0
namespace ns_lambda_303ce1ae_operator_call {
struct Filter;
struct Collector;
struct KindTag;

// Item visited by the collector: kind tag at 0x08, payload at 0x10.
struct VisitedItem
{
    void* unk00;
    KindTag* kind;        // 0x08
    uint8_t payload[8];   // 0x10
};

extern KindTag* anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr;

bool ConnectPointNamesMatch_BSFixedString_BSFixedString(Filter* filter, uint8_t* payload);
uint32_t lambda_711f7a2c_operator_call(Collector* collector, VisitedItem** item);

// Callback state: the optional filter and the collector.
struct FilteredCollect
{
    Filter** filter;       // 0x00
    Collector* collector;  // 0x08

    uint32_t lambda_303ce1ae_operator_call(VisitedItem** item);
};

// Collects the item when there is no filter, or when the filter accepts an item of the filtered kind; 1 continues.
uint32_t FilteredCollect::lambda_303ce1ae_operator_call(VisitedItem** item)
{
    if ((*filter && (*item)->kind == anonymous_namespace_ForEachConnectPoint_lambda_711f7a2c_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(*filter, (*item)->payload)) || !*filter)
        return lambda_711f7a2c_operator_call(collector, item);
    return 1;
}
}   // namespace ns_lambda_303ce1ae_operator_call

// @f4 0x14021cd80
namespace ns_lambda_09da1860_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* instance, void* payload);
extern int lambda_7cb17451_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr;

int lambda_09da1860_operator_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_7cb17451_parentNameStr &&
          ConnectPointNamesMatch_BSFixedString_BSFixedString(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_7cb17451_operator_call(state->context, reference);
        return 1;
    }
    return lambda_7cb17451_operator_call(state->context, reference);
}
}   // namespace ns_lambda_09da1860_operator_call

// @f4 0x14021ce00
namespace ns_lambda_d7600ad0_operator_call {
struct Inner { char pad[0x10]; void* type; };
struct Item { Inner* inner; };
struct Owner { char* base; };

extern void* FixedStrings_strWorkshopSnapPointString;
bool IsValidSnapPoint_Workshop(Item* item);
void BSTArray_Add_BipedAnim(void* dst, Item* item);

struct Lambda {
    Owner* owner;
    int lambda_d7600ad0_operator_call(Item* item);
};

int Lambda::lambda_d7600ad0_operator_call(Item* item)
{
    if (item->inner->type == FixedStrings_strWorkshopSnapPointString) {
        Owner* o = owner;
        if (IsValidSnapPoint_Workshop(item)) {
            BSTArray_Add_BipedAnim(o->base + 0x38, item);
        }
    }
    return 1;
}
}   // namespace ns_lambda_d7600ad0_operator_call

// @f4 0x14021ce80
namespace ns_lambda_83bbf3b8_operator_call {
extern "C" bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* a, void* b);
extern "C" bool IsValidSnapPoint_Workshop(void* a);
extern "C" void BSTArray_Add_BipedAnim(void* a, void* b);
extern "C" void* anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;

struct Cls {
    void** unk00;
    uint8_t* unk08;
};

extern "C" int lambda_83bbf3b8_operator_call(Cls* self, void** arg)
{
    void* rcx = *self->unk00;
    if (rcx != nullptr) {
        void* rdx = *arg;
        if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdx) + 8) == anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr) {
            if (ConnectPointNamesMatch_BSFixedString_BSFixedString(rcx, reinterpret_cast<uint8_t*>(rdx) + 0x10)) {
                goto label_41;
            }
        }
    }
    if (*self->unk00 != nullptr) {
        goto label_60;
    }
label_41:
    {
        uint8_t* rbx = self->unk08;
        if (IsValidSnapPoint_Workshop(arg)) {
            void* rcx2 = *reinterpret_cast<void**>(rbx);
            BSTArray_Add_BipedAnim(reinterpret_cast<uint8_t*>(rcx2) + 0x38, arg);
        }
    }
label_60:
    return 1;
}
}   // namespace ns_lambda_83bbf3b8_operator_call

// @f4 0x14021d140
namespace ns_lambda_fff4f207_operator_call {
// addr: 0x14021d140
// src: reasoned from PC_PDB_2019 0x14021d140
// <lambda_fff4f2070fa520ccb1f111d86b5ee73b>::operator() (PDB 1.10.155)

class TESForm;

template <class T1, class T2>
struct BSTTuple;

template <class T>
class BSScrapArray;

struct Tuple
{
    TESForm* first;
    uint32_t second;
};

struct Array
{
    Tuple* data;
    uint32_t capacity;
    uint32_t pad_0c;
    uint32_t size;
};

struct Form
{
    uint8_t unk_00[0x1a];
    uint8_t formType;
    uint8_t unk_1b[0x158 - 0x1b];
    Array* unk_158;
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t>>& items, T* form, uint32_t count);
}

struct Closure
{
    BSScrapArray<BSTTuple<TESForm*, uint32_t>>* items;
};

bool lambda_fff4f207_operator_call(Closure* self, Form* form, uint32_t count)
{
    Form* container = form;

    if (form != 0 && form->formType == 0x23)
    {
        Array* entries = form->unk_158;
        BSScrapArray<BSTTuple<TESForm*, uint32_t>>& items = *self->items;

        auto visit = [&items, &count](TESForm* item, uint32_t itemCount)
        {
            if (reinterpret_cast<Form*>(item)->formType == 8)
                Workshop::AggregateItemAndCount(items, item, count > itemCount ? count : itemCount);
        };

        if (entries)
        {
            Tuple* it = entries->size == 0 ? 0 : entries->data;
            Tuple* last = entries->size == 0 ? 0 : entries->data + entries->size;
            auto functor = visit;
            for (; it != last; ++it)
                functor(it->first, it->second);
        }
    }
    else
    {
        container = 0;
    }

    return container != 0;
}
}   // namespace ns_lambda_fff4f207_operator_call

// @f4 0x14021d200
namespace ns_lambda_b620b0be_operator_call {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSTTuple<T1,T2>)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BGSTypedFormValuePair
{
public:
    // src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
};

// A position in an array.
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Calls the functor on every element until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (BGSConstructibleObject; only the component list is read here)
class BGSConstructibleObject : public TESForm
{
public:
    // 0x20-0x4f: the BGSPickupPutdownSounds and TESDescription bases, not read here
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* pRequiredItems;   // 0x50
};

namespace Workshop
{
// src: PC_PDB_2019 0x14021f1f0 (AggregateItemAndCount<TESForm>)
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int> >& arItems, T* apItem, unsigned int auiCount);
}

// src: reasoned name (the inner callback: adds one recipe component and its count to the list)
struct AddComponentFunctor
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int> >& rItems;   // 0x00

    BSContainer::ForEachResult operator()(BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& arComponent) const
    {
        Workshop::AggregateItemAndCount(rItems, arComponent.first, arComponent.second.i);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (<lambda_b620b0bed7e948f293509b9e644e5616>, Workshop.cpp: adds a recipe's components to the list)
struct lambda_b620b0bed7e948f293509b9e644e5616
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int> >& rItems;   // 0x00

    void operator()(BGSConstructibleObject* apRecipe) const;
};

// src: PC_PDB_2019 0x14021d200
void lambda_b620b0bed7e948f293509b9e644e5616::operator()(BGSConstructibleObject* apRecipe) const
{
    if (apRecipe)
    {
        AddComponentFunctor kAddComponent = { rItems };   // Q14: built before the list's null test (the game reads the capture there)
        if (apRecipe->pRequiredItems)
            apRecipe->pRequiredItems->ForEach(kAddComponent);
    }
}
}   // namespace ns_lambda_b620b0be_operator_call

// @f4 0x14021d290
namespace ns_lambda_aabeb3da_operator_call {
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t lambda_b620b0be_operator_call(uint64_t, uint64_t);

uint32_t lambda_aabeb3da_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BGSConstructibleObject_FindRecipe(arg2);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x10);
        if (!((static_cast<uint8_t>((value2 >> 5)) & 1) != 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
            lambda_b620b0be_operator_call(value3, callResult1);
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_aabeb3da_operator_call

// @f4 0x14021d3b0
namespace ns_lambda_a0bd3c64_operator_call {
// Object reached through the second argument: a two-qword engine header
// followed by the payload the predicate reads.
struct InspectedObject {
    void* vtable;
    const void* signature;
    uint32_t payload;
};

// Second argument: one reference to the inspected object.
struct ObjectReference {
    InspectedObject* object;
};

// Handle held by the first argument; the predicate may clear the instance.
struct TargetHandle {
    void* instance;
};

// First argument: the handle under test and the context the fallback call needs.
struct EvaluationState {
    TargetHandle* handle;
    void* context;
};

extern bool ConnectPointNamesMatch_BSFixedString_BSFixedString(void* instance, void* payload);
extern int lambda_e75324c6_operator_call(void* context, ObjectReference* reference);
extern const void* anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;

int lambda_a0bd3c64_operator_call(EvaluationState* state, ObjectReference* reference)
{
    if (!(state->handle->instance != 0 &&
          reference->object->signature == anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr &&
          ConnectPointNamesMatch_BSFixedString_BSFixedString(state->handle->instance, &reference->object->payload))) {
        if (state->handle->instance == 0)
            return lambda_e75324c6_operator_call(state->context, reference);
        return 1;
    }
    return lambda_e75324c6_operator_call(state->context, reference);
}
}   // namespace ns_lambda_a0bd3c64_operator_call

// @f4 0x14021d440
namespace ns_lambda_e4fa9703_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    Object2* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xdf];
    void* m100; // +0x100
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern void* WorkshopStackedItemParentObject_pForm;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* Workshop_HandleUnsupportedItem(void*, void*);
void* ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(void*, void*, void*);
unsigned char TESObjectREFR_IsSpline(void*);

int lambda_e4fa9703_operator_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    int tmp2;
    StackObj20 tmp3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(apArg2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object4* value2 = (Object4*)tmp;
        unsigned char result2 = TESObjectREFR_IsSpline(tmp);
        if (result2 == 0)
        {
            Workshop_HandleUnsupportedItem(apArg1->m0->m0, value2);
            tmp2 = apArg1->m8->m0 + 1;
            if (WorkshopStackedItemParentObject_pForm != 0)
            {
                void* value6 = value2->m100;
                tmp3.m0 = apArg1->m0;
                tmp3.m8 = &tmp2;
                ExtraDataList_ForEachLinkedRefChild_lambda_e4fa9703(value6, &tmp3, WorkshopStackedItemParentObject_pForm);
            }
        }
        Object5* sub = (Object5*)&value2->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value2;
    }
    return 1;
}
}   // namespace ns_lambda_e4fa9703_operator_call

// @f4 0x14021d520
namespace ns_lambda_1e128cbe_operator_call {
struct ExtraDataList;
struct ReferenceHandle;
struct VisitState;
struct ReferenceFilter;
struct FormFileList;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct InventoryList;

struct FormHeader
{
    void* vtable;
    FormFileList* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceBits;

    void Release()
    {
        if (((_InterlockedExchangeAdd(&referenceBits, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct EventSinkArray
{
    void* sinks;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct ActorValueEventSource
{
    void* vtable;
    uint64_t lock;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemoves;
    bool dispatching;
};

struct ReferenceTransform
{
    float rotation[4];
    float position[4];
    TESBoundObject* baseObject;
};

struct TESObjectREFR
{
    FormHeader form;
    HandleReference handle;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    void* graphManager;
    void* keywordInterface;
    void* actorValueOwner;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraList;
};

struct ReferenceCollector
{
    ReferenceFilter* filter;
    const float* threshold;
};

struct VisitContext
{
    ReferenceCollector* collector;
    const uint32_t* depth;
};

extern VisitState* WorkshopStackedItemParentObject_pForm;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, TESObjectREFR** reference);
bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
void Workshop_PrepareToMoveStackedItem(TESObjectREFR* reference, ReferenceFilter* filter, float threshold);
void ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(ExtraDataList* extraList, const VisitContext* context, VisitState* state);

int lambda_1e128cbe_operator_call(const VisitContext* context, const ReferenceHandle* handle)
{
    TESObjectREFR* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &resolved);
    TESObjectREFR* reference = resolved;
    if (reference)
    {
        if (!TESObjectREFR_IsSpline(reference))
        {
            Workshop_PrepareToMoveStackedItem(reference, context->collector->filter, *context->collector->threshold);

            const uint32_t nextDepth = *context->depth + 1;
            VisitState* state = WorkshopStackedItemParentObject_pForm;
            if (state)
            {
                const VisitContext nested = { context->collector, &nextDepth };
                ExtraDataList_ForEachLinkedRefChild_lambda_1e128cbe(reference->extraList, &nested, state);
            }
        }
        reference->handle.Release();
    }
    return 1;
}
}   // namespace ns_lambda_1e128cbe_operator_call

// @f4 0x14021d600
namespace ns_lambda_19e96a0f_operator_call {
extern void* WorkshopStackedItemParentObject_pForm;

struct Inner {
    void** vtbl;
    long refCount;
};

struct Object {
    uint64_t unk00[2];
    uint32_t flags;
    uint32_t unk14;
    uint64_t unk18;
    Inner inner;
    uint64_t unk30[26];
    void* unk100;

    bool GetFlag11() const { return ((flags >> 11) & 1) != 0; }
};

struct Manager {
    void* unk00;
    uint32_t* count;
};

struct Pair {
    void* first;
    uint32_t* second;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* a, void** b);
bool TESObjectREFR_IsSpline(Object* a);
void TESObjectREFR_Enable(Object* a, int b);
void ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(void* a, Pair* b, void* c);

int32_t lambda_19e96a0f_operator_call(Manager* manager, void* arg)
{
    void* out = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(arg, &out);
    Object* obj = (Object*)out;
    if (obj != nullptr)
    {
        if (!TESObjectREFR_IsSpline(obj))
        {
            if (obj->GetFlag11())
            {
                TESObjectREFR_Enable(obj, 0);
            }
            uint32_t newCount = *manager->count + 1;
            if (WorkshopStackedItemParentObject_pForm != nullptr)
            {
                Pair p;
                p.first = manager->unk00;
                p.second = &newCount;
                ExtraDataList_ForEachLinkedRefChild_lambda_19e96a0f(obj->unk100, &p, WorkshopStackedItemParentObject_pForm);
            }
        }
        Inner* inner = (Inner*)((uint8_t*)obj + 0x20);
        if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0)
        {
            ((void(*)(Inner*))inner->vtbl[1])(inner);
        }
    }
    return 1;
}
}   // namespace ns_lambda_19e96a0f_operator_call

// @f4 0x14021d6e0
namespace ns_lambda_3425b214_operator_call {
class HandleRefObject
{
public:
	virtual ~HandleRefObject();
	virtual void DeleteThis();

	void DecRefHandle()
	{
		if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
			DeleteThis();
	}

	long refCount;
};

struct HandleTarget
{
	uint64_t unk00;
	uint64_t unk08;
	uint32_t flags;
	uint32_t unk14;
	uint64_t unk18;
	HandleRefObject handle;
	uint8_t unk30[0xd0];
	void* extraData;

	bool IsFlagged() const { return ((flags >> 11) & 1) != 0; }
};

struct HandleVisitContext
{
	void** owner;
	uint32_t* counter;
};

struct ExtraVisitArgs
{
	void** owner;
	uint32_t* index;
};

extern void* WorkshopStackedItemParentObject_pForm;

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* handle, HandleTarget** target);
bool TESObjectREFR_IsSpline(HandleTarget* target);
HandleTarget** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* owner);
void ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(void* extraData, ExtraVisitArgs* args, void* manager);

// Visits one handle: records flagged targets in the owner's slot and passes the next index to the extra data.
uint32_t lambda_3425b214_operator_call(HandleVisitContext* context, void* handle)
{
	HandleTarget* target = NULL;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &target);
	HandleTarget* object = target;
	if (!object)
		return 1;
	if (!TESObjectREFR_IsSpline(object))
	{
		if (object->IsFlagged())
		{
			void* owner = *context->owner;
			HandleTarget** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(owner);
			if (slot)
				*slot = object;
		}
		uint32_t index = *context->counter + 1;
		void* manager = WorkshopStackedItemParentObject_pForm;
		if (manager)
		{
			ExtraVisitArgs args = { context->owner, &index };
			ExtraDataList_ForEachLinkedRefChild_lambda_3425b214(object->extraData, &args, manager);
		}
	}
	object->handle.DecRefHandle();
	return 1;
}
}   // namespace ns_lambda_3425b214_operator_call

// @f4 0x14021d7d0
namespace ns_lambda_6cf27b34_operator_call {
struct RefBase {
    virtual void v0();
    virtual void Destroy();
    uint32_t ref;
};

struct Head {
    virtual void h0();
    char pad[8];
    uint32_t flags;         // 0x10
    bool Bit11() const { return (flags >> 11) & 1; }
    char pad2[0xc];
};

struct Form : Head, RefBase {
    char pad3[0xd0];
    void* component;        // 0x100
};

struct Args {
    void* a;
    uint32_t* b;
};

struct Owner {
    void* first;
    int* counter;
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* key, Form** out);
bool TESObjectREFR_IsSpline(Form* f);
void TESObjectREFR_Enable(Form* f, int arg);
void ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(void* component, Args* args, void* dat);
extern void* WorkshopStackedItemParentObject_pForm;

int lambda_6cf27b34_operator_call(Owner* self, void* key)
{
    Form* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(key, &found);
    Form* form = found;
    if (form) {
        if (!TESObjectREFR_IsSpline(form)) {
            if (form->Bit11())
                TESObjectREFR_Enable(form, 0);
            uint32_t count = *self->counter + 1;
            void* dat = WorkshopStackedItemParentObject_pForm;
            if (dat) {
                Args args;
                args.a = self->first;
                args.b = &count;
                ExtraDataList_ForEachLinkedRefChild_lambda_6cf27b34(form->component, &args, dat);
            }
        }
        RefBase* b = form;
        if (((_InterlockedExchangeAdd((long*)&b->ref, -1) - 1) & 0x3ff) == 0)
            b->Destroy();
    }
    return 1;
}
}   // namespace ns_lambda_6cf27b34_operator_call

// @f4 0x14021d8b0
namespace ns_lambda_7ea01dca_operator_call {
struct ExtraDataList;
struct ReferenceHandle;
struct VisitState;
struct ReferenceSet;
struct FormFileList;
struct TESObjectCELL;
struct TESBoundObject;
struct LoadedReferenceData;
struct InventoryList;

struct FormHeader
{
    void* vtable;
    FormFileList* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceBits;

    void Release()
    {
        if ((_InterlockedDecrement(&referenceBits) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct EventSinkArray
{
    void* sinks;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct ActorValueEventSource
{
    void* vtable;
    uint64_t lock;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemoves;
    bool dispatching;
};

struct ReferenceTransform
{
    float rotation[4];
    float position[4];
    TESBoundObject* baseObject;
};

struct TESObjectREFR
{
    FormHeader form;
    HandleReference handle;
    void* activeGraphSink;
    void* animationGraphSink;
    void* inventorySink;
    void* graphManager;
    void* keywordInterface;
    void* actorValueOwner;
    ActorValueEventSource actorValueEvents;
    TESObjectCELL* parentCell;
    ReferenceTransform transform;
    LoadedReferenceData* loadedData;
    InventoryList* inventory;
    ExtraDataList* extraList;
};

struct ReferenceCollector
{
    ReferenceSet* visited;
};

struct VisitContext
{
    ReferenceCollector* collector;
    const uint32_t* depth;
};

extern VisitState* WorkshopStackedItemParentObject_pForm;

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ReferenceHandle* handle, TESObjectREFR** reference);
bool TESObjectREFR_IsSpline(TESObjectREFR* reference);
void BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(ReferenceSet* visited, TESObjectREFR** key, TESObjectREFR** value);
void ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(ExtraDataList* extraList, const VisitContext* context, VisitState* state);

int lambda_7ea01dca_operator_call(const VisitContext* context, const ReferenceHandle* handle)
{
    TESObjectREFR* resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, &resolved);
    TESObjectREFR* reference = resolved;
    if (reference)
    {
        if (!TESObjectREFR_IsSpline(reference))
        {
            TESObjectREFR* key = reference;
            BSTBTreePolicy_SetAtImpl_TESObjectREFR_TESObjectREFR(context->collector->visited, &key, &key);

            const uint32_t nextDepth = *context->depth + 1;
            if (WorkshopStackedItemParentObject_pForm)
            {
                const VisitContext nested = { context->collector, &nextDepth };
                ExtraDataList_ForEachLinkedRefChild_lambda_7ea01dca(reference->extraList, &nested, WorkshopStackedItemParentObject_pForm);
            }
        }
        reference->handle.Release();
    }
    return 1;
}
}   // namespace ns_lambda_7ea01dca_operator_call

// @f4 0x14021d9a0
namespace ns_lambda_2babbac5_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    float m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0xdf];
    void* m100; // +0x100
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


extern void* WorkshopStackedItemParentObject_pForm;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* Workshop_PrepareToMoveStackedItem(void*, void*, float);
void* ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(void*, void*, void*);
unsigned char TESObjectREFR_IsSpline(void*);

int lambda_2babbac5_operator_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    int tmp2;
    StackObj20 tmp3;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(apArg2, &tmp);
    void* value11 = tmp;
    if (tmp != 0)
    {
        Object5* value2 = (Object5*)tmp;
        unsigned char result2 = TESObjectREFR_IsSpline(tmp);
        if (result2 == 0)
        {
            Workshop_PrepareToMoveStackedItem(value2, apArg1->m0->m0, apArg1->m0->m8->m0);
            tmp2 = apArg1->m8->m0 + 1;
            if (WorkshopStackedItemParentObject_pForm != 0)
            {
                void* value6 = value2->m100;
                tmp3.m0 = apArg1->m0;
                tmp3.m8 = &tmp2;
                ExtraDataList_ForEachLinkedRefChild_lambda_2babbac5(value6, &tmp3, WorkshopStackedItemParentObject_pForm);
            }
        }
        Object6* sub = (Object6*)&value2->m20;
        long result5 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result5 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
        value11 = value2;
    }
    return 1;
}
}   // namespace ns_lambda_2babbac5_operator_call

// @f4 0x14021da80
namespace ns_lambda_5f65c589_operator_call {
class ObjectRefHandle
{
public:
    ObjectRefHandle() {}

    uint32_t handle;
};

class TESForm
{
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm
{
public:
    ObjectRefHandle GetHandle();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

extern const void* MapMarkerRefType_DO_pForm;

struct HandleEntry
{
    const void* owner;
    uint32_t formID;
};

struct HandleSearch
{
    HandleEntry* current;
    int* result;
    ObjectRefHandle** handle;

    int lambda_5f65c589_operator_call(const HandleEntry& entry);
};

// Records the entry and, when it belongs to the tracked owner, resolves its
// reference handle; returns 0 to stop the walk, 1 to continue.
int HandleSearch::lambda_5f65c589_operator_call(const HandleEntry& entry)
{
    current->owner = entry.owner;
    current->formID = entry.formID;
    HandleEntry* item = current;
    ObjectRefHandle** out = handle;
    int value = 1;
    if (MapMarkerRefType_DO_pForm && item->owner == MapMarkerRefType_DO_pForm)
    {
        TESForm* form = TESForm_GetFormByNumericID(item->formID);
        if (form && form->formType == 0x40)
        {
            **out = static_cast<TESObjectREFR*>(form)->GetHandle();
        }
        value = 0;
    }
    *result = value;
    return *result;
}
}   // namespace ns_lambda_5f65c589_operator_call

// @f4 0x14021db30
namespace ns_lambda_df16a1f2_operator_call {
uint64_t Workshop_AggregateItemAndCount_TESForm(uint64_t, uint64_t, uint32_t);

uint32_t lambda_df16a1f2_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1);
    Workshop_AggregateItemAndCount_TESForm(value2, arg2, (value3 > static_cast<uint32_t>(arg3)) ? value4 : static_cast<uint32_t>(arg3));
    return 1;
}
}   // namespace ns_lambda_df16a1f2_operator_call

// @f4 0x14021db70
namespace ns_lambda_ecc49ca6_operator_call {
struct Target;
void Workshop_AggregateItemAndCount_TESForm(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ecc49ca6_operator_call(Target** slot)
{
    Workshop_AggregateItemAndCount_TESForm(*slot);
    return 1;
}
}   // namespace ns_lambda_ecc49ca6_operator_call

// @f4 0x14021dbb0
namespace ns_lambda_85e211b4_operator_call {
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
int lambda_85e211b4_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_85e211b4_operator_call

// @f4 0x14021dc10
namespace ns_lambda_1e44b046_operator_call {
uint64_t BGSConstructibleObject_FindRecipe(uint64_t);
uint64_t lambda_b620b0be_operator_call(uint64_t, uint64_t);

uint32_t lambda_1e44b046_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value41 = *reinterpret_cast<const uint8_t*>(arg3 + 0x6);
    if (!(value41 != 0)) {
        const uint64_t value111 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint8_t value141 = *reinterpret_cast<const uint8_t*>(value111);
        if ((value141 == 0) || !((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(arg2 + 0x10)) >> 7)) & 1) != 0)) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
            const uint64_t callResult411 = BGSConstructibleObject_FindRecipe(arg2);
            if (!((callResult411 == 0) || ((static_cast<uint8_t>(((*reinterpret_cast<const uint32_t*>(callResult411 + 0x10)) >> 5)) & 1) != 0))) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value341);
                lambda_b620b0be_operator_call(value621, callResult411);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_1e44b046_operator_call

// @f4 0x14021dc80
namespace ns_lambda_4f1c626a_operator_call {
uint64_t Workshop_AggregateItemAndCount_TESForm(uint64_t, uint64_t, uint32_t);

uint32_t lambda_4f1c626a_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
    if (value1 != 8) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value3);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value3);
    Workshop_AggregateItemAndCount_TESForm(value4, arg2, (value5 > static_cast<uint32_t>(arg3)) ? value6 : static_cast<uint32_t>(arg3));
    return 1;
}
}   // namespace ns_lambda_4f1c626a_operator_call

// @f4 0x14021dcc0
namespace ns_lambda_b40b585f_operator_call {
// src: PC_PDB_2019 0x14021dcc0 (callees: BGSObjectInstanceExtra::GetModFromID(unsigned int),
//      BGSConstructibleObject::FindRecipe(TESForm const*); a for-each callback over an instance's mod entries)

class TESForm
{
public:
    bool TestFormFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }

    void* vtable00;
    uint64_t unk08;
    uint32_t formFlags;   // 10
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod : public TESForm
        {
        };
    }
}

class BGSConstructibleObject : public TESForm
{
public:
    static BGSConstructibleObject* FindRecipe(const TESForm* form);
};

class BGSObjectInstanceExtra
{
public:
    static BGSMod::Attachment::Mod* GetModFromID(uint32_t id);
};

struct ModEntry
{
    uint32_t modID;     // 00
    uint8_t index;      // 04
    uint8_t rank;       // 05
    uint8_t disabled;   // 06
};

struct RecipeList;
void lambda_b620b0be_operator_call(RecipeList* list, BGSConstructibleObject* recipe);

struct Captures
{
    bool* skipFlagged;
    RecipeList** recipes;
};

struct Callback
{
    uint32_t lambda_b40b585f_operator_call(const ModEntry& entry) const;

    Captures* captures;
};

uint32_t Callback::lambda_b40b585f_operator_call(const ModEntry& entry) const
{
    BGSMod::Attachment::Mod* mod = BGSObjectInstanceExtra::GetModFromID(entry.modID);
    if (mod) {
        const Captures* c = captures;
        if (!entry.disabled && (!*c->skipFlagged || !mod->TestFormFlag(7))) {
            RecipeList** recipes = c->recipes;
            BGSConstructibleObject* recipe = BGSConstructibleObject::FindRecipe(mod);
            if (recipe && !recipe->TestFormFlag(5)) {
                lambda_b620b0be_operator_call(*recipes, recipe);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_b40b585f_operator_call

// @f4 0x14021e1f0
namespace ns_std_function_ctor_lambda_054c0f92 {
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* heap, int* flag);
extern "C" void* MemoryManager_Allocate(void* heap, size_t sz, uint32_t a3, uint32_t a4);
extern "C" __declspec(dllimport) __declspec(noreturn) void __cdecl imp_Xbad_alloc_std_YAXXZ_address();
extern "C" void* std_Func_impl_vftable_4;

struct Lambda {
    uint64_t f0;
    uint64_t f8;
};

struct Impl {
    void* vftable;
    uint64_t f0;
    uint64_t f8;
};

struct Func {
    uint8_t unk00[0x18];
    Impl* impl;

    Func(const Lambda& fn);
};

// src: PC_PDB_2019 0x14021e1f0
Func::Func(const Lambda& fn) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Impl* p = (Impl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (!p) {
        imp_Xbad_alloc_std_YAXXZ_address();
    }
    p->vftable = &std_Func_impl_vftable_4;
    p->f0 = fn.f0;
    p->f8 = fn.f8;
    impl = p;
}
}   // namespace ns_std_function_ctor_lambda_054c0f92

// @f4 0x14021e2b0
namespace ns_std_function_ctor_lambda_0fbe6c20 {
extern "C" {
    extern uint64_t MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
    extern const void* const std_Func_impl_vftable_9[];
    __declspec(dllimport, noreturn) void imp_Xbad_alloc_std_YAXXZ();
    void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
    void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);
}

struct SourcePair
{
    uint64_t first;
    uint64_t second;
};

struct FuncImpl
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
};

struct CallableHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* callable;
};

CallableHolder* std_function_ctor_lambda_0fbe6c20(CallableHolder* holder, const SourcePair* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (!impl)
        imp_Xbad_alloc_std_YAXXZ();

    impl->vtable = std_Func_impl_vftable_9;
    impl->unk08 = source->first;
    impl->unk10 = source->second;
    holder->callable = impl;

    return holder;
}
}   // namespace ns_std_function_ctor_lambda_0fbe6c20

// @f4 0x14021e5b0
namespace ns_std_function_ctor_lambda_99b9e662 {
extern "C" {

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_8[];
extern void (*imp_Xbad_alloc_std_YAXXZ_address)();

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

}

struct FuncImpl {
    const void* const* vtable;
    uint64_t data0;
    uint64_t data1;
    uint64_t unk18;
};

struct Source {
    uint64_t data0;
    uint64_t data1;
};

struct Container {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    FuncImpl* func;
};

Container* std_function_ctor_lambda_99b9e662(Container* target, const Source* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (impl == 0) {
        imp_Xbad_alloc_std_YAXXZ_address();
        __assume(0);
    }

    impl->vtable = std_Func_impl_vftable_8;
    impl->data0 = source->data0;
    impl->data1 = source->data1;
    target->func = impl;
    return target;
}
}   // namespace ns_std_function_ctor_lambda_99b9e662

// @f4 0x14021e6e0
namespace ns_std_function_ctor_lambda_ad2bacf6 {
extern "C" uint64_t MemoryManager_Instance_cbuffer;
extern "C" int MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_impl_vftable_2[];

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
}
extern "C" void MemoryManager_UpdateInitState(uint64_t*, int*);
extern "C" void* MemoryManager_Allocate(uint64_t*, size_t, int, int);

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Impl {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Holder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Impl* impl;
};

Holder* std_function_ctor_lambda_ad2bacf6(Holder* holder, const Source* source)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    Impl* impl = (Impl*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, 0);
    if (!impl)
        std::_Xbad_alloc();

    impl->vtable = std_Func_impl_vftable_2;
    impl->unk08 = source->unk00;
    impl->unk10 = source->unk08;
    impl->unk18 = source->unk10;
    impl->unk20 = source->unk18;
    holder->impl = impl;
    return holder;
}
}   // namespace ns_std_function_ctor_lambda_ad2bacf6

// @f4 0x14021e7b0
namespace ns_std_function_ctor_lambda_c29ad068 {
// The local static's one-time guard and the object it guards.  src: modding community (game memory manager)
extern uint32_t MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

// Game allocator: this in rcx, byte count, alignment, aligned flag.
extern "C" void* MemoryManager_Allocate(void* mgr, uint64_t bytes, uint32_t align, uint8_t aligned);
// Local-static initializer: object pointer and guard.
extern "C" void MemoryManager_UpdateInitState(void* obj, uint32_t* guard);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

// vtable of the std::function implementation stored in the block.  src: RTTI/vtable
extern void* std_Func_impl_vftable_11;

struct Lambda {
    void* a;
    void* b;
};

struct Holder {
    unsigned char pad[0x18];
    void* callback;
};

Holder* std_function_ctor_lambda_c29ad068(Holder* self, Lambda* lambda)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* raw = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 32, 0, 0);
    void* block = raw;
    if (!raw)
        std::_Xbad_alloc();

    *(void**)block = (void*)&std_Func_impl_vftable_11;
    ((void**)block)[1] = lambda->a;
    ((void**)block)[2] = lambda->b;
    self->callback = block;
    return self;
}
}   // namespace ns_std_function_ctor_lambda_c29ad068

// @f4 0x14021e9c0
namespace ns_BSTArray_Add_TESBoundObject_u_int_Workshop {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_TESBoundObject_u_int_Workshop(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_TESBoundObject_u_int_Workshop(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace ns_BSTArray_Add_TESBoundObject_u_int_Workshop

// @f4 0x14021ea30
namespace ns_BSTArray_Add_TESForm_u_int {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_TESForm_u_int(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray::BSTArray_Add_TESForm_u_int(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace ns_BSTArray_Add_TESForm_u_int

// @f4 0x14021eb60
namespace ns_BSTObjectArena_Add_Workshop {
extern "C" void* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" uint32_t BSTObjectArena_Add_Workshop(Cls* self, void** out)
{
    void* p = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(self);
    if (p != nullptr) {
        *static_cast<void**>(p) = *out;
    }
    uint32_t result = self->count - 1;
    void* obj = *out;
    if (obj != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(static_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if (((prev - 1) & 0x3FF) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return result;
}
}   // namespace ns_BSTObjectArena_Add_Workshop

// @f4 0x14021ebc0
namespace ns_BSTArray_Add_Workshop_2 {
struct RefCount {
    void** methods;
    volatile long references;

    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(void*);
            reinterpret_cast<Destroy>(methods[1])(this);
        }
    }
};

struct Ref {
    char pad[0x20];
    RefCount count;

    void AddRef() { _InterlockedIncrement(&count.references); }
    void Release() { count.Release(); }
};

struct RefPtr { Ref* p; };

struct Item {
    Ref* ref;     // 0x00
    float value;            // 0x08
    uint32_t pad0c;
    int flags;              // 0x10
    uint32_t pad14;
};

class Array : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;

    uint32_t BSTArray_Add_Workshop_2(RefPtr* item, float value, int flags);
};

uint32_t Array::BSTArray_Add_Workshop_2(RefPtr* item, float value, int flags)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Item));
    if (index != 0xffffffff)
    {
        Ref* p = item->p;
        if (p)
            p->AddRef();
        Item* slot = &((Item*)data)[index];
        if (slot)
        {
            slot->value = value;
            slot->ref = p;
            slot->flags = flags;
        }
        if (p)
            p->Release();
    }
    if (item->p)
        item->p->Release();
    return index;
}
}   // namespace ns_BSTArray_Add_Workshop_2

// @f4 0x14021ecb0
namespace ns_BSTArray_Add_NiPointer_PlayerCharacter_Workshop {
struct ScrapHeap;

// Array block taken from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    virtual void v00();    // +0x00 vtable
    void** data;           // +0x08
    uint32_t capacity;     // +0x10
};

// Handle-counted part of a tracked object: reference count in the low ten bits of a flags word.
class HandleRefObject
{
public:
    virtual ~HandleRefObject();    // vtable slot 0
    virtual void DeleteThis();     // vtable slot 1

    volatile long refCountAndFlags;    // +0x08

    void IncRef() { _InterlockedIncrement(&refCountAndFlags); }
    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Tracked object: the counted part sits behind 0x20 bytes of object data.
class TrackedObject
{
public:
    void* unknown00;             // +0x00
    void* unknown08;             // +0x08
    void* unknown10;             // +0x10
    void* unknown18;             // +0x18
    HandleRefObject counted;     // +0x20
};

// BSTArray<TrackedObject*, BSScrapArrayAllocator>: allocator at +0, element count at +0x18.
class TrackedArray : BSScrapArrayAllocator
{
public:
    BSTArrayBase base;    // +0x18

    uint32_t BSTArray_Add_NiPointer_PlayerCharacter_Workshop(TrackedObject** value);
};

// Stores the counted pointer in a new element and hands its reference over to the array.
uint32_t TrackedArray::BSTArray_Add_NiPointer_PlayerCharacter_Workshop(TrackedObject** value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(TrackedObject*));
    if (index != (uint32_t)-1) {
        TrackedObject* object = *value;
        if (object)
            object->counted.IncRef();
        TrackedObject** slot = reinterpret_cast<TrackedObject**>(data) + index;
        if (slot != nullptr) {
            *slot = object;
            if (object)
                object->counted.IncRef();
        }
        if (object)
            object->counted.DecRef();
    }
    if (*value)
        (*value)->counted.DecRef();
    return index;
}
}   // namespace ns_BSTArray_Add_NiPointer_PlayerCharacter_Workshop

// @f4 0x14021ee30
namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Workshop {
struct ScratchHeap;
struct EntryPage;
struct QueueEntry;

struct PagedEntryList {
    ScratchHeap* heap;
    EntryPage* firstPage;
    EntryPage* tailPage;
    EntryPage* activePage;
    EntryPage* recycledPages;
    QueueEntry** writeCursor;
    QueueEntry** readCursor;
    uint32_t count;
};

struct EntryLocation {
    QueueEntry** slot;
};

uint32_t Find_Workshop_27(const PagedEntryList*, QueueEntry* const& entry, EntryLocation* location);
QueueEntry** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(PagedEntryList*);

uint32_t AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Workshop(PagedEntryList* list, QueueEntry* const& entry)
{
    EntryLocation location;
    uint32_t index = Find_Workshop_27(list, entry, &location);
    if (index == UINT32_MAX) {
        index = list->count;
        QueueEntry** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(list);
        if (slot)
            *slot = entry;
    }
    return index;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Workshop

// @f4 0x14021ee80
namespace ns_AddUnique_TESObjectREFR_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_TESObjectREFR_BSScrapArrayAllocator(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSScrapArrayAllocator

// @f4 0x14021ef30
namespace ns_AddUnique_TESObjectREFR_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_TESObjectREFR_BSTArrayHeapAllocator(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_TESObjectREFR_BSTArrayHeapAllocator

// @f4 0x14021efe0
namespace ns_AddUnique_Workshop {
uint64_t Find_Workshop_34(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSTObjectArena_Reserve_Workshop(uint64_t);

uint64_t AddUnique_Workshop(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = Find_Workshop_34(arg1, arg2, arg3, arg4);
    if (!(static_cast<uint32_t>(callResult1) != 0xffffffffu)) {
        const uint64_t callResult2 = BSTObjectArena_Reserve_Workshop(arg1);
        if (!(callResult2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2);
            *reinterpret_cast<uint32_t*>(callResult2) = value3;
            const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x4) = value5;
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
            *reinterpret_cast<uint32_t*>(callResult2 + 0x8) = value7;
            const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
            return static_cast<uint64_t>((value9 - 1));
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return static_cast<uint64_t>((value3 - 1));
    }
    return callResult1;
}
}   // namespace ns_AddUnique_Workshop

// @f4 0x14021f030
namespace ns_AddUnique_hknpBodyId_BSTObjectArenaScrapAlloc_32 {
struct ChunkedQueue
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;

    unsigned int* AddEntry();
};

int Find_Workshop_35(ChunkedQueue* queue, const uint32_t* value, uint32_t* outValue);

uint32_t AddUnique_hknpBodyId_BSTObjectArenaScrapAlloc_32(ChunkedQueue* queue, const uint32_t* value)
{
    uint32_t outValue;
    uint32_t index = Find_Workshop_35(queue, value, &outValue);
    if (index == -1)
    {
        index = queue->unknown038;
        unsigned int* entry = queue->AddEntry();
        if (entry != NULL)
            *entry = *value;
    }
    return index;
}
}   // namespace ns_AddUnique_hknpBodyId_BSTObjectArenaScrapAlloc_32

// @f4 0x14021f080
namespace ns_AddUnique_Workshop_2 {
class TESObjectREFR;

template <unsigned int BITS, unsigned int MASK>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
    bool operator==(const BSUntypedPointerHandle& rhs) const { return m_handle == rhs.m_handle; }
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }

    uint32_t Find(const T& val) const {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == val) {
                found = i;
            }
        }
        return found;
    }

    uint32_t Add(const T& val) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu) {
            new (&(*this)[idx]) T(val);
        }
        return idx;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x14021f080
template <>
unsigned int AddUnique<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>(
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& arArray,
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arValue) {
    uint32_t found = arArray.Find(arValue);
    if (found == 0xFFFFFFFFu) {
        found = arArray.Add(arValue);
    }
    return found;
}
}   // namespace ns_AddUnique_Workshop_2

// @f4 0x14021f130
namespace ns_Workshop_AggregateItemAndCount_TESBoundObject {
struct Entry {
    void* item;
    uint32_t count;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }

    void Workshop_AggregateItemAndCount_TESBoundObject(void* item, uint32_t count);
};

void ScrapArray::Workshop_AggregateItemAndCount_TESBoundObject(void* item, uint32_t count)
{
    if (!item || !count) {
        return;
    }

    for (Entry& e : *this) {
        if (e.item == item) {
            e.count += count;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != 0xffffffff) {
        Entry* slot = (Entry*)((uint8_t*)data + (uint64_t)index * sizeof(Entry));
        if (slot) {
            slot->item = item;
            slot->count = count;
        }
    }
}
}   // namespace ns_Workshop_AggregateItemAndCount_TESBoundObject

// @f4 0x14021f1f0
namespace ns_Workshop_AggregateItemAndCount_TESForm {
// addr: 0x14021f1f0
// src: reasoned from PC_PDB_2019 0x14021f1f0
// Workshop::AggregateItemAndCount<TESForm>(arArray, apItem, aCount)

class TESForm;
class BSScrapArrayAllocator;

struct Tuple
{
    TESForm* first;     // 0x00
    uint32_t second;    // 0x08
};

struct ScrapArray
{
    void* allocator;            // 0x00
    Tuple* data;      // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

void Workshop_AggregateItemAndCount_TESForm(ScrapArray& arArray, TESForm* apItem, uint32_t aCount)
{
    if (!apItem || !aCount)
        return;

    Tuple* pIter = arArray.base.size == 0 ? 0 : arArray.data;
    Tuple* pEnd = arArray.base.size == 0 ? 0 : arArray.data + arArray.base.size;
    for (; pIter != pEnd; ++pIter)
    {
        if (pIter->first == apItem)
        {
            pIter->second += aCount;
            return;
        }
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(&arArray));
    uint32_t index = arArray.base.AddUninitialized(functor, arArray.capacity, sizeof(Tuple));
    if (index != 0xffffffff)
    {
        Tuple* pEntry = &arArray.data[index];
        if (pEntry)
        {
            pEntry->first = apItem;
            pEntry->second = aCount;
        }
    }
}
}   // namespace ns_Workshop_AggregateItemAndCount_TESForm

// @f4 0x14021f480
namespace ns_BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int

// @f4 0x14021f4a0
namespace ns_BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_PowerUtils_GridConnection_PowerUtils_GridConnection_u_int_BSIntToType_8

// @f4 0x14021f4c0
namespace ns_ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator {
// ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator: gives every item of an array of heap blocks back to the heap, then empties the array (its buffer goes
// back too when asked). The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BlockArray
{
    void ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(bool release);

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    void clear(bool release)
    {
        if (allocator.data)
        {
            if (release)
                allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BlockArray::ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator(bool release)
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    clear(release);
}
}   // namespace ns_ClearArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator

// @f4 0x14021f580
namespace ns_ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void PowerUtils_PowerGrid_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            PowerUtils_PowerGrid_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace ns_ClearArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator

// @f4 0x14021f650
namespace ns_ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct OwnedEntry {
    unsigned char pad[0x10];
    unsigned char member[8];
};
void Workshop_WorkshopMenuNode_Clear(OwnedEntry*) throw();
void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor(void*) throw();

struct OwnedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;
};

void ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(OwnedEntryArray* self, bool freeBlock)
{
    OwnedEntry** it = self->entries.size == 0 ? 0 : (OwnedEntry**)self->allocator.data;
    OwnedEntry** last = self->entries.size == 0 ? 0 : (OwnedEntry**)self->allocator.data + self->entries.size;
    for (; it != last; ++it) {
        OwnedEntry* entry = *it;
        if (entry) {
            Workshop_WorkshopMenuNode_Clear(entry);
            BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor(entry->member);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(entry, false);
        }
    }
    if (self->allocator.data) {
        if (freeBlock)
            self->allocator.Deallocate();
        self->entries.size = 0;
    }
}
}   // namespace ns_ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator

// @f4 0x14021f8e0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Workshop {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Workshop

// @f4 0x14021f9b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Workshop_2 {
// Two-part key: equal when both halves are equal.  src: reasoned (compare from use)
struct ScatterTableKey
{
    uint32_t first;
    uint32_t second;
    bool operator==(const ScatterTableKey& other) const { return first == other.first && second == other.second; }
};

struct ScatterTableEntry
{
    ScatterTableKey key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const ScatterTableKey* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Workshop_2

// @f4 0x140220020
namespace ns_BSTArray_ConstructItems_Workshop {
class TESFileArray;
struct TESFileContainer { const TESFileArray* array; };
class TESForm {
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class HandleManager;
template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
};
template<class Interface>
class BSPointerHandleSmartPointer {
public:
    typename Interface::Object* ptr;
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& other) : ptr(other.ptr) {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    ~BSPointerHandleSmartPointer() throw() {
        if (ptr)
            ptr->DecRefCount();
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefrPointer;

template<class A, class B>
struct BSTTuple2 {
    A first;
    B second;
    BSTTuple2(A a, B b) : first(a), second(b) {}
};
template<class A, class B, class C>
struct BSTTuple3 : BSTTuple2<A, B> {
    C third;
    BSTTuple3(A a, B b, C c) : BSTTuple2<A, B>(a, b), third(c) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};
typedef BSTTuple3<TESObjectREFR*, float, unsigned> Entry;
template<> template<>
// src: PC_PDB_2019 0x140220020
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<RefrPointer, float, int>(
    unsigned aiStartIndex, unsigned aiCount, RefrPointer aP0, float aP1, int aP2) {
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0.ptr, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_Workshop

// @f4 0x140220180
namespace ns_BSTArray_CopyTo_BSTArray_TESObjectREFR_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_BSTArray_TESObjectREFR_BSTArrayHeapAllocator(const Unknown_Array* source, Unknown_Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_TESObjectREFR_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_TESObjectREFR_BSTArrayHeapAllocator

// @f4 0x140220310
namespace ns_BSTArray_CopyTo_Workshop {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class TESBoundObject;

// An object and a count.  src: PC_PDB_2019 0x140220310 (BSTTuple<TESBoundObject*, unsigned int>)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}
    Unknown_Tuple& operator=(const Unknown_Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    TESBoundObject* first;
    uint32_t second;
};

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_Tuple* item) : item(item) {}
    const Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_Tuple* item;
};

class Unknown_Array;

bool BSTArray_SetSize_Workshop(Unknown_Array* array, uint32_t size);

// A BSTArray of tuples on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Tuple& operator[](uint32_t index) { return static_cast<Unknown_Tuple*>(data)[index]; }
};

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArray of tuples on the scrap heap.  src: PC_PDB_2019 0x140220310
class Unknown_ScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<const Unknown_Tuple*>(pBuffer);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Tuple*>(pBuffer) + size;
        }
        return Unknown_Iterator(last);
    }

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_Workshop(Unknown_Array& arDestArray) const;
};

// src: PC_PDB_2019 0x140220310
bool Unknown_ScrapArray::BSTArray_CopyTo_Workshop(Unknown_Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize_Workshop(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Tuple));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_Workshop

// @f4 0x1402204a0
namespace ns_BSTObjectArena_CopyTo_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator {
class bhkNPCollisionObject;
class ScrapHeap;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // src: f4decomp_symbols.json (BSTArray<bhkNPCollisionObject*,BSTArrayHeapAllocator>::SetSize)
    bool BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize(uint32_t auiSize);

    uint32_t GetSize() const { return size; }
    void Add(bhkNPCollisionObject* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(bhkNPCollisionObject*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            bhkNPCollisionObject** pSlot = static_cast<bhkNPCollisionObject**>(data) + index;
            if (pSlot) {
                *pSlot = item;
            }
        }
    }
    bool SetAllocSize(uint32_t auiSize)
    {
        if (capacity < auiSize) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            return BSTArrayBase_SetAllocSize(this, functor, capacity, auiSize, sizeof(bhkNPCollisionObject*));
        }
        return true;
    }
    bhkNPCollisionObject*& operator[](uint32_t auiIndex) { return static_cast<bhkNPCollisionObject**>(data)[auiIndex]; }
};

// The scrap-heap allocator of an object arena.  src: PC_PDB_2019 BSTObjectArenaScrapAllocBase
class BSTObjectArenaScrapAllocBase {
public:
    ScrapHeap* pScrapHeap;
};

// src: PC_PDB_2019 BSTObjectArenaScrapAlloc
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
};

// BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32>: objects kept in pages of 32.
// src: PC_PDB_2019 0x1402204a0
class Unknown_Arena : public BSTObjectArenaScrapAlloc {
public:
    // src: PC_PDB_2019 (BSTObjectArena<...>::Page)
    struct Page {
        bhkNPCollisionObject* cBuffer[32];
        Page* pNext;
    };

    // A position in the arena: the item and its page.
    class const_iterator {
    public:
        const_iterator(bhkNPCollisionObject** apPos, Page* apPage) : pPos(apPos), pPage(apPage) {}

        bhkNPCollisionObject* const& operator*() const { return *pPos; }
        const_iterator& operator++()
        {
            bhkNPCollisionObject** pEnd = pPage->cBuffer + 32;
            ++pPos;
            if (pPos >= pEnd) {
                pPage = pPage->pNext;
                if (pPage) {
                    pPos = pPage->cBuffer;
                }
            }
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return pPos != other.pPos; }

        bhkNPCollisionObject** pPos;
        Page* pPage;
    };

    const_iterator end() const
    {
        bhkNPCollisionObject** pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->cBuffer + 32) {
            Page* pNext = pCurr->pNext;
            if (pNext) {
                pPos = pNext->cBuffer;
            }
        }
        return const_iterator(pPos, nullptr);
    }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : nullptr, pHead);
    }

    // Copies every object of the arena into arDestArray; false when arDestArray cannot grow.
    bool BSTObjectArena_CopyTo_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator(Unknown_Array& arDestArray) const;

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    bhkNPCollisionObject** pCurrAddPos;
    bhkNPCollisionObject** pCurrHeadPos;
    uint32_t Size;
};

bool Unknown_Arena::BSTObjectArena_CopyTo_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator(Unknown_Array& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.GetSize() >= Size) {
        uint32_t i = 0;
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            arDestArray[i++] = *it;
        }
        arDestArray.BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_SetSize(Size);
        bResult = true;
    } else if (arDestArray.SetAllocSize(Size)) {
        uint32_t i = 0;
        uint32_t uiOldSize = arDestArray.GetSize();
        for (const_iterator it = begin(), last = end(); it != last; ++it) {
            if (i < uiOldSize) {
                arDestArray[i++] = *it;
            } else {
                arDestArray.Add(*it);
            }
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator

// @f4 0x140220720
namespace ns_Find_Workshop {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTEventSink<Workshop::BuildableAreaEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_BuildableAreaEvent* a, const BSTEventSinkWorkshop_BuildableAreaEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key, uint32_t start, BSTEventSinkWorkshop_BuildableAreaEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop

// @f4 0x140220770
namespace ns_Find_Workshop_2 {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_2(BSTEventSinkWorkshop_BuildableAreaEventPtrArray& array, BSTEventSinkWorkshop_BuildableAreaEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_2

// @f4 0x1402207c0
namespace ns_Find_Workshop_3 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTEventSink<Workshop::ItemDestroyedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemDestroyedEvent* a, const BSTEventSinkWorkshop_ItemDestroyedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_3(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemDestroyedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_3

// @f4 0x140220810
namespace ns_Find_Workshop_4 {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_4(BSTEventSinkWorkshop_ItemDestroyedEventPtrArray& array, BSTEventSinkWorkshop_ItemDestroyedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_4

// @f4 0x140220860
namespace ns_Find_Workshop_5 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTEventSink<Workshop::ItemGrabbedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemGrabbedEvent* a, const BSTEventSinkWorkshop_ItemGrabbedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_5(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemGrabbedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_5

// @f4 0x1402208b0
namespace ns_Find_Workshop_6 {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_6(BSTEventSinkWorkshop_ItemGrabbedEventPtrArray& array, BSTEventSinkWorkshop_ItemGrabbedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_6

// @f4 0x140220900
namespace ns_Find_Workshop_7 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemMovedEvent>*, BSTEventSink<Workshop::ItemMovedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemMovedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemMovedEvent* a, const BSTEventSinkWorkshop_ItemMovedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_7(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemMovedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_7

// @f4 0x140220950
namespace ns_Find_Workshop_8 {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_8(BSTEventSinkWorkshop_ItemMovedEventPtrArray& array, BSTEventSinkWorkshop_ItemMovedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_8

// @f4 0x1402209a0
namespace ns_Find_Workshop_9 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTEventSink<Workshop::ItemPlacedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemPlacedEvent* a, const BSTEventSinkWorkshop_ItemPlacedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_9(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemPlacedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_9

// @f4 0x1402209f0
namespace ns_Find_Workshop_10 {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_10(BSTEventSinkWorkshop_ItemPlacedEventPtrArray& array, BSTEventSinkWorkshop_ItemPlacedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_10

// @f4 0x140220a40
namespace ns_Find_Workshop_11 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTEventSink<Workshop::ItemRepairedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemRepairedEvent* a, const BSTEventSinkWorkshop_ItemRepairedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_11(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemRepairedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_11

// @f4 0x140220a90
namespace ns_Find_Workshop_12 {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_12(BSTEventSinkWorkshop_ItemRepairedEventPtrArray& array, BSTEventSinkWorkshop_ItemRepairedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_12

// @f4 0x140220ae0
namespace ns_Find_Workshop_13 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTEventSink<Workshop::ItemScrappedEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_ItemScrappedEvent* a, const BSTEventSinkWorkshop_ItemScrappedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_13(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key, uint32_t start, BSTEventSinkWorkshop_ItemScrappedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_13

// @f4 0x140220b30
namespace ns_Find_Workshop_14 {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_14(BSTEventSinkWorkshop_ItemScrappedEventPtrArray& array, BSTEventSinkWorkshop_ItemScrappedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_14

// @f4 0x140220b80
namespace ns_Find_Workshop_15 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PickRefUpdateEvent>*, BSTEventSink<PickRefUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkPickRefUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkPickRefUpdateEvent* a, const BSTEventSinkPickRefUpdateEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_15(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key, uint32_t start, BSTEventSinkPickRefUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_15

// @f4 0x140220bd0
namespace ns_Find_Workshop_16 {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_16(BSTEventSinkPickRefUpdateEventPtrArray& array, BSTEventSinkPickRefUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPickRefUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_16

// @f4 0x140220c20
namespace ns_Find_Workshop_17 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTEventSink<Workshop::PlacementStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PlacementStatusEvent* a, const BSTEventSinkWorkshop_PlacementStatusEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_17(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& array, BSTEventSinkWorkshop_PlacementStatusEvent*& key, uint32_t start, BSTEventSinkWorkshop_PlacementStatusEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_17

// @f4 0x140220c70
namespace ns_Find_Workshop_18 {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_18(BSTEventSinkWorkshop_PlacementStatusEventPtrArray& array, BSTEventSinkWorkshop_PlacementStatusEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_18

// @f4 0x140220cc0
namespace ns_Find_Workshop_19 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOffEvent>*, BSTEventSink<Workshop::PowerOffEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOffEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOffEvent* a, const BSTEventSinkWorkshop_PowerOffEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_19(BSTEventSinkWorkshop_PowerOffEventPtrArray& array, BSTEventSinkWorkshop_PowerOffEvent*& key, uint32_t start, BSTEventSinkWorkshop_PowerOffEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_19

// @f4 0x140220d10
namespace ns_Find_Workshop_20 {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_20(BSTEventSinkWorkshop_PowerOffEventPtrArray& array, BSTEventSinkWorkshop_PowerOffEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_20

// @f4 0x140220d60
namespace ns_Find_Workshop_21 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::PowerOnEvent>*, BSTEventSink<Workshop::PowerOnEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_PowerOnEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_PowerOnEvent* a, const BSTEventSinkWorkshop_PowerOnEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_21(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key, uint32_t start, BSTEventSinkWorkshop_PowerOnEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_21

// @f4 0x140220db0
namespace ns_Find_Workshop_22 {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_22(BSTEventSinkWorkshop_PowerOnEventPtrArray& array, BSTEventSinkWorkshop_PowerOnEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_22

// @f4 0x140220e00
namespace ns_Find_Workshop_23 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTEventSink<Workshop::WorkshopModeEvent>*>: tells whether two items are the same.
struct BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor {
    bool operator()(const BSTEventSinkWorkshop_WorkshopModeEvent* a, const BSTEventSinkWorkshop_WorkshopModeEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_23(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key, uint32_t start, BSTEventSinkWorkshop_WorkshopModeEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_23

// @f4 0x140220e50
namespace ns_Find_Workshop_24 {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_Workshop_24(BSTEventSinkWorkshop_WorkshopModeEventPtrArray& array, BSTEventSinkWorkshop_WorkshopModeEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_24

// @f4 0x140220ea0
namespace ns_Find_Workshop_25 {
int32_t Find_Workshop_25(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_Workshop_25

// @f4 0x140220ef0
namespace ns_Find_BGSLocation_BSScrapArrayAllocator_BGSLocation {
// A table of 64-bit values.  src: reasoned name
struct LookupTable {
    void* unknown00;             // 0x00
    uint64_t* values;            // 0x08
    unsigned char unknown10[8];  // 0x10
    uint32_t count;              // 0x18
};

// Finds the index of the value, or -1.  src: reasoned name
int32_t LookupTable_FindIndex(LookupTable* table, const uint64_t* value)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < table->count; ++i) {
        if (index != -1)
            break;
        if (table->values[i] == *value)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BGSLocation_BSScrapArrayAllocator_BGSLocation

// @f4 0x140220f40
namespace ns_Find_Workshop_26 {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<PowerUtils::PowerGrid*, PowerUtils::PowerGrid*>: tells whether two items are the same.
struct PowerUtils_PowerGridEqualFunctor {
    bool operator()(const PowerUtils_PowerGrid* a, const PowerUtils_PowerGrid* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_26(PowerUtils_PowerGridPtrArray& array, PowerUtils_PowerGrid*& key, uint32_t start, PowerUtils_PowerGridEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<PowerUtils_PowerGrid**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_26

// @f4 0x140220f90
namespace ns_Find_PowerUtils_PowerGrid_BSTArrayHeapAllocator_PowerUtils_PowerGrid {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_PowerUtils_PowerGrid_BSTArrayHeapAllocator_PowerUtils_PowerGrid(PowerUtils_PowerGridPtrArray& array, PowerUtils_PowerGrid*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<PowerUtils_PowerGrid**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_PowerUtils_PowerGrid_BSTArrayHeapAllocator_PowerUtils_PowerGrid

// @f4 0x140220fe0
namespace ns_Find_Workshop_27 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_Workshop_27

// @f4 0x1402210b0
namespace ns_Find_Workshop_28 {
int32_t Find_Workshop_28(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_Workshop_28

// @f4 0x140221100
namespace ns_Find_Workshop_29 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESObjectREFR*, TESObjectREFR*>: tells whether two items are the same.
struct TESObjectREFREqualFunctor {
    bool operator()(const TESObjectREFR* a, const TESObjectREFR* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_Workshop_29(TESObjectREFRPtrArray& array, TESObjectREFR*& key, uint32_t start, TESObjectREFREqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<TESObjectREFR**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Workshop_29

// @f4 0x140221150
namespace ns_Find_Workshop_30 {
// Segmented pointer array: blocks of 32 pointers, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct PointerBlock {
    void* items[32];
    PointerBlock* next;
};

struct SegmentIterator {
    void** current;
    PointerBlock* block;

    SegmentIterator(void** position, PointerBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedPointerArray {
    void* unk00;
    PointerBlock* readBlock;
    void* unk10;
    PointerBlock* lastBlock;
    void* unk20;
    void** writeCursor;
    void** readCursor;

    inline void** Normalize(void** position) const
    {
        PointerBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (void**)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedPointerArray_IndexOf(SegmentedPointerArray* array, void* const* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    void** end = array->Normalize(array->writeCursor);
    void** current = it.current;
    PointerBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (void**)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_Workshop_30

// @f4 0x140221220
namespace ns_Find_Workshop_31 {
int32_t Find_Workshop_30(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_Workshop_31

// @f4 0x140221290
namespace ns_Find_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR {
// Find_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR(const ArrQword* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}
}   // namespace ns_Find_TESObjectREFR_BSScrapArrayAllocator_TESObjectREFR

// @f4 0x1402212e0
namespace ns_Find_Workshop_32 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_Workshop_31(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_Workshop_32

// @f4 0x140221330
namespace ns_Find_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR(TESObjectREFRPtrArray& array, TESObjectREFR*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESObjectREFR**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectREFR_BSTArrayHeapAllocator_TESObjectREFR

// @f4 0x140221380
namespace ns_Find_Workshop_33 {
struct Entry
{
    uint32_t first;
    uint32_t second;
};

struct SearchArray
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_Workshop_32(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries + startIndex;
        if (entry->first == target->first && entry->second == target->second)
            result = startIndex;
    }
    return result;
}
}   // namespace ns_Find_Workshop_33

// @f4 0x1402213e0
namespace ns_Find_Workshop_34 {
struct SearchArray
{
    uint8_t unknown000[0x8];
    uint32_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

struct SearchValue
{
    uint32_t first;
    uint32_t second;
};

int Find_Workshop_33(SearchArray* array, const SearchValue* target)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = array->count;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            uint32_t* entry = array->entries;
            if (entry[offset] == target->first && entry[offset + 1] == target->second)
                found = index;
            ++index;
            offset += 2;
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_Workshop_34

// @f4 0x140221440
namespace ns_Find_Workshop_35 {
// 12-byte element: an unordered pair of ids and a value.  src: reasoned layout (pair compared both ways)
struct IdPair {
    uint32_t first;
    uint32_t second;
    uint32_t value;
};
// Segmented array: blocks of 32 elements, the next block's address stored right after the last slot.
// src: reasoned layout (block walk, cursors at +0x28/+0x30)
struct Block {
    IdPair items[32];
    Block* next;
};

struct SegmentIterator {
    IdPair* current;
    Block* block;

    SegmentIterator(IdPair* position, Block* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedArray {
    void* unk00;
    Block* readBlock;
    void* unk10;
    Block* lastBlock;
    void* unk20;
    IdPair* writeCursor;
    IdPair* readCursor;

    inline IdPair* Normalize(IdPair* position) const
    {
        Block* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (IdPair*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element matching *value in read order, -1 when absent)
int SegmentedEdgeArray_IndexOf(SegmentedArray* array, const IdPair* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    IdPair* end = array->Normalize(array->writeCursor);
    IdPair* current = it.current;
    Block* block = it.block;
    while (current != end) {
        if ((current->first == value->first && current->second == value->second) || (current->first == value->second && current->second == value->first))
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (IdPair*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_Workshop_35

// @f4 0x140221520
namespace ns_Find_Workshop_36 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt60Stride70FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 28 + 24] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_Workshop_36

// @f4 0x140221570
namespace ns_Find_Workshop_37 {
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock {
    uint32_t items[32];
    DwordBlock* next;
};

struct SegmentIterator {
    uint32_t* current;
    DwordBlock* block;

    SegmentIterator(uint32_t* position, DwordBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray {
    void* unk00;
    DwordBlock* readBlock;
    void* unk10;
    DwordBlock* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf(SegmentedDwordArray* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}
}   // namespace ns_Find_Workshop_37

// @f4 0x140221650
namespace ns_FindFirstGreaterEqualSorted_Workshop {
void FindFirstGreaterEqualSorted_Workshop_2(void* apA, void* apB, void* apC, void* apOut);

void FindFirstGreaterEqualSorted_Workshop(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	FindFirstGreaterEqualSorted_Workshop_2(apA, apB, apC, acBuffer);
}
}   // namespace ns_FindFirstGreaterEqualSorted_Workshop

// @f4 0x140221670
namespace ns_FindFirstGreaterEqualSorted_Workshop_2 {
struct TESForm;
struct WorkshopMenuNode;
struct WorkshopNodePointer {
  WorkshopMenuNode *node;
};
struct WorkshopChildren : BSTArrayHeapAllocator, BSTArrayBase {
  WorkshopMenuNode *get(unsigned index) const {
    return static_cast<const WorkshopNodePointer *>(data)[index].node;
  }
};
extern const char *TESFullName_GetFullName_TESForm(TESForm *);
extern int BGSListForm_GetItemIndex(TESForm *, TESForm *);
struct BGSConstructibleObject {
  char recordData[0x60];
  TESForm *createdItem;
  struct BGSKeyword *benchKeyword;
  unsigned short numConstructed;
  unsigned short workshopPriority;
};
struct WorkshopMenuNode {
  TESForm *filterKeyword;
  WorkshopMenuNode *parent;
  WorkshopChildren children;
  BGSConstructibleObject *recipe, *sourceFormListRecipe;
  TESForm *form;

  void copyName(char (&buffer)[1024]) const {
    if (recipe) {
      const char *name = TESFullName_GetFullName_TESForm(recipe->createdItem);
      if (name && *name) {
        TESForm *item = recipe->createdItem;
        strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(item));
      }
    } else if (form)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(form));
    else if (filterKeyword)
      strcpy_s(buffer, sizeof(buffer), TESFullName_GetFullName_TESForm(filterKeyword));
  }
};
// src: modding community workshop menu and constructible object layouts
static int compareNodes(const WorkshopMenuNode &left,
                        const WorkshopMenuNode &right) {
  TESForm *a =
      left.sourceFormListRecipe ? left.sourceFormListRecipe->createdItem : 0;
  TESForm *b =
      right.sourceFormListRecipe ? right.sourceFormListRecipe->createdItem : 0;
  int comparison = 0;
  if (a != b) {
    if (a && b) {
      unsigned short y = right.sourceFormListRecipe->workshopPriority,
                     x = left.sourceFormListRecipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
      if (!comparison) {
        const char *first = TESFullName_GetFullName_TESForm(a);
        const char *second = TESFullName_GetFullName_TESForm(b);
        if (!first || !*first)
          return -1;
        if (!second || !*second)
          return 1;
        comparison = strcmp(first, second);
      }
    } else {
      unsigned short x = left.recipe->workshopPriority,
                     y = right.recipe->workshopPriority;
      if (x < y)
        return -1;
      comparison = x > y;
    }
  } else if (a) {
    int x = BGSListForm_GetItemIndex(a, left.form);
    int y = BGSListForm_GetItemIndex(b, right.form);
    if (x < y)
      return -1;
    comparison = x > y;
  }
  if (comparison)
    return comparison;
  if (left.recipe && right.recipe) {
    unsigned x = left.recipe->workshopPriority,
             y = right.recipe->workshopPriority;
    if (x < y)
      return -1;
    if (x > y)
      return 1;
  }
  char first[1024] = "\0";
  left.copyName(first);
  char second[1024] = "\0";
  right.copyName(second);
  return strncmp(first, second, sizeof(first));
}
int FindFirstGreaterEqualSorted_Workshop_2(const WorkshopChildren &list, const WorkshopNodePointer &key,
                  void *, bool &found) {
  found = false;
  int result = -1;
  if (!list.size) {
    result = 0;
  } else {
    int low = 0;
    int high = list.size - 1;
    while (low <= high && result == -1) {
      int mid = low + ((high - low) >> 1);
      int cmp = compareNodes(*key.node, *list.get(mid));
      if (cmp > 0)
        low = mid + 1;
      else if (cmp < 0)
        high = mid - 1;
      else {
        result = mid;
        found = true;
      }
    }
    if (result == -1)
      result = low;
  }
  return result;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Workshop_2

// @f4 0x1402219c0
namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct AllocationArray
{
    void** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void** GetIterator(uint32_t index) const
    {
        void** iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }
};

uint32_t BSTArray_ForEach_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo(const AllocationArray* allocations)
{
    for (void** entry = allocations->GetIterator(0), **end = allocations->GetIterator(allocations->count);
         entry != end; ++entry)
    {
        void* memory = *entry;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo

// @f4 0x140221a40
namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid {
// PowerUtils::PowerGrid is a private element type.  src: PDB 1.10.155
struct PowerGrid;

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// PowerUtils::PowerGrid::~PowerGrid  // src: PDB 1.10.155
void PowerUtils_PowerGrid_dtor(PowerGrid* grid);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* fence);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void MemoryManager_Deallocate(void* heap, PowerGrid* ptr, bool freeMemory);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// BSTArray<PowerUtils::PowerGrid *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<PowerUtils::PowerGrid>>  // src: PDB 1.10.155
__int64 BSTArray_ForEach_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid(BSTArray<PowerGrid*, BSTArrayHeapAllocator>* array,
                      BSContainer::ArrayElementDeleter<PowerGrid>* deleter)
{
    PowerGrid** it = array->begin();
    PowerGrid** itEnd = array->end();
    for (; it != itEnd; ++it) {
        PowerGrid* element = *it;
        if (element != nullptr) {
            PowerUtils_PowerGrid_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, element, false);
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid

// @f4 0x140221b70
namespace ns_BSTArray_ForEach_lambda_02b4f902 {
struct Item;
struct Target;

void TESObjectREFR_CopyInventoryList_TESObjectREFR_bool_bool(Item* a_item, Target* a_target, void* a_extra, bool a_flag);

// The caller's context: a reference to the target every item is applied to.
struct ApplyContext
{
	Target*& target;
};

// An array of item pointers (block at +8, count at +0x18).
struct ItemList
{
	void* unk00;
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Item** begin() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data);
	}

	Item** end() const
	{
		if (!base.size)
			return 0;
		return static_cast<Item**>(allocator.data) + base.size;
	}

	int BSTArray_ForEach_lambda_02b4f902(ApplyContext& a_context);
};

// Applies every item of the list to the context's target; always carries on.
int ItemList::BSTArray_ForEach_lambda_02b4f902(ApplyContext& a_context)
{
	for (Item* item : *this)
	{
		if (item)
			TESObjectREFR_CopyInventoryList_TESObjectREFR_bool_bool(item, a_context.target, 0, true);
	}
	return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_02b4f902

// @f4 0x140221be0
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_06d9d0e3 {
extern "C" {
    void BSTBTreePolicy_IterateNode_Workshop(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_06d9d0e3(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_Workshop(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_06d9d0e3

// @f4 0x140221c10
namespace ns_BSTArray_ForEach_lambda_a3ebd9f7 {
// One entry of the engine's shared string pool.  src: PDB 1.10.155
namespace BSStringPool {
struct Entry;
}

// BSIntrusiveRefCounted  src: PDB 1.10.155
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
};

namespace BSConnectPoint {
// BSConnectPoint::Parent: one connect-point parent definition; only the name
// fields are read here.  src: PDB 1.10.155
struct Parent : BSIntrusiveRefCounted {
    BSFixedString ParentName;
    BSFixedString Name;
};
}  // namespace BSConnectPoint

// BSTSmartPointer<T>: owning handle to a refcounted object.  src: PDB 1.10.155
template <class T>
struct BSTSmartPointer {
    T* pPtr;
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data;
        }
        return p;
    }

    T* end() const
    {
        T* p = nullptr;
        if (size != 0) {
            p = (T*)data + size;
        }
        return p;
    }
};

// WouldSnap's connect-point visitor lambda.  src: PDB 1.10.155
struct ConnectPointVisitor;

// ForEachConnectPoint's filter lambda: captures the parent-name filter and the
// visitor by reference.  src: PDB 1.10.155
struct ParentNameFilterVisitor {
    const BSFixedString** apParentNameFilter;
    const ConnectPointVisitor* arVisitor;
};

// `anonymous namespace'::ConnectPointNamesMatch  // src: PDB 1.10.155
bool ConnectPointNamesMatch_BSFixedString_BSFixedString(const BSFixedString* a_expected, const BSFixedString* a_actual);

// WouldSnap::__l17::<lambda_9dace97028ed6782c305bf9b35cffcb0>::operator()  // src: PDB 1.10.155
int lambda_9dace970_operator_call(const ConnectPointVisitor* visitor,
                  const BSTSmartPointer<BSConnectPoint::Parent>* parent);

// The shared parent-name filter string.  src: STRING "Workshop"
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr;

// BSTArray<BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>,
// BSTArrayHeapAllocator>::ForEach<<lambda_a3ebd9f70314a547167d74a7bfd74781> >  // src: PDB 1.10.155
int BSTArray_ForEach_lambda_a3ebd9f7(BSTArray<BSTSmartPointer<BSConnectPoint::Parent>, BSTArrayHeapAllocator>* parents,
                  const ParentNameFilterVisitor* functor)
{
    int cont = 1;
    for (BSTSmartPointer<BSConnectPoint::Parent>* it = parents->begin(),
                                                  *itEnd = parents->end();
         it != itEnd; ++it) {
        auto visit = [&functor](BSTSmartPointer<BSConnectPoint::Parent>* item) -> int {
            int result = 1;
            if ((*functor->apParentNameFilter != nullptr &&
                 item->pPtr->ParentName.pData == anonymous_namespace_ForEachConnectPoint_lambda_9dace970_parentNameStr.pData &&
                 ConnectPointNamesMatch_BSFixedString_BSFixedString(*functor->apParentNameFilter, &item->pPtr->Name)) ||
                *functor->apParentNameFilter == nullptr) {
                result = lambda_9dace970_operator_call(functor->arVisitor, item);
            }
            return result;
        };
        cont = visit(it);
        if (cont != 1) {
            break;
        }
    }
    return cont;
}
}   // namespace ns_BSTArray_ForEach_lambda_a3ebd9f7

// @f4 0x140221ce0
namespace ns_BSTSetBase_ForEach_lambda_0befc65d {
void BSTScatterTableBase_ForEachImpl_Workshop(void* self, void** value);

void BSTSetBase_ForEach_lambda_0befc65d(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_Workshop((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_0befc65d

// @f4 0x140221d00
namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_0dd64cbf {
extern "C" {
    void BSTBTreePolicy_IterateNode_Workshop_2(void* param_rcx, void* param_rdx);
}

void BSTScrapSet_TESObjectREFR_ForEach_lambda_0dd64cbf(void* param_rcx, void* param_rdx)
{
    void* param_rcx_10 = *(void**)((uint8_t*)param_rcx + 0x10);
    void* param_rdx_ptr = param_rdx;

    if (param_rcx_10 != nullptr)
    {
        BSTBTreePolicy_IterateNode_Workshop_2(param_rcx_10, &param_rdx_ptr);
    }
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ForEach_lambda_0dd64cbf

// @f4 0x140221d30
namespace ns_BSTArray_ForEach_lambda_a0bd3c64 {
// BSTArray_ForEach_lambda_a0bd3c64: hands each item of an array that passes the filter to lambda_e75324c6_operator_call with the filter's target, stopping
// with that result when it is anything but 1 (continue); 1 otherwise. An item passes when the filter has no name, or
// when the item is of the kind anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr and ConnectPointNamesMatch_BSFixedString_BSFixedString matches the name against it. The array, its items and
// the filter are private stand-ins; BSTArray's begin/end are written as the shared header's fields allow.

class Kind;
class Name;
class Target;

struct ItemKey
{
    uint8_t unknown000[0x8];
};

struct Item
{
    uint8_t unknown000[0x8];
    Kind* kind;
    ItemKey key;
};

extern Kind* anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr;
bool ConnectPointNamesMatch_BSFixedString_BSFixedString(Name* name, ItemKey* key);
uint32_t lambda_e75324c6_operator_call(Target* target, Item** item);

struct NameFilter
{
    bool Matches(Item* const& item) const
    {
        return *name && item->kind == anonymous_namespace_ForEachConnectPoint_lambda_e75324c6_parentNameStr && ConnectPointNamesMatch_BSFixedString_BSFixedString(*name, &item->key);
    }

    uint32_t operator()(Item*& item) const
    {
        uint32_t result = 1;
        if (Matches(item) || !*name)
            result = lambda_e75324c6_operator_call(target, &item);
        return result;
    }

    Name** name;
    Target* target;
};

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    uint32_t BSTArray_ForEach_lambda_a0bd3c64(NameFilter& filter);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t ItemArray::BSTArray_ForEach_lambda_a0bd3c64(NameFilter& filter)
{
    uint32_t result = 1;
    for (Item*& item : *this)
    {
        result = filter(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_a0bd3c64

// @f4 0x140221e00
namespace ns_BSTSetBase_ForEach_lambda_188a7328 {
void BSTScatterTableBase_ForEachImpl_Workshop_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_188a7328(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_Workshop_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_188a7328

// @f4 0x140221e20
namespace ns_BSTArray_ForEach_lambda_d7600ad0 {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A connect point's parent; its intrusive reference count at 0x00.  src: PC_PDB_2019 (BSConnectPoint::Parent)
struct Unknown_Parent {
    uint32_t refCount;
    uint32_t unk04;
    uint64_t unk08;
    const char* name;
};

// A BSTSmartPointer<BSConnectPoint::Parent>.  src: PC_PDB_2019 (BSTSmartPointer<BSConnectPoint::Parent,BSTSmartPointerIntrusiveRefCount>)
struct Unknown_Ptr {
    Unknown_Ptr(const Unknown_Ptr& rhs)
    {
        pObject = rhs.pObject;
        if (rhs.pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&rhs.pObject->refCount));
        }
    }

    Unknown_Parent* pObject;
};

// The snap point name compared against.
extern const char* FixedStrings_strWorkshopSnapPointString;

// IsValidSnapPoint (anonymous namespace).  src: PC_PDB_2019 0x1401fc4e0
bool IsValidSnapPoint_Workshop(const Unknown_Ptr& arspItemConnectPoint);

// A BSTArray<BSTSmartPointer<BSConnectPoint::Parent> >.
struct Unknown_Array {
    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(allocator.data) + index) Unknown_Ptr(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The object that collects the snap points.
struct Unknown_Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Unknown_Array snapPoints;
};

// The lambda visited on every parent: collects the valid snap points.
struct Unknown_Lambda {
    Unknown_Owner** owner;
};
// The array of parent pointers ForEach walks.  src: PC_PDB_2019 0x140221e20 (BSConnectPoint::Parents::ForEach)
class Unknown_Parents {
public:
    const Unknown_Ptr* begin() const
    {
        const Unknown_Ptr* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Ptr*>(data);
        }
        return first;
    }
    const Unknown_Ptr* end() const
    {
        const Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Ptr*>(data) + size;
        }
        return last;
    }

    // Collects the parents named like the snap point that are valid snap points.  src: PC_PDB_2019 0x140221e20
    BSContainer::ForEachResult BSTArray_ForEach_lambda_d7600ad0(const Unknown_Lambda& arFunc) const;

    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

BSContainer::ForEachResult Unknown_Parents::BSTArray_ForEach_lambda_d7600ad0(const Unknown_Lambda& arFunc) const
{
    const Unknown_Ptr* item = begin();
    const Unknown_Ptr* last = end();
    for (; item != last; ++item) {
        const Unknown_Ptr& arspParent = *item;
        if (arspParent.pObject->name == FixedStrings_strWorkshopSnapPointString) {
            Unknown_Owner** ppOwner = arFunc.owner;
            if (IsValidSnapPoint_Workshop(arspParent)) {
                (*ppOwner)->snapPoints.Add(arspParent);
            }
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_lambda_d7600ad0

// @f4 0x140221f20
namespace ns_BSTArray_ForEach_lambda_2823f0f8 {
struct Item_BSTArray_ForEach_lambda_2823f0f8 {
    char pad[0x10];
    void* tag;
};

struct List_BSTArray_ForEach_lambda_2823f0f8 {
    Item_BSTArray_ForEach_lambda_2823f0f8** data;   // 0x00
    uint32_t capacity;           // 0x08
    uint32_t pad0c;
    uint32_t size;               // 0x10

    Item_BSTArray_ForEach_lambda_2823f0f8** begin() { return size == 0 ? 0 : data; }
    Item_BSTArray_ForEach_lambda_2823f0f8** end() { return size == 0 ? 0 : data + size; }
};

extern void* FixedStrings_strWorkshopSnapPointString;
int lambda_711f7a2c_operator_call(void* ctx, Item_BSTArray_ForEach_lambda_2823f0f8** item);

int BSTArray_ForEach_lambda_2823f0f8(List_BSTArray_ForEach_lambda_2823f0f8* list, void** ctx)
{
    Item_BSTArray_ForEach_lambda_2823f0f8** it = list->begin();
    Item_BSTArray_ForEach_lambda_2823f0f8** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if ((*it)->tag == FixedStrings_strWorkshopSnapPointString)
            r = lambda_711f7a2c_operator_call(*ctx, it);
        result = r;
        if (r != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2823f0f8

// @f4 0x140221fc0
namespace ns_BSTSetBase_ForEach_lambda_2ddf7558 {
// One slot of the lookup table.  src: reasoned name
struct Entry {
    uint32_t key;     // +0x00
    uint32_t value;   // +0x04
    void* next;       // +0x08
};

// The lookup table.  src: reasoned name
struct EntryTable {
    char pad00[0x0c];
    uint32_t count;   // +0x0c
    char pad10[0x18];
    Entry* data;      // +0x28
};

// The object whose key is looked up.  src: reasoned name
struct LookupKey {
    char pad00[0x14];
    uint32_t key;     // +0x14
};

// The search control block.  src: reasoned name
struct LookupContext {
    LookupKey* key;    // +0x00
    uint8_t* override; // +0x08
    uint8_t* found;    // +0x10
};

// Scans the table for the context's key and records a hit.  src: reasoned name
void FindEntry(EntryTable* self, LookupContext* ctx)
{
    Entry* p = NULL;
    Entry* end = NULL;
    if (self->data != NULL) {
        p = self->data;
        end = p + self->count;
        for (;;) {
            bool stop = p >= end || p->next != NULL;
            if (stop)
                break;
            ++p;
        }
    }

    Entry* limit = self->data != NULL ? self->data + self->count : NULL;

    int keepGoing = 1;
    while (p != limit && keepGoing == 1) {
        if (p->key == ctx->key->key) {
            if (*ctx->override != 0 || p->value != 0)
                *ctx->found = 1;
        }
        keepGoing = (*ctx->found == 0);

        do {
            ++p;
        } while (p < end && p->next == NULL);
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_2ddf7558
