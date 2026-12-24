// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <atomic>
#include "NiPoint3.h"

// @f4 0x140fe3670
namespace ns_VATS_GetTargetPos {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;

struct Object2 {
    float x;
    float y;
    float z;
};

struct Reference {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* source;
};

struct Effect {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    __m128 offset;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Reference* reference;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    Effect* effect;
};

Object2* BGSCameraShot_GetTargetPos(void* source, Object2* temp);
extern "C" float Actor_GetEyeLevel(Effect* effect);

void VATS_GetTargetPos(Object* object, Object2* out)
{
    Reference* reference = object->reference;
    out->x = NiPoint3_INFINITY_POINT3;
    out->y = NiPoint3_INFINITY_POINT3_y;
    out->z = NiPoint3_INFINITY_POINT3_z;

    if (reference->source != 0) {
        Object2 temp;
        Object2* result = BGSCameraShot_GetTargetPos(reference->source, &temp);
        *out = *result;
    }

    if (NiPoint3_INFINITY_POINT3 != out->x || NiPoint3_INFINITY_POINT3_y != out->y || NiPoint3_INFINITY_POINT3_z != out->z)
        return;

    if (object->effect != 0) {
        float offsetDelta = Actor_GetEyeLevel(object->effect);
        Effect* effect = object->effect;
        __m128 addend;
        addend.m128_f32[0] = 0.0f;
        addend.m128_f32[1] = 0.0f;
        addend.m128_f32[2] = offsetDelta;
        __m128 sum = _mm_add_ps(effect->offset, addend);
        out->x = sum.m128_f32[0];
        out->y = sum.m128_f32[1];
        out->z = sum.m128_f32[2];
    }
}
}   // namespace ns_VATS_GetTargetPos

// @f4 0x140fe39f0
namespace ns_VATS_SetMagicTimeSlowdown {
class BSTimer
{
public:
    void SetGlobalTimeMultiplier(float afMult, bool abReset);
};

extern BSTimer appTimer_2;

struct VATS
{
    uint8_t padding[0x84];
    float magicTimeSlowdown;
    float magicPlayerSlowdown;

    void SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult);
};

extern float real_3f800000;

// src: PC_PDB_2019 0x140fe39f0
void VATS::SetMagicTimeSlowdown(float afTimeMult, float afPlayerMult)
{
    if (afTimeMult > 0.0f)
    {
        appTimer_2.SetGlobalTimeMultiplier(afTimeMult, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    if (magicTimeSlowdown > 0.0f)
    {
        appTimer_2.SetGlobalTimeMultiplier(real_3f800000, false);
        magicTimeSlowdown = afTimeMult;
        magicPlayerSlowdown = afPlayerMult;
        return;
    }

    magicTimeSlowdown = afTimeMult;
    magicPlayerSlowdown = afPlayerMult;
}
}   // namespace ns_VATS_SetMagicTimeSlowdown

// @f4 0x140fe5930
#pragma push_macro("GetActorValues")
#pragma push_macro("HandleEntryPoint")
#pragma push_macro("PlayMenuSound")
#pragma push_macro("RandomFloat0To1")
#pragma push_macro("ReleaseVATSCommand")
namespace ns_VATS_ProcessEvent_TESDeathEvent_BSTEventSource_TESDeathEvent {
#define GetActorValues BSTSingletonImplicit_ActorValue_QInstance
#define ReleaseVATSCommand BSTSmartPointerIntrusiveRefCount_VATSCommand_Release
#define PlayMenuSound UIUtils_PlayMenuSound_char
#define RandomFloat0To1 BSRandom_Float0To1
#define HandleEntryPoint BGSEntryPoint_HandleEntryPoint

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refs))
      delete p;
  }
  BGSObjectInstance &operator=(const BGSObjectInstance &) throw();
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  ~BGSObjectInstanceT() throw() {}
};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const throw();
  virtual float GetPermanentActorValue(const ActorValueInfo &) const throw();
  virtual float GetBaseActorValue(const ActorValueInfo &) const;
  virtual void SetBaseActorValue(const ActorValueInfo &, float);
  virtual void ModBaseActorValue(const ActorValueInfo &, float);
  virtual void ModActorValue(unsigned, const ActorValueInfo &, float);
  virtual float GetModifier(unsigned, const ActorValueInfo &) const;
  virtual void RestoreActorValue(const ActorValueInfo &, float) throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventAndGraphInterfaces[0x28];
  ActorValueOwner values;
};
class Actor : public TESObjectREFR {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const
      throw();
  BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const throw();
};
class ActorValue {
public:
  ActorValueInfo *health, *actionPoints;
};
extern ActorValue &GetActorValues() throw();
extern Actor *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern bool HandleEntryPoint(int, Actor *, ...) throw();
extern float RandomFloat0To1() throw();
extern void IncreaseCriticalCharge_float_bool(float, bool) throw();

