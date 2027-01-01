#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <math.h>
#include "Actor.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "BSTArray.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "shared/ProcessLists.h"
#include "shared/HandleManager.h"
#include "shared/SmartPtr.h"
#include "types/DoorTeleportData.h"
#include "types/PackageLocation.h"
#include "enums/PACKAGE_OBJECT_TYPE.h"

class TESWorldSpace;
class TESObjectCELL;
class ExtraDataList;
class TESPackage;


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T> class NiPointer
{
  public:
    T *m_pObject;
    NiPointer() : m_pObject(nullptr)
    {
    }
    void Swap(NiPointer &other)
    {
        T *old = m_pObject;
        m_pObject = other.m_pObject;
        other.m_pObject = old;
    }
    T *operator->() const { return m_pObject; }
    operator T *() const { return m_pObject; }
    NiPointer &operator=(const NiPointer &other)
    {
        if (m_pObject != other.m_pObject)
        {
            T *previous = m_pObject;
            if (other.m_pObject)
                other.m_pObject->IncRefCount();
            m_pObject = other.m_pObject;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    NiPointer &operator=(T *incoming)
    {
        T *previous = m_pObject;
        if (previous != incoming)
        {
            if (incoming)
                incoming->IncRefCount();
            m_pObject = incoming;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

  private:
    NiPointer(const NiPointer &);
};

template <class T, class Manager> class BSPointerHandleManagerInterface
{
  public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> Handle;
    static bool GetSmartPointer(Handle &handle, NiPointer<T> &reference);
    static bool GetSmartPointer(const Handle &handle, NiPointer<T> &reference);
};
// src: inferred from the handle lookup at 0x14000ab60.
struct HandleTableEntry
{
    unsigned int state;
    BSHandleRefObject *object;
};
static_assert(sizeof(HandleTableEntry) == 16, "handle entry size");
extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(Handle &handle, NiPointer<T> &reference)
{
    const unsigned int bits = handle.iBits;
    if (bits)
    {
        const unsigned int index = bits & 0x1fffff;
        const unsigned int generation = bits & 0x3e00000;
        const HandleTableEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        reference = static_cast<T *>(entry.object);
        if (!(entry.state & (1u << 26)) ||
            (entry.state & 0x3e00000) != generation ||
            (reference.m_pObject->BSHandleRefObject::m_uiRefCount >> 11) != index)
        {
            handle.iBits = 0;
            reference = nullptr;
        }
    }
    else
    {
        reference = nullptr;
    }
    return reference.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandles;
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorHandles;

bool ResolveHandle(const unsigned int*, SmartPtr&);
struct Owner;

class TESBoundObject : public TESForm {};
struct Owner;
Owner* ReleaseOwner(Owner*, unsigned int);
bool AIProcess_ProcessEscortOneHour_MiddleHigh(AIProcess* apProcess, Actor* apActor);
class PackageTarget
{
    friend bool AIProcess_ProcessEscortOneHour_MiddleHigh(AIProcess* apProcess, Actor* apActor);
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
};
class TESPackage : public TESForm
{
public:
    unsigned char pad20[0x4];
    unsigned char PackData_cPackType;    // 0x24
    unsigned char pad25[0x13];
    PackageLocation* pPackLoc;   // 0x38
    PackageTarget* pPackTarg;    // 0x40

    bool GetIsCreated();
    int GetInitialTargetCount();
    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool abUseRefTarget);
    TESWorldSpace* GetLocationWorld(Actor* apActor);
    const NiPoint3 GetLocationCoord(Actor* apActor);
};

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);
    volatile long iRefCount;
};

struct BGSObjectInstance
{
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    inline ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->iRefCount) == 0)
            pData->DeleteThis(1);
    }
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

struct ObjectstoAcquire {
    ObjectRefHandle hObject;      // 0x0
    TESBoundObject* pObject;      // 0x8
    int iCount;                   // 0x10
    ExtraDataList* pExtraList;    // 0x18
};

struct ActorVirtuals {
    void* otherFunctions[0x758 / 8];
    ObjectRefHandle* (*AddObjectToContainer)(Actor*, ObjectRefHandle*, BGSObjectInstance&, ExtraDataList*, int, const NiPoint3*, const NiPoint3*);   // 0x758
};

