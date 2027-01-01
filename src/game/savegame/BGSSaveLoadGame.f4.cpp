// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include "shared/BGSChangeFlags.h"
#include "shared/ReferenceHandle.h"
#include "shared/TESDataHandler.h"
#include "MemoryManager.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "shared/BGSLoadFormData.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/NiTPrimitiveArray.h"
#include "shared/TESRegionList.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "shared/BSTArrayIterator.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/TESObjectCELL.h"
#include "types/BGSSaveLoadQueuedSubBufferMap.h"
#include "types/BGSPreviewTransform.h"
#include "types/TESFileCollection.h"
#include "types/ConstructFormData.h"
#include "types/BGSConstructedForms.h"
#include "types/BGSLoadGameSubBuffer.h"
#include "types/BGSSaveLoadHistory.h"
#include "types/BGSSaveLoadFile.h"
#include "types/ScrapHeap.h"
#include "types/BGSSaveGameBuffer.h"
#include "enums/IO_TASK_PRIORITY.h"

// @f4 0x140cdc280  game/savegame/BGSSaveLoadGame.cpp:869
namespace ns_BGSSaveLoadGame_InitForms {
class BGSLoadFormBuffer;
class TESForm;
class TESObjectREFR;
struct FormMethods {
  void *beforeInit[19];
  void (*InitLoadGame)(TESForm *, BGSLoadFormBuffer *);
  void (*FinishLoadGame)(TESForm *, BGSLoadFormBuffer *);
  void *referenceMethods[30];
  TESObjectREFR *(*AsReference)(TESForm *);
};
class TESFileArray;
class TESForm {
public:
  FormMethods *methods;
  TESFileArray* SourceFiles;
  unsigned iFormFlags, iFormID;
  bool HasFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xa0];
  TESObjectCELL *pParentCell;
  ReferenceHandle GetHandle();
};
class BGSLoadGameBuffer {
public:
  BGSLoadGameBuffer();
  virtual ~BGSLoadGameBuffer();
  char Buffer[24];
  unsigned iBufferSize, iBufferPosition;
};
class BGSLoadFormData {
public:
  BGSLoadFormData();
  unsigned iFormID, uiDataSize, uiUncompressedSize;
  TESForm *pForm;
  BGSChangeFlags iChangeFlags, iOldChangeFlags;
  bool HasFlag(unsigned bit) const { return ((usFlags >> bit) & 1) != 0; }
  unsigned short usFlags;
  unsigned char FormInfo, cVersion;
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
public:
  void SetData(BGSLoadFormData const &data) {
    static_cast<BGSLoadFormData &>(*this) = data;
    iBufferPosition = 0;
  }
};
class BGSSaveLoadGame;
class BGSSaveLoadChangesMap;
class TES;
class IOManager {
public:
  char queueData[0x1424];
  int eLoadingQueuedPriority;
};
extern IOManager *pIOManager_2;
extern TES *tes_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern long SaveLoadInitFormsLock;
extern __declspec(thread) unsigned BGSSaveLoadGame_iThreadSpecificFlags;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void __stdcall
Sleep(unsigned long milliseconds);
extern class TESForm *BGSLoadFormData_GetForm(BGSLoadFormData *self);
extern void TES_QueueReferencesForAttachedCells(TES *self);
extern void IOManager_Resume(IOManager *self);
extern void IOManager_LoadQueuedPriority(IOManager *self, int aePriority);
extern void TES_ActivateAllSubmergedReferencesIslands(TES *self);
extern void BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers(BGSSaveLoadQueuedSubBufferMap *self);
extern bool Main_CheckForExit();
extern class TESObjectREFR *BGSLoadFormData_GetReference(BGSLoadFormData *self);
extern bool TESDataHandler_IsFormIDCreated(TESDataHandler *self, unsigned int aiFormID);
extern bool TESObjectREFR_GetRefPersists(TESObjectREFR const *self);
extern void BGSSaveLoadChangesMap_AddChangeFlags(BGSSaveLoadChangesMap *self, unsigned int aiFormID,
                          class BGSChangeFlags aiChangeFlags);
extern void BGSSaveLoadGame_UnloadForm(BGSSaveLoadGame *self, class TESForm *apForm,
                          bool abUnloadWhileLoadingSaveGame);
extern void TESObjectCELL_RemoveReference(TESObjectCELL *self, class TESObjectREFR *apRef);
extern void DeferredDeleter_Add_BSPointerHandle(const ReferenceHandle &ahRef);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern void BGSSaveLoadGame_PerformQueuedMoveToEditorLocations(BGSSaveLoadGame *self);
extern void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(unsigned int const &arg0, unsigned int const &arg1);
struct FormDataArrayType : BSTArrayHeapAllocator, BSTArrayBase {
  void Clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  BGSLoadFormData *operator[](unsigned index) const {
    return static_cast<BGSLoadFormData **>(data)[index];
  }
};
struct BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable {
  struct Entry {
    unsigned Key, Value;
    Entry *pNext;
  };
  char hashPolicy[12];
  unsigned uiSize, uiFree, uiLastFree;
  char tableStorage[16];
  Entry *pTable;
  void Clear() {
    if (pTable) {
      Entry *entry = pTable;
      unsigned remaining = uiSize;
      while (remaining--) {
        if (entry->pNext) {
          BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry->Key, entry->Value);
          entry->pNext = 0;
        }
        ++entry;
      }
    } else {
      uiSize = 0;
    }
    uiLastFree = uiFree = uiSize;
  }
};
class BGSSaveLoadGame {
  char savedFilesAndReferences[376];
  BSTHashMap_unsigned_int_unsigned_int_BSTDefaultScatterTable ChangedFormIDMap;
  char ReconstructForms[128];
  BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;
  char formMapAndHistory[128];
  FormDataArrayType FormDataArray;
  BGSSaveLoadChangesMap *pChangesMap, *pOldChangesMap;
  unsigned iGlobalFlags;

public:
  void InitForms(bool abLoadModels);
};
class FormInitLock {
public:
  FormInitLock() {
    unsigned spins = 0;
    while (_InterlockedCompareExchange(&SaveLoadInitFormsLock, 1, 0) != 0) {
      if (spins < 10000) {
        ++spins;
        Sleep(0);
      } else
        Sleep(1);
    }
    _mm_mfence();
  }
  ~FormInitLock() {
    _mm_mfence();
    _InterlockedExchange(&SaveLoadInitFormsLock, 0);
  }
};

