// Functions of game/savegame/BGSSaveLoadGame in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BaseFormComponent.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "TESFileContainer.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <string.h>
#include "BSSimpleList.h"
#include <new>

// @f4 0x140cdb990
namespace ns_BGSSaveLoadGame_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }
    // src: PC_PDB_2019 (bound names)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SaveArray {
    SaveArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the save game's maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_219;
extern uint32_t BSTScatterTableKernel_deadbeef_4;

// A shared, case-insensitive string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound name)
    BSFixedString();
    ~BSFixedString();
    const char* data;
};
// The save game's form ID maps.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadFormIDMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadFormIDMap();
    ~BGSSaveLoadFormIDMap();
    void* data00;
    uint8_t pad08[0x60];
};
// The references a save game holds.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadReferencesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadReferencesMap();
    ~BGSSaveLoadReferencesMap();
    void* data00;
    uint8_t pad08[0x90];
};
// The forms to rebuild from every file.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSReconstructFormsInAllFilesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSReconstructFormsInAllFilesMap();
    ~BGSReconstructFormsInAllFilesMap();
    void* data00;
    uint8_t pad08[0x78];
};
// The queued sub-buffers of a save.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadQueuedSubBufferMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadQueuedSubBufferMap();
    ~BGSSaveLoadQueuedSubBufferMap();
    void* data00;
    uint8_t pad08[0x88];
};
// The save game's history.  src: PC_PDB_2019 (class name); size src: reasoned
class BGSSaveLoadHistory {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadHistory();
    ~BGSSaveLoadHistory();
    void* data00;
    uint8_t pad08[0x10];
};
// The changed forms of a save game.  src: PC_PDB_2019 (class name)
class BGSSaveLoadChangesMap {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadChangesMap();
    ~BGSSaveLoadChangesMap();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    void* data00;
    uint8_t pad08[0x30];
};

// The files a save game was made with: full and small (light) files.  src: PC_PDB_2019 (class name); layout src:
// modding community (CommonLibF4)
struct TESFileCollection {
    SaveArray files;        // +00
    SaveArray smallFiles;   // +18
};

class BGSLoadFormData;
// A save game being written or read.  src: PC_PDB_2019 (class name and layout)
class BGSSaveLoadGame {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSaveLoadGame();

    TESFileCollection SavedFiles;                                  // +000
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;                      // +030
    BSTHashMap<&BSTScatterTableKernel_deadbeef_219> QueuedInitPackageLocationsActorMap; // +098  (uint32_t to an actor handle)
    SaveArray QueuedMoveToEditorLocationArray;                     // +0C8  (of reference handles)
    BGSSaveLoadReferencesMap ReferencesMap;                        // +0E0
    BSTHashMap<&BSTScatterTableKernel_deadbeef_4> ChangedFormIDMap;                   // +178  (uint32_t to uint32_t)
    BGSReconstructFormsInAllFilesMap ReconstructForms;             // +1A8
    BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap;             // +228
    BGSSaveLoadFormIDMap FormIDMap;                                // +2B8
    BGSSaveLoadHistory History;                                    // +320
    SaveArray FormDataArray;                                       // +338  (of BGSLoadFormData pointers)
    BGSSaveLoadChangesMap* pChangesMap;                            // +350
    BGSSaveLoadChangesMap* pOldChangesMap;                         // +358
    uint32_t iGlobalFlags;                                         // +360
    uint8_t cCurrentMinorVersion;                                  // +364
    BSFixedString SavedGameVersion;                                // +368
};

// Builds an empty save game and its changed-forms map.
// src: PC_PDB_2019 0x140cdb990
BGSSaveLoadGame::BGSSaveLoadGame() : pOldChangesMap(0), iGlobalFlags(0), cCurrentMinorVersion(0xff)
{
    iGlobalFlags |= 1;
    pChangesMap = new BGSSaveLoadChangesMap;
}
}   // namespace ns_BGSSaveLoadGame_ctor