extern void PlayMenuSound(const char *) throw();
extern void SpendCriticalCharge_void() throw();
extern void IncreaseCriticalCharge_void() throw();
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class VATSCommand {
public:
  long uiRefCount;
  unsigned eAction;
  ObjectRefHandle hTarget;
  char limbAndHitData[0x121 - 12];
  bool bStranger : 1, bParalyzingPalm : 1, bLeftHandCast : 1,
      bExecuteAction : 1, bActionExecuteSuccess : 1,
      bNextShotCausesCritical : 1, bSpendCriticalCharge : 1,
      bAttackChanceHit : 1;
  bool bShotFired : 1, bCriticalAttack : 1, bSyncedAnim : 1, bAttemptChain : 1,
      bAllowWarp : 1, bMeleeSneakAttack : 1;
};
extern void ReleaseVATSCommand(VATSCommand *) throw();
struct CommandPtr {
  VATSCommand *ptr;
  CommandPtr() throw() : ptr(0) {}
  ~CommandPtr() throw() { ReleaseVATSCommand(ptr); }
  void Set(VATSCommand *next) throw() {
    VATSCommand *old = ptr;
    if (old != next) {
      ptr = next;
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      ReleaseVATSCommand(old);
    }
  }
  VATSCommand *operator->() const { return ptr; }
};
struct TESDeathEvent {
  TESObjectREFR *actorDying;
  Actor *actorKiller;
  bool dead;
};
enum BSEventNotifyControl { Continue };
template <class T> class BSTEventSource;
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
  virtual BSEventNotifyControl ProcessEvent(const T &, BSTEventSource<T> *) = 0;
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class VATS : public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  void *singletonStorage;
  struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
  } CommandsA;
  char cameraAndTarget[0x98 - 0x40];
  Actor *spVATSAttacker;
  char otherCommands[0xcb - 0xa0];
  bool bFirstAttackFired;
  char shutdownState[4];
  BSSpinLock kSpinLock;
  virtual BSEventNotifyControl
  ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *) throw();
};
// src: PC_PDB_2019 0x140fe5930
BSEventNotifyControl
VATS::ProcessEvent(const TESDeathEvent &arEvent,
                   BSTEventSource<TESDeathEvent> *) throw() {
  CommandPtr command;
  if (!arEvent.dead) {
    bool current;
    {
      BSAutoLock<BSSpinLock> lock(kSpinLock);
      if (CommandsA.size) {
        VATSCommand *first = *static_cast<VATSCommand **>(CommandsA.data);
        command.Set(first);
      }
      current = command.ptr != 0;
    }

    if (current) {
      NiPointer<TESObjectREFR> sptarget;
      RefrHandles::GetSmartPointer(command->hTarget, sptarget);
      if (sptarget && sptarget == arEvent.actorDying &&
          arEvent.actorKiller == spVATSAttacker) {
        if (command->bStranger)
          PlayMenuSound("MUSMysteriousStrangerB");
        if (spVATSAttacker == TESObjectREFR_pPlayerRefr && command->bSyncedAnim &&
            !command->bShotFired) {
          if (command->bCriticalAttack && command->bSpendCriticalCharge)
            SpendCriticalCharge_void();
          else if (!command->bCriticalAttack && command->bAttackChanceHit &&
                   command->bActionExecuteSuccess)
            IncreaseCriticalCharge_void();
          command->bShotFired = true;
          bFirstAttackFired = true;
        }
        float fawardAPChance = 0;
        Actor *player = pPlayer_2;
        BGSObjectInstanceT<TESObjectWEAP> weapon =
            player->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
        if (!weapon.pObject)
          static_cast<BGSObjectInstance &>(weapon) = player->GetUnarmedWeapon();
        HandleEntryPoint(107, pPlayer_2, &weapon, &pPlayer_2,
                         &fawardAPChance);
        const float chance = fawardAPChance;
        if (chance > 0 && RandomFloat0To1() <= chance) {
          ActorValueOwner &owner = pPlayer_2->values;
          ActorValueInfo *current = GetActorValues().actionPoints;
          ActorValueInfo *permanent = GetActorValues().actionPoints;
          ActorValueInfo *restore = GetActorValues().actionPoints;
          owner.RestoreActorValue(*restore,
                                  owner.GetPermanentActorValue(*permanent) -
                                      owner.GetActorValue(*current));

          float ffillCriticalCharge = 0;
          HandleEntryPoint(139, pPlayer_2, &ffillCriticalCharge);
          if (ffillCriticalCharge > 0)
            IncreaseCriticalCharge_float_bool(0, true);
        }
      }
    }
  }

  return Continue;
}
}   // namespace ns_VATS_ProcessEvent_TESDeathEvent_BSTEventSource_TESDeathEvent
#pragma pop_macro("GetActorValues")
#pragma pop_macro("HandleEntryPoint")
#pragma pop_macro("PlayMenuSound")
#pragma pop_macro("RandomFloat0To1")
#pragma pop_macro("ReleaseVATSCommand")

