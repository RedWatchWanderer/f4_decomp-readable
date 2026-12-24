// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"

// @f4 0x141025c00
namespace ns_CombatGroup_Update {
// The engine's reader/writer lock (CombatGroup::Lock, 8 bytes at +0x120; field names are guesses).
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;     // name is a guess
    uint32_t uiLock;             // name is a guess
};

// Write-lock policy for BSAutoLock (name from the symbol map: BSAutoLockWriteLockPolicy<BSReadWriteLock>).
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

extern float AITimer_fTimer;  // current AI time

// AI timer: start time and duration; a duration of -FLT_MAX means not started (field names inferred).
class AITimer
{
public:
    float fStartTime;   // name inferred
    float fDuration;    // name inferred

    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }
};

class AITimeStamp
{
public:
    float fTimeStamp;   // src: PC_PDB_2019 (AITimeStamp)
};

class CombatTarget;
class CombatMember;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatBlackboard;
class CombatSearchLocation;
class CombatSearchDoor;
class BSPathingLOSGridMap;
class TESForm;

// The engine's array template (no members are used here).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// NiPointer: the engine's ref-counting smart pointer (not used here).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (class BGSWorldLocation, 24 bytes)
class BGSWorldLocation
{
public:
    NiPoint3 Point;   // +00
    TESForm* pSpace;  // +10
};

extern SettingT<GameSettingCollection> fCombatGroupUpdateTime;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax;

// src: PC_PDB_2019 (class CombatGroup, 296 bytes)
class CombatGroup
{
public:
    void Update();
    void UpdateClusters();
    void UpdateCombatStrength();
    void UpdateSearch();

private:
    void UpdateCounts();
    void UpdateAttackerCounts();
    void UpdateTargets();
    void UpdateMembers();
    void UpdateStealthPoints();

    uint32_t uiGroupID;                  // +00
    uint32_t uiGroupNum;                 // +04
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;               // +08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;               // +20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;            // +38
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;  // +40
    AITimer CombatStrengthTimer;         // +58
    AITimer UpdateTimer;                 // +60
    AITimer CombatMusicUpdateTimer;      // +68
    AITimer StealthPointUpdateTimer;     // +70
    CombatBlackboard* pCombatBlackboard; // +78
    float fMemberTotalHealth;            // +80
    float fMemberWeightedDPS;            // +84
    float fMemberCombatStrength;         // +88
    float fTargetTotalHealth;            // +8C
    float fTargetWeightedDPS;            // +90
    float fTargetCombatStrength;         // +94
    uint32_t uiSearchCount;              // +98
    BSPathingLOSGridMap* spPathingLOSGridMap;  // +A0 BSTSmartPointer (not used here)
    AITimer SearchUpdateTimer;           // +A8
    AITimer SearchAreaUpdateTimer;       // +B0
    AITimeStamp fSearchStartedTimeStamp; // +B8
    uint32_t hSearchingMember;           // +BC BSPointerHandle<Actor> (handle bits; not used here)
    BGSWorldLocation SearchCenter;       // +C0
    float fSearchRadius;                 // +D8
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;   // +E0
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;  // +F8
    uint32_t uiInitializedMemberCount;   // +110
    uint32_t uiFleeingMemberCount;       // +114
    uint32_t uiNonFleeingMemberCount;    // +118
    char cCombatMusicState;              // +11C
    BSReadWriteLock Lock;                // +120
};

// src: PC_PDB_2019 0x141025c00
void CombatGroup::Update()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(Lock);

    UpdateCounts();

    if (UpdateTimer.IsExpired())
    {
        UpdateAttackerCounts();
        UpdateTargets();
        UpdateMembers();
        UpdateClusters();
        UpdateTimer.fDuration = fCombatGroupUpdateTime.uValue.f + AITimer_fTimer - UpdateTimer.fStartTime;
    }

    UpdateStealthPoints();
    UpdateSearch();

    if (CombatStrengthTimer.fDuration <= -FLT_MAX)
    {
        UpdateCombatStrength();
    }

    if (cCombatMusicState == -1)
    {
        if (CombatMusicUpdateTimer.fDuration <= -FLT_MAX)
        {
            // Written as <= 0: == 0 compiles to a different branch than the game's.
            if (uiSearchCount <= 0)
            {
                CombatMusicUpdateTimer.Start(fCombatMusicGroupThreatRatioTimer.uValue.f);
            }
        }
        else if (CombatMusicUpdateTimer.IsExpired())
        {
            cCombatMusicState = 0;
            UpdateCombatStrength();
            if (fTargetCombatStrength > 0.0f)
            {
                float fRatio = fMemberCombatStrength / fTargetCombatStrength;
                if (fRatio > fCombatMusicGroupThreatRatioMin.uValue.f && fRatio < fCombatMusicGroupThreatRatioMax.uValue.f)
                {
                    cCombatMusicState = 1;
                }
            }
        }
    }
}
}   // namespace ns_CombatGroup_Update