// @f4 0x140cdc280
namespace ns_BGSSaveLoadGame_InitForms {
class BGSChangeFlags {
public:
  unsigned flags;
};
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
class TESForm {
public:
  FormMethods *methods;
  void *sourceFiles;
  unsigned flags, formID;
  bool HasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
class TESObjectCELL;
struct ReferenceHandle {
  unsigned bits;
  ReferenceHandle(const ReferenceHandle &rhs) : bits(rhs.bits) {}
};
class TESObjectREFR : public TESForm {
public:
  char referenceData[0xa0];
  TESObjectCELL *parentCell;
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
class BGSSaveLoadQueuedSubBufferMap {
  char mapStorage[144];
};
class TES;
class TESDataHandler;
class MemoryManager;
class IOManager {
public:
  char queueData[0x1424];
  int forcedPriority;
};
extern IOManager *pIOManager_2;
extern TES *tes_2;
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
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
extern void TESObjectCELL_RemoveReference_TESObjectREFR(TESObjectCELL *self, class TESObjectREFR *apRef);
extern void DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(const ReferenceHandle &ahRef);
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
struct FormIDMap {
  struct Entry {
    unsigned key, value;
    Entry *next;
  };
  char hashPolicy[12];
  unsigned capacity, freeCount, freeOffset;
  char tableStorage[16];
  Entry *entries;
  void Clear() {
    if (entries) {
      Entry *entry = entries;
      unsigned remaining = capacity;
      while (remaining--) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else {
      capacity = 0;
    }
    freeOffset = freeCount = capacity;
  }
};
class BGSSaveLoadGame {
  char savedFilesAndReferences[376];
  FormIDMap ChangedFormIDMap;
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
    pIOManager_2->forcedPriority = 5;
  BGSLoadFormBuffer lfb;
  for (unsigned i = 0; i < FormDataArray.size; ++i) {
    BGSLoadFormData *data = FormDataArray[i];
    if (data) {
      TESForm *form = BGSLoadFormData_GetForm(data);
      if (form) {
        lfb.SetData(*data);
        form->methods->InitLoadGame(form, &lfb);
      }
    }
  }
  if (abLoadModels) {
    TES_QueueReferencesForAttachedCells(tes_2);
    IOManager_Resume(pIOManager_2);
    IOManager_LoadQueuedPriority(pIOManager_2, 5);
    TES_ActivateAllSubmergedReferencesIslands(tes_2);
  }
  BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers(&QueuedSubBuffersMap);
  if (!Main_CheckForExit()) {
    for (unsigned i = 0; i < FormDataArray.size; ++i) {
      BGSLoadFormData *data = FormDataArray[i];
      if (!data)
        continue;
      TESForm *form = BGSLoadFormData_GetForm(data);
      if (form) {
        lfb.SetData(*data);
        form->methods->FinishLoadGame(form, &lfb);
        if (lfb.HasFlag(4)) {
          TESObjectREFR *ref = BGSLoadFormData_GetReference(&lfb);
          if (!ref->HasFlag(14) && ref->formID) {
            bool addChange = true;
            if (ref->HasFlag(5) && TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_17, ref->formID)) {
              TESObjectREFR *reference = ref->methods->AsReference(ref);
              addChange = reference && TESObjectREFR_GetRefPersists(reference);
            }
            if (addChange) {
              BGSChangeFlags changes = {8};
              BGSSaveLoadChangesMap_AddChangeFlags(pChangesMap, ref->formID, changes);
            }
          }
          BGSSaveLoadGame_UnloadForm(this, ref, true);
          if (ref->parentCell)
            TESObjectCELL_RemoveReference_TESObjectREFR(ref->parentCell, ref);
          ref->flags &= ~0x200000u;
          DeferredDeleter_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(ref->GetHandle());
        } else {
          form->flags &= ~0x200000u;
        }
      }
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), data,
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

// @f4 0x140cdc9d0
namespace ns_BGSSaveLoadGame_UnloadForm {
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;
class TESObjectREFR;
class TESObjectCELL;
class TESWorldSpace;
class Actor;
class AIProcess;
class BSFixedString;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class BGSPreviewTransform;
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
        return (cCellFlags & 1) != 0;
    }

    uint8_t aCellHeaderData[0x20];
    uint16_t cCellFlags;
};

class TESObjectREFR : public TESForm
{
public:
    TESWorldSpace* GetWorldspace();

    uint8_t aRefBaseData[0x98];
    TESObjectCELL* pParentCell;
    uint8_t aRefTransformHead[0x10];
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
    BGSChangeFlags() : uiChangeFlags(0) {}
    explicit BGSChangeFlags(uint32_t auiFlags) : uiChangeFlags(auiFlags) {}

    BGSChangeFlags operator~() const
    {
        return BGSChangeFlags(~uiChangeFlags);
    }

    BGSChangeFlags operator&(BGSChangeFlags aOther) const
    {
        return BGSChangeFlags(uiChangeFlags & aOther.uiChangeFlags);
    }

    BGSChangeFlags& operator&=(BGSChangeFlags aOther)
    {
        uiChangeFlags &= aOther.uiChangeFlags;
        return *this;
    }

    bool QHasFlags() const
    {
        return uiChangeFlags != 0;
    }

    uint32_t uiChangeFlags;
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
        : ChangeFlags()
        , Buffer()
    {
    }

    BGSChangeFlags ChangeFlags;
    BGSUnloadedFormBuffer Buffer;
};

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void* pBuffer;
    uint32_t uiSize;
    uint32_t uiPosition;
};

#pragma pack(push, 1)
struct BGSSaveFormHeader
{
    uint8_t aNumericID[3];
    BGSChangeFlags ChangeFlags;
    uint8_t cFormInfo;
    uint8_t cMinorVersion;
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

