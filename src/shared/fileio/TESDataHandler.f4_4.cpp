// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>

// @f4 0x1401170b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESDataHandler_ClearData {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class ActorValue;
class BGSAddonNode;
class BGSCameraPathManager;
class BGSCreatedObjectManager;
class BGSStoryManager;
class BSLensFlareRenderData;
class ImageSpaceModifierInstance;
class NavMeshInfoMap;
class NavMeshObstacleManager;
class Sky;
class TaskQueueInterface;
class TESFile;
class TESIdleManager;
class TESObjectList;
class TESRegionDataManager;
class TESRegionList;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData,
                 unsigned int aInitialValue);
}

// The thread's memory context tag.
extern __declspec(thread) unsigned int etMemContextS_2;

// Sets the memory context for a scope and puts the old one back after it.
struct MemoryContextScope {
  unsigned int uiPrevious;
  explicit MemoryContextScope(unsigned int auiContext)
      : uiPrevious(etMemContextS_2) {
    etMemContextS_2 = auiContext;
  }
  ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
};

// The script machine is used through its table alone here: the release in
// the listing calls slot 0 with no null test, which a delete expression
// would add.
struct IVirtualMachine {
  struct VTable {
    void *(*Delete)(IVirtualMachine *, unsigned int);
    void *pad[52];
    void *(*GetObjectBindPolicy)(IVirtualMachine *);
  };
  VTable *pVTable;
  volatile long iRefCount;
};

struct VirtualMachinePointer {
  IVirtualMachine *pMachine;
  VirtualMachinePointer(const VirtualMachinePointer &arOther) : pMachine(0) {
    if (arOther.pMachine) {
      pMachine = arOther.pMachine;
      _InterlockedIncrement(&pMachine->iRefCount);
    }
  }
  ~VirtualMachinePointer() {
    if (_InterlockedDecrement(&pMachine->iRefCount) == 0)
      pMachine->pVTable->Delete(pMachine, 1);
  }
  IVirtualMachine *operator->() const { return pMachine; }
};

struct GameVM {
  char pad[0xb0];
  VirtualMachinePointer spVM;
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void Reset() {
    T *pold = m_pObject;
    if (pold) {
      m_pObject = 0;
      pold->DecRefCount();
    }
  }
};

class ImageSpaceModifierInstance : public NiRefObject {};

class PlayerCharacter : public TESForm, public BSHandleRefObject {
public:
  void RemovePlayerMapMarker();
};

class TES {
public:
  char pad0[0xa0];
  BSSimpleList<NiPointer<ImageSpaceModifierInstance> > listModifiers;
  char pad1[0x28];
  void *pPendingCell;
  void ClearAllCells(bool abBufferedonly, bool abDoNotSetInterior);
  void ClearTransitionCells();
  NavMeshInfoMap *GetNavMeshInfoMap();
  void SetNavMeshInfoMap(NavMeshInfoMap *apNavMeshInfoMap);
};

// The engine's primitive array (base pointer, capacity, used size, count of
// set entries, growth step).
template <class T> class NiTPrimitiveArray {
public:
  virtual ~NiTPrimitiveArray();
  T *m_pBase;
  unsigned short m_usMaxSize;
  unsigned short m_usSize;
  unsigned short m_usESize;
  unsigned short m_usGrowBy;
  unsigned short GetSize() const { return m_usSize; }
  void SetSize(unsigned short usMaxSize);
  void RemoveAll() {
    for (unsigned short i = 0; i < m_usSize; i++)
      m_pBase[i] = T(0);
    m_usSize = 0;
    m_usESize = 0;
  }
};

extern void NiFree_void(void *pvMem); // releases an array block

template <class T>
inline void NiTPrimitiveArray<T>::SetSize(unsigned short usMaxSize) {
  if (usMaxSize == m_usMaxSize)
    return;
  unsigned short i;
  if (usMaxSize < m_usSize) {
    for (i = usMaxSize; i < m_usSize; i++) {
      if (m_pBase[i] != T(0)) {
        m_pBase[i] = T(0);
        m_usESize--;
      }
    }
    m_usSize = usMaxSize;
  }
  T *pSaveBase = m_pBase;
  m_usMaxSize = usMaxSize;
  m_pBase = 0;
  NiFree_void(pSaveBase);
}

