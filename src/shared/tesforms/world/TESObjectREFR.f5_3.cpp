// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include <intrin.h>
#include <float.h>
#include <math.h>

// @f4 0x1403ed0f0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("V1")
#pragma push_macro("V10")
namespace ns_TESObjectREFR_InitItemImpl {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

#define V1(n) virtual void vf##n();
#define V10(n) V1(n##0) V1(n##1) V1(n##2) V1(n##3) V1(n##4) V1(n##5) V1(n##6) V1(n##7) V1(n##8) V1(n##9)

class Actor;
class TESFile;
class TESRace;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class TESActorBase;
class BGSLocation;
class BGSLocationRefType;
class MapMarkerData;
struct REFR_LOCK;
struct INSTANCE_FILTER;

void *AllocateDefaultAlignedBytes(size_t size);

static __forceinline bool IsValid(const NiPoint3 &arPoint) {
    return _finite(arPoint.x) && _finite(arPoint.y) && _finite(arPoint.z) && !_isnan(arPoint.x) && !_isnan(arPoint.y) &&
           !_isnan(arPoint.z);
}

template <int I, int J> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
    unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class TESForm {
public:
    V10(0) V10(1)
    V1(20) V1(21)
    virtual void InitItemImpl();
    V1(23) V1(24) V1(25) V1(26) V1(27) V1(28) V1(29)
    V10(3)
    virtual void SetDelete(bool abDelete);
    V1(41) V1(42) V1(43) V1(44) V1(45) V1(46) V1(47) V1(48) V1(49)
    V10(5) V10(6) V10(7)
    virtual bool GetIgnoresDestructible();
    V1(81) V1(82) V1(83) V1(84) V1(85) V1(86) V1(87) V1(88) V1(89)
    V10(9) V10(10) V10(11) V10(12) V10(13)
    V1(140) V1(141) V1(142) V1(143) V1(144)
    virtual TESRace *GetVisualsRace();
    V1(146) V1(147) V1(148) V1(149)
    V10(15) V10(16) V10(17) V10(18)
    virtual TESObjectCELL *GetSaveParentCell();
    V1(191) V1(192) V1(193) V1(194) V1(195) V1(196) V1(197) V1(198) V1(199)
    V10(20) V10(21) V10(22) V10(23) V10(24) V10(25)
    virtual void InitEditorLocation();
    virtual void SetLifeState(int aState);

    TESFile *GetFile(int aiIndex);
    void SetDisabled(bool abDisabled);
    void SetDestructible(bool abVal);
    static TESForm *GetFormByNumericID(unsigned aiSearchID);
    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
    bool IsFlag9() const { return (iFormFlags >> 9) & 1; }
    bool IsFlag23() const { return (iFormFlags >> 23) & 1; }
    bool IsDisabled() const { return (iFormFlags >> 11) & 1; }

    void *pad08;
    unsigned iFormFlags;
    unsigned iFormID;
    char pad18[2];
    unsigned char cFormType;
    char pad1b[5];
};

extern bool TESFile_GetMaster(const TESFile *self);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern void Actor_CalculateMount(Actor *self);
extern void Actor_SetNotShowOnStealthMeter(Actor *self, bool abShow);
extern bool TESObjectREFR_GetEnableStateInverse(TESObjectREFR *self);

class TESFile {
public:
    unsigned char GetCompileIndex();
};

class TESObjectDOOR : public TESForm {
public:
    char pad20[0x110];
    unsigned char flags;
};

class TESFullName {
public:
    V1(0) V1(1) V1(2) V1(3) V1(4) V1(5) V1(6) V1(7)
    virtual char *GetFullName();
};

class BGSLocation : public TESForm, public TESFullName {
public:
    static unsigned GetPluginLocData(ObjectRefHandle ahRef);
    void AddSpecialRef(TESObjectREFR *apRef);
};

class TESActorBaseData {
public:
    virtual ~TESActorBaseData();
    bool GetUsesLeveledTemplate(unsigned aCheckFlags) const;
    void CalcTemplateForRef(TESObjectREFR *apRef, bool abSkipInit);
    bool GetFlag6() const { return (actorBaseFlags >> 6) & 1; }
    unsigned actorBaseFlags;
};

class TESBoundAnimObject : public TESForm {
public:
    char pad20[0x48];
};

class TESActorBase : public TESBoundAnimObject, public TESActorBaseData {
};

class TESNPC : public TESActorBase {
public:
    float GetHeight(const TESObjectREFR *apRef, TESRace *apOverrideRace);
};

class BGSDestructibleObjectForm {
public:
    static bool IsDestructible(TESForm *apForm);
};

class BGSLargeRefData {
public:
    static bool IsLargeRef(TESObjectREFR *apRef);
    void RemoveOverlapDataForRef(unsigned auiRefID);
    void AddOverlapDataForRef(TESObjectREFR *apRef);
};

class TESWorldSpace : public TESForm {
public:
    void AddMultiBoundRef(TESObjectREFR *apRef);
    char pad20[0x238];
    BGSLargeRefData largeRefData;
};

class TESObjectCELL : public TESForm {
public:
    bool GetHasLockList() const;
    bool IsInterior() const { return (cellFlags & 1) != 0; }
    char pad20[0x20];
    unsigned short cellFlags;
    char pad42[0x86];
    TESWorldSpace *pWorldSpace;
};

class MultiBoundMarkerData {
public:
    MultiBoundMarkerData();
    static void *operator new(size_t bytes) { return AllocateDefaultAlignedBytes(bytes); }
    NiPoint3 halfExtents;
};

class MapMarkerData {
public:
    void SetLocationName(char *apName);
    char pad00[0x10];
    unsigned char flags;
};

struct REFR_LOCK {
    void SetLocked(bool abLocked);
};

class ExtraDataList {
public:
    void InitItem(TESForm *apOwner);
    void SetMultiBoundData(MultiBoundMarkerData *apData);
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BGSInventoryListEvent;

struct __declspec(align(16)) OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESForm *pObjectReference;
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    virtual void InitItemImpl();