// @f4 0x141029d90
namespace ns_CombatGroup_FindMemberNearLocation {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};

class BGSWorldLocation {
public:
    float GetDistanceSquared(const BGSWorldLocation& location) const;

private:
    NiPoint3 Point;
    TESForm* pSpace;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsInActiveCombat() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatMember {
public:
    BSPointerHandle<Actor> handle;
    uint8_t memberData[0x14];
};

class CombatGroup {
public:
    Actor* FindMemberNearLocation(const BGSWorldLocation& arWorldLoc, float afRadius,
                                  Actor* apIgnoreMember) const;

private:
    uint8_t precedingMembers[0x20];
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x141029d90
Actor* CombatGroup::FindMemberNearLocation(const BGSWorldLocation& arWorldLoc, float afRadius,
                                          Actor* apIgnoreMember) const
{
    const float radiusSquared = afRadius * afRadius;
    const uint32_t memberCount = MemberArray.size;
    for (uint32_t index = 0; index < memberCount; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].handle);
        Actor* member = spmember.get();
        if (member && member != apIgnoreMember && member->IsInActiveCombat()) {
            const BGSWorldLocation memberWorldLoc = member->GetWorldLocation();
            if (arWorldLoc.GetDistanceSquared(memberWorldLoc) < radiusSquared)
                return member;
        }
    }
    return nullptr;
}
}   // namespace ns_CombatGroup_FindMemberNearLocation

// @f4 0x14102adb0
namespace ns_CombatGroup_ComputeMemberBoundingBox {
extern "C" {
extern const float real_7f7fffff;
extern const float real_ff7fffff;
extern const bool BoundingBoxCoordinateHigh[8][3];
}

typedef void (*ReleaseFunc)(void* object);

struct BSHandleRefObject {
    void** vtable;
    long refCount;
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject ref;
    uint8_t pad2c[0xa0];
    NiPoint3 position;

    const NiPoint3& GetLocation() const { return position; }
    void DecRefCount()
    {
        BSHandleRefObject* self = &ref;
        long newCount = _InterlockedDecrement(&self->refCount);
        if ((newCount & 0x3ff) == 0) {
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(self->vtable[1]);
            release(self);
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p, int) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }

    T* m_pObject;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

static inline NiPointer<Actor> GetActor(ActorHandle handle)
{
    Actor* p = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, reinterpret_cast<NiPointer<Actor>&>(p));
    return NiPointer<Actor>(p, 0);
}

struct CombatMember {
    ActorHandle handle;
    uint8_t unk04[0x14];
};

struct CombatGroup {
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetBase;
    BSTArrayHeapAllocator MemberAllocator;
    BSTArrayBase MemberBase;