// @f4 0x140fe7450
namespace ns_GetTimesForClipFromEventOnActor {
extern float real_7f7fffff;

void BSTArrayBase_ctor(BSTArrayBase* self) throw();
void BSTArrayBase_dtor(BSTArrayBase* self) throw();

class BSStringPool { public: struct Entry; };

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        if (ptr)
            ptr->DecRef();
    }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }
    T* ptr;
};

class BSAnimationGraphManager
{
public:
    virtual void* DeleteThis(unsigned int flags) throw();
    void DecRef() throw()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& out) const throw();
};

class Actor
{
public:
    uint8_t unk00[0x48];
    IAnimationGraphManagerHolder animationGraphHolder;
};

namespace AnimationSystemUtils
{
    struct UtilsClipData
    {
        ~UtilsClipData() throw();
        uint8_t unk00[0x20];
    };
}

template <class T>
class BSScrapArray
{
public:
    BSScrapArray() throw()
    {
        alloc.heap = 0;
        alloc.data = 0;
        alloc.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray() throw()
    {
        T* items = (T*)alloc.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                for (uint64_t i = count; i != 0; --i)
                {
                    items->~T();
                    ++items;
                }
            }
            alloc.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator alloc;
    BSTArrayBase base;
};

namespace AnimationSystemUtils
{
    bool GetClipInfo(const BSAnimationGraphManager& manager, int clipIndex, BSScrapArray<UtilsClipData>& clipData) throw();
    bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData>& clipData, const BSFixedString& eventName,
                                      float& eventTime, float& currentTime, bool unk) throw();
}

namespace {

// src: PC_PDB_2019 0x140fe7450
bool GetTimesForClipFromEventOnActor(const NiPointer<Actor>& arActor, const BSFixedString& arEventName,
                                     float& arEventTimeSec, float& arCurrentClipTimeSec) throw()
{
    float feventTime = 3.402823466e+38f;
    float fcurrentTime = 3.402823466e+38f;
    BSTSmartPointer<BSAnimationGraphManager> spgraphManager;
    if (arActor.m_pObject->animationGraphHolder.GetAnimationGraphManager(spgraphManager))
    {
        BSScrapArray<AnimationSystemUtils::UtilsClipData> rclipDataA;
        if (AnimationSystemUtils::GetClipInfo(*spgraphManager, -1, rclipDataA)
            && AnimationSystemUtils::GetTimesForClipDataFromEvent(rclipDataA, arEventName, feventTime, fcurrentTime, true))
        {
            arEventTimeSec = feventTime;
            arCurrentClipTimeSec = fcurrentTime;
        }
    }
    return feventTime != real_7f7fffff;
}

}
}   // namespace ns_GetTimesForClipFromEventOnActor

