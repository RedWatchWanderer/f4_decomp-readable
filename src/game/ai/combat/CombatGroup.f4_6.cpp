// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "AITimeStamp.h"
#include "Setting.h"
#include <float.h>
#include <new>

// @f4 0x14102d720
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatGroup_AddSearchLocation {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm;
class Actor;
class CombatSearchDoor;

// src: PC_PDB_2019 (layout)
class BGSWorldLocation {
public:
    float GetModifiedDistanceSquared(const BGSWorldLocation& arLocation, const NiPoint3& arModifier) const;

    NiPoint3 Point;    // 0x00
    TESForm* pSpace;   // 0x10
};

// The engine's actor handle, with its user copy constructor.  src: reasoned
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5> {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) { iBits = arHandle.iBits; }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor {
public:
    ActorHandle GetActorHandle();
};

// src: reasoned (layout from the stores of this function)
class CombatSearchLocation {
public:
    enum TYPE {
    };

    BGSWorldLocation Location;    // 0x00
    ActorHandle hActor;           // 0x18
    TYPE eType;                   // 0x1c
    AITimeStamp Time;             // 0x20
    float fRadius;                // 0x24
    unsigned int uiState;         // 0x28
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    unsigned int Add(const T& aItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* apLock);   // BSReadWriteLock::UnlockWrite

// src: symbol map (BSAutoLockWriteLockPolicy<BSReadWriteLock>)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { BSReadWriteLock_LockForWrite(&arLock); }
    static void Unlock(T& arLock) { BSReadWriteLock_UnlockWrite(&arLock); }
};

// src: PC_PDB_2019 (layout, from offset 0xd8)
class CombatGroup {
public:
    void AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType, float afRadius, float afTime);

    char cGroupData[0xd8];                                                   // 0x00, fields not used here
    float fSearchRadius;                                                     // 0xd8
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;   // 0xe0
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;   // 0xf8
    unsigned int uiInitializedMemberCount;                                   // 0x110
    unsigned int uiFleeingMemberCount;                                       // 0x114
    unsigned int uiNonFleeingMemberCount;                                    // 0x118
    char cCombatMusicState;                                                  // 0x11c
    BSReadWriteLock Lock;                                                    // 0x120
};

extern Setting* pCombatSearchLocationScoreArray_2[];   // pCombatSearchLocationScoreArray
extern float AITimer_fTimer;        // current AI time
extern const float real_7f7fffff;  // FLT_MAX
extern const float fCombatSearchLocationRadiusStandard_uValue_str;  // 64.0, default search radius
extern const float fCombatSearchLocationDuplicateDistance_uValue_str;  // 128.0, distance at which two search locations count as one

// src: PC_PDB_2019 0x14102d720
void CombatGroup::AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType, float afRadius, float afTime)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);
    ActorHandle hactor = apActor->GetActorHandle();
    if (!(afRadius > 0.0f))
        afRadius = fCombatSearchLocationRadiusStandard_uValue_str;
    BSScrapArray<unsigned int> removeLocationArray;
    for (unsigned int i = 0; i < SearchLocations.size; ++i) {
        CombatSearchLocation& rLocation = SearchLocations[i];
        if (!(rLocation.Time.fTimeStamp > -FLT_MAX) || rLocation.Time.fTimeStamp >= real_7f7fffff)
            continue;
        if (rLocation.eType == aeType && rLocation.hActor.iBits == hactor.iBits) {
            removeLocationArray.Add(i);
        } else {
            const float fMaxDistance = fCombatSearchLocationDuplicateDistance_uValue_str;
            if (rLocation.Location.GetModifiedDistanceSquared(arLocation, NiPoint3(1.0f, 1.0f, 0.25f)) >= fMaxDistance * fMaxDistance)
                continue;
            float fScore;
            if (!(rLocation.Time.fTimeStamp > -FLT_MAX) || rLocation.Time.fTimeStamp >= real_7f7fffff)
                fScore = -1.0f;
            else
                fScore = pCombatSearchLocationScoreArray_2[rLocation.eType]->uValue.f - (AITimer_fTimer - rLocation.Time.fTimeStamp);
            if (fScore >= pCombatSearchLocationScoreArray_2[aeType]->uValue.f)
                return;
            removeLocationArray.Add(i);
        }
    }
    AITimeStamp kTime;
    if (afTime > -FLT_MAX)
        kTime.fTimeStamp = afTime;
    else
        kTime.fTimeStamp = AITimer_fTimer;
    CombatSearchLocation kLocation;
    kLocation.hActor = apActor->GetActorHandle();
    kLocation.Location = arLocation;
    kLocation.Time = kTime;
    kLocation.fRadius = afRadius;
    kLocation.eType = aeType;
    kLocation.uiState = 0;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>& rLocations = SearchLocations;
    unsigned int uiIndex = rLocations.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&rLocations), rLocations.capacity, sizeof(CombatSearchLocation));
    new (&rLocations[uiIndex]) CombatSearchLocation(kLocation);
    for (unsigned int i = 0; i < removeLocationArray.size; ++i) {
        AITimeStamp kInvalid;
        kInvalid.fTimeStamp = -FLT_MAX;
        SearchLocations[removeLocationArray[i]].Time = kInvalid;
    }
}
}   // namespace ns_CombatGroup_AddSearchLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