    void ComputeMemberBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const;
};

struct ActorHolder {
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// Inferred inline helper (name invented): the per-member body is a separate inline
// function in the original, shown by the lookup target being set up as an inlinee local.
static inline void ExpandBoundsForMember(const CombatMember& arMember, NiPoint3* apCorners)
{
    ActorHolder member;
    ActorHandle hmember = arMember.handle;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hmember, member.spActor);
    member.pActor = member.spActor.m_pObject;
    if (member.pActor) {
        NiPoint3 loc = member.pActor->GetLocation();
        const float* pLoc = &loc.x;
        unsigned int i = 0;
        do {
            for (int j = 0; j < 3; ++j) {
                if (BoundingBoxCoordinateHigh[i][j]) {
                    if (pLoc[j] > (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = pLoc[j];
                } else {
                    if (pLoc[j] < (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = pLoc[j];
                }
            }
        } while (++i < 8);
    }
}

// src: PC_PDB_2019 0x14102adb0
void CombatGroup::ComputeMemberBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const
{
    if (!abAlreadyInitialized) {
        float lower = real_7f7fffff;
        float upper = real_ff7fffff;
        unsigned int i = 0;
        do {
            apCorners[i].x = BoundingBoxCoordinateHigh[i][0] ? upper : lower;
            apCorners[i].y = BoundingBoxCoordinateHigh[i][1] ? upper : lower;
            apCorners[i].z = BoundingBoxCoordinateHigh[i][2] ? upper : lower;
        } while (++i < 8);
    }

    uint32_t count = MemberBase.size;
    for (uint32_t index = 0; index < count; ++index)
        ExpandBoundsForMember(static_cast<CombatMember*>(MemberAllocator.data)[index], apCorners);
}
}   // namespace ns_CombatGroup_ComputeMemberBoundingBox

// @f4 0x14102c0c0
namespace ns_CombatGroup_StartSearch {
class Actor;
class CombatBlackboard;
class HandleManager;

class BGSWorldLocation {
public:
    float position[3];
    void* space;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefHandle()
    {
        long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

enum ACTOR_COMBAT_STATE {
    kSearching = 2
};

class Actor : public TESObjectREFR {
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE state);
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
struct SpTarget16 {
    NiPointer<T> sp;
    T* unused;
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& handle)
    {
        BSPointerHandle<T> handleCopy = handle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

class CombatTarget {
public:
    BSPointerHandle<Actor> hTarget;
    uint8_t targetData[0x14];
    BGSWorldLocation lastKnownLocation;
    uint8_t trackingData[0x48];
    BGSWorldLocation lastAttackLocation;
    BGSWorldLocation lastDetectionEventLocation;
    uint8_t detectionData[4];
    AITimeStamp lastDetectedTime;
    AITimeStamp lastKnownLocationTime;
    AITimeStamp lastAttackTime;
    AITimeStamp lastDetectionEventTime;
    uint8_t locationData[4];
    AITimeStamp lastLostTargetTime;
    uint8_t searchData[0xc];
};

struct CombatMember {
    BSPointerHandle<Actor> hMember;
    uint8_t memberData[0x14];
};

struct CombatSearchLocation {
    enum TYPE {
        kUnconfirmedLocation,
        kKnownLocation,
        kDetectionEvent,
        kAttackLocation
    };
};

class CombatDialogueManager {
public:
    bool StartDialogue(Actor* speaker, TESObjectREFR* target, int category,
                       int subtype, bool immediate, float delay) const;
    void SetDialogueTimer(CombatBlackboard* blackboard, int category, int subtype, float delay) const;
};

extern "C" float AITimer_fTimer;
extern "C" const float real_ff7fffff;

__forceinline AITimeStamp MakeTimeStamp(float f)
{
    AITimeStamp ts;
    ts.fTimeStamp = f;
    return ts;
}

__forceinline float GetElapsed(const AITimeStamp& ts)
{
    return AITimer_fTimer - ts.fTimeStamp;
}

__forceinline bool IsValidTimeStamp(const AITimeStamp& ts, float inv)
{
    return ts.fTimeStamp != inv;
}

struct AITimer {
    void Start(float interval)
    {
        startTime = AITimer_fTimer;
        duration = interval;
    }

    float startTime;
    float duration;
};

template <class T>
struct CombatArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned int index) const { return static_cast<T*>(data)[index]; }
};

class CombatGroup {
public:
    void StartSearch();
    void UpdateSearchLocations();
    void ComputeSearchArea();
    void BuildSearchTeleportDoorArray();
    void AddSearchLocation(Actor* target, const BGSWorldLocation& location,
                           CombatSearchLocation::TYPE type, float radius, float time);
    Actor* FindClosestMemberToLocation(const BGSWorldLocation& location, Actor* exclude, float radius) const;

private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    CombatArray<CombatTarget> TargetArray;
    CombatArray<CombatMember> MemberArray;
    uint8_t groupUpdateData[0x40];
    CombatBlackboard* pCombatBlackboard;
    uint8_t combatStrengthData[0x18];
    unsigned int uiSearchCount;
    uint8_t searchGridData[0xc];
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
};

extern SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius;
extern SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius;
extern SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime;
extern "C" CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_113;

static_assert(sizeof(CombatTarget) == 0xd0, "Combat target stride");
static_assert(sizeof(CombatMember) == 0x18, "Combat member stride");
static_assert(sizeof(CombatArray<CombatTarget>) == 0x18, "Combat array size");

// src: PC_PDB_2019 0x14102c0c0
void CombatGroup::StartSearch()
{
    const unsigned int targetCount = TargetArray.size;
    UpdateSearchLocations();
    const float invalidTime = real_ff7fffff;

    for (unsigned int index = 0; index < targetCount; ++index) {
        const CombatTarget& target = TargetArray[index];
        CombatHandlePtr<Actor> sptarget(target.hTarget);
        if (Actor* actor = sptarget.get()) {
            if (GetElapsed(target.lastAttackTime) < fCombatSearchStartAttackLocationTimeLimit.uValue.f) {
                AddSearchLocation(actor, target.lastAttackLocation, CombatSearchLocation::kAttackLocation,
                                  fCombatSearchLocationAttackInitialRadius.uValue.f, invalidTime);
            } else if (GetElapsed(target.lastKnownLocationTime) < fCombatSearchStartKnownLocationTimeLimit.uValue.f) {
                int detected = (IsValidTimeStamp(target.lastDetectedTime, invalidTime) || IsValidTimeStamp(target.lastAttackTime, invalidTime)) ? 1 : 0;
                AddSearchLocation(actor, target.lastKnownLocation,
                                  static_cast<uint8_t>(detected) != 0 ? CombatSearchLocation::kKnownLocation : CombatSearchLocation::kUnconfirmedLocation,
                                  0.0f, invalidTime);
            }

            if (GetElapsed(target.lastDetectionEventTime) < fCombatSearchStartDetectionEventTimeLimit.uValue.f) {
                AddSearchLocation(actor, target.lastDetectionEventLocation, CombatSearchLocation::kDetectionEvent,
                                  fCombatSearchLocationEventInitialRadius.uValue.f, invalidTime);
            }
        }
    }

    ComputeSearchArea();
    BuildSearchTeleportDoorArray();
    uiSearchCount = 1;
    SearchUpdateTimer.duration = -1.0f;
    SearchAreaUpdateTimer.Start(fCombatSearchAreaUpdateTime.uValue.f);
    fSearchStartedTimeStamp = MakeTimeStamp(AITimer_fTimer);

    AITimeStamp flastLostTargetTimeStamp = MakeTimeStamp(invalidTime);
    const CombatTarget* lastLostTarget = nullptr;
    for (unsigned int index = 0; index < targetCount; ++index) {
        const CombatTarget& target = TargetArray[index];
        if (flastLostTargetTimeStamp.fTimeStamp < target.lastLostTargetTime.fTimeStamp) {
            flastLostTargetTimeStamp = target.lastLostTargetTime;
            lastLostTarget = &target;
        }
    }

    if (lastLostTarget && IsValidTimeStamp(lastLostTarget->lastDetectedTime, invalidTime)) {
        SpTarget16<Actor> sptarget;
        BSPointerHandle<Actor> handle = lastLostTarget->hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget.sp);
        if (Actor* target = sptarget.sp.get()) {
            Actor* member = FindClosestMemberToLocation(target->GetWorldLocation(), nullptr, 1000000.0f);
            if (member)
                BSTSingletonSDMBase_pinstanceS_113->StartDialogue(member, target, 5, 0x47, true, -1.0f);
        }
    }

    for (unsigned int index = 0; index < MemberArray.size; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].hMember);
        if (Actor* member = spmember.get())
            member->NotifyCombatStateChanged(kSearching);
    }

    BSTSingletonSDMBase_pinstanceS_113->SetDialogueTimer(pCombatBlackboard, 5, 0x3f, -1.0f);
    BSTSingletonSDMBase_pinstanceS_113->SetDialogueTimer(pCombatBlackboard, 5, 0x40, -1.0f);
}
}   // namespace ns_CombatGroup_StartSearch

// @f4 0x141030e60
namespace ns_CombatGroup_UpdateMembers {
// src: PC_PDB_2019 0x141030e60   CombatGroup::UpdateMembers

class HandleManager;
class CombatBlackboard;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatSearchDoor;
class CombatSearchLocation;
class BSPathingLOSGridMap;

extern SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance;

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0
};

// Actor::GetProcessLevel (src: PC_PDB_2019 0x140db8920; not yet bound in the shared map)
extern PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);

enum DETECTION_TYPE
{
    DETECTION_TYPE_NORMAL = 0
};

enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_HEAD = 2
};

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

    TObject* m_pObject;
};