    ObjectRefHandle GetSpawnContainer() const;
    ObjectRefHandle GetEnableStateParent() const;
    ObjectRefHandle GetHandle();
    void AddReferenceItem(TESObjectREFR *apObject, int aiNumber);
    void MarkAsPickedUp();
    MultiBoundMarkerData *GetMultiBoundData();
    float GetScale() const;
    void SetScale(float afNewscale);
    REFR_LOCK *GetLock() const;
    void RemoveLock();
    bool HasLeveledCreatureCalced() const;
    bool HasLocationRefType(BGSLocationRefType *apType) const;
    void UpdateEnableStateChildrenFlagsRecursive();
    MapMarkerData *GetMapMarkerData();
    BGSLocation *GetCurrentLocation() const;
    TESWorldSpace *GetWorldspace();
    void UpdateCachedAttractFormFlag();
    void InitScripts();

    TESObjectCELL *GetParentCell() { return pParentCell ? pParentCell : GetSaveParentCell(); }
    bool GetStartsDead() const;

    char pad60[0x58];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    char padF0[0x10];
    ExtraDataList *spExtraList;
    unsigned short usRefScale;
};

class Actor : public TESObjectREFR {
public:
    bool HasEditorLocation();
    ActorHandle GetActorHandle();
    void CalculateGuard();
    TESNPC *GetNPC() const;
    TESActorBase *GetActorBase() const;
};

inline bool TESObjectREFR::GetStartsDead() const {
    const Actor *pActor = cFormType == 0x41 ? static_cast<const Actor *>(this) : 0;
    if (pActor && iFormID != 7)
        return IsFlag9();
    if (IsFlag23())
        return true;
    return false;
}

enum PROCESS_TYPE {};

class ProcessLists {
public:
    void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
};

class BGSSaveLoadGame {
public:
    bool IsFormUnloaded(unsigned aiFormID) const;
};

class VATS {
public:
    void InitVATSActor(Actor *apActor);
};

namespace BGSMod {
namespace Template {
class Items {
public:
    static bool CreateInstanceDataForReference(TESObjectREFR *apRef, const INSTANCE_FILTER *apInstanceFilter, bool abUseDefault);
};
}
}

namespace GamePlayFormulas {
float GetActorRunSpeed(ActorValueOwner *apActor, float afEquippedWeight, bool abSneaking, bool abSprinting);
}

namespace Workshop {
void InitWorkshopItem(TESObjectREFR &arRefr);
}

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &aRhs) : m_pObject(aRhs.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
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
    T *operator->() const { return m_pObject; }
    T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefrHandleInterface;

static __forceinline NiPointer<TESObjectREFR> LookupRefr(const ObjectRefHandle &ahHandle) {
    NiPointer<TESObjectREFR> spRefr;
    RefrHandleInterface::GetSmartPointer(ahHandle, spRefr);
    return spRefr;
}

extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern NiPoint3 NiPoint3_ZERO_2;
extern TESForm *pBoundMarker_2;
extern TESForm *pRoomMarker_2;
extern TESForm *pMapMarker_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_15;
extern BGSSaveLoadGame *pSaveLoadGame_2;
extern Actor *pPlayer_2;
extern VATS *BSTSingletonSDMBase_pinstanceS_57;
extern float bhkCharacterController_fGravFrictionDampSpeed;
extern float DEG_360_TESObjectREFR;

// src: PC_PDB_2019 0x1403ed0f0
void TESObjectREFR::InitItemImpl() {
    if (IsInitialized())
        return;
    if (data.pObjectReference && data.pObjectReference->IsDeleted())
        SetDelete(true);
    if (!IsValid(data.Location))
        static_cast<NiPoint3 &>(data.Location) = NiPoint3_ZERO_2;
    if (!IsValid(data.Angle))
        static_cast<NiPoint3 &>(data.Angle) = NiPoint3_ZERO_2;
    spExtraList->InitItem(this);
    NiPointer<TESObjectREFR> spspawncontref = LookupRefr(GetSpawnContainer());
    if (spspawncontref) {
        spspawncontref->AddReferenceItem(this, 1);
        MarkAsPickedUp();
    }
    TESForm *pBase = data.pObjectReference;
    if (pBase == pBoundMarker_2 || pBase == pRoomMarker_2) {
        float fScale = (float)usRefScale / 100.0f;
        if (pBase && pBase->cFormType == 0x2d)
            fScale *= static_cast<TESNPC *>(pBase)->GetHeight(this, GetVisualsRace());
        if (fScale != 1.0f) {
            MultiBoundMarkerData *pData = GetMultiBoundData();
            if (!pData) {
                pData = new MultiBoundMarkerData;
                spExtraList->SetMultiBoundData(pData);
            }
            pData->halfExtents = NiPoint3(pData->halfExtents) * GetScale();
            SetScale(1.0f);
        }
        TESObjectCELL *pCell = GetParentCell();
        if (pCell && !pCell->IsInterior()) {
            TESWorldSpace *pWorld = pCell->pWorldSpace;
            if (pWorld)
                pWorld->AddMultiBoundRef(this);
        }
    }
    TESForm *pDoor = data.pObjectReference;
    if (pDoor && pDoor->cFormType == 0x20 && (static_cast<TESObjectDOOR *>(pDoor)->flags & 2) && GetLock())
        RemoveLock();
    BGSMod::Template::Items::CreateInstanceDataForReference(this, 0, true);
    Actor *pActor = cFormType == 0x41 ? static_cast<Actor *>(this) : 0;
    if (pActor) {
        if (!pActor->HasEditorLocation())
            pActor->InitEditorLocation();
        if (pActor != TESObjectREFR_pPlayerRefr && GetStartsDead()) {
            pActor->SetLifeState(2);
            ProcessLists *pLists = BSTSingletonSDMBase_pinstanceS_15;
            pLists->RemoveReference(pActor->GetActorHandle(), static_cast<PROCESS_TYPE>(3));
        }
        pActor->CalculateGuard();
        Actor_CalculateMount(pActor);
        Actor_SetNotShowOnStealthMeter(pActor, pActor->GetNPC() && pActor->GetNPC()->GetFlag6());
        TESActorBase *pActorBase = pActor->GetActorBase();
        if (pActorBase->GetUsesLeveledTemplate(0xffffffff) && !HasLeveledCreatureCalced() &&
            !pSaveLoadGame_2->IsFormUnloaded(iFormID))
            pActorBase->CalcTemplateForRef(this, true);
        Actor *pPlayer = pPlayer_2;
        if (pActor == pPlayer) {
            float fSpeed = GamePlayFormulas::GetActorRunSpeed(pPlayer, 0.0f, false, false);
            if (fSpeed > 0.0f)
                bhkCharacterController_fGravFrictionDampSpeed = fSpeed;
        }
        BSTSingletonSDMBase_pinstanceS_57->InitVATSActor(pActor);
    }
    TESFile *pFile = GetFile(-1);
    if (pFile && !TESFile_GetMaster(pFile)) {
        unsigned uiFormID = iFormID;
        if ((unsigned char)(uiFormID >> 24) != pFile->GetCompileIndex() || HasLocationRefType(0)) {
            TESForm *pForm = TESForm::GetFormByNumericID(BGSLocation::GetPluginLocData(GetHandle()));
            BGSLocation *pLocation = pForm && pForm->cFormType == 0x6b ? static_cast<BGSLocation *>(pForm) : 0;
            if (pLocation)
                pLocation->AddSpecialRef(this);
        }
    }
    bool bWasClear = (BGSSaveLoadGame_iThreadSpecificFlags & 1) == 0;
    BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    NiPointer<TESObjectREFR> spenableParent = LookupRefr(GetEnableStateParent());
    if (spenableParent) {
        bool bInverse = TESObjectREFR_GetEnableStateInverse(this);
        if (bInverse)
            SetDisabled(!spenableParent->IsDisabled());
        else
            SetDisabled(spenableParent->IsDisabled());
    }
    UpdateEnableStateChildrenFlagsRecursive();
    if (!bWasClear)
        BGSSaveLoadGame_iThreadSpecificFlags |= 1;
    else
        BGSSaveLoadGame_iThreadSpecificFlags &= ~1u;
    if (!data.pObjectReference || !data.pObjectReference->GetIgnoresDestructible())
        SetDestructible(BGSDestructibleObjectForm::IsDestructible(data.pObjectReference));
    float fTwoPi = DEG_360_TESObjectREFR;
    float fAngle = fmodf(data.Angle.z, fTwoPi);
    if (fAngle < 0.0f)
        fAngle += fTwoPi;
    data.Angle.z = fAngle;
    TESForm_SetInitialized(this, true);
    if (data.pObjectReference == pMapMarker_2) {
        MapMarkerData *pMarker = GetMapMarkerData();
        if (pMarker && (pMarker->flags & 8)) {
            BGSLocation *pLocation = GetCurrentLocation();
            if (pLocation)
                pMarker->SetLocationName(pLocation->GetFullName());
        }
    }
    if (this == pPlayer_2)
        iFormFlags &= 0xffdfffff;
    if (BGSLargeRefData::IsLargeRef(this) && GetFile(-1) && !TESFile_GetMaster(GetFile(-1))) {
        TESWorldSpace *pWorld = GetWorldspace();
        if (pWorld) {
            pWorld->largeRefData.RemoveOverlapDataForRef(iFormID);
            pWorld->largeRefData.AddOverlapDataForRef(this);
        }
    }
    REFR_LOCK *pLock = GetLock();
    if (pLock) {
        TESObjectCELL *pCell = pParentCell;
        if (pCell && pCell->IsInterior() && pCell->GetHasLockList())
            pLock->SetLocked(true);
    }
    Workshop::InitWorkshopItem(*this);
    UpdateCachedAttractFormFlag();
    InitScripts();
}
}   // namespace ns_TESObjectREFR_InitItemImpl
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("V1")
#pragma pop_macro("V10")