// src: PC_PDB_2019 0x140cdc280
void BGSSaveLoadGame::InitForms(bool abLoadModels) {
  FormInitLock lock;
  bool wasIniting = ((BGSSaveLoadGame_iThreadSpecificFlags >> 3) & 1) != 0;
  BGSSaveLoadGame_iThreadSpecificFlags |= 8;
  iGlobalFlags |= 8;
  if (abLoadModels)
    pIOManager_2->eLoadingQueuedPriority = 5;
  BGSLoadFormBuffer lfb;
  for (unsigned i = 0; i < FormDataArray.size; ++i) {
    BGSLoadFormData *data = FormDataArray[i];
    if (data) {
      TESForm *pform = BGSLoadFormData_GetForm(data);
      if (pform) {
        lfb.SetData(*data);
        pform->methods->InitLoadGame(pform, &lfb);
      }
    }
  }
  if (abLoadModels) {
    TES_QueueReferencesForAttachedCells(tes_2);
    IOManager_Resume(pIOManager_2);
    IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_VERY_LOW);
    TES_ActivateAllSubmergedReferencesIslands(tes_2);
  }
  BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers(&QueuedSubBuffersMap);
  if (!Main_CheckForExit()) {
    for (unsigned i = 0; i < FormDataArray.size; ++i) {
      BGSLoadFormData *ploadFormData = FormDataArray[i];
      if (!ploadFormData)
        continue;
      TESForm *form = BGSLoadFormData_GetForm(ploadFormData);
      if (form) {
        lfb.SetData(*ploadFormData);
        form->methods->FinishLoadGame(form, &lfb);
        if (lfb.HasFlag(4)) {
          TESObjectREFR *ref = BGSLoadFormData_GetReference(&lfb);
          if (!ref->HasFlag(14) && ref->iFormID) {
            bool addChange = true;
            if (ref->HasFlag(5) && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, ref->iFormID)) {
              TESObjectREFR *reference = ref->methods->AsReference(ref);
              addChange = reference && TESObjectREFR_GetRefPersists(reference);
            }
            if (addChange) {
              BGSChangeFlags changes = {8};
              BGSSaveLoadChangesMap_AddChangeFlags(pChangesMap, ref->iFormID, changes);
            }
          }
          BGSSaveLoadGame_UnloadForm(this, ref, true);
          if (ref->pParentCell)
            TESObjectCELL_RemoveReference(ref->pParentCell, ref);
          ref->iFormFlags &= ~0x200000u;
          DeferredDeleter_Add_BSPointerHandle(ref->GetHandle());
        } else {
          form->iFormFlags &= ~0x200000u;
        }
      }
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), ploadFormData,
                    false);
    }
    BGSSaveLoadGame_PerformQueuedMoveToEditorLocations(this);
  }
  FormDataArray.Clear();
  ChangedFormIDMap.Clear();
  iGlobalFlags &= ~8u;
  if (wasIniting)
    BGSSaveLoadGame_iThreadSpecificFlags |= 8;
  else
    BGSSaveLoadGame_iThreadSpecificFlags &= ~8u;
}
}   // namespace ns_BGSSaveLoadGame_InitForms

// @f4 0x140cdc9d0  game/savegame/BGSSaveLoadGame.cpp:1080
namespace ns_BGSSaveLoadGame_UnloadForm {
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class BGSSoundTagComponent;
namespace BGSMod { namespace Template {
    class Items;
}}
template<class T0, class T1> struct BSTDefaultScatterTable;
template<class T0, class T1, template<class, class> class T2> class BSTHashMap;

class TESForm : public BaseFormComponent
{
public:
    virtual ~TESForm();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent* apCopyFC);
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);
    virtual bool LoadEdit(TESFile* apFile);
    virtual TESForm* CreateDuplicateForm(
        bool abCreateEditorID,
        BSTHashMap<TESForm*, TESForm*, BSTDefaultScatterTable>* apCopyMap);
    virtual bool AddChange(int aiChangeFlags);
    virtual void RemoveChange(int aiChangeFlags);
    virtual bool FormSlot15(BGSSaveFormBuffer* apBuffer) const;
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void InitLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer* apBuffer);
    virtual void Revert(BGSLoadFormBuffer* apBuffer);
    virtual void InitItemImpl();
    virtual TESFile* GetRevertFile() const;
    virtual TESFile* GetDescriptionOwnerFile() const;
    virtual ENUM_FORM_ID GetSavedFormType() const;
    virtual void GetFormDetailedString(char* apDest, unsigned int auiSize) const;
    virtual bool GetKnown() const;
    virtual bool GetRandomAnim() const;
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
    virtual bool IsHeadingMarker() const;
    virtual bool IsHeadtrackMarker() const;
    virtual bool GetDangerous() const;
    virtual bool QHasCurrents() const;
    virtual bool GetObstacle() const;
    virtual bool QIsLODLandObject() const;
    virtual bool GetOnLocalMap() const;
    virtual bool GetMustUpdate() const;
    virtual void SetOnLocalMap(bool abVal);
    virtual bool GetIgnoredBySandbox() const;
    virtual void SetDelete(bool abDeleted);
    virtual void SetAltered(bool abAltered);
    virtual void SaveObjectBound();
    virtual void LoadObjectBound(TESFile* apFile);
    virtual void SavePreviewTransform(CHUNK_ID aChunkID);
    virtual void LoadPreviewTransform(TESFile* apFile);
    virtual bool IsBoundObject() const;
    virtual bool IsObject() const;
    virtual bool IsMagicItem() const;
    virtual bool IsWater() const;
    virtual const TESObjectREFR* IsReference() const;
    virtual TESObjectREFR* IsReference();
    virtual unsigned int GetRefCount() const;
    virtual const char* GetTextForParsedSubTag(const BSFixedString& aSubTag) const;
    virtual void Copy(TESForm* apCopy);
    virtual bool BelongsInGroup(FORM* apForm, bool abAllowParentGroups, bool abCurrentOnly);
    virtual void CreateGroupData(FORM* apOutGroupFORM, FORM_GROUP* apParentGroup);
    virtual unsigned int GetFormEditorIDLength() const;
    virtual const char* GetFormEditorID() const;

    bool IsPermanent() const
    {
        return ((iFormFlags >> 13) & 1) != 0;
    }

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    unsigned char aFormAlignment[5];
};