    BGSSaveFormHeader Header;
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

class TESDataHandler
{
public:
    uint8_t aHandlerHeader[0x100d];
    bool bClearingData;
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
        : uiPrevContext(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~ScopedSaveLoadMemContext()
    {
        etMemContextS_2 = uiPrevContext;
    }
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern BGSSaveLoadManager* pSaveLoadManager_2;
extern Main* appMain_2;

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

    if (BSTSingletonSDMBase_pinstanceS_17->bClearingData)
    {
        return;
    }

    if (appMain_2->bQuitGame)
    {
        return;
    }

    if (!ShouldUnloadForm(apForm))
    {
        return;
    }

    uint32_t uiFormID = apForm->iFormID;
    BGSFormChanges changes;
    if (!pChangesMap->GetChanges(uiFormID, changes))
    {
        return;
    }

    if (changes.Buffer.pBuffer)
    {
        SaveGameWarning(
            "FORMS: Form '%s' (%08X) is unloading, but it already has a buffer.  This unload will be skipped.",
            apForm->GetFormEditorID(),
            uiFormID);
    }
    else
    {
        Actor* pActor = (apForm->cFormType == kFormType_Actor) ? static_cast<Actor*>(apForm) : 0;
        if (pActor && pActor->pCurrentProcess)
        {
            pActor->MovetoLow(true);
        }

        BGSSaveFormBuffer saveFormBuffer;
        ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(apForm->cFormType);
        saveFormBuffer.SetHeader(
            uiFormID,
            changes.ChangeFlags,
            eFormType,
            pSaveLoadManager_2->GetMinorVersion());
        saveFormBuffer.pForm = apForm;

        if (!apForm->CheckSaveGame(&saveFormBuffer))
        {
            pChangesMap->RemoveChanges(uiFormID);
            return;
        }

        BGSChangeFlags kRemovedFlags = changes.ChangeFlags & ~saveFormBuffer.Header.ChangeFlags;
        if (kRemovedFlags.QHasFlags())
        {
            changes.ChangeFlags &= ~kRemovedFlags;
            if (pChangesMap->RemoveChangeFlags(uiFormID, kRemovedFlags))
            {
                return;
            }
        }

        INITIAL_DATA_TYPE eInitialDataType =
            BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, apForm, changes.ChangeFlags);
        apForm->SaveGame(&saveFormBuffer);
        changes.Buffer.Initialize(&saveFormBuffer);
        pChangesMap->SetChanges(uiFormID, changes);

        if (eInitialDataType == kInitialData_Created || eInitialDataType == kInitialData_Moved)
        {
            TESObjectREFR* pRef = static_cast<TESObjectREFR*>(apForm);
            TESObjectCELL* pCell = pRef->pParentCell;
            TESWorldSpace* pWorldSpace = pRef->GetWorldspace();

            if (pCell && (pCell->IsInterior() || pCell->IsPermanent()))
            {
                ReferencesMap.AddReference(pCell->iFormID, uiFormID);
            }
            else if (pWorldSpace)
            {
                ReferencesMap.AddReference(pWorldSpace->iFormID, uiFormID, pRef->kLocation);
            }
            else
            {
                SaveGameWarning(
                    "FORMS: No Worldspace or Cell could not be found while unloading reference '%s' (%08X)",
                    apForm->GetFormEditorID(),
                    uiFormID);
            }

            if (eInitialDataType == kInitialData_Moved)
            {
                ReferencesMap.AddMovedReference(uiFormID);
            }
        }
    }
}
}   // namespace ns_BGSSaveLoadGame_UnloadForm

// @f4 0x140cdd070
namespace ns_BGSSaveLoadGame_RemoveChanges {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& result, unsigned int key, unsigned int seed);
}

class TESFile;
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
class TESFileArray;
struct TESFileContainer {
    TESFileArray* files;
};
class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};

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
template <class Entry> struct BSTScatterTableHeapAllocator {};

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

// Member names and element types of the helper structs below (not of BGSSaveLoadGame itself, whose names are the
// PDB's) are guesses; sizes and offsets are the real ones.
struct TESFileCollection {
    BSTArray<TESFile*> files;
    BSTArray<TESFile*> smallFiles;
};

struct BGSSaveLoadFormIDMap {
    BSTHashMap<unsigned, unsigned> formToIndex;
    BSTHashMap<unsigned, unsigned> indexToForm;
    unsigned uiUnknown60; // meaning unknown
};

class TESObjectREFR;
class Actor;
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
struct ConstructFormData;
struct BGSConstructedForms {
    BSTArray<ConstructFormData> forms[3]; // Three lists traversed by SetAllocSize.
};

struct BGSReconstructFormsInAllFilesMap {
    BSTHashMap<TESFile*, BGSConstructFormsInFileMap*> byFile;
    BGSConstructedForms constructed;
    unsigned uiUnknown78; // meaning unknown
};

class BGSLoadGameSubBuffer;
struct BGSSaveLoadQueuedSubBufferMap {
    BSTHashMap<TESForm*, BGSLoadGameSubBuffer> queued[3]; // One table per queued sub-buffer type.
};

struct BGSSaveLoadHistory {
    BSTArray<char*> notes;
};

class BGSLoadFormData;

class BGSSaveLoadChangesMap {
public:
    BSTHashMap<unsigned, BGSFormChanges> changes;
    BSReadWriteLock lock;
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
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> guard(map.lock);