// @f4 0x140fe75a0
namespace ns_GetTimeUntilImpactFrameSec {
struct vc0 {
    virtual void s0();
    virtual unsigned char s1();
};

extern float real_7f7fffff;
extern unsigned char fVATSCameraAutoMeleeHitTimeSec_uValue_str[];
extern unsigned char FixedStrings_strHitFrame[];

unsigned char GetTimesForClipFromEventOnActor_NiPointer_Actor_BSFixedString_float_float(__int64, __int64, __int64, __int64);
__int64 BSFixedString_ctor_char(__int64, __int64);
int BSFixedString_dtor(__int64);

unsigned char GetTimeUntilImpactFrameSec_NiPointer_Actor_NiPointer_TESObjectREFR_float_bool_bool(__int64 a0, __int64 a1, __int64 a2, unsigned char a3, unsigned char a4)
{
    unsigned char ret_p2;
    struct { __int64 q[1]; } lframe;
    float v1006;
    __int64 v1001;
    __int64 v1009;
    __int64 v1010;
    __int64 v_lh2;
    __int64 v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1027;
    __int64 v1043;
    int v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1060;
    float v1073;
    __int64 v1074;
    __int64 v1075;

    {
      char v_lh3;
      __int64 t4;
      int t6;
      __int64 t14;
      unsigned int t16;
      v1006 = (float)(real_7f7fffff);
      std::atomic_signal_fence(std::memory_order_seq_cst);
      ((float*)a2)[0] = 3.402823466e+38f;
      if ((unsigned char)(a3) != (bool)0) {
          v1001 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
          v1009 = (unsigned int)((unsigned int)0);
          v1010 = (__int64)(((unsigned char)(&*(unsigned char*)((char*)(v1001) + 26))[0] == (unsigned char)65) ? v1001 : v1009);
          v_lh2 = (__int64)(v1010);
          if (v1010 != (__int64)0) {
              t4 = (__int64)((__int64)&*(int*)((char*)(v1010) + 40));
              t6 = (int)_InterlockedIncrement((long*)(t4));
              v1011 = (__int64)((__int64)"KillActor");
              v1012 = (__int64)((__int64)&lframe);
              v1017 = (__int64)BSFixedString_ctor_char((__int64)(v1012), (__int64)(v1011));
              v1026 = (__int64)((__int64)&v_lh3);
              v1027 = (__int64)((__int64)&v_lh2);
              GetTimesForClipFromEventOnActor_NiPointer_Actor_BSFixedString_float_float((__int64)(v1027), (__int64)(v1017), (__int64)(a2), (__int64)(v1026));
              v1043 = (__int64)((__int64)&lframe);
              v1048 = (int)BSFixedString_dtor((__int64)(v1043));
              v1057 = (__int64)(v1010 + (__int64)32);
              v1058 = (unsigned int)((int)(-1));
              t14 = (__int64)((__int64)&*(int*)((char*)(v1057) + 8));
              v1001 = (unsigned int)_InterlockedDecrement((long*)(t14));
              t16 = (unsigned int)((unsigned int)(v1001) & (unsigned int)1023);
              if (t16 == (unsigned int)0) {
                  v1060 = (__int64)(*(__int64*)((char*)(v1057)));
                  v1001 = (unsigned char)((vc0*)(v1057))->s1();
              }
              if (v1006 != (float)((float*)a2)[0]) { ret_p2 = (unsigned char)1; {
                return ret_p2;
              } }
          }
      }
      if ((unsigned char)(a4) != (unsigned char)0) {
          v1073 = (float)(*(float*)fVATSCameraAutoMeleeHitTimeSec_uValue_str);
          ((float*)a2)[0] = (float)(v1073);
      } else {
          v1074 = (__int64)((__int64)&v_lh3);
          v1075 = (__int64)((__int64)FixedStrings_strHitFrame);
          v1001 = (unsigned char)GetTimesForClipFromEventOnActor_NiPointer_Actor_BSFixedString_float_float((__int64)(a0), (__int64)(v1075), (__int64)(a2), (__int64)(v1074));
      }
    }
    ret_p2 = (unsigned char)(v1006 != (float)((float*)a2)[0]);

    return ret_p2;
}
}   // namespace ns_GetTimeUntilImpactFrameSec

