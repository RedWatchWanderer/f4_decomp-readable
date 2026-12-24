// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <float.h>

// @f4 0x141027800
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatGroup_UpdateDetection {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class CombatTarget;
class CombatMember;
class CombatState;
class CombatDialogueManager;
class Pathing;
class PlayerCharacter;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

enum DETECTION_PRIORITY {
    DETECTION_PRIORITY_NONE = 0,
    DETECTION_PRIORITY_VERY_LOW = 1,
    DETECTION_PRIORITY_LOW = 2,
    DETECTION_PRIORITY_NORMAL = 3,
    DETECTION_PRIORITY_HIGH = 4,
    DETECTION_PRIORITY_CRITICAL = 5
};

extern float AITimer_fTimer;                          // the AI timer's current time
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;               // the player
extern CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_113;         // CombatDialogueManager singleton
extern Pathing* BSTSingletonSDMBase_pinstanceS_3;                       // Pathing singleton

extern SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold;
extern SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointDetectionSoundThresholdRadius;
extern SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold;
extern SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionKnownDistanceLimit;
extern SettingT<GameSettingCollection> fCombatDetectionLostTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionLostCheckKnownDistance;
extern SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateTimeThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionAttackDuplicateDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointAttackedMaxValue;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackSeenRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackHeardRadius;
extern SettingT<GameSettingCollection> fCombatDetectionEventDuplicateTimeThreshold;
extern SettingT<GameSettingCollection> fCombatDetectionEventDuplicateDistanceThreshold;
extern SettingT<GameSettingCollection> fCombatStealthPointDetectedEventMaxValue;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventSeenRadius;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventHeardRadius;
extern SettingT<GameSettingCollection> fCombatDetectionSuspectedKnownTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionSuspectedAttackTimeLimit;
extern SettingT<GameSettingCollection> fCombatDetectionConfirmedAttackTime;
extern SettingT<GameSettingCollection> fCombatDetectionLowPriorityDistance;
extern SettingT<GameSettingCollection> fCombatDetectionVeryLowPriorityDistance;

struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pObject;
    bool IsValid(unsigned int aiHandleBits) const {
        return (iHandleEntryBits & 0x4000000) != 0 && ((iHandleEntryBits ^ aiHandleBits) & 0x3e00000) == 0;
    }
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

static inline bool IsHandleValid(ActorHandle ahHandle) {
    const unsigned int iIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    if (!rEntry.IsValid(ahHandle.iBits))
        return false;
    return (rEntry.pObject->m_uiRefCount >> 11) == iIndex;
}

class BGSWorldLocation {
public:
    BGSWorldLocation() {}
    BGSWorldLocation(const NiPoint3& arPoint, TESForm* apSpace) : Point(arPoint), pSpace(apSpace) {}
    BGSWorldLocation& operator=(const BGSWorldLocation& arOther) {
        Point = arOther.Point;
        pSpace = arOther.pSpace;
        return *this;
    }
    NiPoint3 Point;
    TESForm* pSpace;
};

class DetectionLevels {
public:
    static short MaxLevel(short a, short b) { return a > b ? a : b; }
    short Highest() const { return MaxLevel(sVisualLevel, sSoundLevel); }
    void Clear() {
        sVisualLevel = -1000;
        sSoundLevel = -1000;
    }
    short sVisualLevel;
    short sSoundLevel;
};

class DetectionState : public NiRefObject {
public:
    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp fLast360LOSTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fDetectionRunTimeStamp;
    DetectionLevels DetectionLevel;
    unsigned int nDetectionType : 2;
    unsigned int bLOS : 1;
    unsigned int b360LOS : 1;
    unsigned int nLOSLocation : 3;
    bool GetLOS() const { return bLOS; }
    bool Get360LOS() const { return b360LOS; }
};

// the kit Actor and TESObjectREFR declare no member functions; these give the two by-value getters their member shape
class ActorCalls {
public:
    ActorHandle Actor_GetActorHandle();                    // Actor::GetActorHandle
};
class RefCalls {
public:
    BGSWorldLocation TESObjectREFR_GetWorldLocation() const;         // TESObjectREFR::GetWorldLocation
};
inline ActorHandle GetActorHandle(Actor* apActor) { return ((ActorCalls*)apActor)->Actor_GetActorHandle(); }
inline BGSWorldLocation GetWorldLocation(const TESObjectREFR* apRef) { return ((const RefCalls*)apRef)->TESObjectREFR_GetWorldLocation(); }
extern bool DetectionLevels_Merge(DetectionLevels* self, DetectionLevels aDetectionLevel);             // DetectionLevels::Merge
extern bool Actor_IsSneaking(const Actor* self);                                                  // Actor::IsSneaking
extern bool Actor_IsInvisible(const Actor* self);                                                  // Actor::IsInvisible
extern bool Actor_IsInActiveCombat(const Actor* self);                                                  // Actor::IsInActiveCombat
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);          // CombatUtilities::CalculateDistanceSquared
extern float CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(const TESObjectREFR* apRef, const BGSWorldLocation& arWorldLoc);    // CombatUtilities::CalculateDistanceSquared
extern float BGSWorldLocation_GetDistanceSquared(const BGSWorldLocation* self, const BGSWorldLocation& arWorldLocation);   // BGSWorldLocation::GetDistanceSquared
extern BSPathingLocation* Pathing_MakePathingLocation_Actor(Pathing* self, BSPathingLocation* apRet, const Actor* apActor);   // Pathing::MakePathingLocation
extern bool CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);  // CombatUtilities::CheckNavmeshLineOfSight
extern void BSPathingLocation_dtor(BSPathingLocation* self);                                            // BSPathingLocation::~BSPathingLocation
extern NiPoint3 CalculateModifiedAttackLocation(const Actor* apObserver, const CombatTarget* apTarget, const NiPoint3& aEventLocation, bool abSeen);   // GetCombatDetectionAttackLocation
extern bool CombatDialogueManager_StartDialogue_Actor_TESObjectREFR_int_int_bool_float(const CombatDialogueManager* self, Actor* apSpeaker, TESObjectREFR* apTarget, int aiDialogueType,
                          int aiDialogueTopic, bool abInterrupt, float afOverrideTimer);       // CombatDialogueManager::StartDialogue