template <class TObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: models interprocedural non-escape of &spSmartPointerOut from the template body in BSPointerHandle.h
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<TObject>& spSmartPointerOut);
};

template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : spObject(), pObject(0) {}
    CombatHandlePtr(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject;
    TObject* pObject;
};

class CombatMember
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    NiPointer<CombatCluster> spCluster;
};

class CombatTarget
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    int32_t DetectionLevel;
    float fStealthPoints;
    NiPoint3 LastKnownPoint;
    TESForm* pLastKnownSpace;
    NiPoint3 LastDetectedPoint;
    TESForm* pLastDetectedSpace;
    NiPoint3 LastSeenPoint;
    TESForm* pLastSeenSpace;
    NiPoint3 LastVisiblePoint;
    TESForm* pLastVisibleSpace;
    NiPoint3 LastAttackPoint;
    TESForm* pLastAttackSpace;
    NiPoint3 LastDetectedEventPoint;
    TESForm* pLastDetectedEventSpace;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    uint16_t usAttackerCount;
};

class DetectionLevels
{
public:
    DetectionLevels(int aiVisualLevel, int aiSoundLevel)
        : sVisualLevel(static_cast<short>(aiVisualLevel))
        , sSoundLevel(static_cast<short>(aiSoundLevel))
    {}