// @f4 0x140fe7690
namespace ns_IncreaseCriticalCharge_float_bool {
// void `anonymous namespace'::IncreaseCriticalCharge(float afCritAdjust, bool abFillBar)
// src: PC_PDB_2019 0x140fe7690
class Actor;

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kModCriticalChargeOnSneakHit = 0x89 };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

namespace BSRandom { float Float0To1(); }

class Actor
{
public:
    char pad00[0xd48];
};

class PlayerCharacter : public Actor
{
public:
    void SetVATSCriticalCharge(float afCharge);
    void SetVATSCriticalCount(unsigned int auiCount);
    float fVATSCriticalCharge;         // +0xd48
    unsigned int uiVATSCriticalCount;  // +0xd4c
    unsigned int uiMaxVATSCriticalCount; // +0xd50
};

extern PlayerCharacter* pPlayer_2; // PlayerCharacter::GetSingleton()
extern const float fVATSCriticalChargeLimit_uValue_str;     // 1.0f

void IncreaseCriticalCharge_float_bool(float afCritAdjust, bool abFillBar)
{
    float fCharge = afCritAdjust + pPlayer_2->fVATSCriticalCharge;
    if (fCharge >= fVATSCriticalChargeLimit_uValue_str)
    {
        unsigned int uiCount = pPlayer_2->uiVATSCriticalCount;
        unsigned int uiMax = pPlayer_2->uiMaxVATSCriticalCount;
        if (uiMax && uiCount < uiMax)
        {
            while (fCharge > fVATSCriticalChargeLimit_uValue_str && uiCount < uiMax)
            {
                ++uiCount;
                fCharge -= fVATSCriticalChargeLimit_uValue_str;
                float fextraCritChance = 0.0f;
                BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModCriticalChargeOnSneakHit, pPlayer_2, &fextraCritChance);
                const float fChance = fextraCritChance;
                if (!(BSRandom::Float0To1() > fChance))
                    fCharge += fVATSCriticalChargeLimit_uValue_str;
            }
            if (abFillBar && fCharge >= fVATSCriticalChargeLimit_uValue_str)
                ++uiCount;
            pPlayer_2->SetVATSCriticalCount(uiMax < uiCount ? uiMax : uiCount);
        }
    }
    if (abFillBar)
        fCharge = fVATSCriticalChargeLimit_uValue_str;
    pPlayer_2->SetVATSCriticalCharge(fVATSCriticalChargeLimit_uValue_str < fCharge ? fVATSCriticalChargeLimit_uValue_str : fCharge);
}
}   // namespace ns_IncreaseCriticalCharge_float_bool

// @f4 0x140fe7990
namespace ns_SpendCriticalCharge {
struct GameState
{
    uint8_t unk00[0xd48];
    float unkD48;
    uint32_t unkD4C;
    uint32_t unkD50;
};

extern float fVATSCriticalChargeLimit_uValue_str;
extern GameState* pPlayer_2;

void PlayerCharacter_SetVATSCriticalCharge(GameState* state, float value);
void PlayerCharacter_SetVATSCriticalCount(GameState* state, uint32_t index);
void BGSEntryPoint_HandleEntryPoint(uint32_t code, GameState* state, float* out);
float BSRandom_Float0To1();

void SpendCriticalCharge_void()
{
    GameState* state = pPlayer_2;
    if (state->unkD48 >= fVATSCriticalChargeLimit_uValue_str)
        PlayerCharacter_SetVATSCriticalCharge(pPlayer_2, 0.0f);
    else
    {
        uint32_t index = pPlayer_2->unkD4C;
        if (index != 0)
            PlayerCharacter_SetVATSCriticalCount(pPlayer_2, index - 1);
    }

    float valueSlot = 0.0f;
    BGSEntryPoint_HandleEntryPoint(0x8a, pPlayer_2, &valueSlot);
    float value = valueSlot;
    if (BSRandom_Float0To1() > value)
        return;

    float acc = fVATSCriticalChargeLimit_uValue_str + pPlayer_2->unkD48;
    if (acc >= fVATSCriticalChargeLimit_uValue_str)
    {
        uint32_t index = pPlayer_2->unkD4C;
        uint32_t limit = pPlayer_2->unkD50;
        if (limit != 0 && index < limit)
        {
            while (acc > fVATSCriticalChargeLimit_uValue_str)
            {
                if (limit <= index)
                    break;
                ++index;
                acc -= fVATSCriticalChargeLimit_uValue_str;
                float sampleSlot = 0.0f;
                BGSEntryPoint_HandleEntryPoint(0x89, pPlayer_2, &sampleSlot);
                float sample = sampleSlot;
                if (BSRandom_Float0To1() > sample)
                {
                }
                else
                    acc += fVATSCriticalChargeLimit_uValue_str;
            }
            if (limit < index)
                index = limit;
            PlayerCharacter_SetVATSCriticalCount(pPlayer_2, index);
        }
    }

    float result = fVATSCriticalChargeLimit_uValue_str;
    if (result >= acc)
        result = acc;
    PlayerCharacter_SetVATSCriticalCharge(pPlayer_2, result);
}
}   // namespace ns_SpendCriticalCharge