    unsigned int hash;
    BSCRC32::GenerateCRC(hash, formID, 0);
    CanRemoveChanges canRemove;
    map.changes.ConditionalRemoveAt(map.changes.pTable, hash, formID, canRemove);
}
}   // namespace ns_BGSSaveLoadGame_RemoveChanges

// @f4 0x140cde4f0
namespace ns_BGSSaveLoadGame_SaveGame {
extern __declspec(thread) uint32_t etMemContextS_2;

enum MEM_CONTEXT { MEM_CONTEXT_SAVELOAD = 0x58 };

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abForce, const char* apFile, int aiLine)
    {
        ePrevious = (MEM_CONTEXT)etMemContextS_2;
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = ePrevious; }
    MEM_CONTEXT ePrevious;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);
bool BSTArrayBase_InitialReserve(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray(uint32_t auiCount)
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        BSTArrayBase_InitialReserve(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    T& operator[](uint32_t auiIndex) { return ((T*)pBuffer)[auiIndex]; }
};

class TESForm;
class BGSSaveFormBuffer;
class BGSSaveLoadFile;

class BGSChangeFlags {
public:
    uint32_t uiFlags;
};

class BGSUnloadedFormBuffer {
public:
    void Save(BGSSaveLoadFile* apFile, uint32_t auiFormID, BGSChangeFlags aFlags);

    void* pBuffer;
};

class BGSFormChanges {
public:
    BGSFormChanges() { ChangeFlags.uiFlags = 0; UnloadedBuffer.pBuffer = 0; }

    BGSChangeFlags ChangeFlags;
    BGSUnloadedFormBuffer UnloadedBuffer;
};

class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual bool FindInFileFast(BGSSaveFormBuffer* apBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);

    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    char pad008[0x12];
    uint8_t cFormType;
};

enum ENUM_FORM_ID {};

class BGSSaveGameBuffer {
public:
    virtual ~BGSSaveGameBuffer();

    char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiBufferPosition;
};

#pragma pack(push, 1)
class BGSSaveFormHeader {
public:
    uint8_t cRefID[3];
    BGSChangeFlags ChangeFlags;
    uint8_t cFormIDType;
    uint8_t cVersion;
};
#pragma pack(pop)

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveFormBuffer();

    void Save(BGSSaveLoadFile* apFile, bool abCompress);
    void SetHeader(uint32_t auiFormID, BGSChangeFlags aFlags, ENUM_FORM_ID aeFormType, uint8_t acVersion);

    BGSSaveFormHeader Header;
    char pad023[5];
    TESForm* pForm;
    char pad030[8];
};

class BGSSaveLoadFile {
public:
    uint64_t Write(const void* apData, uint64_t auiSize);
    uint32_t GetFilePosition();

    char pSaveFileName[260];
};

void SaveGameDataToFileFunction(BGSSaveLoadFile* apFile, void* apData, uint32_t auiSize);
void BGSSaveLoadFile_SeekSet(BGSSaveLoadFile* apFile, uint32_t auiPosition);
const char* GetBuildVersion();
void SaveGameStringToFile(BGSSaveLoadFile* apFile, const char* apString);
void SaveGameWarning(const char* apFormat, ...);

class BGSSaveLoadManager {
public:
    void GetFullFileName(const char* apFileName, char* apFullName);
    uint8_t GetMinorVersion();
    void GetVersionInfo(char* apBuffer, uint32_t auiSize);
};

extern BGSSaveLoadManager* pSaveLoadManager_2;

class BGSSaveLoadGlobalData {
public:
    static uint32_t SaveGlobalDataRange(BGSSaveLoadFile* apFile, uint32_t auiFirst, uint32_t auiLast);
};

enum INITIAL_DATA_TYPE {};

class BGSSaveLoadInitialData {
public:
    static INITIAL_DATA_TYPE SaveInitialData(BGSSaveFormBuffer* apBuffer, TESForm* apForm, BGSChangeFlags aFlags);
};

class BGSSaveLoadHistory {
public:
    void AddNote(const char* apFormat, ...);
    void Save(BGSSaveLoadFile* apFile);

    char pad000[0x18];
};