class TESWorldSpace : public TESForm
{
};

class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const
    {
        return (sCellFlags & 1) != 0;
    }

    uint8_t aCellHeaderData[0x20];
    uint16_t sCellFlags;
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t aRefBaseData[0x98];
    TESObjectCELL* pParentCell;
    uint8_t data_Angle[0x10];
    NiPoint3 kLocation;
};

class Actor : public TESObjectREFR
{
public:
    bool MovetoLow(bool abUnloading);

    uint8_t aActorHeaderData[0x220];
    AIProcess* pCurrentProcess;
};

class BGSChangeFlags
{
public:
    BGSChangeFlags() : iFlags(0) {}
    explicit BGSChangeFlags(uint32_t auiFlags) : iFlags(auiFlags) {}

    BGSChangeFlags operator~() const
    {
        return BGSChangeFlags(~iFlags);
    }

    BGSChangeFlags operator&(BGSChangeFlags aOther) const
    {
        return BGSChangeFlags(iFlags & aOther.iFlags);
    }

    BGSChangeFlags& operator&=(BGSChangeFlags aOther)
    {
        iFlags &= aOther.iFlags;
        return *this;
    }

    bool QHasFlags() const
    {
        return iFlags != 0;
    }

    uint32_t iFlags;
};

class BGSUnloadedFormBuffer
{
public:
    BGSUnloadedFormBuffer() : pBuffer(0) {}

    void Initialize(BGSSaveFormBuffer* apSaveFormBuffer);

    char* pBuffer;
};

class BGSFormChanges
{
public:
    BGSFormChanges()
        : iChangeFlags()
        , Buffer()
    {
    }

    BGSChangeFlags iChangeFlags;
    BGSUnloadedFormBuffer Buffer;
};


#pragma pack(push, 1)
struct BGSSaveLoadFormHeader
{
    uint8_t FormIDIndex[3];
    BGSChangeFlags iChangeFlags;
    uint8_t FormInfo;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    BGSSaveFormBuffer();

    void SetHeader(
        uint32_t auiFormID,
        BGSChangeFlags aChangeFlags,
        ENUM_FORM_ID aeFormType,
        uint8_t acMinorVersion);

    BGSSaveLoadFormHeader Header;
    uint8_t aHeaderAlignment[7];
    TESForm* pForm;
};

enum INITIAL_DATA_TYPE
{
    kInitialData_None = 0,
    kInitialData_Created = 5,
    kInitialData_Moved = 6
};

class BGSSaveLoadInitialData
{
public:
    static INITIAL_DATA_TYPE SaveInitialData(
        BGSSaveFormBuffer* apSaveFormBuffer,
        TESForm* apForm,
        BGSChangeFlags aChangeFlags);
};

class BGSSaveLoadChangesMap
{
public:
    bool GetChanges(uint32_t auiFormID, BGSFormChanges& arChanges);
    void SetChanges(uint32_t auiFormID, const BGSFormChanges& arChanges);
    bool RemoveChanges(uint32_t auiFormID);
    bool RemoveChangeFlags(uint32_t auiFormID, BGSChangeFlags aChangeFlags);
};

class BGSSaveLoadReferencesMap
{
public:
    void AddReference(uint32_t auiCellFormID, uint32_t auiRefFormID);
    void AddReference(uint32_t auiWorldFormID, uint32_t auiRefFormID, const NiPoint3& arLocation);
    void AddMovedReference(uint32_t auiRefFormID);

    uint8_t aReferencesMapData[0x98];
};

class BGSSaveLoadManager
{
public:
    uint8_t GetMinorVersion();
};


class Main
{
public:
    uint8_t aMainHeader[0x25];
    bool bQuitGame;
};

void SaveGameWarning(const char* apFormat, ...);

class BGSSaveLoadGame
{
public:
    bool ShouldUnloadForm(TESForm* apForm);
    void UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame);

    bool GetGlobalFlag(uint32_t auiFlagBit) const
    {
        return ((iGlobalFlags >> auiFlagBit) & 1) != 0;
    }

    uint8_t aPreReferencesData[0xe0];
    BGSSaveLoadReferencesMap ReferencesMap;
    uint8_t aMidSaveGameData[0x1d8];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

struct ScopedSaveLoadMemContext
{
    uint32_t uiPrevContext;

