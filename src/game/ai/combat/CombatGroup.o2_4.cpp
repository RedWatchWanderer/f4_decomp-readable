// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <float.h>
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x141029300
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_NotifyMemberKilled {
#define NIPOINT3COPY_SPECIAL_MEMBERS
class CombatController;
class TESForm;
class BGSWorldLocation {
public:
  NiPoint3 Location;
  TESForm *pSpace;
  BGSWorldLocation(const NiPoint3 &p, TESForm *space)
      : Location(p), pSpace(space) {}
};
class Actor;
class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {};
template <class T, class U = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle() : value(0) {}
  explicit BSPointerHandle(unsigned v) : value(v) {}
  BSPointerHandle(const BSPointerHandle &h) : value(h.value) {}
};
typedef BSPointerHandle<Actor> ActorHandle;
typedef BSPointerHandle<TESObjectREFR> RefHandle;
class Actor {
public:
  char refState[0xd0];
  NiPoint3 position;
  char actorState[0x328 - 0xdc];
  CombatController *pCombatController;
  CombatController *GetCombatController() const { return pCombatController; }
  ActorHandle GetActorHandle() throw();
  BGSWorldLocation TESObjectREFR_GetWorldLocation() const throw();
};
extern float AITimer_fTimer;
class CombatTarget {
public:
  char targetState[12];
  unsigned flags;
  int DetectionLevel;
  float fStealthPoints;
  BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation,
      LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
  float fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp,
      fLastAttackTimeStamp;
  void setAttack(const BGSWorldLocation &location) {
    fLastAttackTimeStamp = AITimer_fTimer;
    LastAttackLocation = location;
  }
};
class BSReadWriteLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *) throw();
class BSReadWriteLock {
public:
  unsigned owner, count;
};
class ReadGuard {
public:
  BSReadWriteLock *lock;
  ReadGuard(BSReadWriteLock *p) : lock(p) { BSReadWriteLock_LockForRead(p); }
  ~ReadGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class WriteGuard {
public:
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *p) : lock(p) { BSReadWriteLock_LockForWrite(p); }
  ~WriteGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class CombatBlackboard;
extern char CombatGroupMemberKilledSetKey;
extern void *CombatBlackboard_Get_CombatGroup(const CombatBlackboard *, const void *) throw();
extern bool BSTSetBase_GetIsElement_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(void *, const ActorHandle &) throw();
extern void *CombatBlackboard_GetData_CombatGroup(CombatBlackboard *, const void *) throw();
extern bool BSTScatterTableBase_SetAtImpl_CombatGroup_2(void *, const ActorHandle &,
                          const ActorHandle &) throw();
class CombatBlackboard {
public:
  char data[0x40];
  BSReadWriteLock lock;
  __forceinline bool recorded(const ActorHandle &h) {
    ReadGuard guard(&lock);
    void *set = CombatBlackboard_Get_CombatGroup(this, &CombatGroupMemberKilledSetKey);
    return set && BSTSetBase_GetIsElement_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5(set, h);
  }
  __forceinline void record(const ActorHandle &h) {
    WriteGuard guard(&lock);
    char *set = (char *)CombatBlackboard_GetData_CombatGroup(this, &CombatGroupMemberKilledSetKey);
    BSTScatterTableBase_SetAtImpl_CombatGroup_2(set + 8, h, h);
  }
};
class CombatGroup;
extern CombatTarget *CombatGroup_GetCombatTargetForActor_CombatGroup_2(CombatGroup *, ActorHandle) throw();
extern TESForm *TESObjectREFR_GetSpace(const Actor *) throw();
extern NiPoint3 CalculateModifiedAttackLocation(const Actor &, const CombatTarget &,
                              const NiPoint3 &, bool) throw();
extern void CombatGroup_AddSearchLocation(CombatGroup *, Actor *, const BGSWorldLocation &, int,
                          float, float) throw();
class CombatDialogueManager;
class TESTopicInfo;
extern TESTopicInfo *CombatDialogueManager_FindDialogue(const CombatDialogueManager *, Actor *,
                                   Actor *, int, int, bool, float) throw();
extern bool CombatUtilities_CheckLOS(Actor &, Actor &) throw();
extern bool CombatDialogueManager_StartDialogue_Actor_TESObjectREFR_int_int_TESTopicInfo_float(const CombatDialogueManager *, Actor *, Actor *, int,
                          int, TESTopicInfo *, float) throw();
extern float BSRandom_Float(float, float) throw();
extern float AITimer_fTimer, fCombatStealthPointKilledMaxValue_uValue_str, fCombatSearchLocationAttackKilledRadius_uValue_str, fCombatGroupMemberKilledCommentDistance_uValue_str,
    fCombatGroupMemberKilledGlanceDistance_uValue_str, fCombatGroupMemberKilledGlanceTimeMax_uValue_str, fCombatGroupMemberKilledGlanceTimeMin_uValue_str, fCombatGroupMemberKilledGlanceStartTimeMax_uValue_str, fCombatGroupMemberKilledGlanceStartTimeMin_uValue_str;
extern unsigned iCombatGroupMemberKilledGlanceCount_uValue_str;
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_113;
extern Actor *pPlayer_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool) throw();
class CombatViewController {
public:
  enum PRIORITY { GlancePriority = 4 };
};
class CombatViewControllerGlance {
public:
  char state[0x40];
  static __forceinline void *operator new(size_t n) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, n, 0, false);
  }
  CombatViewControllerGlance *CombatViewControllerGlance_ctor(CombatController *, int, RefHandle,
                                            float, float) throw();
};
extern void CombatController_AddCombatObject(CombatController *,
                          CombatViewControllerGlance *) throw();