    short sVisualLevel;
    short sSoundLevel;
};

class DetectionState : public NiRefObject
{
public:
    DetectionState();
    virtual ~DetectionState();
    void SetDetectionData(
        DetectionLevels aDetectionLevel,
        DETECTION_TYPE aeDetectionType,
        bool abLOS,
        bool ab360LOS,
        ACTOR_LOS_LOCATION aeLOSLocation,
        const NiPoint3& arTargetLocation,
        const NiPoint3& arDetectedLocation,
        const NiPoint3& arVisibleLocation);

    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp LastLOSTimeStamp;
    AITimeStamp LastDetectedTimeStamp;
    AITimeStamp LastUpdatedTimeStamp;
    DetectionLevels DetectionLevel;
    uint32_t uiFlags;
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatGroup
{
public:
    DETECTION_PRIORITY UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState);

private:
    void UpdateMembers();

public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    BSPathingLOSGridMap* spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    NiPoint3 SearchCenterPoint;
    TESForm* pSearchCenterSpace;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

static_assert(sizeof(CombatMember) == 0x18, "CombatMember size");
static_assert(sizeof(CombatTarget) == 0xd0, "CombatTarget size");
static_assert(sizeof(DetectionLevels) == 0x4, "DetectionLevels size");
static_assert(sizeof(DetectionState) == 0x58, "DetectionState size");
static_assert(sizeof(CombatGroup) == 0x128, "CombatGroup size");

// src: PC_PDB_2019 0x141030e60
void CombatGroup::UpdateMembers()
{
    for (unsigned int uiMember = 0; uiMember < MemberArray.size; ++uiMember)
    {
        CombatHandlePtr<Actor> spmember(static_cast<CombatMember*>(MemberArray.data)[uiMember].hActor);
        if (spmember && Actor_GetProcessLevel(spmember) != PROCESS_TYPE_HIGH)
        {
            for (unsigned int uiTarget = 0; uiTarget < TargetArray.size; ++uiTarget)
            {
                CombatHandlePtr<Actor> sptarget(static_cast<CombatTarget*>(TargetArray.data)[uiTarget].hActor);
                if (sptarget)
                {
                    DetectionState detectionState;
                    // Q14: split CalculateDistanceSquared across uiTarget != 0 so pre-RA weighting seats
                    // spmember in rsi and uiTarget in edi before post-RA tail-merging collapses the branch.
                    float fLowDetectionDistance = fCombatDetectionLowDetectionDistance.Float();
                    float fDistSq = (uiTarget != 0)
                        ? CombatUtilities::CalculateDistanceSquared(spmember, sptarget)
                        : CombatUtilities::CalculateDistanceSquared(spmember, sptarget);
                    if (fDistSq < fLowDetectionDistance * fLowDetectionDistance)
                    {
                        detectionState.SetDetectionData(
                            DetectionLevels(100, 100),
                            DETECTION_TYPE_NORMAL,
                            true,
                            true,
                            ACTOR_LOS_LOCATION_HEAD,
                            sptarget->data.Location,
                            sptarget->data.Location,
                            sptarget->data.Location);
                    }
                    UpdateDetection(spmember, sptarget, &detectionState);
                }
            }
        }
    }
}
}   // namespace ns_CombatGroup_UpdateMembers