template <class T>
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *begin() { return !size ? 0 : static_cast<T *>(data); }
  T *end() { return !size ? 0 : static_cast<T *>(data) + size; }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
  void Add(const T &arValue) {
    unsigned int i;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
      i = AddUninitialized(functor, capacity, sizeof(T));
    }
    if (i != ~0u)
      new (&(*this)[i]) T(arValue);
  }
};

// The scatter table that maps form IDs to forms.
class FormMap {
public:
  struct Entry {
    unsigned int key;
    TESForm *value;
    Entry *next;
  };
  struct iterator {
    Entry *pEntry;
    Entry *pEnd;
    iterator() : pEntry(0), pEnd(0) {}
    bool IsFree() const { return pEntry < pEnd && !pEntry->next; }
    void SkipFree() {
      while (IsFree())
        ++pEntry;
    }
    iterator &operator++() {
      do
        ++pEntry;
      while (IsFree());
      return *this;
    }
    bool operator!=(const iterator &arOther) const {
      return pEntry != arOther.pEntry;
    }
  };
  void *pPolicy;
  unsigned int uiTraits;
  unsigned int uiCapacity;
  unsigned int uiFreeCount;
  unsigned int uiLastFree;
  Entry *pSentinel;
  void *pAllocator;
  Entry *pEntries;

  iterator begin() {
    iterator it;
    if (pEntries) {
      it.pEntry = pEntries;
      it.pEnd = pEntries + uiCapacity;
      it.SkipFree();
    }
    return it;
  }
  iterator end() {
    iterator it;
    it.pEntry = pEntries ? pEntries + uiCapacity : 0;
    return it;
  }
  // Frees the entry under the iterator and leaves the iterator on the next
  // used one. An entry with a successor takes the successor's place.
  // __forceinline: the game expands the removal inside the loop; without it
  // the compiler keeps it as a call.
  __forceinline void erase(iterator &arIt) {
    Entry *pentry = arIt.pEntry;
    if (pentry) {
      Entry *pnext = pentry->next;
      if (pnext) {
        Entry *pfreed;
        if (pnext == pSentinel) {
          unsigned int hash;
          BSCRC32::GenerateCRC(hash, pentry->key, 0);
          Entry *pprev = &pEntries[hash & (uiCapacity - 1)];
          if (pprev != pentry) {
            while (pprev->next != pentry)
              pprev = pprev->next;
            pprev->next = pSentinel;
          }
          pfreed = pentry;
          ++arIt.pEntry;
        } else {
          pentry->key = pnext->key;
          pentry->value = pnext->value;
          pentry->next = pnext->next;
          pfreed = pnext;
          if (pnext < pentry)
            ++arIt.pEntry;
        }
        pfreed->next = 0;
        ++uiFreeCount;
      }
      arIt.SkipFree();
    }
  }
};

// Forms of type 98 keep a "created in game" bit at the top of this word.
class TemporaryFlagForm : public TESForm {
public:
  char pad[0x14c];
  unsigned int uiOtherFlags : 31;
  unsigned int bTemporary : 1;
};

class BGSDefaultObjectManager : public TESForm {
public:
  void ClearAllData();
};

// Managers reached through their ninth virtual function here.
class NavMeshObstacleCoverManager {
public:
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void ClearData();
};
class BGSObjectVisibilityManager {
public:
  virtual void V0();
  virtual void V1();
  virtual void V2();
  virtual void V3();
  virtual void V4();
  virtual void V5();
  virtual void V6();
  virtual void V7();
  virtual void ClearData();
};

class ProjectileManager;
class MultiCellVisibilityData;

struct MainState {
  char pad[0x26];
  bool bKeepCreatedObjects;
  char pad1[2];
  bool bKeepIdleForms;
};

struct DestroyedOnClear {
  virtual ~DestroyedOnClear();
};

struct NamedEntry {
  char pad[0x20];
  void *pCached;
};

struct TESFileCollection {
  FormArray<TESFile *> files;
  FormArray<TESFile *> smallFiles;
};