struct CombatActorKilledEvent {
  Actor *pMember;
  Actor *pAttacker;
  CombatActorKilledEvent(Actor *member, Actor *attacker)
      : pMember(member), pAttacker(attacker) {}
};
extern void CombatGroup_NotifyMembers_CombatActorKilledEvent(const CombatGroup *, const CombatActorKilledEvent &,
                          Actor *) throw();
struct MemberDistance {
  Actor *actor;
  float distanceSquared;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct MemberArray : BSScrapArrayAllocator, BSTArrayBase {
  MemberDistance *items() { return (MemberDistance *)data; }
  MemberArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~MemberArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct CollectMembers {
  const BGSWorldLocation *location;
  const float *radius;
  MemberArray *members;
};
extern void CombatGroup_ForEachActiveMemberT_lambda_65dba650(CombatGroup *, const CollectMembers &,
                          Actor *) throw();
class CombatGroup {
public:
  char groupData[0x78];
  CombatBlackboard *pCombatBlackboard;
  char groupStrength[0x18];
  unsigned uiSearchCount;
  __forceinline void collect(MemberArray &memberArray,
                             const BGSWorldLocation &center, float radius,
                             Actor *ignore) {
    if (memberArray.data)
      memberArray.size = 0;
    CollectMembers collector = {&center, &radius, &memberArray};
    CombatGroup_ForEachActiveMemberT_lambda_65dba650(this, collector, ignore);
  }
  void NotifyMemberKilled(Actor *apMember, Actor *apAttacker);
};
// src: PC_PDB_2019 0x141029300
void CombatGroup::NotifyMemberKilled(Actor *apMember, Actor *apAttacker) {
  CombatBlackboard *board = pCombatBlackboard;
  if (board->recorded(apMember->GetActorHandle()))
    return;
  if (apAttacker) {
    CombatTarget *target = CombatGroup_GetCombatTargetForActor_CombatGroup_2(this, apAttacker->GetActorHandle());
    if (target) {
      target->setAttack(BGSWorldLocation(
          CalculateModifiedAttackLocation(*apMember, *target, apAttacker->position, false),
          TESObjectREFR_GetSpace(apAttacker)));
      target->flags &= ~0x400000u;
      CombatTarget *apT[1] = {target};
      float fSP = apT[0]->fStealthPoints;
      target->fStealthPoints = !(fSP >= fCombatStealthPointKilledMaxValue_uValue_str) ? fSP : fCombatStealthPointKilledMaxValue_uValue_str;
      if (uiSearchCount > 0u)
        CombatGroup_AddSearchLocation(this, apAttacker, target->LastAttackLocation, 3,
                      fCombatSearchLocationAttackKilledRadius_uValue_str, -FLT_MAX);
    }
  }
  MemberArray memberArray;
  collect(memberArray, apMember->TESObjectREFR_GetWorldLocation(), float(fCombatGroupMemberKilledCommentDistance_uValue_str),
          pPlayer_2);
  if (memberArray.size) {
    Actor *speaker;
    TESTopicInfo *topic =
        CombatDialogueManager_FindDialogue(BSTSingletonSDMBase_pinstanceS_113, memberArray.items()[0].actor, apMember, 3,
                      0x24, true, -1.0f);
    if (topic && CombatUtilities_CheckLOS(*memberArray.items()[0].actor, *apMember) &&
        CombatDialogueManager_StartDialogue_Actor_TESObjectREFR_int_int_TESTopicInfo_float(BSTSingletonSDMBase_pinstanceS_113, memberArray.items()[0].actor, apMember, 3,
                      0x24, topic, -1.0f))
      speaker = memberArray.items()[0].actor;
    else
      speaker = 0;
    unsigned count =
        memberArray.size < iCombatGroupMemberKilledGlanceCount_uValue_str ? memberArray.size : iCombatGroupMemberKilledGlanceCount_uValue_str;
    if (count) {
      size_t off = 0;
      for (unsigned i = 0; i < count; ++i, off += sizeof(MemberDistance)) {
        MemberDistance &item = *(MemberDistance *)((char *)memberArray.data + off);
      if (item.actor->GetCombatController() &&
          (item.actor == speaker ||
           item.distanceSquared < fCombatGroupMemberKilledGlanceDistance_uValue_str * fCombatGroupMemberKilledGlanceDistance_uValue_str)) {
        CombatViewControllerGlance *memory = (CombatViewControllerGlance *)
            CombatViewControllerGlance::operator new(
                sizeof(CombatViewControllerGlance));
        CombatViewControllerGlance *glance;
        if (memory) {
          float duration = BSRandom_Float(fCombatGroupMemberKilledGlanceTimeMin_uValue_str, fCombatGroupMemberKilledGlanceTimeMax_uValue_str);
          float delay = BSRandom_Float(fCombatGroupMemberKilledGlanceStartTimeMin_uValue_str, fCombatGroupMemberKilledGlanceStartTimeMax_uValue_str);
          glance = memory->CombatViewControllerGlance_ctor(
              item.actor->GetCombatController(), 4,
              RefHandle(apMember->GetActorHandle().value), delay, duration);
        } else
          glance = 0;
        CombatController_AddCombatObject(item.actor->GetCombatController(), glance);
      }
    }
    }
  }
  CombatGroup_NotifyMembers_CombatActorKilledEvent(this, CombatActorKilledEvent(apMember, apAttacker), apMember);
  pCombatBlackboard->record(apMember->GetActorHandle());
}
}   // namespace ns_CombatGroup_NotifyMemberKilled
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14102af60
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_ComputeTargetBoundingBox {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" float real_7f7fffff;
extern "C" float real_ff7fffff;
extern "C" bool BoundingBoxCoordinateHigh[8][3];

struct CombatActor
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
};

struct __declspec(align(8)) CombatTarget : CombatActor
{
    unsigned char pad_0010[0xc0];
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    T* m_pObject;
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
};

template <class T>
struct CombatHandlePtr
{
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject);
};