// @f4 0x140fe8190
namespace ns_VATSUtils_HandleDeferredPath {
struct Point3
{
	float x;
	float y;
	float z;
};

class NiPoint3A
{
public:
	float x;
	float y;
	float z;
	float w;
};
struct BSPathingSolution
{
	float ComputeTotalPathLength() const;
	bool FindPointOnPath(float afT, float afLength, bool abFlag, float& arfDistance, NiPoint3A& arPoint, float afScale) const;
	uint32_t refCount;
	char unk04[0xA0 - 0x04];
	uint32_t pointCount;
	uint32_t GetCount() const { return pointCount; }
};


struct CurveHandle
{
	BSPathingSolution* ptr;
};

struct PathSource
{
	char unk00[0x58];
	Point3 position;
};

extern float VATSUtils_fPathGenerationTimer;
extern float fVATSPathGenTimeMax_uValue_str;
extern float VATSUtils_fDesiredWarpRadius;
extern const float NiPoint3_INFINITY_POINT3;
extern const float NiPoint3_INFINITY_POINT3_y;
extern const float NiPoint3_INFINITY_POINT3_z;
extern const float real_7f7fffff;
extern const float real_3f800000;
extern PathSource* VATSUtils_DeferredPathHelper_spRequest_pPtr;
extern char VATSUtils_DeferredPathHelper;
extern bool VATSUtils_bWaitingForPath;
extern float VATSUtils_DeferredPathLoc;
extern float VATSUtils_DeferredPathLoc_y;
extern float VATSUtils_DeferredPathLoc_z;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

bool BGSDeferredPathHelper_CheckAndReturnDeferredPath(void* owner, CurveHandle* curve);
void BSPathingSolution_dtor(BSPathingSolution* curve);
void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

namespace VATSUtils
{
	bool HandleDeferredPath(float afTimeDelta);
}

// src: PC_PDB_2019 0x140fe8190 (Game/AI/Combat/VATS.cpp)
bool VATSUtils::HandleDeferredPath(float afTimeDelta)
{
	VATSUtils_fPathGenerationTimer += afTimeDelta;
	bool waiting = fVATSPathGenTimeMax_uValue_str > VATSUtils_fPathGenerationTimer;
	float x = NiPoint3_INFINITY_POINT3;
	float y = NiPoint3_INFINITY_POINT3_y;
	float z = NiPoint3_INFINITY_POINT3_z;
	CurveHandle spsolution;
	spsolution.ptr = 0;
	if (VATSUtils_DeferredPathHelper_spRequest_pPtr)
	{
		x = VATSUtils_DeferredPathHelper_spRequest_pPtr->position.x;
		y = VATSUtils_DeferredPathHelper_spRequest_pPtr->position.y;
		z = VATSUtils_DeferredPathHelper_spRequest_pPtr->position.z;
	}
	bool found = BGSDeferredPathHelper_CheckAndReturnDeferredPath(&VATSUtils_DeferredPathHelper, &spsolution);
	if (!found)
		VATSUtils_bWaitingForPath = true;
	if (found || !waiting)
		VATSUtils_bWaitingForPath = false;
	BSPathingSolution* curve = spsolution.ptr;
	if (curve && waiting)
	{
		if (VATSUtils_fDesiredWarpRadius != real_7f7fffff)
		{
			if (curve->ComputeTotalPathLength() > VATSUtils_fDesiredWarpRadius)
			{
				float funused;
				NiPoint3A newPos;

				if (spsolution.ptr->FindPointOnPath((float)(spsolution.ptr->GetCount() - 1), VATSUtils_fDesiredWarpRadius, false, funused, newPos, real_3f800000))

				{
					VATSUtils_DeferredPathLoc = newPos.x;
					VATSUtils_DeferredPathLoc_y = newPos.y;
					VATSUtils_DeferredPathLoc_z = newPos.z;
				}
			}
		}
		else if (x != NiPoint3_INFINITY_POINT3 || y != NiPoint3_INFINITY_POINT3_y || z != NiPoint3_INFINITY_POINT3_z)
		{
			VATSUtils_DeferredPathLoc = x;
			VATSUtils_DeferredPathLoc_y = y;
			VATSUtils_DeferredPathLoc_z = z;
		}
	}
	curve = spsolution.ptr;
	bool result = !VATSUtils_bWaitingForPath;
	if (curve && _InterlockedDecrement((long*)&curve->refCount) == 0)
	{
		BSPathingSolution_dtor(curve);
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, curve, false);
	}
	return result;
}
}   // namespace ns_VATSUtils_HandleDeferredPath