struct PackageVirtuals {
    void* otherFunctions[0x250 / 8];
    bool (*IsActorAtLocation)(TESPackage*, Actor*, bool, float, bool);   // 0x250
};

extern Actor* pPlayer_2;
extern TESBoundObject* pXMarker;
extern const float fAIEscortWaitDistanceInterior_uValue_str;
extern const float fAIEscortWaitDistanceExterior_uValue_str;

TESPackage* AIProcess_GetPackageThatIsRunning_2(AIProcess*);
TESBoundObject* Actor_GetObjectBeingEscorted(Actor*, unsigned int*);
bool TESObjectREFR_HasObjectId(const TESObjectREFR*, unsigned int, bool);
bool AIProcess_SetTargetForPackage(AIProcess*, Actor*);
unsigned int TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR*, const TESBoundObject*);
bool TESPackage_GetIsCreated(TESPackage*);
void AIProcess_SetProcedureIndexRunning(AIProcess*, int);
void AIProcess_AddToProcedureIndexRunning(AIProcess*, Actor*, int);
int PackageTarget_GetTargValue(const PackageTarget*);
TESObjectREFR* PackageLocation_GetLocReference(const PackageLocation*);
int TESPackage_GetInitialTargetCount(TESPackage*);
void Actor_PutItemInReference(Actor*, TESBoundObject*, TESObjectREFR*, int, unsigned int);
int PackageTarget_GetTargObjectType(const PackageTarget*);
void BSSimpleList_ObjectstoAcquire_Remove(BSSimpleList<ObjectstoAcquire*>*, ObjectstoAcquire* const&, void (*)(BSSimpleList<ObjectstoAcquire*>*, void*), void*);
void AIProcess_SetTarget(AIProcess*, Actor*, ObjectRefHandle*);
void TESObjectREFR_InitDefaultWorn(TESObjectREFR*, bool, bool);
void AIProcess_SetCurrentActionComplete(AIProcess*, bool);
void AIProcess_ClearCurrentPackage(AIProcess*, Actor&);
bool AIProcess_CheckforNewPackage(AIProcess*, Actor*, bool);
float TESPackage_GetPackageRadiusActorToRefTarget(TESPackage*, Actor*, bool);
void Actor_StopMoving(Actor*, float);
float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR*, const TESObjectREFR*, bool, bool, bool);
TESWorldSpace* TESPackage_GetLocationWorld(TESPackage*, Actor*);
TESObjectCELL* TESPackage_GetLocationCell(TESPackage*, Actor*);
const NiPoint3 TESPackage_GetLocationCoord(TESPackage*, Actor*);
bool Actor_SetPathfindingGoal_NiPoint3(Actor*, const NiPoint3&, TESObjectCELL*, TESWorldSpace*, float, void*);
void* TESObjectREFR_HasContainer(TESObjectREFR*);
bool Actor_IsPathingComplete(Actor*);

static __forceinline Actor* AsActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == ACHR_ID ? static_cast<Actor*>(apRef) : nullptr;
}

static __forceinline bool IsEscortTarget(Actor* apActor, TESObjectREFR* apTarget)
{
    return AsActor(apTarget) || TESObjectREFR_HasObjectId(apActor, apTarget->iFormID, false);
}

static __forceinline const NiPoint3* GetDropLocation(PackageLocation* apLocation, TESObjectREFR* apGeneric)
{
    const NiPoint3* pDropLoc = nullptr;
    if (apLocation) {
        TESObjectREFR* pRef = PackageLocation_GetLocReference(apLocation);
        if (!pRef)
            pRef = apGeneric;
        if (pRef) {
            TESBoundObject* pBase = pRef->data.pObjectReference;
            if (pBase == pXMarker || pBase->IsHeadingMarker())
                pDropLoc = &pRef->data.Location;
        }
    }
    return pDropLoc;
}

static __forceinline bool IsBitSet(unsigned int auiFlags, int aiBit)
{
    return (auiFlags >> aiBit) & 1;
}

static __forceinline bool IsListEmpty(const BSSimpleList<ObjectstoAcquire*>* apList)
{
    return !apList->m_pkNext && !apList->m_item;
}