class CombatGroup
{
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    unsigned char pad_0020[0x108];

    void ComputeTargetBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (Actor instance)
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer) throw();
};

template <class T>
inline CombatHandlePtr<T>::CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
{

    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = ahObject;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, spObject);
    pObject = spObject.m_pObject;
}

// Inferred inline helper (name invented): the per-target body is a separate inline
// function in the original, shown by the lookup target being set up as an inlinee local.
static inline void ExpandBoundsForTarget(const CombatTarget& arTarget, NiPoint3* apCorners)
{
    CombatHandlePtr<Actor> sptarget(arTarget.hActor);
    if (sptarget.pObject)
    {
        NiPoint3 loc = sptarget.pObject->data.Location;
        for (unsigned int i = 0; i < 8; ++i)
            for (int j = 0; j < 3; ++j)
            {
                if (BoundingBoxCoordinateHigh[i][j])
                {
                    if ((&loc.x)[j] > (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = (&loc.x)[j];
                }
                else if (!((&loc.x)[j] >= (&apCorners[i].x)[j]))
                    (&apCorners[i].x)[j] = (&loc.x)[j];
            }

    }
}

// src: PC_PDB_2019 0x14102af60
void CombatGroup::ComputeTargetBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const
{
    if (!abAlreadyInitialized)
    {
        const float highBound = real_7f7fffff;
        const float lowBound = real_ff7fffff;
        for (unsigned int i = 0; i < 8; ++i)
            for (int j = 0; j < 3; ++j)
                (&apCorners[i].x)[j] = BoundingBoxCoordinateHigh[i][j] ? lowBound : highBound;
    }

    unsigned int uiCount = TargetArray.size;
    for (unsigned int t = 0; t < uiCount; ++t)
        ExpandBoundsForTarget(static_cast<CombatTarget*>(TargetArray.data)[t], apCorners);
}
}   // namespace ns_CombatGroup_ComputeTargetBoundingBox
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