class TESDataHandler {
public:
  char eventSource[0x60];
  TESObjectList *pObjectList;
  FormArray<TESForm *> pFormArrayA[159];
  TESRegionList *pRegionList;
  NiTPrimitiveArray<TESForm *> arrayInteriorCells;
  NiTPrimitiveArray<BGSAddonNode *> arrayAddonNodes;
  char listBadForms[0x18];
  unsigned int iNextID;
  TESFile *pActiveFile;
  BSSimpleList<TESFile *> listFiles;
  TESFileCollection CompiledFileCollection;
  FormArray<unsigned int> ReleasedFormIDArray;
  bool bMasterSave;
  bool bBlockSave;
  bool bSaveLoadGame;
  bool bAutoSaving;
  bool bExportingPlugin;
  bool bClearingData;
  bool bHasDesiredFiles;
  bool bCheckingModels;
  bool bLoadingFiles;
  bool bDontRemoveIDs;
  unsigned char ucGameSettingsLoadState;
  TESRegionDataManager *pRegionDataManager;

  bool ClearData();
  void ClearBarterContainer();
  void CleanUpBadForms();
};

extern void BSScript_ObjectBindPolicy_ClearAllDiskLoadedBoundInfo(void *self); // clears the disk-loaded bound info
extern void TaskQueueInterface_ForceFlushQueues(TaskQueueInterface *self); // flushes the queues
extern void BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(void *self, void *apDeallocateFn, void *apArg);
extern void BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(MultiCellVisibilityData *self);
extern void DeferredDeleter_DeleteAll(); // deferred deleter: delete all
extern void TESQuest_DestroyAliasTestCharacter(); // quest: destroy the alias test character
extern void TESQuest_ClearConditionalAliasStateData(); // quest: clear conditional alias state
extern void TESNPC_FreeDefaultNPC(); // actor base: free the default
extern void BGSTextureSet_ClearNullTextureSet(); // texture set: clear the null set
extern BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
extern void Projectile_Manager_ForceCleanup(ProjectileManager *self);
extern void NiObjectGarbage_ClearAll(bool abTryLock); // object garbage: clear all
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;
extern void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(const ObjectRefHandle &aHandle); // destroys it
extern void BGSRelationship_ClearRelationshipMap(); // clears the relationship map
extern void BGSCreatedObjectManager_dtor(BGSCreatedObjectManager *self); // its destructor
extern void BGSCreatedObjectManager_ClearAllData(BGSCreatedObjectManager *self); // clears its data
extern void BGSLocation_KillSDM(); // location: release the static data
extern Sky *Sky_GetInstance();
extern void Sky_ResetWeather(Sky *self); // resets the weather
extern void TESRegionList_Clear(TESRegionList *self); // clears the list
extern void NavMeshObstacleManager_ClearAllObstacles(NavMeshObstacleManager *self); // clears obstacles
extern NavMeshObstacleCoverManager &BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
extern BGSObjectVisibilityManager &BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
extern void TESIdleManager_DestroyRootIdleArrayForms(TESIdleManager *self); // root idle arrays and forms
extern void TESIdleManager_DestroyRootIdleArrays(TESIdleManager *self); // root idle arrays
extern void BGSCameraPathManager_DestroyRootPathArrayForms(BGSCameraPathManager *self);
extern void EffectSettingCollection_Reset(); // effect settings: reset
extern ActorValue &BSTSingletonImplicit_ActorValue_QInstance();
extern void ActorValue_FreeActorValues(ActorValue *self); // frees the actor values
extern void BGSStoryManager_ClearData(BGSStoryManager *self); // clears its data
extern void BGSDestructibleObjectForm_KillSDM(); // destructible data: release the static data
extern void TESObjectACTI_ClearStaticData(); // activator: clear static data
extern void TESNPC_ClearStaticData(); // actor base: clear static data
extern void BGSKeyword_ClearTypedKeywordArrays(); // keyword: clear the typed arrays
extern void BSLensFlareRenderData_ClearTextures(BSLensFlareRenderData *self); // clears textures
extern void TESFile_RemoveFromOwnedIDMap(TESFile *self); // leaves the owned-ID map
extern void TESFile_ClearCompileIndex(TESFile *self); // clears the compile index
extern void BSMaterialDB_ClearCache(); // material cache: clear
extern void TESFullName_ClearSparseFullNames(); // full names: clear the sparse ones

