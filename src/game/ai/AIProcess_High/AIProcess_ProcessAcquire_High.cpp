#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "shared/HandleManager.h"
#include "types/BGSListForm.h"
#include "types/CachedValues.h"
#include "types/HighProcessData.h"
#include "types/MiddleLowProcessData.h"
#include "types/PackageLocation.h"
// Equivalent typed-handle lifetime to the untyped handle's reset-on-destruction:
// CommonLibF4, RE/Bethesda/BSPointerHandle.h (BSUntypedPointerHandle).
// The shared layout omits this special member. Confined to this partial declaration.
template<> class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : BSUntypedPointerHandle<21,5>(other) {}
    ~BSPointerHandle() { iBits = 0; }
};
static_assert(sizeof(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >) == 4, "ObjectRefHandle width");
#include "Actor.h"
#include "AITimer.h"
#include "ActorPackage.h"
#include "BSSimpleList.h"

struct MiddleHighProcessData;
struct ObjectstoAcquire;
class TESBoundObject;
class TESPackage;
// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    bool SetTargetForPackage(Actor*);
    void SetTarget(Actor*, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    void ClearTarget();
    int GetProcedureIndexRunning() const;
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor*, int);
    void SetActionHeadTrackTarget(Actor*, TESObjectREFR*);
private:
    void ProcessAcquire_High(Actor* apActor);
    bool CheckIfHasObject_High(Actor*, int);
    bool ProcessActivate_High(Actor*, bool);
    void ProcessBuyObject_High(Actor*);
    void ProcessPickPocket_High(Actor*);
    void ProcessKill_High(Actor*);
    void ProcessSteal_High(Actor*);
    TESPackage* GetPackageThatIsRunning(); // GetPackageThatIsRunning
    TESPackage* GetRunOncePackage(); // GetRunOncePackage
public:
    MiddleLowProcessData* pMiddleLow;   // 0x0
    MiddleHighProcessData* pMiddleHigh;   // 0x8
    HighProcessData* pHigh;   // 0x10
    ActorPackage CurrentPackage;   // 0x18
    float fHourLastProcessed;   // 0x48
    float fTimeAdjustmentsMade;   // 0x4c
    unsigned int iDateLastProcessed;   // 0x50
    CachedValues* pCachedValues;   // 0x58
    int iNumberItemsActivate;   // 0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;   // 0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;   // 0x78
    ObjectstoAcquire* pAcquireObject;   // 0x88
    ObjectstoAcquire* pSavedAcquireObject;   // 0x90
    float fEssentialDownTimer;   // 0x98
    float fDeathTime;   // 0x9c
    float fTrackedDamage;   // 0xa0
    TESBoundObject* pItemBeingUsed;   // 0xa8
    AITimer fCombatDelayTimer;   // 0xb0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hFollowTarget;   // 0xb8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0xbc
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericLocation;   // 0xc0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hGenericSecondLocation;   // 0xc4
    BGSListForm* pTargetFormList;   // 0xc8
    unsigned int CurrentSpeakingTopicID;   // 0xd0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hPatrolLocation;   // 0xd4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hIdleTarget;   // 0xd8
    short sFormListNumb;   // 0xdc
    unsigned char ucLowProcessFlags;   // 0xde
    unsigned char ucProcessLevel;   // 0xdf
    bool bSkippedTimeStampForPathing;   // 0xe0
    bool bIgnoringCombat;   // 0xe1
    bool bEndAlarmOnActor;   // 0xe2
    bool bEscortingPlayer;   // 0xe3
    bool bUpdateEditorDeadModel;   // 0xe4
    bool bEditorDeadActive;   // 0xe5
    bool InitializingPosition;   // 0xe6
};

#include "NiPointer.h"

class TESBoundObject : public TESForm {};

enum FormType { kLight = 0x22 };

static inline bool IsDeleted(const TESForm* form) { return (form->iFormFlags & (1u << 5)) != 0; }
static inline bool IsDisabled(const TESForm* form) { return (form->iFormFlags & (1u << 11)) != 0; }

static inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref->cFormType == ACHR_ID ? static_cast<Actor*>(ref) : 0;
}