    explicit ScopedSaveLoadMemContext(uint32_t auiContext)
        : uiPrevContext(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~ScopedSaveLoadMemContext()
    {
        etMemContextS = uiPrevContext;
    }
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSSaveLoadManager* pSaveLoadManager;
extern Main* appMain;

static const uint32_t kMemContext_SaveLoad = 0x58;
static const uint8_t kFormType_Actor = 0x41;

// src: PC_PDB_2019 0x140cdc9d0
void BGSSaveLoadGame::UnloadForm(TESForm* apForm, bool abUnloadWhileLoadingSaveGame)
{
    ScopedSaveLoadMemContext kMemContext(kMemContext_SaveLoad);

    if (GetGlobalFlag(1) && !abUnloadWhileLoadingSaveGame)
    {
        return;
    }

    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler->bClearingData)
    {
        return;
    }

    if (appMain->bQuitGame)
    {
        return;
    }

    if (!ShouldUnloadForm(apForm))
    {
        return;
    }

    uint32_t iformID = apForm->iFormID;
    BGSFormChanges changes;
    if (!pChangesMap->GetChanges(iformID, changes))
    {
        return;
    }

    if (changes.Buffer.pBuffer)
    {
        SaveGameWarning(
            "FORMS: Form '%s' (%08X) is unloading, but it already has a buffer.  This unload will be skipped.",
            apForm->GetFormEditorID(),
            iformID);
    }
    else
    {
        Actor* pactor = (apForm->cFormType == kFormType_Actor) ? static_cast<Actor*>(apForm) : 0;
        if (pactor && pactor->pCurrentProcess)
        {
            pactor->MovetoLow(true);
        }

        BGSSaveFormBuffer saveFormBuffer;
        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
        saveFormBuffer.SetHeader(
            iformID,
            changes.iChangeFlags,
            eFormType,
            pSaveLoadManager->GetMinorVersion());
        saveFormBuffer.pForm = apForm;

        if (!apForm->CheckSaveGame(&saveFormBuffer))
        {
            pChangesMap->RemoveChanges(iformID);
            return;
        }

        BGSChangeFlags iremovedFlags = changes.iChangeFlags & ~saveFormBuffer.Header.iChangeFlags;
        if (iremovedFlags.QHasFlags())
        {
            changes.iChangeFlags &= ~iremovedFlags;
            if (pChangesMap->RemoveChangeFlags(iformID, iremovedFlags))
            {
                return;
            }
        }

        INITIAL_DATA_TYPE einitialDataType =
            BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changes.iChangeFlags);
        apForm->SaveGame(&saveFormBuffer);
        changes.Buffer.Initialize(&saveFormBuffer);
        pChangesMap->SetChanges(iformID, changes);

        if (einitialDataType == kInitialData_Created || einitialDataType == kInitialData_Moved)
        {
            TESObjectREFR* pRef = static_cast<TESObjectREFR*>(apForm);
            TESObjectCELL* pcell = pRef->pParentCell;
            TESWorldSpace* pWorldSpace = pRef->GetWorldspace();

            if (pcell && (pcell->IsInterior() || pcell->IsPermanent()))
            {
                ReferencesMap.AddReference(pcell->iFormID, iformID);
            }
            else if (pWorldSpace)
            {
                ReferencesMap.AddReference(pWorldSpace->iFormID, iformID, pRef->kLocation);
            }
            else
            {
                SaveGameWarning(
                    "FORMS: No Worldspace or Cell could not be found while unloading reference '%s' (%08X)",
                    apForm->GetFormEditorID(),
                    iformID);
            }

            if (einitialDataType == kInitialData_Moved)
            {
                ReferencesMap.AddMovedReference(iformID);
            }
        }
    }
}
}   // namespace ns_BGSSaveLoadGame_UnloadForm

// @f4 0x140cdd070  game/savegame/BGSSaveLoadGame.cpp:1710
namespace ns_BGSSaveLoadGame_RemoveChanges {


namespace BSCRC32 {
    void GenerateCRC(unsigned int& result, unsigned int key, unsigned int seed);
}

class TESFile;
class TESFileArray;

// Member names below are inferred from the lookup and removal operations.
class BGSFormChanges {
public:
    unsigned int changeFlags;
    void* buffer;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    template <class Predicate>
    bool ConditionalRemoveAt(entry_type* apTable, unsigned int auiHash, const key_type& aKey, Predicate& arPredicate)
    {
        bool removed = false;
        if (apTable) {
            entry_type* entry = &apTable[auiHash & (uiSize - 1)];
            if (entry->pNext) {
                entry_type* previous = 0;
                do {
                    if (entry->key == aKey) {
                        removed = arPredicate(entry->value);
                        if (removed) {
                            entry_type* next = entry->pNext;
                            if (next == pTerminator) {
                                if (previous)
                                    previous->pNext = pTerminator;
                                entry->pNext = 0;
                            } else {
                                entry->pNext = 0;
                                memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                                next->pNext = 0;
                            }
                            ++uiFree;
                            break;
                        }
                        entry = pTerminator;
                    } else {
                        previous = entry;
                        entry = entry->pNext;
                    }
                } while (entry != pTerminator && !removed);
            }
        }
        return removed;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};


struct BGSSaveLoadFormIDMap {
    BSTHashMap<unsigned, unsigned> formToIndex;
    BSTHashMap<unsigned, unsigned> indexToForm;
    unsigned uiUnknown60; // meaning unknown
};

template <unsigned int IndexBits, unsigned int AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle { public: unsigned uiHandle; };

struct BGSCellNumericIDArrayMap {
    BSTHashMap<unsigned, BSTArray<unsigned>*> references;
};

struct BGSSaveLoadReferencesMap {
    BSTHashMap<unsigned, unsigned> moved;
    BGSCellNumericIDArrayMap references;
    BSTHashMap<unsigned, BGSCellNumericIDArrayMap*> referencesByCell;
    BSSpinLock lock;
};

class BGSConstructFormsInFileMap;

struct BGSReconstructFormsInAllFilesMap {
    BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> byFile;
    BGSConstructedForms constructed;
    unsigned uiUnknown78; // meaning unknown
};

struct BGSSaveLoadQueuedSubBufferMap {
    BSTHashMap<TESForm*, BGSLoadGameSubBuffer> queued[3]; // One table per queued sub-buffer type.
};



class BGSSaveLoadChangesMap {
public:
    BSTHashMap<unsigned, BGSFormChanges> changes;
    BSReadWriteLock RWLock;
};

class BGSSaveLoadGame {
public:
    TESFileCollection SavedFiles;
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    BSTHashMap<unsigned, BSPointerHandle<Actor> > QueuedInitPackageLocationsActorMap;
    BSTArray<BSPointerHandle<TESObjectREFR> > QueuedMoveToEditorLocationArray;
    BGSSaveLoadReferencesMap ReferencesMap;
    BSTHashMap<unsigned, unsigned> ChangedFormIDMap;
    BGSReconstructFormsInAllFilesMap ReconstructForms;
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    BSTArray<BGSLoadFormData*> FormDataArray;
    BGSSaveLoadChangesMap* pChangesMap;
    void RemoveChanges(TESForm* apForm);
};

// Predicate name inferred from its buffer check.
struct CanRemoveChanges {
    bool operator()(const BGSFormChanges& value) const { return value.buffer == 0; }
};

// src: PC_PDB_2019 0x140cdd070
void BGSSaveLoadGame::RemoveChanges(TESForm* apForm)
{
    BGSSaveLoadChangesMap& map = *pChangesMap;
    const unsigned int formID = apForm->iFormID;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(map.RWLock);

    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);
    CanRemoveChanges canRemove;
    map.changes.ConditionalRemoveAt(map.changes.pTable, hash, formID, canRemove);
}
}   // namespace ns_BGSSaveLoadGame_RemoveChanges

