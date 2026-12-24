// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e424b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AIProcess_FinishLoadGame {
// AIProcess::FinishLoadGame (0x140e424b0): finishes loading an actor's AI process: restores the middle-high data,
// sit/sleep furniture setup, deferred kill timer, cached pathing location and the furniture marker the actor uses.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

struct MemoryContextScope
{
    MemoryContextScope(uint32_t c) : uiPrevious(etMemContextS_2) { etMemContextS_2 = c; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};

class BGSLoadFormBuffer;
class TESRace;
class ProcessLists;
class Actor;
class TESObjectREFR;
class HandleManager;

template <class T, class U>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& r) : iBits(r.iBits) {}
    bool operator==(const BSPointerHandle& r) const { return iBits == r.iBits; }
    bool operator!=(const BSPointerHandle& r) const { return iBits != r.iBits; }
    uint32_t iBits;
};
template <int A, int B> class BSUntypedPointerHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;

template <class T>
class NiPointer
{
public:
    ~NiPointer() { T* p = m_pObject; if (p) static_cast<BSHandleRefObject*>(p)->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

struct RefHolder { TESObjectREFR* pObject; };

class TESFormBase
{
public:
    virtual ~TESFormBase();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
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
    virtual TESRace* GetVisualsRace() const;
    unsigned char pad_0008[0x18];
};

class TESBoundObject
{
public:
    unsigned char pad_0000[0x17c];
    uint32_t uiFlags17c;
    unsigned char pad_0180[0x18];
    uint32_t uiMarkerCount;
    bool IsMarkerBlocked() const { return ((uiFlags17c >> 26) & 1) != 0; }
};

class TESObjectREFR : public TESFormBase, public BSHandleRefObject
{
public:
    unsigned char pad_0030[0xe0 - 0x30];
    TESBoundObject* pObjectReference;   // e0
    unsigned char pad_00e8[0x110 - 0xe8];
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    unsigned char pad_0008[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    virtual void vs01();
    virtual void vs02();
    virtual void vs03();
    virtual void vs04();
    virtual void vs05();
    virtual void vs06();
    virtual void vs07();
    virtual void vs08();
    virtual void vs09();
    virtual void vs10();
    virtual void vs11();
    virtual void vs12();
    virtual void vs13();
    virtual void vs14();
    virtual void vs15();
    virtual void vs16();
    virtual void vs17();
    virtual void vs18();
    virtual void vs19();
    virtual void vs20();
    virtual void vs21();
    virtual void vs22();
    virtual void vs23();
    virtual void vs24();
    virtual void vs25();
    virtual void vs26();
    virtual void vs27();
    virtual void vs28();
    virtual void vs29();
    virtual void vs30();
    virtual void vs31();
    virtual void vs32();
    virtual void vs33();
    virtual void vs34();
    virtual void vs35();
    virtual int GetSitSleepState() const;
    uint32_t uiFlags1;          // 08
    uint32_t uiReanimating : 1; // 0c
    uint32_t nWeaponState : 3;
};

enum WEAPON_STATE { kSheathed = 0, kWantToDraw = 1, kDrawing = 2, kDrawn = 3 };
enum SEX { kMale = 0, kFemale = 1 };
enum SIT_SLEEP_STATE { kNormal = 0 };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    ObjectRefHandle GetInteractionHandle() const;
    ActorHandle GetActorHandle();
    SEX GetAnimationSex() const;
    WEAPON_STATE GetWeaponState() const { return (WEAPON_STATE)nWeaponState; }
};

class ProcessLists
{
public:
    void AddActorToInitPackageLocationsQueue(ActorHandle ahActor);
};

class ActorPackage
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    unsigned char pad[0x30];
};

class ActiveEffectList
{
public:
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BGSLoadFormData
{
public:
    Actor* GetActor();
};

class BGSLoadFormBuffer
{
public:
    unsigned char pad_0000[0x28];
    BGSLoadFormData FormData;           // 28
    unsigned char pad_0029[0x48 - 0x29];
    unsigned short usFlags;             // 48
    bool IsFlag4() const { return ((usFlags >> 4) & 1) != 0; }
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    unsigned char pad[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray() {}
    __forceinline ~BSScrapArray()
    {
        if (data) {
            uint32_t n = size;
            T* p = static_cast<T*>(data);
            for (uint32_t i = 0; i < n; ++i)
                p[i].~T();
            Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

namespace InteractionUtils
{
    struct MarkerEntry { unsigned char pad[0x18]; void* pValue; };
    struct MarkerData
    {
        uint32_t uiIndex;
        BSScrapArray<MarkerEntry> EntryA;
    };
    bool GetAllAvailableEntryPoints(TESObjectREFR& arRef, const TESRace& arRace, SEX aeSex, bool abPlayer, bool abBlocked, TESObjectREFR& arFurniture, BSScrapArray<MarkerData>& arMarkers);
}

struct MiddleHighProcessData
{
    unsigned char pad_0000[0x60];
    ActorPackage RunOncePackage;        // 60
    unsigned char pad_0090[0x238 - 0x90];
    ActiveEffectList ActiveEffects;     // 238
    unsigned char pad_0239[0x3a4 - 0x239];
    ObjectRefHandle hCurrentFurniture;  // 3a4
    unsigned char pad_03a8[0x470 - 0x3a8];
    void* pFurnitureMarker;             // 470
    uint32_t uiSitSleepFlags;           // 478
    unsigned char pad_047c[0x4b8 - 0x47c];
    bool bQueuedInstantInteraction;     // 4b8
};

struct HighProcessData
{
    unsigned char pad_0000[0x178];
    uint32_t hHandle178;                // 178
    unsigned char pad_017c[0x220 - 0x17c];
    int iState220;                      // 220
    unsigned char pad_0224[0x4ac - 0x224];
    float fValue4ac;                    // 4ac
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float fActivateDoorFailedTimer_uValue_str;
extern Actor* TESObjectREFR_pPlayerRefr;

__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr);
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr);

__forceinline void GetSmartPointer(const ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr)
{
    aspPtr.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahHandle, aspPtr);
}
__forceinline void GetSmartPointer(ObjectRefHandle& ahHandle, NiPointer<TESObjectREFR>& aspPtr)
{
    aspPtr.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahHandle, aspPtr);
}

struct WeaponDrawnFunctor
{
    WeaponDrawnFunctor(Actor*& arActor, bool& arDrawn) : rpActor(arActor), rbDrawn(arDrawn) {}
    Actor*& rpActor;
    bool& rbDrawn;
};

class AIProcess
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void ForEachEquippedWeapon(WeaponDrawnFunctor& arFunctor);
    void SetupCharacterControllerForSitSleep(Actor& arActor, TESObjectREFR* apFurniture, unsigned int auiFlags);
    void SetupAnimationForSitSleep(Actor& arActor, TESObjectREFR* apFurniture);
    bool PerformInstantInteractionAnimationIfQueued(Actor& arActor, bool abForce);
    bool IsDeferredKill();
    bool GetCachedPathingLocation(const Actor& arActor, BSPathingLocation& arLocation);
    ObjectRefHandle GetCurrentFurniture();
    ObjectRefHandle GetOccupiedFurniture();
    unsigned int GetFurnitureIndex() const;
    void ClearFurniture(Actor& arActor, SIT_SLEEP_STATE aeState);
private:
    void StartDeferredKillTimer();
public:

    void* pMiddleLow;                       // 00
    MiddleHighProcessData* pMiddleHigh;     // 08
    HighProcessData* pHigh;                 // 10
    ActorPackage CurrentPackage;            // 18
    unsigned char pad_0048[0xe6 - 0x48];
    bool InitializingPosition;              // e6
};

// src: PC_PDB_2019 0x140e424b0
void AIProcess::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CurrentPackage.FinishLoadGame(apLoadGameBuffer);
    if (pMiddleHigh) {
        MemoryContextScope kScope(0x6e);
        pMiddleHigh->RunOncePackage.FinishLoadGame(apLoadGameBuffer);
        pMiddleHigh->ActiveEffects.FinishLoad(apLoadGameBuffer);
        Actor* pactor = apLoadGameBuffer->FormData.GetActor();
        if (pactor) {
            bool bweaponDrawn = pactor->GetWeaponState() >= kDrawn;
            WeaponDrawnFunctor kFunctor(pactor, bweaponDrawn);
            ForEachEquippedWeapon(kFunctor);
            int iSitState = pactor->GetSitSleepState();
            if ((unsigned int)(iSitState - 1) <= 3 || (unsigned int)(iSitState - 5) <= 3) {
                NiPointer<TESObjectREFR> spInteraction;
                GetSmartPointer(pactor->GetInteractionHandle(), spInteraction);
                SetupCharacterControllerForSitSleep(*pactor, spInteraction, pMiddleHigh->uiSitSleepFlags);
                SetupAnimationForSitSleep(*pactor, spInteraction);
            }
            if (pMiddleHigh->bQueuedInstantInteraction)
                PerformInstantInteractionAnimationIfQueued(*pactor, false);
            if (pHigh && (pactor->uiFlags1 & 0x1e0000) != 0xa0000 && pHigh->iState220 == 2)
                pHigh->iState220 = 1;
            if (InitializingPosition) {
                ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_15;
                pLists->AddActorToInitPackageLocationsQueue(pactor->GetActorHandle());
            }
        }
        if (pHigh && pHigh->hHandle178 != BSUntypedPointerHandle_21_5_hNull)
            pHigh->fValue4ac = fActivateDoorFailedTimer_uValue_str;
        if (IsDeferredKill())
            StartDeferredKillTimer();
        if (pHigh && !apLoadGameBuffer->IsFlag4() && pactor) {
            BSPathingLocation tempPathingLocation;
            GetCachedPathingLocation(*pactor, tempPathingLocation);
        }
        if (pactor && GetCurrentFurniture().iBits != BSUntypedPointerHandle_21_5_hNull && GetCurrentFurniture() != GetOccupiedFurniture()) {
            TESRace* prace = pactor->GetVisualsRace();
            NiPointer<TESObjectREFR> spfurniture;
            GetSmartPointer(pMiddleHigh->hCurrentFurniture, spfurniture);
            TESBoundObject* pBase = spfurniture->pObjectReference;
            bool bfoundMarker = false;
            if (pBase)
                bfoundMarker = pBase->IsMarkerBlocked();
            if (prace && pBase && !bfoundMarker) {
                uint32_t uiMarkerCount = pBase->uiMarkerCount;
                BSScrapArray<InteractionUtils::MarkerData> markersA;
                markersA.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&markersA), uiMarkerCount, sizeof(InteractionUtils::MarkerData));
                bool bPlayer = pactor == TESObjectREFR_pPlayerRefr;
                InteractionUtils::GetAllAvailableEntryPoints(*pactor, *prace, pactor->GetAnimationSex(), bPlayer, bfoundMarker, *spfurniture, markersA);
                unsigned int uiIndex = GetFurnitureIndex();
                uint32_t uiFound = 0xFFFFFFFF;
                uint32_t uiSize = markersA.size;
                InteractionUtils::MarkerData* pMarkers = static_cast<InteractionUtils::MarkerData*>(markersA.data);
                for (uint32_t i = 0; i < uiSize; ++i) {
                    if (uiFound != 0xFFFFFFFF)
                        break;
                    if (pMarkers[i].uiIndex == uiIndex)
                        uiFound = i;
                }
                if (uiFound != 0xFFFFFFFF && pMarkers[uiFound].EntryA.size > 0) {
                    pMiddleHigh->pFurnitureMarker = pMarkers[uiFound].EntryA[0].pValue;
                    bfoundMarker = true;
                }
            }
            if (pactor && !bfoundMarker)
                ClearFurniture(*pactor, kNormal);
        }
    }
}
}   // namespace ns_AIProcess_FinishLoadGame
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140e465d0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AIProcess_UpdateDetection_Actor {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSLocation;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned iBits;
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : iBits(other.iBits) {}
};
template <class T, class Storage = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Storage {};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  void *GetSceneObject() const {
    struct Methods {
      void *earlier[140];
      void *(*Get3D)(const TESObjectREFR *);
    };
    return (*reinterpret_cast<const Methods *const *>(this))->Get3D(this);
  }
  BGSLocation *GetCurrentLocation() const;
  bool IsAttractionEnabled() const { return (sInGameFormFlags >> 5) & 1; }
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer &operator=(T *obj) {
    T *old = pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      pObject = obj;
      if (old)
        old->DecRef();
    }
    return *this;
  }
  NiPointer() : pObject(0) {}
  void reset() {
    if (pObject) {
      NiPointer<T> previous;
      previous.pObject = pObject;
      pObject = 0;
    }
  }
  ~NiPointer() {
    if (pObject)
      pObject->DecRef();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.pObject != 0;
}