static inline void InitiateGetUpPackage(Actor* actor)
{
    typedef void (*InitiateGetUpPackageFn)(Actor*);
    (*reinterpret_cast<const InitiateGetUpPackageFn* const*>(actor))[249](actor);
}

class TESObjectLIGH : public TESBoundObject {
public:
    bool IsCarryable() const { return (data_flags & (1u << 1)) != 0; }

    unsigned char pad_0020[0x134];
    unsigned int data_flags;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
    unsigned int flags;
    BSHandleRefObject* reference;
};
extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template<class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const ObjectRefHandle& handle, NiPointer<T>& pointer)
    {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& pointer)
    {
        const unsigned indexMask = 0x1fffff;
        const unsigned ageMask = 0x3e00000;
        const unsigned activeMask = 0x4000000;
        if (handle.iBits) {
            unsigned int index = handle.iBits & indexMask;
            unsigned int age = handle.iBits & ageMask;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            pointer = static_cast<T*>(entry.reference);
            if (!(entry.flags & activeMask) || (entry.flags & ageMask) != age ||
                (pointer->m_uiRefCount >> 11) != index) {
                handle.iBits = 0;
                pointer = 0;
            }
        } else {
            pointer = 0;
        }
        return pointer != 0;
    }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;

enum PACKAGE_OBJECT_TYPE {
    kActivatorObject = 1,
    kBookObject = 4,
    kContainerObject = 5,
    kLightObject = 7,
    kFloraObject = 9,
    kFurnitureObject = 10,
    kWeaponObject = 11,
    kFirstEquipmentObject = 16,
    POTYPE_WEAR = 17,
    kEquipmentObject18 = 18,
    kLastEquipmentObject = 20,
    kSpellObject = 21,
    kMiscObject = 25,
    kObjectCategory26 = 26,
    kObjectCategory27 = 27
};

enum PACK_TARG_TYPE { kReferenceTarget = 0, kLinkedReferenceTarget = 3 };

class PackageTarget {
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
    NiPointer<TESObjectREFR> GetReference() const { return ResolveReference(GetTargReference()); }

private:
    static NiPointer<TESObjectREFR> ResolveReference(const ObjectRefHandle& handle)
    {
        NiPointer<TESObjectREFR> reference;
        ObjectRefHandleManager::GetSmartPointer(handle, reference);
        return reference;
    }

    ObjectRefHandle GetTargReference() const;
};

enum PACKAGE_PROCEDURE_TYPE { kEatProcedure = 5, kExploreAcquireGeneric = 0x18 };

struct PackageSchedule {
    char PSData_eMonth, PSData_eDayOfWeek, PSData_cDate, PSData_cHour, PSData_cMin;
    int PSData_iDuration;
};

class TESPackage : public TESForm {
public:
    enum PackageType { kPackageMode0 = 0, kPackageMode3 = 3, kPackageMode8 = 8, kPackageMode16 = 16 };

    int GetInitialTargetCount();
    PackageLocation* GetPackageSearchLocation();
    static PACKAGE_OBJECT_TYPE GetObjectTypeFromForm(TESForm*);
    virtual bool IsActorAtLocation(Actor* actor, bool useRadius, float radius, bool allowSitSleep);

    uint32_t PackData_iPackFlags;
    uint8_t PackData_cPackType;
    char beforeTarget[0x40 - 0x25];
    PackageTarget* pPackTarg;
    char pIdleCollection[0x50 - 0x48];
    PackageSchedule packSched;
    char beforeProcedureType[0xc0 - 0x5c];
    PACKAGE_PROCEDURE_TYPE procedureType;
};

#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
// Const-pointee specialization matching the ExtraDataList intrusive smart pointer layout.
template<> class BSTSmartPointer<const ExtraDataList, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    const ExtraDataList* pPtr;
};

// src: PC_PDB_2019 (ObjectstoAcquire)
struct ObjectstoAcquire {
    enum Acquisition { kBuy = 3, kSteal = 4, kPickPocket = 5, kKill = 6 };
    ObjectRefHandle hRef;
    TESBoundObject* pObject;
    int iamount;
    int iWantValue;
    BSTSmartPointer<const ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
    Acquisition eType;
    bool bSteal;
    bool bKill;
};