// @f4 0x140cdf570  game/savegame/BGSSaveLoadGame.cpp:93
namespace ns_BGSSaveLoadGame_SavePluginList {

class BGSSaveGameBuffer
{
public:
    BGSSaveGameBuffer();
    virtual ~BGSSaveGameBuffer();
    void Save(BGSSaveLoadFile* apFile);
    void SaveString(const char* apString, unsigned int auiVersion);
    void SaveDataEndian(const void* apData, unsigned int auiLength, unsigned int auiSize, unsigned int auiVersion);

    void SaveData(const unsigned char* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned char uiValue = *apValues;
            unsigned int uiEnd = iBufferPosition + sizeof(uiValue);
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *(pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned char), auiVersion);
        }
    }

    void SaveData(const unsigned short* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned short uiValue = *apValues;
            unsigned int uiEnd = iBufferPosition + sizeof(uiValue);
            if (uiEnd > iBufferSize)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned short*>(pBuffer + iBufferPosition) = uiValue;
            iBufferPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned short), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class TESFile
{
public:
    uint64_t uiUnknown00;   // meaning unknown (fields before the name not used here)
    uint64_t pThreadSafeParent;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t ThreadSafeFileMap_pTerminator;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t ThreadSafeFileMap_pTable;   // meaning unknown
    uint64_t spPageCache;   // meaning unknown
    uint64_t m_pLockedFile;   // meaning unknown
    uint64_t m_pFile;   // meaning unknown
    uint64_t pFormUserDataBitArray;   // meaning unknown
    uint64_t pFormVersionBitArray;   // meaning unknown
    uint64_t pFormIDBitArray;   // meaning unknown
    char m_Filename[260];   // real fixed-size path buffer in the source
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

// Member names guessed (pdb gives only the type and size).
struct TESFileCollection
{
    BSTArray<TESFile*> FileA;
    BSTArray<TESFile*> SmallFileA;
};

class BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};


// Gamebryo list (24 bytes); member names are guesses.
template <class T>
class NiTList
{
public:
    void* m_pkHead;
    void* m_pkTail;
    unsigned int m_uiCount;
};

class TESObjectList;
class BGSAddonNode;

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
    NiTPrimitiveArray<BGSAddonNode*> arrayAddonNodes;
    NiTList<TESForm*> listBadForms;
    unsigned int iNextID;
    TESFile* pActiveFile;
    BSSimpleList<TESFile*> listFiles;
    TESFileCollection CompiledFileCollection;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler; // TESDataHandler::pinstanceS

class BGSSaveLoadGame
{
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
};

// src: PC_PDB_2019 0x140cdf570
void BGSSaveLoadGame::SavePluginList(BGSSaveLoadFile* apFile)
{
    BGSSaveGameBuffer saveBuffer;
    TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;

    unsigned char ccount = (unsigned char)pDataHandler->CompiledFileCollection.FileA.size;
    saveBuffer.SaveData(&ccount, 1, 0);
    for (unsigned int i = 0; i < ccount; ++i) {
        TESFile* pFile = 0;
        if (i < pDataHandler->CompiledFileCollection.FileA.size)
            pFile = pDataHandler->CompiledFileCollection.FileA[i];
        saveBuffer.SaveString(pFile->m_Filename, 0);
    }

    unsigned short scount = (unsigned short)pDataHandler->CompiledFileCollection.SmallFileA.size;
    saveBuffer.SaveData(&scount, 1, 0);
    for (unsigned int i = 0; i < scount; ++i) {
        TESFile* pFile = 0;
        if (i < pDataHandler->CompiledFileCollection.SmallFileA.size)
            pFile = pDataHandler->CompiledFileCollection.SmallFileA[i];
        saveBuffer.SaveString(pFile->m_Filename, 0);
    }

    saveBuffer.Save(apFile);
}
}   // namespace ns_BGSSaveLoadGame_SavePluginList