class BGSKeyword;
class BGSAttractionRule {
public:
  char form[0x20];
  struct {
    unsigned flags;
    float minDelay, maxDelay;
  } Data;
};
class AITimeStamp {
public:
  float fTimeStamp;
};
class BGSAttractionObject {
public:
  unsigned hOwner, hAttractionObject;
  BGSLocation *pLocation;
  unsigned uiValue;
  BGSAttractionObject(TESObjectREFR *, TESObjectREFR *, BGSLocation *,
                      unsigned);
};
class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  void LockForWrite();
  void UnlockWrite();
  unsigned writer, lock;
};
struct HighProcessData {
  char highState[0x2e8];
  struct KnowledgeList : BSTArrayHeapAllocator, BSTArrayBase {
  } KnowledgeArray;
  BSReadWriteLock KnowledgeLock;
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  void UpdateDetection(Actor *apOwner);
  void UpdateDetection(Actor *apOwner, Actor *apTarget);
};
class ProcessLists {
public:
  char managerState[0x30];
  bool bRunDetection;
  char processFlags[15];
  struct HighActors : BSTArrayHeapAllocator, BSTArrayBase {
  } HighActorHandleArray;
};
struct AttractionObjectEntry {
  ObjectHandle handle;
  const BGSKeyword *keyword;
};
class AttractionObjects : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  AttractionObjects() {
    InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), 32,
                   sizeof(AttractionObjectEntry));
  }
  ~AttractionObjects() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  AttractionObjectEntry &operator[](unsigned index) {
    return static_cast<AttractionObjectEntry *>(data)[index];
  }
};
class BGSLoadedReferenceCollection {
public:
  char collections[0x118];
  struct AttractionMap {
    void *table;
  };
  struct LockedCollection {
    BSReadWriteLock lock;
    void *collectionData;
    AttractionMap entries;
  } attractionObjects;
};
struct AttractionVisitor {
  Actor *&owner;
  AttractionObjects &objects;
  void Visit(BGSLoadedReferenceCollection::LockedCollection &collection);
};
struct ReferenceHandleVisitor {
  AttractionVisitor &visitor;
};
struct RemoveInvalidKnowledge {
  RemoveInvalidKnowledge() {}
};
struct NoOpPreviousValueFunctor {};
class BGSStoryEventManager;
struct AttractionDelayMap {
  char kernel[0x20];
  void *table;
};
extern ProcessLists *BSTSingletonSDMBase_pinstanceS_15;
extern Actor *TESObjectREFR_pPlayerRefr, *pPlayer_2;
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern unsigned BGSAttractionObject_uiIndex;
extern float AITimer_fTimer;
extern AttractionDelayMap AttractionKeywordDelayMap_at_8;
extern void BSTScatterTableBase_ForEachImpl_lambda_6e130bc2(const BGSLoadedReferenceCollection::AttractionMap *,
                          const ReferenceHandleVisitor &);