extern void CombatState_UpdateDetection(CombatState* self, Actor* apTarget, const DetectionState* apDetectionState);   // CombatState::UpdateDetection
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* self);                                              // BSReadWriteLock::LockForRead
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* self);                                              // BSReadWriteLock::UnlockRead

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { BSReadWriteLock_LockForRead(pLock); }
    ~BSAutoReadLock() {
        if (pLock)
            BSReadWriteLock_UnlockRead(pLock);
    }
    BSReadWriteLock* pLock;
};

class CombatActor {
public:
    enum {
        kKnown = 0x10000,
        kLost = 0x20000,
        kLOS = 0x40000,
        k360LOS = 0x80000,
        kSuspected = 0x100000,
        kConfirmed = 0x200000,
        kSearching = 0x400000
    };
    bool QFlag(unsigned int aiBit) const { return ((Flags >> aiBit) & 1) != 0; }
    void SetFlag(unsigned int aiFlag, bool abValue) {
        if (abValue)
            Flags |= aiFlag;
        else
            Flags &= ~aiFlag;
    }
    ActorHandle hActor;
    float fWeightedDPS;
    float fCombatStrength;
    unsigned int Flags;
};

inline AITimeStamp AITimeNow() {
    AITimeStamp stamp;
    stamp.fTimeStamp = AITimer_fTimer;
    return stamp;
}
inline AITimeStamp AITimeNever() {
    AITimeStamp stamp;
    stamp.fTimeStamp = -FLT_MAX;
    return stamp;
}

class CombatTarget : public CombatActor {
public:
    bool IsKnown() const { return QFlag(16); }
    bool IsLost() const { return QFlag(17); }
    bool IsSuspected() const { return QFlag(20); }
    bool IsConfirmed() const { return QFlag(21); }
    void SetSuspected(bool abValue);
    void SetConfirmed(bool abValue) {
        const unsigned int uiFlags = Flags;
        if (abValue)
            Flags = uiFlags | kConfirmed;
        else
            Flags = uiFlags & ~kConfirmed;
    }
    void SetLost(bool abLost) {
        if (IsLost() != abLost) {
            SetFlag(kLost, abLost);
            fLostTimeStamp = abLost ? AITimeNow() : AITimeNever();
            SetFlag(kKnown, abLost ? false : IsKnown());
        }
    }
    void SetLastSeen(const BGSWorldLocation& arSeen, const BGSWorldLocation& arVisible) {
        fLastSeenTimeStamp.fTimeStamp = AITimer_fTimer;
        LastSeenLocation = arSeen;
        LastVisibleLocation = arVisible;
    }
    void SetLastAttack(const BGSWorldLocation& arLocation) {
        fLastAttackTimeStamp.fTimeStamp = AITimer_fTimer;
        LastAttackLocation = arLocation;
        SetFlag(kSearching, false);
    }
    void SetLastDetectedEvent(const BGSWorldLocation& arLocation) {
        fLastDetectedEventTimeStamp.fTimeStamp = AITimer_fTimer;
        LastDetectedEventLocation = arLocation;
    }
    void SetLastKnown(const BGSWorldLocation& arLocation) {
        fLastKnownTimeStamp.fTimeStamp = AITimer_fTimer;
        LastKnownLocation = arLocation;
        SetFlag(kSearching, false);
    }
    void SetDetectingMember(const ActorHandle& ahMember, const bool& abLOS, const bool& ab360LOS) {
        hDetectingMember = ahMember;
        SetFlag(kLOS, abLOS);
        SetFlag(k360LOS, ab360LOS);
    }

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
    ActorHandle hDetectingMember;
    unsigned short usAttackerCount;
};