// @f4 0x140fe84c0
namespace ns_VATSUtils_MoveToPathPosition {
extern "C" {
    extern const NiPoint3 NiPoint3_INFINITY_POINT3;
    extern const float VATSUtils_fDesiredWarpRadius;
    extern NiPoint3 VATSUtils_DeferredPathLoc;
}

class Actor;
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class Actor {
public:
    void SetHeading(TESObjectREFR* target);
    bool SettleActorAtLocation();
};

namespace VATSUtils {
    void ApplyPathStraightLine(NiPointer<Actor> const& attacker,
                               NiPointer<TESObjectREFR> const& target,
                               float value);
    void MoveToPathPosition(NiPointer<Actor> const& aspVATSAttacker,
                            NiPointer<TESObjectREFR> const& aspTargetRef);
}

typedef void (*PathCheckFn)(Actor*, NiPoint3*, unsigned char);
typedef void (*FinishFn)(Actor*, unsigned char);

// src: PC_PDB_2019 0x140fe84c0
void VATSUtils::MoveToPathPosition(
    NiPointer<Actor> const& aspVATSAttacker,
    NiPointer<TESObjectREFR> const& aspTargetRef)
{
    if (VATSUtils_DeferredPathLoc.x == NiPoint3_INFINITY_POINT3.x &&
        VATSUtils_DeferredPathLoc.y == NiPoint3_INFINITY_POINT3.y &&
        VATSUtils_DeferredPathLoc.z == NiPoint3_INFINITY_POINT3.z)
    {
        ApplyPathStraightLine(aspVATSAttacker, aspTargetRef, VATSUtils_fDesiredWarpRadius);
    }
    else
    {
        if (aspVATSAttacker.m_pObject && aspTargetRef.m_pObject)
        {
            ((PathCheckFn)(*(void***)aspVATSAttacker.m_pObject)[0x650 / 8])(
                aspVATSAttacker.m_pObject, &VATSUtils_DeferredPathLoc, 1);
            aspVATSAttacker.m_pObject->SetHeading(aspTargetRef.m_pObject);
            aspVATSAttacker.m_pObject->SettleActorAtLocation();
        }

        VATSUtils_DeferredPathLoc = NiPoint3_INFINITY_POINT3;
    }

    ((FinishFn)(*(void***)aspVATSAttacker.m_pObject)[0x280 / 8])(
        aspVATSAttacker.m_pObject, 1);
}
}   // namespace ns_VATSUtils_MoveToPathPosition