// @f4 0x140cdf6d0  game/savegame/BGSSaveLoadGame.cpp:129
namespace ns_BGSSaveLoadGame_LoadPluginList {
class BGSLoadGameBuffer;
extern void BGSLoadGameBuffer_ctor(BGSLoadGameBuffer *);
extern void BGSLoadGameBuffer_dtor(BGSLoadGameBuffer *);
class BGSLoadGameBuffer {
public:
    BGSLoadGameBuffer() { BGSLoadGameBuffer_ctor(this); }
    ~BGSLoadGameBuffer() { BGSLoadGameBuffer_dtor(this); }
    struct Operations { void *destroy; unsigned char (*GetVersion)(const BGSLoadGameBuffer *); } *ops;
    unsigned char GetVersion() const { return ops->GetVersion(this); }
    char Buffer[24]; unsigned iBufferSize,iBufferPosition;
    void Load(BGSSaveLoadFile *);
    void LoadDataEndian(void *,unsigned,unsigned);
    char *LoadStringA(char *);
};
class TESFile { public: bool IsCompiledFile() const; };
class TESDataHandler { public: TESFile *GetListFile(const char *); };
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void SaveGameWarning(const char *,...);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[], *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
struct ArrayAllocation { const void **vtable; void *allocator; };
class BSFixedString {
    const char *pData;
public:
    BSFixedString(const char *);
    BSFixedString(BSFixedString &&);
    ~BSFixedString();
};
template<class T> class BSScrapArray {
public:
    void *pScrapHeap; T *pBuffer; unsigned uiAllocSize;
    unsigned allocatorAlignment;
    BSTArrayBase base;
    void Add(T &&value) {
        ArrayAllocation functor={BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable,this};
        unsigned i=base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),uiAllocSize,sizeof(T));
        functor.vtable=BSTArrayBase_IAllocatorFunctor_vftable;
        new (pBuffer+i) T(static_cast<T &&>(value));
    }
};
struct FileArray {
    BSTArrayHeapAllocator allocator; BSTArrayBase base;
    void Clear() {
        if (allocator.data) { allocator.Deallocate(); base.size=0; }
    }
    void Add(TESFile *file) {
        ArrayAllocation functor={BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable,&allocator};
        unsigned i=base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor),allocator.capacity,sizeof(file));
        functor.vtable=BSTArrayBase_IAllocatorFunctor_vftable;
        if (i!=~0u) new (static_cast<TESFile **>(allocator.data)+i) TESFile *(file);
    }
};
struct TESFileCollection { FileArray FileA,SmallFileA; };
class BGSSaveLoadGame {
    TESFileCollection SavedFiles;
protected: bool LoadPluginList(BGSSaveLoadFile *,BSScrapArray<BSFixedString> &);
};
// src: PC_PDB_2019 0x140cdf6d0
bool BGSSaveLoadGame::LoadPluginList(BGSSaveLoadFile *apFile,BSScrapArray<BSFixedString> &arMissingFilesA) {
    BGSLoadGameBuffer loadBuffer;
    loadBuffer.Load(apFile);
    bool success=true;
    SavedFiles.FileA.Clear();
    SavedFiles.SmallFileA.Clear();
    unsigned char ccount=0;
    loadBuffer.LoadDataEndian(&ccount,sizeof(ccount),sizeof(ccount));
    char pfileName[260];
    for (unsigned char i=0;i<ccount;++i) {
        loadBuffer.LoadStringA(pfileName);
        TESFile *pfile=BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pfileName);
        if (pfile && pfile->IsCompiledFile()) SavedFiles.FileA.Add(pfile);
        else {
            success=false;
            SavedFiles.FileA.Add(0);
            SaveGameWarning("Cannot find file %s referenced in the save game.  Errors may result.",pfileName);
            arMissingFilesA.Add(BSFixedString(pfileName));
        }
    }
    if (loadBuffer.GetVersion()>=68) {
        unsigned short scount=0;
        loadBuffer.LoadDataEndian(&scount,sizeof(scount),sizeof(scount));
        for (unsigned short i=0;i<scount;++i) {
            loadBuffer.LoadStringA(pfileName);
            TESFile *pfile=BSTSingletonSDMBase_pinstanceS_TESDataHandler->GetListFile(pfileName);
            if (pfile && pfile->IsCompiledFile()) SavedFiles.SmallFileA.Add(pfile);
            else {
                success=false;
                SavedFiles.SmallFileA.Add(0);
                SaveGameWarning("Cannot find file %s referenced in the save game.  Errors may result.",pfileName);
                arMissingFilesA.Add(BSFixedString(pfileName));
            }
        }
    }
    return success;
}
}   // namespace ns_BGSSaveLoadGame_LoadPluginList

// @f4 0x140ce0480  game/savegame/BGSSaveLoadGame.cpp:1598
namespace ns_BGSSaveLoadGame_PerformQueuedMoveToEditorLocations {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;


// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        T* p = 0;
        if (size != 0)
            p = static_cast<T*>(this->data);
        return iterator(p);
    }
    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // src: reasoned name (frees the block and empties the array; the elements need no destruction)
    void clear()
    {
        if (this->data)
        {
            this->Deallocate();
            size = 0;
        }
    }
};

class TESFile;

// src: PC_PDB_2019 (TESFileCollection; 0x30 bytes)
struct TESFileCollection
{
    BSTArray<TESFile*> files;        // 00
    BSTArray<TESFile*> smallFiles;   // 18
};

// src: PC_PDB_2019 (BSTScatterTableBase, at 08 in the hash map)
// src: modding-community layout (the BSTScatterTable members)
struct BSTScatterTable
{
    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    void* pEntries;             // 20
};

// src: PC_PDB_2019 (BSTHashMap<Key,Value,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (eight bytes ahead of the scatter table)
template <class Key, class Value>
struct BSTHashMap
{
    void* pHashPolicyPad;       // 00
    BSTScatterTable Table;      // 08
};

// src: PC_PDB_2019 (BGSSaveLoadFormIDMap; 0x68 bytes)
struct BGSSaveLoadFormIDMap
{
    BSTHashMap<uint32_t, uint32_t> formToIndex;   // 00
    BSTHashMap<uint32_t, uint32_t> indexToForm;   // 30
    uint32_t uiCount;                             // 60
};

// src: PC_PDB_2019 (BGSSaveLoadGame; 0x370 bytes, only the members up to the one used here)
class BGSSaveLoadGame
{
public:
    TESFileCollection SavedFiles;                                                 // 00
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;                                     // 30
    BSTHashMap<uint32_t, BSPointerHandle<Actor> > QueuedInitPackageLocationsActorMap;   // 98
    BSTArray<BSPointerHandle<TESObjectREFR> > QueuedMoveToEditorLocationArray;    // c8

protected:
    void PerformQueuedMoveToEditorLocations();
};

// src: PC_PDB_2019 0x140ce0480
// Moves every queued reference that still exists back to its editor location, then empties the queue.
void BGSSaveLoadGame::PerformQueuedMoveToEditorLocations()
{
    // Walk the queue of reference handles.
    for (auto it = QueuedMoveToEditorLocationArray.begin(), itEnd = QueuedMoveToEditorLocationArray.end();
         it != itEnd; ++it)
    {
        // Q14: the element is read through a const reference to the iterator; dereferencing the iterator directly
        // keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const BSTArray<BSPointerHandle<TESObjectREFR> >::iterator& itCurrent = it;
        BSPointerHandle<TESObjectREFR> href = *itCurrent;

        // Look the reference up by its handle.
        // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; a holder
        // handed straight to GetSmartPointer keeps the pointer on the stack and gives other registers their roles.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(href));
        if (spref)
        {
            // Put it back where the editor placed it; the holder drops the reference afterwards.
            spref->MoveToEditorLocation(0, true);
        }
    }

    // Empty the queue and free its block.
    QueuedMoveToEditorLocationArray.clear();
}
}   // namespace ns_BGSSaveLoadGame_PerformQueuedMoveToEditorLocations