static_assert(offsetof(ObjectstoAcquire, hRef) == 0, "acquisition handle");
static_assert(offsetof(ObjectstoAcquire, pObject) == 8, "requested object");
static_assert(offsetof(ObjectstoAcquire, eType) == 0x20, "acquisition mode");
static_assert(sizeof(ObjectstoAcquire) == 0x28, "acquisition entry");
typedef BSSimpleList<ObjectstoAcquire*> AcquireList;
// Equivalent to BSSimpleList<T>::IsEmpty() (checks next link then head item).
static inline bool IsListEmpty(const AcquireList& list) { return !list.m_pkNext && !list.m_item; }
extern "C" void AcquireList_Remove_BSSimpleList_ObjectstoAcquire_Remove(AcquireList*, ObjectstoAcquire* const&, void (*)(AcquireList*, void*), void*);

struct MiddleHighProcessData {
    char beforeAcquiredObjectType[0x490];
    PACKAGE_OBJECT_TYPE eUseItem;
};

static inline bool KeepsEquipment(const ActorPackage* package) { return (package->iModifiedPackageFlag & (1u << 21)) != 0; }

static inline ActorPackage* GetCurrentActorPackage(AIProcess* process)
{
    return process->CurrentPackage.pPackage ? &process->CurrentPackage : 0;
}

extern "C" {
    bool Actor_IsInSittingSleepingState_(Actor*, bool);
    void TESObjectREFR_InitDefaultWorn_(TESObjectREFR*, bool, bool);
}