class BGSSaveLoadFormIDMap {
public:
    void Save(BGSSaveLoadFile* apFile);

    char pad000[0x68];
};

class Main {
public:
    static bool CheckForExit();
};

struct SaveForm {
    uint32_t uiChangeFlags;
    uint32_t uiFormID;
};

struct GatherSaveFormsFunctor {
    GatherSaveFormsFunctor(uint32_t auiCount) : SaveForms(auiCount) {}

    BSScrapArray<SaveForm> SaveForms;
};

int SortSaveForms(const SaveForm& aLeft, const SaveForm& aRight);
uint32_t ArrayPartitionRecursive_BGSSaveLoadGame(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);
void ArrayQuickSortRecursive_BGSSaveLoadGame(BSScrapArray<SaveForm>& aArray, int (*apCompare)(const SaveForm&, const SaveForm&), uint32_t auiLow, uint32_t auiHigh);

class BGSSaveLoadChangesMap {
public:
    bool GetChanges(uint32_t auiFormID, BGSFormChanges& aChanges);
    void SetChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);
    bool RemoveChanges(uint32_t auiFormID);
    bool RemoveChangeFlags(uint32_t auiFormID, BGSChangeFlags aFlags);

    uint32_t GetCount() const { return uiCapacity - uiFree; }

    void* pVtable;
    uint32_t uiPad08;
    uint32_t uiCapacity;
    uint32_t uiFree;
};

void BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(void* apTable, GatherSaveFormsFunctor& aFunctor);

struct SaveFileInfo {
    uint32_t uiFormIDArrayCountOffset;
    uint32_t uiUnknownTable3Offset;
    uint32_t uiGlobalDataTable1Offset;
    uint32_t uiGlobalDataTable2Offset;
    uint32_t uiChangedFormsOffset;
    uint32_t uiGlobalDataTable3Offset;
    uint32_t uiGlobalDataTable1Count;
    uint32_t uiGlobalDataTable2Count;
    uint32_t uiGlobalDataTable3Count;
    uint32_t uiChangedFormCount;
    uint32_t uiUnused[15];
};

class BGSSaveLoadGame {
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
    void SaveGame(BGSSaveLoadFile* apFile, bool aCompress);

public:
    char pad000[0x30];
    BGSSaveLoadFormIDMap WorldspaceFormIDMap;
    char pad098[0x220];
    BGSSaveLoadFormIDMap FormIDMap;
    BGSSaveLoadHistory History;
    char pad338[0x18];
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    uint32_t iGlobalFlags;
};