// @f4 0x140ce0ed0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_SaveForm {
class TESForm;
struct TESFormVTable {
    void (*formMethods[0x33])();
    TESObjectREFR* (*IsReference)(TESForm*);
};
class TESFileArray;
class TESForm {
public:
    const TESFormVTable* vtable;
    TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSFormChanges {
public:
    unsigned iChangeFlags;
    void* UnloadedFormBuffer;
};

extern TESForm* TESForm_GetFormByNumericID(unsigned aiFormID);

namespace {
    struct SaveForm {
        int sortOrder;
        unsigned formID;

        SaveForm(unsigned aiFormID, const BGSFormChanges& arChanges) : formID(aiFormID) {
            TESForm* form = arChanges.UnloadedFormBuffer ? nullptr : TESForm_GetFormByNumericID(aiFormID);
            int order;
            if (form) {
                int type = form->cFormType;
                order = type + (form->vtable->IsReference(form) ? 159 : 0);
            } else {
                order = -1;
            }
            sortOrder = order;
        }
    };
}

class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1> void ConstructItems(unsigned, unsigned, P0, P1);
};

template<> template<>
// src: PC_PDB_2019 0x140ce0ed0
void BSTArray<SaveForm, BSScrapArrayAllocator>::ConstructItems<unsigned, BGSFormChanges>(
    unsigned aiStartIndex, unsigned aiCount, unsigned aP0, BGSFormChanges aP1)
{
    SaveForm* ploc = static_cast<SaveForm*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) SaveForm(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_SaveForm

// @f4 0x140ce10f0  bscore/BSTScatterTable.h:1520
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_GatherChangedFormsFunctor {
#define BSTARRAY_SPECIAL_MEMBERS

class BGSFormChanges {
public:
    unsigned int changeFlags;
    struct Buffer {
        void* data;
    } buffer;
};

extern "C" unsigned int BGSUnloadedFormBuffer_QBufferOffset(const BGSFormChanges::Buffer* buffer);

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;

    BSTTuple(const First& first, const Second& second)
        : first(first), second(second) {}

    BSTTuple(const BSTTuple& other)
        : first(other.first), second(other.second) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& item) {
        const unsigned int capacity = this->capacity;
        unsigned int index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, capacity, sizeof(T));
        }
        if (index != static_cast<unsigned int>(-1))
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};