// src: PC_PDB_2019 0x140e5d6f0 AIProcess::ProcessAcquire_High
void AIProcess::ProcessAcquire_High(Actor* apActor)
{
    TESPackage* pPack = GetPackageThatIsRunning();
    if (pPack) {
        if (Actor_IsInSittingSleepingState_(apActor, false))
            InitiateGetUpPackage(apActor);

        int ainumb = pPack->GetInitialTargetCount();
        if (ainumb <= 0)
            ainumb = 1;

        NiPointer<TESObjectREFR> sptarget;
        ObjectRefHandleManager::GetSmartPointer(this->hTarget, sptarget);
        PackageTarget* target = pPack->pPackTarg;
        if (!CheckIfHasObject_High(apActor, ainumb)) {
            if (!sptarget || IsDeleted(sptarget) || IsDisabled(sptarget) || !this->pAcquireObject) {
                SetTargetForPackage(apActor);
                ObjectRefHandleManager::GetSmartPointer(this->hTarget, sptarget);
            }

            if (pPack->PackData_cPackType == TESPackage::kPackageMode0 &&
                (target->GetTargObjectType() == kWeaponObject ||
                 (target->GetTargObjectType() >= kFirstEquipmentObject && target->GetTargObjectType() <= kLastEquipmentObject))) {
                ProcessActivate_High(apActor, true);
                if (GetProcedureIndexRunning() > 1) {
                    if (IsListEmpty(this->ObjectList)) {
                        AddToProcedureIndexRunning(apActor, 1);
                        if (target->GetTargObjectType() == POTYPE_WEAR) {
                            bool equipDefaultItems = true;
                            ActorPackage* pactorPack = GetCurrentActorPackage(this);
                            if (this->CurrentPackage.pPackage && pactorPack && KeepsEquipment(pactorPack))
                                equipDefaultItems = false;
                            TESObjectREFR_InitDefaultWorn_(apActor, equipDefaultItems, true);
                        }
                    } else {
                        AddToProcedureIndexRunning(apActor, -1);
                        this->pAcquireObject = this->ObjectList.m_item;
                        AcquireList_Remove_BSSimpleList_ObjectstoAcquire_Remove(&this->ObjectList, this->pAcquireObject, 0, 0);
                        SetTarget(apActor, this->pAcquireObject->hRef);
                    }
                }
            } else if (CheckIfHasObject_High(apActor, ainumb)) {
                if (GetRunOncePackage()) {
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }
                if (!pPack->IsActorAtLocation(apActor, false, -1.0f, false) && pPack->PackData_cPackType == TESPackage::kPackageMode3) {
                    SetProcedureIndexRunning(0);
                } else if (pPack->procedureType == kExploreAcquireGeneric && pPack->packSched.PSData_iDuration == 0) {
                    AddToProcedureIndexRunning(apActor, 2);
                    return;
                } else {
                    AddToProcedureIndexRunning(apActor, 1);
                }
            } else {
                if (!sptarget || IsDeleted(sptarget) || IsDisabled(sptarget))
                    SetTargetForPackage(apActor);

                if (pPack->PackData_cPackType == TESPackage::kPackageMode8 || pPack->PackData_cPackType == TESPackage::kPackageMode16) {
                    if (pPack->pPackTarg && pPack->pPackTarg->GetTargType() != kReferenceTarget &&
                        pPack->pPackTarg->GetTargType() != kLinkedReferenceTarget && !pPack->GetPackageSearchLocation()) {
                        ClearTarget();
                        AddToProcedureIndexRunning(apActor, 1);
                        goto finished;
                    }

                    PACKAGE_OBJECT_TYPE objectType =
                        sptarget ? TESPackage::GetObjectTypeFromForm(sptarget->data.pObjectReference) : pPack->pPackTarg->GetTargObjectType();
                    switch (objectType) {
                    case kActivatorObject:
                    case kBookObject:
                    case kContainerObject:
                    case kFloraObject:
                    case kFurnitureObject:
                    case kEquipmentObject18:
                    case kSpellObject:
                    case kMiscObject:
                    case kObjectCategory26:
                    case kObjectCategory27:
                        this->pMiddleHigh->eUseItem = objectType;
                        AddToProcedureIndexRunning(apActor, 1);
                        goto finished;
                    case kLightObject: {
                        TESBoundObject* object = sptarget->data.pObjectReference;
                        TESObjectLIGH* plight = object->cFormType == kLight ?
                            static_cast<TESObjectLIGH*>(sptarget->data.pObjectReference) : 0;
                        if (plight && !plight->IsCarryable())
                            AddToProcedureIndexRunning(apActor, 1);
                        this->pMiddleHigh->eUseItem = objectType;
                        goto finished;
                    }
                    default:
                        break;
                    }
                }

                if (!sptarget) {
                    AddToProcedureIndexRunning(apActor, 1);
                    return;
                }

                if (AsActor(sptarget)) {
                    if (this->pAcquireObject) {
                        if (this->pAcquireObject->eType == ObjectstoAcquire::kPickPocket)
                            ProcessPickPocket_High(apActor);
                        else if (this->pAcquireObject->eType == ObjectstoAcquire::kKill)
                            ProcessKill_High(apActor);
                        else if (this->pAcquireObject->eType == ObjectstoAcquire::kBuy)
                            ProcessBuyObject_High(apActor);
                        else
                            ProcessActivate_High(apActor, false);
                    } else {
                        AddToProcedureIndexRunning(apActor, 1);
                    }
                } else if (this->pAcquireObject) {
                    NiPointer<TESObjectREFR> spref;
                    ObjectRefHandleManager::GetSmartPointer(this->pAcquireObject->hRef, spref);
                    TESObjectREFR* lookAt = spref;
                    SetActionHeadTrackTarget(apActor, lookAt);
                    if (this->pAcquireObject->eType == ObjectstoAcquire::kSteal)
                        ProcessSteal_High(apActor);
                    else if (this->CurrentPackage.pPackage->procedureType == kEatProcedure)
                        ProcessActivate_High(apActor, false);
                    else
                        ProcessActivate_High(apActor, true);
                } else {
                    bool bSameTarget = (pPack->pPackTarg && pPack->pPackTarg->GetReference() == sptarget);
                    if (!bSameTarget)
                        AddToProcedureIndexRunning(apActor, 1);
                    else
                        ProcessActivate_High(apActor, true);
                }
            finished:;
            }
        } else {
            if (this->CurrentPackage.pPackage->procedureType == kExploreAcquireGeneric)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
        }
        return;
    }
}