extern GameVM *BSTSingletonSDMBase_pinstanceS_45;
extern bool TaskQueueInterface_bActive;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern TES *tes_2;
extern MultiCellVisibilityData *BSTSingletonSDMBase_pinstanceS_31;
extern NiPointer<PlayerCharacter> pPlayer_2;
extern ObjectRefHandle hPlayer_2; // the player's handle
extern void *BGSEncounterZone_pNoZone;
extern void *pDefaultWater;
extern FormArray<NamedEntry *> *BGSDefaultObject_pAllObjectsA;
extern ProjectileManager *BSTSingletonSDMBase_pinstanceS_42;
extern DestroyedOnClear *BSTSingletonSDMBase_pinstanceS_44;
extern MainState *appMain_2;
extern BGSCreatedObjectManager *BSTSingletonSDMBase_pinstanceS_21;
extern NavMeshObstacleManager *BSTSingletonSDMBase_pinstanceS_41;
extern TESIdleManager *BSTSingletonSDMBase_pinstanceS_30;
extern BGSCameraPathManager *pCameraPathManager;
extern BGSStoryManager *BSTSingletonSDMBase_pinstanceS_43;
extern BSLensFlareRenderData *BSImagespaceShaderLensFlare_pSolarLensFlare_DO;
extern FormMap *TESForm_pAllForms;
extern void *BGSImpactDataSet_pDefaultImpactDataSet;
// Cached default forms, cleared one by one in the listing's order.
extern void *pDoorMarker;
extern void *pBoundMarker_2;
extern void *pPlaneMarker;
extern void *pRoomMarker_2;
extern void *pPortalMarker;
extern void *pCollisionMarker;
extern void *pXMarker_2;
extern void *pXMarkerHeading;
extern void *pMapMarker_2;
extern void *pTravelMarker;
extern void *pNorthMarker;
extern void *pJailMarker_2;
extern void *pTempleMarker;
extern void *pHolyMarker;
extern void *pLockpick;
extern void *pHorseMarker;
extern void *pWaterCurrentMarker;
extern void *pCellWaterCurrentMarker;
extern void *pSplineEndpointMarker;
extern void *pLODClipVolume;