void BGSSaveLoadGame::SaveGame(BGSSaveLoadFile* apFile, bool aCompress)
{
    AutoMemContext context(MEM_CONTEXT_SAVELOAD, false, 0, 0);
    iGlobalFlags |= 4;

    char psaveFileName[260];
    char pversionInfo[260];
    pSaveLoadManager_2->GetFullFileName(apFile->pSaveFileName, psaveFileName);
    pSaveLoadManager_2->GetVersionInfo(pversionInfo, 260);
    History.AddNote("***Saving game: %s (%s)", psaveFileName, pversionInfo);

    uint8_t cminorVersion = pSaveLoadManager_2->GetMinorVersion();
    SaveGameDataToFileFunction(apFile, &cminorVersion, 1);
    SaveGameStringToFile(apFile, GetBuildVersion());
    SavePluginList(apFile);

    uint32_t uiInfoPosition = apFile->GetFilePosition();
    SaveFileInfo formInfo;
    memset(&formInfo, 0, sizeof(formInfo));
    apFile->Write(&formInfo, sizeof(formInfo));

    formInfo.uiGlobalDataTable1Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable1Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 0, 12);
    formInfo.uiGlobalDataTable2Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable2Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 100, 118);
    formInfo.uiChangedFormsOffset = apFile->GetFilePosition();

    BGSSaveFormBuffer saveFormBuffer;
    GatherSaveFormsFunctor saveFormsFunctor(pChangesMap->GetCount());
    BSTScatterTableBase_ForEachImpl_GatherSaveFormsFunctor(&pChangesMap->uiPad08, saveFormsFunctor);

    BSScrapArray<SaveForm>& forms = saveFormsFunctor.SaveForms;
    if (forms.size > 1) {
        uint32_t uiLast = forms.size - 1;
        if (uiLast != 0) {
            uint32_t uiPivot = ArrayPartitionRecursive_BGSSaveLoadGame(forms, SortSaveForms, 0, uiLast);
            if (uiPivot != 0)
                ArrayQuickSortRecursive_BGSSaveLoadGame(forms, SortSaveForms, 0, uiPivot - 1);
            if (uiPivot < forms.size - 1)
                ArrayQuickSortRecursive_BGSSaveLoadGame(forms, SortSaveForms, uiPivot + 1, uiLast);
        }
    }

    for (uint32_t i = 0; i < forms.size; ++i) {
        Main::CheckForExit();
        uint32_t uiFormID = forms[i].uiFormID;
        BGSFormChanges changes;
        pChangesMap->GetChanges(uiFormID, changes);
        if (changes.UnloadedBuffer.pBuffer) {
            changes.UnloadedBuffer.Save(apFile, uiFormID, changes.ChangeFlags);
            ++formInfo.uiChangedFormCount;
        } else {
            TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
            if (pForm) {
                saveFormBuffer.uiBufferPosition = 0;
                ENUM_FORM_ID eFormType = (ENUM_FORM_ID)pForm->cFormType;
                saveFormBuffer.SetHeader(uiFormID, changes.ChangeFlags, eFormType, pSaveLoadManager_2->GetMinorVersion());
                saveFormBuffer.pForm = pForm;
                if (!pForm->FindInFileFast(&saveFormBuffer)) {
                    pChangesMap->RemoveChanges(uiFormID);
                } else {
                    uint32_t uiAdded = saveFormBuffer.Header.ChangeFlags.uiFlags & ~changes.ChangeFlags.uiFlags;
                    if (uiAdded) {
                        changes.ChangeFlags.uiFlags |= uiAdded;
                        pChangesMap->SetChangeFlags(uiFormID, changes.ChangeFlags);
                    }
                    BGSChangeFlags removed;
                    removed.uiFlags = changes.ChangeFlags.uiFlags & ~saveFormBuffer.Header.ChangeFlags.uiFlags;
                    if (removed.uiFlags && pChangesMap->RemoveChangeFlags(uiFormID, removed))
                        continue;
                    BGSSaveLoadInitialData::SaveInitialData(&saveFormBuffer, pForm, changes.ChangeFlags);
                    pForm->SaveGame(&saveFormBuffer);
                    saveFormBuffer.Save(apFile, aCompress);
                    ++formInfo.uiChangedFormCount;
                }
            } else {
                SaveGameWarning("Could not find form %08X with change flags %08X during BGSSaveLoadGame::SaveGame()", uiFormID, changes.ChangeFlags.uiFlags);
            }
        }
    }

    formInfo.uiGlobalDataTable3Offset = apFile->GetFilePosition();
    formInfo.uiGlobalDataTable3Count = BGSSaveLoadGlobalData::SaveGlobalDataRange(apFile, 1000, 1008);
    formInfo.uiFormIDArrayCountOffset = apFile->GetFilePosition();
    FormIDMap.Save(apFile);
    WorldspaceFormIDMap.Save(apFile);
    formInfo.uiUnknownTable3Offset = apFile->GetFilePosition();
    History.AddNote("---Finished saving game: %s", psaveFileName);
    History.Save(apFile);
    BGSSaveLoadFile_SeekSet(apFile, uiInfoPosition);
    apFile->Write(&formInfo, sizeof(formInfo));
    iGlobalFlags &= ~4;
}
}   // namespace ns_BGSSaveLoadGame_SaveGame

// @f4 0x140cdf570
namespace ns_BGSSaveLoadGame_SavePluginList {
class BGSSaveLoadFile;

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
            unsigned int uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned char*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned char), auiVersion);
        }
    }

    void SaveData(const unsigned short* apValues, unsigned int auiLength, unsigned int auiVersion)
    {
        if (auiLength == 1) {
            unsigned short uiValue = *apValues;
            unsigned int uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned short*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned short), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned int auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned int uiCapacity;
    unsigned int uiPosition;
};

class TESFile
{
public:
    uint64_t uiUnknown00;   // meaning unknown (fields before the name not used here)
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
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
    BSTArray<TESFile*> files;
    BSTArray<TESFile*> smallFiles;
};

template <class Event> class BSTEventSink;
class BGSHotloadCompletedEvent;