class CombatController {
public:
    char pad_0000[0x48];
    CombatState* pCombatState;
    char pad_0050[0x1c];
    ActorHandle hTarget;
};

class CombatSearchLocation {
public:
    enum TYPE { TYPE_0, TYPE_1, TYPE_EVENT, TYPE_ATTACK };
};

template <class T> inline T NiMin(const T& a, const T& b) { return a < b ? a : b; }

inline bool IsWithinDistance(const BGSWorldLocation& arA, const BGSWorldLocation& arB, float afDistance) {
    return BGSWorldLocation_GetDistanceSquared(&arA, arB) < afDistance * afDistance;
}
inline float DistanceSquared(const NiPoint3& arA, const NiPoint3& arB) {
    const NiPoint3 d = arA - arB;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

class CombatGroup {
public:
    DETECTION_PRIORITY UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState);
    CombatTarget* GetCombatTargetForActor(const ActorHandle& ahActor);   // CombatGroup::GetCombatTargetForActor
    void AddSearchLocation(Actor* apActor, const BGSWorldLocation& arLocation, CombatSearchLocation::TYPE aeType,
                           float afRadius, float afTime);

private:
    // Q14: throw() drops the read-lock guard's unwind frame so the accepted /EHsc /fp:fast set builds the game's frameless shape (L0499)
    const CombatMember* GetCombatMemberForActor(Actor* apActor) const throw();
    void CalculateDetectionLevel(CombatTarget* apCombatTarget) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    char TargetArray[24];
    char MemberArrayData[16];
    unsigned int uiMemberCount;
    char pad_0034[0x64];
    unsigned int uiSearchCount;
    char pad_009c[0x84];
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x141027800
DETECTION_PRIORITY CombatGroup::UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState) {
    DETECTION_PRIORITY ePriority = DETECTION_PRIORITY_NONE;
    if (apTarget) {
        CombatTarget* pTarget = GetCombatTargetForActor(((ActorCalls*)apTarget)->Actor_GetActorHandle());
        if (pTarget) {
            bool bMember;
            {
                BSAutoReadLock lock(Lock);
                bMember = GetCombatMemberForActor(apMember) != 0;
            }
            if (bMember) {
                BGSWorldLocation targetWorldLoc = GetWorldLocation(apTarget);
                const bool bPreviouslyDetected = pTarget->fLastDetectedTimeStamp.fTimeStamp != -FLT_MAX ||
                                                 pTarget->fLastAttackTimeStamp.fTimeStamp != -FLT_MAX;
                ActorHandle hmember = ((ActorCalls*)apMember)->Actor_GetActorHandle();

                if (DetectionLevels_Merge(&pTarget->DetectionLevel, apDetectionState->DetectionLevel)) {
                    pTarget->SetDetectingMember(hmember, apDetectionState->GetLOS(), apDetectionState->Get360LOS());
                } else if (hmember.iBits == pTarget->hDetectingMember.iBits || !IsHandleValid(pTarget->hDetectingMember)) {
                    if (uiMemberCount > 1) {
                        CalculateDetectionLevel(pTarget);
                    } else {
                        pTarget->DetectionLevel = apDetectionState->DetectionLevel;
                        pTarget->SetDetectingMember(hmember, apDetectionState->GetLOS(), apDetectionState->Get360LOS());
                    }
                }

                DetectionLevels newDetectionLevel = pTarget->DetectionLevel;
                if (newDetectionLevel.Highest() > 0 && pTarget->fStealthPoints > 0.0f) {
                    const bool bSneaking = Actor_IsSneaking(apTarget);
                    const int iVisualThreshold = bSneaking ? iCombatStealthPointSneakDetectionVisualThreshold.uValue.i
                                                           : iCombatStealthPointDetectionVisualThreshold.uValue.i;
                    const float fSoundRadius = fCombatStealthPointDetectionSoundThresholdRadius.uValue.f;
                    int iSoundThreshold;
                    if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(apMember, apTarget) > fSoundRadius * fSoundRadius)
                        iSoundThreshold = 0x7fffffff;
                    else
                        iSoundThreshold = bSneaking ? iCombatStealthPointSneakDetectionSoundThreshold.uValue.i
                                                    : iCombatStealthPointDetectionSoundThreshold.uValue.i;
                    if (newDetectionLevel.sVisualLevel > iVisualThreshold ||
                        newDetectionLevel.sSoundLevel > iSoundThreshold)
                        pTarget->fStealthPoints = 0.0f;
                    else
                        newDetectionLevel.Clear();
                }

                if (newDetectionLevel.Highest() > 0) {
                    pTarget->fLastDetectedTimeStamp.fTimeStamp = AITimer_fTimer;
                    pTarget->LastDetectedLocation = targetWorldLoc;
                    pTarget->SetFlag(CombatActor::kKnown, true);
                    pTarget->SetFlag(CombatActor::kConfirmed, true);
                    if (apDetectionState->Get360LOS()) {
                        pTarget->SetLastSeen(targetWorldLoc, BGSWorldLocation(apDetectionState->LastVisibleLocation,
                                                                              targetWorldLoc.pSpace));
                    }
                }

                if (pTarget->IsKnown()) {
                    if (AITimer_fTimer - pTarget->fLastDetectedTimeStamp.fTimeStamp <
                            fCombatDetectionKnownTimeLimit.uValue.f &&
                        IsWithinDistance(targetWorldLoc, pTarget->LastDetectedLocation,
                                         fCombatDetectionKnownDistanceLimit.uValue.f)) {
                        pTarget->SetLastKnown(targetWorldLoc);
                    } else {
                        if (targetWorldLoc.pSpace != pTarget->LastKnownLocation.pSpace) {
                            pTarget->SetLastKnown(targetWorldLoc);
                            pTarget->SetFlag(CombatActor::kKnown, false);
                        } else {
                            pTarget->SetFlag(CombatActor::kKnown, false);
                        }
                    }
                }

                if (pTarget->DetectionLevel.sVisualLevel > 0 && newDetectionLevel.sVisualLevel <= 0) {
                    pTarget->SetLastKnown(targetWorldLoc);
                    pTarget->SetLost(true);
                }

                const bool bWasLost = pTarget->IsLost();
                if (!pTarget->IsLost() &&
                    AITimer_fTimer - pTarget->fLastKnownTimeStamp.fTimeStamp > fCombatDetectionLostTimeLimit.uValue.f)
                    pTarget->SetLost(true);
                else if (pTarget->IsKnown())
                    pTarget->SetLost(false);

                if (newDetectionLevel.Highest() < 0 && !pTarget->IsLost()) {
                    if (apDetectionState->GetLOS() && (!pTarget->IsKnown() || Actor_IsInvisible(apTarget))) {
                        pTarget->SetLost(true);
                    } else if (!pTarget->IsKnown()) {
                        const float fCheckDistance = fCombatDetectionLostCheckKnownDistance.uValue.f;
                        if (CombatUtilities_CalculateDistanceSquared_TESObjectREFR_BGSWorldLocation(apMember, pTarget->LastKnownLocation) < fCheckDistance * fCheckDistance) {
                            BSPathingLocation memberPathingLocation;
                            Pathing_MakePathingLocation_Actor(BSTSingletonSDMBase_pinstanceS_3, &memberPathingLocation, apMember);
                            if (CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3(memberPathingLocation, pTarget->LastKnownLocation.Point))
                                pTarget->SetLost(true);
                            BSPathingLocation_dtor(&memberPathingLocation);
                        }
                    }
                }

                if (apDetectionState->DetectionLevel.Highest() == 0) {
                    if (apDetectionState->nDetectionType == 1) {
                        if (AITimer_fTimer - pTarget->fLastAttackTimeStamp.fTimeStamp >
                                fCombatDetectionAttackDuplicateTimeThreshold.uValue.f ||
                            DistanceSquared(pTarget->LastAttackLocation.Point, apDetectionState->DetectedEventLocation) >
                                fCombatDetectionAttackDuplicateDistanceThreshold.uValue.f *
                                    fCombatDetectionAttackDuplicateDistanceThreshold.uValue.f) {
                            pTarget->SetLastAttack(BGSWorldLocation(
                                CalculateModifiedAttackLocation(apMember, pTarget, NiPoint3(apDetectionState->DetectedEventLocation),
                                              apDetectionState->DetectionLevel.sVisualLevel >= 0),
                                targetWorldLoc.pSpace));
                            pTarget->fStealthPoints =
                                NiMin(pTarget->fStealthPoints, fCombatStealthPointAttackedMaxValue.uValue.f);
                            if (uiSearchCount > 0)
                                AddSearchLocation(apTarget, pTarget->LastAttackLocation,
                                                  CombatSearchLocation::TYPE_ATTACK,
                                                  apDetectionState->DetectionLevel.sVisualLevel >= 0
                                                      ? fCombatSearchLocationAttackSeenRadius.uValue.f
                                                      : fCombatSearchLocationAttackHeardRadius.uValue.f,
                                                  -FLT_MAX);
                        }
                    } else {
                        if (AITimer_fTimer - pTarget->fLastDetectedEventTimeStamp.fTimeStamp >
                                fCombatDetectionEventDuplicateTimeThreshold.uValue.f ||
                            DistanceSquared(pTarget->LastDetectedEventLocation.Point,
                                            apDetectionState->DetectedEventLocation) >
                                fCombatDetectionEventDuplicateDistanceThreshold.uValue.f *
                                    fCombatDetectionEventDuplicateDistanceThreshold.uValue.f) {
                            pTarget->SetLastDetectedEvent(
                                BGSWorldLocation(apDetectionState->DetectedEventLocation, targetWorldLoc.pSpace));
                            pTarget->fStealthPoints =
                                NiMin(pTarget->fStealthPoints, fCombatStealthPointDetectedEventMaxValue.uValue.f);
                            if (uiSearchCount > 0)
                                AddSearchLocation(apTarget, pTarget->LastDetectedEventLocation,
                                                  CombatSearchLocation::TYPE_EVENT,
                                                  apDetectionState->DetectionLevel.sVisualLevel >= 0
                                                      ? fCombatSearchLocationEventSeenRadius.uValue.f
                                                      : fCombatSearchLocationEventHeardRadius.uValue.f,
                                                  -FLT_MAX);
                        }
                    }
                }

                pTarget->SetSuspected(AITimer_fTimer - pTarget->fLastKnownTimeStamp.fTimeStamp <
                                          fCombatDetectionSuspectedKnownTimeLimit.uValue.f ||
                                      AITimer_fTimer - pTarget->fLastAttackTimeStamp.fTimeStamp <
                                          fCombatDetectionSuspectedAttackTimeLimit.uValue.f);
                pTarget->SetConfirmed(pTarget->IsConfirmed() || pTarget->fLastDetectedTimeStamp.fTimeStamp != -FLT_MAX ||
                                     (pTarget->IsSuspected() &&
                                      pTarget->fLastAttackTimeStamp.fTimeStamp - pTarget->fSuspectedTimeStamp.fTimeStamp >
                                          fCombatDetectionConfirmedAttackTime.uValue.f));

                if (uiSearchCount > 0 && bWasLost && !pTarget->IsLost() && apMember != (Actor*)TESObjectREFR_pPlayerRefr &&
                    Actor_IsInActiveCombat(apMember))
                    CombatDialogueManager_StartDialogue_Actor_TESObjectREFR_int_int_bool_float(BSTSingletonSDMBase_pinstanceS_113, apMember, apTarget, 5, bPreviouslyDetected ? 0x49 : 0x45, true, -1.0f);

                ePriority = DETECTION_PRIORITY_NORMAL;
                CombatController* pCombatController = (CombatController*)apMember->pCombatController;
                if (pCombatController && pCombatController->hTarget.iBits == pTarget->hActor.iBits) {
                    CombatState_UpdateDetection(pCombatController->pCombatState, apTarget, apDetectionState);
                    ePriority = apTarget == (Actor*)TESObjectREFR_pPlayerRefr ? DETECTION_PRIORITY_CRITICAL : DETECTION_PRIORITY_HIGH;
                } else if (apTarget != (Actor*)TESObjectREFR_pPlayerRefr && hmember.iBits != pTarget->hDetectingMember.iBits) {
                    const float fDistanceSquared = CombatUtilities_CalculateDistanceSquared_TESObjectREFR_TESObjectREFR(apMember, apTarget);
                    if (fDistanceSquared >
                        fCombatDetectionLowPriorityDistance.uValue.f * fCombatDetectionLowPriorityDistance.uValue.f)
                        ePriority = DETECTION_PRIORITY_LOW;
                    else if (fDistanceSquared > fCombatDetectionVeryLowPriorityDistance.uValue.f *
                                                    fCombatDetectionVeryLowPriorityDistance.uValue.f)
                        ePriority = DETECTION_PRIORITY_VERY_LOW;
                }
            }
        }
    }
    return (DETECTION_PRIORITY)ePriority;
}
}   // namespace ns_CombatGroup_UpdateDetection
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