bool TESDataHandler::ClearData() {
  MemoryContextScope scope(0x62);
  bClearingData = true;
  {
    MemoryContextScope vmScope(0x12);
    VirtualMachinePointer spVM(BSTSingletonSDMBase_pinstanceS_45->spVM);
    BSScript_ObjectBindPolicy_ClearAllDiskLoadedBoundInfo(spVM->pVTable->GetObjectBindPolicy(spVM.pMachine));
  }
  bool bsaved = TaskQueueInterface_bActive;
  TaskQueueInterface_ForceFlushQueues(TaskQueueInterface_pInstance);
  TaskQueueInterface_bActive = false;
  ClearBarterContainer();
  CleanUpBadForms();
  {
    MemoryContextScope tesScope(0x56);
    tes_2->ClearAllCells(false, false);
    tes_2->pPendingCell = 0;
    BSSimpleList<NiPointer<ImageSpaceModifierInstance> > &list =
        tes_2->listModifiers;
    while (list.m_pkNext) {
      BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *pnext =
          list.m_pkNext->m_pkNext;
      list.m_pkNext->m_pkNext = 0;
      BSSimpleList<NiPointer<ImageSpaceModifierInstance> > *pnode =
          list.m_pkNext;
      if (pnode) {
        BSSimpleList_NiPointer_ImageSpaceModifierInstance_RemoveAll(pnode, 0, 0);
        pnode->m_item.~NiPointer<ImageSpaceModifierInstance>();
        MemoryManager::Instance().Deallocate(pnode, false);
      }
      list.m_pkNext = pnext;
    }
    list.m_item.Reset();
    tes_2->ClearTransitionCells();
    if (BSTSingletonSDMBase_pinstanceS_31)
      BSPrecomputedVisibility_MultiCellVisibilityData_ClearAllData(BSTSingletonSDMBase_pinstanceS_31);
  }
  DeferredDeleter_DeleteAll();
  pPlayer_2.m_pObject->RemovePlayerMapMarker();
  TESQuest_DestroyAliasTestCharacter();
  TESQuest_ClearConditionalAliasStateData();
  TESNPC_FreeDefaultNPC();
  BGSTextureSet_ClearNullTextureSet();
  BGSEncounterZone_pNoZone = 0;
  pDefaultWater = 0;

  int icellCount = arrayInteriorCells.GetSize();
  for (int i = 0; i < icellCount; i++)
    delete arrayInteriorCells.m_pBase[i];
  arrayInteriorCells.SetSize(0);

  FormArray<TESForm *> &cells = pFormArrayA[74];
  {
    // The listing keeps a copy of this iterator in memory, written once
    // before the loop and once after it. A reference to the iterator gives
    // that copy, and starting it from a plain pointer keeps it to those two
    // writes, which is what puts its slot above the saved context pointer.
    TESForm **pfirst = cells.begin();
    TESForm **it = pfirst;
    TESForm **const &rit = it;
    for (TESForm **pend = cells.end(); rit != pend; ++it)
      delete *it;
  }
  cells.clear();

  BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().InitializeData();
  if (BGSDefaultObject_pAllObjectsA) {
    for (unsigned int i = 0; i < BGSDefaultObject_pAllObjectsA->size; i++)
      (*BGSDefaultObject_pAllObjectsA)[i]->pCached = 0;
  }
  if (BSTSingletonSDMBase_pinstanceS_42)
    Projectile_Manager_ForceCleanup(BSTSingletonSDMBase_pinstanceS_42);
  DeferredDeleter_DeleteAll();
  NiObjectGarbage_ClearAll(false);
  if (BSTSingletonSDMBase_pinstanceS_44) {
    BSTSingletonSDMBase_pinstanceS_44->~DestroyedOnClear();
    BSTSingletonSDMBase_pinstanceS_44 = 0;
  }
  BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(ObjectRefHandle(hPlayer_2));
  pPlayer_2.Reset();
  if (!appMain_2->bKeepCreatedObjects) {
    if (BSTSingletonSDMBase_pinstanceS_21) {
      BGSCreatedObjectManager_dtor(BSTSingletonSDMBase_pinstanceS_21);
      BSTSingletonSDMBase_pinstanceS_21 = 0;
    }
  } else {
    BGSRelationship_ClearRelationshipMap();
    BGSCreatedObjectManager_ClearAllData(BSTSingletonSDMBase_pinstanceS_21);
  }
  BGSLocation_KillSDM();
  arrayAddonNodes.RemoveAll();
  Sky_ResetWeather(Sky_GetInstance());
  TESRegionList_Clear(pRegionList);
  if (BSTSingletonSDMBase_pinstanceS_41)
    NavMeshObstacleManager_ClearAllObstacles(BSTSingletonSDMBase_pinstanceS_41);
  BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance().ClearData();
  BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance().ClearData();
  if (tes_2->GetNavMeshInfoMap())
    tes_2->SetNavMeshInfoMap(0);
  if (appMain_2 && appMain_2->bKeepIdleForms)
    TESIdleManager_DestroyRootIdleArrayForms(BSTSingletonSDMBase_pinstanceS_30);
  else
    TESIdleManager_DestroyRootIdleArrays(BSTSingletonSDMBase_pinstanceS_30);
  BGSCameraPathManager_DestroyRootPathArrayForms(pCameraPathManager);
  EffectSettingCollection_Reset();
  ActorValue_FreeActorValues(&BSTSingletonImplicit_ActorValue_QInstance());
  BGSStoryManager_ClearData(BSTSingletonSDMBase_pinstanceS_43);
  BGSDestructibleObjectForm_KillSDM();
  BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().ClearAllData();
  TESObjectACTI_ClearStaticData();
  TESNPC_ClearStaticData();
  BGSKeyword_ClearTypedKeywordArrays();
  if (BSImagespaceShaderLensFlare_pSolarLensFlare_DO) {
    BSLensFlareRenderData_ClearTextures(BSImagespaceShaderLensFlare_pSolarLensFlare_DO);
    BSImagespaceShaderLensFlare_pSolarLensFlare_DO = 0;
  }

  for (int itype = 0; itype < 159; itype++) {
    FormArray<TESForm *> &forms = pFormArrayA[itype];
    switch (itype) {
    case 3:
    case 21:
    case 61:
    case 78:
    case 111:
    case 119:
    case 126:
      if (forms.size)
        forms.clear();
      break;
    case 98:
      if (pFormArrayA[98].size) {
        for (unsigned int i = 0; i < pFormArrayA[98].size; i++) {
          TESForm *&rpform = pFormArrayA[98][i];
          if (rpform &&
              static_cast<bool>(
                  static_cast<TemporaryFlagForm *>(rpform)->bTemporary))
            rpform = 0;
        }
        FormArray<TESForm *> &temporary = pFormArrayA[98];
        for (TESForm **it = temporary.begin(), **pend = temporary.end();
             it != pend; ++it)
          delete *it;
        temporary.clear();
      }
    default:
      if (forms.size) {
        TESForm **it = forms.begin();
        for (TESForm **pend = it + forms.size; it != pend; ++it)
          delete *it;
        forms.clear();
      }
      break;
    }
  }

  if (TESForm_pAllForms) {
    BSScrapArray<TESForm *> clearformsA;
    TESForm *pform = 0;
    FormMap::iterator it = TESForm_pAllForms->begin();
    for (;;) {
      // The map pointer is read once per pass, as the listing does.
      FormMap *pmap = TESForm_pAllForms;
      if (!(it != pmap->end()))
        break;
      if (it.pEntry)
        pform = it.pEntry->value;
      if (pform) {
        pmap->erase(it);
        switch (pform->cFormType) {
        case 3:
        case 110:
        case 111:
        case 154:
        case 158:
          clearformsA.Add(pform);
          break;
        case 98:
          if (static_cast<bool>(
                  static_cast<TemporaryFlagForm *>(pform)->bTemporary)) {
            pform->SetFormEditorID(0);
            clearformsA.Add(pform);
          }
          break;
        }
      } else
        ++it;
    }
    for (unsigned int i = 0; i < clearformsA.size; i++) {
      TESForm *pclear = clearformsA[i];
      pclear->SourceFiles.pArray = 0;
      pclear->SetFormID(0, true);
    }
  }

  TESFileCollection &collection = CompiledFileCollection;
  for (TESFile **it = collection.files.begin(),
               **pend = collection.files.end();
       it != pend; ++it) {
    TESFile *pfile = *it;
    if (pfile) {
      TESFile_RemoveFromOwnedIDMap(pfile);
      TESFile_ClearCompileIndex(pfile);
    }
  }
  for (TESFile **it = collection.smallFiles.begin(),
               **pend = collection.smallFiles.end();
       it != pend; ++it) {
    TESFile *pfile = *it;
    if (pfile) {
      TESFile_RemoveFromOwnedIDMap(pfile);
      TESFile_ClearCompileIndex(pfile);
    }
  }
  collection.files.clear();
  collection.smallFiles.clear();
  if (!bSaveLoadGame && pActiveFile)
    iNextID = 0x800;
  BSMaterialDB_ClearCache();
  TESFullName_ClearSparseFullNames();
  etMemContextS_2 = 0x4b;
  BGSImpactDataSet_pDefaultImpactDataSet = 0;
  NavMeshObstacleManager_ClearAllObstacles(BSTSingletonSDMBase_pinstanceS_41);
  pDoorMarker = 0;
  TaskQueueInterface_bActive = bsaved;
  pMapMarker_2 = 0;
  pBoundMarker_2 = 0;
  pPlaneMarker = 0;
  pRoomMarker_2 = 0;
  pPortalMarker = 0;
  pCollisionMarker = 0;
  pXMarker_2 = 0;
  pXMarkerHeading = 0;
  pTravelMarker = 0;
  pNorthMarker = 0;
  pJailMarker_2 = 0;
  pTempleMarker = 0;
  pHolyMarker = 0;
  pLockpick = 0;
  pHorseMarker = 0;
  pWaterCurrentMarker = 0;
  pCellWaterCurrentMarker = 0;
  pSplineEndpointMarker = 0;
  pLODClipVolume = 0;
  bClearingData = false;
  return true;
}
}   // namespace ns_TESDataHandler_ClearData
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