template <class Key>
struct BSTScatterTableDefaultHashPolicy {};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef typename BSTScatterTableKernel<Traits>::Entry Entry;

    Entry* entries;

    struct iterator {
        const Entry* current;
        const Entry* limit;

        iterator(const Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(const Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    iterator end() const {
        return iterator(entries ? entries + this->capacity : 0);
    }

protected:
    template <class Functor>
    void ForEachImpl(Functor& aFunctor) const;
};

typedef BSTScatterTableEntry<unsigned int, BGSFormChanges,
                             BSTScatterTableDefaultKVStorage> FormChangesEntry;
typedef BSTScatterTableTraits<unsigned int, BGSFormChanges,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<FormChangesEntry>, 8> FormChangesTraits;
typedef BSTTuple<unsigned int, unsigned int> ChangedForm;

struct GatherChangedFormsFunctor {
    BSScrapArray<ChangedForm> FormArray;

    void operator()(const FormChangesEntry& entry) {
        const unsigned int formID = entry.key;
        const unsigned int size = BGSUnloadedFormBuffer_QBufferOffset(&entry.value.buffer);
        FormArray.Add(ChangedForm(formID, size));
    }
};

// src: PC_PDB_2019 0x140ce10f0
template <>
template <>
void BSTScatterTableBase<FormChangesTraits>::ForEachImpl<GatherChangedFormsFunctor>(
    GatherChangedFormsFunctor& aFunctor) const {
    for (const auto& entry : *this)
        aFunctor(entry);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_GatherChangedFormsFunctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140ce1980  game/savegame/BGSSaveLoadChangesMap.h:181
namespace ns_BGSSaveLoadChangesMap_SafeConditionalRemoveAt_ShouldRemoveFormFunctor {
struct Object;

void BSReadWriteLock_LockForWrite(void*);
void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);
void BSReadWriteLock_UnlockWrite(void*);
bool BSTScatterTableKernel_ConditionalRemoveAt_ShouldRemoveFormFunctor(void*, void*, unsigned int, unsigned int*, void*);

struct Guard
{
    explicit Guard(void* value) : pLock(value) {}
    ~Guard() throw() { if (pLock != 0) BSReadWriteLock_UnlockWrite(pLock); }
    void* pLock;
};

bool BGSSaveLoadChangesMap_SafeConditionalRemoveAt_ShouldRemoveFormFunctor(Object* obj, unsigned int aiFormID, void* arFunctor)
{
    Guard guard((uint8_t*)obj + 0x30);
    void* handler = arFunctor;
    unsigned int id = aiFormID;
    BSReadWriteLock_LockForWrite(guard.pLock);
    uint8_t* base = (uint8_t*)obj + 8;
    unsigned int crc;
    BSCRC32_GenerateCRC_2(&crc, id, 0);
    void* data = *(void**)(base + 0x20);
    bool bresult = BSTScatterTableKernel_ConditionalRemoveAt_ShouldRemoveFormFunctor(base, data, crc, &aiFormID, handler);
    return bresult;
}
}   // namespace ns_BGSSaveLoadChangesMap_SafeConditionalRemoveAt_ShouldRemoveFormFunctor

// @f4 0x140ce1aa0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSSaveLoadGame {
struct BSPointerHandle_Actor {
    uint32_t iBits;
    BSPointerHandle_Actor() : iBits(0) {}
    BSPointerHandle_Actor(const BSPointerHandle_Actor& o) : iBits(o.iBits) {}
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSPointerHandle_Actor Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const BSPointerHandle_Actor& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_uint_BSPointerHandle_Actor(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const BSPointerHandle_Actor* value);
};

// src: PC_PDB_2019 0x140ce1aa0
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSPointerHandle_Actor* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_uint_BSPointerHandle_Actor(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_BGSSaveLoadGame

// @f4 0x140ce2ca0  game/savegame/BGSSaveLoadReferencesMap.h:49
namespace ns_BGSSaveLoadReferencesMap_AddMovedReference {
struct Key {
    uint32_t value;
};

struct HashTable {
    char field_00[0x20];
    void* pTable;
};

struct BGSSaveLoadReferencesMap {
    char field_00[0x8];
    HashTable table;
    char field_30[0x60];
    BSSpinLock Lock;
    void AddMovedReference(uint32_t id);
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

void BSCRC32_GenerateCRC_2(Key* result, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(HashTable* table, void* first, uint32_t hash, uint32_t* key, uint32_t* value, void* extra);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(HashTable* table);

void BGSSaveLoadReferencesMap::AddMovedReference(uint32_t aiFormID)
{
    uint8_t previous;
    Key key;
    uint32_t entry = aiFormID;
    LockGuard guard(&Lock);
    HashTable* table = &this->table;
    BSCRC32_GenerateCRC_2(&key, entry, 0);
    uint32_t hash = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(table, table->pTable, hash, &aiFormID, &aiFormID, &previous))
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(table);
}


}   // namespace ns_BGSSaveLoadReferencesMap_AddMovedReference

// @f4 0x140ce2d70  game/savegame/BGSSaveLoadReferencesMap.h:53
namespace ns_BGSSaveLoadReferencesMap_AddReference_BGSSaveLoadGame {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct DetectionData;
void BGSCellNumericIDArrayMap_AddReference(DetectionData* data, uint32_t a, uint32_t b);

struct BGSSaveLoadReferencesMap {
    void BGSSaveLoadReferencesMap_AddReference(uint32_t a, uint32_t b);

    uint8_t unk00[0x30];
    uint8_t data[0x60];
    BSSpinLock Lock;
};

// Forwards to the detection data under the lock.
void BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap_AddReference(uint32_t aiCellID, uint32_t aiReferenceID) {
    BSAutoLock locker(&Lock);
    BGSCellNumericIDArrayMap_AddReference(reinterpret_cast<DetectionData*>(data), aiCellID, aiReferenceID);
}
}   // namespace ns_BGSSaveLoadReferencesMap_AddReference_BGSSaveLoadGame

// @f4 0x140ce3500  game/savegame/BGSSaveLoadReferencesMap.h:50
namespace ns_BGSSaveLoadReferencesMap_GetMovedReference {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct BGSSaveLoadReferencesMap {
    uint8_t unk0[0x0c];
    uint32_t MovedReferencesMap_uiSize;
    uint64_t unk10;
    BSTScatterTableEntry_unsigned_int_unsigned_int* MovedReferencesMap_pTerminator;
    uint64_t unk20;
    BSTScatterTableEntry_unsigned_int_unsigned_int* MovedReferencesMap_pTable;
    uint8_t unk30[0x90 - 0x30];
    BSSpinLock Lock;
    bool GetMovedReference(uint32_t key);
};

extern void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

bool BGSSaveLoadReferencesMap::GetMovedReference(uint32_t aiFormID) {
    LockGuard guard(&Lock);
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, aiFormID, 0);
    BSTScatterTableEntry_unsigned_int_unsigned_int* found = 0;
    if (MovedReferencesMap_pTable) {
        BSTScatterTableEntry_unsigned_int_unsigned_int* e = &MovedReferencesMap_pTable[h & (MovedReferencesMap_uiSize - 1)];
        if (e && e->pNext) {
            do {
                if (e->Key == aiFormID) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != MovedReferencesMap_pTerminator);
        }
    }
    return found != 0;
}
}   // namespace ns_BGSSaveLoadReferencesMap_GetMovedReference

// @f4 0x140ce3bc0  game/savegame/BGSSaveLoadReferencesMap.h:51
namespace ns_BGSSaveLoadReferencesMap_RemoveMovedReference {
// src: PC_PDB_2019 0x140ce3bc0

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint32_t a_val, uint32_t a_seed);
}

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t pad;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

class BGSSaveLoadReferencesMap {
public:
    bool Remove(uint32_t a_key);

    uint8_t m_unk00[0x0c];
    uint32_t MovedReferencesMap_uiSize;
    uint32_t MovedReferencesMap_uiFree;
    uint32_t MovedReferencesMap_uiLastFree;
    BSTScatterTableEntry_unsigned_int_unsigned_int* MovedReferencesMap_pTerminator;
    uint64_t m_unk20;
    BSTScatterTableEntry_unsigned_int_unsigned_int* MovedReferencesMap_pTable;
    uint8_t m_unk30[0x90 - 0x30];
    BSSpinLock Lock;
};

bool BGSSaveLoadReferencesMap::Remove(uint32_t aiFormID) {
    BSAutoLock<BSSpinLock> guard(Lock);
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, aiFormID, 0);
    bool removed = false;
    if (MovedReferencesMap_pTable) {
        BSTScatterTableEntry_unsigned_int_unsigned_int* entry = &MovedReferencesMap_pTable[hash & (MovedReferencesMap_uiSize - 1)];
        if (entry->pNext) {
            BSTScatterTableEntry_unsigned_int_unsigned_int* prev = nullptr;
            do {
                if (entry->Key == aiFormID) {
                    BSTScatterTableEntry_unsigned_int_unsigned_int* next = entry->pNext;
                    removed = true;
                    if (next == MovedReferencesMap_pTerminator) {
                        if (prev) {
                            prev->pNext = MovedReferencesMap_pTerminator;
                        }
                        entry->pNext = nullptr;
                    } else {
                        entry->pNext = nullptr;
                        memcpy_s(entry, sizeof(BSTScatterTableEntry_unsigned_int_unsigned_int), next, sizeof(BSTScatterTableEntry_unsigned_int_unsigned_int));
                        next->pNext = nullptr;
                    }
                    ++MovedReferencesMap_uiFree;
                    break;
                }
                prev = entry;
                entry = entry->pNext;
            } while (entry != MovedReferencesMap_pTerminator);
        }
    }
    return removed;
}
}   // namespace ns_BGSSaveLoadReferencesMap_RemoveMovedReference