extern void BSTArray_ConditionalRemove_lambda_359b4acd_bool(HighProcessData::KnowledgeList *,
                          const RemoveInvalidKnowledge &, bool);
extern unsigned BSRandom_UnsignedInt_u_int(unsigned);
extern float BSRandom_Float(float, float);
extern BGSStoryEventManager &BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern unsigned BGSStoryEventManager_AddEvent(BGSStoryEventManager *, unsigned, const void *);
extern BGSAttractionRule *BGSKeyword_GetAttractionRuleForKeyword(const BGSKeyword *);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_AIProcess_High(AttractionDelayMap *, void *, unsigned,
                          const BGSKeyword *const &, const AITimeStamp &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash_AIProcess_High(AttractionDelayMap *);

__forceinline void AttractionVisitor::Visit(
    BGSLoadedReferenceCollection::LockedCollection &collection) {
  BSReadWriteLock *lock = &collection.lock;
  lock->LockForRead();
  ReferenceHandleVisitor handles = {*this};
  BSTScatterTableBase_ForEachImpl_lambda_6e130bc2(&collection.entries, handles);
  if (lock)
    lock->UnlockRead();
}
// src: PC_PDB_2019 0x140e465d0
void AIProcess::UpdateDetection(Actor *apOwner) {
  if (!pHigh)
    return;
  if (BSTSingletonSDMBase_pinstanceS_15->bRunDetection && apOwner != TESObjectREFR_pPlayerRefr) {
    for (unsigned index = 0; index < BSTSingletonSDMBase_pinstanceS_15->HighActorHandleArray.size;
         ++index) {
      NiPointer<Actor> sptarget;
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
          static_cast<const BSPointerHandle<Actor> *>(
              BSTSingletonSDMBase_pinstanceS_15->HighActorHandleArray.data)[index],
          sptarget);
      if (sptarget.pObject && sptarget.pObject != apOwner &&
          sptarget.pObject->GetSceneObject())
        UpdateDetection(apOwner, sptarget.pObject);
    }
    UpdateDetection(apOwner, pPlayer_2);
    if (apOwner->IsAttractionEnabled()) {
      AttractionObjects attractObjects;
      AttractionVisitor visitor = {apOwner, attractObjects};
      visitor.Visit(pLoadedReferenceCollection->attractionObjects);
      if (attractObjects.size) {
        AttractionObjectEntry &entry =
            attractObjects[BSRandom_UnsignedInt_u_int(attractObjects.size)];
        NiPointer<TESObjectREFR> spref;
        BSPointerHandleManagerInterface<
            TESObjectREFR, HandleManager>::GetSmartPointer(entry.handle, spref);
        if (spref.pObject) {
          BGSAttractionObject attractionevent(
              apOwner, spref.pObject, spref.pObject->GetCurrentLocation(), 0);
          BGSStoryEventManager_AddEvent(&BSTSingletonImplicit_BGSStoryEventManager_QInstance(), BGSAttractionObject_uiIndex, &attractionevent);
          if (entry.keyword) {
            BGSAttractionRule *rule = BGSKeyword_GetAttractionRuleForKeyword(entry.keyword);
            if (rule) {
              AITimeStamp when = {
                  BSRandom_Float(rule->Data.minDelay, rule->Data.maxDelay) +
                  AITimer_fTimer};
              unsigned hash;
              BSCRC32_GenerateCRC_u_int_u_int64_u_int(
                  hash, reinterpret_cast<unsigned __int64>(entry.keyword), 0);
              const unsigned hashValue = hash;
              NoOpPreviousValueFunctor previous;
              while (!BSTScatterTableKernel_SetAt_AIProcess_High(&AttractionKeywordDelayMap_at_8, AttractionKeywordDelayMap_at_8.table,
                                    hashValue, entry.keyword, when, previous))
                BSTScatterTableBase_Rehash_AIProcess_High(&AttractionKeywordDelayMap_at_8);
            }
          }
        }
      }
    }
  }
  BSReadWriteLock *lock = &pHigh->KnowledgeLock;
  lock->LockForWrite();
  BSTArray_ConditionalRemove_lambda_359b4acd_bool(&pHigh->KnowledgeArray, RemoveInvalidKnowledge(), false);
  if (lock)
    lock->UnlockWrite();
}
}   // namespace ns_AIProcess_UpdateDetection_Actor
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