template <class Event>
class BSTEventSource
{
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

// Gamebryo array (24 bytes); member names follow Gamebryo.
template <class T>
class NiTPrimitiveArray
{
public:
    virtual ~NiTPrimitiveArray();
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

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
class TESForm;
class TESRegionList;
class TESObjectCELL;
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

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17; // TESDataHandler::pinstanceS

class BGSSaveLoadGame
{
protected:
    void SavePluginList(BGSSaveLoadFile* apFile);
};

// src: PC_PDB_2019 0x140cdf570
void BGSSaveLoadGame::SavePluginList(BGSSaveLoadFile* apFile)
{
    BGSSaveGameBuffer saveBuffer;
    TESDataHandler* pDataHandler = BSTSingletonSDMBase_pinstanceS_17;

    unsigned char scount = (unsigned char)pDataHandler->CompiledFileCollection.files.size;
    saveBuffer.SaveData(&scount, 1, 0);
    for (unsigned int i = 0; i < scount; ++i) {
        TESFile* pFile = 0;
        if (i < pDataHandler->CompiledFileCollection.files.size)
            pFile = pDataHandler->CompiledFileCollection.files[i];
        saveBuffer.SaveString(pFile->m_Filename, 0);
    }

    unsigned short ccount = (unsigned short)pDataHandler->CompiledFileCollection.smallFiles.size;
    saveBuffer.SaveData(&ccount, 1, 0);
    for (unsigned int i = 0; i < ccount; ++i) {
        TESFile* pFile = 0;
        if (i < pDataHandler->CompiledFileCollection.smallFiles.size)
            pFile = pDataHandler->CompiledFileCollection.smallFiles[i];
        saveBuffer.SaveString(pFile->m_Filename, 0);
    }

    saveBuffer.Save(apFile);
}
}   // namespace ns_BGSSaveLoadGame_SavePluginList

// @f4 0x140cdf6d0
namespace ns_BGSSaveLoadGame_LoadPluginList {
class BGSSaveLoadFile;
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
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern const char string_756[];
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
        TESFile *file=BSTSingletonSDMBase_pinstanceS_17->GetListFile(pfileName);
        if (file && file->IsCompiledFile()) SavedFiles.FileA.Add(file);
        else {
            success=false;
            SavedFiles.FileA.Add(0);
            SaveGameWarning(string_756,pfileName);
            arMissingFilesA.Add(BSFixedString(pfileName));
        }
    }
    if (loadBuffer.GetVersion()>=68) {
        unsigned short scount=0;
        loadBuffer.LoadDataEndian(&scount,sizeof(scount),sizeof(scount));
        for (unsigned short i=0;i<scount;++i) {
            loadBuffer.LoadStringA(pfileName);
            TESFile *file=BSTSingletonSDMBase_pinstanceS_17->GetListFile(pfileName);
            if (file && file->IsCompiledFile()) SavedFiles.SmallFileA.Add(file);
            else {
                success=false;
                SavedFiles.SmallFileA.Add(0);
                SaveGameWarning(string_756,pfileName);
                arMissingFilesA.Add(BSFixedString(pfileName));
            }
        }
    }
    return success;
}
}   // namespace ns_BGSSaveLoadGame_LoadPluginList

// @f4 0x140ce0480
namespace ns_BGSSaveLoadGame_PerformQueuedMoveToEditorLocations {
class HandleManager;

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

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x1403ee090
    bool MoveToEditorLocation(TESForm* apParentForm, bool abForce);
};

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

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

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
class Actor;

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

// @f4 0x140ce0ed0
namespace ns_BSTArray_ConstructItems_u_int_u_int_u_int_BGSFormChanges {
class TESForm;
class TESObjectREFR;
struct TESFormVTable {
    void (*formMethods[0x33])();
    TESObjectREFR* (*IsReference)(TESForm*);
};
class TESForm {
public:
    const TESFormVTable* vtable;
    void* SourceFiles;
    unsigned iFormFlags, iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BGSFormChanges {
public:
    unsigned iChangeFlags;
    void* pUnloadedFormBuffer;
};

extern TESForm* TESForm_GetFormByNumericID(unsigned aiFormID);

namespace {
    struct SaveForm {
        int sortOrder;
        unsigned formID;