static __forceinline bool IsInteriorCell(TESObjectCELL* apCell)
{
    return (reinterpret_cast<const unsigned char*>(apCell)[0x40] & 1) != 0;
}

// src: PC_PDB_2019 0x140e81f30 AIProcess::ProcessEscortOneHour_MiddleHigh
bool AIProcess_ProcessEscortOneHour_MiddleHigh(AIProcess* apProcess, Actor* apActor)
{
    TESPackage* pPack = AIProcess_GetPackageThatIsRunning_2(apProcess);
    if (!pPack)
        return false;
    unsigned int id = 0;
    TESBoundObject* pObject = Actor_GetObjectBeingEscorted(apActor, &id);
    NiPointer<TESObjectREFR> sptarget;
    RefHandles::GetSmartPointer(apProcess->hTarget, sptarget);
    NiPointer<TESObjectREFR> spgenericloc;
    RefHandles::GetSmartPointer(apProcess->hGenericLocation, spgenericloc);
    if (!pObject) {
        if (!sptarget || !IsEscortTarget(apActor, sptarget)) {
            AIProcess_SetTargetForPackage(apProcess, apActor);
            RefHandles::GetSmartPointer(apProcess->hTarget, sptarget);
            if (!sptarget || !IsEscortTarget(apActor, sptarget)) {
                AIProcess_AddToProcedureIndexRunning(apProcess, apActor, 1);
                Actor_IsPathingComplete(apActor);
                return false;
            }
        }
        if (apProcess->pAcquireObject) {
            NiPointer<TESObjectREFR> spref;
            RefHandles::GetSmartPointer(apProcess->pAcquireObject->hObject, spref);
            if (spref == apActor && TESObjectREFR_GetInventoryObjectCount(apActor, apProcess->pAcquireObject->pObject))
                pObject = apProcess->pAcquireObject->pObject;
        }
    }

    Actor* pTargetActor = nullptr;
    if (sptarget)
        pTargetActor = AsActor(sptarget);
    if (pTargetActor && sptarget != apActor) {
        TESPackage* prun = pTargetActor->pCurrentProcess->CurrentPackage.pPackage;
        if (pTargetActor != pPlayer_2 && (!prun || (prun->PackData_cPackType != 1 && !TESPackage_GetIsCreated(prun)))) {
            AIProcess_SetProcedureIndexRunning(apProcess, 0);
            return false;
        }
    }

    NiPoint3 kDelta = apActor->data.Location;
    if (pTargetActor) {
        __declspec(align(16)) NiPoint3A kDiff;
        kDiff = apActor->data.Location - pTargetActor->data.Location;
        kDelta.y = kDiff.y;
        kDelta.x = kDiff.x;
        kDelta.z = kDiff.z;
    }
    float fRadius = 0.0f;
    if (pTargetActor) {
        int iRadius = PackageTarget_GetTargValue(pPack->pPackTarg);
        if (iRadius <= 0)
            iRadius = 200;
        if (sptarget == pPlayer_2)
            fRadius = static_cast<float>(iRadius);
        else if (IsInteriorCell(apActor->pParentCell))
            fRadius = fAIEscortWaitDistanceInterior_uValue_str;
        else
            fRadius = static_cast<float>(iRadius) * fAIEscortWaitDistanceExterior_uValue_str;
    }

    if (pPack->pPackLoc && (*reinterpret_cast<const PackageVirtuals* const*>(pPack))->IsActorAtLocation(pPack, apActor, false, -1.0f, false)) {
        if (!pTargetActor) {
            PackageLocation* ppackloc = pPack->pPackLoc;
            PackageTarget* pTarget = pPack->pPackTarg;
            if (pObject) {
                NiPointer<TESObjectREFR> spgeneric;
                RefHandles::GetSmartPointer(apProcess->hGenericLocation, spgeneric);
                TESObjectREFR* pDest = PackageLocation_GetLocReference(pPack->pPackLoc);
                if (!pDest)
                    pDest = spgeneric;
                if (pDest && TESObjectREFR_HasContainer(pDest)) {
                    Actor_PutItemInReference(apActor, pObject, pDest, TESPackage_GetInitialTargetCount(pPack), id);
                } else {
                    const NiPoint3* pDropLoc = GetDropLocation(ppackloc, spgeneric);
                    int iCount = 1;
                    if (!pTarget->GetTargReference().iBits)
                        iCount = TESPackage_GetInitialTargetCount(pPack);
                    BGSObjectInstance kInstance(pObject, nullptr);
                    ObjectRefHandle hDropped;
                    (*reinterpret_cast<const ActorVirtuals* const*>(apActor))->AddObjectToContainer(apActor, &hDropped, kInstance, nullptr, iCount, pDropLoc, nullptr);
                }
                if (PackageTarget_GetTargObjectType(pTarget) == POTYPE_WEAP || (PackageTarget_GetTargObjectType(pTarget) >= 0x10 && PackageTarget_GetTargObjectType(pTarget) <= 0x14)) {
                    while (!IsListEmpty(&apProcess->ObjectList)) {
                        apProcess->pAcquireObject = apProcess->ObjectList.m_item;
                        BSSimpleList_ObjectstoAcquire_Remove(&apProcess->ObjectList, apProcess->pAcquireObject, nullptr, nullptr);
                        ObjectRefHandle hObject = apProcess->pAcquireObject->hObject;
                        AIProcess_SetTarget(apProcess, apActor, &hObject);
                        TESBoundObject* pItem = TESObjectREFR_GetInventoryObjectCount(apActor, apProcess->pAcquireObject->pObject) ? apProcess->pAcquireObject->pObject : nullptr;
                        if (apProcess->pAcquireObject)
                            ReleaseOwner(reinterpret_cast<Owner*>(apProcess->pAcquireObject), 1);
                        apProcess->pAcquireObject = nullptr;
                        if (pDest && TESObjectREFR_HasContainer(pDest)) {
                            Actor_PutItemInReference(apActor, pItem, pDest, TESPackage_GetInitialTargetCount(pPack), id);
                        } else {
                            const NiPoint3* pDropLoc = GetDropLocation(ppackloc, spgenericloc);
                            int iCount = 1;
                            if (!pTarget->GetTargReference().iBits)
                                iCount = TESPackage_GetInitialTargetCount(pPack);
                            BGSObjectInstance kInstance(pItem, nullptr);
                            ObjectRefHandle hDropped;
                            (*reinterpret_cast<const ActorVirtuals* const*>(apActor))->AddObjectToContainer(apActor, &hDropped, kInstance, nullptr, iCount, pDropLoc, nullptr);
                        }
                    }
                    ActorPackage* pactorPack = apProcess->CurrentPackage.pPackage ? &apProcess->CurrentPackage : nullptr;
                    TESObjectREFR_InitDefaultWorn(apActor, !(pactorPack && IsBitSet(pactorPack->iModifiedPackageFlag, 21)), true);
                }
                AIProcess_SetCurrentActionComplete(apProcess, true);
            }
            AIProcess_AddToProcedureIndexRunning(apProcess, apActor, 1);
            Actor_IsPathingComplete(apActor);
        } else {
            NiPoint3 kSpeedA;
            NiPoint3 kSpeedB;
            float fSpeedA = kSpeedA.Length();
            if (sqrtf(kDelta.x * kDelta.x + kDelta.y * kDelta.y + kDelta.z * kDelta.z) <= fRadius && !(fSpeedA > kSpeedB.Length())) {
                AIProcess_AddToProcedureIndexRunning(apProcess, apActor, 1);
                if (AIProcess_GetPackageThatIsRunning_2(pTargetActor->pCurrentProcess)) {
                    AIProcess_AddToProcedureIndexRunning(pTargetActor->pCurrentProcess, apActor, 1);
                    if (TESPackage_GetIsCreated(AIProcess_GetPackageThatIsRunning_2(pTargetActor->pCurrentProcess))) {
                        AIProcess_ClearCurrentPackage(pTargetActor->pCurrentProcess, *apActor);
                        AIProcess_SetCurrentActionComplete(apProcess, true);
                        AIProcess_CheckforNewPackage(apProcess, apActor, false);
                        return false;
                    }
                }
            }
            Actor_IsPathingComplete(apActor);
        }
    }
    return false;
}
