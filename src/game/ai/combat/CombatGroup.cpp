// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimeStamp.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <float.h>
#include <stdint.h>
#include <atomic>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <string.h>
#include "MemoryManager.h"
#include "shared/ActorHandle.h"
#include "shared/ArrayCount.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Collector.h"
#include "shared/CombatBlackboardMemberBase.h"
#include "shared/CombatMember.h"
#include "shared/CombatObjectBase.h"
#include "shared/ConstructedObject.h"
#include "shared/Counts.h"
#include "shared/DetectionLevels.h"
#include "shared/EntryFilter.h"
#include "shared/HandleOwner.h"
#include "shared/InitializedOwner.h"
#include "shared/ManagedObject.h"
#include "shared/Member28_Object.h"
#include "shared/OwnedRef.h"
#include "shared/RefBase.h"
#include "shared/ReferenceHandle.h"
#include "shared/Registrant.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "TESFileContainer.h"
#include "shared/HandleManager.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "shared/CombatTarget.h"
#include "shared/Form.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/CombatViewController.h"
#include "shared/HandleRefObject.h"
#include "shared/BSTDerivedCreator.h"
#include "fields/CombatMember.h"
#include "fields/ActorKnowledge.h"
#include "fields/CombatGroupDetectionListener.h"
#include "fields/CombatGroup.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatBlackboard.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/CombatController.h"
#include "types/CombatDialogueManager.h"
#include "types/TESTopicInfo.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatSearchLocation.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatManager.h"
#include "types/CombatGroupDetectionListener.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/TargetStruct.h"
#include "types/CombatActor.h"
#include "enums/ACTOR_COMBAT_STATE.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/PROCESS_TYPE.h"
#include "types/CombatStrengthActorData.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/BSTSmartPointer_BSPathingLOSGridMap.h"
#include "layout/CombatTarget.h"
#include "layout/NiPointer_CombatCluster.h"

// @f4 0x141023eb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatGroup_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatGroup_lambda_3917b636_operator_call(lambda_3917b636* apValue, layout::BSResource_RHandleType_Entry_NiNode* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, aHandle->pEntry, apValue->aeNewPriority);
	return false;
}
}   // namespace ns_CombatGroup_lambda_3917b636_operator_call

// @f4 0x141023f00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatGroup_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatGroup_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatGroup_lambda_4b841932_operator_call

// @f4 0x141023f80  game/ai/combat/CombatGroup.cpp:214
namespace ns_CombatActor_ctor {
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(void* out);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct CombatActor {
    uint32_t hActor;
    uint32_t fWeightedDPS;
    uint32_t fCombatStrength;
    uint32_t Flags;
};

extern "C" CombatActor* CombatActor_ctor(CombatActor* self, Actor* apActor)
{
    self->hActor = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->fWeightedDPS = 0xbf800000U;
    self->fCombatStrength = 0xbf800000U;
    self->Flags = 0;
    if (apActor != nullptr && (apActor->m_uiRefCount & 0x3ff) == 0) {
        self->hActor = BSUntypedPointerHandle_21_5_hNull;
        return self;
    }
    uint32_t tmp;
    BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&tmp);
    self->hActor = tmp;
    return self;
}
}   // namespace ns_CombatActor_ctor

// @f4 0x141024100  game/ai/combat/CombatGroup.cpp:241
namespace ns_CombatActor_LoadGame {
class CombatGroup;

template <unsigned int Size, unsigned int Bits>
struct BSUntypedPointerHandle
{
};


template <class T>
class CombatFlagsT
{
public:
    T iFlags;
};

void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer * apBuffer, void * apHandle);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer * apBuffer, void * apData, unsigned int uiSize, unsigned int uiAlignment);
void CombatFlagsT_int_LoadGame(void * apFlags, BGSLoadGameBuffer * apBuffer);

// src: PDB 1.10.155
class CombatActor
{
public:
    void LoadGame(BGSLoadGameBuffer * apLoadGameBuffer, CombatGroup * apGroup);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

// src: PDB 1.10.155 - CombatActor::LoadGame
void CombatActor::LoadGame(BGSLoadGameBuffer * apLoadGameBuffer, CombatGroup * apGroup)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hActor);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fWeightedDPS, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fCombatStrength, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x12u)
        CombatFlagsT_int_LoadGame(&Flags, apLoadGameBuffer);
}
}   // namespace ns_CombatActor_LoadGame

// @f4 0x141024170  game/ai/combat/CombatGroup.cpp:252
namespace ns_CombatTarget_ctor_Actor {
// NiPoint3::ZERO.  src: modding community (Gamebryo)
extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 (class names)
template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
};
class Actor;
// A handle to a reference.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : iBits(0) {}
    BSPointerHandle& operator=(const BSPointerHandle& other)
    {
        iBits = other.iBits;
        return *this;
    }
    uint32_t iBits;
};
// The empty handle.  src: reasoned
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;
// The handle table's interface for one type.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static BSPointerHandle<T> CreateHandle(T* apObject);
};
// The count part of a reference's handle count.  src: reasoned
class BSHandleRefObject {
public:
    uint8_t pad00[0x8];
    uint32_t m_uiRefCount;
};
// A reference that is an actor.  src: PC_PDB_2019 (class name); layout src: reasoned
class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject kHandleRef;
};
// Gives a handle to an actor, or the empty handle for an actor no handle is held to.  src: reasoned
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && (apActor->kHandleRef.m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (bound name)
extern SettingT<GameSettingCollection> fCombatStealthPointMax;

// A place in the world: a position and the space it is in.  src: PC_PDB_2019 (class name); layout src: reasoned
class TESForm;
class BGSWorldLocation {
public:
    BGSWorldLocation()
    {
        kLocation = NiPoint3_ZERO;
        pSpace = 0;
    }
    NiPoint3 kLocation;
    float fPad0C;
    TESForm* pSpace;
};
// A time in the AI's clock.  src: PC_PDB_2019 (class name); layout src: reasoned
class AITimeStamp {
public:
    AITimeStamp() : fTime(-FLT_MAX) {}
    float fTime;
};
// How well each side detects the other.  src: PC_PDB_2019 (class name); layout src: reasoned
class DetectionLevels {
public:
    DetectionLevels() : sDetectionLevel(-1000), sDetectedLevel(-1000) {}
    int16_t sDetectionLevel;
    int16_t sDetectedLevel;
};

// One actor in a combat.  src: PC_PDB_2019 (class name); layout src: reasoned
class CombatActor {
public:
    CombatActor(Actor* apActor) : fValue04(-1.0f), fValue08(-1.0f), uiValue0C(0)
    {
        hActor = GetActorHandle(apActor);
    }
    BSPointerHandle<Actor> hActor;               // +00
    float fValue04;                              // +04
    float fValue08;                              // +08
    uint32_t uiValue0C;                          // +0C
};

// An actor a combat group fights.  src: PC_PDB_2019 (class and field names, field types)
class CombatTarget : public CombatActor {
public:
    // src: PC_PDB_2019 (bound name)
    CombatTarget(Actor* apActor);

    DetectionLevels DetectionLevel;              // +10
    float fStealthPoints;                        // +14
    BGSWorldLocation LastKnownLocation;          // +18
    BGSWorldLocation LastDetectedLocation;       // +30
    BGSWorldLocation LastSeenLocation;           // +48
    BGSWorldLocation LastVisibleLocation;        // +60
    BGSWorldLocation LastAttackLocation;         // +78
    BGSWorldLocation LastDetectedEventLocation;  // +90
    AITimeStamp fLastSeenTimeStamp;              // +A8
    AITimeStamp fLastDetectedTimeStamp;          // +AC
    AITimeStamp fLastKnownTimeStamp;             // +B0
    AITimeStamp fLastAttackTimeStamp;            // +B4
    AITimeStamp fLastDetectedEventTimeStamp;     // +B8
    AITimeStamp fSuspectedTimeStamp;             // +BC
    AITimeStamp fLostTimeStamp;                  // +C0
    BSPointerHandle<Actor> hDetectingMember;     // +C4
    uint16_t usAttackerCount;                    // +C8
};

// Builds a combat target for an actor: full stealth points, no known places or times.
// The member constructors set the places, times and detection levels.
// src: PC_PDB_2019 0x141024170
CombatTarget::CombatTarget(Actor* apActor) :
    CombatActor(apActor),
    fStealthPoints(fCombatStealthPointMax.uValue.f - 1.0f),
    usAttackerCount(0)
{
}
}   // namespace ns_CombatTarget_ctor_Actor

// @f4 0x141024350  game/ai/combat/CombatGroup.cpp:258
namespace ns_CombatTarget_MergeData {


struct AITimeStamp {
    float fTimeStamp;
    bool IsNewerThan(const AITimeStamp& previous) const { return fTimeStamp > previous.fTimeStamp; }
};

bool DetectionLevels_Merge(DetectionLevels*, DetectionLevels);

static inline float Higher(float current, float update)
{
    return current > update ? current : update;
}

class CombatTarget {
public:
    uint32_t targetHandle;
    float level, stealthPoints;
    uint32_t state;
    DetectionLevels detection;
    float minimumValue;
    BGSWorldLocation lastKnown, location30, location48, location60, location78, location90;
    AITimeStamp pairedLocationTime, location30Time, lastKnownTime, location78Time, location90Time;
    AITimeStamp timeBC, timeC0;
    uint32_t attackedMember;
    uint16_t attackerCount, flags;

    void Merge(const CombatTarget& incoming);
};

// src: CombatGroup caller resolves the target's actor handle before merging records.
// CommonLib's CombatTarget and BGSWorldLocation names describe the corresponding record types.
void CombatTarget::Merge(const CombatTarget& arCombatTarget)
{
    level = Higher(level, arCombatTarget.level);
    stealthPoints = Higher(stealthPoints, arCombatTarget.stealthPoints);
    DetectionLevels_Merge(&detection, arCombatTarget.detection);
    if (!(arCombatTarget.minimumValue >= minimumValue))
        minimumValue = arCombatTarget.minimumValue;

    if (arCombatTarget.location30Time.IsNewerThan(location30Time)) {
        location30Time = arCombatTarget.location30Time;
        location30 = arCombatTarget.location30;
    }
    if (arCombatTarget.pairedLocationTime.IsNewerThan(pairedLocationTime)) {
        pairedLocationTime = arCombatTarget.pairedLocationTime;
        location48 = arCombatTarget.location48;
        location60 = arCombatTarget.location60;
    }
    if (arCombatTarget.lastKnownTime.IsNewerThan(lastKnownTime)) {
        lastKnownTime = arCombatTarget.lastKnownTime;
        lastKnown = arCombatTarget.lastKnown;
    }
    if (arCombatTarget.timeBC.IsNewerThan(timeBC))
        timeBC = arCombatTarget.timeBC;
    if (arCombatTarget.timeC0.IsNewerThan(timeC0))
        timeC0 = arCombatTarget.timeC0;
    if (arCombatTarget.location78Time.IsNewerThan(location78Time)) {
        location78Time = arCombatTarget.location78Time;
        location78 = arCombatTarget.location78;
    }
    if (arCombatTarget.location90Time.IsNewerThan(location90Time)) {
        location90Time = arCombatTarget.location90Time;
        location90 = arCombatTarget.location90;
    }
    attackerCount += arCombatTarget.attackerCount;
    state = arCombatTarget.state;
}
}   // namespace ns_CombatTarget_MergeData

// @f4 0x141024560  game/ai/combat/CombatGroup.cpp:310
namespace ns_CombatTarget_SetSuspected {
extern float AITimer_fTimer;

struct AITimer
{
    float fTime;
};

class CombatTarget
{
public:
    void SetSuspected(bool abValue);

    char pad0[0xc];
    uint32_t flagsLow : 20;
    uint32_t bSuspected : 1;
    uint32_t flagsHigh : 11;
    char pad10[0xbc - 0x10];
    AITimer suspectedTimer;

    bool IsSuspected() const { return bSuspected ? true : false; }
};

// src: PC_PDB_2019 0x141024560
void CombatTarget::SetSuspected(bool abValue)
{
    if (IsSuspected() != abValue)
    {
        if (abValue)
        {
            bSuspected = 1;
            AITimer t; t.fTime = AITimer_fTimer;
            suspectedTimer = t;
        }
        else
        {
            bSuspected = 0;
            AITimer t; t.fTime = -3.402823466e+38F;
            suspectedTimer = t;
        }
    }
}
}   // namespace ns_CombatTarget_SetSuspected

// @f4 0x1410245c0  game/ai/combat/CombatGroup.cpp:321
namespace ns_CombatTarget_SetLost {

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
    Handle handle;
};

template <class T> class CombatFlagsT {
public:
    bool IsSet(T flag) const { return (bits & flag) != 0; }
    void Set(T flag, bool enabled) {
        if (enabled)
            bits |= flag;
        else
            bits &= ~flag;
    }
private:
    T bits;
};

class CombatActor {
protected:
    BSPointerHandle<Actor> actorHandle;
    float damagePerSecond;
    float combatStrength;
    CombatFlagsT<int> flags;
};


extern "C" float AITimer_fTimer; // Current AI time, also used by GetTargetLastDetectedEventLocation.
class AITimeStamp {
public:
    explicit AITimeStamp(float value) : fTimeStamp(value) {}
private:
    float fTimeStamp;
};

class CombatTarget : public CombatActor {
public:
    void SetLost(bool lost);
private:
    enum { kKnown = 1 << 16, kLost = 1 << 17 };
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor> hDetectingMember;
    uint16_t usAttackerCount;
};

// src: PC_PDB_2019 0x1410245c0
void CombatTarget::SetLost(bool abValue)
{
    if (flags.IsSet(kLost) != abValue) {
        flags.Set(kLost, abValue);
        fLostTimeStamp = AITimeStamp(abValue ? AITimer_fTimer : -FLT_MAX);
        flags.Set(kKnown, abValue ? false : flags.IsSet(kKnown));
    }
}
}   // namespace ns_CombatTarget_SetLost

// @f4 0x141024640  game/ai/combat/CombatGroup.cpp:334
namespace ns_CombatTarget_SaveGame {
// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = iBufferPosition + sizeof(T);
        if (size > iBufferSize)
            ExpandBuffer(size);
        *(T*)(Buffer + iBufferPosition) = value;
        iBufferPosition = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* Buffer;         // 08
    uint32_t iBufferSize;    // 10
    uint32_t iBufferPosition;        // 14
};

class CombatGroup;

// src: PC_PDB_2019 (CombatActor)
class CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    uint8_t pad00[0x10];
};

// src: PC_PDB_2019 (DetectionLevels)
class DetectionLevels
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint32_t uiLevels;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimeStamp;
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget : public CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefCount();
    }

    DetectionLevels DetectionLevel;                 // 10
    float fStealthPoints;                           // 14
    BGSWorldLocation LastKnownLocation;             // 18
    BGSWorldLocation LastDetectedLocation;          // 30
    BGSWorldLocation LastSeenLocation;              // 48
    BGSWorldLocation LastVisibleLocation;           // 60
    BGSWorldLocation LastAttackLocation;            // 78
    BGSWorldLocation LastDetectedEventLocation;     // 90
    AITimeStamp fLastSeenTimeStamp;                 // a8
    AITimeStamp fLastDetectedTimeStamp;             // ac
    AITimeStamp fLastKnownTimeStamp;                // b0
    AITimeStamp fLastAttackTimeStamp;               // b4
    AITimeStamp fLastDetectedEventTimeStamp;        // b8
    AITimeStamp fSuspectedTimeStamp;                // bc
    AITimeStamp fLostTimeStamp;                     // c0
    ActorHandle hDetectingMember;                   // c4
    uint16_t usAttackerCount;                       // c8
};

// src: PC_PDB_2019 0x141024640
void CombatTarget::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const
{
    CombatActor::SaveGame(apSaveGameBuffer, apGroup);
    DetectionLevel.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fStealthPoints);
    apSaveGameBuffer->Write(usAttackerCount);
    SaveActor(apSaveGameBuffer, hDetectingMember);
    LastKnownLocation.SaveGame(apSaveGameBuffer);
    LastDetectedLocation.SaveGame(apSaveGameBuffer);
    LastSeenLocation.SaveGame(apSaveGameBuffer);
    LastVisibleLocation.SaveGame(apSaveGameBuffer);
    LastAttackLocation.SaveGame(apSaveGameBuffer);
    LastDetectedEventLocation.SaveGame(apSaveGameBuffer);
    fLastDetectedTimeStamp.SaveGame(apSaveGameBuffer);
    fLastKnownTimeStamp.SaveGame(apSaveGameBuffer);
    fLastSeenTimeStamp.SaveGame(apSaveGameBuffer);
    fLostTimeStamp.SaveGame(apSaveGameBuffer);
    fLastAttackTimeStamp.SaveGame(apSaveGameBuffer);
    fLastDetectedEventTimeStamp.SaveGame(apSaveGameBuffer);
    fSuspectedTimeStamp.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatTarget_SaveGame

// @f4 0x1410247e0  game/ai/combat/CombatGroup.cpp:362
namespace ns_CombatTarget_LoadGame {

class CombatGroup;


struct CombatTarget                            // src: PC_PDB_2019 0x1410247e0
{
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, CombatGroup* apGroup);

    // CombatActor base
    unsigned int hActor;                       // 0x00
    float fWeightedDPS;                        // 0x04
    float fCombatStrength;                     // 0x08
    unsigned int Flags;                        // 0x0c
    DetectionLevels DetectionLevel;            // 0x10
    float fStealthPoints;                      // 0x14
    BGSWorldLocation LastKnownLocation;        // 0x18
    BGSWorldLocation LastDetectedLocation;     // 0x30
    BGSWorldLocation LastSeenLocation;         // 0x48
    BGSWorldLocation LastVisibleLocation;      // 0x60
    BGSWorldLocation LastAttackLocation;       // 0x78
    BGSWorldLocation LastDetectedEventLocation; // 0x90
    AITimeStamp fLastSeenTimeStamp;            // 0xa8
    AITimeStamp fLastDetectedTimeStamp;        // 0xac
    AITimeStamp fLastKnownTimeStamp;           // 0xb0
    AITimeStamp fLastAttackTimeStamp;          // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;   // 0xb8
    AITimeStamp fSuspectedTimeStamp;           // 0xbc
    AITimeStamp fLostTimeStamp;                // 0xc0
    unsigned int hDetectingMember;             // 0xc4
    unsigned short usAttackerCount;            // 0xc8
};

extern "C" {
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(void* aBuffer, void* aHandle);
void BGSLoadGameBuffer_LoadDataEndian(void* aBuffer, void* aData, unsigned int aFirst, unsigned int aSecond);
void CombatFlagsT_int_LoadGame(void* aFlags, void* aBuffer);
void DetectionLevels_LoadGame(void* aDetection, void* aBuffer);
void CombatFlagsT_short_LoadGame(void* aFlags, void* aBuffer);
void BGSWorldLocation_LoadGame(void* aLocation, void* aBuffer);
void AITimeStamp_LoadGame(void* aStamp, void* aBuffer);
}

void CombatTarget::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, CombatGroup* apGroup) // src: PC_PDB_2019 0x1410247e0
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hActor);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fWeightedDPS, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fCombatStrength, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x12)
        CombatFlagsT_int_LoadGame(&Flags, apLoadGameBuffer);
    DetectionLevels_LoadGame(&DetectionLevel, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fStealthPoints, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &usAttackerCount, 2, 2);
    if (apLoadGameBuffer->GetVersion() < 0x12)
    {
        short tempFlags = 0;
        CombatFlagsT_short_LoadGame(&tempFlags, apLoadGameBuffer);
        Flags |= tempFlags << 16;
    }
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hDetectingMember);
    BGSWorldLocation_LoadGame(&LastKnownLocation, apLoadGameBuffer);
    BGSWorldLocation_LoadGame(&LastDetectedLocation, apLoadGameBuffer);
    BGSWorldLocation_LoadGame(&LastSeenLocation, apLoadGameBuffer);
    BGSWorldLocation_LoadGame(&LastVisibleLocation, apLoadGameBuffer);
    BGSWorldLocation_LoadGame(&LastAttackLocation, apLoadGameBuffer);
    BGSWorldLocation_LoadGame(&LastDetectedEventLocation, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fLastDetectedTimeStamp, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fLastKnownTimeStamp, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fLastSeenTimeStamp, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fLostTimeStamp, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fLastAttackTimeStamp, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fLastDetectedEventTimeStamp, apLoadGameBuffer);
    AITimeStamp_LoadGame(&fSuspectedTimeStamp, apLoadGameBuffer);
}
}   // namespace ns_CombatTarget_LoadGame

// @f4 0x141024980  game/ai/combat/CombatGroup.cpp:396
namespace ns_CombatMember_MergeData {
// addr: 0x141024980
// src: public symbol PC_PDB_2019 0x141024980
// CombatMember::MergeData(arCombatMember)

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class CombatMember {
public:
    float f0;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
    NiRefObject* spCluster;
public:
    void MergeData(CombatMember* op);
};

void CombatMember::MergeData(CombatMember* arCombatMember) {
    CombatMember& o = *arCombatMember;
    float a = o.fWeightedDPS;
    fWeightedDPS = fWeightedDPS > a ? fWeightedDPS : a;
    float b = o.fCombatStrength;
    fCombatStrength = fCombatStrength > b ? fCombatStrength : b;
    NiRefObject* old = spCluster;
    NiRefObject* nw = o.spCluster;
    if (old != nw) {
        if (nw) _InterlockedIncrement(&nw->m_uiRefCount);
        spCluster = nw;
        if (old) {
            long count = _InterlockedDecrement(&old->m_uiRefCount);
            if (count == 0)
                old->DeleteThis();
        }
    }
    Flags = o.Flags;
}
}   // namespace ns_CombatMember_MergeData

// @f4 0x141024a20  game/ai/combat/CombatGroup.cpp:407
extern "C" {
    void CombatActor_SaveGame(void* param);
    void CombatObjectT_Save_CombatObject(void* param1, void* param2);
}

void CombatMember_SaveGame(void* self, void* apSaveGameBuffer) {
    CombatActor_SaveGame(self);
    void* arg_rdx = *(void* *)&((fields::CombatMember *)self)->spCluster_m_pObject;
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, arg_rdx);
}

// @f4 0x141024a60  game/ai/combat/CombatGroup.cpp:417
namespace ns_CombatMember_LoadGame {


// A saved game being read.
class BGSLoadGameBuffer {
public:
    virtual void Unknown0();
    virtual uint8_t GetVersion();
};

void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer* buffer, void* data, uint32_t size, uint32_t savedSize);

// Reads one plain value from the save.
template <class Type>
inline void LoadValue(BGSLoadGameBuffer* buffer, Type& value)
{
    BGSLoadGameBuffer_LoadDataEndian(buffer, &value, sizeof(Type), sizeof(Type));
}

void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(BGSLoadGameBuffer* buffer, ReferenceHandle* handle);

// A set of flags with its own way of loading.
struct CombatFlagsT_int {
    void CombatFlagsT_int_LoadGame(BGSLoadGameBuffer* buffer);

    uint32_t Flags;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(BGSLoadGameBuffer* buffer);

struct CombatMember {
    void CombatMember_LoadGame(BGSLoadGameBuffer* buffer);

    ReferenceHandle target;
    uint32_t unk04;
    uint32_t unk08;
    CombatFlagsT_int flags;
    NiPointer<NiRefObject> object;
};

// Reads the record from a save. Saves from version 0x12 on store the flags before the object; older ones store a
// second flag word after it, which goes into the upper half.
void CombatMember::CombatMember_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &target);
    LoadValue(apLoadGameBuffer, unk04);
    LoadValue(apLoadGameBuffer, unk08);
    if (apLoadGameBuffer->GetVersion() >= 0x12) {
        flags.CombatFlagsT_int_LoadGame(apLoadGameBuffer);
    }
    object = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() < 0x12) {
        CombatFlagsT_int tempFlags;
        tempFlags.Flags = 0;
        tempFlags.CombatFlagsT_int_LoadGame(apLoadGameBuffer);
        flags.Flags |= tempFlags.Flags << 16;
    }
}
}   // namespace ns_CombatMember_LoadGame

// @f4 0x141024b30  game/ai/combat/CombatGroup.cpp:432
extern "C" {
    extern void* pCombatSearchLocationScoreArray[];
}

float CombatSearchLocation_GetBaseScore(void* obj) {
    struct Source {
        uint8_t unk00[0x1c];
        int32_t index;
    };
    Source* src = (Source*)obj;
    int32_t idx = src->index;
    void* ptr = pCombatSearchLocationScoreArray[idx];
    struct Target {
        uint64_t unk00;
        float val;
    };
    Target* target = (Target*)ptr;
    return target->val;
}

// @f4 0x141024b50  game/ai/combat/CombatGroup.cpp:439
namespace ns_CombatSearchLocation_GetScore {
extern float AITimer_fTimer;
extern unsigned char pCombatSearchLocationScoreArray[];

float CombatSearchLocation_GetScore(const CombatSearchLocation* self)
{
    const float value1 = self->fTimeStamp.fTimeStamp;
    const float value2 = -FLT_MAX;
    if (!(!(value1 > value2))) {
        const float value3 = FLT_MAX;
        if (!(value1 >= value3)) {
            const int32_t value4 = self->eType;
            const float value5 = AITimer_fTimer;
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(reinterpret_cast<uintptr_t>(pCombatSearchLocationScoreArray) + (static_cast<uint64_t>(static_cast<int64_t>(value4)) * 8));
            const float value7 = *reinterpret_cast<const float*>(value6 + 0x8);
            return (value7 - (value5 - value1));
        }
        const float value4 = -1.0f;
        return value4;
    }
    const float value3 = -1.0f;
    return value3;
}
}   // namespace ns_CombatSearchLocation_GetScore

// @f4 0x141024d30  game/ai/combat/CombatGroup.cpp:504
namespace ns_CombatSearchLocation_LoadGame {
struct CombatSearchLocation;

struct Member18_Object
{
	char iBits[0x4];
};

struct Member1c_Object
{
	char data[0x4];
};


struct Member24_Object
{
	char data[0x4];
};

struct CombatSearchLocation
{
	char pad00[0x18];
	Member18_Object hActor;
	Member1c_Object eType;
	AITimeStamp fTimeStamp;
	Member24_Object fRadius;
	Member28_Object k28;
    void LoadGame(unsigned __int64 auiArg1);
};

void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(unsigned __int64, void*);
void BGSWorldLocation_LoadGame(CombatSearchLocation*, unsigned __int64);
void AITimeStamp_LoadGame(void*, unsigned __int64);
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void CombatFlagsT_int_LoadGame(void*, unsigned __int64);

void CombatSearchLocation::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &hActor);
	BGSWorldLocation_LoadGame(this, apLoadGameBuffer);
	AITimeStamp_LoadGame(&fTimeStamp, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eType, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fRadius, 4, 4);
	CombatFlagsT_int_LoadGame(&k28, apLoadGameBuffer);
}
}   // namespace ns_CombatSearchLocation_LoadGame

// @f4 0x141024db0  game/ai/combat/CombatGroup.cpp:460

extern void *pCombatSearchLocationPriorityScoreArray[];

int CombatSearchLocation::CalculatePriority(float afScore) const {
  int i = 3;
  __int64 cursor = reinterpret_cast<__int64>(&pCombatSearchLocationPriorityScoreArray[3]);
  __int64 end = reinterpret_cast<__int64>(&pCombatSearchLocationPriorityScoreArray[0]);
  int result = 0;
  do {
    const char *object = *reinterpret_cast<const char *const *>(cursor);
    if (afScore >= *reinterpret_cast<const float *>(object + 8)) {
      result = i;
      break;
    }
    cursor -= 8;
    --i;
  } while (cursor > end);
  return result;
}


// @f4 0x141024df0  game/ai/combat/CombatGroup.cpp:515
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8AndA(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint16_t*>(fields + 8) = 0;
    fields[10] = 0;
    return fields;
}

// @f4 0x141024e10  game/ai/combat/CombatGroup.cpp:519
namespace ns_CombatSearchDoor_ctor_TESObjectREFR {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct TESObjectREFR {
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t m_uiRefCount;
};

struct CombatSearchDoor {
    uint32_t hDoor;
    uint32_t hLinkedDoor;
    uint16_t third;
    uint8_t bReserved;
    CombatSearchDoor() : hDoor(0), hLinkedDoor(0), third(0), bReserved(0) {}
};

struct BSPointerHandle_TESObjectREFR {
    uint32_t iBits;
};

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(BSPointerHandle_TESObjectREFR* out, TESObjectREFR* obj);

CombatSearchDoor* CombatSearchDoor_ctor(CombatSearchDoor* out, TESObjectREFR* apDoor, TESObjectREFR* apLinkedDoor)
{
    out->hDoor = 0;
    out->hLinkedDoor = 0;
    out->third = 0;
    out->bReserved = 0;
    uint32_t x;
    if (apDoor && (apDoor->m_uiRefCount & 0x3ff) == 0) {
        x = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle_TESObjectREFR v;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&v, apDoor);
        x = v.iBits;
    }
    out->hDoor = x;
    if (apLinkedDoor && (apLinkedDoor->m_uiRefCount & 0x3ff) == 0) {
        out->hLinkedDoor = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle_TESObjectREFR v;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&v, apLinkedDoor);
        out->hLinkedDoor = v.iBits;
    }
    return out;
}
}   // namespace ns_CombatSearchDoor_ctor_TESObjectREFR

// @f4 0x141024ea0  game/ai/combat/CombatGroup.cpp:529
namespace ns_CombatGroupDetectionListener_DetectionUpdated {
struct RefCounted {
    void** vtable;
    long refCount;
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(__int64, __int64);
__declspec(noalias) int CombatGroup_UpdateDetection(__int64, __int64, __int64, __int64);

int CombatGroupDetectionListener_DetectionUpdated(__int64 obj, __int64 apKnowledge)
{
    struct Locals {
        __int64 first;
        __int64 unused;
        __int64 second;
    } spmember;
    int enewPriority;
    unsigned int value2;
    __int64 value3;
    __int64 value4;
    int value5;
    unsigned int value6;
    __int64 value7;
    __int64 value8;
    int value9;
    __int64 ptr;
    __int64 ptr2;
    __int64 value10;
    enewPriority = 0;
    if (*(__int64 *)&((fields::CombatGroupDetectionListener *)obj)->pCombatGroup != 0) {
        value2 = *(int *)&((fields::ActorKnowledge *)apKnowledge)->hOwner_iBits;
        value3 = (__int64)&value5;
        value4 = (__int64)&spmember;
        (&spmember.first)[0] = 0;
        value5 = value2;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(value3, value4);
        auto t3 = apKnowledge;
        value6 = *(int*)(t3 + 0x14);
        auto* fieldPtr1 = &spmember.second;
        value7 = (__int64)fieldPtr1;
        value8 = (__int64)&value9;
        value9 = value6;
        spmember.second = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(value8, value7);
        ptr = (&spmember.first)[0];
        ptr2 = spmember.second;
        if (ptr != 0) {
            if (ptr2 == 0) goto done;
            value10 = (&*(__int64 *)&((fields::ActorKnowledge *)apKnowledge)->spDetectionState_m_pObject)[0];
            if (value10 != 0) {
                auto t2 = obj;
                enewPriority = CombatGroup_UpdateDetection(*(__int64*)(t2 + 0x10), ptr, ptr2, value10);
            }
        }
        if (ptr2 != 0) {
            RefCounted* ref2 = (RefCounted*)(ptr2 + 32);
            if ((_InterlockedDecrement(&ref2->refCount) & 0x3ff) == 0) {
                ((void (*)(RefCounted*))ref2->vtable[1])(ref2);
            }
            ptr = spmember.first;
        }
        done:
        if (ptr != 0) {
            RefCounted* ref = (RefCounted*)(ptr + 32);
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0) {
                ((void (*)(RefCounted*))ref->vtable[1])(ref);
            }
        }
    }
    return enewPriority;
}
}   // namespace ns_CombatGroupDetectionListener_DetectionUpdated

// @f4 0x141024fb0  game/ai/combat/CombatGroup.cpp:207

class CombatGroup;

// src: reasoned - field accessor at offset 0x10
void CombatGroupDetectionListener::ClearCombatGroup()
{
    pCombatGroup = nullptr;
}


// @f4 0x141025280  game/ai/combat/CombatGroup.cpp:588
namespace ns_CombatCluster_CheckStraightLine {
class NiPoint3 {
public:
    float x, y, z;

    float SqrLength() const { return x * x + y * y + z * z; }

    NiPoint3() {}
    NiPoint3(float newX, float newY, float newZ) : x(newX), y(newY), z(newZ) {}

    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    NiPoint3 operator+(const NiPoint3& rhs) const { return NiPoint3(x + rhs.x, y + rhs.y, z + rhs.z); }
};

struct CombatMathUtilities_LineSegment {
    NiPoint3 Start;
    NiPoint3 Vector;
    float fSquaredLength;

    CombatMathUtilities_LineSegment(const NiPoint3& start, const NiPoint3& end)
        : Start(start)
    {
        Vector.x = end.x - Start.x;
        Vector.y = end.y - Start.y;
        Vector.z = end.z - Start.z;
        fSquaredLength = Vector.SqrLength();
    }
};

struct Box {
    unsigned char header[0x10];
    float Orientation[3][4];
    NiPoint3 Center;
    NiPoint3 HalfExtents;
};

bool ClipSegmentToOrientedBox(const CombatMathUtilities_LineSegment&, const Box&, float& enter, float& exit);

class CombatCluster {
public:
    bool CheckStraightLine(const NiPoint3& start, NiPoint3& end) const;

private:
    unsigned char clusterData[0x30];
    Box bounds;
};

// src: PC_PDB_2019 0x141025280
bool CombatCluster::CheckStraightLine(const NiPoint3& arStart, NiPoint3& arEnd) const
{
    struct ClipFractions {
        float entry;
        float exit;
    };
    ClipFractions fintersection = {};
    const CombatMathUtilities_LineSegment lineSegment(arStart, arEnd);
    if (ClipSegmentToOrientedBox(lineSegment, bounds, fintersection.entry, fintersection.exit) && !(fintersection.entry > 0.0f)) {
        const float fraction = fintersection.exit;
        const NiPoint3& direction = lineSegment.Vector;
        arEnd = direction * fraction + arStart;
        return false;
    }
    return true;
}
}   // namespace ns_CombatCluster_CheckStraightLine

// @f4 0x141025390  game/ai/combat/CombatGroup.cpp:607
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatCluster_GetPosition {
#define NIPOINT3_SPECIAL_MEMBERS

namespace CombatMathUtilities
{
    class Shape
    {
        char shapeData[0x4];
    };

    struct __declspec(align(16)) Axis
    {
        float x, y, z, w;
    };

    class __declspec(align(16)) Box : public Shape
    {
    public:
        Axis Orientation[3];
        NiPoint3 Center;
        NiPoint3 HalfExtents;
    };
}

class CombatObject
{
public:
    virtual ~CombatObject();
    char objectData[8];
};

class CombatCluster : public CombatObject
{
public:
    NiPoint3 GetPosition(const NiPoint3& arLocation) const;

    char MemberArray[0x18];
    CombatMathUtilities::Box Box;
    float fHeading;
};

NiPoint3 CombatCluster::GetPosition(const NiPoint3& arLocation) const
{
    auto t1 = arLocation.y;
    NiPoint3 kLocal(
        Box.Orientation[0].x * (arLocation.x - (&Box.Center.x)[0]) + Box.Orientation[0].y * (t1 - Box.Center.y) + Box.Orientation[0].z * (arLocation.z - Box.Center.z),
        Box.Orientation[0x1].x * (arLocation.x - Box.Center.x) + Box.Orientation[1].y * (t1 - Box.Center.y) + Box.Orientation[1].z * (arLocation.z - Box.Center.z),
        Box.Orientation[2].x * (arLocation.x - Box.Center.x) + Box.Orientation[2].y * (t1 - Box.Center.y) + Box.Orientation[2].z * (arLocation.z - Box.Center.z));
    return NiPoint3(kLocal.x / Box.HalfExtents.x, kLocal.y / Box.HalfExtents.y, kLocal.z / Box.HalfExtents.z);
}
}   // namespace ns_CombatCluster_GetPosition
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141025450  game/ai/combat/CombatGroup.cpp:208
// CombatCluster_GetShapeID: reads a global word.
// src: reasoned â€” movzx of a DAT_-bound global.
extern "C" unsigned short usCombatClusterShapeIDConst;
unsigned short CombatCluster_GetShapeID(void* self) { return usCombatClusterShapeIDConst; }

// @f4 0x141025580  game/ai/combat/CombatGroup.cpp:636
namespace ns_CombatCluster_LoadGame {
class CombatClusterLoadBuffer;
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(CombatClusterLoadBuffer* buffer);                                                 // reads a packed count
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(CombatClusterLoadBuffer* buffer, uint32_t* formID);                                   // reads a form ID
void CombatMathUtilities_Load_Shape(CombatClusterLoadBuffer* buffer, void* value);                                        // reads an area's shape
void BGSLoadGameBuffer_LoadDataEndian(CombatClusterLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);    // reads raw bytes

// src: the array layout used by BSTArray_SetSize_Actor (data, capacity, size)
struct BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
    uint32_t* pBuffer;       // 00
    uint32_t iAllocSize;    // 08
    uint32_t pad0C;       // 0C
    uint32_t iSize;        // 10
};
bool BSTArray_SetSize_Actor(BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* array, uint32_t count);  // sets the array's size

// src: RTTI (.?AVCombatCluster@@); fields from this function
struct CombatCluster {
    uint8_t unk00[0x10];
    BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 MemberArray;   // 10
    uint8_t unk28[0x8];
    uint8_t unk30[0x60];              // 30 (an area shape)
    uint32_t fHeading;                   // 90
};

void CombatObjectT_LoadGame_CombatObject(CombatCluster* cluster, CombatClusterLoadBuffer* buffer);  // the base class's load

// src: RTTI (slot 4 of CombatCluster's vtable); the function's name is not known. Loads the base, the form ID array
// at +0x10 (count, then one form ID per element), the area shape at +0x30 and the 4-byte field at +0x90.
void CombatCluster_LoadGame(CombatCluster* cluster, CombatClusterLoadBuffer* apLoadGameBuffer)
{
    CombatObjectT_LoadGame_CombatObject(cluster, apLoadGameBuffer);
    uint32_t saveGameArrayCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_Actor(&cluster->MemberArray, saveGameArrayCount);
    for (uint32_t i = 0; i < saveGameArrayCount; ++i) {
        BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &cluster->MemberArray.pBuffer[i]);
    }
    CombatMathUtilities_Load_Shape(apLoadGameBuffer, cluster->unk30);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &cluster->fHeading, 4, 4);
}
}   // namespace ns_CombatCluster_LoadGame

// @f4 0x141025620  game/ai/combat/CombatGroup.cpp:616
namespace ns_CombatCluster_GetObjectType {
extern uint32_t CombatCluster_GetClassType_local_static_guard;
extern uint32_t CombatCluster_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCluster_GetObjectType()
{
    if ((CombatCluster_GetClassType_local_static_guard & 1) == 0) {
        CombatCluster_GetClassType_local_static_guard |= 1;
        CombatCluster_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCluster");
    }
    return CombatCluster_GetClassType_uiclassType;
}
}   // namespace ns_CombatCluster_GetObjectType

// @f4 0x141025660  game/ai/combat/CombatGroup.cpp:649
namespace ns_CombatGroup_ctor {
struct Heap;
extern Heap MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(Heap *, int *);
extern void *MemoryManager_Allocate(Heap *, size_t, unsigned, bool);
static inline void *allocate(size_t size) {
  if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer,size,0,false);
}
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct GroupArray {
  BSTArrayHeapAllocator storage; BSTArrayBase length;
  GroupArray() { BSTArrayHeapAllocator_ctor(&storage); BSTArrayBase_ctor(&length); }
};
struct CombatGroup;
extern long NiRefObject_ms_uiObjects;
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long references;
  NiRefObject() : references(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};
struct CombatGroupDetectionListener : NiRefObject {
  virtual ~CombatGroupDetectionListener();
  CombatGroup *pCombatGroup;
  CombatGroupDetectionListener(CombatGroup *owner) : pCombatGroup(owner) {}
};
extern CombatBlackboard *CombatBlackboard_ctor(CombatBlackboard *);

struct NiPoint3 { float x,y,z; NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {} };
extern NiPoint3 NiPoint3_ZERO;
extern float fCombatGroupUpdateInitialTime_uValue_str, AITimer_fTimer;
struct AITimer {
  float fStartTime, fTargetTime;
  AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}
  void start(float interval) { fStartTime = AITimer_fTimer; fTargetTime = interval; }
};
class TESForm;
struct BGSWorldLocation {
  NiPoint3 point;
  TESForm* world;
  BGSWorldLocation() : point(NiPoint3_ZERO), world(0) {}
};
struct BSReadWriteLock;
extern BSReadWriteLock BSReadWriteLock_ctor();
struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() {}
};
struct CombatGroup {
  unsigned uiGroupID, uiGroupNum;
  GroupArray TargetArray, MemberArray;
  CombatGroupDetectionListener *spDetectionListener;
  GroupArray ClusterArray;
  AITimer CombatStrengthTimer, UpdateTimer, CombatMusicUpdateTimer, StealthPointUpdateTimer;
  CombatBlackboard *pCombatBlackboard;
  float fMemberTotalHealth, fMemberWeightedDPS, fMemberCombatStrength, fTargetTotalHealth, fTargetWeightedDPS, fTargetCombatStrength;
  unsigned uiSearchCount;
  struct SearchState {
    void *gridMap;
  AITimer searchUpdate, areaUpdate;
  float searchTimestamp;
  unsigned targetHandle;
    SearchState() : searchTimestamp(-FLT_MAX) { gridMap = 0; targetHandle = 0; }
  } search;
  BGSWorldLocation SearchCenter;
  float fSearchRadius;
  GroupArray SearchLocations, SearchTeleportDoors;
  unsigned uiInitializedMemberCount, uiFleeingMemberCount, uiNonFleeingMemberCount;
  unsigned char cCombatMusicState;
  BSReadWriteLock Lock;
  CombatGroup(unsigned groupID);
};
// src: detection-listener RTTI, combat timer and group layouts.
CombatGroup::CombatGroup(unsigned groupID) : uiGroupID(groupID), uiGroupNum(0), spDetectionListener(0),
  fMemberTotalHealth(-1.f), fMemberWeightedDPS(-1.f), fMemberCombatStrength(-1.f), fTargetTotalHealth(-1.f),
  fTargetWeightedDPS(-1.f), fTargetCombatStrength(-1.f), uiSearchCount(0),
   fSearchRadius(0.f), uiInitializedMemberCount(0), uiFleeingMemberCount(0), uiNonFleeingMemberCount(0), cCombatMusicState(0xff), Lock(BSReadWriteLock_ctor()) {
  UpdateTimer.start(fCombatGroupUpdateInitialTime_uValue_str);
  CombatStrengthTimer.fTargetTime = -1.f;
  CombatBlackboard *board = static_cast<CombatBlackboard *>(allocate(sizeof(CombatBlackboard)));
  pCombatBlackboard = board ? CombatBlackboard_ctor(board) : 0;
  void *storage = allocate(sizeof(CombatGroupDetectionListener));
  CombatGroupDetectionListener *next = storage ? new (storage) CombatGroupDetectionListener(this) : 0;
  CombatGroupDetectionListener *old = spDetectionListener;
  if (old != next) {
    if (next) _InterlockedIncrement(&next->references);
    spDetectionListener = next;
    if (old) { unsigned remaining = _InterlockedDecrement(&old->references); if (!remaining) old->DeleteThis(); }
  }
}
}   // namespace ns_CombatGroup_ctor

// @f4 0x141025d50  game/ai/combat/CombatGroup.cpp:746
namespace ns_CombatGroup_AddTarget {
extern "C" unsigned tls_index;            // _tls_index // src: PDB 1.10.155
extern "C" __declspec(thread) int etMemContextS; // thread-local marker // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_CombatManager;        // CombatManager::QInstancePtr // src: PDB 1.10.155


// BSReadWriteLock::LockForWrite // src: PDB 1.10.155
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// BSReadWriteLock::UnlockWrite // src: PDB 1.10.155
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);

// BSAutoLock<BSReadWriteLock,BSAutoLockWriteLockPolicy> // src: PDB 1.10.155
struct BSAutoWriteLock
{
    BSReadWriteLock* pLock;
    BSAutoWriteLock(BSReadWriteLock& lock) : pLock(&lock)
    {
        BSReadWriteLock_LockForWrite(pLock);
    }
    ~BSAutoWriteLock()
    {
        if (pLock)
            BSReadWriteLock_UnlockWrite(pLock);
    }
};


struct CombatTarget                           // src: PDB 1.10.155
{
    char pad[0xd0];
};

struct CombatTargetArray                      // BSTArray<CombatTarget,BSTArrayHeapAllocator> // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatGroup                            // src: PDB 1.10.155
{
    unsigned int uiGroupID;                   // 0x00
    unsigned int uiGroupNum;                  // 0x04
    CombatTargetArray TargetArray;            // 0x08
    char pad20[0x38];                         // 0x20
    AITimer CombatStrengthTimer;              // 0x58
    char pad60[0xc0];                         // 0x60
    BSReadWriteLock Lock;                     // 0x120
    bool AddTarget(Actor* apActor);
};

// Saves the thread-local marker on entry; restores on exit.
struct Marker
{
    int saved;
    Marker() : saved(etMemContextS) { etMemContextS = 113; }
    ~Marker() { etMemContextS = saved; }
};

// CombatTarget::CombatTarget // src: PDB 1.10.155
extern "C" CombatTarget* CombatTarget_ctor_Actor(CombatTarget* target, Actor* apActor);

// CombatGroup::IsTarget // src: PDB 1.10.155
extern "C" bool CombatGroup_IsTarget(CombatGroup* group, Actor* apActor);

// CombatGroup::CheckSplitGroupForTarget // src: PDB 1.10.155
extern "C" bool CombatGroup_CheckSplitGroupForTarget(CombatGroup* group, Actor* apActor);

// CombatGroup::IsMember // src: PDB 1.10.155
extern "C" bool CombatGroup_IsMember(CombatGroup* group, Actor* apActor);

// CombatGroup::AddDetectionListenerForTarget // src: PDB 1.10.155
extern "C" void CombatGroup_AddDetectionListenerForTarget(CombatGroup* group, Actor* apActor);

// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add // src: PDB 1.10.155
extern "C" void BSTArray_CombatTarget_BSTArrayHeapAllocator_Add(CombatTargetArray* array, CombatTarget* target);

// CombatManager::NotifyCombatGroupAddedTarget // src: PDB 1.10.155
extern "C" void CombatManager_NotifyCombatGroupAddedTarget(unsigned __int64 manager, CombatGroup* group, Actor* apActor);

// CombatGroup::AddTarget // src: PDB 1.10.155
bool CombatGroup::AddTarget(Actor* apActor)
{
    Marker marker;

    if (!apActor)
        return false;

    if (CombatGroup_IsTarget(this, apActor))
        return true;

    if (!CombatGroup_CheckSplitGroupForTarget(this, apActor))
        return false;

    if (CombatGroup_IsMember(this, apActor))
        return false;

    BSAutoWriteLock lock(Lock);
    CombatTarget target;
    BSTArray_CombatTarget_BSTArrayHeapAllocator_Add(&TargetArray, CombatTarget_ctor_Actor(&target, apActor));
    CombatManager_NotifyCombatGroupAddedTarget(BSTSingletonSDMBase_pinstanceS_CombatManager, this, apActor);
    CombatGroup_AddDetectionListenerForTarget(this, apActor);
    CombatStrengthTimer.fTargetTime = -1.0f;
    return true;
}
}   // namespace ns_CombatGroup_AddTarget

// @f4 0x141025f10  game/ai/combat/CombatGroup.cpp:801
namespace ns_CombatGroup_RemoveTarget_Actor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

class Actor {
public:
    uint8_t pad[0x28];
    uint32_t m_uiRefCount;
};


template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    BSUntypedPointerHandle() : handle(0) {}
};

template <class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
    BSPointerHandle() {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* obj);
};

struct CombatTarget {
    uint32_t targetHandle;
    uint8_t pad[0xcc];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) {
        return static_cast<T*>(data)[index];
    }
};

class CombatGroup {
private:
    void RemoveTarget(unsigned int index);

public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;

    // src: PC_PDB_2019 0x141025f10
    void RemoveTarget(Actor* apActor);
};

void CombatGroup::RemoveTarget(Actor* apActor) {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    if (apActor && (apActor->m_uiRefCount & 0x3FF) == 0) {
        hActor.handle.handle = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hactor =
            BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
        hActor = hactor;
    }

    uint32_t count = TargetArray.size;
    for (uint32_t i = 0; i < count; ++i) {
        if (TargetArray[i].targetHandle == hActor.handle.handle) {
            RemoveTarget(i);
            return;
        }
    }
}
}   // namespace ns_CombatGroup_RemoveTarget_Actor

// @f4 0x141026010  game/ai/combat/CombatGroup.cpp:839
namespace ns_CombatGroup_IsTarget_BSPointerHandle {

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<Actor> ActorHandle;

class CombatActor {
public:
    ActorHandle actorHandle;
    float damagePerSecond;
    float combatStrength;
    int flags;
};


class CombatTarget : public CombatActor {
    DetectionLevels detectionLevels;
    float stealthPoints;
    BGSWorldLocation lastKnownLocation;
    BGSWorldLocation lastDetectedLocation;
    BGSWorldLocation lastSeenLocation;
    BGSWorldLocation lastVisibleLocation;
    BGSWorldLocation lastAttackLocation;
    BGSWorldLocation lastDetectedEventLocation;
    AITimeStamp lastVisibleTime;
    AITimeStamp lastDetectedTime;
    AITimeStamp lastKnownTime;
    AITimeStamp lastAttackTime;
    AITimeStamp lastDetectedEventTime;
    AITimeStamp lastSuspectedTime;
    AITimeStamp lastLostTime;
    ActorHandle detectingActor;
    uint16_t attackerCount;
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }

    const T* GetAt(uint32_t index) const
    {
        return index < size ? &(*this)[index] : 0;
    }
};

class CombatGroup {
public:
    bool IsTarget(ActorHandle actor) const;

private:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
    char remainingDataBeforeLock[0x120 - 0x38];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141026010
bool CombatGroup::IsTarget(ActorHandle ahActor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    const uint32_t count = TargetArray.size;
    const ActorHandle actorHandle(ahActor);
    uint32_t index = -1;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (TargetArray[i].actorHandle == actorHandle)
            index = i;
    }
    return TargetArray.GetAt(index) != 0;
}
}   // namespace ns_CombatGroup_IsTarget_BSPointerHandle

// @f4 0x1410264d0  game/ai/combat/CombatGroup.cpp:983
extern "C" void BSTArray_CopyTo_CombatTarget(void* rcx, void* rdx);

void CombatGroup_CopyTargets(void* rcx, void* apGroup) {
    BSTArray_CopyTo_CombatTarget((uint8_t*)apGroup + 8, (uint8_t*)rcx + 8);
}

// @f4 0x1410264f0  game/ai/combat/CombatGroup.cpp:990
namespace ns_CombatGroup_FillTargetArray {
extern "C" void BSTArray_SetSize_Actor(void* self, uint32_t count);

struct CombatGroup {
    uint8_t unk00[0x8];
    uint8_t* TargetArray_pBuffer;
    uint8_t unk10[0x8];
    uint32_t TargetArray_iSize;
};

struct BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
    uint32_t* pBuffer;
};

extern "C" void CombatGroup_FillTargetArray(const CombatGroup* self, BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* apActorArray)
{
    BSTArray_SetSize_Actor(apActorArray, self->TargetArray_iSize);
    uint32_t i = 0;
    if (self->TargetArray_iSize > 0) {
        do {
            uint8_t* data = self->TargetArray_pBuffer;
            uint32_t* out = apActorArray->pBuffer;
            uint32_t value = *reinterpret_cast<uint32_t*>(data + static_cast<uint64_t>(i) * 0xD0);
            out[i] = value;
            ++i;
        } while (i < self->TargetArray_iSize);
    }
}
}   // namespace ns_CombatGroup_FillTargetArray

// @f4 0x1410266b0  game/ai/combat/CombatGroup.cpp:1032
namespace ns_CombatGroup_CopyMember {
struct CombatMember;
struct Actor;

extern "C" {
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* handle, void* smartPointerObject);
char CombatGroup_AddMember(void* group, Actor* actor);
CombatMember* CombatGroup_GetCombatMemberForActor(void* group, Actor* actor);
void CombatMember_MergeData(CombatMember* destination, const CombatMember* source);
}

// Handle-reference sub-object of an Actor: the game's BSHandleRefObject sits at
// offset 0x20 of Actor, with its vtable first and the intrusive count after it.
struct HandleRefObject
{
    void** vtable;
    volatile long m_uiRefCount;
};

struct Actor
{
    void** vtable;
    char pad[0x18];
    HandleRefObject handleRef;
};

// src: PDB 1.10.155 - CombatHandlePtr<Actor> wraps a smart pointer to the actor.
struct CombatHandlePtr
{
    Actor* m_pObject;
    __int64 reserved;
};

struct CombatMember
{
    int hActor; // src: PDB 1.10.155
};

struct CombatGroup
{
    bool CopyMember(const CombatMember& arCombatMember); // src: PC_PDB_2019 0x1410266b0
};

bool CombatGroup::CopyMember(const CombatMember& arCombatMember)
{
    bool copied = false;
    int handleBits = arCombatMember.hActor;
    CombatHandlePtr spmember; // src: PDB 1.10.155
    spmember.m_pObject = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handleBits, &spmember);
    Actor* actor = spmember.m_pObject;
    if (actor != nullptr)
    {
        if (CombatGroup_AddMember(this, actor) != 0)
        {
            ((void (*)(Actor*, void*))actor->vtable[0x798 / 8])(actor, this);
            CombatMember* pnewCombatMember = CombatGroup_GetCombatMemberForActor(this, actor);
            if (pnewCombatMember != nullptr)
                CombatMember_MergeData(pnewCombatMember, &arCombatMember);
            copied = true;
        }
        HandleRefObject* handleRef = &actor->handleRef;
        unsigned int newRefCount = (unsigned int)_InterlockedDecrement(&handleRef->m_uiRefCount);
        if ((newRefCount & 0x3FF) == 0)
            ((void (*)(HandleRefObject*))handleRef->vtable[1])(handleRef);
    }
    return copied;
}
}   // namespace ns_CombatGroup_CopyMember

// @f4 0x141026770  game/ai/combat/CombatGroup.cpp:1056
namespace ns_CombatGroup_RemoveMember_Actor {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : iBits(other.iBits) {}
    uint32_t iBits;
};


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* ap) throw();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class CombatMember
{
public:
    ActorHandle hActor;
    char pad[0x14];
};

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;

class CombatGroup
{
public:
    void RemoveMember(Actor* apActor);

    char pad0[0x20];
    CombatMember* memberData;       // 0x20
    uint32_t memberCap;
    uint32_t pad1;
    uint32_t memberSize;            // 0x30
private:
    void RemoveMember(unsigned int idx);
};

// src: PC_PDB_2019 0x141026770
void CombatGroup::RemoveMember(Actor* apActor)
{
    ActorHandle hactor;
    if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
    {
        hactor = BSUntypedPointerHandle_21_5_hNull;
    }
    else
    {
        ActorHandle tmp = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
        hactor = tmp;
    }
    for (unsigned int i = 0; i < memberSize; ++i)
    {
        if (memberData[i].hActor.iBits == hactor.iBits)
        {
            RemoveMember(i);
            return;
        }
    }
}
}   // namespace ns_CombatGroup_RemoveMember_Actor

// @f4 0x141026840  game/ai/combat/CombatGroup.cpp:1118
namespace ns_CombatGroup_IsMember_BSPointerHandle {

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
    bool operator==(const BSPointerHandle& other) const { return this->value == other.value; }
};

typedef BSPointerHandle<Actor> ActorHandle;

class CombatActor {
public:
    ActorHandle actorHandle;
    float damagePerSecond;
    float combatStrength;
    int flags;
};

class CombatCluster;

class CombatMember : public CombatActor {
    NiPointer<CombatCluster> cluster;
};


template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }

    const T* GetAt(uint32_t index) const
    {
        return index < size ? &(*this)[index] : 0;
    }
};

class CombatGroup {
public:
    bool IsMember(ActorHandle actor) const;

private:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget> TargetArray;
    BSTArray<CombatMember> MemberArray;
    char remainingDataBeforeLock[0x120 - 0x38];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141026840
bool CombatGroup::IsMember(ActorHandle ahActor) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(Lock);
    const uint32_t count = MemberArray.size;
    const ActorHandle actorHandle(ahActor);
    uint32_t index = -1;
    for (uint32_t i = 0; i < count && index == static_cast<uint32_t>(-1); ++i) {
        if (MemberArray[i].actorHandle == actorHandle)
            index = i;
    }
    return MemberArray.GetAt(index) != 0;
}
}   // namespace ns_CombatGroup_IsMember_BSPointerHandle

// @f4 0x141026a00  game/ai/combat/CombatGroup.cpp:1146
namespace ns_CombatGroup_FillMemberArray {
// One 0x18-byte source entry; the value copied out sits at +0.
// src: reasoned name
struct CombatMember {
    uint32_t hActor;      // +0x00
    uint8_t m_pad04[0x14];
};

// The object owning the entry array.  src: reasoned name
struct CombatGroup {
    uint8_t m_pad00[0x20];
    CombatMember* MemberArray_pBuffer;  // +0x20
    uint8_t m_pad28[8];
    uint32_t MemberArray_iSize;         // +0x30
};

// The destination array; the data pointer sits at +0.  src: reasoned name
struct BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5 {
    uint32_t* pBuffer;  // +0x00
};

// Resizes the destination array to the requested element count.
// src: reasoned name
extern "C" void BSTArray_SetSize_Actor(BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* array, uint32_t count);

// Copies the value of every entry into the destination array.
// src: reasoned name
void CopyValues(CombatGroup* self, BSTArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* apActorArray)
{
    BSTArray_SetSize_Actor(apActorArray, self->MemberArray_iSize);

    for (uint32_t i = 0; i < self->MemberArray_iSize; ++i)
        apActorArray->pBuffer[i] = self->MemberArray_pBuffer[i].hActor;
}
}   // namespace ns_CombatGroup_FillMemberArray

// @f4 0x141026bf0  game/ai/combat/CombatGroup.cpp:1171
namespace ns_CombatGroup_RemoveAllMembers {
struct CombatGroup;
struct Object2;
struct NiRefObject;
struct Object4;
struct Object5;
struct CombatCluster;

struct CombatGroup
{
    uint8_t pad0[0x20];
    Object4* MemberArray_pBuffer; // +0x20
    char pad28[0x8];
    int MemberArray_iSize; // +0x30
    void RemoveAllMembers();
};

struct Object2
{
    bool pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct Object4
{
    int8_t pad0[0x10];
    void* spCluster; // +0x10
};

struct Object5
{
    CombatCluster* m0; // +0x0
};

struct CombatCluster
{
    virtual void vf0() throw();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct CombatHandlePtr_Actor
{
    void* spObject; // +0x0
    void* __restrict pObject; // +0x8
};


extern void* __restrict BSTSingletonSDMBase_pinstanceS_CombatManager;
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
void* CombatManager_NotifyCombatGroupRemovedMember(void*, CombatGroup*, void*);

void CombatGroup::RemoveAllMembers()
{
    CombatHandlePtr_Actor spmember;
    unsigned int tmp2;
    if (0 != MemberArray_iSize)
    {
        uint32_t value;
        value = MemberArray_iSize;
        unsigned __int64 cur = (unsigned int)value;
        __int64 cur2 = 0;
        void* value11;
        do
        {
            (&spmember.spObject)[0] = 0;
            void* __restrict value4;
            value4 = MemberArray_pBuffer;
            auto t1 = (uint8_t*)value4;
            tmp2 = (*(uint32_t*)(cur2 + t1));
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&tmp2, &spmember);
            value11 = spmember.spObject;
            spmember.pObject = spmember.spObject;
            if (0 != spmember.spObject)
            {
                Object2* __restrict value6 = (Object2*)spmember.spObject;
                NiRefObject* sub;
                CombatManager_NotifyCombatGroupRemovedMember(BSTSingletonSDMBase_pinstanceS_CombatManager, this, ((spmember.spObject)));
                sub = (NiRefObject*)&value6->m20;
                if ((((_InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1)) - 0x1) & 0x3ff) == 0)
                {
                    sub->DeleteThis();
                    value11 = value6;
                }
            }
            cur2 = cur2 + 0x18;
            cur = cur - 1;
        } while (0 != (cur));
    }
    Object5* value19 = (Object5*)MemberArray_pBuffer;
    if (MemberArray_pBuffer)
    {
        Object5* value18 = (Object5*)MemberArray_pBuffer;
        if (MemberArray_iSize)
        {
            Object5* cur3;
            cur3 = (Object5*)(&MemberArray_pBuffer->spCluster);
            unsigned __int64 cur4 = (uint32_t)((&MemberArray_iSize)[0]);
            do
            {
                if ((&cur3->m0)[0] != 0)
                {
                    CombatCluster* value16 = cur3->m0;
                    long count0 = _InterlockedDecrement((long*)&cur3->m0->m_uiRefCount);
                    if (count0 == 0)
                    {
                        value16->DeleteThis();
                    }
                }
                cur3 = (Object5*)(((uint8_t*)cur3) + 0x18u);
                cur4 = cur4 - 1;
            } while ((cur4) != 0);
            value18 = cur3;
        }
        MemberArray_iSize = 0;
        value19 = value18;
    }
}
}   // namespace ns_CombatGroup_RemoveAllMembers

// @f4 0x141026ce0  game/ai/combat/CombatGroup.cpp:1187
namespace ns_CombatGroup_IsEmpty {
struct CombatGroup {
    void* f00; void* TargetArray_pBuffer; void* f10; void* f18; void* MemberArray_pBuffer;
    void* f28;
    unsigned int MemberArray_iSize;
    bool IsEmpty();
};

// src: reasoned — true when the dword field at 0x30 is zero
bool CombatGroup::IsEmpty()
{
    return !MemberArray_iSize;
}
}   // namespace ns_CombatGroup_IsEmpty

// @f4 0x141026cf0  game/ai/combat/CombatGroup.cpp:1194
int CombatGroup_ForEachMemberT_lambda_509375cc(void *object, void *value, int mode);

bool CombatGroup_IsLoaded(void *object) {
  void *value;
  return CombatGroup_ForEachMemberT_lambda_509375cc(object, &value, 0) == BSContainer::Stop;
}

// @f4 0x141026d20  game/ai/combat/CombatGroup.cpp:1276
namespace ns_CombatGroup_IncrementAttackerCount {
struct CombatTarget { char pad00[0xc8]; unsigned short usAttackerCount; };   // the members used here

class Actor;
class CombatGroup;
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(void* self, void* arg);

extern "C" void CombatGroup_IncrementAttackerCount(CombatGroup* self, Actor* arg)
{
    if (arg == nullptr) {
        return;
    }
    void* out;
    void* result = Actor_GetActorHandle(arg, &out);
    CombatTarget* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(self, result);
    if (pcombatTarget != nullptr) {
        ++pcombatTarget->usAttackerCount;
    }
}
}   // namespace ns_CombatGroup_IncrementAttackerCount

// @f4 0x141026d70  game/ai/combat/CombatGroup.cpp:1285
namespace ns_CombatGroup_DecrementAttackerCount {
struct CombatTarget { char pad00[0xc8]; unsigned short usAttackerCount; };   // the members used here

class Actor;
class CombatGroup;
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(void* self, void* arg);

extern "C" void CombatGroup_DecrementAttackerCount(CombatGroup* self, Actor* arg)
{
    if (arg == nullptr) {
        return;
    }
    void* out;
    void* p = Actor_GetActorHandle(arg, &out);
    CombatTarget* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(self, p);
    if (pcombatTarget != nullptr) {
        pcombatTarget->usAttackerCount += 0xFFFF;
    }
}
}   // namespace ns_CombatGroup_DecrementAttackerCount

// @f4 0x1410271a0  game/ai/combat/CombatGroup.cpp:1296
namespace ns_CombatGroup_CanMergeGroups {
// A weak reference to an Actor, resolved through the handle manager. // src: PDB 1.10.155
struct BSPointerHandle_Actor
{
    unsigned int iBits;
};

// The smart pointer filled in by the handle manager. // src: PDB 1.10.155
struct CombatHandlePtr_Actor
{
    void* m_pObject;
    void* pObject;
};

// BSHandleRefObject subobject of Actor. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

// Actor with its handle reference-count object. // src: PDB 1.10.155
struct Actor
{
    char pad[0x20];
    BSHandleRefObject handleRefObject; // +0x20
};

// CombatTarget: only the leading handle is used here. // src: PDB 1.10.155
struct CombatTarget
{
    unsigned int handle;
    char pad[0xcc];
};

struct CombatTargetArray // BSTArray<CombatTarget,BSTArrayHeapAllocator> // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatGroup // src: PDB 1.10.155
{
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    CombatTargetArray TargetArray;
};

extern "C" {
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer // src: PDB 1.10.155
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle_Actor* handle, CombatHandlePtr_Actor* outPointer);

// CombatGroup::CanAddTarget // src: PDB 1.10.155
bool CombatGroup_CanAddTarget(CombatGroup* group, Actor* actor);
}

// CombatGroup::CanMergeGroups // src: PDB 1.10.155
bool CombatGroup_CanMergeGroups(CombatGroup* apCombatGroup1, CombatGroup* group2)
{
    bool canMerge = true;
    unsigned int i = 0;

    if (group2->TargetArray.base.size > 0)
    {
        do
        {
            if (!canMerge)
                break;
            CombatTarget* target = (CombatTarget*)group2->TargetArray.allocator.data + i;
            BSPointerHandle_Actor handle;
            handle.iBits = target->handle;
            CombatHandlePtr_Actor sptarget;
            sptarget.m_pObject = nullptr;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sptarget);
            Actor* actor = (Actor*)sptarget.m_pObject;
            sptarget.pObject = actor;
            if (actor != nullptr)
            {
                if (!CombatGroup_CanAddTarget(apCombatGroup1, actor))
                    canMerge = false;
                BSHandleRefObject* refObject = &actor->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
        } while (++i < group2->TargetArray.base.size);
        if (!canMerge)
            return canMerge;
    }

    i = 0;
    if (apCombatGroup1->TargetArray.base.size > 0)
    {
        do
        {
            if (!canMerge)
                break;
            CombatTarget* target = (CombatTarget*)apCombatGroup1->TargetArray.allocator.data + i;
            BSPointerHandle_Actor handle;
            handle.iBits = target->handle;
            CombatHandlePtr_Actor sptarget;
            sptarget.m_pObject = nullptr;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sptarget);
            Actor* actor = (Actor*)sptarget.m_pObject;
            sptarget.pObject = actor;
            if (actor != nullptr)
            {
                if (!CombatGroup_CanAddTarget(group2, actor))
                    canMerge = false;
                BSHandleRefObject* refObject = &actor->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3ff) == 0)
                    refObject->DeleteThis();
            }
        } while (++i < apCombatGroup1->TargetArray.base.size);
    }
    return canMerge;
}
}   // namespace ns_CombatGroup_CanMergeGroups

// @f4 0x1410283a0  game/ai/combat/CombatGroup.cpp:2059
namespace ns_CombatGroup_GetTargetLost {
class Actor;
class CombatGroup;
extern "C" void* Actor_GetActorHandle(void* self, void* out);
extern "C" void* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* self, void* key);

extern "C" bool CombatGroup_GetTargetLost(void* self, Actor* arg)
{
    bool result = true;
    if (arg != nullptr) {
        void* key;
        void* entry = Actor_GetActorHandle(arg, &key);
        void* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(self, entry);
        if (pcombatTarget != nullptr) {
            result = ((*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(pcombatTarget) + 0xC) >> 0x11) & 1) != 0;
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_GetTargetLost

// @f4 0x1410283f0  game/ai/combat/CombatGroup.cpp:2068
namespace ns_CombatGroup_GetTargetKnown {
class Actor;
struct Entry
{
    uint8_t unk00[0xe];
    uint8_t enabled : 1; // 0x0e bit 0
    uint8_t unk0E_1 : 7;

    bool IsEnabled() const { return enabled ? true : false; }
};

struct Key
{
    void* value;
};

struct CombatGroup;
void*            Actor_GetActorHandle(void* source, Key* key);
Entry* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(CombatGroup* object, void* key);

struct CombatGroup
{
    bool CombatGroup_GetTargetKnown(Actor* source);
};

bool CombatGroup::CombatGroup_GetTargetKnown(Actor* source)
{
    if (source)
    {
        Key key;
        Entry* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, Actor_GetActorHandle(source, &key));
        if (pcombatTarget)
        {
            return pcombatTarget->IsEnabled();
        }
    }
    return false;
}
}   // namespace ns_CombatGroup_GetTargetKnown

// @f4 0x141028440  game/ai/combat/CombatGroup.cpp:2077
namespace ns_CombatGroup_GetTargetSuspected {
class Actor;
// BSReadWriteLock (write side used here).
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

// Holds the write lock for its scope.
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

struct CombatTarget
{
    char pad00[0xc];
    uint32_t Flags;                   // 0xc
};

struct Key;

Key* Actor_GetActorHandle(void* source, void* scratch) throw();

class CombatGroup
{
public:
    bool CombatGroup_GetTargetSuspected(Actor* source);
    CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(Key* key) throw();

    char pad00[0x120];
    BSReadWriteLock Lock;   // 0x120
};

// Looks the source up under the write lock; returns bit 20 of the entry's flags.
bool CombatGroup::CombatGroup_GetTargetSuspected(Actor* apTarget)
{
    BSAutoWriteLock guard(&Lock);
    bool result;
    if (apTarget)
    {
        void* scratch;
        CombatTarget* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(Actor_GetActorHandle(apTarget, &scratch));
        if (pcombatTarget)
            result = (pcombatTarget->Flags >> 20) & 1;
        else
            result = false;
    }
    else
        result = false;
    return result;
}
}   // namespace ns_CombatGroup_GetTargetSuspected

// @f4 0x1410284c0  game/ai/combat/CombatGroup.cpp:2088
namespace ns_CombatGroup_GetTargetConfirmed {
// The looked-up object; the tested bit is at +0xc.  src: reasoned name
struct CombatTarget {
    char pad00[0x0c];   // +0x00
    uint32_t Flags;   // +0x0c
};

// Reads the id stored in the argument object.  src: reasoned name
extern "C" uint32_t* Actor_GetActorHandle(void* object, uint32_t* id);

// Resolves an id through the owner.  src: reasoned name
extern "C" CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* self, uint32_t* id);

// Reports whether the resolved object has the tested flag.  src: reasoned name
bool HasTestFlag(void* self, void* object)
{
    bool found = false;

    if (object != NULL) {
        uint32_t id;
        uint32_t* resolved = Actor_GetActorHandle(object, &id);
        CombatTarget* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(self, resolved);
        if (pcombatTarget != NULL)
            found = ((pcombatTarget->Flags >> 0x15) & 1) != 0;
    }

    return found;
}
}   // namespace ns_CombatGroup_GetTargetConfirmed

// @f4 0x141028510  game/ai/combat/CombatGroup.cpp:2097
namespace ns_CombatGroup_GetTargetLastKnownTime {
extern float AITimer_fTimer;

struct SourceObject;
struct TrackedKey;

// Tracking record; flag bit 0 at 0x0e marks it as finished.
struct CombatTarget
{
    uint8_t pad00[0xe];
    uint8_t flags;      // 0x0e
    uint8_t pad0f[0xa1];
    float fLastKnownTimeStamp;    // 0xb0
};

TrackedKey* Actor_GetActorHandle(SourceObject* source, uint32_t* keyOut);

struct CombatGroup
{
    float CombatGroup_GetTargetLastKnownTime(SourceObject* source);
};

CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(CombatGroup* tracker, TrackedKey* key);

// Time since the source started being tracked: 0 when finished, the largest float when not tracked.
float CombatGroup::CombatGroup_GetTargetLastKnownTime(SourceObject* source)
{
    if (source)
    {
        uint32_t key;
        CombatTarget* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, Actor_GetActorHandle(source, &key));
        if (pcombatTarget)
        {
            if (pcombatTarget->flags & 1)
                return 0.0f;
            return AITimer_fTimer - pcombatTarget->fLastKnownTimeStamp;
        }
    }
    return FLT_MAX;
}
}   // namespace ns_CombatGroup_GetTargetLastKnownTime

// @f4 0x141028580  game/ai/combat/CombatGroup.cpp:2106
namespace ns_CombatGroup_GetTargetLastAttackTime {
template <int32_t A, int32_t B>
class BSUntypedPointerHandle  // src: symbol registry
{
public:
	uint32_t handle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle  // src: symbol registry
{
public:
	BSPointerHandle() {}
	BSPointerHandle(const BSPointerHandle& a_rhs) : value(a_rhs.value) {}

	Handle value;
};

class Actor  // src: RTTI
{
public:
	BSPointerHandle<Actor> GetActorHandle();
};

struct AITimeStamp
{
	float fTimeStamp;  // 00
};

class CombatTarget  // src: RTTI
{
public:
	uint8_t     unk00[0xB4];
	AITimeStamp fLastAttackTimeStamp;  // B4
};

extern const float AITimer_fTimer;  // current AI time

class CombatGroup  // src: RTTI
{
public:
	const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> a_handle) const;
	float GetTargetLastAttackTime(Actor* a_actor);
};

float CombatGroup::GetTargetLastAttackTime(Actor* a_actor)
{
	if (a_actor) {
		const CombatTarget* pcombatTarget = GetCombatTargetForActor(a_actor->GetActorHandle());
		if (pcombatTarget) {
			AITimeStamp lastSeen = pcombatTarget->fLastAttackTimeStamp;
			return AITimer_fTimer - lastSeen.fTimeStamp;
		}
	}
	return FLT_MAX;
}
}   // namespace ns_CombatGroup_GetTargetLastAttackTime

// @f4 0x1410285e0  game/ai/combat/CombatGroup.cpp:2115
namespace ns_CombatGroup_GetTargetLastSuspectedTime {


// src: PDB 1.10.155
struct CombatFlags
{
    unsigned short flagsLow;
    unsigned char flagsHigh;
    unsigned char flagsUpper;
};


// src: PDB 1.10.155
struct CombatActor
{
    unsigned int hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlags Flags;
};

// src: PDB 1.10.155
struct CombatTarget : CombatActor
{
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    unsigned int hDetectingMember;
    unsigned short usAttackerCount;
};

struct CombatGroup
{
    float GetTargetLastSuspectedTime(Actor* apTarget) const;
};

extern const float real_7f7fffff;
extern float AITimer_fTimer;

extern "C" unsigned __int64 Actor_GetActorHandle(Actor* apTarget, unsigned __int64* pHandle);
extern "C" const CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(const CombatGroup* pCombatGroup, unsigned __int64 actorHandle);

// src: PC_PDB_2019 0x1410285e0
float CombatGroup::GetTargetLastSuspectedTime(Actor* apTarget) const
{
    unsigned __int64 ActorHandle;
    const CombatTarget* CombatTargetForActor;
    float v6;
    unsigned __int64 v7;
    const CombatTarget* v8;
    float result;
    Actor* apTargeta;
    unsigned __int64 v11;

    if (apTarget != nullptr
        && (ActorHandle = Actor_GetActorHandle(apTarget, &v11),
            (CombatTargetForActor = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, ActorHandle)) != nullptr))
    {
        memcpy(&apTargeta, &CombatTargetForActor->fLastAttackTimeStamp.fTimeStamp, sizeof(float));
        v6 = AITimer_fTimer - *(float*)&apTargeta;
    }
    else
    {
        v6 = FLT_MAX;
    }

    if (apTarget != nullptr
        && (v7 = Actor_GetActorHandle(apTarget, reinterpret_cast<unsigned __int64*>(&apTargeta)),
            (v8 = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, v7)) != nullptr))
    {
        if ((v8->Flags.flagsHigh & 1) != 0)
            result = 0.0f;
        else
            result = AITimer_fTimer - v8->fLastKnownTimeStamp.fTimeStamp;
    }
    else
    {
        result = real_7f7fffff;
    }

    if (result >= v6)
        return v6;
    return result;
}
}   // namespace ns_CombatGroup_GetTargetLastSuspectedTime

// @f4 0x1410286a0  game/ai/combat/CombatGroup.cpp:2123
namespace ns_CombatGroup_GetTargetStealthPoints {
struct Reference;
struct ReferenceSettings
{
    ReferenceHandle handle;
    uint32_t flags;
    float minimum;
    float maximum;
    float rate;
    float weight;
};
struct ReferenceSettingsTable;

extern float fCombatStealthPointMax_uValue_str;
const ReferenceHandle* Actor_GetActorHandle(const Reference* reference, ReferenceHandle* handle);
const ReferenceSettings* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(const ReferenceSettingsTable* table, const ReferenceHandle* handle);

float CombatGroup_GetTargetStealthPoints(const ReferenceSettingsTable* table, const Reference* reference)
{
    if (reference)
    {
        ReferenceHandle handle;
        const ReferenceSettings* pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(table, Actor_GetActorHandle(reference, &handle));
        if (pcombatTarget)
            return pcombatTarget->weight;
    }
    return fCombatStealthPointMax_uValue_str;
}
}   // namespace ns_CombatGroup_GetTargetStealthPoints

// @f4 0x141028840  game/ai/combat/CombatGroup.cpp:2161
namespace ns_CombatGroup_GetTargetLastDetectedTimeStamp {
// src: PC_PDB_2019 0x141028840
// CombatGroup::GetTargetLastDetectedTimeStamp (Game/AI/Combat/CombatGroup.cpp)


class Actor;


template <unsigned N, unsigned M>
class BSUntypedPointerHandle {
public:
    unsigned int iBits;
};

template <class T, class Base>
class BSPointerHandle : public Base {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : Base(o) {}
};

class AITimeStamp {
public:
    float fTimeStamp;
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};

class CombatTarget {
public:
    unsigned int hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    int DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
};

class Actor {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
};

class CombatGroup {
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
    AITimeStamp GetTargetLastDetectedTimeStamp(Actor* apTarget) const;
};

AITimeStamp CombatGroup::GetTargetLastDetectedTimeStamp(Actor* apTarget) const
{
    const CombatTarget* pcombatTarget = 0;
    if (apTarget) {
        pcombatTarget = GetCombatTargetForActor(apTarget->GetActorHandle());
    }
    AITimeStamp stamp = pcombatTarget ? pcombatTarget->fLastDetectedTimeStamp : AITimeStamp();
    return stamp;
}
}   // namespace ns_CombatGroup_GetTargetLastDetectedTimeStamp

// @f4 0x1410288b0  game/ai/combat/CombatGroup.cpp:2172
namespace ns_CombatGroup_GetTargetLastDetectedLocation {
class CombatGroup;
extern float AITimer_fTimer;

extern void* Actor_GetActorHandle(void* form, void* out);
extern void* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* list, void* id);

struct BGSWorldLocation {
    uint32_t Point_x;
    uint32_t Point_y;
    uint32_t Point_z;
    uint32_t pad;
    uint64_t pSpace;
};

bool CombatGroup_GetTargetLastDetectedLocation(void* list, Actor* form, BGSWorldLocation& arLastDetectedLocation, float afMaxTime)
{
    void* obj;
    if (form == 0) {
        obj = 0;
        goto done;
    }
    {
        uint32_t key;
        void* id = Actor_GetActorHandle(form, &key);
        obj = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(list, id);
        if (obj == 0) {
            goto fail;
        }
        if (AITimer_fTimer - *(float*)((char*)obj + 0xAC) >= afMaxTime) {
            goto fail;
        }
        arLastDetectedLocation.Point_x = *(uint32_t*)((char*)obj + 0x30);
        arLastDetectedLocation.Point_y = *(uint32_t*)((char*)obj + 0x34);
        arLastDetectedLocation.Point_z = *(uint32_t*)((char*)obj + 0x38);
        arLastDetectedLocation.pSpace = *(uint64_t*)((char*)obj + 0x40);
        goto done;
    }
fail:
    obj = 0;
done:
    return obj != 0;
}
}   // namespace ns_CombatGroup_GetTargetLastDetectedLocation

// @f4 0x141028950  game/ai/combat/CombatGroup.cpp:2188
namespace ns_CombatGroup_GetTargetLastKnownLocation {
class Actor;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

private:
    Handle handle;
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};


extern "C" float AITimer_fTimer;

class AITimeStamp {
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

private:
    float fTimeStamp;
};

class CombatActor {
    BSPointerHandle<Actor> actorHandle;
    float damagePerSecond;
    float combatStrength;
    int flags;
};

class CombatTarget : public CombatActor {
public:
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
};

class CombatGroup {
public:
    bool GetTargetLastKnownLocation(Actor* actor, BGSWorldLocation& location, float maxAge) const;
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> actor) const;
};

// src: PC_PDB_2019 0x141028950
bool CombatGroup::GetTargetLastKnownLocation(Actor* apTarget, BGSWorldLocation& arLastKnownLocation, float afMaxTime) const
{
    const CombatTarget* pcombatTarget = apTarget ? GetCombatTargetForActor(apTarget->GetActorHandle()) : 0;
    if (pcombatTarget && !(pcombatTarget->fLastKnownTimeStamp.GetElapsedTime() >= afMaxTime))
        arLastKnownLocation = pcombatTarget->LastKnownLocation;
    else
        pcombatTarget = 0;
    return pcombatTarget != 0;
}
}   // namespace ns_CombatGroup_GetTargetLastKnownLocation

// @f4 0x141028af0  game/ai/combat/CombatGroup.cpp:2236
namespace ns_CombatGroup_GetTargetLastVisibleLocation {
// What is copied out of a cached entry: a position and an 8-byte value.
struct BGSWorldLocation
{
	NiPoint3 Point;  // 00
	uint32_t m_pad0C;     // 0C
	uint64_t pSpace;     // 10
};

struct CombatTarget
{
	void* unk00;              // 00
	void* unk08;              // 08
	void* unk10;              // 10
	void* unk18;              // 18
	void* unk20;              // 20
	void* LastKnownLocation_pSpace;              // 28
	void* unk30;              // 30
	void* unk38;              // 38
	void* LastDetectedLocation_pSpace;              // 40
	void* unk48;              // 48
	void* unk50;              // 50
	void* LastSeenLocation_pSpace;              // 58
	NiPoint3 LastVisibleLocation_Point;      // 60
	uint32_t m_pad6C;         // 6C
	uint64_t LastVisibleLocation_pSpace;         // 70
	void* unk78;              // 78
	void* unk80;              // 80
	void* LastAttackLocation_pSpace;              // 88
	void* unk90;              // 90
	void* unk98;              // 98
	void* LastDetectedEventLocation_pSpace;              // A0
	float fLastSeenTimeStamp;             // A8
};

struct TESObjectREFR;
struct CombatGroup;

// The current game time.
extern float AITimer_fTimer;

uint32_t* Actor_GetActorHandle(TESObjectREFR* a_ref, uint32_t* a_handle);
CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(CombatGroup* a_cache, uint32_t* a_handle);

struct CombatGroup
{
	bool CombatGroup_GetTargetLastVisibleLocation(TESObjectREFR* a_ref, BGSWorldLocation& a_out, float a_maxAge);
};

// Copies out what is cached for the reference when it is younger than the given age.
bool CombatGroup::CombatGroup_GetTargetLastVisibleLocation(TESObjectREFR* a_ref, BGSWorldLocation& arLastVisibleLocation, float afMaxTime)
{
	uint32_t handle;
	CombatTarget* pcombatTarget = a_ref ? CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(this, Actor_GetActorHandle(a_ref, &handle)) : 0;
	if (pcombatTarget && !(AITimer_fTimer - pcombatTarget->fLastSeenTimeStamp >= afMaxTime)) {
		arLastVisibleLocation.Point = pcombatTarget->LastVisibleLocation_Point;
		arLastVisibleLocation.pSpace = pcombatTarget->LastVisibleLocation_pSpace;
	} else {
		pcombatTarget = 0;
	}
	return pcombatTarget != 0;
}
}   // namespace ns_CombatGroup_GetTargetLastVisibleLocation

// @f4 0x141028b90  game/ai/combat/CombatGroup.cpp:2252
namespace ns_CombatGroup_GetTargetLastAttackLocation {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class Actor {
public:
    BSPointerHandle<Actor> GetActorHandle();
};


class CombatTarget {
public:
    uint32_t hActor;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
    uint32_t DetectionLevel;
    float fStealthPoints;
    float LastKnownLocation_Point_x;
    float LastKnownLocation_Point_y;
    float LastKnownLocation_Point_z;
    uint32_t uiUnknown24;
    uint32_t uiUnknown28;
    uint32_t uiUnknown2C;
    float LastDetectedLocation_Point_x;
    float LastDetectedLocation_Point_y;
    float LastDetectedLocation_Point_z;
    uint32_t uiUnknown3C;
    uint32_t uiUnknown40;
    uint32_t uiUnknown44;
    float LastSeenLocation_Point_x;
    float LastSeenLocation_Point_y;
    float LastSeenLocation_Point_z;
    uint32_t uiUnknown54;
    uint32_t uiUnknown58;
    uint32_t uiUnknown5C;
    float LastVisibleLocation_Point_x;
    float LastVisibleLocation_Point_y;
    float LastVisibleLocation_Point_z;
    uint32_t uiUnknown6C;
    uint32_t uiUnknown70;
    uint32_t uiUnknown74;
    BGSWorldLocation LastAttackLocation;
    float LastDetectedEventLocation_Point_x;
    float LastDetectedEventLocation_Point_y;
    float LastDetectedEventLocation_Point_z;
    uint32_t uiUnknown9C;
    uint32_t uiUnknownA0;
    uint32_t uiUnknownA4;
    uint32_t fLastSeenTimeStamp;
    uint32_t fLastDetectedTimeStamp;
    uint32_t fLastKnownTimeStamp;
    float fLastAttackTimeStamp;
};

// Current AI timer value (uninitialized data, set at runtime).
extern float AITimer_fTimer;

class CombatGroup {
public:
    bool GetTargetLastAttackLocation(Actor* apTarget, BGSWorldLocation& arLastAttackLocation, float afMaxTime) const;
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    CombatGroupDetectionListener* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    CombatBlackboard* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    BSPathingLOSGridMap* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    TESForm* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
};

// src: PC_PDB_2019 0x141028b90
bool CombatGroup::GetTargetLastAttackLocation(Actor* apTarget, BGSWorldLocation& arLastAttackLocation,
                                              float afMaxTime) const {
    const CombatTarget* pcombatTarget = apTarget ? GetCombatTargetForActor(apTarget->GetActorHandle()) : nullptr;
    if (pcombatTarget && !(AITimer_fTimer - pcombatTarget->fLastAttackTimeStamp >= afMaxTime)) {
        arLastAttackLocation = pcombatTarget->LastAttackLocation;
    } else {
        pcombatTarget = nullptr;
    }
    return pcombatTarget != nullptr;
}
}   // namespace ns_CombatGroup_GetTargetLastAttackLocation

// @f4 0x141028d00  game/ai/combat/CombatGroup.cpp:2284
namespace ns_CombatGroup_GetTargetLastDetectedEventLocation {
// src: PC_PDB_2019 0x141028d00
extern float AITimer_fTimer; // current AI time

struct AITimeStamp
{
    float fTimeStamp;
};

static inline float GetElapsed(AITimeStamp aTime) { return AITimer_fTimer - aTime.fTimeStamp; }

class TESWorldSpace;


template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : uiHandle(rhs.uiHandle) {}
    unsigned int uiHandle;
};
class Actor;
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
public:
    BSPointerHandle(const BSPointerHandle& rhs) : H(rhs) {}
};

class Actor
{
public:
    BSPointerHandle<Actor> GetActorHandle();
};

class CombatTarget
{
public:
    char pad[0x90];
    BGSWorldLocation LastDetectedEventLocation;   // +0x90
    char padA8[0x10];
    AITimeStamp fLastDetectedEventTimeStamp;  // +0xb8
};

class CombatGroup
{
public:
    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;
    bool GetTargetLastDetectedEventLocation(Actor& arTarget, BGSWorldLocation& arLastDetectedEventLocation, float afMaxTime) const;
};

bool CombatGroup::GetTargetLastDetectedEventLocation(Actor& arTarget, BGSWorldLocation& arLastDetectedEventLocation, float afMaxTime) const
{
    const CombatTarget* pcombatTarget = &arTarget ? GetCombatTargetForActor(arTarget.GetActorHandle()) : NULL;
    if (!pcombatTarget || GetElapsed(pcombatTarget->fLastDetectedEventTimeStamp) >= afMaxTime)
        pcombatTarget = NULL;
    else
        arLastDetectedEventLocation = pcombatTarget->LastDetectedEventLocation;
    return pcombatTarget != NULL;
}
}   // namespace ns_CombatGroup_GetTargetLastDetectedEventLocation

// @f4 0x1410291b0  game/ai/combat/CombatGroup.cpp:2348
namespace ns_CombatGroup_NotifyMemberAttacked {
// src: PC_PDB_2019 0x1410291b0

extern float DEG_180_CombatGroup;
extern float AITimer_fTimer;
extern float fCombatStealthPointAttackedMaxValue_uValue_str;
extern float fCombatSearchLocationAttackHitRadius_uValue_str;


class TESForm;
struct BGSWorldLocation
{
    NiPoint3 Point;
    uint32_t pad0c;
    void* pSpace;

    void Set(const NiPoint3& arLoc, void* apSpace)
    {
        Point.x = arLoc.x;
        Point.y = arLoc.y;
        Point.z = arLoc.z;
        pSpace = apSpace;
    }
};

struct CombatTarget
{
    uint32_t unk00;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
    uint32_t DetectionLevel;
    float fStealthPoints;
    uint8_t unk18[0x60];
    BGSWorldLocation LastAttackLocation;
    uint8_t unk90[0x24];
    float fLastAttackTimeStamp;

    void SetAttackLocation(const NiPoint3& arLoc, void* apSpace)
    {
        float fTime = AITimer_fTimer;
        float x = arLoc.x;
        float y = arLoc.y;
        float z = arLoc.z;
        fLastAttackTimeStamp = fTime;
        BGSWorldLocation* pLoc = &LastAttackLocation;
        pLoc->Point.x = x;
        pLoc->Point.y = y;
        pLoc->Point.z = z;
        pLoc->pSpace = apSpace;
    }
};

class Actor
{
public:
    uint8_t unk00[0xd0];
    NiPoint3 Pos;
};

class CombatGroup
{
public:
    uint8_t unk00[0x98];
    uint32_t uiSearchCount;

    void NotifyMemberAttacked(Actor* apMember, Actor* apAttacker);
};

void* Actor_GetActorHandle(Actor* apActor, uint64_t* apHandle);
CombatTarget* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(CombatGroup* apGroup, void* apHandle);
void* TESObjectREFR_GetSpace(Actor* apActor);
bool Actor_IsPointInViewCone(Actor* apMember, NiPoint3* apPos, float afAngle);
NiPoint3 CalculateModifiedAttackLocation(Actor* apMember, CombatTarget* apTarget, NiPoint3* apPos, bool abInView);
void CombatGroup_AddSearchLocation(CombatGroup* apGroup, Actor* apAttacker, BGSWorldLocation* apLoc, int32_t aiType, float afRadius, float afTime);

void CombatGroup::NotifyMemberAttacked(Actor* apMember, Actor* apAttacker)
{
    CombatTarget* pcombatTarget;
    if (apAttacker) {
        uint64_t hActor;
        pcombatTarget = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(this, Actor_GetActorHandle(apAttacker, &hActor));
    } else {
        pcombatTarget = 0;
    }

    if (!apMember || !pcombatTarget)
        return;

    void* pSpace = TESObjectREFR_GetSpace(apAttacker);
    bool bInView = Actor_IsPointInViewCone(apMember, &apAttacker->Pos, DEG_180_CombatGroup);
    pcombatTarget->SetAttackLocation(CalculateModifiedAttackLocation(apMember, pcombatTarget, &apAttacker->Pos, bInView), pSpace);
    pcombatTarget->Flags &= ~0x00400000u;

    float* pT = &pcombatTarget->fStealthPoints;
    float fTimer = *pT;
    if (fTimer >= fCombatStealthPointAttackedMaxValue_uValue_str)
        fTimer = fCombatStealthPointAttackedMaxValue_uValue_str;
    *pT = fTimer;

    if (uiSearchCount > 0) {
        CombatGroup_AddSearchLocation(this, apAttacker, &pcombatTarget->LastAttackLocation, CombatSearchLocation::ATTACK_LOCATION, fCombatSearchLocationAttackHitRadius_uValue_str, -FLT_MAX);
    }
}
}   // namespace ns_CombatGroup_NotifyMemberAttacked

// @f4 0x141029300  game/ai/combat/CombatGroup.cpp:2364
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_NotifyMemberKilled {
#define NIPOINT3COPY_SPECIAL_MEMBERS
class BGSWorldLocation {
public:
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation(const NiPoint3 &p, TESForm *space)
      : Point(p), pSpace(space) {}
};
class Actor;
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
  unsigned Flags;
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
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *) throw();
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *) throw();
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
extern void *CombatBlackboard_Get_Actor(const CombatBlackboard *, const void *) throw();
extern bool BSTSetBase_GetIsElement_Actor(void *, const ActorHandle &) throw();
extern void *CombatBlackboard_GetData_Actor(CombatBlackboard *, const void *) throw();
extern bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(void *, const ActorHandle &,
                          const ActorHandle &) throw();
class CombatBlackboard {
public:
  char data[0x40];
  BSReadWriteLock Lock;
  __forceinline bool recorded(const ActorHandle &h) {
    ReadGuard guard(&Lock);
    void *set = CombatBlackboard_Get_Actor(this, &CombatGroupMemberKilledSetKey);
    return set && BSTSetBase_GetIsElement_Actor(set, h);
  }
  __forceinline void record(const ActorHandle &h) {
    WriteGuard guard(&Lock);
    char *set = (char *)CombatBlackboard_GetData_Actor(this, &CombatGroupMemberKilledSetKey);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(set + 8, h, h);
  }
};
class CombatGroup;
extern CombatTarget *CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(CombatGroup *, ActorHandle) throw();
extern TESForm *TESObjectREFR_GetSpace(const Actor *) throw();
extern NiPoint3 CalculateModifiedAttackLocation(const Actor &, const CombatTarget &,
                              const NiPoint3 &, bool) throw();
extern void CombatGroup_AddSearchLocation(CombatGroup *, Actor *, const BGSWorldLocation &, int,
                          float, float) throw();
extern TESTopicInfo *CombatDialogueManager_FindDialogue(const CombatDialogueManager *, Actor *,
                                   Actor *, int, int, bool, float) throw();
extern bool CombatUtilities_CheckLOS(Actor &, Actor &) throw();
extern bool CombatDialogueManager_StartDialogue_TESTopicInfo(const CombatDialogueManager *, Actor *, Actor *, int,
                          int, TESTopicInfo *, float) throw();
extern float BSRandom_Float(float, float) throw();
extern float AITimer_fTimer, fCombatStealthPointKilledMaxValue_uValue_str, fCombatSearchLocationAttackKilledRadius_uValue_str, fCombatGroupMemberKilledCommentDistance_uValue_str,
    fCombatGroupMemberKilledGlanceDistance_uValue_str, fCombatGroupMemberKilledGlanceTimeMax_uValue_str, fCombatGroupMemberKilledGlanceTimeMin_uValue_str, fCombatGroupMemberKilledGlanceStartTimeMax_uValue_str, fCombatGroupMemberKilledGlanceStartTimeMin_uValue_str;
extern unsigned iCombatGroupMemberKilledGlanceCount_uValue_str;
extern CombatDialogueManager *BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;
extern Actor *pPlayer_2;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool) throw();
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
  Actor *rActor;
  Actor *pAttacker;
  CombatActorKilledEvent(Actor *member, Actor *attacker)
      : rActor(member), pAttacker(attacker) {}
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
  const BGSWorldLocation *arWorldLoc;
  const float *afRadius;
  MemberArray *arMemberArray;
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
    CombatTarget *target = CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(this, apAttacker->GetActorHandle());
    if (target) {
      target->setAttack(BGSWorldLocation(
          CalculateModifiedAttackLocation(*apMember, *target, apAttacker->position, false),
          TESObjectREFR_GetSpace(apAttacker)));
      target->Flags &= ~0x400000u;
      CombatTarget *apT[1] = {target};
      float fSP = apT[0]->fStealthPoints;
      target->fStealthPoints = !(fSP >= fCombatStealthPointKilledMaxValue_uValue_str) ? fSP : fCombatStealthPointKilledMaxValue_uValue_str;
      if (uiSearchCount > 0u)
        CombatGroup_AddSearchLocation(this, apAttacker, target->LastAttackLocation, CombatSearchLocation::ATTACK_LOCATION,
                      fCombatSearchLocationAttackKilledRadius_uValue_str, -FLT_MAX);
    }
  }
  MemberArray memberArray;
  collect(memberArray, apMember->TESObjectREFR_GetWorldLocation(), float(fCombatGroupMemberKilledCommentDistance_uValue_str),
          pPlayer_2);
  if (memberArray.size) {
    Actor *speaker;
    TESTopicInfo *pdialogue =
        CombatDialogueManager_FindDialogue(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, memberArray.items()[0].actor, apMember, 3,
                      0x24, true, -1.0f);
    if (pdialogue && CombatUtilities_CheckLOS(*memberArray.items()[0].actor, *apMember) &&
        CombatDialogueManager_StartDialogue_TESTopicInfo(BSTSingletonSDMBase_pinstanceS_CombatDialogueManager, memberArray.items()[0].actor, apMember, 3,
                      0x24, pdialogue, -1.0f))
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
              item.actor->GetCombatController(), CombatViewController::VERY_HIGH,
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

// @f4 0x141029c70  game/ai/combat/CombatGroup.cpp:2474
namespace ns_CombatGroup_FindTargetNearLocation {
// CombatGroup_FindTargetNearLocation: 278 bytes.
// Real name (PC_PDB_2019): CombatGroup::FindTargetNearLocation
// Declaration: Actor* CombatGroup::FindTargetNearLocation(BGSWorldLocation const& arWorldLoc, float afRadius, bool abDetectedOnly) const
// Decorated: ?FindTargetNearLocation@CombatGroup@@QEBAPEAVActor@@AEBVBGSWorldLocation@@M_N@Z
// Locals: sptarget, targetWorldLoc
// src: PC_PDB_2019 0x141029c70


class NiRefObject {
public:
    virtual ~NiRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

static inline void releaseActor(Actor* p) throw()
{
    NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
    long old = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
    if (((old - 1) & 0x3ff) == 0)
        rc->DeleteThis();
}

static inline void releaseActorReturn(Actor* p) throw()
{
    NiRefObject* rc = (NiRefObject*)(p + 0x20);
    long count = -1;
    count = _InterlockedExchangeAdd(&rc->m_uiRefCount, count);
    count -= 1;
    if ((count & 0x3ff) == 0)
        rc->DeleteThis();
}

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle m_handle;
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct CombatTarget {
    ActorPtrHandle hActor;
    char m_pad0[0xa];
    unsigned char detected;
    char m_pad1[0xc1];
};

struct TargetArray {
    void* data;
    char m_pad[8];
    unsigned int size;
    unsigned int capacity;
};

struct ActorRef {
    Actor* p;
};

class CombatGroup {
public:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    TargetArray TargetArray;
    Actor* FindTargetNearLocation(BGSWorldLocation const& arWorldLoc,
                                  float afRadius, bool abDetectedOnly) const;
};

Actor* CombatGroup::FindTargetNearLocation(BGSWorldLocation const& arWorldLoc,
                                           float afRadius, bool abDetectedOnly) const
{
    float fradiusSquared = afRadius * afRadius;
    unsigned int count = TargetArray.size;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        CombatTarget& target = ((CombatTarget*)TargetArray.data)[i];
        if (abDetectedOnly && !(target.detected & 1))
            continue;
        ActorPtrHandle handle = target.hActor;
        NiPointer<Actor> sptarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget);
        sptarget.pObject = sptarget.m_pObject;
        ActorRef targetRef = { sptarget.m_pObject };
        if (!targetRef.p)
            continue;
        {
            BGSWorldLocation targetWorldLoc = targetRef.p->GetWorldLocation();
            float distanceSquared = arWorldLoc.GetDistanceSquared(targetWorldLoc);
            if (!(distanceSquared >= fradiusSquared))
            {
                NiRefObject* rc = (NiRefObject*)((char*)targetRef.p + 0x20);
                long count = -1;
                count = _InterlockedExchangeAdd(&rc->m_uiRefCount, count) - 1;
                if ((count & 0x3ff) == 0)
                    rc->DeleteThis();
                return sptarget;
            }
        }
        releaseActor(targetRef.p);
    }
    return 0;
}
}   // namespace ns_CombatGroup_FindTargetNearLocation

// @f4 0x141029ec0  game/ai/combat/CombatGroup.cpp:2528
// The array the results go into (BSTArray: data at 0x08, size at 0x18).
struct CombatGroup_FindMembersNearLocation_Results
{
    uint64_t pScrapHeap;
    void*    pBuffer; // 0x08
    uint64_t unk10;
    uint32_t iSize; // 0x18
};

// What the search callback needs: the key, the radius and the results.
struct CombatGroup_FindMembersNearLocation_Search
{
    void*                  arWorldLoc;
    float*                 afRadius;
    CombatGroup_FindMembersNearLocation_Results* arMemberArray;
};

// Reasoned: a spatial index; collects the entries near a key.
struct CombatGroup_FindMembersNearLocation_Index
{
    void CombatGroup_ForEachActiveMemberT_lambda_65dba650(CombatGroup_FindMembersNearLocation_Search* search, void* filter);
    bool CombatGroup_FindMembersNearLocation(void* key, float radius, CombatGroup_FindMembersNearLocation_Results* results, void* filter);
};

bool CombatGroup_FindMembersNearLocation_Index::CombatGroup_FindMembersNearLocation(void* key, float radius, CombatGroup_FindMembersNearLocation_Results* results, void* filter)
{
    if (results->pBuffer)
        results->iSize = 0;
    CombatGroup_FindMembersNearLocation_Search search = { key, &radius, results };
    CombatGroup_ForEachActiveMemberT_lambda_65dba650(&search, filter);
    return results->iSize != 0;
}

// @f4 0x141029f20  game/ai/combat/CombatGroup.cpp:2548
namespace ns_CombatGroup_FindMemberNearActor {
struct Localm38;

struct Localm38
{
	char pad00[0x20];
};

unsigned __int64 TESObjectREFR_GetWorldLocation(unsigned __int64, void*);
void CombatGroup_FindMemberNearLocation(unsigned __int64, unsigned __int64, float, unsigned __int64);

void CombatGroup_FindMemberNearActor(unsigned __int64 auiArg0, unsigned __int64 apActor, float afRadius)
{
	Localm38 kLocalm38;
	unsigned __int64 worldLocation = TESObjectREFR_GetWorldLocation(apActor, &kLocalm38);
	CombatGroup_FindMemberNearLocation(auiArg0, worldLocation, afRadius, apActor);
}
}   // namespace ns_CombatGroup_FindMemberNearActor

// @f4 0x141029f70  game/ai/combat/CombatGroup.cpp:2558
namespace ns_CombatGroup_FindClosestTargetToLocation {

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRef() {
        if (((_InterlockedExchangeAdd(&m_uiRefCount, -1) - 1) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};


class TESObjectREFR {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject ref;
};

template <class T> class NiPointer {
public:
    T* spObject;
    T* pObject;
    NiPointer() : spObject(0) {}
};

template <unsigned A, unsigned B> class BSUntypedPointerHandle { uint32_t h; };
template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& h, NiPointer<T>& out);
};

class CombatTarget {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hActor;
    uint8_t pad[0xc4];
    uint16_t usAttackerCount;
    uint8_t pad2[0x6];
};

class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    CombatTarget* TargetArray_pBuffer;
    uint32_t TargetArray_iAllocSize;
    uint32_t uiPad;
    uint32_t TargetArray_iSize;
    Actor* FindClosestTargetToLocation(const BGSWorldLocation& arWorldLoc, Actor* apIgnoreTarget, bool abOnlyTargeted) const;
};

// src: PC_PDB_2019 0x141029f70
Actor* CombatGroup::FindClosestTargetToLocation(const BGSWorldLocation& arWorldLoc, Actor* apIgnoreTarget, bool abOnlyTargeted) const
{
    Actor* pClosest = 0;
    float fClosest = FLT_MAX;
    uint32_t uiCount = TargetArray_iSize;
    for (uint32_t i = 0; i < uiCount; ++i) {
        CombatTarget* pCur = &TargetArray_pBuffer[i];
        BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > hTemp = pCur->hActor;
        NiPointer<Actor> sptarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hTemp, sptarget);
        sptarget.pObject = sptarget.spObject;
        Actor* pTarget = sptarget.pObject;
        if (pTarget) {
            if (pTarget != apIgnoreTarget) {
                goto nonequal;
            }
            pTarget->ref.DecRef();
            continue;
        nonequal:
            if (abOnlyTargeted && pCur->usAttackerCount == 0) {
                pTarget->ref.DecRef();
                continue;
            }
            BGSWorldLocation targetWorldLoc = pTarget->GetWorldLocation();
            float fDist = arWorldLoc.GetDistanceSquared(targetWorldLoc);
            if (!(fDist >= fClosest)) {
                fClosest = fDist;
                pClosest = pTarget;
            }
            pTarget->ref.DecRef();
        }
    }
    return pClosest;
}
}   // namespace ns_CombatGroup_FindClosestTargetToLocation

// @f4 0x14102a360  game/ai/combat/CombatGroup.cpp:2638
namespace ns_CombatGroup_FindMemberFightingActor {
class Actor;
class CombatGroup;
void CombatGroup_ForEachActiveMemberT_lambda_e6dfab52(void* object, void** results, void* context);

uint64_t CombatGroup_FindMemberFightingActor(void* object, uint64_t apTarget, void* apIgnoreMember)
{
    uint64_t pmember = 0;
    void* slots[2];
    slots[0] = &apTarget;
    slots[1] = &pmember;
    CombatGroup_ForEachActiveMemberT_lambda_e6dfab52(object, slots, apIgnoreMember);
    return pmember;
}
}   // namespace ns_CombatGroup_FindMemberFightingActor

// @f4 0x14102a3a0  game/ai/combat/CombatGroup.cpp:2656
namespace ns_CombatGroup_FindMemberEngagingActor {
class Actor;
class CombatGroup;
void CombatGroup_ForEachActiveMemberT_lambda_4fc54297(void* object, void** results, void* context);

uint64_t CombatGroup_FindMemberEngagingActor(void* object, uint64_t apTarget, void* apIgnoreMember)
{
    uint64_t pmember = 0;
    void* slots[2];
    slots[0] = &apTarget;
    slots[1] = &pmember;
    CombatGroup_ForEachActiveMemberT_lambda_4fc54297(object, slots, apIgnoreMember);
    return pmember;
}
}   // namespace ns_CombatGroup_FindMemberEngagingActor

// @f4 0x14102ab20  game/ai/combat/CombatGroup.cpp:2761
namespace ns_CombatGroup_ComputeMemberBoundingSphere {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float x, y, z;
};

class CombatGroup
{
public:
    float CombatGroup_ComputeMemberBoundingSphere(NiPoint3& arCenter) const;
    void CombatGroup_ComputeMemberBoundingBox(NiPoint3* apCorners, bool abFlag) const;
};

// addr: 0x14102abf0
// src: reasoned from PC_PDB_2019 0x14102abf0 (CombatGroup::ComputeTargetBoundingSphere)
// The center is the midpoint of the two opposite box corners, the result is the squared span.
float CombatGroup::CombatGroup_ComputeMemberBoundingSphere(NiPoint3& arCenter) const
{
    NiPoint3 corners[8];
    CombatGroup_ComputeMemberBoundingBox(corners, false);
    arCenter = (corners[0] + corners[7]) * 0.5f;
    return (corners[0] - corners[7]).SqrLength();
}
}   // namespace ns_CombatGroup_ComputeMemberBoundingSphere

// @f4 0x14102abf0  game/ai/combat/CombatGroup.cpp:2773
namespace ns_CombatGroup_ComputeTargetBoundingSphere {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator*(float s) const { return NiPoint3(x * s, y * s, z * s); }
    float SqrLength() const { return x * x + y * y + z * z; }
    float x, y, z;
};

class CombatGroup
{
public:
    float CombatGroup_ComputeTargetBoundingSphere(NiPoint3& arCenter) const;
    void CombatGroup_ComputeTargetBoundingBox(NiPoint3* apCorners, bool abFlag) const;
};

// addr: 0x14102abf0
// src: reasoned from PC_PDB_2019 0x14102abf0 (CombatGroup::ComputeTargetBoundingSphere)
// The center is the midpoint of the two opposite box corners, the result is the squared span.
float CombatGroup::CombatGroup_ComputeTargetBoundingSphere(NiPoint3& arCenter) const
{
    NiPoint3 corners[8];
    CombatGroup_ComputeTargetBoundingBox(corners, false);
    arCenter = (corners[0] + corners[7]) * 0.5f;
    return (corners[0] - corners[7]).SqrLength();
}
}   // namespace ns_CombatGroup_ComputeTargetBoundingSphere

// @f4 0x14102acc0  game/ai/combat/CombatGroup.cpp:2785
namespace ns_CombatGroup_ComputeTotalBoundingSphere {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3& pt) const { return NiPoint3(x + pt.x, y + pt.y, z + pt.z); }
    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float SqrLength() const { return x * x + y * y + z * z; }
};

class CombatGroup
{
public:
    void ComputeMemberBoundingBox(NiPoint3*, bool) const;
    void ComputeTargetBoundingBox(NiPoint3*, bool) const;
    float ComputeTotalBoundingSphere(NiPoint3& arCenter) const;
};

// src: PC_PDB_2019 0x14102acc0
float CombatGroup::ComputeTotalBoundingSphere(NiPoint3& arCenter) const
{
    NiPoint3 corners[8]; // Eight corners of the combined bounding box.
    ComputeMemberBoundingBox(corners, false);
    ComputeTargetBoundingBox(corners, true);
    arCenter = (corners[0] + corners[7]) * 0.5f;
    return (corners[0] - corners[7]).SqrLength();
}
}   // namespace ns_CombatGroup_ComputeTotalBoundingSphere

// @f4 0x14102af60  game/ai/combat/CombatGroup.cpp:2850
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatGroup_ComputeTargetBoundingBox {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern "C" float real_7f7fffff;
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
        const float lowBound = -FLT_MAX;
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

// @f4 0x14102b240  game/ai/combat/CombatGroup.cpp:2976
namespace ns_CombatGroup_IsPointInMemberAimCone {
class CombatGroup;
struct CallArgs
{
    void* arPoint;
    float* afFOV;
};

int CombatGroup_ForEachActiveMemberT_lambda_5a3e80a7(void* object, CallArgs* args, int flags);

bool CombatGroup_IsPointInMemberAimCone(void* object, void* arPoint, float afFOV)
{
    CallArgs args;
    args.arPoint = arPoint;
    args.afFOV = &afFOV;
    return CombatGroup_ForEachActiveMemberT_lambda_5a3e80a7(object, &args, 0) == BSContainer::Stop;
}
}   // namespace ns_CombatGroup_IsPointInMemberAimCone

// @f4 0x14102b280  game/ai/combat/CombatGroup.cpp:2986
namespace ns_CombatGroup_IsPointInMemberViewCone {
class CombatGroup;
struct CallArgs
{
    void* arPoint;
    float* afFOV;
};

int CombatGroup_ForEachActiveMemberT_lambda_1bf19838(void* object, CallArgs* args, int flags);

bool CombatGroup_IsPointInMemberViewCone(void* object, void* arPoint, float afFOV)
{
    CallArgs args;
    args.arPoint = arPoint;
    args.afFOV = &afFOV;
    return CombatGroup_ForEachActiveMemberT_lambda_1bf19838(object, &args, 0) == BSContainer::Stop;
}
}   // namespace ns_CombatGroup_IsPointInMemberViewCone

// @f4 0x14102b2c0  game/ai/combat/CombatGroup.cpp:2995
namespace ns_CombatGroup_IsPointInMemberHeadingCone {
class CombatGroup;
struct CallArgs
{
    void* arPoint;
    float* afFOV;
};

int CombatGroup_ForEachActiveMemberT_lambda_6fa026e4(void* object, CallArgs* args, int flags);

bool CombatGroup_IsPointInMemberHeadingCone(void* object, void* arPoint, float afFOV)
{
    CallArgs args;
    args.arPoint = arPoint;
    args.afFOV = &afFOV;
    return CombatGroup_ForEachActiveMemberT_lambda_6fa026e4(object, &args, 0) == BSContainer::Stop;
}
}   // namespace ns_CombatGroup_IsPointInMemberHeadingCone

// @f4 0x14102b300  game/ai/combat/CombatGroup.cpp:3004
namespace ns_CombatGroup_GetMemberCluster {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" UnkStruct* CombatGroup_GetCombatMemberForActor_2();

extern "C" uint64_t CombatGroup_GetMemberCluster()
{
    UnkStruct* ptr = CombatGroup_GetCombatMemberForActor_2();

    if (ptr != nullptr)
    {
        return ptr->unk10;
    }

    return 0;
}
}   // namespace ns_CombatGroup_GetMemberCluster

// @f4 0x14102b330  game/ai/combat/CombatGroup.cpp:1261
namespace ns_CombatGroup_CheckTargetValid {
class CombatGroup;
struct QueryVTable {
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t unk4e8;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t unk5b0;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    bool (*query)(void* self, int arg);
};

union Flags {
    uint32_t raw;
    struct {
        uint32_t unk00_04 : 5;
        uint32_t bit5 : 1;
        uint32_t unk06_10 : 5;
        uint32_t bit11 : 1;
        uint32_t rest : 20;
    };
};

struct Actor {
    QueryVTable* vtable;      // 0x00
    uint32_t unk08;
    uint32_t unk0c;
    Flags iFormFlags;            // 0x10
    uint32_t iFormID;
    uint32_t unk018;
    uint32_t unk01c;
    uint32_t unk020;
    uint32_t unk024;
    uint32_t m_uiRefCount;
    uint32_t unk02c;
    uint32_t unk030;
    uint32_t unk034;
    uint32_t unk038;
    uint32_t unk03c;
    uint32_t unk040;
    uint32_t unk044;
    uint32_t unk048;
    uint32_t unk04c;
    uint32_t unk050;
    uint32_t unk054;
    uint32_t unk058;
    uint32_t unk05c;
    uint32_t mLock_OwningThread;
    uint32_t mLock_uiLockCount;
    uint32_t unk068;
    uint32_t unk06c;
    uint32_t pSinksA_iAllocSize;
    uint32_t unk074;
    uint32_t pSinksA_iSize;
    uint32_t unk07c;
    uint32_t unk080;
    uint32_t unk084;
    uint32_t pPendingRegistersA_iAllocSize;
    uint32_t unk08c;
    uint32_t pPendingRegistersA_iSize;
    uint32_t unk094;
    uint32_t unk098;
    uint32_t unk09c;
    uint32_t pPendingUnregistersA_iAllocSize;
    uint32_t unk0a4;
    uint32_t pPendingUnregistersA_iSize;
    uint32_t unk0ac;
    uint32_t unk0b0;
    uint32_t unk0b4;
    uint32_t unk0b8;
    uint32_t unk0bc;
    uint32_t data_Angle_x;
    uint32_t data_Angle_y;
    uint32_t data_Angle_z;
    uint32_t unk0cc;
    uint32_t data_Location_x;
    uint32_t data_Location_y;
    uint32_t data_Location_z;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110;
    uint32_t unk114;
    uint32_t unk118;
    uint32_t unk11c;
    uint32_t unk120;
    uint32_t unk124;
    uint32_t unk128;
    uint32_t unk12c;
    uint32_t flags130;        // 0x130
};

extern "C" bool CombatGroup_IsTarget(void* a, void* b);

bool CombatGroup_CheckTargetValid(void* self, Actor* apTarget)
{
    bool bresult = true;
    if (!apTarget) goto fail;
    if ((apTarget->flags130 & 0x1e0000u) == 0x60000u) goto fail;
    uint32_t flags = apTarget->iFormFlags.raw;
    bool b11 = (flags >> 11) & (uint32_t)bresult;
    bool b5 = (flags >> 5) & (uint32_t)bresult;
    if (b11) goto fail;
    if (b5) goto fail;
    if (apTarget->vtable->query(apTarget, 0)) goto fail;
    if (!CombatGroup_IsTarget(self, apTarget)) bresult = false;
    return bresult;
fail:
    return false;
}
}   // namespace ns_CombatGroup_CheckTargetValid

// @f4 0x14102b3d0  game/ai/combat/CombatGroup.cpp:2892
uint64_t CombatGroup_ForEachMemberT_lambda_22b9f726(uint64_t, uint64_t, uint32_t);

bool CombatGroup_IsActorInCombatWithGroup(uint64_t self, uint64_t arActor)
{
    uint64_t outputValue1;
    outputValue1 = arActor;
    const uint64_t callResult1 = CombatGroup_ForEachMemberT_lambda_22b9f726(self, reinterpret_cast<uintptr_t>(&outputValue1), 0);
    return static_cast<uint32_t>(callResult1) == 0;
}

// @f4 0x14102b4d0  game/ai/combat/CombatGroup.cpp:2914
namespace ns_CombatGroup_ChangeGuardCombatToAlarm {
struct RefCounted {
    void** vtable;             // +0
    volatile long m_uiRefCount;    // +8
};

struct Actor;

struct NiPointer_Actor {
    Actor* m_pObject;
};

struct CombatHandlePtr {
    NiPointer_Actor spObject;
    Actor* pObject;
};

struct TESObjectREFR {
    char pad00[0x20];
    RefCounted handleRef;
};

struct NiPointerRef {
    TESObjectREFR* m_pObject;
};

struct BSPointerHandleSmartPointer {
    NiPointerRef spObject;
};

struct Crime {
    char pad00[4];
    unsigned int ecrime;             // +4
    unsigned int hCrimetarget;  // +8
    char pad0c[0x4c];
    unsigned int iCrimeGoldAdded;     // +0x58
};

struct PlayerGlobal {
    char pad00[0xcf8];
    Crime* resistArrestCrime;
};

struct CombatTarget {
    unsigned int hActor;
    char pad[0xcc];
};

struct CombatGroup {
    char pad00[8];
    CombatTarget* TargetArray_pBuffer;  // +8
    char pad10[8];
    unsigned int TargetArray_iSize;              // +0x18
    void ChangeGuardCombatToAlarm();
};

struct NiTFlags_unsigned_int_Actor {
    unsigned int Flags;

    bool IsGuardCombat() const { return ((Flags >> 30) & 1) != 0; }
};

struct Actor {
    char pad00[0x20];
    RefCounted handleRef;  // +0x20
    char pad30[0x2a0];
    NiTFlags_unsigned_int_Actor m_uFlags;      // +0x2d0
};

extern PlayerGlobal* pPlayer_2;

struct IndexHolder {
    unsigned int value;
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, NiPointer_Actor* out);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(unsigned int* handle, NiPointerRef* out);
bool Actor_GetIgnoreCrime(Actor* actor, unsigned int ecrime, PlayerGlobal* player,
                   TESObjectREFR* ref, unsigned int gold);
void Actor_InitiateAlarm(Actor* actor, Crime* crime, int arg3, bool arg4, Actor* arg5);

static void ReleaseRefCount(RefCounted* ref)
{
    ((BSHandleRefObject *)ref)->DecRefCount();
}

void CombatGroup::ChangeGuardCombatToAlarm() // src: PC_PDB_2019 0x14102b4d0
{
    if (pPlayer_2->resistArrestCrime == nullptr)
        return;

    unsigned int uitargetCount = TargetArray_iSize;
    IndexHolder index;
    index.value = 0;
    for (; index.value < uitargetCount; ++index.value)
    {
        unsigned int handle = TargetArray_pBuffer[index.value].hActor;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sptarget.spObject);
        Actor* actor = sptarget.spObject.m_pObject;
        sptarget.pObject = sptarget.spObject.m_pObject;
        if (actor == nullptr)
            continue;

        if (actor->m_uFlags.IsGuardCombat())
        {
            ((::Actor *)actor)->StopCombat();

            if (pPlayer_2->resistArrestCrime != nullptr)
            {
                unsigned int crimeHandle = pPlayer_2->resistArrestCrime->hCrimetarget;
                BSPointerHandleSmartPointer spref;
                spref.spObject.m_pObject = nullptr;
                BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&crimeHandle, &spref.spObject);
                TESObjectREFR* ref = spref.spObject.m_pObject;

                unsigned int goldAdded = pPlayer_2->resistArrestCrime->iCrimeGoldAdded;
                unsigned int crimeType = pPlayer_2->resistArrestCrime->ecrime;
                if (!Actor_GetIgnoreCrime(actor, crimeType, pPlayer_2, ref, goldAdded))
                    Actor_InitiateAlarm(actor, pPlayer_2->resistArrestCrime, 0, true, nullptr);

                if (ref != nullptr)
                {
                    ReleaseRefCount(&ref->handleRef);
                    actor = sptarget.spObject.m_pObject;
                }
            }

            uitargetCount = TargetArray_iSize;
            index.value = 0;
        }

        ReleaseRefCount(&actor->handleRef);
    }
}
}   // namespace ns_CombatGroup_ChangeGuardCombatToAlarm

// @f4 0x14102b670  game/ai/combat/CombatGroup.cpp:2941
namespace ns_CombatGroup_IsFleeing {
struct CombatGroup
{
    uint8_t unk00[0x114];
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
};

extern "C" bool CombatGroup_IsFleeing(const CombatGroup* self)
{
    if (self->uiNonFleeingMemberCount == 0)
    {
        if (self->uiFleeingMemberCount != 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_CombatGroup_IsFleeing

// @f4 0x14102b690  game/ai/combat/CombatGroup.cpp:849
namespace ns_CombatGroup_GetCombatTargetForActor {
class CombatGroup;
class ResolvedKey;
class ResolvedValue;
ResolvedValue* Actor_GetActorHandle(ResolvedKey* key, void** extra);       // resolves the key
void* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(void* owner, ResolvedValue* value);              // the work on the value

// src: the function's name is not known. Returns CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(owner, the value Actor_GetActorHandle resolves for the key), or null for
// no key.
void* CombatGroup_GetCombatTargetForActor(CombatGroup* owner, ResolvedKey* key)
{
    if (key) {
        void* extra;
        return CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21(owner, Actor_GetActorHandle(key, &extra));
    }
    return 0;
}
}   // namespace ns_CombatGroup_GetCombatTargetForActor

// @f4 0x14102b6d0  game/ai/combat/CombatGroup.cpp:881
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14102b6d0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// Private stand-ins until include/ has the types.

class Actor;

// src: PDB 1.10.155 (member, operator==)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: operator[] with its parameter); the inline
// members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (Find with its parameters): the index of the first item from the start index on that the functor
// pairs with the value, or -1
template <class Item, class Comparer, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const Comparer& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = aiStartIndex; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor> QActor() const { return hActor; }

    BSPointerHandle<Actor> hActor;
    uint8_t unknown004[0xC];
};


// src: PDB 1.10.155
class CombatTarget : public CombatActor
{
public:
    uint8_t unknown010[0xC0];
};

// src: PDB 1.10.155 (members, GetCombatTargetForActor)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

    CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor);
};

// src: PC_PDB_2019 0x14102b6d0
CombatTarget* CombatGroup::GetCombatTargetForActor(BSPointerHandle<Actor> ahActor)
{
    const unsigned int uiIndex = Find(TargetArray, ahActor, 0,
                                      [](const CombatTarget& arCombatTarget, BSPointerHandle<Actor> ahActor) {
                                          return arCombatTarget.QActor() == ahActor;
                                      });
    return uiIndex < TargetArray.size ? &TargetArray[uiIndex] : 0;
}
}   // namespace ns_CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14102b740  game/ai/combat/CombatGroup.cpp:857
namespace ns_CombatGroup_GetCombatTargetForActor_2 {
class CombatGroup;
class ResolvedKey;
class ResolvedValue;
ResolvedValue* Actor_GetActorHandle(ResolvedKey* key, void** extra);       // resolves the key
void* CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(void* owner, ResolvedValue* value);              // the work on the value

// src: the function's name is not known. Returns CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(owner, the value Actor_GetActorHandle resolves for the key), or null for
// no key.
void* CombatGroup_GetCombatTargetForActor_2(void* owner, ResolvedKey* key)
{
    if (key) {
        void* extra;
        return CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2(owner, Actor_GetActorHandle(key, &extra));
    }
    return 0;
}
}   // namespace ns_CombatGroup_GetCombatTargetForActor_2

// @f4 0x14102b780  game/ai/combat/CombatGroup.cpp:890
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14102b780 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// Private stand-ins until include/ has the types.

class Actor;

// src: PDB 1.10.155 (member, operator==)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: operator[] with its parameter); the inline
// members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (Find with its parameters): the index of the first item from the start index on that the functor
// pairs with the value, or -1
template <class Item, class Comparer, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const Comparer& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = aiStartIndex; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor> QActor() const { return hActor; }

    BSPointerHandle<Actor> hActor;
    uint8_t unknown004[0xC];
};


// src: PDB 1.10.155
class CombatTarget : public CombatActor
{
public:
    uint8_t unknown010[0xC0];
};

// src: PDB 1.10.155 (members, GetCombatTargetForActor)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

    const CombatTarget* GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const;
};

// src: PC_PDB_2019 0x14102b780
const CombatTarget* CombatGroup::GetCombatTargetForActor(BSPointerHandle<Actor> ahActor) const
{
    const unsigned int uiIndex = Find(TargetArray, ahActor, 0,
                                      [](const CombatTarget& arCombatTarget, BSPointerHandle<Actor> ahActor) {
                                          return arCombatTarget.QActor() == ahActor;
                                      });
    return uiIndex < TargetArray.size ? &TargetArray[uiIndex] : 0;
}
}   // namespace ns_CombatGroup_GetCombatTargetForActor_BSPointerHandle_BSUntypedPointerHandle_21_2
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x14102d180  game/ai/combat/CombatGroup.cpp:3375
namespace ns_CombatGroup_ClearSearch {
// A heap-allocated array: the block, its capacity, then the element count.
struct UnkArray : BSTArrayHeapAllocator
{
    uint32_t iSize; // 10
};

// The reference-counted object held at +A0: the deleting destructor is the first
// virtual function, the count sits at +0x80.
class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();

    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t NavMeshToLOSGridMap_pTerminator; // 20
    uint64_t unk28; // 28
    uint64_t NavMeshToLOSGridMap_pTable; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t Center_pNavMesh; // 50
    uint64_t Center_pNavMeshes; // 58
    uint64_t Center_spCell; // 60
    uint64_t unk68; // 68
    uint64_t unk70; // 70
    uint64_t Lock; // 78

    volatile long iRefCount; // 80
};

// The bits of a float seen as a 32-bit value.
union FloatBits
{
    float value;
    uint32_t bits;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// The state cleared here: an owned reference object, the angle and speed values
// that go back to their defaults, and two waypoint arrays.
struct CombatGroup
{
    uint64_t unk00; // 00
    uint64_t TargetArray_pBuffer; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t MemberArray_pBuffer; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t spDetectionListener; // 38
    uint64_t ClusterArray_pBuffer; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    uint64_t CombatStrengthTimer; // 58
    uint64_t UpdateTimer; // 60
    uint64_t CombatMusicUpdateTimer; // 68
    uint64_t StealthPointUpdateTimer; // 70
    uint64_t pCombatBlackboard; // 78
    uint64_t unk80; // 80
    uint64_t unk88; // 88
    uint64_t unk90; // 90

    uint32_t uiSearchCount;            // 98
    uint32_t unk9C;            // 9C
    BSPathingLOSGridMap* spPathingLOSGridMap;       // A0
    float SearchUpdateTimer_fStartTime;               // A8
    float SearchUpdateTimer_fTargetTime;               // AC
    float SearchAreaUpdateTimer_fStartTime;               // B0
    float SearchAreaUpdateTimer_fTargetTime;               // B4
    uint32_t fSearchStartedTimeStamp;            // B8
    uint32_t hSearchingMember;            // BC
    float SearchCenter_Point_x;               // C0
    float SearchCenter_Point_y;               // C4
    float SearchCenter_Point_z;               // C8
    uint32_t unkCC;            // CC
    uint64_t SearchCenter_pSpace;            // D0
    uint32_t fSearchRadius;            // D8
    uint32_t unkDC;            // DC
    UnkArray SearchLocations;            // E0
    UnkArray SearchTeleportDoors;            // F8
    void ClearSearch();
};

void CombatGroup::ClearSearch()
{
    BSPathingLOSGridMap* owner = spPathingLOSGridMap;
    if (owner)
    {
        spPathingLOSGridMap = 0;
        if (_InterlockedDecrement(&owner->iRefCount) == 0)
            delete owner;
    }

    FloatBits speed;
    speed.value = -FLT_MAX;
    fSearchStartedTimeStamp = speed.bits;

    SearchUpdateTimer_fStartTime = -3.402823466e+38F;
    SearchUpdateTimer_fTargetTime = -3.402823466e+38F;
    SearchAreaUpdateTimer_fStartTime = -3.402823466e+38F;
    SearchAreaUpdateTimer_fTargetTime = -3.402823466e+38F;
    uiSearchCount = 0;
    fSearchRadius = 0;
    SearchCenter_Point_x = NiPoint3_ZERO;
    SearchCenter_Point_y = NiPoint3_ZERO_y;
    SearchCenter_Point_z = NiPoint3_ZERO_z;
    SearchCenter_pSpace = 0;

    UnkArray* first = &SearchLocations;
    if (first->data)
    {
        first->Deallocate();
        first->iSize = 0;
    }
    UnkArray* second = &SearchTeleportDoors;
    if (second->data)
    {
        second->Deallocate();
        second->iSize = 0;
    }
}
}   // namespace ns_CombatGroup_ClearSearch

// @f4 0x14102d290  game/ai/combat/CombatGroup.cpp:3388
namespace ns_CombatGroup_SetSearchingMember {
// A 32-bit object handle.  src: reasoned name
struct Handle {
    uint32_t iBits;
};


extern Handle BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(Handle* handle, Actor* target);

// An object holding a handle at +0xbc.  src: reasoned name
struct CombatGroup {
    char unknown000[0xbc];
    Handle hSearchingMember;

    void CombatGroup_SetSearchingMember(Actor* target);
};

// Stores the target's handle, or the null handle for a target with none of flag bits 0x3ff.
void CombatGroup::CombatGroup_SetSearchingMember(Actor* apMember)
{
    CombatGroup* self = this;
    if (apMember && !(apMember->m_uiRefCount & 0x3ff)) {
        self->hSearchingMember = BSUntypedPointerHandle_21_5_hNull;
    } else {
        Handle made;
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&made, apMember);
        self->hSearchingMember = made;
    }
}
}   // namespace ns_CombatGroup_SetSearchingMember

// @f4 0x14102dd70  game/ai/combat/CombatGroup.cpp:3602
namespace ns_CombatGroup_GetCombatSearchDoor {
struct NiRefObject {
    virtual void unk00() {}
    virtual void DeleteThis() {}
    long m_uiRefCount;
};

struct TESObjectREFR {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject ref;
};

struct CombatSearchDoor {
    uint32_t hDoor;
    uint32_t hLinkedDoor;
    uint32_t unk08;
};

struct CombatGroup {
    uint64_t unk00;
    uint64_t TargetArray_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t MemberArray_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t spDetectionListener;
    uint64_t ClusterArray_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t CombatStrengthTimer;
    uint64_t UpdateTimer;
    uint64_t CombatMusicUpdateTimer;
    uint64_t StealthPointUpdateTimer;
    uint64_t pCombatBlackboard;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t spPathingLOSGridMap;
    uint64_t SearchUpdateTimer;
    uint64_t SearchAreaUpdateTimer;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t SearchCenter_pSpace;
    uint64_t unkd8;
    uint64_t SearchLocations_pBuffer;
    uint64_t unke8;
    uint64_t unkf0;
    CombatSearchDoor* SearchTeleportDoors_pBuffer;
    uint64_t unk100;
    uint32_t SearchTeleportDoors_iSize;
    CombatSearchDoor* GetCombatSearchDoor(TESObjectREFR* target);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t* handle, TESObjectREFR** result);

static inline void releaseRef(TESObjectREFR* object)
{
    if (object == 0)
        return;
    NiRefObject* ref = &object->ref;
    if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
        ref->DeleteThis();
}

CombatSearchDoor*CombatGroup::GetCombatSearchDoor(TESObjectREFR* apDoor)
{
    for (uint32_t i = 0; i < SearchTeleportDoors_iSize; ++i)
    {
        CombatSearchDoor* searchDoor = &SearchTeleportDoors_pBuffer[i];
        TESObjectREFR* spdoor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&searchDoor->hDoor, &spdoor);
        TESObjectREFR* splinkedDoor = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&searchDoor->hLinkedDoor, &splinkedDoor);
        if (spdoor == apDoor || splinkedDoor == apDoor)
        {
            releaseRef(splinkedDoor);
            releaseRef(spdoor);
            return searchDoor;
        }
        releaseRef(splinkedDoor);
        releaseRef(spdoor);
    }
    return 0;
}
}   // namespace ns_CombatGroup_GetCombatSearchDoor

// @f4 0x14102deb0  game/ai/combat/CombatGroup.cpp:3619
namespace ns_CombatGroup_AddSearchDoor {
class TESObjectREFR;
struct DoorTeleportData;
struct Object2;
struct CombatGroup;
struct Object4;
struct NiRefObject;

struct DoorTeleportData
{
    uint8_t pad0[0x8];
    int hLinkedDoor; // +0x8
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct CombatGroup
{
    uint8_t pad0[0xf8];
    unsigned char mf8; // +0xf8
    void AddSearchDoor(TESObjectREFR* apArg2);
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*, int);
DoorTeleportData* TESObjectREFR_GetTeleport(void*);
void* CombatGroup_GetCombatSearchDoor(void*, void*);
void* BSTArray_Add_CombatSearchDoor(void*, void*, void*);

void CombatGroup::AddSearchDoor(TESObjectREFR* apDoor)
{
    Object2* splinkedDoor;
    int tmp2;
    void* tmp3;
    void* result = CombatGroup_GetCombatSearchDoor(this, apDoor);
    if (result == 0)
    {
        DoorTeleportData* result2 = TESObjectREFR_GetTeleport(apDoor);
        int value3 = result2->hLinkedDoor;
        splinkedDoor = 0;
        tmp2 = value3;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&tmp2, &splinkedDoor, value3);
        if (splinkedDoor != 0)
        {
            _InterlockedIncrement((long*)&splinkedDoor->m28);
        }
        tmp3 = splinkedDoor;
        Object4* value5 = (Object4*)splinkedDoor;
        BSTArray_Add_CombatSearchDoor(&mf8, apDoor, &tmp3);
        if (value5 != 0)
        {
            NiRefObject* sub = (NiRefObject*)&value5->m20;
            long result5 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
            if (((result5 - 1) & 0x3ff) == 0)
            {
                sub->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatGroup_AddSearchDoor

// @f4 0x14102df60  game/ai/combat/CombatGroup.cpp:3630
namespace ns_CombatGroup_InvestigatedSearchDoor {
struct CombatSearchDoor
{
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char ucFailedAttempts;
    char bInvestigated;
};

CombatSearchDoor* CombatGroup_GetCombatSearchDoor();

void CombatGroup_InvestigatedSearchDoor()
{
    CombatSearchDoor* psearchDoor = CombatGroup_GetCombatSearchDoor();
    if (psearchDoor)
        psearchDoor->bInvestigated = 1;
}
}   // namespace ns_CombatGroup_InvestigatedSearchDoor

// @f4 0x14102df80  game/ai/combat/CombatGroup.cpp:3639
namespace ns_CombatGroup_FailedToInvestigateSearchDoor {
struct CombatSearchDoor {
    uint8_t unk00[0x08];
    uint8_t ucFailedAttempts;
    uint8_t bInvestigated;
    uint8_t bReserved;
};

extern "C" CombatSearchDoor* CombatGroup_GetCombatSearchDoor();

void CombatGroup_FailedToInvestigateSearchDoor()
{
    CombatSearchDoor* psearchDoor = CombatGroup_GetCombatSearchDoor();

    if (psearchDoor != nullptr)
    {
        psearchDoor->ucFailedAttempts++;
        psearchDoor->bReserved = 0;
    }
}
}   // namespace ns_CombatGroup_FailedToInvestigateSearchDoor

// @f4 0x14102dfa0  game/ai/combat/CombatGroup.cpp:3651
namespace ns_CombatGroup_ReserveSearchDoor {
class CombatGroup;
class TESObjectREFR;
// The object returned by the lookup.  src: reasoned name
struct CombatSearchDoor {
    char pad00[0x0a];
    uint8_t bReserved;   // +0x0a
};

CombatSearchDoor* CombatGroup_GetCombatSearchDoor(void* self, void* arg);

// Marks the looked-up object.  src: reasoned name
void CombatGroup_ReserveSearchDoor(CombatGroup* self, TESObjectREFR* apDoor)
{
    CombatSearchDoor* psearchDoor = CombatGroup_GetCombatSearchDoor(self, apDoor);
    if (psearchDoor != NULL)
        psearchDoor->bReserved = 1;
}
}   // namespace ns_CombatGroup_ReserveSearchDoor

// @f4 0x14102dfc0  game/ai/combat/CombatGroup.cpp:3660
namespace ns_CombatGroup_UnreserveSearchDoor {
struct CombatSearchDoor
{
    uint8_t unk00[0xa];
    bool    bReserved; // 0x0a
};

CombatSearchDoor* CombatGroup_GetCombatSearchDoor(void* key);

// Reasoned: clears the active flag of the entry for the key, if there is one.
void CombatGroup_UnreserveSearchDoor(void* key)
{
    CombatSearchDoor* psearchDoor = CombatGroup_GetCombatSearchDoor(key);
    if (psearchDoor)
        psearchDoor->bReserved = false;
}
}   // namespace ns_CombatGroup_UnreserveSearchDoor

// @f4 0x14102e560  game/ai/combat/CombatGroup.cpp:4190
namespace ns_CombatGroup_GetCombatGroupIsAggressor {
typedef uint64_t code_t(...);

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
uint8_t AIProcess_GetIsAggressor(void*);

uint8_t CombatGroup_GetCombatGroupIsAggressor(int64_t self)
{
  int i2;
  int64_t l3;
  uint8_t baggressor;
  uint32_t h8[2];
  int64_t spmember[2];

  baggressor = 0;
  if (((fields::CombatGroup *)self)->MemberArray_iSize > 0) {
    h8[0] = **(uint32_t* *)&((fields::CombatGroup *)self)->MemberArray_pBuffer;
    spmember[0] = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(h8, spmember);
    l3 = spmember[0];
    if (spmember[0] != 0) {
      int64_t* pProcess = *(int64_t**)(l3 + 0x300);
      if (pProcess != 0) {
        baggressor = AIProcess_GetIsAggressor(pProcess);
      }
      int64_t* sub90 = (int64_t*)(l3 + 0x20);
      i2 = _InterlockedExchangeAdd((long*)(sub90 + 1), -1);
      if ((i2 - 1 & 0x3ff) == 0) {
        (**(code_t**)(*sub90 + 8))(sub90);
      }
    }
  }
  return baggressor;
}
}   // namespace ns_CombatGroup_GetCombatGroupIsAggressor

// @f4 0x14102ef00  game/ai/combat/CombatGroup.cpp:4003
void CombatGroup_AddDetectionListenerForMember(void* a_object, void* a_target);

// A callback of four arguments: runs CombatGroup_AddDetectionListenerForMember on the first two only when the fourth is zero.
void CombatGroup_ChangeMemberProcessLevel(void* a_object, void* apMember, void* aeOldLevel, int aeNewLevel)
{
	if (aeNewLevel == PROCESS_TYPE_HIGH)
		CombatGroup_AddDetectionListenerForMember(a_object, apMember);
}

// @f4 0x14102ef20  game/ai/combat/CombatGroup.cpp:4015
namespace ns_CombatGroup_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t iBits;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct RefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline RefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    RefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}


// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = iBufferPosition + sizeof(T);
        if (size > iBufferSize)
            ExpandBuffer(size);
        *(T*)(Buffer + iBufferPosition) = value;
        iBufferPosition = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* Buffer;         // 08
    uint32_t iBufferSize;    // 10
    uint32_t iBufferPosition;        // 14
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject
{
public:
    virtual ~CombatObject();

    uint32_t uiRefCount;        // 08
};


// src: symbol map (CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>)
template <class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public T
{
public:
    static void Save(SaveBuffer* apSaveGameBuffer, T* apObject);
};

typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaved;

// src: symbol map (NiPointer<T>)
template <class T>
struct NiPointer
{
    T* m_pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

class CombatGroup;

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTimeStamp;
};

// src: PC_PDB_2019 (BGSWorldLocation)
class BGSWorldLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CombatTarget)
class CombatTarget
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    uint8_t pad00[0xd0];
};

// src: PC_PDB_2019 (CombatActor)
class CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const;

    uint8_t pad00[0x10];
};

class CombatController : public CombatObjectSaved
{
};

// src: PC_PDB_2019 (CombatMember)
class CombatMember : public CombatActor
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer, const CombatGroup* apGroup) const
    {
        CombatActor::SaveGame(apSaveGameBuffer, apGroup);
        CombatObjectSaved::Save(apSaveGameBuffer, spCombatController.m_pObject);
    }

    NiPointer<CombatController> spCombatController;     // 10 src: reasoned name
};

class CombatCluster : public CombatObjectSaved
{
};


// src: PC_PDB_2019 (CombatSearchLocation)
class CombatSearchLocation
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    uint8_t pad00[0x30];
};

// src: reasoned name (saves the form ID of the reference behind a handle)
inline void SaveRef(BGSSaveGameBuffer* buffer, const ObjectRefHandle& handle)
{
    RefPointer ref = LookupRef(handle);
    buffer->SaveFormID(ref.m_pointer, 0);
    if (ref.m_pointer)
        ref.m_pointer->DecRefHandle();
}

// src: PC_PDB_2019 (CombatSearchDoor)
class CombatSearchDoor
{
public:
    __forceinline void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
    {
        SaveRef(apSaveGameBuffer, hDoor);
        SaveRef(apSaveGameBuffer, hLinkedDoor);
        apSaveGameBuffer->Write(ucFailedAttempts);
        apSaveGameBuffer->Write(bInvestigated);
        apSaveGameBuffer->Write(bReserved);
    }

    ObjectRefHandle hDoor;          // 00 src: reasoned name
    ObjectRefHandle hLinkedDoor;    // 04 src: reasoned name
    bool ucFailedAttempts;                 // 08 src: reasoned name
    bool bInvestigated;           // 09 src: reasoned name
    bool bReserved;                   // 0a src: reasoned name
};

// src: PC_PDB_2019 (BSPathingStreamWrite)
class BSPathingStreamWrite
{
};

// src: PC_PDB_2019 (PathingStreamSaveGame); storage with its out-of-line constructor and destructor
struct PathingStreamSaveGame : public BSPathingStreamWrite
{
    // src: symbol map (PathingStreamSaveGame::PathingStreamSaveGame)
    PathingStreamSaveGame* PathingStreamSaveGame_ctor(BGSSaveGameBuffer* apSaveGameBuffer);
    // src: symbol map (PathingStreamSaveGame::~PathingStreamSaveGame)
    void PathingStreamSaveGame_dtor();

    void* m_vtable;
    BGSSaveGameBuffer* m_buffer;
};

// src: PC_PDB_2019 (BSPathingLOSGridMap)
class BSPathingLOSGridMap
{
public:
    virtual ~BSPathingLOSGridMap();
    virtual void Read();
    // src: reasoned name (slot 2, writes the map to a pathing stream)
    virtual void SaveGame(BSPathingStreamWrite& arStream) const;
};

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    // src: reasoned name (saves the form ID of the actor behind a handle)
    static void SaveActor(BGSSaveGameBuffer* buffer, const ActorHandle& handle)
    {
        ActorPointer actor = LookupActor(handle);
        buffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }

    uint32_t uiGroupID;                                         // 00
    uint32_t uiGroupNum;                                        // 04
    BSTArray<CombatTarget> TargetArray;                         // 08
    BSTArray<CombatMember> MemberArray;                         // 20
    NiPointer<CombatGroupDetectionListener> spDetectionListener; // 38
    BSTArray<NiPointer<CombatCluster> > ClusterArray;           // 40
    AITimer CombatStrengthTimer;                                // 58
    AITimer UpdateTimer;                                        // 60
    AITimer CombatMusicUpdateTimer;                             // 68
    AITimer StealthPointUpdateTimer;                            // 70
    CombatBlackboard* pCombatBlackboard;                        // 78
    float fMemberTotalHealth;                                   // 80
    float fMemberWeightedDPS;                                   // 84
    float fMemberCombatStrength;                                // 88
    float fTargetTotalHealth;                                   // 8c
    float fTargetWeightedDPS;                                   // 90
    float fTargetCombatStrength;                                // 94
    uint32_t uiSearchCount;                                     // 98
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;   // a0
    AITimer SearchUpdateTimer;                                  // a8
    AITimer SearchAreaUpdateTimer;                              // b0
    AITimeStamp fSearchStartedTimeStamp;                        // b8
    ActorHandle hSearchingMember;                               // bc
    BGSWorldLocation SearchCenter;                              // c0
    float fSearchRadius;                                        // d8
    BSTArray<CombatSearchLocation> SearchLocations;             // e0
    BSTArray<CombatSearchDoor> SearchTeleportDoors;             // f8
    uint32_t uiInitializedMemberCount;                          // 110
    uint32_t uiFleeingMemberCount;                              // 114
    uint32_t uiNonFleeingMemberCount;                           // 118
    char cCombatMusicState;                                     // 11c
    uint8_t Lock[0x128 - 0x120];                                // 120
};

// src: PC_PDB_2019 0x14102ef20
void CombatGroup::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const
{
    const BSTArray<CombatTarget>* targets = &TargetArray;
    const uint32_t targetCount = targets ? TargetArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(targetCount);
    for (uint32_t i = 0; i < targetCount; ++i)
        (*targets)[i].SaveGame(apSaveGameBuffer, this);

    const BSTArray<CombatMember>* members = &MemberArray;
    const uint32_t memberCount = members ? MemberArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(memberCount);
    for (uint32_t i = 0; i < memberCount; ++i)
        (*members)[i].SaveGame(apSaveGameBuffer, this);

    const BSTArray<NiPointer<CombatCluster> >* clusters = &ClusterArray;
    const uint32_t clusterCount = clusters ? ClusterArray.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(clusterCount);
    for (uint32_t i = 0; i < clusterCount; ++i)
        CombatObjectSaved::Save(apSaveGameBuffer, (*clusters)[i].m_pObject);

    UpdateTimer.SaveGame(apSaveGameBuffer);
    StealthPointUpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(uiSearchCount);
    if (uiSearchCount > 0) {
        SaveActor(apSaveGameBuffer, hSearchingMember);
        SearchUpdateTimer.SaveGame(apSaveGameBuffer);
        SearchAreaUpdateTimer.SaveGame(apSaveGameBuffer);
        fSearchStartedTimeStamp.SaveGame(apSaveGameBuffer);
        SearchCenter.SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->Write(fSearchRadius);

        const BSTArray<CombatSearchLocation>* locations = &SearchLocations;
        const uint32_t locationCount = locations ? SearchLocations.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(locationCount);
        for (uint32_t i = 0; i < locationCount; ++i)
            (*locations)[i].SaveGame(apSaveGameBuffer);

        const BSTArray<CombatSearchDoor>* doors = &SearchTeleportDoors;
        const uint32_t doorCount = doors ? SearchTeleportDoors.size : 0;
        apSaveGameBuffer->SaveVariableSizedValue(doorCount);
        for (uint32_t i = 0; i < doorCount; ++i)
            (*doors)[i].SaveGame(apSaveGameBuffer);

        const bool hasGridMap = spPathingLOSGridMap.pPtr != 0;
        apSaveGameBuffer->Write(hasGridMap);
        if (hasGridMap) {
            PathingStreamSaveGame saveGameStream;
            saveGameStream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
            spPathingLOSGridMap.pPtr->SaveGame(saveGameStream);
            saveGameStream.PathingStreamSaveGame_dtor();
        }
    }
    CombatStrengthTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fMemberTotalHealth);
    apSaveGameBuffer->Write(fMemberWeightedDPS);
    apSaveGameBuffer->Write(fMemberCombatStrength);
    apSaveGameBuffer->Write(fTargetTotalHealth);
    apSaveGameBuffer->Write(fTargetWeightedDPS);
    apSaveGameBuffer->Write(fTargetCombatStrength);
    CombatMusicUpdateTimer.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(cCombatMusicState);
    pCombatBlackboard->SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatGroup_SaveGame

// @f4 0x1410302a0  game/ai/combat/CombatGroup.cpp:1980
namespace ns_CombatGroup_AddDetectionListenerForMember {
struct Actor;

struct CombatTarget // src: PDB 1.10.155
{
    uint32_t handle;
    uint8_t unknown04[0xCC];
};

template <class T, class Allocator>
struct BSTArray // src: PDB 1.10.155
{
    Allocator allocator;
    BSTArrayBase base;
};

template <class T>
struct NiPointer // src: PDB 1.10.155
{
    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
struct BSUntypedPointerHandle // src: PDB 1.10.155
{
    uint32_t iBits;
};


template <class T>
struct CombatHandlePtr // src: PDB 1.10.155
{
    NiPointer<T> spObject;
    T* pObject;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual void ReleaseRef();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor // src: PDB 1.10.155
{
    uint8_t unknown00[0x20];
    BSHandleRefObject handleRefObject;
};

struct CombatGroup // src: PDB 1.10.155
{
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;

    void AddDetectionListenerForMember(Actor* apMember) const;
};

extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>* handle, NiPointer<Actor>* outPointer);
extern "C" int Actor_AddDetectionListener(Actor* listener, Actor* target, CombatGroupDetectionListener* detectionListener, int priority);
extern "C" int Actor_GetProcessLevel(Actor* actor);

// src: PC_PDB_2019 0x1410302a0
void CombatGroup::AddDetectionListenerForMember(Actor* apMember) const
{
    unsigned int i;
    unsigned int handle2;
    CombatHandlePtr<Actor> sptarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> aHandle;
    Actor* m_pObject;
    BSHandleRefObject* pHandleRefObject;

    if (Actor_GetProcessLevel(apMember) == PROCESS_TYPE_HIGH)
    {
        for (i = 0; i < TargetArray.base.size; ++i)
        {
            handle2 = ((CombatTarget*)TargetArray.allocator.data)[i].handle;
            sptarget.spObject.m_pObject = nullptr;
            aHandle.iBits = handle2;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&aHandle, &sptarget.spObject);
            m_pObject = sptarget.spObject.m_pObject;
            sptarget.pObject = sptarget.spObject.m_pObject;
            if (sptarget.spObject.m_pObject != nullptr)
            {
                Actor_AddDetectionListener(apMember, sptarget.spObject.m_pObject, spDetectionListener.m_pObject, DETECTION_PRIORITY_NORMAL);
                pHandleRefObject = &m_pObject->handleRefObject;
                if ((_InterlockedDecrement(&pHandleRefObject->m_uiRefCount) & 0x3FF) == 0)
                    pHandleRefObject->DeleteThis();
            }
        }
    }
}
}   // namespace ns_CombatGroup_AddDetectionListenerForMember

// @f4 0x141030370  game/ai/combat/CombatGroup.cpp:1996
namespace ns_CombatGroup_AddDetectionListenerForTarget {

struct Actor                                   // src: PDB 1.10.155
{
    char pad00[0x20];
    HandleRefObject handleRef;                 // 0x20
};

struct NiPointer_Actor                          // src: PDB 1.10.155
{
    Actor* m_pObject;                          // 0x00
};

struct CombatHandlePtr                         // src: PDB 1.10.155
{
    NiPointer_Actor spObject;                   // 0x00
    Actor* pObject;                            // 0x08
};


struct CombatGroup                             // src: PDB 1.10.155
{
    char pad00[0x20];
    CombatMember* MemberArray_pBuffer;                     // 0x20
    char pad28[0x08];
    uint32_t MemberArray_iSize;                            // 0x30
    char pad34[0x04];
    Actor* listener;                           // 0x38
    char pad40[0x08];
    void AddDetectionListenerForTarget(Actor* target) const;
};

extern "C" void __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* handle, NiPointer_Actor* out);
extern "C" int Actor_GetProcessLevel(Actor* actor);
extern "C" int Actor_AddDetectionListener(Actor* actor, Actor* target, Actor* listener, int priority);

// CombatGroup::AddDetectionListenerForTarget // src: PDB 1.10.155
void CombatGroup::AddDetectionListenerForTarget(Actor* apTarget) const
{
    uint32_t i;
    for (i = 0; i < MemberArray_iSize; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        uint32_t handle = MemberArray_pBuffer[i].handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmember.spObject);
        Actor* member = spmember.spObject.m_pObject;
        spmember.pObject = member;
        if (member)
        {
            if (Actor_GetProcessLevel(member) == PROCESS_TYPE_HIGH)
                Actor_AddDetectionListener(member, apTarget, listener, DETECTION_PRIORITY_NORMAL);
            HandleRefObject* ref = &member->handleRef;
            long newRefCount = _InterlockedDecrement(&ref->refCount);
            if ((newRefCount & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_CombatGroup_AddDetectionListenerForTarget

// @f4 0x141030430  game/ai/combat/CombatGroup.cpp:865
namespace ns_CombatGroup_GetCombatMemberForActor {
// Finds the entry in the table whose id matches the id of the given object. Returns the entry or null.

struct CombatMember {
    uint32_t hActor;
    float fWeightedDPS;
    uint64_t unk08;
    uint64_t spCluster;
};

struct CombatGroup {
    uint8_t unk00[0x20];
    CombatMember* MemberArray_pBuffer;  // +0x20
    uint8_t unk28[8];
    uint32_t MemberArray_iSize;  // +0x30
    CombatMember* Find(void* object);
};

uint32_t* Actor_GetActorHandle(void* object, void* scratch);

// src: reasoned name from the call pattern
CombatMember* CombatGroup::Find(void* object)
{
    CombatMember* result = 0;
    if (object) {
        uint64_t scratch;
        uint32_t* key = Actor_GetActorHandle(object, &scratch);
        uint32_t n = MemberArray_iSize;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < n && index == (uint32_t)-1; ++i) {
            if (MemberArray_pBuffer[i].hActor == *key)
                index = i;
        }
        if (index < n)
            result = &MemberArray_pBuffer[index];
    }
    return result;
}
}   // namespace ns_CombatGroup_GetCombatMemberForActor

// @f4 0x1410304b0  game/ai/combat/CombatGroup.cpp:899
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatGroup_GetCombatMemberForActor_BSPointerHandle_BSUntypedPointerHandle_21 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1410304b0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// Private stand-ins until include/ has the types.

class Actor;

// src: PDB 1.10.155 (member, operator==)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: operator[] with its parameter); the inline
// members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (Find with its parameters): the index of the first item from the start index on that the functor
// pairs with the value, or -1
template <class Item, class Comparer, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const Comparer& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = aiStartIndex; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor> QActor() const { return hActor; }

    BSPointerHandle<Actor> hActor;
    uint8_t unknown004[0xC];
};

// src: PDB 1.10.155
class CombatMember : public CombatActor
{
public:
    uint8_t unknown010[0x8];
};


// src: PDB 1.10.155 (members, GetCombatMemberForActor)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

private:
    CombatMember* GetCombatMemberForActor(BSPointerHandle<Actor> ahActor);
};

// src: PC_PDB_2019 0x1410304b0
CombatMember* CombatGroup::GetCombatMemberForActor(BSPointerHandle<Actor> ahActor)
{
    const unsigned int uiIndex = Find(MemberArray, ahActor, 0,
                                      [](const CombatMember& arCombatMember, BSPointerHandle<Actor> ahActor) {
                                          return arCombatMember.QActor() == ahActor;
                                      });
    return uiIndex < MemberArray.size ? &MemberArray[uiIndex] : 0;
}
}   // namespace ns_CombatGroup_GetCombatMemberForActor_BSPointerHandle_BSUntypedPointerHandle_21
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141030520  game/ai/combat/CombatGroup.cpp:873
namespace ns_CombatGroup_GetCombatMemberForActor_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Finds the entry in the table whose id matches the id of the given object. Returns the entry or null.

struct CombatMember {
    uint32_t hActor;
    float fWeightedDPS;
    uint64_t unk08;
    uint64_t spCluster;
};

struct CombatGroup {
    uint8_t unk00[0x20];
    CombatMember* MemberArray_pBuffer;  // +0x20
    uint8_t unk28[8];
    uint32_t MemberArray_iSize;  // +0x30
    CombatMember* Find(void* object);
};

uint32_t* Actor_GetActorHandle(void* object, void* scratch);

// src: reasoned name from the call pattern
CombatMember* CombatGroup::Find(void* object)
{
    CombatMember* result = 0;
    if (object) {
        uint64_t scratch;
        uint32_t* key = Actor_GetActorHandle(object, &scratch);
        uint32_t n = MemberArray_iSize;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < n && index == (uint32_t)-1; ++i) {
            if (MemberArray_pBuffer[i].hActor == *key)
                index = i;
        }
        if (index < n)
            result = &MemberArray_pBuffer[index];
    }
    return result;
}
}   // namespace ns_CombatGroup_GetCombatMemberForActor_2

// @f4 0x1410305a0  game/ai/combat/CombatGroup.cpp:908
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatGroup_GetCombatMemberForActor_BSPointerHandle_BSUntypedPointerHandle_21_2 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1410305a0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's buffer accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248f0); the game's code inlines them.// Private stand-ins until include/ has the types.

class Actor;

// src: PDB 1.10.155 (member, operator==)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& arOther) const { return iBits == arOther.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (the copy constructor)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: operator[] with its parameter); the inline
// members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (Find with its parameters): the index of the first item from the start index on that the functor
// pairs with the value, or -1
template <class Item, class Comparer, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const Comparer& arFunctor)
{
    unsigned int uiFound = static_cast<unsigned int>(-1);
    for (unsigned int i = aiStartIndex; i < arArray.size && uiFound == static_cast<unsigned int>(-1); ++i)
    {
        if (arFunctor(arArray[i], arValue))
            uiFound = i;
    }
    return uiFound;
}

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor> QActor() const { return hActor; }

    BSPointerHandle<Actor> hActor;
    uint8_t unknown004[0xC];
};

// src: PDB 1.10.155
class CombatMember : public CombatActor
{
public:
    uint8_t unknown010[0x8];
};


// src: PDB 1.10.155 (members, GetCombatMemberForActor)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

private:
    const CombatMember* GetCombatMemberForActor(BSPointerHandle<Actor> ahActor) const;
};

// src: PC_PDB_2019 0x1410305a0
const CombatMember* CombatGroup::GetCombatMemberForActor(BSPointerHandle<Actor> ahActor) const
{
    const unsigned int uiIndex = Find(MemberArray, ahActor, 0,
                                      [](const CombatMember& arCombatMember, BSPointerHandle<Actor> ahActor) {
                                          return arCombatMember.QActor() == ahActor;
                                      });
    return uiIndex < MemberArray.size ? &MemberArray[uiIndex] : 0;
}
}   // namespace ns_CombatGroup_GetCombatMemberForActor_BSPointerHandle_BSUntypedPointerHandle_21_2
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x141030770  game/ai/combat/CombatGroup.cpp:818
namespace ns_CombatGroup_RemoveTarget_uint {
// src: PC_PDB_2019 0x141030770


template <unsigned int Bits, unsigned int Shift>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
    BSUntypedPointerHandle() : m_handle(0) {}
    BSUntypedPointerHandle(unsigned int h) : m_handle(h) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSUntypedPointerHandle<21, 5> ActorHandle;

template <class T, class Handle = ActorHandle>
class BSPointerHandle {
public:
    Handle m_handle;
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& o) { m_handle = o.m_handle; return *this; }
};

typedef BSPointerHandle<Actor> ActorPtrHandle;

class NiRefObject {
public:
    virtual void ReleaseRef() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject) {}
    ~NiPointer() throw() {}
    NiPointer& operator=(const NiPointer& o) throw() { m_pObject = o.m_pObject; return *this; }
    operator T*() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw() {
    if (p) {
        NiRefObject* rc = (NiRefObject*)((char*)p + 0x20);
        long old = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
        if (((old - 1) & 0x3ff) == 0)
            rc->DeleteThis();
    }
}

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ActorPtrHandle& handle, NiPointer<Actor>& out) throw();
};

struct CombatTarget {
    ActorPtrHandle hTarget;
    char m_pad[0xd0 - sizeof(ActorPtrHandle)];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArrayLocal : public Allocator, public BSTArrayBase {
public:
    __forceinline T* QData() { return (T*)Allocator::data; }
    __forceinline const T* QData() const { return (const T*)Allocator::data; }
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t i) { return QData()[i]; }
    __forceinline void RemoveFast(uint32_t index, uint32_t count = 1) throw() {
        uint32_t tail = size - index - count;
        uint32_t moveCount = (tail < count) ? tail : count;
        uint32_t srcIndex = size - moveCount;
        MoveItems(QData(), index, srcIndex, moveCount, sizeof(T));
        size -= count;
    }
};

extern "C" void CombatManager_NotifyCombatGroupRemovedTarget(void* aManager, void* aGroup, Actor* aActor) throw();
extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatManager;

class CombatGroup {
private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArrayLocal<CombatTarget> TargetArray;

    void RemoveTarget(unsigned int auiIndex);
};

// src: PC_PDB_2019 0x141030770
void CombatGroup::RemoveTarget(unsigned int auiIndex)
{
    ActorPtrHandle hc = TargetArray[auiIndex].hTarget;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hc, spactor);
    Actor* pActor = spactor;
    if (pActor)
        CombatManager_NotifyCombatGroupRemovedTarget(BSTSingletonSDMBase_pinstanceS_CombatManager, this, pActor);
    TargetArray.RemoveFast(auiIndex, 1);
    releaseActor(pActor);
}
}   // namespace ns_CombatGroup_RemoveTarget_uint

// @f4 0x141030a10  game/ai/combat/CombatGroup.cpp:1253
namespace ns_CombatGroup_IsTargetValid {
// The actor.  src: PC_PDB_2019 0x141030a10
class Actor {
public:
    virtual void a0();   virtual void a1();   virtual void a2();   virtual void a3();
    virtual void a4();   virtual void a5();   virtual void a6();   virtual void a7();
    virtual void a8();   virtual void a9();   virtual void a10();  virtual void a11();
    virtual void a12();  virtual void a13();  virtual void a14();  virtual void a15();
    virtual void a16();  virtual void a17();  virtual void a18();  virtual void a19();
    virtual void a20();  virtual void a21();  virtual void a22();  virtual void a23();
    virtual void a24();  virtual void a25();  virtual void a26();  virtual void a27();
    virtual void a28();  virtual void a29();  virtual void a30();  virtual void a31();
    virtual void a32();  virtual void a33();  virtual void a34();  virtual void a35();
    virtual void a36();  virtual void a37();  virtual void a38();  virtual void a39();
    virtual void a40();  virtual void a41();  virtual void a42();  virtual void a43();
    virtual void a44();  virtual void a45();  virtual void a46();  virtual void a47();
    virtual void a48();  virtual void a49();  virtual void a50();  virtual void a51();
    virtual void a52();  virtual void a53();  virtual void a54();  virtual void a55();
    virtual void a56();  virtual void a57();  virtual void a58();  virtual void a59();
    virtual void a60();  virtual void a61();  virtual void a62();  virtual void a63();
    virtual void a64();  virtual void a65();  virtual void a66();  virtual void a67();
    virtual void a68();  virtual void a69();  virtual void a70();  virtual void a71();
    virtual void a72();  virtual void a73();  virtual void a74();  virtual void a75();
    virtual void a76();  virtual void a77();  virtual void a78();  virtual void a79();
    virtual void a80();  virtual void a81();  virtual void a82();  virtual void a83();
    virtual void a84();  virtual void a85();  virtual void a86();  virtual void a87();
    virtual void a88();  virtual void a89();  virtual void a90();  virtual void a91();
    virtual void a92();  virtual void a93();  virtual void a94();  virtual void a95();
    virtual void a96();  virtual void a97();  virtual void a98();  virtual void a99();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a104(); virtual void a105(); virtual void a106(); virtual void a107();
    virtual void a108(); virtual void a109(); virtual void a110(); virtual void a111();
    virtual void a112(); virtual void a113(); virtual void a114(); virtual void a115();
    virtual void a116(); virtual void a117(); virtual void a118(); virtual void a119();
    virtual void a120(); virtual void a121(); virtual void a122(); virtual void a123();
    virtual void a124(); virtual void a125(); virtual void a126(); virtual void a127();
    virtual void a128(); virtual void a129(); virtual void a130(); virtual void a131();
    virtual void a132(); virtual void a133(); virtual void a134(); virtual void a135();
    virtual void a136(); virtual void a137(); virtual void a138(); virtual void a139();
    virtual void a140(); virtual void a141(); virtual void a142(); virtual void a143();
    virtual void a144(); virtual void a145(); virtual void a146(); virtual void a147();
    virtual void a148(); virtual void a149(); virtual void a150(); virtual void a151();
    virtual void a152(); virtual void a153(); virtual void a154(); virtual void a155();
    virtual void a156(); virtual void a157(); virtual void a158(); virtual void a159();
    virtual void a160(); virtual void a161(); virtual void a162(); virtual void a163();
    virtual void a164(); virtual void a165(); virtual void a166(); virtual void a167();
    virtual void a168(); virtual void a169(); virtual void a170(); virtual void a171();
    virtual void a172(); virtual void a173(); virtual void a174(); virtual void a175();
    virtual void a176(); virtual void a177(); virtual void a178(); virtual void a179();
    virtual void a180(); virtual void a181(); virtual void a182(); virtual void a183();
    virtual void a184(); virtual void a185(); virtual void a186(); virtual void a187();
    virtual void a188(); virtual void a189(); virtual void a190(); virtual void a191();

    virtual bool IsDead(int auiFlags) const;   // slot 0xc0

    uint8_t m_pad008[8];
    uint32_t iFormFlags;                       // +0x10
    uint8_t m_pad014[0x130 - 0x14];
    uint32_t m_uFlags130;                      // +0x130
};

// A group of actors fighting together.  src: PC_PDB_2019 0x141030a10
class CombatGroup {
public:
    bool IsTargetValid(Actor* apTarget) const;   // private in the game
};

bool CombatGroup::IsTargetValid(Actor* apTarget) const
{
    if (apTarget && (apTarget->m_uFlags130 & 0x1e0000) != 0x60000)
    {
        uint32_t f = apTarget->iFormFlags;
        if (!((uint8_t)(f >> 0xb) & 1) && !((uint8_t)(f >> 5) & 1) && !apTarget->IsDead(0))
            return true;
    }

    return false;
}
}   // namespace ns_CombatGroup_IsTargetValid

// @f4 0x141030a70  game/ai/combat/CombatGroup.cpp:3830
namespace ns_CombatGroup_UpdateCounts {
struct RefCounted
{
    void** vtable;
    long refCount;
};

struct Actor
{
    void** vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    RefCounted ref;
    uint8_t pad30[0x2f8];
    CombatController* controller;
};

struct CombatMember
{
    uint32_t hActor;
    float fWeightedDPS;
    uint64_t unk08;
    uint64_t spCluster;
};

struct PairHolder
{
    Actor* found;
    Actor* volatile copy;
};

struct CombatController
{
    uint8_t pad0[0x48];
    uint8_t* pCombatState;
};

struct CombatGroup
{
    uint8_t pad0[0x20];
    CombatMember* MemberArray;
    uint64_t unk28;
    uint32_t MemberArray_iSize;
    uint8_t pad34[0xdc];
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;

    void UpdateCounts();
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* id, Actor** result);
extern "C" bool CombatController_IsFleeing(CombatController* controller);
extern "C" void CombatGroup_RemoveMember_uint(CombatGroup* group, uint32_t index);
extern "C" bool CombatState_CheckShouldFlee(void* state);

static inline Actor* GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &holder.found);
    Actor* spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

void CombatGroup::UpdateCounts()
{
    uiInitializedMemberCount = 0;
    uiFleeingMemberCount = 0;
    uiNonFleeingMemberCount = 0;

    for (uint32_t i = 0; i < MemberArray_iSize; ++i)
    {
        Actor* spmember = GetSmartPointer(MemberArray[i].hActor);
        if (spmember == 0)
        {
            CombatGroup_RemoveMember_uint(this, i);
            --i;
        }
        else
        {
            CombatController* pcombatController = (CombatController*)spmember->controller;
            if (pcombatController != 0)
            {
                if (pcombatController->pCombatState[0x6c] == 0)
                {
                    ++uiInitializedMemberCount;
                }
                if (CombatController_IsFleeing(pcombatController) && CombatState_CheckShouldFlee(pcombatController->pCombatState))
                {
                    ++uiFleeingMemberCount;
                }
                else
                {
                    ++uiNonFleeingMemberCount;
                }
            }

            RefCounted* ref = &spmember->ref;
            if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
            {
                ((void (*)(RefCounted*))ref->vtable[1])(ref);
            }
        }
    }
}
}   // namespace ns_CombatGroup_UpdateCounts

// @f4 0x141030b80  game/ai/combat/CombatGroup.cpp:3860
namespace ns_CombatGroup_UpdateAttackerCounts {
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
    bool operator==(const BSPointerHandle& arOther) const { return kHandle.uiBits == arOther.kHandle.uiBits; }

    Handle kHandle;
};


class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: a handle-reachable reference, its BSHandleRefObject at 0x20, its combat target at 0x380)
class Actor
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
    char cData30[0x380 - 0x30];
    BSPointerHandle<Actor> hCurrentCombatTarget;   // 0x380
};

extern Actor* pPlayer_2;   // the player

// An actor held through its handle: the looked-up smart pointer and the plain pointer.
class CombatHandlePtr_Actor
{
public:
    explicit CombatHandlePtr_Actor(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spObject);
        pObject = spObject;
    }
    operator Actor*() const { return pObject; }
    Actor* operator->() const { return pObject; }

    NiPointer<Actor> spObject;
    Actor* pObject;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(this->data)[i]; }
};

// src: PC_PDB_2019 (CombatGroup, 296 bytes: uiGroupID, uiGroupNum, TargetArray at 0x08, MemberArray at 0x20; element
// layouts assumed)
class CombatGroup
{
public:
    struct CombatTarget
    {
        BSPointerHandle<Actor> hActor;      // 0x00
        char cData04[0xc8 - 0x04];
        unsigned short usAttackerCount;      // 0xc8
        char cDataCA[0xd0 - 0xca];
    };

    struct CombatMember
    {
        BSPointerHandle<Actor> hMember;      // 0x00
        char cData04[0x18 - 0x04];
    };

    void UpdateAttackerCounts();

    unsigned int uiGroupID;                  // 0x00
    unsigned int uiGroupNum;                 // 0x04
    BSTArray<CombatTarget> TargetArray;      // 0x08
    BSTArray<CombatMember> MemberArray;      // 0x20
};

// Counts, for each target, the members (other than the player) attacking it.
// src: PC_PDB_2019 0x141030b80
void CombatGroup::UpdateAttackerCounts()
{
    const uint32_t uiTargetCount = TargetArray.GetSize();
    const uint32_t uiMemberCount = MemberArray.GetSize();
    for (uint32_t i = 0; i < uiTargetCount; ++i)
    {
        CombatTarget& pcombatTarget = TargetArray[i];
        pcombatTarget.usAttackerCount = 0;
        for (uint32_t j = 0; j < uiMemberCount; ++j)
        {
            CombatHandlePtr_Actor spmember(MemberArray[j].hMember);
            if (spmember && spmember != pPlayer_2 && spmember->hCurrentCombatTarget == pcombatTarget.hActor)
                ++pcombatTarget.usAttackerCount;
        }
    }
}
}   // namespace ns_CombatGroup_UpdateAttackerCounts

// @f4 0x141031540  game/ai/AIProcess.h:1380
namespace ns_CombatGroup_lambda_31e3f1b4_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatGroup_lambda_31e3f1b4_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_31e3f1b4_operator_call

// @f4 0x141031570  game/ai/AIProcess.h:1395
namespace ns_CombatGroup_lambda_d1658369_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatGroup_lambda_d1658369_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_d1658369_operator_call

// @f4 0x141031730  game/ai/combat/CombatGroup.cpp:1195
namespace ns_CombatGroup_lambda_509375cc_operator_call {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the second argument, else 0.
uint32_t CombatGroup_lambda_509375cc_operator_call(void* owner, NegatedCheckSubject* arMember)
{
    return TESObjectREFR_IsCellAttached(arMember) ? 0 : 1;
}
}   // namespace ns_CombatGroup_lambda_509375cc_operator_call

// @f4 0x141031750  game/ai/combat/CombatGroup.cpp:1195
namespace ns_CombatGroup_lambda_509375cc_helper_func_cdecl {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the argument, else 0.
uint32_t CombatGroup_lambda_509375cc_helper_func_cdecl(NegatedCheckSubject* arMember)
{
    return TESObjectREFR_IsCellAttached(arMember) ? 0 : 1;
}
}   // namespace ns_CombatGroup_lambda_509375cc_helper_func_cdecl

// @f4 0x141031790  game/ai/combat/CombatGroup.cpp:1378
namespace ns_CombatGroup_lambda_204d168a_operator_call {
struct CombatCluster {
    void* unk00;
    long m_uiRefCount;
};

struct Pointer {
    CombatCluster* object;

    explicit Pointer(CombatCluster* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->m_uiRefCount);
    }
};

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BigObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    ArrayHolder arrayHolder;
};

struct Intermediate {
    BigObject* big;
};

struct Container {
    Intermediate* pnewGroup;
};

int CombatGroup_lambda_204d168a_operator_call(Container* container, CombatCluster* arCluster)
{
    ArrayHolder* holder = &container->pnewGroup->big->arrayHolder;
    uint32_t capacity = holder->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&holder->allocator);
    uint32_t index = holder->base.AddUninitialized(allocator, capacity, sizeof(Pointer));
    if (index != uint32_t(-1))
        new (static_cast<Pointer*>(holder->allocator.data) + index) Pointer(arCluster);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_204d168a_operator_call

// @f4 0x141031830  game/ai/combat/CombatGroup.cpp:1425
namespace ns_CombatGroup_lambda_4fa3c3eb_operator_call {
namespace BSContainer {
enum ForEachResult {
    kForEachResult_Stop = 0,
    kForEachResult_Continue = 1
};
}

class CombatCluster {
public:
    CombatCluster* Clone() const;
};

class CombatMember {
public:
    uint32_t hActor_iBits;
    uint32_t fWeightedDPS;
    uint32_t fCombatStrength;
    uint16_t unk0C;
    uint8_t cFlags;
    uint8_t unk0F;
    CombatCluster* spCluster;

    void SetCluster(CombatCluster* apCluster, bool abFlag);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class CombatGroupArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    typedef const T* const_iterator;

    T* QBuffer() { return static_cast<T*>(data); }
    const T* QBuffer() const { return static_cast<const T*>(data); }

    iterator begin() { return !size ? 0 : static_cast<T*>(data); }
    iterator end() { return !size ? 0 : static_cast<T*>(data) + size; }
    const_iterator begin() const { return !size ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return !size ? 0 : static_cast<const T*>(data) + size; }

    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAlloc(this);
        uint32_t uiIndex = AddUninitialized(kAlloc, capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1)) {
            T* pSlot = &QBuffer()[uiIndex];
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& arFunc) {
        BSContainer::ForEachResult eResult = BSContainer::kForEachResult_Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = arFunc(*it);
            if (eResult != BSContainer::kForEachResult_Continue) {
                break;
            }
        }
        return eResult;
    }
};

class CombatGroup {
public:
    uint64_t unk00;
    uint64_t TargetArray_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    CombatGroupArray<CombatMember> kMembers;
    uint64_t spDetectionListener_m_pObject;
    CombatGroupArray<CombatCluster*> kClusters;

    template <class Func>
    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster& arCluster, const Func& arFunc) {
        return kMembers.ForEach([&](CombatMember& arMember) -> BSContainer::ForEachResult {
            if (arMember.spCluster == &arCluster) {
                return arFunc(arMember);
            }
            return BSContainer::kForEachResult_Continue;
        });
    }
};

struct lambda_80bedc4142502cd45a70591b3b570531;

BSContainer::ForEachResult CombatGroup_lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember);

struct lambda_80bedc4142502cd45a70591b3b570531 {
    uint32_t& ruinewClusterIndex;
    CombatGroup*& pnewGroup;
    const CombatCluster& rCluster;

    lambda_80bedc4142502cd45a70591b3b570531(uint32_t& aruinewClusterIndex, CombatGroup*& arpNewGroup, const CombatCluster& arCluster)
        : ruinewClusterIndex(aruinewClusterIndex), pnewGroup(arpNewGroup), rCluster(arCluster) {}

    BSContainer::ForEachResult operator()(CombatMember& arMember) const {
        return CombatGroup_lambda_80bedc41_operator_call(this, arMember);
    }
};

// Inner lambda body (0x141031910): clones the cluster on first use and assigns the member to it.
BSContainer::ForEachResult CombatGroup_lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember) {
    if (apClosure->ruinewClusterIndex == static_cast<uint32_t>(-1)) {
        apClosure->ruinewClusterIndex = apClosure->pnewGroup->kClusters.Add(apClosure->rCluster.Clone());
    }
    arMember.SetCluster(apClosure->pnewGroup->kClusters.QBuffer()[apClosure->ruinewClusterIndex], (arMember.cFlags & 1) != 0);
    return BSContainer::kForEachResult_Continue;
}

// src: PC_PDB_2019 0x141031830
struct lambda_4fa3c3ebb54ded6793b2d8c893a22543 {
    CombatGroup*& pnewGroup;

    BSContainer::ForEachResult operator()(const CombatCluster& arCluster) const;
};

// src: PC_PDB_2019 0x141031830
BSContainer::ForEachResult lambda_4fa3c3ebb54ded6793b2d8c893a22543::operator()(const CombatCluster& arCluster) const {
    uint32_t uinewClusterIndex = static_cast<uint32_t>(-1);
    pnewGroup->ForEachCombatMemberInCluster(arCluster, lambda_80bedc4142502cd45a70591b3b570531(uinewClusterIndex, pnewGroup, arCluster));
    return BSContainer::kForEachResult_Continue;
}
}   // namespace ns_CombatGroup_lambda_4fa3c3eb_operator_call

// @f4 0x1410318d0  game/ai/combat/CombatGroup.cpp:1440
namespace ns_CombatGroup_lambda_1b847252_operator_call {
void CombatGroup_CopyTarget(void* object);

// Visitor step: passes the object the entry points to on, and asks to keep going.
uint32_t CombatGroup_lambda_1b847252_operator_call(void*** entry)
{
    CombatGroup_CopyTarget(**entry);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_1b847252_operator_call

// @f4 0x141031910  game/ai/combat/CombatGroup.cpp:1428
namespace ns_CombatGroup_lambda_80bedc41_operator_call {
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

// A group of combat members close to each other; reference counted at 0x08.  src: PC_PDB_2019 CombatCluster
class CombatCluster {
public:
    virtual ~CombatCluster();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    // src: f4decomp_symbols.json (CombatCluster::Clone)
    CombatCluster* Clone() const;

    uint32_t m_uiRefCount;
};

// A counted reference to a cluster.  src: PC_PDB_2019 NiPointer<CombatCluster>
class Unknown_ClusterPtr {
public:
    Unknown_ClusterPtr(CombatCluster* apObject)
    {
        m_pObject = apObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    operator CombatCluster*() const { return m_pObject; }

    CombatCluster* m_pObject;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 CombatGroup (field types)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

};

// A BSTArray<NiPointer<CombatCluster> > on the heap allocator.  src: PC_PDB_2019 CombatGroup::ClusterArray
class Unknown_ClusterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_ClusterPtr& operator[](uint32_t index) { return static_cast<Unknown_ClusterPtr*>(data)[index]; }

    uint32_t Add(CombatCluster* const& apCluster)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ClusterPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_ClusterPtr*>(data) + index) Unknown_ClusterPtr(apCluster);
        }
        return index;
    }
};

// src: PC_PDB_2019 CombatActor
class CombatActor {
public:
    uint32_t hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
};

// src: PC_PDB_2019 CombatMember
class CombatMember : public CombatActor {
public:
    // src: f4decomp_symbols.json (CombatMember::SetCluster)
    void SetCluster(CombatCluster* apCluster, bool abFlag);

    CombatCluster* spCluster;
};


// src: PC_PDB_2019 CombatGroup
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget*> TargetArray;
    BSTArray<CombatMember> MemberArray;
    CombatGroupDetectionListener* spDetectionListener;
    Unknown_ClusterArray ClusterArray;
};

// A lambda of CombatGroup that puts members into a clone of a cluster, added on first use.  src: PC_PDB_2019 0x141031910
struct Unknown_Lambda {
    BSContainer::ForEachResult CombatGroup_lambda_80bedc41_operator_call(CombatMember& arMember) const;

    uint32_t* uinewClusterIndex;
    CombatGroup** pnewGroup;
    const CombatCluster* arCluster;
};

BSContainer::ForEachResult Unknown_Lambda::CombatGroup_lambda_80bedc41_operator_call(CombatMember& arMember) const
{
    uint32_t uiIndex = *uinewClusterIndex;
    *uinewClusterIndex = uiIndex == 0xffffffff ? (*pnewGroup)->ClusterArray.Add(arCluster->Clone()) : uiIndex;
    arMember.SetCluster((*pnewGroup)->ClusterArray[*uinewClusterIndex], ((arMember.Flags >> 16) & 1) != 0);
    return BSContainer::kContinue;
}
}   // namespace ns_CombatGroup_lambda_80bedc41_operator_call

// @f4 0x141031a00  game/ai/combat/CombatGroup.cpp:1770
namespace ns_CalculateModifiedAttackLocation {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct BasisDirection {
  union {
    __m128 v;
    float xyz[4];
  };

  static BasisDirection fromXYZ(float x, float y, float z) {
    BasisDirection p;
    p.xyz[0] = x;
    p.xyz[1] = y;
    p.xyz[2] = z;
    return p;
  }
  __m128 get() const { return _mm_load_ps(xyz); }
  void put(__m128 value) { v = value; }
  BasisDirection &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    v = _mm_and_ps(unit, finite);
    return *this;
  }
  BasisDirection crossFrom(const BasisDirection &other) const {
    PackedFloat4 azxy = permute<0xd2>(v);
    PackedFloat4 byzx = permute<0xc9>(other.v);
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    BasisDirection result;
    result.v = _mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3);
    return result;
  }
};

struct Location {
  float x, y, z;
  Location() {}
  Location(float x, float y, float z) : x(x), y(y), z(z) {}
  Location(const Location &p) : x(p.x), y(p.y), z(p.z) {}
  Location operator+(const Location &p) const {
    return Location(x + p.x, y + p.y, z + p.z);
  }
  BasisDirection packed() const { return BasisDirection::fromXYZ(x, y, z); }
};
extern const Location NiPoint3_UNIT_Z, NiPoint3_ZERO;
extern float fCombatDetectionAttackLocationConfirmedOffsetMin_uValue_str, fCombatDetectionAttackLocationConfirmedOffsetMax_uValue_str, fCombatDetectionAttackLocationVisualOffsetMin_uValue_str, fCombatDetectionAttackLocationVisualOffsetMax_uValue_str,
    fCombatDetectionAttackLocationSoundOffsetMin_uValue_str, fCombatDetectionAttackLocationSoundOffsetMax_uValue_str;
extern float BSRandom_Float(float, float);
extern unsigned BSRandom_UnsignedInt();
struct CombatTarget {
  unsigned state[3], Flags;
  bool exact() const { return ((Flags >> 16) & 1) != 0; }
  bool confirmed() const { return ((Flags >> 21) & 1) != 0; }
};
struct Observer {
  unsigned char referenceData[0xd0];
  Location position;
};
static float detectionOffsetRadius(const CombatTarget &state, bool visual) {
  if (state.exact())
    return 0.0f;
  if (state.confirmed()) {
    if (visual)
      return BSRandom_Float(fCombatDetectionAttackLocationConfirmedOffsetMin_uValue_str, fCombatDetectionAttackLocationConfirmedOffsetMax_uValue_str);
  } else {
    if (visual)
      return BSRandom_Float(fCombatDetectionAttackLocationVisualOffsetMin_uValue_str, fCombatDetectionAttackLocationVisualOffsetMax_uValue_str);
  }
  return BSRandom_Float(fCombatDetectionAttackLocationSoundOffsetMin_uValue_str, fCombatDetectionAttackLocationSoundOffsetMax_uValue_str);
}
// src: CombatDetectionAttackLocation confirmed, visual, and sound offset
// settings
Location GetCombatDetectionAttackLocation(const Observer &arMember,
                                          const CombatTarget &arCombatTarget,
                                          const Location &arAttackLocation,
                                          bool abLocationVisible) {
  float foffset = detectionOffsetRadius(arCombatTarget, abLocationVisible);
  Location calculated;
  bool hasOffset = false;
  if (foffset > 0.0f) {
    if (BSRandom_UnsignedInt() >= 0x7fffffffU)
      foffset = -foffset;
    BasisDirection up = NiPoint3_UNIT_Z.packed();
    BasisDirection dir = BasisDirection::fromXYZ(
        arAttackLocation.x - arMember.position.x, arAttackLocation.y - arMember.position.y,
        arAttackLocation.z - arMember.position.z);
    BasisDirection side = up.crossFrom(dir);
    side.normalize();
    side.put(_mm_mul_ps(side.get(), _mm_set1_ps(foffset)));

    calculated = Location(side.xyz[0], side.xyz[1], side.xyz[2]);
    hasOffset = true;
  }
  return arAttackLocation + (hasOffset ? Location(calculated) : NiPoint3_ZERO);
}
}   // namespace ns_CalculateModifiedAttackLocation

// @f4 0x141031c40  game/ai/combat/CombatGroup.cpp:2532
namespace ns_CombatGroup_lambda_65dba650_operator_call {
struct TESObjectREFR;

struct Radius
{
    float radius;
};

struct Array
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase entries;
};

struct Entry
{
    TESObjectREFR* refr;
    float distance;
};

struct WorldLocation
{
    uint8_t data[0x20];
};

struct Functor
{
    void* vtable;
    BSScrapArrayAllocator* allocator;
};

extern "C" unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" void* TESObjectREFR_GetWorldLocation(void*, void*);
extern "C" float BGSWorldLocation_GetDistanceSquared(void*, void*);
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase*, const Functor*, void*, uint32_t, uint32_t, uint32_t);

class Lambda
{
public:
    int CombatGroup_lambda_65dba650_operator_call(TESObjectREFR* refr);

private:
    void* arWorldLoc;
    Radius* afRadius;
    Array* arMemberArray;
};

int Lambda::CombatGroup_lambda_65dba650_operator_call(TESObjectREFR* apMember)
{
    union
    {
        WorldLocation location;
        Functor functor;
    } scratch;

    void* worldResult = TESObjectREFR_GetWorldLocation(apMember, &scratch.location);
    float fdistanceSquared = BGSWorldLocation_GetDistanceSquared(arWorldLoc, worldResult);
    float radius = afRadius->radius;
    if (!(fdistanceSquared >= radius * radius))
    {
        Array* array = arMemberArray;
        int low = 0;
        int index = -1;
        uint32_t count = array->entries.size;
        if (count == 0)
        {
            index = low;
        }
        else
        {
            int high = (int)(count - 1);
            if (high >= 0)
            {
                while (low <= high && index == -1)
                {
                    int mid = low + ((high - low) >> 1);
                    Entry* entry = (Entry*)((uint8_t*)array->allocator.data + ((uint64_t)(uint32_t)mid << 4));
                    if (!(fdistanceSquared > entry->distance))
                    {
                        if (entry->distance > fdistanceSquared)
                            high = mid - 1;
                        else
                            index = mid;
                    }
                    else
                    {
                        low = mid + 1;
                    }
                }
            }
            if (index == -1)
            {
                index = low;
                if (index == -1)
                    return BSContainer::Continue;
            }
        }

        uint32_t capacity = array->allocator.capacity;
        void* items = array->allocator.data;
        (&scratch.functor.vtable)[0] = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        scratch.functor.allocator = &array->allocator;
        if (BSTArrayBase_InsertUninitialized(&array->entries, &scratch.functor, items, capacity, (uint32_t)index, sizeof(Entry)))
        {
            Entry* inserted = (Entry*)((uint8_t*)array->allocator.data + ((uint64_t)(uint32_t)index << 4));
            if (inserted != 0)
            {
                inserted->distance = fdistanceSquared;
                inserted->refr = apMember;
            }
        }
        return BSContainer::Continue;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_65dba650_operator_call

// @f4 0x141031d90  game/ai/combat/CombatGroup.cpp:2642
namespace ns_CombatGroup_lambda_e6dfab52_operator_call {
struct Object
{
    void** apTarget;
    void** pmember;
};

bool CombatUtilities_IsActorFightingTarget(void* target, void* source);

bool CombatGroup_lambda_e6dfab52_operator_call(Object* object, void* apMember)
{
    if (CombatUtilities_IsActorFightingTarget(apMember, *object->apTarget))
        *object->pmember = apMember;
    return *object->pmember == 0;
}
}   // namespace ns_CombatGroup_lambda_e6dfab52_operator_call

// @f4 0x141031e00  game/ai/combat/CombatGroup.cpp:2660
namespace ns_CombatGroup_lambda_4fc54297_operator_call {
struct Object
{
    void** apTarget;
    void** pmember;
};

bool CombatUtilities_IsActorEngagingTarget(void* target, void* source);

bool CombatGroup_lambda_4fc54297_operator_call(Object* object, void* apMember)
{
    if (CombatUtilities_IsActorEngagingTarget(apMember, *object->apTarget))
        *object->pmember = apMember;
    return *object->pmember == 0;
}
}   // namespace ns_CombatGroup_lambda_4fc54297_operator_call

// @f4 0x141031e60  game/ai/combat/CombatGroup.cpp:2893
// Tests whether the object behind the handle is ready.  src: reasoned name
extern "C" bool Actor_IsInCombatWithActor(void* object, void* arg2);

// Returns true when the readiness test fails.  src: reasoned name
int CombatGroup_lambda_22b9f726_operator_call(void** self, void* arMember)
{
    return !Actor_IsInCombatWithActor(*self, arMember);
}

// @f4 0x141031ea0  game/ai/combat/CombatGroup.cpp:2977
namespace ns_CombatGroup_lambda_5a3e80a7_operator_call {
struct Object
{
    void* arPoint;
    const float* afFOV;
};

bool Actor_IsPointInAimCone(void* other, void* field, float value);

int CombatGroup_lambda_5a3e80a7_operator_call(Object* object, void* apMember)
{
    return !Actor_IsPointInAimCone(apMember, object->arPoint, *object->afFOV);
}
}   // namespace ns_CombatGroup_lambda_5a3e80a7_operator_call

// @f4 0x141031ef0  game/ai/combat/CombatGroup.cpp:2987
namespace ns_CombatGroup_lambda_1bf19838_operator_call {
extern "C" bool Actor_IsPointInViewCone(void* actor, void* position, float radius);

struct CheckContext {
    void* arPoint;
    float* afFOV;
};

int CombatGroup_lambda_1bf19838_operator_call(CheckContext* context, void* apMember)
{
    return !Actor_IsPointInViewCone(apMember, context->arPoint, *context->afFOV);
}
}   // namespace ns_CombatGroup_lambda_1bf19838_operator_call

// @f4 0x141031f40  game/ai/combat/CombatGroup.cpp:2996
namespace ns_CombatGroup_lambda_6fa026e4_operator_call {
// Actor::IsPointInHeadingCone (Actor_IsPointInHeadingCone)  // src: PDB 1.10.155
char Actor_IsPointInHeadingCone(void* aActor, void* aPoint, float aAngle);

// Capture state of the CombatGroup heading-cone test lambda  // src: PDB 1.10.155
struct HeadingConeCapture
{
    void* arPoint;
    const float* afFOV;
};

// src: PDB 1.10.155 <lambda_6fa026e45f74ffd9857b89c68f14fa73>::operator()
int CombatGroup_lambda_6fa026e4_operator_call(HeadingConeCapture* aState, void* apMember)
{
    return !Actor_IsPointInHeadingCone(apMember, aState->arPoint, *aState->afFOV);
}
}   // namespace ns_CombatGroup_lambda_6fa026e4_operator_call

// @f4 0x141031f70  game/ai/combat/CombatGroup.cpp:3037
namespace ns_CombatGroup_lambda_1afd16f6_operator_call {
struct VisitedObject;

// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

void Actor_NotifyCombatStateChanged(VisitedObject* object, uint32_t count);

// Visitor that applies a count of one to every object it is shown.
struct SetFlagVisitor
{
    VisitControl CombatGroup_lambda_1afd16f6_operator_call(VisitedObject* object);
};

// Applies a count of one to the object and keeps visiting.
VisitControl SetFlagVisitor::CombatGroup_lambda_1afd16f6_operator_call(VisitedObject* apMember)
{
    Actor_NotifyCombatStateChanged(apMember, ACTOR_COMBAT_STATE_COMBAT);
    return kVisitContinue;
}
}   // namespace ns_CombatGroup_lambda_1afd16f6_operator_call

// @f4 0x141031fa0  game/ai/combat/CombatGroup.cpp:3037
namespace ns_CombatGroup_lambda_1afd16f6_helper_func_cdecl {
void Actor_NotifyCombatStateChanged(void*, int);

int CombatGroup_lambda_1afd16f6_helper_func_cdecl(void* apMember)
{
    Actor_NotifyCombatStateChanged(apMember, ACTOR_COMBAT_STATE_COMBAT);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_1afd16f6_helper_func_cdecl

// @f4 0x141031fd0  game/ai/combat/CombatGroup.cpp:3223
namespace ns_CombatGroup_lambda_9773eb97_operator_call {
void Actor_NotifyCombatStateChanged(void*, int);

int CombatGroup_lambda_9773eb97_operator_call(void* apArg1, void* apMember)
{
    Actor_NotifyCombatStateChanged(apMember, ACTOR_COMBAT_STATE_SEARCHING);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_9773eb97_operator_call

// @f4 0x141032000  game/ai/combat/CombatGroup.cpp:3223
namespace ns_CombatGroup_lambda_9773eb97_helper_func_cdecl {
void Actor_NotifyCombatStateChanged(void*, int);

int CombatGroup_lambda_9773eb97_helper_func_cdecl(void* apMember)
{
    Actor_NotifyCombatStateChanged(apMember, ACTOR_COMBAT_STATE_SEARCHING);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_9773eb97_helper_func_cdecl

// @f4 0x141032050  game/ai/combat/CombatGroup.cpp:3472
namespace ns_CombatGroup_lambda_69579594_operator_call {


struct PointQuery
{
    const BGSWorldLocation* arLocation;
    const NiPoint3* coordMult;
};

union StoredFloat
{
    uint32_t bits;
    float value;
};

struct CombatTarget
{
    uint8_t recordState[0x0c];
    uint32_t Flags;
    uint64_t key;
    BGSWorldLocation LastKnownLocation;
    uint8_t routingState[0x48];
    BGSWorldLocation LastAttackLocation;
    uint8_t cachedState[0x20];
    StoredFloat fLastKnownTimeStamp;
    StoredFloat fLastAttackTimeStamp;
};

extern float fCombatSearchLocationInvestigateDistance_uValue_str;
float BGSWorldLocation_GetModifiedDistanceSquared(const BGSWorldLocation* candidate, const BGSWorldLocation* origin, const NiPoint3* scale);

uint32_t CombatGroup_lambda_69579594_operator_call(const PointQuery* query, CombatTarget* arCombatTarget)
{
    StoredFloat firstScore;
    StoredFloat secondScore;
    firstScore.bits = arCombatTarget->fLastKnownTimeStamp.bits;
    secondScore.bits = arCombatTarget->fLastAttackTimeStamp.bits;
    const BGSWorldLocation* lastSuspectedLocation = firstScore.value > secondScore.value ? &arCombatTarget->LastKnownLocation : &arCombatTarget->LastAttackLocation;
    const float radius = fCombatSearchLocationInvestigateDistance_uValue_str;
    const float distanceSquared = BGSWorldLocation_GetModifiedDistanceSquared(lastSuspectedLocation, query->arLocation, query->coordMult);
    if (!(distanceSquared >= radius * radius))
    {
        arCombatTarget->Flags |= 0x400000;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_69579594_operator_call

// @f4 0x1410320e0  game/ai/combat/CombatGroup.cpp:3537
namespace ns_CombatGroup_lambda_abdbd35d_operator_call {
struct Arg1;
struct Object;
struct CombatSearchLocation;

struct Arg1
{
	char pad00[0x328];
	unsigned __int64 pCombatController;
};

struct Object
{
	CombatSearchLocation* searchLocation;
};

struct CombatSearchLocation
{
	char pad00[0x24];
	float fRadius;
};

unsigned char Actor_CanMove(Arg1*);
unsigned char CombatController_CheckMovement_BGSWorldLocation(unsigned __int64, CombatSearchLocation*, float);

unsigned int CombatGroup_lambda_abdbd35d_operator_call(Object* apThis, Arg1* apMember)
{
	unsigned char canMove = Actor_CanMove(apMember);
	if ((unsigned char)canMove)
	{
	unsigned __int64 u3282 = apMember->pCombatController;
	if (u3282)
	{
	unsigned __int64 v1 = canMove;
	unsigned char f242 = CombatController_CheckMovement_BGSWorldLocation(u3282, apThis->searchLocation, apThis->searchLocation->fRadius);
	unsigned __int64 v2 = f242;
	if ((unsigned char)v2)
	{
	return BSContainer::Stop;
	}
	}
	}
	return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_abdbd35d_operator_call

// @f4 0x141032140  game/ai/combat/CombatGroup.cpp:3692
namespace ns_CombatGroup_lambda_fb071d15_operator_call {
class TESFileArray;
struct ClusterMember
{
    char pad00[8];
    TESFileArray* link;         // 0x08
    float x;            // 0x10
    float y;            // 0x14
    float z;            // 0x18
};

extern float fCombatClusterDistanceMultSharedCluster_uValue_str;
extern float fCombatClusterDistanceMultDefault_uValue_str;
extern float fCombatClusterDistanceMultDoubleCluster_uValue_str;
extern float fCombatClusterDistanceMultSingleCluster_uValue_str;

float CombatGroup_lambda_fb071d15_operator_call(void* self, ClusterMember* arClusterMember1, ClusterMember* arClusterMember2)
{
    float scale;
    if (arClusterMember1->link == arClusterMember2->link)
        scale = arClusterMember1->link ? fCombatClusterDistanceMultSharedCluster_uValue_str : fCombatClusterDistanceMultDefault_uValue_str;
    else if (arClusterMember1->link && arClusterMember2->link)
        scale = fCombatClusterDistanceMultDoubleCluster_uValue_str;
    else
        scale = fCombatClusterDistanceMultSingleCluster_uValue_str;
    float dx = arClusterMember1->x - arClusterMember2->x;
    float dy = arClusterMember1->y - arClusterMember2->y;
    float dz = arClusterMember1->z - arClusterMember2->z;
    return (dy * dy + dx * dx + dz * dz) * scale * scale;
}
}   // namespace ns_CombatGroup_lambda_fb071d15_operator_call

// @f4 0x1410321d0  game/ai/combat/CombatGroup.cpp:3695
namespace ns_CombatGroup_lambda_fb071d15_helper_func_cdecl {
void CombatGroup_lambda_fb071d15_operator_call(int, void*, void*);

void CombatGroup_lambda_fb071d15_helper_func_cdecl(void* arClusterMember1, void* arClusterMember2)
{
    CombatGroup_lambda_fb071d15_operator_call(0, arClusterMember1, arClusterMember2);
}
}   // namespace ns_CombatGroup_lambda_fb071d15_helper_func_cdecl

// @f4 0x1410321f0  game/ai/combat/CombatGroup.cpp:3695
namespace ns_CombatGroup_lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember {
// CombatGroup_lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember: returns the address of CombatGroup_lambda_fb071d15_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void CombatGroup_lambda_fb071d15_helper_func_cdecl();
void* CombatGroup_lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember(void* self) { return (void*)&CombatGroup_lambda_fb071d15_helper_func_cdecl; }
}   // namespace ns_CombatGroup_lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember

// @f4 0x141032200  game/ai/combat/CombatGroup.cpp:3698
namespace ns_CombatGroup_lambda_84f4f54c_operator_call {
// A plain element of the array.
struct Element {
    uint64_t unk00;
};

// An array of plain elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Destroys the elements and keeps the storage.
    void clear()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            size = 0;
        }
    }
};

struct CombatCluster {
    uint64_t unk00;
    uint64_t unk08;
    ElementArray MemberArray;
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
    float fHeading;
};

struct EntryResetter {
    uint32_t CombatGroup_lambda_84f4f54c_operator_call(CombatCluster* entry);
};

// Resets an entry: empties its item array and puts its best distance back to the largest float. Always returns 1
// so the walk goes on.
uint32_t EntryResetter::CombatGroup_lambda_84f4f54c_operator_call(CombatCluster* arCluster)
{
    arCluster->MemberArray.clear();
    arCluster->fHeading = FLT_MAX;
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_84f4f54c_operator_call

// @f4 0x141032230  game/ai/combat/CombatGroup.cpp:3698
namespace ns_CombatGroup_lambda_84f4f54c_helper_func_cdecl {
// src: reasoned name. Conditional counter reset, always a float reset, return 1.
struct CombatCluster
{
    char pad00[0x10];     // 0
    void* MemberArray_pBuffer;        // 0x10
    char pad18[8];        // 0x18
    int MemberArray_iSize;          // 0x20
    char pad24[0x6c];     // 0x24
    volatile float fHeading;  // 0x90 - volatile member pins store order
};

int CombatGroup_lambda_84f4f54c_helper_func_cdecl(CombatCluster* arCluster)
{
    if (arCluster->MemberArray_pBuffer)
        arCluster->MemberArray_iSize = 0;
    arCluster->fHeading = 3.4028234663852886e38f;
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_84f4f54c_helper_func_cdecl

// @f4 0x141032260  game/ai/combat/CombatGroup.cpp:3698
// CombatGroup_lambda_84f4f54c_operator_enum_BSContainer_ForEachResult_cdecl_CombatCluster_ptr64: returns the address of CombatGroup_lambda_84f4f54c_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void CombatGroup_lambda_84f4f54c_helper_func_cdecl();
void* CombatGroup_lambda_84f4f54c_operator_enum_BSContainer_ForEachResult_cdecl_CombatCluster_ptr64(void* self) { return (void*)&CombatGroup_lambda_84f4f54c_helper_func_cdecl; }

// @f4 0x141032270  game/ai/combat/CombatGroup.cpp:3764
namespace ns_CombatGroup_lambda_985c6bee_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* memberDataArray;
    void* __this;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatGroup_lambda_985c6bee_ctor(PairB220* self, void* _MemberDataArray, void* _This)
{
    self->memberDataArray = _MemberDataArray;
    self->__this = _This;
    return self;
}
}   // namespace ns_CombatGroup_lambda_985c6bee_ctor

// @f4 0x141032290  game/ai/combat/CombatGroup.cpp:3764
namespace ns_CombatGroup_lambda_985c6bee_operator_call {
// src: PC_PDB_2019 0x141032290

class Actor;
class CombatMember;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_uiRefCount;
};

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    bool IsFleeing();
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p) {
        if (m_pObject) _InterlockedIncrement(&m_pObject->m_refObject.m_refCount);
    }
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject) {
        if (m_pObject) _InterlockedIncrement(&m_pObject->m_refObject.m_refCount);
    }
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <unsigned B, unsigned S>
class BSUntypedPointerHandle {
public:
    unsigned int bits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    H h;
};


template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

template <class T>
class CombatHandlePtr {
public:
    T* spObject;
    T* pObject;
    CombatHandlePtr(T* p) throw() : spObject(p), pObject(p) {}
    CombatHandlePtr(const CombatHandlePtr& o) throw() : spObject(o.spObject), pObject(o.pObject) {}
};

class CombatMember {
public:
    BSPointerHandle<Actor> hActor;
};

struct CombatStrengthActorData {
    char pad[0x10];
    float fHealth;
    char pad2[0x4];
};

template <class T, class Allocator>
class BSTArray {
public:
    void* pScrapHeap;
    T* data;
    uint32_t capacity;
    uint32_t size;

    template <class A1, class A2>
    unsigned int Add(A1 a1, A2 a2);
};

class CombatGroup {
public:
    char pad[0x80];
    float fMemberTotalHealth;
};

struct LambdaState {
    BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>* memberDataArray;
    CombatGroup* __this;
};

// src: PC_PDB_2019 0x141032290
int CombatGroup_lambda_985c6bee_operator_call(LambdaState* aState, CombatMember* arMember)
{
    BSPointerHandle<Actor> handle = arMember->hActor;
    NiPointer<Actor> spmember;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spmember);
    Actor* member = spmember.m_pObject;
    if (member) {
        if (!member->IsFleeing()) {
            _InterlockedIncrement(&member->m_refObject.m_uiRefCount);
            member = spmember.m_pObject;
            unsigned int idx = aState->memberDataArray->Add<CombatMember*, CombatHandlePtr<Actor> >(
                arMember, CombatHandlePtr<Actor>(member));
            aState->__this->fMemberTotalHealth += aState->memberDataArray->data[idx].fHealth;
        }
        releaseActor(member);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_985c6bee_operator_call

// @f4 0x141032380  game/ai/combat/CombatGroup.cpp:3765
namespace ns_CombatGroup_lambda_23519efa_operator_call {
struct BSScrapArray_CombatStrengthActorData { char pad00[0x8]; void* pBuffer; };   // the members used here
struct CombatGroup { char pad00[0x8c]; float fTargetTotalHealth; };   // the members used here
struct lambda_23519efa { BSScrapArray_CombatStrengthActorData* targetDataArray; CombatGroup* __this; };   // the members used here

typedef uint64_t code_t(...);

uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint64_t, uint64_t);
unsigned char Actor_IsFleeing(uint64_t);
uint32_t BSTArray_Add_CombatTarget(int64_t a1, uint64_t a2, int64_t* __restrict a3);

int CombatGroup_lambda_23519efa_operator_call(lambda_23519efa* self, layout::CombatTarget* arTarget)
{
    uint64_t l6;
    int i2;
    unsigned char c4;
    uint32_t h10[2];
    uint32_t u5;
    uint64_t sptarget[2];
    int64_t s18[2];

    h10[0] = static_cast<int32_t>(arTarget->hActor.iBits);
    sptarget[0] = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint64_t)(h10), (uint64_t)(sptarget));
    l6 = sptarget[0];
    if (0 != sptarget[0]) {
        c4 = Actor_IsFleeing(sptarget[0]);
        if (c4 == 0) {
            _InterlockedIncrement((long*)(0x28u + l6));
            l6 = sptarget[0];
            s18[0] = l6;
            s18[1] = l6;
            u5 = BSTArray_Add_CombatTarget(reinterpret_cast<int64_t>(self->targetDataArray), (uint64_t)(arTarget), s18);
            self->__this->fTargetTotalHealth = *(float*)(reinterpret_cast<int64_t>(self->targetDataArray->pBuffer) + 0x10 + (uint64_t)u5 * 0x18) +
                self->__this->fTargetTotalHealth;
        }
        int64_t* sub90 = (int64_t*)(0x20 + l6);
        i2 = _InterlockedExchangeAdd((long*)(1 + sub90), -0x1);
        if (0 == (i2 - 1U & 0x3ff)) {
            (**(code_t**)(*sub90 + 8))(sub90);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_23519efa_operator_call

// @f4 0x141032460  game/ai/combat/CombatGroup.cpp:3820
namespace ns_CombatGroup_lambda_fdf37047_operator_call {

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


namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};


// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool IsFleeing() throw();
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class CombatHandlePtr_Actor
{
public:
    explicit CombatHandlePtr_Actor(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spObject);
        pObject = spObject;
    }
    operator Actor*() const { return pObject; }
    Actor* operator->() const { return pObject; }

    NiPointer<Actor> spObject;
    Actor* pObject;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first, then its two strength values; field names assumed)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    float fWeightedDPS;    // 0x04
    float fCombatStrength;    // 0x08
    char cData0C[0x0c];
};

// src: PC_PDB_2019 (CombatGroup: the group's strengths at 0x84 and 0x88; field names assumed)
class CombatGroup
{
public:
    char cData00[0x84];
    float fMemberWeightedDPS;    // 0x84
    float fMemberCombatStrength;    // 0x88
};

// The functor that adds the strength of every member that is not fleeing to the group's.
struct AddMemberStrengthFunctor
{
    BSContainer::ForEachResult CombatGroup_lambda_fdf37047_operator_call(CombatMember& arMember) const;

    CombatGroup* __this;
};

// src: reasoned from the code 0x141032460
BSContainer::ForEachResult AddMemberStrengthFunctor::CombatGroup_lambda_fdf37047_operator_call(CombatMember& arCombatMember) const
{
    CombatHandlePtr_Actor spmember(arCombatMember.hActor);
    if (spmember && !spmember->IsFleeing())
    {
        __this->fMemberWeightedDPS += arCombatMember.fWeightedDPS;
        __this->fMemberCombatStrength += arCombatMember.fCombatStrength;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_fdf37047_operator_call

// @f4 0x141032520  game/ai/combat/CombatGroup.cpp:3824
namespace ns_CombatGroup_lambda_3ae5a63b_operator_call {
// src: PC_PDB_2019 0x141032520

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_uiRefCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int iBits; };
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    bool Actor_IsFleeing(Actor* aThis);
}
struct LambdaState { Actor* m_pActor; };
struct CombatTarget {
    BSPointerHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
};

// src: PC_PDB_2019 0x141032520
int CombatGroup_lambda_3ae5a63b_operator_call(LambdaState* aState, CombatTarget const* arCombatTarget)
{
    BSPointerHandle handle = arCombatTarget->hActor;
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, sptarget);
    Actor* target = sptarget.m_pObject;
    if (target) {
        if (!Actor_IsFleeing(target)) {
            aState->m_pActor->m_f0x90 += arCombatTarget->fWeightedDPS;
            aState->m_pActor->m_f0x94 += arCombatTarget->fCombatStrength;
        }
        releaseActor(target);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_3ae5a63b_operator_call

// @f4 0x1410325e0  game/ai/combat/CombatGroup.cpp:3971
namespace ns_CombatGroup_lambda_9bc4a40e_operator_call {
class CombatSearchLocation
{
public:
    float GetScore() const;
    bool QFlag0() const { return (ucFlags & 1) != 0; }
    char pad00[0x18];
    uint32_t hActor;
    int32_t eType;
    char pad20[8];
    unsigned char ucFlags;
};

extern Setting* pCombatSearchLocationScoreArray[];    // pCombatSearchLocationScoreArray
extern Setting* pCombatSearchLocationPriorityScoreArray[4];   // pCombatSearchLocationPriorityScoreArray

inline int GetScorePriority(float afScore)
{
    for (int i = 3; i > 0; --i)
        if (afScore >= pCombatSearchLocationPriorityScoreArray[i]->uValue.f) return i;
    return 0;
}

struct TargetRef { uint32_t uiID; };

// The lambda's closure: one capture by reference.
struct Lambda
{
    bool CombatGroup_lambda_9bc4a40e_operator_call(const CombatSearchLocation& arLocation) const;
    const TargetRef* const& rpTarget;
};

// src: PC_PDB_2019 0x1410325e0 (<lambda_9bc4a40ed05a0dbc34cb7b94248a7f3b>::operator())
bool Lambda::CombatGroup_lambda_9bc4a40e_operator_call(const CombatSearchLocation& arSearchLoc) const
{
    return arSearchLoc.hActor == rpTarget->uiID && GetScorePriority(pCombatSearchLocationScoreArray[arSearchLoc.eType]->uValue.f) >= 2 && !arSearchLoc.QFlag0() && arSearchLoc.GetScore() > 0.0f;
}
}   // namespace ns_CombatGroup_lambda_9bc4a40e_operator_call

// @f4 0x141032680  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatGroup_lambda_5f4fc898_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatGroup_lambda_5f4fc898_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatGroup_lambda_5f4fc898_operator_call

// @f4 0x141032700  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatGroup_lambda_a5113836_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatGroup_lambda_a5113836_operator_call(unsigned int* apValue, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
	if (aHandle->pEntry)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, aHandle->pEntry, *apValue);
	return false;
}
}   // namespace ns_CombatGroup_lambda_a5113836_operator_call

// @f4 0x1410327b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatGroup_lambda_85c2f696_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatGroup_lambda_85c2f696_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatGroup_lambda_85c2f696_operator_call

// @f4 0x1410327d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatGroup_lambda_85c2f696_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatGroup_lambda_85c2f696_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatGroup_lambda_85c2f696_helper_func_cdecl

// @f4 0x141032820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatGroup_lambda_c48bc45f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatGroup_lambda_c48bc45f_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatGroup_lambda_c48bc45f_operator_call

// @f4 0x141032870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatGroup_lambda_c48bc45f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatGroup_lambda_c48bc45f_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatGroup_lambda_c48bc45f_helper_func_cdecl

// @f4 0x1410328f0  game/ai/AIProcess.h:1441
namespace ns_CombatGroup_lambda_705eaaba_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatGroup_lambda_705eaaba_operator_call(const EntryFilter* self, const void* const* arEquippedItem)
{
    const void* incoming = *arEquippedItem;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_705eaaba_operator_call

// @f4 0x141032930  game/ai/AIProcess.h:1453
namespace ns_CombatGroup_lambda_d556d82b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatGroup_lambda_d556d82b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_d556d82b_operator_call

// @f4 0x141032960  game/ai/combat/CombatGroup.h:284
namespace ns_CombatGroup_lambda_71bcb00b_operator_call {
typedef uint64_t code_t(...);

struct Object;
struct CombatHandlePtr_Actor;

struct Object
{
    void* clusterHeadingVector; // +0x0
};

struct CombatHandlePtr_Actor
{
    void* spObject; // +0x0
    void* reserved; // +0x8
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
int32_t CombatGroup_lambda_670f9290_operator_call(void*, void*);

int32_t CombatGroup_lambda_71bcb00b_operator_call(Object** self, layout::BSPointerHandle_Actor* ahMember)
{
    uint32_t handle;
    CombatHandlePtr_Actor spmember;
    handle = (uint32_t)ahMember->iBits;
    spmember.spObject = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmember);
    void* smartPtr = spmember.spObject;
    int32_t result;
    if (smartPtr != 0)
    {
        result = CombatGroup_lambda_670f9290_operator_call(*self, smartPtr);
        uint8_t* sub = (uint8_t*)smartPtr + 0x20;
        long oldCount = _InterlockedExchangeAdd((long*)(sub + 8), -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            code_t** vtable = *(code_t***)sub;
            vtable[1](sub);
        }
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_CombatGroup_lambda_71bcb00b_operator_call

// @f4 0x141032af0  game/ai/AIProcess.h:1441
namespace ns_CombatGroup_lambda_7439c57c_operator_call {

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

uint32_t CombatGroup_lambda_7439c57c_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_CombatGroup_lambda_7439c57c_operator_call

// @f4 0x141032b40  game/ai/combat/CombatBlackboard.inl:423
namespace ns_CombatGroup_lambda_9fd29d7d_operator_call {
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(void* apThis, void* apA, void* apB);

int CombatGroup_lambda_9fd29d7d_operator_call(char** apThis, void* arData)
{
	BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(*apThis + 8, arData, arData);
	return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_lambda_9fd29d7d_operator_call

// @f4 0x141032c00  bscore/BSScrapArray.inl:62
namespace ns_BSScrapArray_unsigned_int_ctor_CombatGroup {
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_CombatGroup(void* apThis);

void* BSScrapArray_unsigned_int_ctor_CombatGroup(void* apThis)
{
	BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_CombatGroup(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_CombatGroup

// @f4 0x141032c20  bscore/BSTArray.inl:89
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_CombatGroup {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Scrap-heap array of 4-byte values.
struct ScrapValueArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapValueArray* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_CombatGroup(uint32_t reserveCount, uint32_t fillCount, uint32_t value);
    void BSTArray_unsigned_int_BSScrapArrayAllocator_AddN(const uint32_t& value, uint32_t count);
};

// Constructs an empty array, reserves room for reserveCount values and, if that worked, appends fillCount copies of value.
ScrapValueArray* ScrapValueArray::BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_CombatGroup(uint32_t aiReserveSize, uint32_t aiInitialSize, uint32_t aP0)
{
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(uint32_t)))
        BSTArray_unsigned_int_BSScrapArrayAllocator_AddN(aP0, aiInitialSize);
    return this;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_CombatGroup

// @f4 0x141032cb0  bscore/BSScrapArray.inl:62
void BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup(void* apThis);

void* BSScrapArray_float_ctor_CombatGroup(void* apThis)
{
	BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup(apThis);
	return apThis;
}

// @f4 0x141032cd0  bscore/BSTArray.inl:89
namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup {
// A scrap-heap array of floats: the allocator followed by the element count.  src: PDB 1.10.155
struct ScrapFloatArray : BSScrapArrayAllocator
{
    BSTArrayBase base;  // 0x18
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t reserveSize, uint32_t itemSize);
extern "C" void BSTArray_float_BSScrapArrayAllocator_AddN(ScrapFloatArray* array, const float* item, uint32_t count);

// Constructor of BSTArray<float, BSScrapArrayAllocator>  // src: PDB 1.10.155
// Reserves aiReserveSize slots, then fills aiInitialSize of them with aP0.
ScrapFloatArray* __fastcall BSTArrayScrapFloatCtor(ScrapFloatArray* self, uint32_t aiReserveSize, uint32_t aiInitialSize, float aP0)
{
    self->heap = nullptr;
    self->data = nullptr;
    self->capacity = 0;
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    if (BSTArrayBase_InitialReserve(&self->base, &functor, aiReserveSize, 4))
        BSTArray_float_BSScrapArrayAllocator_AddN(self, &aP0, aiInitialSize);
    return self;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup

// @f4 0x141032d60  bscore/BSTObjectArena.h:220
extern "C" void* BSTObjectArena_Reserve_BSTTuple3(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t Size;
};

extern "C" uint32_t BSTObjectArena_Add_BSTTuple3(Cls* self, uint32_t aP0, uint32_t aP1, float aP2)
{
    void* p = BSTObjectArena_Reserve_BSTTuple3(self);
    if (p != nullptr) {
        *reinterpret_cast<float*>(static_cast<uint8_t*>(p) + 8) = aP2;
        *reinterpret_cast<uint32_t*>(p) = aP0;
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(p) + 4) = aP1;
    }
    return self->Size - 1;
}

// @f4 0x141032db0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_float_BGSWorldLocation {


// src: PC_PDB_2019 0x141032db0
template <class First, class Second>
struct BSTTuple {
    BSTTuple(const First& first, const Second& second) : first(first), second(second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 0x141032db0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);
};

// src: PC_PDB_2019 0x141032db0
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Add<float, BGSWorldLocation>(
    float first, BGSWorldLocation second)
{
    typedef BSTTuple<float, BGSWorldLocation> Entry;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const unsigned int iindex = AddUninitialized(allocator, this->capacity, sizeof(Entry));
    if (iindex != static_cast<unsigned int>(-1)) {
        const BGSWorldLocation location(second);
        new (static_cast<Entry*>(this->data) + iindex) Entry(first, location);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSTTuple_float_BGSWorldLocation

// @f4 0x141032e40  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_Actor_CombatMember {
// A two-pointer entry returned by the lookup below.
struct PairEntry
{
    void* first;
    void* second;
};

// The container: an entry count sits at 0x38.
class BSTObjectArena
{
public:
    unsigned long long pScrapHeap;
    unsigned long long pHead;
    unsigned long long ppTail;
    unsigned long long pCurr;
    unsigned long long pAvail;
    unsigned long long pCurrAddPos;
    unsigned long long pCurrHeadPos;
    int Size;
};

void* BSTObjectArena_Reserve_CombatMember(BSTObjectArena* self, void* first, void* second);

// src: reasoned name (reserves an entry and stores the pair in it, then reports
// how many entries are left).
int BSTObjectArena_Add_CombatMember(BSTObjectArena* self, void* aP0, void* aP1)
{
    PairEntry* entry = (PairEntry*)BSTObjectArena_Reserve_CombatMember(self, aP0, aP1);
    if (entry)
    {
        entry->first = aP0;
        entry->second = aP1;
    }
    return self->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_Actor_CombatMember

// @f4 0x141032e80  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Add_CombatCluster {
struct CombatCluster {
    void* field_00;
    unsigned int m_uiRefCount;
};

struct RefPointer {
    RefPointer(CombatCluster* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    CombatCluster* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Add_CombatCluster(RefArray* array, CombatCluster* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Add_CombatCluster

// @f4 0x141032ef0  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_ClusterMember {
struct NiPoint4 {
    union {
        __m128 v;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };

    NiPoint4(const NiPoint4& other) : v(other.v) {}
};

// One queued entry: two object pointers and a location.
struct LocationEntry {
    void* first;
    void* second;
    NiPoint3 location;

    LocationEntry(void* a, void* b, const NiPoint4& point) : first(a), second(b)
    {
        location.x = point.x;
        location.y = point.y;
        location.z = point.z;
    }
};

struct LocationEntryScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t Add(void* first, void* second, const NiPoint4& point);
};

// src: reasoned name (BSScrapArray emplace_back: appends one slot, builds the entry in it and returns its index)
uint32_t LocationEntryScrapArray::Add(void* aP0, void* aP1, const NiPoint4& aP2)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    uint32_t iindex = base.AddUninitialized(functor, allocator.capacity, sizeof(LocationEntry));
    if (iindex != 0xFFFFFFFF) {
        NiPoint4 location = aP2;
        new (static_cast<LocationEntry*>(allocator.data) + iindex) LocationEntry(aP0, aP1, location);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_ClusterMember

// @f4 0x141033280  game/ai/combat/CombatBlackboard.inl:204

struct WriteLockScope
{
    BSReadWriteLock* lock;
};

struct RegisteredItem
{
    uint32_t iBits;
};

struct ItemTable
{
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(const uint32_t& key, RegisteredItem* item);
};

struct ItemGroup
{
    void* unk00;
    ItemTable items;
};

struct ItemRegistry
{
    uint8_t unk00[0x40];
    BSReadWriteLock Lock;

    ItemGroup* CombatBlackboard_GetData_Actor(const void* owner);
    void CombatBlackboard_Add_Actor(const void* owner, RegisteredItem* item);
};

void ItemRegistry::CombatBlackboard_Add_Actor(const void* owner, RegisteredItem* item)
{
    WriteLockScope scope = { &Lock };
    scope.lock->LockForWrite();
    CombatBlackboard_GetData_Actor(owner)->items.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(item->iBits, item);
    if (scope.lock)
        scope.lock->UnlockWrite();
}

// @f4 0x1410333c0  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_CombatHandlePtr {
inline void* operator new(size_t, void* p) throw() { return p; }
inline void operator delete(void*, void*) throw() {}

struct BSTObjectArenaScrapAlloc;


template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    operator T*() const throw() {
        return pObject;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple() throw() {}
    BSTTuple(T1 const& a_first, T2 const& a_second) throw() : first(a_first), second(a_second) {}
};

template <class T, class Allocator, int PageSize>
class BSTObjectArena {
private:
    void* Reserve();

public:
    char m_pad[0x38];
    unsigned int m_uiCount;

    template <class T1, class T2>
    unsigned int Add(T1 aP0, T2 aP1) throw();
};

// src: PC_PDB_2019 0x1410333c0
template <class T, class Allocator, int PageSize>
template <class T1, class T2>
unsigned int BSTObjectArena<T, Allocator, PageSize>::Add(T1 aP0, T2 aP1) throw()
{
    T* item = (T*)Reserve();
    if (item) {
        new (item) T(aP0, aP1);
    }
    return m_uiCount - 1;
}

template unsigned int BSTObjectArena<BSTTuple<Actor*, CombatMember*>, BSTObjectArenaScrapAlloc, 32>::Add<CombatHandlePtr<Actor>, CombatMember*>(CombatHandlePtr<Actor>, CombatMember*) throw();
}   // namespace ns_BSTObjectArena_Add_CombatHandlePtr

// @f4 0x141033430  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_NiPoint3A {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* base, void* functor, uint32_t capacity, uint32_t itemSize);

class Object
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

struct Object2
{
    float x;
    float y;
    float z;
};

struct ScrapPointArray : Object, BSTArrayBase
{
};

struct Functor
{
    void** vptr;
    Object* allocator;
};

uint32_t BSTArray_NiPoint3_BSScrapArrayAllocator_Add_NiPoint3A(ScrapPointArray* array, const __m128& aP0)
{
    void** vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    const uint32_t available = array->capacity;
    Functor functor;
    functor.allocator = array;
    functor.vptr = vtable;
    const uint32_t iindex = BSTArrayBase_AddUninitialized(array, &functor, available, sizeof(Object2));
    if (iindex != uint32_t(-1))
    {
        __m128 temp = aP0;
        Object2* slot = reinterpret_cast<Object2*>(array->elements) + iindex;
        if (slot)
        {
            slot->x = temp.m128_f32[0];
            slot->y = temp.m128_f32[1];
            slot->z = temp.m128_f32[2];
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_Add_NiPoint3A

// @f4 0x141033610  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSWorldLocation {
uint32_t ArrayPartitionRecursive_BGSWorldLocation(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BGSWorldLocation(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivotPosition = ArrayPartitionRecursive_BGSWorldLocation(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivotPosition != 0)
                ArrayQuickSortRecursive_BGSWorldLocation(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
            if (pivotPosition >= arArray->count - 1)
                break;
            aiLowIndex = pivotPosition + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSWorldLocation

// @f4 0x1410336c0  game/ai/combat/CombatUtilities.h:209
float CombatUtilities_CalculateDistanceSquared_TESObjectREFR(uint64_t, uint64_t);

uint64_t CombatUtilities_CheckDistance_Actor_Actor(uint64_t arg1, uint64_t arArg1, uint64_t arArg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arArg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arArg1);
    const float callResult1 = CombatUtilities_CalculateDistanceSquared_TESObjectREFR(value2, value1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0;
    *reinterpret_cast<float*>(arg1) = callResult1;
    return arg1;
}

// @f4 0x1410336f0  game/ai/combat/CombatUtilities.h:209
extern "C" {
    float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(void* param1, void* param2);
}

struct TargetObject {
    float fDistanceSquared;
    float fOffsetDistance;
};

void* CombatUtilities_CheckDistance_Actor_BGSWorldLocation(TargetObject* self, void* param_rdx, void* arArg2) {
    void* param_rax = *(void**)param_rdx;
    float result_xmm0 = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(param_rax, arArg2);
    self->fOffsetDistance = 0;
    self->fDistanceSquared = result_xmm0;
    return self;
}

// @f4 0x141033720  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_Actor_float {
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<Actor*, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141033720
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* ploc = static_cast<Entry*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_Actor_float

// @f4 0x141033830  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_CombatSearchLocation {
// src: PC_PDB_2019 0x141033830
// BSTArray<CombatSearchLocation,BSTArrayHeapAllocator>::ConstructItems<CombatSearchLocation const&>
// (Game/AI/Combat/CombatGroup.cpp)


template <class T>
struct CombatFlagsT {
    T value;
};

class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    unsigned int hActor;
    int eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int> Flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructItems<const CombatSearchLocation&>(unsigned int, unsigned int, const CombatSearchLocation&);
}   // namespace ns_BSTArray_ConstructItems_CombatSearchLocation

// @f4 0x141033a00  bscore/BSTArray.inl:1352
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructItems_CombatTarget {
// src: PC_PDB_2019 0x141033a00
// BSTArray<CombatTarget,BSTArrayHeapAllocator>::ConstructItems<CombatTarget const&>
// (Game/AI/Combat/CombatGroup.cpp)


struct BSPointerHandle_Actor {
    unsigned int iBits;
    BSPointerHandle_Actor() {}
    BSPointerHandle_Actor(const BSPointerHandle_Actor& o) : iBits(o.iBits) {}
};

template <class T>
struct CombatFlagsT {
    T value;
};

class CombatActor {
public:
    BSPointerHandle_Actor hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int> Flags;
};

class CombatTarget : public CombatActor {
public:
    int DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle_Actor hDetectingMember;
    unsigned short usAttackerCount;

    CombatTarget(const CombatTarget& o)
        : CombatActor(o), DetectionLevel(o.DetectionLevel), fStealthPoints(o.fStealthPoints),
          LastKnownLocation(o.LastKnownLocation), LastDetectedLocation(o.LastDetectedLocation),
          LastSeenLocation(o.LastSeenLocation), LastVisibleLocation(o.LastVisibleLocation),
          LastAttackLocation(o.LastAttackLocation), LastDetectedEventLocation(o.LastDetectedEventLocation),
          fLastSeenTimeStamp(o.fLastSeenTimeStamp), fLastDetectedTimeStamp(o.fLastDetectedTimeStamp),
          fLastKnownTimeStamp(o.fLastKnownTimeStamp), fLastAttackTimeStamp(o.fLastAttackTimeStamp),
          fLastDetectedEventTimeStamp(o.fLastDetectedEventTimeStamp), fSuspectedTimeStamp(o.fSuspectedTimeStamp),
          fLostTimeStamp(o.fLostTimeStamp), hDetectingMember(o.hDetectingMember),
          usAttackerCount(o.usAttackerCount)
    {
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructItems<const CombatTarget&>(unsigned int, unsigned int, const CombatTarget&);
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructItems_CombatTarget

// @f4 0x141033bb0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_float_BGSWorldLocation {


template<class A, class B> struct BSTTuple {
    A first;
    B second;
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1);
};

template<class T, class Allocator>
template<class A, class B>
// src: PC_PDB_2019 0x141033bb0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1)
{
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) T(aP0, aP1);
}

template void BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, float, BGSWorldLocation);
}   // namespace ns_BSTArray_ConstructItems_float_BGSWorldLocation

// @f4 0x141033cd0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_NiPointer_CombatCluster {
// src: reasoned name
struct CombatCluster
{
    uint8_t m_auGap00[8];
    long    m_uiRefCount;  // 0x08
};

// src: reasoned name
struct BSTArray_NiPointer_CombatCluster
{
    CombatCluster** pBuffer;  // 0x00
};

// src: reasoned name — fills a range with a referenced value.
void BSTArray_ConstructItems_CombatCluster(BSTArray_NiPointer_CombatCluster* self, uint32_t aiStartIndex, uint32_t aiCount, CombatCluster* aP0)
{
    CombatCluster** p = self->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (p)
        {
            *p = aP0;
            if (aP0)
                _InterlockedIncrement(&aP0->m_uiRefCount);
        }
        ++p;
    }
}
}   // namespace ns_BSTArray_ConstructItems_NiPointer_CombatCluster

// @f4 0x141033d00  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_ClusterMember {
class CombatCluster;
class __declspec(align(16)) NiPoint3A {
public:
    float x, y, z;
    NiPoint3A(const NiPoint3A& p) : x(p.x), y(p.y), z(p.z) {}
};
struct ClusterMember {
    CombatMember* member;
    const CombatCluster* cluster;
    NiPoint3A position;
    ClusterMember(CombatMember* m, const CombatCluster* c, const NiPoint3A& p)
        : member(m), cluster(c), position(p) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A, class B, class C>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2);
};

template<class T, class Allocator>
template<class A, class B, class C>
// src: PC_PDB_2019 0x141033d00
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex, unsigned aiCount, A aP0, B aP1, C aP2)
{
    T* ploc = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) T(aP0, aP1, aP2);
}

template void BSTArray<ClusterMember, BSScrapArrayAllocator>::ConstructItems(
    unsigned, unsigned, CombatMember*, const CombatCluster*, NiPoint3A);
}   // namespace ns_BSTArray_ConstructItems_ClusterMember

// @f4 0x141033f60  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_CombatSearchDoor {
class TESFileArray;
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
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > DoorPtr;
struct CombatSearchDoor {
    unsigned doorHandle, linkedDoorHandle;
    unsigned short state;
    unsigned char flags;
    void CombatSearchDoor_ctor(TESObjectREFR*, TESObjectREFR*) throw();
    CombatSearchDoor(TESObjectREFR* door, const DoorPtr& linkedDoor) {
        CombatSearchDoor_ctor(door, linkedDoor.ptr);
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};
template<> template<>
// src: PC_PDB_2019 0x141033f60
void BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::ConstructItems<TESObjectREFR*, DoorPtr>(
    unsigned aiStartIndex, unsigned aiCount, TESObjectREFR* aP0, DoorPtr aP1) {
    CombatSearchDoor* ploc = static_cast<CombatSearchDoor*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) CombatSearchDoor(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_CombatSearchDoor

// @f4 0x141034050  bscore/BSTArray.inl:1352
namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ConstructItems_NiPoint3A {


class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    NiPoint3* data;             // 0x08
    uint32_t capacity;          // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x141034050
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = this->data + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<NiPoint3, BSScrapArrayAllocator>::ConstructItems<NiPoint3A>(uint32_t, uint32_t, NiPoint3A);
}   // namespace ns_BSTArray_NiPoint3_BSScrapArrayAllocator_ConstructItems_NiPoint3A

// @f4 0x141034140  bscore/bstset.h:107
namespace ns_BSTSetBase_CopyTo_Actor {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct BSTSetBase {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t pad18[0x10];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor(void* left, void* right);
void BSTScatterTableBase_ForEachImpl_Actor_CopyValues(void* target, void* context);

void BSTSetBase_CopyTo_Actor(BSTSetBase* holder, BSTSetBase* other)
{
    if (holder == other)
        return;

    Entry* entry = other->pTable;
    if (entry != 0) {
        uint32_t remaining = other->uiSize;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->uiSize = 0;
    }

    uint32_t total = other->uiSize;
    other->uiFree = total;
    other->uiLastFree = total;

    BSTSetBase* source = other;
    BSTSetBase** slot = &source;
    BSTScatterTableBase_ForEachImpl_Actor_CopyValues(&holder->field08, &slot);
}
}   // namespace ns_BSTSetBase_CopyTo_Actor

// @f4 0x1410341e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatSearchDoor {
struct CombatSearchDoor
{
    CombatSearchDoor& operator=(const CombatSearchDoor& arOther)
    {
        unk00 = arOther.unk00;
        unk04 = arOther.unk04;
        unk08 = arOther.unk08;
        unk09 = arOther.unk09;
        unk0A = arOther.unk0A;
        return *this;
    }

    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x1410341e0
template <>
template <>
bool BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>::CopyTo<CombatSearchDoor, BSTArrayHeapAllocator>(BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(CombatSearchDoor)))
        {
            const uint32_t originalSize = arDestArray.size;
            uint32_t uiIndex = 0;
            for (auto& rItem : *this)
            {
                if (uiIndex < originalSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_CombatSearchDoor

// @f4 0x141034380  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_Actor {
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

// An item of the array: one 32-bit value.
struct Unknown_Item {
    Unknown_Item(const Unknown_Item& other) : value(other.value) {}
    Unknown_Item& operator=(const Unknown_Item& other)
    {
        value = other.value;
        return *this;
    }

    uint32_t value;
};

// A BSTArray of 32-bit values on the heap allocator.
class Unknown {
public:
    Unknown_Iterator<const Unknown_Item> begin() const
    {
        const Unknown_Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<const Unknown_Item>(first);
    }
    Unknown_Iterator<const Unknown_Item> end() const
    {
        const Unknown_Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<const Unknown_Item>(last);
    }

    Unknown_Item* Data() const { return static_cast<Unknown_Item*>(allocator.data); }
    Unknown_Item& operator[](uint32_t index) const { return Data()[index]; }

    void BSTArray_SetSize_Actor(uint32_t count);

    void Push(const Unknown_Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown_Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool BSTArray_CopyTo_Actor(const Unknown& source, Unknown& arDestArray)
{
    if (arDestArray.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            arDestArray[i++] = item;
        }
        arDestArray.BSTArray_SetSize_Actor(source.base.size);
        return true;
    }
    if (arDestArray.allocator.capacity < source.base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &arDestArray.allocator;
        bool grown = BSTArrayBase_SetAllocSize(&arDestArray.base, functor, arDestArray.allocator.capacity, source.base.size, 4);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t originalSize = arDestArray.base.size;
    for (auto& item : source) {
        if (i < originalSize) {
            arDestArray[i++] = item;
        } else {
            arDestArray.Push(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_Actor

// @f4 0x141034510  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_CombatSearchLocation {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);


// A position in a worldspace or cell.  src: PC_PDB_2019 (BGSWorldLocation layout)

// A place a combat group searches.  src: PC_PDB_2019 (CombatSearchLocation layout)
struct CombatSearchLocation {
    BGSWorldLocation WorldLoc;
    uint32_t hActor;
    int32_t eType;
    float fTimeStamp;
    float fRadius;
    int32_t Flags;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const CombatSearchLocation* item) : item(item) {}
    const CombatSearchLocation& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const CombatSearchLocation* item;
};

class Unknown_Array;

// CombatSearchLocationArray::SetSize and BSTArray<CombatSearchLocation>::ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);
void BSTArray_ConstructItems_CombatSearchLocation(Unknown_Array* array, uint32_t index, uint32_t count, const CombatSearchLocation& item);

// A BSTArray<CombatSearchLocation> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        const CombatSearchLocation* first = nullptr;
        if (size) {
            first = static_cast<const CombatSearchLocation*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const CombatSearchLocation* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const CombatSearchLocation*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    CombatSearchLocation& operator[](uint32_t index) { return static_cast<CombatSearchLocation*>(data)[index]; }

    // Copies every location of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_CombatSearchLocation(Unknown_Array& arDestArray) const;
};

// src: PC_PDB_2019 0x141034510
bool Unknown_Array::BSTArray_CopyTo_CombatSearchLocation(Unknown_Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(CombatSearchLocation))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t originalSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < originalSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(CombatSearchLocation));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems_CombatSearchLocation(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_CombatSearchLocation

// @f4 0x1410348b0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_1809db94 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 6 + 0] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_1809db94

// @f4 0x141034900  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_708bb777 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride18FromIndex(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 6 + 0] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_708bb777

// @f4 0x141034a60  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_8240e08f {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0StrideD0FromIndex(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 52 + 0] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_8240e08f

// @f4 0x141034ab0  bscore/bstarrayalg.h:197
namespace ns_Find_lambda_dac1af71 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0StrideD0FromIndex(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue, uint32_t aiStartIndex) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = aiStartIndex; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 52 + 0] == *arValue) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_lambda_dac1af71

// @f4 0x141035180  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_CombatGroup {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev


// src: PC_PDB_2019 0x141035180
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// src: PC_PDB_2019 0x141035180
struct ObstacleCoverEdgeSegment {
    unsigned short usTriangleIndex;
    unsigned short usEdgeIndex;
    unsigned short usVertexArray[2];
    float fStartPosition;
    float fEndPosition;

    bool operator>(const ObstacleCoverEdgeSegment& other) const { return fStartPosition > other.fStartPosition; }
};

// src: PC_PDB_2019 0x141035180
template <class T>
struct ArrayQuickSortFunctor {
    int operator()(const T& left, const T& right) const
    {
        if (left > right) {
            return 1;
        }
        if (right > left) {
            return -1;
        }
        return 0;
    }
};

// src: reasoned name, finds the insertion point and records an exact hit
template <class T, class Functor, class Allocator, class Value>
inline unsigned int SearchSortedRange(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                       const Functor& arFunctor, int upper, unsigned int& found)
{
    unsigned int lower = 0;
    if (upper < 0) {
        return lower;
    }

    do {
        if (found != static_cast<unsigned int>(-1)) {
            break;
        }
        unsigned int middle = lower + ((upper - static_cast<int>(lower)) >> 1);
        const T& element = arArray[middle];
        const int comparison = arFunctor(arValue, element);
        if (comparison <= 0) {
            if (comparison < 0) {
                upper = static_cast<int>(middle) - 1;
            } else {
                found = middle;
            }
        } else {
            lower = middle + 1;
        }
    } while (static_cast<int>(lower) <= upper);
    return lower;
}

// src: PC_PDB_2019 0x141035180
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue,
                                         const Functor& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<ObstacleCoverEdgeSegment,
                                         ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>,
                                         BSScrapArrayAllocator, ObstacleCoverEdgeSegment>(
    const BSTArray<ObstacleCoverEdgeSegment, BSScrapArrayAllocator>& arArray,
    const ObstacleCoverEdgeSegment& arValue,
    const ArrayQuickSortFunctor<ObstacleCoverEdgeSegment>& arFunctor)
{
    unsigned int found = static_cast<unsigned int>(-1);
    const unsigned int size = arArray.size;
    unsigned int lower = size == 0 ? 0 : SearchSortedRange(arArray, arValue, arFunctor,
                                                           static_cast<int>(size - 1), found);
    if (found != static_cast<unsigned int>(-1)) {
        return found;
    }
    return lower;
}
}   // namespace ns_FindFirstGreaterEqualSorted_CombatGroup

// @f4 0x1410351f0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_Actor_float_TupleUtils_SecondObjectSortingFunctor_BSScrapArrayAllocator_bool {

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace TupleUtils
{
    template <class T1, class T2>
    struct SecondObjectSortingFunctor
    {
        int operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
        {
            if (a.second > b.second)
                return 1;
            if (b.second > a.second)
                return -1;
            return 0;
        }
    };
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != -1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result < 0)
            high = mid - 1;
        else if (result > 0)
            low = mid + 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

// src: PC_PDB_2019 0x1410351f0
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<Actor*, float>, TupleUtils::SecondObjectSortingFunctor<Actor*, float>, BSScrapArrayAllocator, BSTTuple<Actor*, float> >(const BSTArray<BSTTuple<Actor*, float>, BSScrapArrayAllocator>& arArray, const BSTTuple<Actor*, float>& arKey, const TupleUtils::SecondObjectSortingFunctor<Actor*, float>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    unsigned int uiResult;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, iFound, arbFoundExact);
        if (iFound != -1)
            uiResult = iFound;
        else
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_Actor_float_TupleUtils_SecondObjectSortingFunctor_BSScrapArrayAllocator_bool

// @f4 0x141035280  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_Actor_CopyValues {
void BSTScatterTableBase_ForEachImpl_Actor_CopyValues(void* self, void** value);

void BSTSetBase_ForEach_Actor_CopyValues(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_Actor_CopyValues((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_Actor_CopyValues

// @f4 0x1410352a0  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_10620a7c {
struct Element
{
    char pad00[0x10];
    uint64_t key;               // 0x10
};

struct Context
{
    uint64_t arCluster;               // 0x00
    void* arFunctor;               // 0x08
};

int CombatGroup_lambda_80bedc41_operator_call(void* target, Element* e);

class Array
{
public:
    Element* data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Element* begin() { return size == 0 ? 0 : data; }
    Element* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_10620a7c(Context* ctx);
};

int Array::BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_10620a7c(Context* functor)
{
    Element* it = begin();
    int result = 1;
    Element* last = end();
    for (; it != last; ++it)
    {
        if (it->key == functor->arCluster)
        {
            result = CombatGroup_lambda_80bedc41_operator_call(functor->arFunctor, it);
            if (result != 1)
                break;
        }
        else
            result = 1;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_10620a7c

// @f4 0x141035330  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_1b847252 {
// BSContainer::ForEachResult (BSVisit::BSVisitControl)  // src: PDB 1.10.155
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
};

// src: PDB 1.10.155 (size 0xD0)
struct CombatTarget
{
    char _data[0xD0];
};

struct CombatGroup;  // src: PDB 1.10.155

// BSTArray<CombatTarget,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct BSTArray_CombatTarget
{
    CombatTarget* pBuffer;    // +0x00 (from BSTArrayHeapAllocator::data)
    unsigned int iAllocSize;    // +0x08 (from BSTArrayHeapAllocator::capacity)
    char pad0C[4];            // +0x0C padding to align BSTArrayBase
    unsigned int iSize;       // +0x10 (from BSTArrayBase::size)
};

// The lambda functor captured by ForEach.  // src: PDB 1.10.155
struct CopyTargetFunctor  // src: reasoned
{
    CombatGroup** pnewGroup;
};

// CombatGroup::CopyTarget  // src: PDB 1.10.155
void CombatGroup_CopyTarget(CombatGroup* group, const CombatTarget* target);

// BSTArray<CombatTarget,BSTArrayHeapAllocator>::ForEach<CopyTargetFunctor>  // src: PC_PDB_2019 0x141035330
ForEachResult BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_1b847252(BSTArray_CombatTarget* pArray, const CopyTargetFunctor* functor)
{
    const CombatTarget* pBuffer;
    if (pArray->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = pArray->pBuffer;

    const CombatTarget* pEnd;
    if (pArray->iSize == 0)
        pEnd = nullptr;
    else
        pEnd = pArray->pBuffer + pArray->iSize;

    for (; pBuffer != pEnd; ++pBuffer)
    {
        CombatGroup_CopyTarget(*functor->pnewGroup, pBuffer);
    }
    return kContinue;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_1b847252

// @f4 0x141035390  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_1c7708f3 {
namespace BSContainer {
enum ForEachResult {
    kForEachResult_Stop = 0,
    kForEachResult_Continue = 1
};
}

// src: RTTI / symbol map (CombatCluster::Clone 0x141025150)
class CombatCluster {
public:
    CombatCluster* Clone() const;
};


// src: symbol map (CombatMember::SetCluster 0x14103c910; layout from 0x141031910)
class CombatMember {
public:
    uint32_t hActor_iBits;
    uint32_t fWeightedDPS;
    uint32_t fCombatStrength;
    uint16_t unk0C;
    uint8_t cFlags;
    uint8_t unk0F;
    CombatCluster* spCluster;

    void SetCluster(CombatCluster* apCluster, bool abFlag);
};

// src: PC_PDB_2019 0x141035390 (BSTArray over shared BSTArrayHeapAllocator and BSTArrayBase)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U>
    class Iterator {
    public:
        explicit Iterator(U* apItem) : pItem(apItem) {}
        bool operator!=(const Iterator& arRhs) const { return pItem != arRhs.pItem; }
        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        U& operator*() const { return *pItem; }

        U* pItem;
    };

    typedef Iterator<T> iterator;
    typedef Iterator<const T> const_iterator;

    T* QBuffer() { return static_cast<T*>(data); }
    const T* QBuffer() const { return static_cast<const T*>(data); }

    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
    const_iterator begin() const { return const_iterator(!size ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAlloc(this);
        uint32_t uiIndex = AddUninitialized(kAlloc, capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1)) {
            T* pSlot = &QBuffer()[uiIndex];
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor) {
        BSContainer::ForEachResult eResult = BSContainer::kForEachResult_Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = functor(*it);
            if (eResult != BSContainer::kForEachResult_Continue) {
                break;
            }
        }
        return eResult;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor) const {
        BSContainer::ForEachResult eResult = BSContainer::kForEachResult_Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = functor(*it);
            if (eResult != BSContainer::kForEachResult_Continue) {
                break;
            }
        }
        return eResult;
    }
};

// src: symbol map (CombatGroup; layout from 0x141036180, 0x141036210 and 0x141031910)
class CombatGroup {
public:
    uint64_t unk00;
    uint64_t TargetArray_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    BSTArray<CombatMember> kMembers;
    uint64_t spDetectionListener_m_pObject;
    BSTArray<CombatCluster*> kClusters;

    template <class Func>
    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster& arCluster, const Func& arFunc) {
        return kMembers.ForEach([&](CombatMember& arMember) -> BSContainer::ForEachResult {
            if (arMember.spCluster == &arCluster) {
                return arFunc(arMember);
            }
            return BSContainer::kForEachResult_Continue;
        });
    }
};

class lambda_80bedc4142502cd45a70591b3b570531;

BSContainer::ForEachResult CombatGroup_lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember);

// Inner per-member lambda closure from CombatGroup.cpp (out-of-line body at 0x141031910).
class lambda_80bedc4142502cd45a70591b3b570531 {
public:
    uint32_t& uinewClusterIndex;
    CombatGroup*& pnewGroup;
    const CombatCluster& rCluster;

    lambda_80bedc4142502cd45a70591b3b570531(uint32_t& aruiNewClusterIndex, CombatGroup*& arpNewGroup, const CombatCluster& arCluster)
        : uinewClusterIndex(aruiNewClusterIndex), pnewGroup(arpNewGroup), rCluster(arCluster) {}

    BSContainer::ForEachResult operator()(CombatMember& arMember) const {
        return CombatGroup_lambda_80bedc41_operator_call(this, arMember);
    }
};

// Out-of-line inner lambda body (0x141031910): clones the cluster on first use and assigns the member to it.
BSContainer::ForEachResult CombatGroup_lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember) {
    if (apClosure->uinewClusterIndex == static_cast<uint32_t>(-1)) {
        apClosure->uinewClusterIndex = apClosure->pnewGroup->kClusters.Add(apClosure->rCluster.Clone());
    }
    arMember.SetCluster(apClosure->pnewGroup->kClusters.QBuffer()[apClosure->uinewClusterIndex], (arMember.cFlags & 1) != 0);
    return BSContainer::kForEachResult_Continue;
}

// Per-cluster lambda from CombatGroup.cpp (0x141031830): visits new-group members belonging to each cluster.
class lambda_4fa3c3ebb54ded6793b2d8c893a22543 {
public:
    CombatGroup*& rpNewGroup;

    BSContainer::ForEachResult operator()(const CombatCluster& arCluster) const {
        uint32_t uiNewClusterIndex = static_cast<uint32_t>(-1);
        rpNewGroup->ForEachCombatMemberInCluster(arCluster, lambda_80bedc4142502cd45a70591b3b570531(uiNewClusterIndex, rpNewGroup, arCluster));
        return BSContainer::kForEachResult_Continue;
    }
};

// Adapter lambda from CombatGroup::ForEachCluster: dereferences each NiPointer<CombatCluster> for the caller's functor.
class lambda_1c7708f37b1a552c526a37abe5917c58 {
public:
    const lambda_4fa3c3ebb54ded6793b2d8c893a22543& rFunctor;

    BSContainer::ForEachResult operator()(const NiPointer<CombatCluster>& aspCluster) const {
        return rFunctor(*aspCluster);
    }
};

// src: PC_PDB_2019 0x141035390
template BSContainer::ForEachResult BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>::ForEach<lambda_1c7708f37b1a552c526a37abe5917c58>(const lambda_1c7708f37b1a552c526a37abe5917c58& functor) const;
}   // namespace ns_BSTArray_ForEach_lambda_1c7708f3

// @f4 0x141035480  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_23519efa {
struct Element
{
    uint8_t unknown000[0xd0];
};

class Visitor
{
public:
    uint32_t CombatGroup_lambda_23519efa_operator_call(Element* element);
};

class BSTArray_CombatTarget
{
public:
    uint32_t BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_23519efa(Visitor* visitor);

    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_CombatTarget::BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_23519efa(Visitor* functor)
{
    uint32_t result = 1;
    Element* end = 0;
    Element* begin = 0;
    if (iSize != 0)
    {
        begin = pBuffer;
        end = pBuffer + iSize;
    }
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CombatGroup_lambda_23519efa_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_23519efa

// @f4 0x141035550  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_39929875 {
void BSTScatterTableBase_ForEachImpl_lambda_39929875(void* self, void** value);

void BSTSetBase_ForEach_lambda_39929875(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_39929875((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_39929875

// @f4 0x141035570  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_3ae5a63b {
// An element stored in the array.  The stand-in fields occupy the element's
// full extent; the predicate inspects the real contents.
struct MatchEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t LastKnownLocation_pSpace;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t LastDetectedLocation_pSpace;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t LastSeenLocation_pSpace;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t LastVisibleLocation_pSpace;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t LastAttackLocation_pSpace;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t LastDetectedEventLocation_pSpace;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
};

// Heap-backed dynamic array: item storage, capacity and element count.
struct BSTArray_CombatTarget {
    void* pBuffer;
    uint64_t capacity;
    uint32_t iSize;
};

struct MatchPredicate;

int CombatGroup_lambda_3ae5a63b_operator_call(MatchPredicate* predicate, MatchEntry* entry);

// Half-open range of elements in the array.
struct MatchRange {
    MatchEntry* last;
    MatchEntry* first;
};

static MatchRange makeRange(BSTArray_CombatTarget* array) {
    MatchRange r = { nullptr, nullptr };
    uint32_t count = array->iSize;
    if (count != 0) {
        r.first = static_cast<MatchEntry*>(array->pBuffer);
        r.last = r.first + count;
    }
    return r;
}

// Returns whether every element satisfies the predicate.
int BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_3ae5a63b(BSTArray_CombatTarget* array, MatchPredicate* functor) {
    MatchRange range = makeRange(array);
    MatchEntry* it = range.first;
    MatchEntry* end = range.last;
    int result = 1;
    for (; it != end; ++it) {
        result = CombatGroup_lambda_3ae5a63b_operator_call(functor, it);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_3ae5a63b

// @f4 0x1410355f0  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_69579594 {
namespace BSContainer {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};
}

class BGSWorldLocation {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pSpace;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;

    float GetModifiedDistanceSquared(const BGSWorldLocation& arOther, const NiPoint3& arOffset) const;
};

struct AITimeStamp {
    uint32_t uiTimeStampBits;
};

struct CombatTarget {
    uint64_t unk00;
    uint32_t fCombatStrength;
    uint32_t uiFlags;
    uint64_t unk10;
    BGSWorldLocation kLocation0;
    uint64_t unk50;
    uint64_t LastSeenLocation_pSpace;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t LastVisibleLocation_pSpace;
    BGSWorldLocation kLocation1;
    AITimeStamp kTimeStamp0;
    AITimeStamp kTimeStamp1;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;

    const BGSWorldLocation& GetMostRecentLocation() const {
        uint32_t uiBits0 = kTimeStamp0.uiTimeStampBits;
        uint32_t uiBits1 = kTimeStamp1.uiTimeStampBits;
        float fTime0 = *reinterpret_cast<const float*>(&uiBits0);
        float fTime1 = *reinterpret_cast<const float*>(&uiBits1);
        if (fTime0 > fTime1) {
            return kLocation0;
        }
        return kLocation1;
    }
};

extern "C" float fCombatSearchLocationInvestigateDistance_uValue_str;

struct lambda_69579594bf3799b4e66c0d67a996fcd8 {
    const BGSWorldLocation* pLocation;
    const NiPoint3* pOffset;

    BSContainer::ForEachResult operator()(CombatTarget& arTarget) const {
        const BGSWorldLocation& kLoc = arTarget.GetMostRecentLocation();
        float fRange = fCombatSearchLocationInvestigateDistance_uValue_str;
        if (!(kLoc.GetModifiedDistanceSquared(*pLocation, *pOffset) >= fRange * fRange)) {
            arTarget.uiFlags |= 0x400000;
        }
        return BSContainer::kContinue;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }

    T* end() {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// src: PC_PDB_2019 0x1410355f0
template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const Functor& functor) {
    T* pIter = begin();
    T* pEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; pIter != pEnd && eResult == BSContainer::kContinue; ++pIter) {
        eResult = functor(*pIter);
    }
    return eResult;
}

template BSContainer::ForEachResult
BSTArray<CombatTarget, BSTArrayHeapAllocator>::ForEach<lambda_69579594bf3799b4e66c0d67a996fcd8>(
    const lambda_69579594bf3799b4e66c0d67a996fcd8& functor);
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ForEach_lambda_69579594

// @f4 0x1410357a0  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_985c6bee {
struct Element
{
    uint8_t unknown000[0x18];
};

class Visitor
{
public:
    uint32_t CombatGroup_lambda_985c6bee_operator_call(Element* element);
};

class BSTArray_CombatMember
{
public:
    uint32_t BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_985c6bee(Visitor* visitor);

    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_CombatMember::BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_985c6bee(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = iSize == 0 ? 0 : pBuffer;
    Element* end = iSize == 0 ? 0 : pBuffer + iSize;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CombatGroup_lambda_985c6bee_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_985c6bee

// @f4 0x141035820  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_9fd29d7d {
void BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(void* self, void** value);

void BSTSetBase_ForEach_lambda_9fd29d7d(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_9fd29d7d

// @f4 0x141035840  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_b2520ec1 {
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

// A reference-counted combat object.  src: PC_PDB_2019 CombatCluster (base CombatObject)
class CombatCluster {
public:
    virtual ~CombatCluster();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};


// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

struct Unknown_Lambda;

// A BSTArray<NiPointer<CombatCluster> > on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef NiPointer<CombatCluster> Item;

    Unknown_Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = static_cast<const Item*>(data);
        }
        return Unknown_Iterator<const Item>(first);
    }
    Unknown_Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Item*>(data) + size;
        }
        return Unknown_Iterator<const Item>(last);
    }

    void Add(CombatCluster* const& apItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Item));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Item*>(data) + index) Item(apItem);
        }
    }

    BSContainer::ForEachResult BSTArray_ForEach_lambda_b2520ec1(const Unknown_Lambda& functor) const;
};

// A combat group; its clusters at 0x40.  src: PC_PDB_2019 CombatGroup
class CombatGroupDetectionListener;
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArrayHeapAllocator TargetArrayAllocator;
    BSTArrayBase TargetArrayBase;
    BSTArrayHeapAllocator MemberArrayAllocator;
    BSTArrayBase MemberArrayBase;
    CombatGroupDetectionListener* spDetectionListener;
    Unknown_Array ClusterArray;
};

// What the lambda reaches through its captured reference: the group the clusters go to.
struct Unknown_Owner {
    CombatGroup* pGroup;
};

// The lambda: adds every cluster to the owner's group.
struct Unknown_Lambda {
    Unknown_Owner*& rpOwner;

    BSContainer::ForEachResult operator()(const NiPointer<CombatCluster>& spCluster) const
    {
        rpOwner->pGroup->ClusterArray.Add(spCluster);
        return BSContainer::kContinue;
    }
};

// Calls the lambda on every item until it asks to stop.
// src: PC_PDB_2019 0x141035840 (BSTArray<NiPointer<CombatCluster> >::ForEach<lambda>)
BSContainer::ForEachResult Unknown_Array::BSTArray_ForEach_lambda_b2520ec1(const Unknown_Lambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (const Item& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            result = BSContainer::kStop;
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_b2520ec1

// @f4 0x141035920  bscore/BSTArray.h:700
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_fdf37047 {
struct Element
{
    uint8_t unknown000[0x18];
};

class Visitor
{
public:
    uint32_t CombatGroup_lambda_fdf37047_operator_call(Element* element);
};

class BSTArray_CombatMember
{
public:
    uint32_t BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_fdf37047(Visitor* visitor);

    Element* pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

uint32_t BSTArray_CombatMember::BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_fdf37047(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = iSize == 0 ? 0 : pBuffer;
    Element* end = iSize == 0 ? 0 : pBuffer + iSize;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->CombatGroup_lambda_fdf37047_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ForEach_lambda_fdf37047

// @f4 0x141035a10  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_1bf19838 {
struct BSHandleRefObject
{
    void** vtable;
    long m_uiRefCount;
};

struct Actor
{
    void** vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject ref;
};

struct CombatMember
{
    uint32_t hActor;
    uint32_t fWeightedDPS;
    uint64_t unk08;
    uint64_t spCluster_m_pObject;
};

struct Functor
{
    void* arPoint;
    float* afFOV;
};

struct PairHolder
{
    Actor* found;
    Actor* volatile copy;
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* id, Actor** result);
extern "C" bool Actor_IsInActiveCombat(Actor* object);
extern "C" bool Actor_IsPointInViewCone(Actor* object, void* data, float value);

static inline Actor* GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &holder.found);
    Actor* spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

struct CombatGroup
{
    uint64_t unk00;
    uint64_t TargetArray_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    CombatMember* MemberArray;
    uint64_t unk28;
    uint32_t MemberArray_iSize;

    int ForEachActiveMemberT(const Functor& arFunctor, Actor* apIgnoreMember) const;
};

int CombatGroup::ForEachActiveMemberT(const Functor& arFunctor, Actor* apIgnoreMember) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArray_iSize; ++i)
    {
        if (result != 1)
            break;

        Actor* spmember = GetSmartPointer(MemberArray[i].hActor);
        if (spmember != 0)
        {
            if (Actor_IsInActiveCombat(spmember))
            {
                bool skip = ((bool (*)(Actor*, int))spmember->vtable[0x600 / 8])(spmember, 0);
                if (!skip && spmember != apIgnoreMember)
                {
                    result = (Actor_IsPointInViewCone(spmember, arFunctor.arPoint, *arFunctor.afFOV) == 0);
                }
            }

            BSHandleRefObject* ref = &spmember->ref;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            {
                ((void (*)(BSHandleRefObject*))ref->vtable[1])(ref);
            }
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_1bf19838

// @f4 0x141035b20  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_4fc54297 {
// src: PC_PDB_2019 0x141035b20

class Actor;
typedef struct { void** m_vtable; volatile long m_refCount; } BSHandleRefObject;
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
    bool IsInActiveCombat() const;
    bool ShouldSkipDetection() { void** vt = *(void***)this; return (*(bool (__fastcall *)(Actor*, int))vt[0x600 / 8])(this, 0); }
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
typedef struct { unsigned int m_bits; } BSPointerHandle;
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
}
typedef struct { static bool IsActorEngagingTarget(Actor* aActor, Actor* aTarget); } CombatUtilities;
typedef struct { BSPointerHandle m_handle; uint8_t pad[0x14]; } CombatMember;
typedef struct { CombatMember* m_pData; uint8_t pad[8]; uint32_t m_uiCount; } MemberArray;
typedef struct { uint8_t pad0[0x20]; MemberArray m_Members; } CombatGroup;

typedef struct { Actor* p; } ActorRef;
typedef struct { Actor** ppTarget; Actor** out; } Functor;
typedef struct { unsigned int a; unsigned int b; } W2;

// src: PC_PDB_2019 0x141035b20
unsigned int CombatGroup_ForEachActiveMemberT_lambda_4fc54297(CombatGroup const* aGroup, Functor const* arFunctor, Actor* apIgnoreMember)
{
    W2 result = { 1, 0 };
    unsigned int i = 0;
    for (; i < aGroup->m_Members.m_uiCount; ++i)
    {
        if (result.a != 1) break;
        BSPointerHandle handle = aGroup->m_Members.m_pData[i].m_handle;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spmember);
            spmember.pObject = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p->IsInActiveCombat() && !ar.p->ShouldSkipDetection() && ar.p != apIgnoreMember)
                {
                    if (CombatUtilities::IsActorEngagingTarget(ar.p, *arFunctor->ppTarget))
                        *arFunctor->out = ar.p;
                    result.a = (*arFunctor->out == 0) ? 1u : 0u;
                }
                releaseActor(ar.p);
            }
        }
    }
    return result.a;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_4fc54297

// @f4 0x141035c30  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_5a3e80a7 {
// src: PC_PDB_2019 0x141035c30

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
    bool IsInActiveCombat() const;
    bool IsPointInAimCone(NiPoint3 const& aPoint, float aAngle) const;
    bool ShouldSkipDetection() { void** vt = *(void***)this; return (*(bool (__fastcall *)(Actor*, int))vt[0x600 / 8])(this, 0); }
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int iBits; };
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    bool Actor_IsPointInAimCone(Actor* aThis, NiPoint3 const& aPoint, float aAngle);
}
struct CombatMember { BSPointerHandle hActor; uint8_t pad[0x14]; };
struct BSTArray_CombatMember { CombatMember* pBuffer; uint8_t pad[8]; uint32_t iSize; };
struct CombatGroup { uint8_t pad0[0x20]; BSTArray_CombatMember m_Members; };

struct ActorRef { Actor* p; };
struct ConeRef { NiPoint3 const* arPoint; float const* afFOV; };
struct W2 { unsigned int a; unsigned int b; };

// src: PC_PDB_2019 0x141035c30
unsigned int CombatGroup_ForEachActiveMemberT_lambda_5a3e80a7(CombatGroup const* aGroup, ConeRef const* arFunctor, Actor* apIgnoreMember)
{
    W2 result = { 1, 0 };
    unsigned int i = 0;
    for (; i < aGroup->m_Members.iSize; ++i)
    {
        if (result.a != 1) break;
        BSPointerHandle handle = aGroup->m_Members.pBuffer[i].hActor;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spmember);
            spmember.pObject = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p->IsInActiveCombat() && !ar.p->ShouldSkipDetection() && ar.p != apIgnoreMember)
                {
                    bool outside = !Actor_IsPointInAimCone(ar.p, *arFunctor->arPoint, *arFunctor->afFOV);
                    result.a = outside ? 1u : 0u;
                }
                releaseActor(ar.p);
            }
        }
    }
    return result.a;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_5a3e80a7

// @f4 0x141035d40  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_65dba650 {
// addr: 0x1409b75d0
// src: RTTI, PC_PDB_2019 0x1409b75d0

class TESFileArray;
class TESForm {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Slot76();
    virtual void Slot77();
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
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool checkEssential) const throw();
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class BSHandleRefObject {
public:
    virtual void Method0();
    virtual void DeleteThis() throw();
    long refCount;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    bool IsInActiveCombat() const throw();
};
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t& handle, Actor*& actor) throw();
struct MemberLookup { Actor* raw; Actor* member; };
struct ActorHandle {
    uint32_t handle;
    Actor* get() const throw()
    {
        MemberLookup lookup;
        lookup.raw = 0;
        uint32_t copy = handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(copy, lookup.raw);
        lookup.member = lookup.raw;
        return lookup.member;
    }
};
class CombatCluster;
struct CombatMember {
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    CombatCluster* spCluster;
};
struct MemberArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    MemberArray TargetArray;
    MemberArray MemberArrayData;
    int CombatGroup_ForEachActiveMemberT_lambda_65dba650(const void* functor, Actor* ignore) const;
};
int CombatGroup_lambda_65dba650_operator_call(const void* functor, Actor* actor) throw();

int CombatGroup::CombatGroup_ForEachActiveMemberT_lambda_65dba650(const void* arFunctor, Actor* apIgnoreMember) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArrayData.base.size && result == 1; ++i) {
        Actor* spmember = ((CombatMember*)MemberArrayData.allocator.data)[i].hActor.get();
        if (spmember) {
            if (spmember->IsInActiveCombat() && !spmember->IsDead(false) && spmember != apIgnoreMember)
                result = CombatGroup_lambda_65dba650_operator_call(arFunctor, spmember);
            BSHandleRefObject* ref = spmember;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_65dba650

// @f4 0x141035e40  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_6fa026e4 {
struct BSHandleRefObject
{
    void** vtable;
    long m_uiRefCount;
};

struct Actor
{
    void** vtable;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject ref;
};

struct CombatMember
{
    uint32_t hActor;
    uint32_t fWeightedDPS;
    uint64_t unk08;
    uint64_t spCluster_m_pObject;
};

struct Functor
{
    void* arPoint;
    float* afFOV;
};

struct PairHolder
{
    Actor* found;
    Actor* volatile copy;
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* id, Actor** result);
extern "C" bool Actor_IsInActiveCombat(Actor* object);
extern "C" bool Actor_IsPointInHeadingCone(Actor* object, void* data, float value);

static inline Actor* GetSmartPointer(uint32_t handle)
{
    PairHolder holder;
    holder.found = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &holder.found);
    Actor* spmember = holder.found;
    holder.copy = spmember;
    return spmember;
}

struct CombatGroup
{
    uint64_t unk00;
    uint64_t TargetArray_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    CombatMember* MemberArray;
    uint64_t unk28;
    uint32_t MemberArray_iSize;

    int ForEachActiveMemberT(const Functor& arFunctor, Actor* apIgnoreMember) const;
};

int CombatGroup::ForEachActiveMemberT(const Functor& arFunctor, Actor* apIgnoreMember) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArray_iSize; ++i)
    {
        if (result != 1)
            break;

        Actor* spmember = GetSmartPointer(MemberArray[i].hActor);
        if (spmember != 0)
        {
            if (Actor_IsInActiveCombat(spmember))
            {
                bool skip = ((bool (*)(Actor*, int))spmember->vtable[0x600 / 8])(spmember, 0);
                if (!skip && spmember != apIgnoreMember)
                {
                    result = (Actor_IsPointInHeadingCone(spmember, arFunctor.arPoint, *arFunctor.afFOV) == 0);
                }
            }

            BSHandleRefObject* ref = &spmember->ref;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            {
                ((void (*)(BSHandleRefObject*))ref->vtable[1])(ref);
            }
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_6fa026e4

// @f4 0x141035f50  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_abdbd35d {
// addr: 0x1409b75d0
// src: RTTI, PC_PDB_2019 0x1409b75d0

class TESFileArray;
class TESForm {
public:
    virtual void Slot0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot5();
    virtual void Slot6();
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
    virtual void Slot50();
    virtual void Slot51();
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
    virtual void Slot76();
    virtual void Slot77();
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
    virtual void Slot112();
    virtual void Slot113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Slot139();
    virtual void Slot140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Slot161();
    virtual void Slot162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool checkEssential) const throw();
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};
class BSHandleRefObject {
public:
    virtual void Method0();
    virtual void DeleteThis() throw();
    long refCount;
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    bool IsInActiveCombat() const throw();
};
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t& handle, Actor*& actor) throw();
struct MemberLookup { Actor* raw; Actor* member; };
struct ActorHandle {
    uint32_t handle;
    Actor* get() const throw()
    {
        MemberLookup lookup;
        lookup.raw = 0;
        uint32_t copy = handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(copy, lookup.raw);
        lookup.member = lookup.raw;
        return lookup.member;
    }
};
class CombatCluster;
struct CombatMember {
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
    CombatCluster* spCluster;
};
struct MemberArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    MemberArray TargetArray;
    MemberArray MemberArrayData;
    int CombatGroup_ForEachActiveMemberT_lambda_abdbd35d(const void* functor, Actor* ignore) const;
};
int CombatGroup_lambda_abdbd35d_operator_call(const void* functor, Actor* actor) throw();

int CombatGroup::CombatGroup_ForEachActiveMemberT_lambda_abdbd35d(const void* arFunctor, Actor* apIgnoreMember) const
{
    int result = 1;
    for (uint32_t i = 0; i < MemberArrayData.base.size && result == 1; ++i) {
        Actor* spmember = ((CombatMember*)MemberArrayData.allocator.data)[i].hActor.get();
        if (spmember) {
            if (spmember->IsInActiveCombat() && !spmember->IsDead(false) && spmember != apIgnoreMember)
                result = CombatGroup_lambda_abdbd35d_operator_call(arFunctor, spmember);
            BSHandleRefObject* ref = spmember;
            if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_abdbd35d

// @f4 0x141036050  game/ai/combat/CombatGroup.h:614
namespace ns_CombatGroup_ForEachActiveMemberT_lambda_e6dfab52 {
// src: PC_PDB_2019 0x141036050
// CombatGroup::ForEachActiveMemberT<<lambda_e6dfab52c738492c2e648bcaccb01e71> const >

class Actor;

template <class T, class M> class BSPointerHandleManagerInterface;
template <int Bits, int Shift> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle { public: unsigned int iBits; };

template <class T> class NiPointer {
public:
    NiPointer() : spObject(0) {}
    T* spObject;
    T* pObject;
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

class BSHandleRefObject {
public:
    void** vptr;
    volatile long m_uiRefCount;
    void DecRef() {
        const long r = _InterlockedExchangeAdd(&m_uiRefCount, -1) - 1;
        if ((r & 0x3ff) == 0) {
            typedef void (*FreeFn)(BSHandleRefObject*);
            ((FreeFn)vptr[1])(this);
        }
    }
};

class Actor {
public:
    virtual void slot000() = 0;
    virtual void GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent() = 0;
    virtual void slot005() = 0;
    virtual void slot006() = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual void Load() = 0;
    virtual void LoadPartial() = 0;
    virtual void LoadEdit() = 0;
    virtual void CreateDuplicateForm() = 0;
    virtual void AddChange() = 0;
    virtual void RemoveChange() = 0;
    virtual void FindInFileFast() = 0;
    virtual void CheckSaveGame() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void InitLoadGame() = 0;
    virtual void FinishLoadGame() = 0;
    virtual void Revert() = 0;
    virtual void InitItemImpl() = 0;
    virtual void GetRevertFile() = 0;
    virtual void GetDescriptionOwnerFile() = 0;
    virtual void GetSavedFormType() = 0;
    virtual void GetFormDetailedString() = 0;
    virtual void GetKnown() = 0;
    virtual void GetRandomAnim() = 0;
    virtual void GetPlayable() = 0;
    virtual void IsHeadingMarker() = 0;
    virtual void IsHeadtrackMarker() = 0;
    virtual void GetDangerous() = 0;
    virtual void QHasCurrents() = 0;
    virtual void GetObstacle() = 0;
    virtual void QIsLODLandObject() = 0;
    virtual void GetOnLocalMap() = 0;
    virtual void GetMustUpdate() = 0;
    virtual void SetOnLocalMap() = 0;
    virtual void GetIgnoredBySandbox() = 0;
    virtual void SetDelete() = 0;
    virtual void SetAltered() = 0;
    virtual void SaveObjectBound() = 0;
    virtual void LoadObjectBound() = 0;
    virtual void SavePreviewTransform() = 0;
    virtual void LoadPreviewTransform() = 0;
    virtual void IsBoundObject() = 0;
    virtual void IsObject() = 0;
    virtual void IsMagicItem() = 0;
    virtual void IsWater() = 0;
    virtual void slot050() = 0;
    virtual void slot051() = 0;
    virtual void GetRefCount() = 0;
    virtual void GetTextForParsedSubTag() = 0;
    virtual void Copy() = 0;
    virtual void BelongsInGroup() = 0;
    virtual void CreateGroupData() = 0;
    virtual void GetFormEditorIDLength() = 0;
    virtual void GetFormEditorID() = 0;
    virtual void SetFormEditorID() = 0;
    virtual void IsParentForm() = 0;
    virtual void IsParentFormTree() = 0;
    virtual void IsFormTypeChild() = 0;
    virtual void LoopingActivate() = 0;
    virtual void Activate() = 0;
    virtual void SetFormID() = 0;
    virtual void GetObjectTypeName() = 0;
    virtual void QAvailableInGame() = 0;
    virtual void GetObjectTemplate() = 0;
    virtual void GetPreviewTransform() = 0;
    virtual void GetSoundTagComponent() = 0;
    virtual void GetFilledSlots() = 0;
    virtual void GetFilledSlotsImpl() = 0;
    virtual void GetDesirability() = 0;
    virtual void Predestroy() = 0;
    virtual void PreModelLoaderQueueing() = 0;
    virtual void slot076() = 0;
    virtual void slot077() = 0;
    virtual void IsTalking() = 0;
    virtual void ForceEditorLocation() = 0;
    virtual void Update3DPosition() = 0;
    virtual void UpdateSoundCallBack() = 0;
    virtual void SetDialoguewithPlayer() = 0;
    virtual void AddDynamicIdleCRC() = 0;
    virtual void GetPreviousDynamicIdleCRCS() = 0;
    virtual void GetFullLODRef() = 0;
    virtual void SetFullLODRef() = 0;
    virtual void GetSequencer() = 0;
    virtual void QCanUpdateSync() = 0;
    virtual void GetAllowPromoteToPersistent() = 0;
    virtual void DoesFloat() = 0;
    virtual void CheckForCurrentAliasPackage() = 0;
    virtual void GetCurrentScene() = 0;
    virtual void SetCurrentScene() = 0;
    virtual void UpdateInDialogue() = 0;
    virtual void GetExclusiveBranch() = 0;
    virtual void SetExclusiveBranch() = 0;
    virtual void StopCurrentDialogue() = 0;
    virtual void FadeCurrentDialogue() = 0;
    virtual void PauseCurrentDialogue() = 0;
    virtual void ResumeCurrentDialogue() = 0;
    virtual void SetActorCause() = 0;
    virtual void GetActorCause() = 0;
    virtual void GetActorWidthOrRefDiameter() = 0;
    virtual void GetActorHeightOrRefBound() = 0;
    virtual void GetStartingAngle() = 0;
    virtual void GetStartingLocation() = 0;
    virtual void SetStartingPosition() = 0;
    virtual void UpdateRefLight() = 0;
    virtual void RemoveItem() = 0;
    virtual void AddWornOutfitImpl() = 0;
    virtual void AddWornItem() = 0;
    virtual void slot112() = 0;
    virtual void slot113() = 0;
    virtual void SetEquipStateLocked() = 0;
    virtual void SendContainerChangedEvent() = 0;
    virtual void UnequipArmorFromSlot() = 0;
    virtual void RemoveAllObjectsWorn() = 0;
    virtual void PostRemoveWornObject() = 0;
    virtual void Set3DUpdateFlag() = 0;
    virtual void ClearAll3DUpdateFlags() = 0;
    virtual void AdjustItemWeight() = 0;
    virtual void AddObjecttoContainer() = 0;
    virtual void GetLookingAtLocation() = 0;
    virtual void GetMagicCaster() = 0;
    virtual void GetMagicTarget() = 0;
    virtual void IsChild() = 0;
    virtual void GetTemplateActorBase() = 0;
    virtual void SetTemplateActorBase() = 0;
    virtual void GetFaceNodeSkinned() = 0;
    virtual void GetFaceNode() = 0;
    virtual void ClampToGround() = 0;
    virtual void DetachHavok() = 0;
    virtual void InitHavok() = 0;
    virtual void Load3D() = 0;
    virtual void Release3DRelatedData() = 0;
    virtual void Set3D() = 0;
    virtual void ShouldBackgroundClone() = 0;
    virtual void IsReadyForAttach() = 0;
    virtual void slot139() = 0;
    virtual void slot140() = 0;
    virtual void GetFullyLoaded3D() = 0;
    virtual void Is3rdPersonVisible() = 0;
    virtual void PopulateGraphProjectsToLoad() = 0;
    virtual void GetTESModel() = 0;
    virtual void GetVisualsRace() = 0;
    virtual void GetPhysicsTransform() = 0;
    virtual void GetBoundMin() = 0;
    virtual void GetBoundMax() = 0;
    virtual void GetBehaviorRootNameOverrides() = 0;
    virtual void GetBehaviorRootNameReplacement() = 0;
    virtual void GetBehaviorRootData() = 0;
    virtual void OnHeadInitialized() = 0;
    virtual void InitNonNPCAnimation() = 0;
    virtual void CheckAndFixSkinAndBoneOrder() = 0;
    virtual void ModifyAnimationUpdateData() = 0;
    virtual void ShouldSaveAnimationOnUnloading() = 0;
    virtual void ShouldSaveAnimationOnSaving() = 0;
    virtual void ShouldPerformRevert() = 0;
    virtual void UpdateAnimation() = 0;
    virtual void CollectPickNodes() = 0;
    virtual void slot161() = 0;
    virtual void slot162() = 0;
    virtual void GetCurrentBiped() = 0;
    virtual void SetBiped() = 0;
    virtual void AttachWeapon() = 0;
    virtual void RemoveWeapon() = 0;
    virtual void CreateInventoryList() = 0;
    virtual void DestroyInventoryList() = 0;
    virtual void SetRunsInLow() = 0;
    virtual void SetObjectReference() = 0;
    virtual void MoveHavok() = 0;
    virtual void GetLinearVelocity() = 0;
    virtual void ApplyMovementDelta() = 0;
    virtual void SetActionComplete() = 0;
    virtual void SetMovementComplete() = 0;
    virtual void Disable() = 0;
    virtual void ResetInventory() = 0;
    virtual void GetCurrent3D() = 0;
    virtual void slot179() = 0;
    virtual void slot180() = 0;
    virtual void slot181() = 0;
    virtual void slot182() = 0;
    virtual void OnAddCellPerformQueueReference() = 0;
    virtual void DoMoveToHigh() = 0;
    virtual void TryMoveToMiddleLow() = 0;
    virtual void TryChangeSkyCellActorsProcessLevel() = 0;
    virtual void SetDisplayGeometry() = 0;
    virtual void TryUpdateActorLastSeenTime() = 0;
    virtual void SaveGameTest() = 0;
    virtual void GetSaveParentCell() = 0;
    virtual void SetParentCell() = 0;
    virtual bool IsDead(int arg) = 0;
    bool IsInActiveCombat() const;
    char reserved[0x18];
    BSHandleRefObject handleRef;
};

extern "C" {
bool Actor_IsInActiveCombat(Actor* actor);
bool CombatUtilities_IsActorFightingTarget(Actor* actor, Actor* target);
}

struct CombatGroup {
    char reserved[0x20];
    CombatMember* MemberArray_pBuffer;
    uint32_t MemberArray_iAllocSize;
    uint32_t pad0;
    uint32_t MemberArray_iSize;
    uint32_t pad1;
};
struct ForEachFunctor { Actor** apTarget; Actor** pmember; };

enum ForEachResult {
    kContinue = 1,
    kStop = 0
};

extern "C" ForEachResult CombatGroup_ForEachActiveMemberT_lambda_e6dfab52(const CombatGroup* group, const ForEachFunctor& arFunctor, Actor* apIgnoreMember)
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < group->MemberArray_iSize; ++i) {
        if (result != kContinue) break;
        NiPointer<Actor> spmember;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > handle;
        handle.iBits = group->MemberArray_pBuffer[i].handle;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spmember);
        spmember.pObject = spmember.spObject;
        Actor* pMember = spmember.spObject;
        if (pMember) {
            if (pMember->IsInActiveCombat() && !pMember->IsDead(0) && pMember != apIgnoreMember) {
                if (CombatUtilities_IsActorFightingTarget(pMember, *arFunctor.apTarget))
                    *arFunctor.pmember = pMember;
                result = (*arFunctor.pmember == 0) ? kContinue : kStop;
            }
            pMember->handleRef.DecRef();
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachActiveMemberT_lambda_e6dfab52

// @f4 0x141036160  game/ai/combat/CombatGroup.h:497
namespace ns_CombatGroup_ForEachCluster_lambda_204d168a {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct CombatGroup {
    char unknown000[0x40];
    Member ClusterArray;

    void CombatGroup_ForEachCluster_lambda_204d168a(Arg* arg);
};

void BSTArray_ForEach_lambda_b2520ec1(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void CombatGroup::CombatGroup_ForEachCluster_lambda_204d168a(Arg* arFunctor)
{
    Arg* copy = arFunctor;
    BSTArray_ForEach_lambda_b2520ec1(&ClusterArray, &copy);
}
}   // namespace ns_CombatGroup_ForEachCluster_lambda_204d168a

// @f4 0x141036180  game/ai/combat/CombatGroup.h:497
namespace ns_CombatGroup_ForEachCluster_lambda_4fa3c3eb {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x40.  src: reasoned name
struct CombatGroup {
    char unknown000[0x40];
    Member ClusterArray;

    void CombatGroup_ForEachCluster_lambda_4fa3c3eb(Arg* arg);
};

void BSTArray_ForEach_lambda_1c7708f3(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void CombatGroup::CombatGroup_ForEachCluster_lambda_4fa3c3eb(Arg* arFunctor)
{
    Arg* copy = arFunctor;
    BSTArray_ForEach_lambda_1c7708f3(&ClusterArray, &copy);
}
}   // namespace ns_CombatGroup_ForEachCluster_lambda_4fa3c3eb

// @f4 0x141036210  game/ai/combat/CombatGroup.h:500
namespace ns_CombatGroup_ForEachCombatMemberInCluster_lambda_80bedc41 {
namespace BSContainer
{
enum ForEachResult
{
    kContinue = 1
};
}

class CombatCluster;

struct CombatMember_036210
{
    uint8_t pad00[0x10];
    const CombatCluster* spCluster;
};

class lambda_80bedc4142502cd45a70591b3b570531
{
};

BSContainer::ForEachResult CombatGroup_lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531& arFunctor, const CombatMember_036210& arMember);

struct CombatMemberArray
{
    BSTArrayHeapAllocator items;
    BSTArrayBase itemCount;

    struct Iterator
    {
        CombatMember_036210* current;
        Iterator(CombatMember_036210* at) : current(at) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }
        void operator++() { ++current; }
        CombatMember_036210* operator*() const { return current; }
    };

    Iterator begin() { return Iterator(itemCount.size == 0 ? 0 : static_cast<CombatMember_036210*>(items.data)); }
    Iterator end() { return Iterator(itemCount.size == 0 ? 0 : static_cast<CombatMember_036210*>(items.data) + itemCount.size); }
};

class CombatGroup
{
public:
    uint8_t pad00[0x20];
    CombatMemberArray MemberArray;

    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster& arCluster, const lambda_80bedc4142502cd45a70591b3b570531& arFunctor);
};

// src: PC_PDB_2019 0x141036210
BSContainer::ForEachResult CombatGroup::ForEachCombatMemberInCluster(const CombatCluster& arCluster, const lambda_80bedc4142502cd45a70591b3b570531& arFunctor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (CombatMemberArray::Iterator it = MemberArray.begin(), end = MemberArray.end(); it != end; ++it)
    {
        if ((*it)->spCluster == &arCluster)
        {
            result = CombatGroup_lambda_80bedc41_operator_call(arFunctor, **it);
            if (result != BSContainer::kContinue)
                break;
        }
        else
        {
            result = BSContainer::kContinue;
        }
    }
    return result;
}
}   // namespace ns_CombatGroup_ForEachCombatMemberInCluster_lambda_80bedc41

// @f4 0x1410362a0  game/ai/combat/CombatGroup.h:483
namespace ns_CombatGroup_ForEachCombatTarget_lambda_1b847252 {
struct Entry
{
    char bytes[0xd0];
};

struct Context
{
    void* handler;
};

struct Source
{
    Context* pnewGroup;
};

void CombatGroup_CopyTarget(void* handler, Entry* entry);

struct CombatGroup
{
    int CombatGroup_ForEachCombatTarget_lambda_1b847252(Source* source);

    void* unknown00;
    Entry* TargetArray_pBuffer;      // 0x08
    uint32_t TargetArray_iAllocSize;          // 0x10
    uint32_t pad14;
    uint32_t TargetArray_iSize;              // 0x18

    Entry* begin() { return TargetArray_iSize == 0 ? 0 : TargetArray_pBuffer; }
    Entry* end() { return TargetArray_iSize == 0 ? 0 : TargetArray_pBuffer + TargetArray_iSize; }
};

int CombatGroup::CombatGroup_ForEachCombatTarget_lambda_1b847252(Source* arFunctor)
{
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
        CombatGroup_CopyTarget(arFunctor->pnewGroup->handler, it);
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_ForEachCombatTarget_lambda_1b847252

// @f4 0x141036330  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_Actor_CopyValues {
struct BSTScatterTableEntry {
    uint32_t Item;
    uint32_t field_4;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_0;
    uint32_t uiSize;
    uint64_t field_8;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

static bool IsEmpty(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* scan_end) { return entry < scan_end && entry->pNext == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_2(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(Sub* sub, uint64_t field, int index, BSTScatterTableEntry* entry, BSTScatterTableEntry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_Actor_CopyValues(BSTScatterTableBase* table, Holder* const& aFunctor) {
    BSTScatterTableEntry* entry = nullptr;
    BSTScatterTableEntry* scan_end = nullptr;
    if (table->pTable != nullptr) {
        entry = table->pTable;
        scan_end = table->pTable + table->uiSize;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    BSTScatterTableEntry* end = nullptr;
    if (table->pTable != nullptr) {
        end = table->pTable + table->uiSize;
    }
    while (entry != end) {
        Sub* sub = &aFunctor->node->sub;
        int slot;
        BSCRC32_GenerateCRC_2(&slot, entry->Item, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_Actor_CopyValues

// @f4 0x141036540  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d {
struct BSTScatterTableEntry {
    uint32_t Item;
    uint32_t field_4;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_0;
    uint32_t uiSize;
    uint64_t field_8;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

static bool IsEmpty(const BSTScatterTableEntry* entry, const BSTScatterTableEntry* scan_end) { return entry < scan_end && entry->pNext == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_2(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(Sub* sub, uint64_t field, int index, BSTScatterTableEntry* entry, BSTScatterTableEntry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(BSTScatterTableBase* table, Holder* const& aFunctor) {
    BSTScatterTableEntry* entry = nullptr;
    BSTScatterTableEntry* scan_end = nullptr;
    if (table->pTable != nullptr) {
        entry = table->pTable;
        scan_end = table->pTable + table->uiSize;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    BSTScatterTableEntry* end = nullptr;
    if (table->pTable != nullptr) {
        end = table->pTable + table->uiSize;
    }
    while (entry != end) {
        Sub* sub = &aFunctor->node->sub;
        int slot;
        BSCRC32_GenerateCRC_2(&slot, entry->Item, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d

// @f4 0x141036680  game/ai/combat/CombatGroup.h:284
namespace ns_CombatCluster_ForEachMember_lambda_670f9290 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct CombatCluster {
    char unknown000[0x10];
    Member MemberArray;

    void CombatCluster_ForEachMember_lambda_670f9290(Arg* arg);
};

void BSTArray_ForEach_lambda_71bcb00b(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void CombatCluster::CombatCluster_ForEachMember_lambda_670f9290(Arg* arFunctor)
{
    Arg* copy = arFunctor;
    BSTArray_ForEach_lambda_71bcb00b(&MemberArray, &copy);
}
}   // namespace ns_CombatCluster_ForEachMember_lambda_670f9290

// @f4 0x1410366b0  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_1afd16f6 {
// src: PC_PDB_2019 0x1410366b0

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    T* pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int iBits; };
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    void Actor_NotifyCombatStateChanged(Actor* aThis, int state);
}
struct CombatMember {
    BSPointerHandle hActor;
    uint8_t pad[0x14];
};
struct BSTArray_CombatMember {
    CombatMember* pBuffer;
    uint8_t pad[8];
    uint32_t iSize;
};
struct CombatGroup {
    uint8_t pad0[0x20];
    BSTArray_CombatMember m_Members;
    int ForEachMemberT(void const* arFunctor, Actor* apIgnoreMember) const;
};

struct ActorRef { Actor* p; };

// src: PC_PDB_2019 0x1410366b0
int CombatGroup::ForEachMemberT(void const* arFunctor, Actor* apIgnoreMember) const
{
    unsigned int i = 0;
    for (; i < m_Members.iSize; ++i)
    {
        BSPointerHandle handle = m_Members.pBuffer[i].hActor;
        {
            NiPointer<Actor> spmember;
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, spmember);
            spmember.pObject = spmember.m_pObject;
            ActorRef ar = { spmember.m_pObject };
            if (ar.p)
            {
                if (ar.p != apIgnoreMember)
                    Actor_NotifyCombatStateChanged(ar.p, ACTOR_COMBAT_STATE_COMBAT);
                releaseActor(ar.p);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_1afd16f6

// @f4 0x141036770  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_22b9f726 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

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


namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};


// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState) throw();
    bool IsInCombatWithActor(Actor* apOther) const throw();
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class CombatHandlePtr_Actor
{
public:
    explicit CombatHandlePtr_Actor(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spObject);
        pObject = spObject;
    }
    operator Actor*() const { return pObject; }
    Actor* operator->() const { return pObject; }

    NiPointer<Actor> spObject;
    Actor* pObject;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x14];
};

// The lambda of this instance: stops at the first member the actor is in combat with.
struct InCombatWithMemberLambda
{
    BSContainer::ForEachResult operator()(Actor* apMember) const
    {
        return pActor->IsInCombatWithActor(apMember) ? BSContainer::Stop : BSContainer::Continue;
    }

    Actor* pActor;
};

// src: PC_PDB_2019 (CombatGroup, 296 bytes: TargetArray at 0x08, MemberArray at 0x20)
class CombatGroup
{
public:
    // CombatGroup::ForEachMemberT<lambda_22b9f7265fb9ea6b6276507ee0e33a30 const>; the map has no name for this instance.
    BSContainer::ForEachResult ForEachMemberT(const InCombatWithMemberLambda& arFunctor, Actor* apIgnoreMember) const;

    unsigned int uiGroupID;                       // 0x00
    unsigned int uiGroupNum;                      // 0x04
    char TargetArray[0x18];                      // 0x08 BSTArray<CombatTarget>
    BSTArray<CombatMember> MemberArray;           // 0x20
};

// Runs the functor on every member actor but the ignored one, until it says stop.
// src: PC_PDB_2019 0x141036770
BSContainer::ForEachResult CombatGroup::ForEachMemberT(const InCombatWithMemberLambda& arFunctor, Actor* apIgnoreMember) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (uint32_t i = 0; i < MemberArray.size && eResult == BSContainer::Continue; ++i)
    {
        CombatHandlePtr_Actor spmember(const_cast<BSTArray<CombatMember>&>(MemberArray)[i].hActor);
        if (spmember && spmember != apIgnoreMember)
            eResult = arFunctor(spmember);
    }
    return eResult;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_22b9f726

// @f4 0x141036850  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_509375cc {
struct Actor;


struct Actor
{
    char pad00[0x20];
    BSHandleRefObject refObj;   // 0x20
    char pad30[0x400];
};


struct CombatHandlePtr
{
    Actor* spObject;   // 0x00
    Actor* pObject;    // 0x08
};

bool __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t* pHandle, Actor** ppOut);
bool TESObjectREFR_IsCellAttached(Actor* pMember);

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct lambda_509375cc0e7aa36f11a4391f60f01685
{
};

struct CombatGroup
{
    char pad00[0x20];
    CombatMember* MemberArray_pBuffer;   // 0x20
    char pad28[0x08];
    uint32_t MemberArray_iSize;   // 0x30

    template <class F>
    BSContainer::ForEachResult ForEachMemberT(const F& arFunctor, Actor* apIgnoreMember) const;
};

// src: PC_PDB_2019 0x141036850
template <>
BSContainer::ForEachResult CombatGroup::ForEachMemberT<lambda_509375cc0e7aa36f11a4391f60f01685>(
    const lambda_509375cc0e7aa36f11a4391f60f01685& arFunctor, Actor* apIgnoreMember) const
{
    int eresult = 1;
    for (uint32_t i = 0; i < MemberArray_iSize && eresult == 1; ++i)
    {
        uint32_t uiHandle = MemberArray_pBuffer[i].handle;
        CombatHandlePtr spmember;
        spmember.spObject = nullptr;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&uiHandle, &spmember.spObject);
        Actor* pMember = spmember.spObject;
        spmember.pObject = spmember.spObject;
        if (pMember)
        {
            if (pMember != apIgnoreMember)
                eresult = !TESObjectREFR_IsCellAttached(pMember);
            pMember->refObj.DecRefCount();
        }
    }
    return (BSContainer::ForEachResult)eresult;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_509375cc

// @f4 0x141036920  game/ai/combat/CombatGroup.h:596
namespace ns_CombatGroup_ForEachMemberT_lambda_9773eb97 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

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


namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};


// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE aeState) throw();
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class CombatHandlePtr_Actor
{
public:
    explicit CombatHandlePtr_Actor(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spObject);
        pObject = spObject;
    }
    operator Actor*() const { return pObject; }
    Actor* operator->() const { return pObject; }

    NiPointer<Actor> spObject;
    Actor* pObject;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    char cData04[0x14];
};

// The lambda of this instance: marks a member as searching.
struct MarkMemberSearchingLambda
{
    void operator()(Actor* apMember) const { apMember->NotifyCombatStateChanged(ACTOR_COMBAT_STATE_SEARCHING); }
};

// src: PC_PDB_2019 (CombatGroup, 296 bytes: TargetArray at 0x08, MemberArray at 0x20)
class CombatGroup
{
public:
    // CombatGroup::ForEachMemberT<lambda_9773eb9778d7d967ee7c993dc64e7363 const>; the map has no name for this instance.
    BSContainer::ForEachResult ForEachMemberT(const MarkMemberSearchingLambda& arFunctor, Actor* apIgnoreMember) const;

    unsigned int uiGroupID;                       // 0x00
    unsigned int uiGroupNum;                      // 0x04
    char TargetArray[0x18];                      // 0x08 BSTArray<CombatTarget>
    BSTArray<CombatMember> MemberArray;           // 0x20
};

// Runs the functor on every member actor but the ignored one.
// src: PC_PDB_2019 0x141036920
BSContainer::ForEachResult CombatGroup::ForEachMemberT(const MarkMemberSearchingLambda& arFunctor, Actor* apIgnoreMember) const
{
    for (uint32_t i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr_Actor spmember(const_cast<BSTArray<CombatMember>&>(MemberArray)[i].hActor);
        if (spmember && spmember != apIgnoreMember)
            arFunctor(spmember);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatGroup_ForEachMemberT_lambda_9773eb97

// @f4 0x1410369d0  game/ai/combat/CombatBlackboard.inl:73
namespace ns_CombatBlackboard_Get_Actor {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// Read-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoReadLock)
struct BSAutoReadLock
{
    BSAutoReadLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForRead(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockRead();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> ActorHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiBufferSize;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T* Get(const CombatBlackboardKey<T>& arKey) const;

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    mutable BSReadWriteLock Lock;   // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1410369d0
template <>
ActorHandleSet* CombatBlackboard::Get<ActorHandleSet>(const CombatBlackboardKey<ActorHandleSet>& arKey) const
{
    BSAutoReadLock lock(&Lock);
    ActorHandleSet* pdata = 0;
    uint32_t uioffset;
    if (Map.m_table.GetAt(&arKey, uioffset) && !(uioffset & 0xf0000000))
        pdata = (ActorHandleSet*)Stack.GetData(uioffset);
    lock.Release();
    return pdata;
}
}   // namespace ns_CombatBlackboard_Get_Actor

// @f4 0x141036af0  game/ai/combat/CombatBlackboard.inl:102
namespace ns_CombatBlackboard_GetData_Actor {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};


// src: symbol map (BSTSet<Key, HashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet;

typedef BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> ActorHandleSet;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // A value slot on a stack: the stack and the slot's offset.  src: reasoned name
    struct Handle
    {
        Handle(CombatBehaviorStack* apStack, uint32_t auiOffset) : pStack(apStack), uiOffset(auiOffset) {}
        // Address of the slot (0 without a stack).  src: reasoned name
        void* GetData() const
        {
            void* pdata = 0;
            if (pStack)
                pdata = pStack->GetData(uiOffset);
            return pdata;
        }

        CombatBehaviorStack* pStack;    // 00
        uint32_t uiOffset;              // 08
    };

    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    Handle Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const Handle handle(this, uiSize);
        uiSize = uinewSize;
        return handle;
    }

    char* pBuffer;              // 00
    uint32_t uiBufferSize;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    T& GetData(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x141036af0
template <>
ActorHandleSet& CombatBlackboard::GetData<ActorHandleSet>(const CombatBlackboardKey<ActorHandleSet>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset = 0;
    if (!Map.m_table.GetAt(&arKey, uiOffset) || (uiOffset & 0xf0000000)) {
        const uint32_t uiobjectSize = arKey.GetSize();
        const CombatBehaviorStack::Handle handle = !(uiOffset & 0xf0000000) ? Stack.Allocate(uiobjectSize)
                                                                             : CombatBehaviorStack::Handle(&Stack, uiOffset & 0x0fffffff);
        uiOffset = handle.uiOffset;
        void* pdata = handle.GetData();
        memset(pdata, 0, uiobjectSize);
        arKey.Construct(pdata);
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    ActorHandleSet& rdata = *(ActorHandleSet*)Stack.GetData(uiOffset);
    lock.Release();
    return rdata;
}
}   // namespace ns_CombatBlackboard_GetData_Actor

// @f4 0x141036e10  bscore/bstarrayalg.h:305
int Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int(void* self, void* arg0, int arg1, void* arg2);

bool IsInArray_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int(void* arArray, void* arValue, void* arFunctor)
{
    return Find_CombatSearchLocation_lambda_9bc4a40e_BSTArrayHeapAllocator_int(arArray, arValue, 0, arFunctor) != -1;
}

// @f4 0x141037010  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_Actor_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry {
    void* field_00;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_Actor_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Actor_BSTSetKeyValuePolicy

// @f4 0x1410370d0  game/ai/combat/CombatObject.h:47
namespace ns_CombatObjectT_Load_CombatCluster {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

NiRefObject* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(void* apThis);

void CombatObjectT_Load_CombatCluster(void* apLoadGameBuffer, NiRefObject** arspCombatObject)
{
	NiRefObject* pNew = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
	NiRefObject* pOld = *arspCombatObject;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->m_uiRefCount);
		*arspCombatObject = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->m_uiRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace ns_CombatObjectT_Load_CombatCluster

// @f4 0x141037120  game/ai/combat/CombatBlackboard.inl:404
namespace ns_CombatBlackboardUtilities_LoadObject_Actor {
class TESFile;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint32_t key, uint32_t seed);
}


// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t formID);

    uint8_t pad08[0x20 - 0x08];
};

// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor)
class Actor : public TESObjectREFR
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    explicit BSPointerHandle(T* apPointer);

    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }
    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }

    Handle m_handle;
};


// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);

    // A handle to the object, or the invalid handle when it cannot have one.  src: reasoned name
    static BSPointerHandle<T> GetHandle(T* apPointer)
    {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = BSUntypedPointerHandle_21_5_hNull;
    }
}

typedef BSPointerHandle<Actor> ActorHandle;

// src: symbol map (BSTScatterTableDefaultHashPolicy)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<ActorHandle, ActorHandle, BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    ActorHandle Item;                // 00
    BSTScatterTableEntry* pNext;      // 08
};

// src: symbol map (BSTScatterTableBase of the BSTSet; layout from the code)
struct BSTScatterTable
{
    void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor();           // Rehash (grows the table)

    static uint32_t CalcHash(const ActorHandle& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey.m_handle.m_handle, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    BSTScatterTableEntry* GetFreeEntry(BSTScatterTableEntry* apEntries)
    {
        BSTScatterTableEntry* free = 0;
        const uint32_t freeCount = uiFree;
        if (freeCount) {
            do {
                uiLastFree = (uiLastFree - 1) & (uiSize - 1);
                BSTScatterTableEntry* candidate = &apEntries[uiLastFree];
                if (!candidate->pNext)
                    free = candidate;
            } while (!free);
            uiFree = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(ActorHandle aKey)
    {
        const uint32_t hash = CalcHash(aKey);
        for (;;) {
            BSTScatterTableEntry* entries = pTable;
            if (entries) {
                const uint32_t mask = uiSize - 1;
                BSTScatterTableEntry* entry = &entries[hash & mask];
                if (!entry->pNext) {
                    BSTScatterTableEntry* sentinel = pTerminator;
                    entry->Item = aKey;
                    entry->pNext = sentinel;
                    --uiFree;
                    return;
                }
                BSTScatterTableEntry* iter = entry;
                do {
                    if (iter->Item == aKey)
                        return;
                    iter = iter->pNext;
                } while (iter != pTerminator);
                BSTScatterTableEntry* free = GetFreeEntry(entries);
                if (free) {
                    BSTScatterTableEntry* home = &entries[CalcHash(entry->Item) & (uiSize - 1)];
                    if (entry == home) {
                        BSTScatterTableEntry* next = entry->pNext;
                        free->Item = aKey;
                        free->pNext = next;
                        entry->pNext = free;
                    } else {
                        BSTScatterTableEntry* prev = home;
                        while (prev->pNext != entry)
                            prev = prev->pNext;
                        memcpy_s(free, sizeof(BSTScatterTableEntry), entry, sizeof(BSTScatterTableEntry));
                        prev->pNext = free;
                        BSTScatterTableEntry* sentinel = pTerminator;
                        entry->Item = aKey;
                        entry->pNext = sentinel;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor();
        }
    }

    uint8_t pad00[0x04];
    uint32_t uiSize;            // 04
    uint32_t uiFree;           // 08
    uint32_t uiLastFree;           // 0c
    BSTScatterTableEntry* pTerminator; // 10
    uint8_t pad18[0x20 - 0x18];
    BSTScatterTableEntry* pTable; // 20
};

// src: symbol map (BSTSet<ActorHandle, BSTScatterTableDefaultHashPolicy>)
template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    uint8_t pad00[0x08];
    BSTScatterTable m_table;    // 08
};

namespace CombatBlackboardUtilities
{
    template <class T>
    void LoadObject(BGSLoadGameBuffer* apBuffer, T& arObject);

    // src: PC_PDB_2019 0x141037120
    template <>
    void LoadObject(BGSLoadGameBuffer* apLoadGameBuffer, BSTSet<ActorHandle, BSTScatterTableDefaultHashPolicy>& arObject)
    {
        const uint32_t isaveGameCount = apLoadGameBuffer->LoadVariableSizedValue();
        for (uint32_t i = 0; i < isaveGameCount; ++i) {
            uint32_t uiFormID = 0;
            apLoadGameBuffer->LoadFormID(uiFormID);
            ActorHandle handle = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(dynamic_cast<Actor*>(TESForm::GetFormByNumericID(uiFormID)));
            arObject.m_table.Insert(handle);
        }
    }
}
}   // namespace ns_CombatBlackboardUtilities_LoadObject_Actor

// @f4 0x141037340  game/ai/combat/CombatBlackboard.inl:423
namespace ns_CombatBlackboardUtilities_MergeObjects_Actor {
// src: reasoned layout from this function: the second argument (the target at +8)
struct PointerTargetOwner {
    uint8_t unk00[8];
    uint8_t target[8];   // 08
};

void BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(void* target, void* argument);   // handles the target

// src: the function's name is not known. Passes owner + 8 and the address of a pointer to the first argument to
// BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d, then returns true.
bool CombatBlackboardUtilities_MergeObjects_Actor(void* arObject1, PointerTargetOwner* arObject2)
{
    void* copy = arObject1;
    void* pointer = &copy;
    BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(arObject2->target, &pointer);
    return true;
}
}   // namespace ns_CombatBlackboardUtilities_MergeObjects_Actor

// @f4 0x141037770  game/ai/combat/CombatGroup.h:582
namespace ns_CombatGroup_NotifyMembers_CombatActorKilledEvent {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiPointer_Actor;

extern "C" {
void __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, NiPointer_Actor* outActor);
void CombatEventSource_NotifyInternal_CombatActorKilledEvent(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct BSTArray_CombatMember {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int iSize;
};

struct NiRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    NiRefObject refObject;
    char pad1[0x2F8];
    CombatController* pCombatController;
};

struct NiPointer_Actor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointer_Actor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    BSTArray_CombatMember BSTArray_CombatMember;

    template <class T> void NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x141037770
{
    for (unsigned int i = 0; i < BSTArray_CombatMember.iSize; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = BSTArray_CombatMember.pBuffer[i].handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                CombatEventSource_NotifyInternal_CombatActorKilledEvent(pCombatController, &arEvent);
            NiRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace ns_CombatGroup_NotifyMembers_CombatActorKilledEvent

// @f4 0x141037830  game/ai/combat/CombatGroup.h:582
namespace ns_CombatGroup_NotifyMembers_CombatGroupMergedEvent {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct NiPointer_Actor;

extern "C" {
void __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(unsigned int* handle, NiPointer_Actor* outActor);
void CombatEventSource_NotifyInternal_CombatGroupMergedEvent(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct BSTArray_CombatMember {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int iSize;
};

struct NiRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    NiRefObject refObject;
    char pad1[0x2F8];
    CombatController* pCombatController;
};

struct NiPointer_Actor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointer_Actor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    BSTArray_CombatMember BSTArray_CombatMember;

    template <class T> void NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x141037830
{
    for (unsigned int i = 0; i < BSTArray_CombatMember.iSize; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = BSTArray_CombatMember.pBuffer[i].handle;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                CombatEventSource_NotifyInternal_CombatGroupMergedEvent(pCombatController, &arEvent);
            NiRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace ns_CombatGroup_NotifyMembers_CombatGroupMergedEvent

// @f4 0x1410378f0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSWorldLocation {
uint32_t ArrayPartitionRecursive_BGSWorldLocation(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSWorldLocation(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_BGSWorldLocation(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BGSWorldLocation(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSWorldLocation(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_BGSWorldLocation(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_BGSWorldLocation

// @f4 0x1410379e0  game/ai/combat/CombatBlackboard.inl:403
namespace ns_CombatBlackboardUtilities_SaveObject_BSTSet_Actor {
struct Source;

void BGSSaveGameBuffer_SaveVariableSizedValue(Source* source, uint32_t diff);
void BSTScatterTableBase_ForEachImpl_lambda_39929875(uint32_t* field, Source**** sourceChain);

struct BSTSet_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5
{
    uint8_t unknown000[8];
    uint32_t unknown008;
    uint32_t uiSize;
    uint32_t uiFree;
};

void CombatBlackboardUtilities_SaveObject_Actor(Source* apSaveGameBuffer, BSTSet_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* arObject)
{
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, arObject ? arObject->uiSize - arObject->uiFree : 0);

    Source** sourceRef = &apSaveGameBuffer;
    Source*** chain = &sourceRef;
    BSTScatterTableBase_ForEachImpl_lambda_39929875(&arObject->unknown008, &chain);
}
}   // namespace ns_CombatBlackboardUtilities_SaveObject_BSTSet_Actor

// @f4 0x141037a30  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup {
struct BSPointerHandle_Actor {
    uint32_t iBits;
    BSPointerHandle_Actor() : iBits(0) {}
    BSPointerHandle_Actor(const BSPointerHandle_Actor& o) : iBits(o.iBits) {}
};

struct BSTScatterTableEntry {
    BSPointerHandle_Actor Item;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const BSPointerHandle_Actor& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_Actor(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const BSPointerHandle_Actor* key);
};

// src: PC_PDB_2019 0x141037a30
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSPointerHandle_Actor* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item.iBits == aKey->iBits) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_Actor(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Item.iBits, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup

// @f4 0x141037b60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(BSTScatterTableBase* object, void* first, uint32_t key, layout::BSPointerHandle_Actor* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(BSTScatterTableBase* object, layout::BSPointerHandle_Actor* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, aKey->iBits, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup

// @f4 0x141037bf0  bscore/bstarrayalg.inl:336
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_Actor_SecondObjectSortingFunctor(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_Actor_SecondObjectSortingFunctor(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_Actor_SecondObjectSortingFunctor(entries, entry);
    if (index != -1)
        BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert(entries, index, entry);
    return index;
}

// @f4 0x141037c60  game/ai/combat/CombatObject.h:106
namespace ns_AutoRegisterCombatObject_CombatCluster_ctor {
struct Manager {
    char field_0000[0x3018];
    void* pTable;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

extern char AutoRegisterFactory_vftable_CombatCluster;
extern char AutoRegisterCombatObject_CombatCluster_vftable;
extern unsigned int CombatCluster_GetClassType_uiclassType;
extern unsigned int CombatCluster_GetClassType_local_static_guard;

unsigned int CombatObjectBase_GenerateClassType(const char* name);
Holder* BSTSingletonImplicit_QInstance_CombatObjectBase();
void BSCRC32_GenerateCRC_2(unsigned int* result, unsigned int key, int flag);
bool BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void BSTScatterTableBase_Rehash_CombatObjectBase_512(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* AutoRegisterCombatObject_CombatCluster_ctor(Registrant* object)
{
    if ((CombatCluster_GetClassType_local_static_guard & 1) == 0) {
        CombatCluster_GetClassType_local_static_guard |= 1;
        CombatCluster_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCluster");
    }
    unsigned int handle;
    unsigned int id = CombatCluster_GetClassType_uiclassType;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &AutoRegisterFactory_vftable_CombatCluster;
    Manager* manager = &BSTSingletonImplicit_QInstance_CombatObjectBase()->manager;
    BSCRC32_GenerateCRC_2(&handle, id, 0);
    id = handle;
    while (!BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement(manager, manager->pTable, id, &key, &target, &extra)) {
        BSTScatterTableBase_Rehash_CombatObjectBase_512(manager);
    }
    object->vtable = &AutoRegisterCombatObject_CombatCluster_vftable;
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCluster_ctor

// @f4 0x141037d50  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_CombatCluster {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCluster;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatCluster, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_CombatCluster

// @f4 0x141037da0  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_CombatCluster {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatCluster;
class CombatObjectBase;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_CombatObjectBase();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    BSTSingletonImplicit_QInstance_CombatObjectBase()->creators.BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_CombatCluster

// @f4 0x141037df0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_float_ctor_uint_CombatGroup_2 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<float>: a BSTArray<float, BSScrapArrayAllocator>.
class FloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    FloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
FloatScrapArray* FloatScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(float));
    return this;
}
}   // namespace ns_BSScrapArray_float_ctor_uint_CombatGroup_2

// @f4 0x141037e60  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_float_BGSWorldLocation_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSTTuple_float_BGSWorldLocation_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BGSWorldLocation_ctor

// @f4 0x141037e90  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSTTuple_Actor_float_ctor_CombatGroup {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSTTuple_Actor_float_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSTTuple_Actor_float_ctor_CombatGroup

// @f4 0x141037ec0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_ClusterMember_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<ClusterMember>: a BSTArray<ClusterMember, BSScrapArrayAllocator>.
class ClusterMemberScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    ClusterMemberScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ClusterMemberScrapArray* ClusterMemberScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 32  /* sizeof(ClusterMember) */);
    return this;
}
}   // namespace ns_BSScrapArray_ClusterMember_ctor

// @f4 0x141037f30  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_CombatStrengthActorData_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<CombatStrengthActorData>: a BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>.
class CombatStrengthActorDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    CombatStrengthActorDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
CombatStrengthActorDataScrapArray* CombatStrengthActorDataScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 24  /* sizeof(CombatStrengthActorData) */);
    return this;
}
}   // namespace ns_BSScrapArray_CombatStrengthActorData_ctor

// @f4 0x141037fa0  bscore/BSTArray.inl:56
namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup_2 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// The engine's array of four-byte elements whose storage comes from a scrap heap.  src: reasoned name
class ScrapArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                   uint32_t count, uint32_t itemSize);

ScrapArray* BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup_2(ScrapArray* array, uint32_t aiReserveSize)
{
    array->scrapHeap = 0;
    array->items = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->base);
    ScrapArrayAllocatorFunctor allocator(array);
    BSTArrayBase_InitialReserve(&array->base, allocator, aiReserveSize, sizeof(uint32_t));
    return array;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_uint_CombatGroup_2

// @f4 0x141038010  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_ctor

// @f4 0x141038040  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor_CombatGroup {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_ctor_CombatGroup

// @f4 0x141038070  bscore/BSTArray.inl:56
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<ClusterMember, BSScrapArrayAllocator>
class ClusterMemberScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    ClusterMemberScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
ClusterMemberScrapBSTArray* ClusterMemberScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 32  /* sizeof(ClusterMember) */);
    return this;
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_ctor

// @f4 0x1410380e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ctor

// @f4 0x141038100  bscore/BSTArray.inl:56
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_ctor {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor18ByteEntries(uint8_t* fields, uint32_t aiReserveSize) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, aiReserveSize, 0x18);
    return fields;
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_ctor

// @f4 0x141038170  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141038190  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatMember_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatMember_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410381b0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410381d0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatTarget_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatTarget_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1410382a0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSTTuple3 {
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

void* BSTObjectArena_ctor_BSTTuple3(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_BSTTuple3

// @f4 0x1410382e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_CombatMember {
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

void* BSTObjectArena_ctor_CombatMember(void* apArg1)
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
}   // namespace ns_BSTObjectArena_ctor_CombatMember

// @f4 0x1410383a0
namespace ns_BSTSet_ctor_Actor {
#pragma pack(push, 4)

// The default sub-object.  src: reasoned name
extern "C" char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor[];

// Initialises the object from the source.  src: reasoned name
extern "C" void BSTSetBase_CopyTo_Actor(void* aSource, void* aSelf);

// The object being constructed.  src: reasoned name
struct BSTSet_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5
{
    char pad000[0x0c];
    unsigned long long m_u0c;  // 0x0c
    unsigned int uiLastFree;        // 0x14
    void* pTerminator;               // 0x18
    char pad020[0x08];
    void* pTable;               // 0x28
};

#pragma pack(pop)

// Initialises the object from the source record.
// src: reasoned name
BSTSet_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* BSTSet_ctor_BSPointerHandle(BSTSet_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5* self, void* a2)
{
    self->m_u0c = 0;
    self->uiLastFree = 0;
    self->pTerminator = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor;
    self->pTable = NULL;
    BSTSetBase_CopyTo_Actor(a2, self);
    return self;
}
}   // namespace ns_BSTSet_ctor_Actor

// @f4 0x141038400  bscore/bstset.h:61
namespace ns_BSTSetBase_ctor_Actor {
// The global default data block.  src: data in the executable
extern "C" char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor[];

// The initialiser.  src: traced callee
extern "C" void BSTSetBase_CopyTo_Actor(void* pSource, void* pSelf);

// The object being initialised.  src: reasoned name
struct BSTSetBase {
    uint8_t m_pad000[0xc];
    uint32_t uiSize;   // +0x0c
    uint32_t uiFree;   // +0x10
    uint32_t uiLastFree;   // +0x14
    void* pTerminator;      // +0x18
    uint8_t m_pad20[8];
    void* pTable;      // +0x28
};

// Initialises the object and forwards to the assigner.  src: reasoned name
BSTSetBase* BSTSetBase_ctor_Actor(BSTSetBase* self, void* aRhs)
{
    self->uiSize = 0;
    self->uiFree = 0;
    self->uiLastFree = 0;
    self->pTerminator = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor;
    self->pTable = 0;
    BSTSetBase_CopyTo_Actor(aRhs, self);
    return self;
}
}   // namespace ns_BSTSetBase_ctor_Actor

// @f4 0x1410384e0  game/ai/combat/CombatBlackboard.inl:513
namespace ns_CombatBlackboardKey_ctor_Actor {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle {};
struct BSTScatterTableDefaultHashPolicy {};
template <class T, class P> class BSTSet {};

// src: RTTI (CombatBlackboardKey base); default constructor is CombatBlackboardMemberBase_ctor
class CombatBlackboardKeyBase_CombatBlackboardMemberBase_ctor
{
public:
    CombatBlackboardKeyBase_CombatBlackboardMemberBase_ctor() throw();
    virtual ~CombatBlackboardKeyBase_CombatBlackboardMemberBase_ctor();
};

void* BSTSingletonImplicit_CombatBlackboardManager_QInstance() throw();
void CombatBlackboardManager_AddMember(void* owner, void* key) throw();

template <class T>
class CombatBlackboardKey : public CombatBlackboardKeyBase_CombatBlackboardMemberBase_ctor
{
public:
    CombatBlackboardKey() throw();
    virtual ~CombatBlackboardKey() throw() {}
};

typedef CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> > Key;

template <class T>
CombatBlackboardKey<T>::CombatBlackboardKey() throw()
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x71;
    CombatBlackboardManager_AddMember(BSTSingletonImplicit_CombatBlackboardManager_QInstance(), this);
    etMemContextS = saved;
}

template class CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTScatterTableDefaultHashPolicy> >;
}   // namespace ns_CombatBlackboardKey_ctor_Actor

// @f4 0x141038550  game/ai/combat/CombatBlackboard.h:54
// Base constructor of the object.
void CombatBlackboardMemberBase_ctor(ConstructedObject* object);

extern const char CombatBlackboardMember_vftable_Actor;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBlackboardMember_ctor_Actor(ConstructedObject* object)
{
    CombatBlackboardMemberBase_ctor(object);
    object->vtable = &CombatBlackboardMember_vftable_Actor;
    return object;
}

// @f4 0x141038670  bscore/BSPrecisionTimer.h:36


extern float BSPrecisionTimer_fFrequencyMS;
unsigned __int64 BSPrecisionTimer_GetTimer();

BSPrecisionTimer* BSPrecisionTimer_ctor(BSPrecisionTimer* apThis, float afTarget)
{
	unsigned __int64 timer = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = timer;
	apThis->iStartTime = v0;
	float v1 = BSPrecisionTimer_fFrequencyMS * afTarget;
	apThis->iTargetTime = (__int64)(v1);
	return apThis;
}

// @f4 0x141038910  game/ai/combat/CombatGroup.h:171
namespace ns_CombatMember_ctor {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() throw() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : iBits(other.iBits) {}
    uint32_t iBits;
};


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* ap) throw();
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern ActorHandle BSUntypedPointerHandle_21_5_hNull;    // the null handle

template <class T>
class NiPointer
{
public:
    NiPointer(T* pObject = 0) throw()
    {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    T* m_pObject;
};


class CombatCluster : public NiRefObject
{
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT() throw() : iFlags(0) {}
    T iFlags;
};

class CombatActor
{
public:
    CombatActor(Actor* apActor) throw()
        : fWeightedDPS(-1.0f), fCombatStrength(-1.0f)
    {
        if (apActor && (apActor->m_uiRefCount & 0x3ff) == 0)
            hActor = BSUntypedPointerHandle_21_5_hNull;
        else
        {
            ActorHandle tmp = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
            hActor = tmp;
        }
    }

    ActorHandle hActor;     // 0x00
    float fWeightedDPS;     // 0x04
    float fCombatStrength;  // 0x08
    CombatFlagsT<int> Flags; // 0x0c
};

class CombatMember : public CombatActor
{
public:
    CombatMember(Actor* apActor);

    NiPointer<CombatCluster> spCluster;     // 0x10
};

// src: PC_PDB_2019 0x141038910
CombatMember::CombatMember(Actor* apActor) : CombatActor(apActor)
{
}
}   // namespace ns_CombatMember_ctor

// @f4 0x141038a90  game/ai/combat/CombatGroup.cpp:3723
float TESObjectREFR_GetHealth(uint64_t);

CombatStrengthActorData* CombatStrengthActorData_ctor(CombatStrengthActorData* self, uint64_t apCombatActor, uint64_t apActor)
{
    self->pCombatActor = reinterpret_cast<CombatActor*>(apCombatActor);
    self->pActor = reinterpret_cast<Actor*>(apActor);
    const float callResult1 = TESObjectREFR_GetHealth(apActor);
    self->fHealth = callResult1;
    return self;
}

// @f4 0x141038ac0
namespace ns_CombatTarget_ctor_CombatGroup {
struct BSPointerHandle_Actor { unsigned int iBits; };   // the members used here
struct CombatFlagsT_int { int Flags; };   // the members used here
struct CombatTarget   // the members used here
{
    BSPointerHandle_Actor hActor;   // 0x00
    float fWeightedDPS;   // 0x04
    float fCombatStrength;   // 0x08
    CombatFlagsT_int Flags;   // 0x0c
    DetectionLevels DetectionLevel;   // 0x10
    float fStealthPoints;   // 0x14
    BGSWorldLocation LastKnownLocation;   // 0x18
    BGSWorldLocation LastDetectedLocation;   // 0x30
    BGSWorldLocation LastSeenLocation;   // 0x48
    BGSWorldLocation LastVisibleLocation;   // 0x60
    BGSWorldLocation LastAttackLocation;   // 0x78
    BGSWorldLocation LastDetectedEventLocation;   // 0x90
    AITimeStamp fLastSeenTimeStamp;   // 0xa8
    AITimeStamp fLastDetectedTimeStamp;   // 0xac
    AITimeStamp fLastKnownTimeStamp;   // 0xb0
    AITimeStamp fLastAttackTimeStamp;   // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;   // 0xb8
    AITimeStamp fSuspectedTimeStamp;   // 0xbc
    AITimeStamp fLostTimeStamp;   // 0xc0
    BSPointerHandle_Actor hDetectingMember;   // 0xc4
    unsigned short usAttackerCount;   // 0xc8
};

CombatTarget* CombatTarget_ctor_CombatGroup(CombatTarget* self,CombatTarget* argument2)

{

  self->hActor.iBits = argument2->hActor.iBits;

  *reinterpret_cast<uint32_t*>(&self->fWeightedDPS) = *reinterpret_cast<uint32_t*>(&argument2->fWeightedDPS);

  *reinterpret_cast<uint32_t*>(&self->fCombatStrength) = *reinterpret_cast<uint32_t*>(&argument2->fCombatStrength);

  self->Flags.Flags = argument2->Flags.Flags;

  *reinterpret_cast<uint32_t*>(&self->DetectionLevel) = *reinterpret_cast<uint32_t*>(&argument2->DetectionLevel);

  *reinterpret_cast<uint32_t*>(&self->fStealthPoints) = *reinterpret_cast<uint32_t*>(&argument2->fStealthPoints);

  *reinterpret_cast<uint32_t*>(&self->LastKnownLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastKnownLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&self->LastKnownLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastKnownLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&self->LastKnownLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastKnownLocation.Point.z);

  self->LastKnownLocation.pSpace = argument2->LastKnownLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&self->LastDetectedLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&self->LastDetectedLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&self->LastDetectedLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedLocation.Point.z);

  self->LastDetectedLocation.pSpace = argument2->LastDetectedLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&self->LastSeenLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastSeenLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&self->LastSeenLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastSeenLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&self->LastSeenLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastSeenLocation.Point.z);

  self->LastSeenLocation.pSpace = argument2->LastSeenLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&self->LastVisibleLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastVisibleLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&self->LastVisibleLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastVisibleLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&self->LastVisibleLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastVisibleLocation.Point.z);

  self->LastVisibleLocation.pSpace = argument2->LastVisibleLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&self->LastAttackLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastAttackLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&self->LastAttackLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastAttackLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&self->LastAttackLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastAttackLocation.Point.z);

  self->LastAttackLocation.pSpace = argument2->LastAttackLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&self->LastDetectedEventLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedEventLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&self->LastDetectedEventLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedEventLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&self->LastDetectedEventLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedEventLocation.Point.z);

  self->LastDetectedEventLocation.pSpace = argument2->LastDetectedEventLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&self->fLastSeenTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastSeenTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&self->fLastDetectedTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastDetectedTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&self->fLastKnownTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastKnownTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&self->fLastAttackTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastAttackTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&self->fLastDetectedEventTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastDetectedEventTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&self->fSuspectedTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fSuspectedTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&self->fLostTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLostTimeStamp.fTimeStamp);

  self->hDetectingMember.iBits = argument2->hDetectingMember.iBits;

  self->usAttackerCount = argument2->usAttackerCount;

  return self;

}
}   // namespace ns_CombatTarget_ctor_CombatGroup

// @f4 0x141038c20  game/ai/combat/CombatGroup.h:103
namespace ns_CombatTarget_ctor_CombatGroup_2 {

extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

class BGSWorldLocation {
public:
    BGSWorldLocation() {
        Point.x = NiPoint3_ZERO;
        Point.y = NiPoint3_ZERO_y;
        Point.z = NiPoint3_ZERO_z;
        pSpace = 0;
    }

    NiPoint3 Point;
    TESForm* pSpace;
};

class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}

    float fTimeStamp;
};

class DetectionLevels {
public:
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}

    short sVisualLevel;
    short sSoundLevel;
};

class CombatActor {
public:
    CombatActor() : hActor(0), Flags(0) {}

    unsigned hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int Flags;
};

class CombatTarget : public CombatActor {
public:
    CombatTarget();

    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
};

// src: PC_PDB_2019 0x141038c20
CombatTarget::CombatTarget() : hDetectingMember(0) {}
}   // namespace ns_CombatTarget_ctor_CombatGroup_2

// @f4 0x141038da0  bscore/BSTScatterTable.h:851
namespace ns_BSTScatterTableBase_ConstIterator_ctor_Actor_BSTSetKeyValuePolicy {
// Private stand-in (Q5 debt): a two-pointer record.
struct BSTScatterTableBase_ConstIterator {
    void* pCurr;
    void* pEnd;
};

// Initializes the record from the two arguments and returns it.
BSTScatterTableBase_ConstIterator* BSTScatterTableBase_ConstIterator_ctor_Actor_BSTSetKeyValuePolicy(BSTScatterTableBase_ConstIterator* self, void* apCurr, void* apEnd)
{
    self->pCurr = apCurr;
    self->pEnd = apEnd;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_Actor_BSTSetKeyValuePolicy

// @f4 0x141038db0  bscore/BSTObjectArena.h:526
namespace ns_BSTObjectArena_Iterator_ctor_BSTTuple3_uint_float_128_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct BSTObjectArena_Iterator {
    void* pCurrPos;
    void* pCurrPage;
};

// Initializes the record from the two arguments and returns it.
BSTObjectArena_Iterator* BSTObjectArena_Iterator_ctor_BSTTuple3_uint_float_128_Page(BSTObjectArena_Iterator* self, void* apCurrPos, void* apCurrPage)
{
    self->pCurrPos = apCurrPos;
    self->pCurrPage = apCurrPage;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_BSTTuple3_uint_float_128_Page

// @f4 0x141038dc0  bscore/BSTObjectArena.h:474

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_CombatGroup(TargetStruct* self, TargetStruct* aRhs)
{
    self->unk00 = aRhs->unk00;
    self->unk08 = aRhs->unk08;

    return self;
}

// @f4 0x141038de0  bscore/BSTObjectArena.h:526
namespace ns_BSTObjectArena_Iterator_ctor_BSTTuple_Actor_CombatMember_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct BSTObjectArena_Iterator {
    void* pCurrPos;
    void* pCurrPage;
};

// Initializes the record from the two arguments and returns it.
BSTObjectArena_Iterator* BSTObjectArena_Iterator_ctor_BSTTuple_Actor_CombatMember_Page(BSTObjectArena_Iterator* self, void* apCurrPos, void* apCurrPage)
{
    self->pCurrPos = apCurrPos;
    self->pCurrPage = apCurrPage;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_BSTTuple_Actor_CombatMember_Page

// @f4 0x141038df0  bscore/BSTObjectArena.h:474

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_BSTTuple_Actor_CombatMember_32(TargetStruct* self, TargetStruct* aRhs)
{
    self->unk00 = aRhs->unk00;
    self->unk08 = aRhs->unk08;

    return self;
}

// @f4 0x141038e10  bscore/BSTObjectArena.h:55
uint64_t BSTObjectArena_Page_ctor_BSTTuple3(uint64_t self, uint64_t appTail)
{
    *reinterpret_cast<uint64_t*>(self + 0x600) = 0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(appTail);
    *reinterpret_cast<uint64_t*>(value2) = self;
    *reinterpret_cast<uint64_t*>(appTail) = self + 0x600;
    return self;
}

// @f4 0x141038e30  bscore/BSTObjectArena.h:55
// Appends the node to the intrusive list whose head/tail link is held in appTail.
// The node's forward link lives at offset 0x200.
void* BSTObjectArena_Page_ctor_BSTTuple(void* aNode, void** appTail)
{
    void** nodeNext = (void**)((uintptr_t)aNode + 0x200);
    *nodeNext = nullptr;

    void** previousNext = (void**)*appTail;
    *previousNext = aNode;

    *appTail = nodeNext;
    return aNode;
}

// @f4 0x141038e50
namespace ns_AutoRegisterCombatObject_CombatCluster_dtor {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCluster_dtor

// @f4 0x141038e60
namespace ns_AutoRegisterCreator_dtor_CombatCluster {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_CombatCluster

// @f4 0x141038e70
namespace ns_AutoRegisterFactory_dtor_CombatCluster {
// Object whose vtable is installed here (src: RTTI IBSTCreator<CombatObjectBase>).
struct IBSTCreator_CombatObjectBase {
    const void* const* vtable;
};

// vtable of IBSTCreator<CombatObjectBase> (src: RTTI .?AU?$IBSTCreator@VCombatObjectBase@@@@)
extern const void* const IBSTCreator_CombatObjectBase_vftable[];

// src: RTTI (constructor of IBSTCreator<CombatObjectBase> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_CombatObjectBase(IBSTCreator_CombatObjectBase* object)
{
    object->vtable = IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_CombatCluster

// @f4 0x141038e80
namespace ns_BSScrapArray_BSTTuple_float_BGSWorldLocation_dtor {
struct BSScrapArray_BSTTuple_float_BGSWorldLocation {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_float_BGSWorldLocation_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSTTuple_float_BGSWorldLocation* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSTTuple_float_BGSWorldLocation::BSScrapArray_BSTTuple_float_BGSWorldLocation_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_float_BGSWorldLocation_dtor

// @f4 0x141038eb0
namespace ns_BSScrapArray_ClusterMember_dtor {
struct BSScrapArray_ClusterMember {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_ClusterMember_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_ClusterMember* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_ClusterMember::BSScrapArray_ClusterMember_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_ClusterMember_dtor

// @f4 0x141038ee0
namespace ns_BSScrapArray_CombatStrengthActorData_dtor {
struct BSScrapArray_CombatStrengthActorData {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_CombatStrengthActorData_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_CombatStrengthActorData* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_CombatStrengthActorData::BSScrapArray_CombatStrengthActorData_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_CombatStrengthActorData_dtor

// @f4 0x141038f10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_dtor {
struct BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator::BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_dtor

// @f4 0x141038f40  bscore/BSTArray.inl:155
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_dtor {
struct BSTArray_ClusterMember_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_ClusterMember_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_ClusterMember_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_ClusterMember_BSScrapArrayAllocator::BSTArray_ClusterMember_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_dtor

// @f4 0x141038f70  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_dtor {
struct CombatSearchDoor;  // CombatSearchDoor
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatSearchDoorArray::BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_dtor

// @f4 0x141038fb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_dtor {
struct BSTArray_CombatStrengthActorData_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_CombatStrengthActorData_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator::BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_dtor

// @f4 0x141038fe0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_dtor {
struct NiPointer_CombatCluster { RefBase* m_pObject; };

struct BSTArray_NiPointer_CombatCluster {
    NiPointer_CombatCluster* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_CombatCluster::BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_dtor() {
    NiPointer_CombatCluster* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_dtor

// @f4 0x141039050  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_dtor {


// An element of the array; its fields are not identified yet.
class CombatMember
{
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<NiRefObject> unk10;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x141039050
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<CombatMember, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_dtor

// @f4 0x1410390d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_dtor {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatSearchLocationArray::BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_dtor

// @f4 0x141039110  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_dtor {
struct CombatTarget;  // CombatTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatTarget_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatTargetArray::BSTArray_CombatTarget_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_dtor

// @f4 0x141039200  bscore/BSTObjectArena.h:149
// One queued 12-byte message.
struct QueuedItem {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct QueueBlock {
    QueuedItem cBuffer[128];
    QueueBlock* pNext;
};

struct ScrapBlockAllocator {
    void* pScrapHeap;

    void BSTObjectArenaScrapAlloc_Deallocate(QueueBlock* block);
    void BSTObjectArenaScrapAllocBase_dtor();
};

// A block-linked message queue whose blocks come from the scrap heap.
struct BlockMessageQueue {
    ScrapBlockAllocator allocator;
    QueueBlock* pHead;
    QueueBlock** ppTail;
    QueueBlock* pCurr;
    QueueBlock* pAvail;
    QueuedItem* pCurrAddPos;
    QueuedItem* pCurrHeadPos;
    uint32_t count;

    void ReleaseHeadBlock() {
        QueueBlock* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        allocator.BSTObjectArenaScrapAlloc_Deallocate(pHead);
        pHead = next;
    }

    void BSTObjectArena_dtor_BSTTuple3();
};

void BlockMessageQueue::BSTObjectArena_dtor_BSTTuple3() {
    while (count != 0) {
        ++pCurrHeadPos;
        if (pCurrHeadPos >= pHead->cBuffer + 128)
            ReleaseHeadBlock();
        --count;
    }
    while (pHead)
        ReleaseHeadBlock();
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    while (pAvail) {
        QueueBlock* next = pAvail->pNext;
        allocator.BSTObjectArenaScrapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
    allocator.BSTObjectArenaScrapAllocBase_dtor();
}

// @f4 0x141039320  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_CombatMember {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    ArenaSlot cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    ArenaSlot* pCurrAddPos;        // 28
    ArenaSlot* pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);
void BSTObjectArenaScrapAllocBase_dtor(BSTObjectArena* arena);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->pHead = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_CombatMember(BSTObjectArena* arena)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 32) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    while (arena->pAvail) {
        BSTObjectArena_Page* next = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_CombatMember

// @f4 0x141039450  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor

// @f4 0x1410395d0
namespace ns_CombatCluster_dtor {
extern void CombatObjectBase_dtor(uint64_t);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void CombatCluster_dtor(uint64_t self)
{
  uint64_t allocPtr = self + 0x10;
  if (*(int64_t *)allocPtr != 0) {
    BSTArrayHeapAllocator_Deallocate(allocPtr);
    *(uint32_t *)(allocPtr + 0x10) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(allocPtr + 0x10));
  BSTArrayHeapAllocator_dtor(allocPtr);
  CombatObjectBase_dtor(self);
  return;
}
}   // namespace ns_CombatCluster_dtor

// @f4 0x141039670  bssystem/BSTSmartPointer.h:175
// A reference-counted object with a virtual destructor; the count lives at +0x80.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    char unknown008[0x78];
    volatile long iRefCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_CombatGroup(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_CombatGroup(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->iRefCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->iRefCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x1410396c0  gamebryo/corelibs/nimain/nismartpointer.h:143
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_CombatCluster_operator_assign_CombatGroup(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto ptmp = *destination;
    if (ptmp != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (ptmp && _InterlockedDecrement(&ptmp->referenceCount) == 0) {
            ptmp->OnLastReference();
        }
    }
    return destination;
}

// @f4 0x141039700  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatCluster_operator_assign_CombatGroup_2 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct NiPointer_CombatCluster {
    NiRefObject* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
NiPointer_CombatCluster* NiPointer_CombatCluster_operator_assign_CombatGroup_2(NiPointer_CombatCluster* self, NiRefObject* apObject)
{
    NiRefObject* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatCluster_operator_assign_CombatGroup_2

// @f4 0x141039740  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_CombatGroupDetectionListener_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct NiPointer_CombatGroupDetectionListener {
    NiRefObject* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
NiPointer_CombatGroupDetectionListener* NiPointer_CombatGroupDetectionListener_operator_assign(NiPointer_CombatGroupDetectionListener* self, NiRefObject* apObject)
{
    NiRefObject* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_CombatGroupDetectionListener_operator_assign

// @f4 0x141039810
namespace ns_CombatTarget_operator_assign {
struct BSPointerHandle_Actor { unsigned int iBits; };   // the members used here
struct CombatFlagsT_int { int Flags; };   // the members used here
struct CombatTarget   // the members used here
{
    BSPointerHandle_Actor hActor;   // 0x00
    float fWeightedDPS;   // 0x04
    float fCombatStrength;   // 0x08
    CombatFlagsT_int Flags;   // 0x0c
    DetectionLevels DetectionLevel;   // 0x10
    float fStealthPoints;   // 0x14
    BGSWorldLocation LastKnownLocation;   // 0x18
    BGSWorldLocation LastDetectedLocation;   // 0x30
    BGSWorldLocation LastSeenLocation;   // 0x48
    BGSWorldLocation LastVisibleLocation;   // 0x60
    BGSWorldLocation LastAttackLocation;   // 0x78
    BGSWorldLocation LastDetectedEventLocation;   // 0x90
    AITimeStamp fLastSeenTimeStamp;   // 0xa8
    AITimeStamp fLastDetectedTimeStamp;   // 0xac
    AITimeStamp fLastKnownTimeStamp;   // 0xb0
    AITimeStamp fLastAttackTimeStamp;   // 0xb4
    AITimeStamp fLastDetectedEventTimeStamp;   // 0xb8
    AITimeStamp fSuspectedTimeStamp;   // 0xbc
    AITimeStamp fLostTimeStamp;   // 0xc0
    BSPointerHandle_Actor hDetectingMember;   // 0xc4
    unsigned short usAttackerCount;   // 0xc8
};

CombatTarget* CombatTarget_operator_assign(CombatTarget* argument1,CombatTarget* argument2)

{

  argument1->hActor.iBits = argument2->hActor.iBits;

  *reinterpret_cast<uint32_t*>(&argument1->fWeightedDPS) = *reinterpret_cast<uint32_t*>(&argument2->fWeightedDPS);

  *reinterpret_cast<uint32_t*>(&argument1->fCombatStrength) = *reinterpret_cast<uint32_t*>(&argument2->fCombatStrength);

  argument1->Flags.Flags = argument2->Flags.Flags;

  *reinterpret_cast<uint32_t*>(&argument1->DetectionLevel) = *reinterpret_cast<uint32_t*>(&argument2->DetectionLevel);

  *reinterpret_cast<uint32_t*>(&argument1->fStealthPoints) = *reinterpret_cast<uint32_t*>(&argument2->fStealthPoints);

  *reinterpret_cast<uint32_t*>(&argument1->LastKnownLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastKnownLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&argument1->LastKnownLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastKnownLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&argument1->LastKnownLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastKnownLocation.Point.z);

  argument1->LastKnownLocation.pSpace = argument2->LastKnownLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&argument1->LastDetectedLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&argument1->LastDetectedLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&argument1->LastDetectedLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedLocation.Point.z);

  argument1->LastDetectedLocation.pSpace = argument2->LastDetectedLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&argument1->LastSeenLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastSeenLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&argument1->LastSeenLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastSeenLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&argument1->LastSeenLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastSeenLocation.Point.z);

  argument1->LastSeenLocation.pSpace = argument2->LastSeenLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&argument1->LastVisibleLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastVisibleLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&argument1->LastVisibleLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastVisibleLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&argument1->LastVisibleLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastVisibleLocation.Point.z);

  argument1->LastVisibleLocation.pSpace = argument2->LastVisibleLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&argument1->LastAttackLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastAttackLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&argument1->LastAttackLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastAttackLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&argument1->LastAttackLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastAttackLocation.Point.z);

  argument1->LastAttackLocation.pSpace = argument2->LastAttackLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&argument1->LastDetectedEventLocation.Point.x) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedEventLocation.Point.x);

  *reinterpret_cast<uint32_t*>(&argument1->LastDetectedEventLocation.Point.y) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedEventLocation.Point.y);

  *reinterpret_cast<uint32_t*>(&argument1->LastDetectedEventLocation.Point.z) = *reinterpret_cast<uint32_t*>(&argument2->LastDetectedEventLocation.Point.z);

  argument1->LastDetectedEventLocation.pSpace = argument2->LastDetectedEventLocation.pSpace;

  *reinterpret_cast<uint32_t*>(&argument1->fLastSeenTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastSeenTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&argument1->fLastDetectedTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastDetectedTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&argument1->fLastKnownTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastKnownTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&argument1->fLastAttackTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastAttackTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&argument1->fLastDetectedEventTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLastDetectedEventTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&argument1->fSuspectedTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fSuspectedTimeStamp.fTimeStamp);

  *reinterpret_cast<uint32_t*>(&argument1->fLostTimeStamp.fTimeStamp) = *reinterpret_cast<uint32_t*>(&argument2->fLostTimeStamp.fTimeStamp);

  argument1->hDetectingMember.iBits = argument2->hDetectingMember.iBits;

  argument1->usAttackerCount = argument2->usAttackerCount;

  return argument1;

}
}   // namespace ns_CombatTarget_operator_assign

// @f4 0x141039970  bscore/BSTScatterTable.h:122
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpPreviousValueFunctor_operator_assign_Actor()
{
}

// @f4 0x141039980  bscore/BSTObjectArena.h:485
namespace ns_BSTObjectArena_Iterator_operator_eq_BSTTuple3 {
class BSTObjectArena_Iterator {
public:
    bool BSTObjectArena_Iterator_operator_eq_BSTTuple3(const BSTObjectArena_Iterator* other);

    void* pCurrPos;
};

bool BSTObjectArena_Iterator::BSTObjectArena_Iterator_operator_eq_BSTTuple3(const BSTObjectArena_Iterator* aRhs)
{
    return pCurrPos == aRhs->pCurrPos;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_eq_BSTTuple3

// @f4 0x141039990  bscore/BSTObjectArena.h:485
namespace ns_BSTObjectArena_Iterator_operator_eq_BSTTuple {
class BSTObjectArena_Iterator {
public:
    bool BSTObjectArena_Iterator_operator_eq_BSTTuple(const BSTObjectArena_Iterator* other);

    void* pCurrPos;
};

bool BSTObjectArena_Iterator::BSTObjectArena_Iterator_operator_eq_BSTTuple(const BSTObjectArena_Iterator* aRhs)
{
    return pCurrPos == aRhs->pCurrPos;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_eq_BSTTuple

// @f4 0x1410399a0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_CombatSearchDoor_operator_ne {
class BSTArrayConstIterator_CombatSearchDoor {
public:
    bool BSTArrayConstIterator_CombatSearchDoor_operator_ne(const BSTArrayConstIterator_CombatSearchDoor* other);

    void* pCurrent;
};

bool BSTArrayConstIterator_CombatSearchDoor::BSTArrayConstIterator_CombatSearchDoor_operator_ne(const BSTArrayConstIterator_CombatSearchDoor* aCIt)
{
    return pCurrent != aCIt->pCurrent;
}
}   // namespace ns_BSTArrayConstIterator_CombatSearchDoor_operator_ne

// @f4 0x1410399b0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_CombatStrengthActorData_operator_ne {
class BSTArrayConstIterator_CombatStrengthActorData {
public:
    bool BSTArrayConstIterator_CombatStrengthActorData_operator_ne(const BSTArrayConstIterator_CombatStrengthActorData* other);

    void* pCurrent;
};

bool BSTArrayConstIterator_CombatStrengthActorData::BSTArrayConstIterator_CombatStrengthActorData_operator_ne(const BSTArrayConstIterator_CombatStrengthActorData* aCIt)
{
    return pCurrent != aCIt->pCurrent;
}
}   // namespace ns_BSTArrayConstIterator_CombatStrengthActorData_operator_ne

// @f4 0x1410399c0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_NiPointer_CombatCluster_operator_ne {
class BSTArrayConstIterator_NiPointer_CombatCluster {
public:
    bool BSTArrayConstIterator_NiPointer_CombatCluster_operator_ne(const BSTArrayConstIterator_NiPointer_CombatCluster* other);

    void* pCurrent;
};

bool BSTArrayConstIterator_NiPointer_CombatCluster::BSTArrayConstIterator_NiPointer_CombatCluster_operator_ne(const BSTArrayConstIterator_NiPointer_CombatCluster* aCIt)
{
    return pCurrent != aCIt->pCurrent;
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_CombatCluster_operator_ne

// @f4 0x1410399d0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_CombatMember_operator_ne {
class BSTArrayConstIterator_CombatMember {
public:
    bool BSTArrayConstIterator_CombatMember_operator_ne(const BSTArrayConstIterator_CombatMember* other);

    void* pCurrent;
};

bool BSTArrayConstIterator_CombatMember::BSTArrayConstIterator_CombatMember_operator_ne(const BSTArrayConstIterator_CombatMember* aCIt)
{
    return pCurrent != aCIt->pCurrent;
}
}   // namespace ns_BSTArrayConstIterator_CombatMember_operator_ne

// @f4 0x1410399e0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_CombatSearchLocation_operator_ne {
class BSTArrayConstIterator_CombatSearchLocation {
public:
    bool BSTArrayConstIterator_CombatSearchLocation_operator_ne(const BSTArrayConstIterator_CombatSearchLocation* other);

    void* pCurrent;
};

bool BSTArrayConstIterator_CombatSearchLocation::BSTArrayConstIterator_CombatSearchLocation_operator_ne(const BSTArrayConstIterator_CombatSearchLocation* aCIt)
{
    return pCurrent != aCIt->pCurrent;
}
}   // namespace ns_BSTArrayConstIterator_CombatSearchLocation_operator_ne

// @f4 0x1410399f0  bscore/BSTArray.inl:1595
namespace ns_BSTArrayConstIterator_CombatTarget_operator_ne {
class BSTArrayConstIterator_CombatTarget {
public:
    bool BSTArrayConstIterator_CombatTarget_operator_ne(const BSTArrayConstIterator_CombatTarget* other);

    void* pCurrent;
};

bool BSTArrayConstIterator_CombatTarget::BSTArrayConstIterator_CombatTarget_operator_ne(const BSTArrayConstIterator_CombatTarget* aCIt)
{
    return pCurrent != aCIt->pCurrent;
}
}   // namespace ns_BSTArrayConstIterator_CombatTarget_operator_ne

// @f4 0x141039a00  gamebryo/corelibs/nimain/nismartpointer.h:173
bool NiPointer_CombatCluster_operator_ne(const layout::NiPointer_CombatCluster* value, unsigned __int64 pObject)
{
    return reinterpret_cast<unsigned __int64>(value->m_pObject) != pObject;
}

// @f4 0x141039a10  bscore/BSTScatterTable.h:825
namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_Actor {
class BSTScatterTableBase_ConstIterator {
public:
    bool BSTScatterTableBase_ConstIterator_operator_ne_Actor(const BSTScatterTableBase_ConstIterator* other);

    void* pCurr;
};

bool BSTScatterTableBase_ConstIterator::BSTScatterTableBase_ConstIterator_operator_ne_Actor(const BSTScatterTableBase_ConstIterator* aRhs)
{
    return pCurr != aRhs->pCurr;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_ne_Actor

// @f4 0x141039a20  bscore/BSTObjectArena.h:488
namespace ns_BSTObjectArena_Iterator_operator_ne_BSTTuple3 {
class BSTObjectArena_Iterator {
public:
    bool BSTObjectArena_Iterator_operator_ne_BSTTuple3(const BSTObjectArena_Iterator* other);

    void* pCurrPos;
};

bool BSTObjectArena_Iterator::BSTObjectArena_Iterator_operator_ne_BSTTuple3(const BSTObjectArena_Iterator* aRhs)
{
    return pCurrPos != aRhs->pCurrPos;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_ne_BSTTuple3

// @f4 0x141039a30  bscore/BSTObjectArena.h:488
namespace ns_BSTObjectArena_Iterator_operator_ne_BSTTuple {
class BSTObjectArena_Iterator {
public:
    bool BSTObjectArena_Iterator_operator_ne_BSTTuple(const BSTObjectArena_Iterator* other);

    void* pCurrPos;
};

bool BSTObjectArena_Iterator::BSTObjectArena_Iterator_operator_ne_BSTTuple(const BSTObjectArena_Iterator* aRhs)
{
    return pCurrPos != aRhs->pCurrPos;
}
}   // namespace ns_BSTObjectArena_Iterator_operator_ne_BSTTuple

// @f4 0x141039a40  bscore/BSTArray.inl:462
namespace ns_BSTArray_operator_index_BGSWorldLocation {
struct Item
{
    uint8_t unk00[0x20];
};

struct BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator
{
    Item* BSTArray_operator_index_BGSWorldLocation(uint32_t index) const;

    uint8_t unk00[0x8];
    Item* pBuffer; // 0x08
};

// The address of the item at the index.
Item* BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator::BSTArray_operator_index_BGSWorldLocation(uint32_t aiIndex) const
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_operator_index_BGSWorldLocation

// @f4 0x141039a50  bscore/BSTArray.inl:471
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_operator_index {
struct Item
{
    uint8_t unk00[0x10];
};

struct BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator
{
    Item* BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_operator_index(uint32_t index) const;

    uint8_t unk00[0x8];
    Item* pBuffer; // 0x08
};

// The address of the item at the index.
Item* BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_operator_index(uint32_t aiIndex) const
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_operator_index

// @f4 0x141039a60  bscore/BSTArray.inl:462
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup {
struct Item
{
    uint8_t unk00[0x20];
};

struct BSTArray_ClusterMember_BSScrapArrayAllocator
{
    Item* BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup(uint32_t index) const;

    uint8_t unk00[0x8];
    Item* pBuffer; // 0x08
};

// The address of the item at the index.
Item* BSTArray_ClusterMember_BSScrapArrayAllocator::BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup(uint32_t aiIndex) const
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup

// @f4 0x141039a70  bscore/BSTArray.inl:471
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup_2 {
struct Item
{
    uint8_t unk00[0x20];
};

struct BSTArray_ClusterMember_BSScrapArrayAllocator
{
    Item* BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup_2(uint32_t index) const;

    uint8_t unk00[0x8];
    Item* pBuffer; // 0x08
};

// The address of the item at the index.
Item* BSTArray_ClusterMember_BSScrapArrayAllocator::BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup_2(uint32_t aiIndex) const
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_operator_index_CombatGroup_2

// @f4 0x141039a80  bscore/BSTArray.inl:462
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_operator_index_CombatGroup {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt0StrideC(const uint32_t* const* fields, uint32_t aiIndex) {
    return fields[0] + static_cast<size_t>(aiIndex) * 3;
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_operator_index_CombatGroup

// @f4 0x141039a90  bscore/BSTArray.inl:471
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_operator_index_CombatGroup_2 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint32_t* GetDwordArrayEntryAt0StrideC(const uint32_t* const* fields, uint32_t aiIndex) {
    return fields[0] + static_cast<size_t>(aiIndex) * 3;
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_operator_index_CombatGroup_2

// @f4 0x141039aa0  bscore/BSTArray.inl:462
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride18(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}

// @f4 0x141039ab0  bscore/BSTArray.inl:462
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup {
// BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct BSTArray_NiPointer_CombatCluster {
    uint64_t* pBuffer;  // 00

    uint64_t* BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup(uint32_t a_index);
};

uint64_t* BSTArray_NiPointer_CombatCluster::BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup(uint32_t aiIndex)
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup

// @f4 0x141039ac0  bscore/BSTArray.inl:471
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup_2 {
// BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup_2: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct BSTArray_NiPointer_CombatCluster {
    uint64_t* pBuffer;  // 00

    uint64_t* BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup_2(uint32_t a_index);
};

uint64_t* BSTArray_NiPointer_CombatCluster::BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup_2(uint32_t aiIndex)
{
    return &pBuffer[aiIndex];
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_operator_index_CombatGroup_2

// @f4 0x141039ad0  bscore/BSTArray.inl:462
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_operator_index_CombatGroup {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18(const uint64_t* const* fields, uint32_t aiIndex) {
    return fields[0] + static_cast<size_t>(aiIndex) * 3;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_operator_index_CombatGroup

// @f4 0x141039ae0  bscore/BSTArray.inl:471
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_operator_index_CombatGroup_2 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt0Stride18(const uint64_t* const* fields, uint32_t aiIndex) {
    return fields[0] + static_cast<size_t>(aiIndex) * 3;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_operator_index_CombatGroup_2

// @f4 0x141039af0  bscore/BSTArray.inl:462
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_operator_index_CombatGroup {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_operator_index_CombatGroup(Item** items, uint32_t aiIndex)
{
    return &(*items)[aiIndex];
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_operator_index_CombatGroup

// @f4 0x141039b00  bscore/BSTArray.inl:471
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_operator_index_CombatGroup_2 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_operator_index_CombatGroup_2(Item** items, uint32_t aiIndex)
{
    return &(*items)[aiIndex];
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_operator_index_CombatGroup_2

// @f4 0x141039b10  bscore/BSTArray.inl:462
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_operator_index_CombatGroup {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideD0(const uint8_t* const* fields, uint32_t aiIndex) {
    return fields[0] + static_cast<size_t>(aiIndex) * 0xd0;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_operator_index_CombatGroup

// @f4 0x141039b20  bscore/BSTArray.inl:471
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_operator_index_CombatGroup_2 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt0StrideD0(const uint8_t* const* fields, uint32_t aiIndex) {
    return fields[0] + static_cast<size_t>(aiIndex) * 0xd0;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_operator_index_CombatGroup_2

// @f4 0x141039b30  bssystem/BSTSmartPointer.h:264
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

void* BSTSmartPointer_operator_cast_void_cdecl_void_BSPathingLOSGridMap(layout::BSTSmartPointer_BSPathingLOSGridMap* object)
{
    void* function = &BSTSmartPointerPrivate_IfHelperDummy;
    if (object->pPtr == nullptr)
        function = nullptr;
    return function;
}

// @f4 0x141039b50  gamebryo/corelibs/nimain/nismartpointer.h:125
CombatCluster* NiPointer_CombatCluster_operator_cast_CombatCluster(const layout::NiPointer_CombatCluster* value)
{
    return value->m_pObject;
}

// @f4 0x141039b60  gamebryo/corelibs/nimain/nismartpointer.h:125
__int64 NiPointer_operator_cast_CombatGroupDetectionListener(const __int64* value)
{
    return *value;
}

// @f4 0x141039b70  gamebryo/corelibs/nimain/nismartpointer.h:137
CombatCluster* NiPointer_CombatCluster_operator_arrow(const layout::NiPointer_CombatCluster* value)
{
    return value->m_pObject;
}

// @f4 0x141039b80  gamebryo/corelibs/nimain/nismartpointer.h:137
__int64 NiPointer_CombatGroupDetectionListener_operator_arrow(const __int64* value)
{
    return *value;
}

// @f4 0x141039b90  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_CombatSearchDoor_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039ba0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_CombatStrengthActorData_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039bb0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_NiPointer_CombatCluster_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039bc0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_CombatSearchLocation_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039bd0  bscore/BSTArray.inl:1602
__int64 BSTArrayConstIterator_CombatTarget_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039be0  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_CombatStrengthActorData_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039bf0  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_NiPointer_CombatCluster_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039c00  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_CombatMember_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039c10  bscore/BSTArray.inl:1707
__int64 BSTArrayIterator_CombatTarget_operator_mul(const __int64* value)
{
    return *value;
}

// @f4 0x141039c20  bssystem/BSTSmartPointer.h:253
BSPathingLOSGridMap* BSTSmartPointer_operator_mul_BSPathingLOSGridMap(const layout::BSTSmartPointer_BSPathingLOSGridMap* value)
{
    return value->pPtr;
}

// @f4 0x141039c30  gamebryo/corelibs/nimain/nismartpointer.h:131
CombatCluster* NiPointer_CombatCluster_operator_mul(const layout::NiPointer_CombatCluster* value)
{
    return value->m_pObject;
}

// @f4 0x141039c40  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_BSTTuple3(const __int64* value)
{
    return *value;
}

// @f4 0x141039c50  bscore/BSTObjectArena.h:517
__int64 BSTObjectArena_Iterator_operator_mul_Actor(const __int64* value)
{
    return *value;
}

// @f4 0x141039c60  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_CombatSearchDoor_operator_inc {
// BSTArrayConstIterator_CombatSearchDoor_operator_inc: add 0xc to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self { long long pCurrent; };
Self* BSTArrayConstIterator_CombatSearchDoor_operator_inc(Self* self) { self->pCurrent += 0xc; return self; }
}   // namespace ns_BSTArrayConstIterator_CombatSearchDoor_operator_inc

// @f4 0x141039c70  bscore/BSTArray.inl:1627
uint64_t *BSTArrayConstIterator_CombatStrengthActorData_operator_inc(uint64_t *value) {
  *value += 0x18;
  return value;
}

// @f4 0x141039c80  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_NiPointer_CombatCluster_operator_inc {
struct Object {
    uintptr_t pCurrent;
};

uintptr_t BSTArrayConstIterator_NiPointer_CombatCluster_operator_inc(Object* obj)
{
    obj->pCurrent += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayConstIterator_NiPointer_CombatCluster_operator_inc

// @f4 0x141039c90  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_CombatSearchLocation_operator_inc {
// BSTArrayConstIterator_CombatSearchLocation_operator_inc: add 0x30 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self { long long pCurrent; };
Self* BSTArrayConstIterator_CombatSearchLocation_operator_inc(Self* self) { self->pCurrent += 0x30; return self; }
}   // namespace ns_BSTArrayConstIterator_CombatSearchLocation_operator_inc

// @f4 0x141039ca0  bscore/BSTArray.inl:1627
namespace ns_BSTArrayConstIterator_CombatTarget_operator_inc {
struct Object
{
    Object& BSTArrayConstIterator_CombatTarget_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0xd0 and returns the object.
Object& Object::BSTArrayConstIterator_CombatTarget_operator_inc()
{
    value += 0xd0;
    return *this;
}
}   // namespace ns_BSTArrayConstIterator_CombatTarget_operator_inc

// @f4 0x141039cb0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_CombatStrengthActorData_operator_inc {
// BSTArrayIterator_CombatStrengthActorData_operator_inc: add 0x18 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self { long long pCurrent; };
Self* BSTArrayIterator_CombatStrengthActorData_operator_inc(Self* self) { self->pCurrent += 0x18; return self; }
}   // namespace ns_BSTArrayIterator_CombatStrengthActorData_operator_inc

// @f4 0x141039cc0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_NiPointer_CombatCluster_operator_inc {
struct Object {
    uintptr_t pCurrent;
};

uintptr_t BSTArrayIterator_NiPointer_CombatCluster_operator_inc(Object* obj)
{
    obj->pCurrent += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace ns_BSTArrayIterator_NiPointer_CombatCluster_operator_inc

// @f4 0x141039cd0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_CombatMember_operator_inc {
// BSTArrayIterator_CombatMember_operator_inc: add 0x18 to the qword field and return self.
// src: reasoned â€” increment-field-return-self shape.
struct Self { long long pCurrent; };
Self* BSTArrayIterator_CombatMember_operator_inc(Self* self) { self->pCurrent += 0x18; return self; }
}   // namespace ns_BSTArrayIterator_CombatMember_operator_inc

// @f4 0x141039ce0  bscore/BSTArray.inl:1729
namespace ns_BSTArrayIterator_CombatTarget_operator_inc {
struct Object
{
    Object& BSTArrayIterator_CombatTarget_operator_inc();

    uint64_t value; // 0x00
};

// Advances the value by 0xd0 and returns the object.
Object& Object::BSTArrayIterator_CombatTarget_operator_inc()
{
    value += 0xd0;
    return *this;
}
}   // namespace ns_BSTArrayIterator_CombatTarget_operator_inc

// @f4 0x141039cf0  bscore/BSTScatterTable.h:829
namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_Actor {
struct Item
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct BSTScatterTableBase_ConstIterator
{
    Item* pCurr;
    Item* pEnd;
};

BSTScatterTableBase_ConstIterator* BSTScatterTableBase_ConstIterator_operator_inc_Actor(BSTScatterTableBase_ConstIterator* object)
{
    Item* end = object->pEnd;
    do
    {
        ++object->pCurr;
    } while (object->pCurr < end && object->pCurr->unknown008 == 0);
    return object;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_operator_inc_Actor

// @f4 0x141039d10  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByCToBoundary600(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xc;
    const uintptr_t end = chunk + 0x600;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x141039d40  bscore/BSTObjectArena.h:491
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy10ToBoundary200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x10;
    const uintptr_t end = chunk + 0x200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}

// @f4 0x141039d70  game/ai/combat/combatdelegate.h:87
void CombatDelegate_void_cdecl_CombatActorKilledEvent_operator_call(__int64 self)
{
    ((void (*)(__int64))(*(__int64*)((char*)((__int64)(self)) + 16)))((__int64)((__int64)(self)));
    return;
}

// @f4 0x141039d80  game/ai/combat/combatdelegate.h:87
namespace ns_CombatDelegate_void_cdecl_CombatGroupMergedEvent_operator_call {
class CombatGroupMergedEvent;

template <class Signature>
class CombatDelegate;

template <>
class CombatDelegate<void (CombatGroupMergedEvent const&)>
{
public:
    typedef void (*Callback)(CombatDelegate*, CombatGroupMergedEvent const&);
    Callback callback;
    unsigned char padding[8];
    Callback target;

    void operator()(CombatGroupMergedEvent const& aArgument1) const;
};

// src: PC_PDB_2019 0x141039d80
void CombatDelegate<void (CombatGroupMergedEvent const&)>::operator()(CombatGroupMergedEvent const& aArgument1) const
{
    target(const_cast<CombatDelegate*>(this), aArgument1);
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatGroupMergedEvent_operator_call

// @f4 0x141039d90  bscore/bstset.h:171
namespace ns_BSTSetBase_CopyValues_operator_call_Actor {
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(void* apThis, void* apA, void* apB);

int BSTSetBase_CopyValues_operator_call_Actor(char** apThis, void* aValue)
{
	BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(*apThis + 8, aValue, aValue);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_CopyValues_operator_call_Actor

// @f4 0x141039e00  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor {
// Minimal stand-in for the object reached through the receiver: its first
// field is a pointer to an array of eight-byte elements.
struct BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor_Node {
    void** items;
};

// Stand-in for the receiver: it holds a pointer to that node.
struct BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor_Receiver {
    BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor_Node* node;
};

extern "C" void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(void* obj, int* arg2, void* arg3);

int BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor(BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor_Receiver* self, int* akKey)
{
    BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor_Node* node = self->node;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(&node->items[1], akKey, akKey);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_operator_call_Actor

// @f4 0x141039e20  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_39929875_operator_call {
struct Target;

void CombatGroup_lambda_39929875_operator_call(Target* target, const uint32_t* value);

// Holder of the target the value is forwarded to.
struct TargetRef
{
    Target* target;
};

// Forwards a copy of the value to the referenced target.
void BSTSetBase_SetForEachConstShimFunctor_lambda_39929875_operator_call(TargetRef* ref, const uint32_t* akKey)
{
    uint32_t copy = *akKey;
    CombatGroup_lambda_39929875_operator_call(ref->target, &copy);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_39929875_operator_call

// @f4 0x141039e40  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_9fd29d7d_operator_call {
struct Field
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct Inner
{
    Field* unknown000;
};

struct Outer
{
    Inner* unknown000;
};

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(uint8_t* field, void* source, void* other);

int BSTSetBase_SetForEachConstShimFunctor_lambda_9fd29d7d_operator_call(Outer* object, void* akKey)
{
    Inner* inner = object->unknown000;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(&inner->unknown000->unknown008, akKey, akKey);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_9fd29d7d_operator_call

// @f4 0x141039e60
namespace ns_AutoRegisterCombatObject_CombatCluster_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived> class AutoRegisterCombatObject;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCluster@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterCombatObject@VCombatCluster@@@@)
template <>
class AutoRegisterCombatObject<CombatCluster> : public AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCombatObject() {}
};

// src: RTTI (slot 0 of AutoRegisterCombatObject<CombatCluster>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCombatObject<CombatCluster>* object, unsigned int flags)
{
    object->AutoRegisterCombatObject<CombatCluster>::~AutoRegisterCombatObject();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCombatObject_CombatCluster_scalar_deleting_dtor

// @f4 0x141039eb0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCluster {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VCombatCluster@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
struct AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<CombatCluster, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_CombatCluster

// @f4 0x141039f00
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCluster {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>> : public BSTDerivedCreator<CombatCluster, CombatObjectBase> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<CombatCluster, CombatObjectBase>, BSTCreateFactoryManager<unsigned int, CombatObjectBase, 512>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_CombatCluster

// @f4 0x141039f50
namespace ns_BSTDerivedCreator_CombatCluster_CombatObjectBase_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VCombatObjectBase@@@@)
template <>
struct IBSTCreator<CombatObjectBase> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VCombatCluster@@VCombatObjectBase@@@@)
template <>
struct BSTDerivedCreator<CombatCluster, CombatObjectBase> : public IBSTCreator<CombatObjectBase> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<CombatCluster, CombatObjectBase>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<CombatCluster, CombatObjectBase>* object, unsigned int flags)
{
    object->BSTDerivedCreator<CombatCluster, CombatObjectBase>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_CombatCluster_CombatObjectBase_scalar_deleting_dtor

// @f4 0x141039fa0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry { char pad00[0x8]; BSTScatterTableEntry* pNext; };   // the members used here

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

void* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy(BSTScatterTableEntry* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x141039ff0
namespace ns_BSTSet_scalar_deleting_dtor_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor(void*, int);

void* BSTSet_scalar_deleting_dtor_Actor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTSet_scalar_deleting_dtor_Actor

// @f4 0x14103a050
namespace ns_CombatBlackboardKey_scalar_deleting_dtor_Actor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

struct BSTScatterTableDefaultHashPolicy;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T> class CombatBlackboardKey;

void CombatBlackboardMemberBase_dtor(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardKey@V?$BSTSet@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardKey<BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardKey_scalar_deleting_dtor_Actor

// @f4 0x14103a0b0
namespace ns_CombatBlackboardMember_scalar_deleting_dtor_Actor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class Actor;

struct BSTScatterTableDefaultHashPolicy;

class CombatBlackboardMemberBase;

template <class T0, class T1> class BSPointerHandle;

template <class T0, class T1> class BSTSet;

template <int T0, int T1> class BSUntypedPointerHandle;

template <class T0, class T1> class CombatBlackboardMember;

void CombatBlackboardMemberBase_dtor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object);  // CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s destructor

// src: RTTI (slot 0 of CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>'s vtable, .?AV?$CombatBlackboardMember@VCombatBlackboardMemberBase@@V?$BSTSet@V?$BSPointerHandle@VActor@@V?$BSUntypedPointerHandle@$0BF@$04@@@@UBSTScatterTableDefaultHashPolicy@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBlackboardMember<CombatBlackboardMemberBase, BSTSet<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>>, BSTScatterTableDefaultHashPolicy>>* object, unsigned int flags)
{
    CombatBlackboardMemberBase_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBlackboardMember_scalar_deleting_dtor_Actor

// @f4 0x14103a110
namespace ns_NiPointer_CombatCluster_scalar_deleting_dtor {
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

void* NiPointer_CombatCluster_scalar_deleting_dtor(layout::NiPointer_CombatCluster* self, uint32_t flags) {
    CombatCluster* ref = self->m_pObject;
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_NiPointer_CombatCluster_scalar_deleting_dtor

// @f4 0x14103a180
namespace ns_CombatCluster_scalar_deleting_dtor {
// CombatCluster::`scalar deleting destructor'  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// A CombatCluster begins with its NiRefObject base (vftable + reference
// count), then its member array.  // src: PDB 1.10.155
struct CombatCluster
{
    void* vftable;                              // +0x00
    unsigned int m_uiRefCount;                      // +0x08
    unsigned int reserved;                      // +0x0C
    BSTArrayHeapAllocator memberArrayAllocator; // +0x10 : data, capacity
    BSTArrayBase memberArraySize;               // +0x20 : size
};

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator); // Deallocate
void BSTArrayBase_dtor(BSTArrayBase* base);                // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // ~BSTArrayHeapAllocator
void CombatObjectBase_dtor(CombatCluster* obj);               // ~CombatObjectBase
void MemoryManager_UpdateInitState(void* cbuffer, void* fence);       // UpdateInitState
void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool release); // Deallocate

CombatCluster* CombatCluster_scalar_deleting_dtor(CombatCluster* cluster, unsigned int flags)
{
    if (cluster->memberArrayAllocator.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&cluster->memberArrayAllocator);
        cluster->memberArraySize.size = 0;
    }
    BSTArrayBase_dtor(&cluster->memberArraySize);
    BSTArrayHeapAllocator_dtor(&cluster->memberArrayAllocator);
    CombatObjectBase_dtor(cluster);

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, cluster, false);
    }
    return cluster;
}
}   // namespace ns_CombatCluster_scalar_deleting_dtor

// @f4 0x14103a210
namespace ns_CombatGroupDetectionListener_scalar_deleting_dtor {
extern volatile long NiRefObject_ms_uiObjects;
extern const void* const NiRefObject_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI CombatGroupDetectionListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteCombatGroupDetectionListener(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatGroupDetectionListener_scalar_deleting_dtor

// @f4 0x14103a270
namespace ns_CombatMember_scalar_deleting_dtor {
// CombatCluster: vtable at 0, refCount at offset 8, DeleteThis at vtable slot 1
struct CombatCluster {
    volatile long m_uiRefCount;

    virtual void __first_virtual_table_function__() {}
    virtual void DeleteThis() {}
};


struct CombatMember : CombatActor {
    CombatCluster* spCluster;
};

// Callees
void __fastcall MemoryManager_UpdateInitState(char* a1, unsigned int* a2);
void __fastcall MemoryManager_Deallocate(void* a1, void* a2, int a3);

// Globals
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

// CombatMember scalar deleting destructor // src: PDB 1.10.155
CombatMember* __fastcall CombatMember_scalar_deleting_dtor(CombatMember* a_this, int a_flags) {
    CombatCluster* pObject = a_this->spCluster;
    if (pObject != nullptr) {
        long remaining = _InterlockedDecrement(&pObject->m_uiRefCount);
        if (remaining == 0) {
            pObject->DeleteThis();
        }
    }
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState((char*)MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, a_this, 0);
    }
    return a_this;
}
}   // namespace ns_CombatMember_scalar_deleting_dtor

// @f4 0x14103a300  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_Add {
struct CombatSearchDoor
{
    CombatSearchDoor(uint32_t a_, uint32_t b_, uint8_t c_, uint8_t d_, uint8_t e_) : hDoor(a_), hLinkedDoor(b_), ucFailedAttempts(c_), bInvestigated(d_), bReserved(e_) {}
    CombatSearchDoor(const CombatSearchDoor& o) : hDoor(o.hDoor), hLinkedDoor(o.hLinkedDoor), ucFailedAttempts(o.ucFailedAttempts), bInvestigated(o.bInvestigated), bReserved(o.bReserved) {}

    uint32_t hDoor;                 // 0x00
    uint32_t hLinkedDoor;                 // 0x04
    uint8_t ucFailedAttempts;                  // 0x08
    uint8_t bInvestigated;                  // 0x09
    uint8_t bReserved;                  // 0x0a
};

class Array : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_Add(const CombatSearchDoor* value);

    BSTArrayBase base;          // 0x10
};

uint32_t Array::BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_Add(const CombatSearchDoor* aValue)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t iindex = base.AddUninitialized(functor, cap, sizeof(CombatSearchDoor));
    if (iindex != 0xffffffff)
    {
        CombatSearchDoor* item = (CombatSearchDoor*)data + iindex;
        new (item) CombatSearchDoor(*aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_Add

// @f4 0x14103a390  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_Add {
struct Object;
struct CombatMember;
struct Elem2_0;
struct CombatCluster;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct CombatMember
{
	unsigned int hActor;
	unsigned int fWeightedDPS;
	unsigned int fCombatStrength;
	unsigned int Flags;
	CombatCluster* spCluster;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	CombatCluster* p10;
};

struct CombatCluster
{
	char pad00[0x8];
	volatile long m_uiRefCount;
};

unsigned int BSTArray_CombatMember_BSTArrayHeapAllocator_Add(Object* apThis, CombatMember* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)iindex;
	Elem2_0* ploc = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (ploc)
	{
	ploc->u0 = amValue->hActor;
	ploc->u4 = amValue->fWeightedDPS;
	ploc->u8 = amValue->fCombatStrength;
	ploc->uc = amValue->Flags;
	ploc->p10 = amValue->spCluster;
	CombatCluster* p102 = amValue->spCluster;
	if (p102)
	{
	_InterlockedIncrement(&p102->m_uiRefCount);
	}
	ploc->p10 = p102;
	}
	return v1;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_Add

// @f4 0x14103a420  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_Add_CombatGroup {
class TESWorldSpace;


// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};

// src: PC_PDB_2019 0x14103a420
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(T&& amValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int iindex = AddUninitialized(functor, this->capacity, sizeof(T));
    new (&((T*)this->data)[iindex]) T(amValue);
    return iindex;
}

template class BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_Add_CombatGroup

// @f4 0x14103a4c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_Add_CombatGroup_2 {
extern void BSTArray_ConstructItems_CombatSearchLocation(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize30(uint8_t* fields, const void* aValue) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t iindex = entries->AddUninitialized(callback, heap->capacity, 0x30);
    if (iindex != UINT32_MAX) {
        BSTArray_ConstructItems_CombatSearchLocation(fields, iindex, 1, aValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_Add_CombatGroup_2

// @f4 0x14103a530  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_Add_CombatGroup {
extern const unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];  // BSTArrayBase::IAllocatorFunctor vftable  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vftable  // src: PDB 1.10.155

// CombatTarget copy constructor  // src: PDB 1.10.155
void CombatTarget_ctor_CombatGroup(void* destination, const void* source);

// BSTArray<CombatTarget,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatTargetArray
{
    BSTArrayHeapAllocator allocator;  // +0x00
    BSTArrayBase base;                // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const unsigned char* vftable;
    CombatTargetArray* allocator;

    HeapAllocatorFunctor(CombatTargetArray* a)
        : vftable(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable), allocator(a) {}
};

// BSTArray<CombatTarget,BSTArrayHeapAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_CombatTarget_BSTArrayHeapAllocator_Add(CombatTargetArray* array, const void* amValue)
{
    HeapAllocatorFunctor functor(array);
    uint32_t capacity = array->allocator.capacity;
    uint32_t iindex = array->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity, 0xD0u);
    functor.vftable = BSTArrayBase_IAllocatorFunctor_vftable;

    char* element = (char*)array->allocator.data + (uint64_t)iindex * 0xD0u;
    if (element != nullptr)
        CombatTarget_ctor_CombatGroup(element, amValue);
    return iindex;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_Add_CombatGroup

// @f4 0x14103a5b0  bscore/BSTArray.inl:584
extern void BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructItems_CombatTarget(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSizeD0(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t iindex = entries->AddUninitialized(callback, heap->capacity, 0xd0);
    if (iindex != UINT32_MAX) {
        BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructItems_CombatTarget(fields, iindex, 1, value);
    }
    return iindex;
}

// @f4 0x14103a630  game/ai/combat/CombatGroup.h:283
namespace ns_CombatCluster_AddMember {
struct UIntArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;      // +0x10 within the array

    void Push(const uint32_t& value)
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(uint32_t));
        if (index != 0xffffffff) {
            uint32_t* element = &((uint32_t*)data)[index];
            if (element)
                *element = value;
        }
    }
};

struct CombatCluster
{
    char pad[0x10];
    UIntArray MemberArray;
    void AddMember(const layout::BSPointerHandle_Actor* value);
};

void CombatCluster::AddMember(const layout::BSPointerHandle_Actor* ahMember)
{
    MemberArray.Push(ahMember->iBits);
}
}   // namespace ns_CombatCluster_AddMember

// @f4 0x14103a690  bscore/BSTArray.inl:714
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_AddN {
// src: PC_PDB_2019 0x14103a690


extern bool BSTArrayBase_SetAllocSize(BSTArrayBase* base,
                          BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& functor,
                          uint32_t capacity, uint32_t newCount, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t AddN(const T& aValue, uint32_t aiHowMany) {
        uint32_t ipreviousSize = this->size;
        BSTArrayAllocatorFunctor<Allocator> functor(static_cast<Allocator*>(this));
        if (!BSTArrayBase_SetAllocSize(static_cast<BSTArrayBase*>(this), functor,
                           this->capacity, ipreviousSize + aiHowMany, (uint32_t)sizeof(T)))
            return (uint32_t)-1;
        T* dest = static_cast<T*>(this->data) + this->size;
        if (aiHowMany != 0) {
            uint64_t n = aiHowMany;
            do {
                if (dest)
                    *dest = aValue;
                ++dest;
            } while (--n);
        }
        this->size += aiHowMany;
        return ipreviousSize;
    }
};

template uint32_t BSTArray<uint32_t, BSScrapArrayAllocator>::AddN(const uint32_t&, uint32_t);
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_AddN

// @f4 0x14103a740  bscore/BSTArray.inl:714
namespace ns_BSTArray_float_BSScrapArrayAllocator_AddN {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// A scrap array of 4-byte values.  src: reasoned name
class ValueArray : public BSScrapArrayAllocator
{
public:
    uint32_t* m_pItems;      // +0x08
    uint32_t m_uiCapacity;   // +0x10
    uint32_t m_uiUnused14;   // +0x14
    BSTArrayBase m_base;     // +0x18
};

// Grows the array and reports whether it succeeded.  src: reasoned name
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base,
                              BSTArrayAllocatorFunctor<BSScrapArrayAllocator>& allocator,
                              uint32_t capacity, uint32_t newCount, uint32_t itemSize);

extern "C" void BSTArray_float_BSScrapArrayAllocator_ConstructItems_float(ValueArray* self, uint32_t index, uint32_t count,
                              const uint32_t* value);

// Appends count copies of the value, returning the old element count or -1.
// src: reasoned name
uint32_t BSTArray_float_BSScrapArrayAllocator_AddN(ValueArray* self, const uint32_t* aValue, uint32_t aiHowMany)
{
    uint32_t ipreviousSize = self->m_base.size;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    if (!BSTArrayBase_SetAllocSize(&self->m_base, allocator, self->m_uiCapacity, ipreviousSize + aiHowMany, 4))
        return 0xFFFFFFFF;

    BSTArray_float_BSScrapArrayAllocator_ConstructItems_float(self, self->m_base.size, aiHowMany, aValue);
    self->m_base.size += aiHowMany;
    return ipreviousSize;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_AddN

// @f4 0x14103a7d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_float_BGSWorldLocation {
struct BSTTupleFloatBGSWorldLocation;  // BSTTuple<float,BGSWorldLocation>
class ScrapHeap;

// BSTArray<BSTTuple<float,BGSWorldLocation>, BSScrapArrayAllocator>
struct BSTTupleFloatBGSWorldLocationArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleFloatBGSWorldLocationArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<float,BGSWorldLocation>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_float_BGSWorldLocation

// @f4 0x14103a810  bscore/BSTArray.inl:731
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_AddUninitialized {
struct ClusterMember;  // ClusterMember
class ScrapHeap;

// BSTArray<ClusterMember, BSScrapArrayAllocator>
struct ClusterMemberArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ClusterMemberArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(ClusterMember) */);
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14103a850  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_AddUninitialized {
struct CombatSearchDoor;  // CombatSearchDoor

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatSearchDoorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(CombatSearchDoor) */);
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14103a890  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_AddUninitialized {
struct CombatStrengthActorData;  // CombatStrengthActorData
class ScrapHeap;

// BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>
struct CombatStrengthActorDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatStrengthActorDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatStrengthActorData) */);
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14103a8d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerCombatCluster;  // NiPointer<CombatCluster>

// BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator>
struct NiPointerCombatClusterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerCombatClusterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<CombatCluster>) */);
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14103a910  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_AddUninitialized {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatMemberArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(CombatMember) */);
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14103a950  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_AddUninitialized {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatSearchLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14103a990  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_AddUninitialized {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 208  /* sizeof(CombatTarget) */);
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14103a9d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_BSTSetKeyValuePolicy

// @f4 0x14103aa20  bscore/BSTObjectArena.h:554
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary600(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x600) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x600);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}

// @f4 0x14103aa90  bscore/BSTObjectArena.h:554
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* pScrapHeap;
    void* pHead;
    void* ppTail;
    void* pCurr;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;

    CursorPair BSTObjectArena_Begin_Actor();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->pCurrAddPos;
    if (range->pCurr != nullptr) {
        void* limit = static_cast<char*>(range->pCurr) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->pHead != nullptr ? range->pCurrHeadPos : nullptr;
    return CursorPair(first, range->pHead);
}

CursorPair CursorRange::BSTObjectArena_Begin_Actor() {
    return pCurrHeadPos == pCurrAddPos ? CursorBeginPair(this) : CursorLinkPair(this);
}

// @f4 0x14103ab40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Clear

// @f4 0x14103ab70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ClusterMember_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ClusterMember_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_Clear

// @f4 0x14103aba0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_Clear {
struct CombatSearchDoor;  // CombatSearchDoor

// BSTArray<CombatSearchDoor, BSTArrayHeapAllocator>
struct CombatSearchDoorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatSearchDoorArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_Clear

// @f4 0x14103abd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_Clear

// @f4 0x14103ac00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Clear {
struct NiPointer_CombatCluster {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_CombatCluster {
    NiPointer_CombatCluster* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Clear(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_CombatCluster::BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Clear(bool abFreeMemory) {
    NiPointer_CombatCluster* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Clear

// @f4 0x14103ac80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_Clear {


// An element of the array; its fields are not identified yet.
class CombatMember
{
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<NiRefObject> unk10;
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x14103ac80
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool abFreeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (abFreeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_Clear

// @f4 0x14103ad00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_Clear {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatSearchLocationArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_Clear

// @f4 0x14103ad30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_Clear {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_Clear

// @f4 0x14103ad60  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSTTuple3 {
// BSTObjectArena<BSTTuple3<unsigned int,unsigned int,float>,BSTObjectArenaScrapAlloc,128>::Clear  // src: PDB 1.10.155

class ScrapHeap;
struct BSTObjectArenaScrapAlloc
{
    ScrapHeap* pScrapHeap;
    void BSTObjectArenaScrapAlloc_Deallocate(void* page);
};

struct BSTObjectArena : public BSTObjectArenaScrapAlloc
{
    struct Page
    {
        char cBuffer[0x600];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void Clear(bool abFreeMemory);
};

void BSTObjectArena::Clear(bool abFreeMemory)
{
    if (this->Size != 0)
    {
        Page** p_pHead = &this->pHead;
        do
        {
            Page* v5 = *p_pHead;
            this->pCurrHeadPos += 12;
            Page** p_pNext = &v5->pNext;
            if (this->pCurrHeadPos >= (char*)&v5->pNext)
            {
                Page* v7 = *p_pNext;
                if (v5 == this->pCurr)
                {
                    this->pCurrAddPos = nullptr;
                    this->pCurrHeadPos = nullptr;
                    this->ppTail = p_pHead;
                    this->pCurr = nullptr;
                }
                else
                {
                    this->pCurrHeadPos = (char*)v7;
                }
                if (abFreeMemory)
                {
                    this->BSTObjectArenaScrapAlloc_Deallocate(v5);
                }
                else
                {
                    *p_pNext = this->pAvail;
                    this->pAvail = *p_pHead;
                }
                *p_pHead = v7;
            }
        } while (--this->Size != 0);
    }

    while (this->pHead != nullptr)
    {
        Page* next = this->pHead->pNext;
        if (this->pHead == this->pCurr)
        {
            this->pCurrAddPos = nullptr;
            this->pCurrHeadPos = nullptr;
            this->ppTail = &this->pHead;
            this->pCurr = nullptr;
        }
        else
        {
            this->pCurrHeadPos = (char*)next;
        }
        if (abFreeMemory)
        {
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pHead);
        }
        else
        {
            this->pHead->pNext = this->pAvail;
            this->pAvail = this->pHead;
        }
        this->pHead = next;
    }

    this->pCurr = nullptr;
    this->pCurrAddPos = nullptr;
    this->pCurrHeadPos = nullptr;
    this->ppTail = &this->pHead;

    if (abFreeMemory && this->pAvail != nullptr)
    {
        do
        {
            Page* pNext = this->pAvail->pNext;
            this->BSTObjectArenaScrapAlloc_Deallocate(this->pAvail);
            this->pAvail = pNext;
        } while (this->pAvail != nullptr);
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSTTuple3

// @f4 0x14103aeb0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_CombatMember {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct BSTObjectArena_Page
{
    ArenaSlot cBuffer[32];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    void* pScrapHeap;
    BSTObjectArena_Page* pHead;        // 08: oldest block
    BSTObjectArena_Page** ppTail;   // 10
    BSTObjectArena_Page* pCurr;     // 18: block being filled
    BSTObjectArena_Page* pAvail;   // 20
    ArenaSlot* pCurrAddPos;        // 28
    ArenaSlot* pCurrHeadPos;         // 30
    uint32_t Size;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* arena, BSTObjectArena_Page* page);

inline void ReleaseHead(BSTObjectArena* arena, BSTObjectArena_Page* page, BSTObjectArena_Page* next, bool release)
{
    if (page == arena->pCurr) {
        arena->pCurrAddPos = 0;
        arena->pCurrHeadPos = 0;
        arena->ppTail = &arena->pHead;
        arena->pCurr = 0;
    } else {
        arena->pCurrHeadPos = next->cBuffer;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->pNext = arena->pAvail;
        arena->pAvail = arena->pHead;
    }
    arena->pHead = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_CombatMember(BSTObjectArena* arena, bool abFreeMemory)
{
    while (arena->Size) {
        BSTObjectArena_Page* page = arena->pHead;
        ++arena->pCurrHeadPos;
        if (arena->pCurrHeadPos >= page->cBuffer + 32) {
            BSTObjectArena_Page* next = page->pNext;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->Size;
    }
    while (arena->pHead) {
        BSTObjectArena_Page* next = arena->pHead->pNext;
        ReleaseHead(arena, arena->pHead, next, abFreeMemory);
    }
    arena->pCurr = 0;
    arena->pCurrAddPos = 0;
    arena->pCurrHeadPos = 0;
    arena->ppTail = &arena->pHead;
    if (abFreeMemory) {
    while (arena->pAvail) {
        BSTObjectArena_Page* pnext = arena->pAvail->pNext;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->pAvail);
        arena->pAvail = pnext;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_CombatMember

// @f4 0x14103b050  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTTuple3 {
struct TupleEntry
{
    uint32_t first;   // 00
    uint32_t second;  // 04
    float third;      // 08
};

struct BSTObjectArena_Page
{
    TupleEntry cBuffer[128];  // 000
    BSTObjectArena_Page* pNext;       // 600
};

class ScrapHeap;
class BSTObjectArenaScrapAlloc
{
public:
    void Deallocate(BSTObjectArena_Page* block);

    ScrapHeap* pScrapHeap;  // 00
};

struct BSTObjectArena
{
    BSTObjectArenaScrapAlloc allocator;  // 00
    BSTObjectArena_Page* pHead;                    // 08
    BSTObjectArena_Page** ppTail;               // 10
    BSTObjectArena_Page* pCurr;                    // 18
    BSTObjectArena_Page* pAvail;              // 20
    TupleEntry* pCurrAddPos;                // 28
    TupleEntry* pCurrHeadPos;                 // 30
    int32_t Size;                       // 38

    void BSTObjectArena_ClearFront_BSTTuple3(bool freeMemory);
};

// Drops the front entry; a block that runs empty is freed or kept for reuse.
void BSTObjectArena::BSTObjectArena_ClearFront_BSTTuple3(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->cBuffer + 128)
    {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr)
        {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        }
        else
            pCurrHeadPos = next->cBuffer;
        if (abFreeMemory)
            allocator.Deallocate(pHead);
        else
        {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTTuple3

// @f4 0x14103b0e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_CombatMember {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)

// A stand-in for BSTTuple<Actor*,CombatMember*> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleActorCombatMemberItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleActorCombatMemberItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool abFreeMemory)
{
    ++pCurrHeadPos;
    Page* page = pHead;
    Page** link = &page->pNext;
    if (pCurrHeadPos >= reinterpret_cast<BSTTupleActorCombatMemberItem*>(link)) {
        Page* next = *link;
        if (page == pCurr) {
            ppTail = &pHead;
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (abFreeMemory) {
            Deallocate(page);
            pHead = next;
        } else {
            *link = pAvail;
            pAvail = pHead;
            pHead = next;
        }
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_CombatMember

// @f4 0x14103b180  bscore/BSTArray.inl:1313
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems {
struct CombatSearchDoor
{
    unsigned int hDoor_iBits;
    unsigned int hLinkedDoor_iBits;
    unsigned short unk08;
    bool bReserved;

    CombatSearchDoor() : hDoor_iBits(0), hLinkedDoor_iBits(0), unk08(0), bReserved(false) {}
};

struct BSTArray_CombatSearchDoor
{
    CombatSearchDoor* pBuffer;     // 0x00
};

// Builds new entries in place; called by BSTArray<CombatSearchDoor>::SetSize when the array grows.
void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(BSTArray_CombatSearchDoor* doors, unsigned int aiStartIndex, unsigned int aiCount)
{
    CombatSearchDoor* ploc = doors->pBuffer + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) CombatSearchDoor();
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14103b1f0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems {
struct CombatMember
{
    uint32_t hActor;
    uint8_t unknown004[0x8];
    uint32_t Flags;
    uint64_t spCluster;
};

struct BSTArray_CombatMember
{
    CombatMember* pBuffer;
};

void BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(BSTArray_CombatMember* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    CombatMember* ploc = &object->pBuffer[aiStartIndex];
    if (aiCount != 0)
    {
        uint64_t remaining = aiCount;
        do
        {
            if (ploc != nullptr)
            {
                ploc->hActor = 0;
                ploc->Flags = 0;
                ploc->spCluster = 0;
            }
            ++ploc;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14103b220  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_CombatSearchLocation {

extern const NiPoint3 NiPoint3_ZERO;

class TESWorldSpace;
struct CombatPosition {
    NiPoint3 position;
    TESWorldSpace* worldSpace;
    CombatPosition() : position(NiPoint3_ZERO), worldSpace(nullptr) {}
};

class CombatSearchLocation {
    CombatPosition location;
    unsigned flags;
    float radius;
    float score;
    float distance;
    unsigned searchIndex;
public:
    CombatSearchLocation() :
        flags(0), score(-FLT_MAX), searchIndex(0) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x14103b220
void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    CombatSearchLocation* ploc = static_cast<CombatSearchLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) CombatSearchLocation;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_CombatSearchLocation

// @f4 0x14103b280  bscore/BSTArray.inl:1313
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems {
extern const NiPoint3 NiPoint3_ZERO;
struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
    BGSWorldLocation() : Point(NiPoint3_ZERO), pSpace(0) {}
};
struct AITimeStamp {
    float fTimeStamp;
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
struct DetectionLevels {
    short sVisualLevel, sSoundLevel;
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}
};
struct CombatActor {
    unsigned hActor;
    float fWeightedDPS, fCombatStrength;
    int Flags;
    CombatActor() : hActor(0), Flags(0) {}
};
class CombatTarget : public CombatActor {
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation;
    BGSWorldLocation LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp, fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
public:
    CombatTarget() : hDetectingMember(0) {}
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x14103b280
template <> void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    CombatTarget* ploc = static_cast<CombatTarget*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) CombatTarget;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14103b420  bscore/BSTScatterTable.h:209
struct BSTScatterTableKernel_ConstructEntry_Actor_BSTSetKeyValuePolicy_Pair
{
    uint32_t id;     // 0x00
    void*    pNext; // 0x08
};

// Reasoned: constructs a pair in place (the storage may be NULL).
void BSTScatterTableKernel_ConstructEntry_Actor_BSTSetKeyValuePolicy(BSTScatterTableKernel_ConstructEntry_Actor_BSTSetKeyValuePolicy_Pair* apEntry, void* apNext, const uint32_t& aKey)
{
    if (apEntry)
    {
        new (&apEntry->id) uint32_t(aKey);
        apEntry->pNext = apNext;
    }
}

// @f4 0x14103b430  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_CombatCluster_CombatObjectBase_Create {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatCluster;


void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* CombatCluster_ctor(void* memory);  // CombatCluster's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatCluster, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatCluster on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatCluster, CombatObjectBase>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xa0, 0, false);
    if (memory) {
        return CombatCluster_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_CombatCluster_CombatObjectBase_Create

// @f4 0x14103b480  game/ai/combat/CombatBlackboard.h:58
namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatGroup {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor;

// A set of actor handles, laid out as the engine's scatter table.  src: modding community (field names)
struct BSTSetBase {
    BSTSetBase(const BSTSetBase& other) throw() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor), pTable(0)
    {
        other.BSTSetBase_CopyTo_Actor(this);
    }

    void BSTSetBase_CopyTo_Actor(BSTSetBase* destination) const throw();

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const TableSentinel* pTerminator;
    uint64_t unk20;
    void* pTable;
};

struct CombatBlackboardSetMember {
    void CombatBlackboardMember_CreateObject_Actor(void* storage, const BSTSetBase& value);
};

// Builds a copy of the value in the given storage; null storage is ignored.
void CombatBlackboardSetMember::CombatBlackboardMember_CreateObject_Actor(void* apObject, const BSTSetBase& apCopyObject)
{
    new (apObject) BSTSetBase(apCopyObject);
}
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatGroup

// @f4 0x14103b4b0  game/ai/combat/CombatBlackboard.h:57
namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatGroup_2 {
extern char BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor[];
struct StringSlot { char pad[0xc]; uint32_t a, b, c; const char* str; uint64_t pad2; void* d; };
void ConstructStringSlot(void* self, StringSlot* apObject) { if (apObject) { apObject->a = 0; apObject->b = 0; apObject->c = 0; apObject->str = BSTScatterTableKernel_deadbeef_BSTScatterTableTraits_BSPointerHandle_Actor; apObject->d = 0; } }
}   // namespace ns_CombatBlackboardMember_CreateObject_CombatBlackboardMemberBase_BSTSet_BSPointerHandle_CombatGroup_2

// @f4 0x14103b4d0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_Actor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_Actor(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSPointerHandle_Actor

// @f4 0x14103b510  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_CombatCluster_CombatObjectBase_Destroy(void*, CombatObjectBase* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