        SaveForm(unsigned aiFormID, const BGSFormChanges& arChanges) : formID(aiFormID) {
            TESForm* form = arChanges.pUnloadedFormBuffer ? nullptr : TESForm_GetFormByNumericID(aiFormID);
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

class ScrapHeap;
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
    SaveForm* item = static_cast<SaveForm*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        new (item) SaveForm(aP0, aP1);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_u_int_BGSFormChanges

// @f4 0x140ce1980
namespace ns_BGSSaveLoadChangesMap_SafeConditionalRemoveAt_ShouldRemoveFormFunctor {
struct Object;

void BSReadWriteLock_LockForWrite(void*);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int*, unsigned int, unsigned int);
void BSReadWriteLock_UnlockWrite(void*);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3(void*, void*, unsigned int, unsigned int*, void*);

struct Guard
{
    explicit Guard(void* value) : pLock(value) {}
    ~Guard() throw() { if (pLock != 0) BSReadWriteLock_UnlockWrite(pLock); }
    void* pLock;
};

bool BGSSaveLoadChangesMap_SafeConditionalRemoveAt_ShouldRemoveFormFunctor(Object* obj, unsigned int formID, void* functor)
{
    Guard guard((uint8_t*)obj + 0x30);
    void* handler = functor;
    unsigned int id = formID;
    BSReadWriteLock_LockForWrite(guard.pLock);
    uint8_t* base = (uint8_t*)obj + 8;
    unsigned int crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&crc, id, 0);
    void* data = *(void**)(base + 0x20);
    bool result = BSTScatterTableKernel_ConditionalRemoveAt_BGSSaveLoadGame_3(base, data, crc, &formID, handler);
    return result;
}
}   // namespace ns_BGSSaveLoadChangesMap_SafeConditionalRemoveAt_ShouldRemoveFormFunctor

// @f4 0x140ce1aa0
namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadGame {
struct HandleVal {
    uint32_t raw;
    HandleVal() : raw(0) {}
    HandleVal(const HandleVal& o) : raw(o.raw) {}
};

struct ScatterEntry {
    uint32_t key;
    HandleVal value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const HandleVal& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSaveLoadGame(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const HandleVal* value);
};

// src: PC_PDB_2019 0x140ce1aa0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const HandleVal* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSaveLoadGame(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSaveLoadGame

// @f4 0x140ce2ca0
namespace ns_BGSSaveLoadReferencesMap_AddMovedReference {
struct Key {
    uint32_t value;
};

struct HashTable {
    char field_00[0x20];
    void* field_20;
};

struct SaveLoadReferencesMap {
    char field_00[0x8];
    HashTable table;
    char field_30[0x60];
    BSSpinLock lock;
};

struct LockGuard {
    explicit LockGuard(BSSpinLock* spinLock) : target(spinLock) { target->Lock(); }
    ~LockGuard() { if (target) target->Unlock(); }
    BSSpinLock* target;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* result, uint32_t id, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(HashTable* table, void* first, uint32_t hash, uint32_t* key, uint32_t* value, void* extra);
void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(HashTable* table);

void BGSSaveLoadReferencesMap_AddMovedReference(SaveLoadReferencesMap* map, uint32_t id)
{
    uint8_t previous;
    Key key;
    uint32_t entry = id;
    LockGuard guard(&map->lock);
    HashTable* table = &map->table;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, entry, 0);
    uint32_t hash = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(table, table->field_20, hash, &id, &id, &previous))
        BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(table);
}


}   // namespace ns_BGSSaveLoadReferencesMap_AddMovedReference

// @f4 0x140ce2d70
namespace ns_BGSSaveLoadReferencesMap_AddReference_u_int_u_int {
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

struct DetectionManager {
    void BGSSaveLoadReferencesMap_AddReference(uint32_t a, uint32_t b);

    uint8_t unk00[0x30];
    uint8_t data[0x60];
    BSSpinLock lock;
};

// Forwards to the detection data under the lock.
void DetectionManager::BGSSaveLoadReferencesMap_AddReference(uint32_t a, uint32_t b) {
    BSAutoLock locker(&lock);
    BGSCellNumericIDArrayMap_AddReference(reinterpret_cast<DetectionData*>(data), a, b);
}
}   // namespace ns_BGSSaveLoadReferencesMap_AddReference_u_int_u_int

// @f4 0x140ce3500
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

struct Entry {
    uint32_t key;
    uint32_t val;
    Entry* next;
};

struct Self {
    uint8_t unk0[0x0c];
    uint32_t capacity;
    uint64_t unk10;
    Entry* sentinel;
    uint64_t unk20;
    Entry* entries;
    uint8_t unk30[0x90 - 0x30];
    BSSpinLock lock;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);

bool BGSSaveLoadReferencesMap_GetMovedReference(Self* self, uint32_t key) {
    LockGuard guard(&self->lock);
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&h, key, 0);
    Entry* found = 0;
    if (self->entries) {
        Entry* e = &self->entries[h & (self->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found != 0;
}
}   // namespace ns_BGSSaveLoadReferencesMap_GetMovedReference

// @f4 0x140ce3bc0
namespace ns_BGSSaveLoadReferencesMap_RemoveMovedReference {
// src: PC_PDB_2019 0x140ce3bc0

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint32_t a_val, uint32_t a_seed);
}

struct Entry {
    uint32_t key;
    uint32_t pad;
    Entry* next;
};

class Host {
public:
    bool Remove(uint32_t a_key);

    uint8_t m_unk00[0x0c];
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_unk14;
    Entry* m_sentinel;
    uint64_t m_unk20;
    Entry* m_entries;
    uint8_t m_unk30[0x90 - 0x30];
    BSSpinLock m_lock;
};

bool Host::Remove(uint32_t a_key) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, a_key, 0);
    bool removed = false;
    if (m_entries) {
        Entry* entry = &m_entries[hash & (m_capacity - 1)];
        if (entry->next) {
            Entry* prev = nullptr;
            do {
                if (entry->key == a_key) {
                    Entry* next = entry->next;
                    removed = true;
                    if (next == m_sentinel) {
                        if (prev) {
                            prev->next = m_sentinel;
                        }
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = nullptr;
                    }
                    ++m_freeCount;
                    break;
                }
                prev = entry;
                entry = entry->next;
            } while (entry != m_sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BGSSaveLoadReferencesMap_RemoveMovedReference
