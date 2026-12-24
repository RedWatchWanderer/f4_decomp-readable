// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1405d4500
namespace ns_TESQuest_dtor {
class BSFixedString {
public:
  const char *text;
  ~BSFixedString();
};
class BSFixedStringCS {
public:
  const char *text;
  ~BSFixedStringCS();
};
class BaseFormComponent {
public:
  virtual ~BaseFormComponent() {}
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  char formData[12];
  bool HasFlag(unsigned bit) const { return (formFlags >> bit) & 1; }
};
class TESFullName : public BaseFormComponent {
public:
  BSFixedStringCS cFullName;
};
class BGSStoryManagerTreeForm : public TESForm {
public:
  void *nodeData;
};
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *);
template <class T>
class QuestArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  ~QuestArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
};
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
class EditorID {
public:
  char *text;
  unsigned short size, capacity;
  ~EditorID() {
    char *old = text;
    if (old) {
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), old,
                    false);
      text = 0;
    }
  }
};
class QueuedPromoteQuestTask {
public:
  virtual ~QueuedPromoteQuestTask();
  char taskData[0x28];
  long refCount;
};
class PromoteTaskPointer {
public:
  QueuedPromoteQuestTask *task;
  ~PromoteTaskPointer() {
    QueuedPromoteQuestTask *old = task;
    if (old) {
      unsigned newRefCount = _InterlockedDecrement(&old->refCount);
      if (newRefCount == 0)
        delete old;
    }
  }
};
class TESCondition {
public:
  void *head;
  ~TESCondition();
};
extern void BSTSmallIndexScatterTableUtil_DeleteTable(unsigned int *apTable);
struct StageIndex {
  void *source;
  unsigned *table;
  char hashState[16];
  ~StageIndex() { BSTSmallIndexScatterTableUtil_DeleteTable(table); }
};
struct LocationTable;
struct DialogueTable;
struct HandleArray;
extern void BSTScatterTableBase_dtor_TESWorldSpace_4(LocationTable *);
extern void BSTScatterTableBase_dtor_TESQuest(DialogueTable *);
extern void BSTArray_dtor_TESQuest_2(HandleArray *);
struct LocationTable {
  char tableData[40];
  ~LocationTable() { BSTScatterTableBase_dtor_TESWorldSpace_4(this); }
};
struct DialogueTable {
  char tableData[40];
  ~DialogueTable() { BSTScatterTableBase_dtor_TESQuest(this); }
};
struct LocationMap {
  void *allocator;
  LocationTable table;
};
struct DialogueMap {
  void *allocator;
  DialogueTable table;
};
struct HandleArray {
  char data[24];
  ~HandleArray() { BSTArray_dtor_TESQuest_2(this); }
};
class TESQuest;
struct EventEntry {
  TESQuest *quest;
  void *event;
  EventEntry *next;
};
extern EventEntry *PartialQuestDataFileMap_pTable, *PartialQuestDataFileMap_pTerminator;
extern unsigned PartialQuestDataFileMap_uiSize, PartialQuestDataFileMap_uiFree;
extern void TESQuest_ClearData(TESQuest *self);
extern void TESQuest_FreeAllChildData(TESQuest *self, bool abForce);
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  QuestArray<class BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  QuestArray<struct FileOffset> FileOffsetA;
  QuestArray<class BGSBaseAlias *> pAliasesA;
  LocationMap pAliasedLocMap;
  HandleArray hAliasedHandlesA;
  unsigned long long AliasAccessLock;
  void *pNonDormantLocation, *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  char data[8];
  unsigned uiEventID;
  QuestArray<class TESQuestStage *> m_listStages;
  QuestArray<class BGSQuestObjective *> m_listObjectives;
  StageIndex StageTable, ObjectiveTable, AliasesTable;
  TESCondition objConditions, StoryManagerConditions;
  DialogueMap BranchedDialogueA[2];
  QuestArray<class TESTopic *> TopicsA[6];
  QuestArray<class BGSScene *> ScenesA;
  void *pTextGlobalA;
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  EditorID cFormEditorID;
  void *pStartEventData;
  PromoteTaskPointer spPromoteTask;
  QuestArray<unsigned> PromotedRefsArray;
  virtual ~TESQuest();
};

// src: PC_PDB_2019 0x1405d4500
TESQuest::~TESQuest() {
  TESQuest_ClearData(this);
  if (!HasFlag(14))
    TESQuest_FreeAllChildData(this, true);
  if (PartialQuestDataFileMap_pTable) {
    unsigned hash = static_cast<unsigned>(reinterpret_cast<size_t>(this) >> 3);
    EventEntry *entry = PartialQuestDataFileMap_pTable + (hash & (PartialQuestDataFileMap_uiSize - 1));
    if (entry->next) {
      EventEntry *previous = 0;
      do {
        if (entry->quest == this) {
          EventEntry *next = entry->next;
          if (next == PartialQuestDataFileMap_pTerminator) {
            if (previous)
              previous->next = PartialQuestDataFileMap_pTerminator;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = 0;
          }
          ++PartialQuestDataFileMap_uiFree;
          break;
        }
        previous = entry;
        entry = entry->next;
      } while (entry != PartialQuestDataFileMap_pTerminator);
    }
  }
}
}   // namespace ns_TESQuest_dtor

// @f4 0x1405d4b60
namespace ns_TESQuest_Load {
class BGSLocAlias;
class BGSQuestObjective;
class BGSRefAlias;
class BGSRefCollectionAlias;
class BSFixedString;
class MemoryManager;
class TESCondition;
class TESFile;
class TESForm;
class TESFullName;
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
class TESQuestTarget;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize, fileSize, fileOffset;
};
extern int TESFile_GetTESForm(TESFile *self);
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern void TESQuest_SetOffsetForFile(TESQuest *self, class TESFile *apFile,
                          unsigned int aOffset);
extern int TESFile_GetTESChunk(TESFile *self);
extern void *operator_new(unsigned __int64 aSize);
extern bool TESQuestStageItem_Load(TESQuestStageItem *self, class TESFile *apFile);
extern void TESQuestStage_AddStageItem(TESQuestStage *self, class TESQuestStageItem *apItem);
extern bool TESFile_GetChunkData_void_u_int(TESFile *self, void *apData, unsigned int auiMaxSize);
extern unsigned int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias(void *self, class BGSLocAlias *aP0);
extern unsigned int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias(void *self, class BGSRefCollectionAlias *aP0);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment, bool abAlignmentRequired);
extern unsigned int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias(void *self, class BGSRefAlias *aP0);
extern void TESQuestStage_Load(TESQuestStage *self, class TESFile *apFile);
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);
extern class BSFixedString &BSFixedString_operator_shl(BSFixedString *self,
                                          char const *apString);
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile);
extern void TESCondition_Load(TESCondition *self, class TESFile *apFile);
extern void TESQuestTarget_Load(TESQuestTarget *self, class TESFile *apFile);
extern void TESQuest_AddObjectiveSorted(TESQuest *self, class BGSQuestObjective *apObjective);
extern void BGSQuestObjective_AddTarget(BGSQuestObjective *self,
                          class TESQuestTarget *apTarget);
extern bool TESFile_NextChunk(TESFile *self);
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile);
extern void BGSQuestObjective_Load(BGSQuestObjective *self, class TESFile *apFile);
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile);
extern void TESFullName_LoadFullNameChunk(class TESFullName *apFullName, class TESFile *apFile);
extern void TESQuestStageItem_LoadLogEntry(TESQuestStageItem *self, class TESFile &arFile);
class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *);
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *);
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *);
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate();
  char formData[0x18];
};

class TESQuest;
class TESFullName {
public:
  void *methods;
  void *localizedName;
};
class BGSStoryManagerTreeForm : public TESForm {
  char treeState[8];
};
class TESCondition {
public:
  void *head;
};
class BSFixedString {
public:
  const char *data;
};
class TESQuestTarget {
public:
  unsigned flags;
  TESCondition objConditions;
  char targetData[0x38 - 0x10];
  TESQuestTarget();
};
class BGSQuestObjective {
public:
  void *strDisplayText;
  TESQuest *pOwnerQuest;
  char objectiveData[0x28 - 0x10];
  BGSQuestObjective();
};
class TESQuestStageItem {
public:
  TESCondition objConditions;
  void *m_pNextQuest;
  unsigned LogEntry;
  unsigned char m_Data, ucIndex;
  bool m_bHasLogEntry;
  char itemState[0x28 - 0x17];
  TESQuestStageItem();
};
class TESQuestStage {
public:
  char stageData[32];
  TESQuestStage();
};
class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  virtual void Load(TESFile *);
};
class BGSRefAlias : public BGSBaseAlias {
public:
  char aliasState[0x48 - 8];
  BGSRefAlias(TESQuest *, unsigned);
};
extern BGSRefCollectionAlias *BGSRefCollectionAlias_ctor_TESQuest_u_int(BGSRefCollectionAlias *, TESQuest *,
                                            unsigned);
class BGSRefCollectionAlias : public BGSBaseAlias {
public:
  char aliasState[0x50 - 8];
  BGSRefCollectionAlias(TESQuest *, unsigned);
};
class BGSLocAlias : public BGSBaseAlias {
public:
  char aliasState[0x60 - 8];
  BGSLocAlias(TESQuest *, unsigned);
};
class TESGlobal;
class BGSLocation;
struct ArrayAllocation {
  const void *methods;
  BSTArrayHeapAllocator *allocator;
};
extern const void *const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *const BSTArrayBase_IAllocatorFunctor_vftable[];
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
template <class T> struct BSTArray : public BSTArrayHeapAllocator {
  BSTArrayBase base;

  void Add(T value, bool checkIndex) {
    ArrayAllocation f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = BSTArrayBase_AddUninitialized(&base, &f, capacity, sizeof(T));
    f.methods = BSTArrayBase_IAllocatorFunctor_vftable;
    if (!checkIndex || i != ~0u)
      new (static_cast<T *>(data) + i) T(value);
  }
};
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  char instanceData[0x70 - 0x38];
  BSTArray<BGSBaseAlias *> pAliasesA;
  char aliasesState[0xd8 - 0x88];
  BGSLocation *pNonDormantLocation;
  TESGlobal *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  struct QuestData {
    float delay;
    unsigned short flags;
    unsigned char priority, type;
  } data;
  unsigned uiEventID;
  BSTArray<TESQuestStage *> m_listStages;
  char stageState[0x198 - 0x118];
  TESCondition StoryManagerConditions;
  char dialogueState[0x2a8 - 0x1a0];
  BSTArray<TESGlobal *> *pTextGlobalA;
  TESCondition *GetConditions() {
    typedef TESCondition *(*Fn)(TESQuest *);
    return (*reinterpret_cast<Fn **>(this))[0x260 / 8](this);
  }
  virtual bool Load(TESFile *);
};
struct QuestMapEntry {
  TESQuest *key;
  void *value;
  QuestMapEntry *next;
};
extern QuestMapEntry *PartialQuestDataFileMap_pTable;
extern QuestMapEntry *PartialQuestDataFileMap_pTerminator;
extern unsigned PartialQuestDataFileMap_uiSize, PartialQuestDataFileMap_uiFree;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// src: PC_PDB_2019 0x1405d4b60
bool TESQuest::Load(TESFile *apFile) {
  if (static_cast<unsigned char>(TESFile_GetTESForm(apFile)) != 80)
    return false;
  TESQuestStage *stage = 0;
  TESQuestStageItem *item = 0;
  BGSQuestObjective *objective = 0;
  TESQuestTarget *target = 0;
  bool story = false;
  TESForm_LoadForm(this, apFile);
  TESForm_SetInitialized(this, false);
  MemoryContext questContext(0x62);
  bool persistent = (data.flags & 0x8000) != 0;
  unsigned char itemIndex = 0;
  TESQuest_SetOffsetForFile(this, apFile, apFile->fileOffset);
  if (PartialQuestDataFileMap_pTable) {
    unsigned index =
        static_cast<unsigned>(reinterpret_cast<size_t>(this) >> 3) &
        (PartialQuestDataFileMap_uiSize - 1);
    QuestMapEntry *entry = PartialQuestDataFileMap_pTable + index;
    if (entry->next) {
      QuestMapEntry *prev = 0;
      do {
        if (entry->key == this) {
          QuestMapEntry *next = entry->next;
          if (next == PartialQuestDataFileMap_pTerminator) {
            if (prev)
              prev->next = PartialQuestDataFileMap_pTerminator;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = 0;
          }
          ++PartialQuestDataFileMap_uiFree;
          break;
        }
        prev = entry;
        entry = entry->next;
      } while (entry != PartialQuestDataFileMap_pTerminator);
    }
  }
  while (int chunk = TESFile_GetTESChunk(apFile)) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext editorContext(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_void_u_int(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'LMBO':
    case 'ETBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, apFile);
      break;
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(this, apFile);
      break;

    case 'ATAD': {
      struct OldData {
        unsigned char flags, priority;
        float delay;
        unsigned type;
      } olddata;
      olddata.flags = 0;
      olddata.priority = 0;
      olddata.delay = 0;
      olddata.type = 0;
      TESFile_GetChunkData_void_u_int(apFile, &olddata, sizeof(olddata));
      data.delay = olddata.delay;
      data.flags = olddata.flags;
      data.priority = olddata.priority;
      data.type = olddata.type;
      break;
    }
    case 'MAND': {
      struct PersistData {
        unsigned short flags;
        unsigned char priority, reserved;
        float delay;
        unsigned char type;
        unsigned char padding[3];
      } persistData;
      TESFile_GetChunkData_void_u_int(apFile, &persistData, sizeof(persistData));
      data.flags = persistData.flags;
      data.delay = persistData.delay;
      data.priority = persistData.priority;
      data.type = persistData.type;
      break;
    }
    case 'MANE':
      TESFile_GetChunkData_void_u_int(apFile, &uiEventID, 4);
      break;
    case 'MANF': {
      unsigned uiflags = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uiflags, 4);
      break;
    }
    case 'MANL': {
      unsigned uitempint = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4);
      pNonDormantLocation =
          reinterpret_cast<BGSLocation *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'MANX': {
      unsigned uitempint = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uitempint, 4);
      pQuestCompleteXPGlobal =
          reinterpret_cast<TESGlobal *>(static_cast<size_t>(uitempint));
      break;
    }
    case 'MANS': {
      char cfile[260];
      TESFile_GetChunkData_void_u_int(apFile, cfile, sizeof(cfile));
      BSFixedString_operator_shl(&cSWFFile, cfile);
      break;
    }
    case 'TXEN':
      story = true;
      break;
    case 'ADTC':
      if (item)
        TESCondition_Load(&item->objConditions, apFile);
      else if (target)
        TESCondition_Load(&target->objConditions, apFile);
      else if (story)
        TESCondition_Load(&StoryManagerConditions, apFile);
      else
        TESCondition_Load(GetConditions(), apFile);
      break;
    case 'LGTQ': {
      unsigned uiglobid = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uiglobid, 4);
      if (uiglobid) {
        if (!pTextGlobalA) {
          void *storage = operator_new(sizeof(BSTArray<TESGlobal *>));
          BSTArray<TESGlobal *> *globals;
          if (storage) {
            globals = static_cast<BSTArray<TESGlobal *> *>(storage);
            BSTArrayHeapAllocator_ctor(globals);
            BSTArrayBase_ctor(&globals->base);
          } else
            globals = 0;
          pTextGlobalA = globals;
        }
        pTextGlobalA->Add(
            reinterpret_cast<TESGlobal *>(static_cast<size_t>(uiglobid)),
            false);
      }
      break;
    }
    case 'MANC':
      if (item) {
        TESQuestStageItem_LoadLogEntry(item, *apFile);
        item->m_bHasLogEntry = true;
      }
      break;
    case 'JBOQ': {
      void *storage = operator_new(sizeof(BGSQuestObjective));
      objective = storage ? new (storage) BGSQuestObjective : 0;
      BGSQuestObjective_Load(objective, apFile);
      objective->pOwnerQuest = this;
      TESQuest_AddObjectiveSorted(this, objective);
      break;
    }
    case 'ATSQ': {
      stage = 0;
      item = 0;
      void *storage = operator_new(sizeof(TESQuestTarget));
      target = storage ? new (storage) TESQuestTarget : 0;
      TESQuestTarget_Load(target, apFile);
      if (!objective) {
        storage = operator_new(sizeof(BGSQuestObjective));
        objective = storage ? new (storage) BGSQuestObjective : 0;
        objective->pOwnerQuest = this;
        TESQuest_AddObjectiveSorted(this, objective);
      }
      BGSQuestObjective_AddTarget(objective, target);
      break;
    }
    case 'XDNI': {
      void *storage = operator_new(sizeof(TESQuestStage));
      stage = storage ? new (storage) TESQuestStage : 0;
      TESQuestStage_Load(stage, apFile);
      m_listStages.Add(stage, true);
      itemIndex = 0;
      break;
    }
    case 'TDSQ':
      if (stage) {
        void *storage = operator_new(sizeof(TESQuestStageItem));
        item = storage ? new (storage) TESQuestStageItem : 0;
        TESQuestStageItem_Load(item, apFile);
        item->ucIndex = itemIndex++;
        TESQuestStage_AddStageItem(stage, item);
      }
      continue;
    case 'ADCS':
    case 'DSLS':
    case 'RHCS':
    case 'MANQ':
    case 'ORCS':
    case 'RVCS':
    case 'VRCS':
    case 'XTCS':
      if (item) {
        TESQuestStageItem_Load(item, apFile);
        continue;
      }
      break;
    case 'TSLA': {
      unsigned uiID = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uiID, 4);
      if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
      void *storage =
          MemoryManager_Allocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer),
                        sizeof(BGSRefAlias), 0, false);
      BGSRefAlias *alias = storage ? new (storage) BGSRefAlias(this, uiID) : 0;
      BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    case 'SCLA': {
      unsigned uiID = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uiID, 4);
      void *storage = operator_new(sizeof(BGSRefCollectionAlias));
      BGSRefCollectionAlias *alias =
          storage ? BGSRefCollectionAlias_ctor_TESQuest_u_int(static_cast<BGSRefCollectionAlias *>(storage),
                                  this, uiID)
                  : 0;
      BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    case 'SLLA': {
      unsigned uiID = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uiID, 4);
      void *storage = operator_new(sizeof(BGSLocAlias));
      BGSLocAlias *alias = storage ? new (storage) BGSLocAlias(this, uiID) : 0;
      BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias(&pAliasesA, alias);
      alias->Load(apFile);
      break;
    }
    }
    if (!TESFile_NextChunk(apFile))
      break;
  }
  if (persistent)
    data.flags |= 0x8000;
  else
    data.flags &= 0x7fff;
  return true;
}
}   // namespace ns_TESQuest_Load

// @f4 0x1405d67d0
namespace ns_TESQuest_CalcKeepInstance {
class BGSQuestObjective;
class TESQuestStage {
public:
    char pad[0x1a];
    unsigned char cFlags;
};

class BGSInstancedQuestObjective {
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arOtherObj) const;
    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
};

class IterBase {
public:
    ~IterBase() {}
};

template <class T>
struct BSTIter : IterBase {
    T* ptr;
    BSTIter(T* p) : ptr(p) {}
    T& operator*() const { return *ptr; }
    BSTIter& operator++() { ++ptr; return *this; }
    bool operator!=(const BSTIter& o) const { return ptr != o.ptr; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline BSTIter<T> begin() { if (!size) return BSTIter<T>(0); return BSTIter<T>(static_cast<T*>(data)); }
    __forceinline BSTIter<T> end() { if (!size) return BSTIter<T>(0); return BSTIter<T>(static_cast<T*>(data) + size); }
    __forceinline int Find(const T& arItem) const {
        int index = -1;
        unsigned int uiSize = size;
        for (unsigned int i = 0; i < uiSize && index == -1; ++i)
            if (static_cast<T*>(data)[i] == arItem)
                index = i;
        return index;
    }
};

class PlayerCharacter {
public:
    char pad[0x7d8];
    BSTArray<BGSInstancedQuestObjective> objectives;
};
extern PlayerCharacter* pPlayer_2;

struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short sFlags;
    char cPriority;
    char cType;
};

class TESQuest {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void AddChange(unsigned int auiChangeFlags);

    bool GetKeepInstance() const { return (data.sFlags >> 13) & 1; }
    void SetKeepInstance() {
        if (!GetKeepInstance()) {
            data.sFlags |= 0x2000;
            AddChange(2);
        }
    }
    void CalcKeepInstance();

    char pad08[0x50 - 8];
    unsigned int uiCurrentInstanceID;
    char pad54[0xf0 - 0x54];
    QUEST_DATA data;
    char padf8[0x100 - 0xf8];
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
};

// src: PC_PDB_2019 0x1405d67d0
void TESQuest::CalcKeepInstance()
{
    if (GetKeepInstance())
        return;
    bool bKeep = false;
    for (BSTIter<BGSQuestObjective*> it = m_listObjectives.begin(); it != m_listObjectives.end() && !bKeep; ++it) {
        BGSInstancedQuestObjective objInst(*it, uiCurrentInstanceID);
        bKeep = pPlayer_2->objectives.Find(objInst) != -1;
    }
    if (!bKeep) {
        for (BSTIter<TESQuestStage*> it = m_listStages.begin(); it != m_listStages.end() && !bKeep; ++it)
            bKeep = ((*it)->cFlags & 8) && ((*it)->cFlags & 1);
    }
    if (bKeep)
        SetKeepInstance();
}
}   // namespace ns_TESQuest_CalcKeepInstance

// @f4 0x1405d6dc0
namespace ns_TESQuest_GetStageIndexForStageItem {
struct ItemForm
{
    uint8_t unk00[0x15];
    uint8_t kind;  // 15
};

struct ItemEntry
{
    uint8_t unk00[0x18];
    uint16_t id;  // 18

    ItemForm* TESQuestStage_GetStageItem(uint8_t kind);
};

struct ItemEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        ItemEntry** ptr;

        iterator(ItemEntry** p) : ptr(p) {}
        ~iterator() {}
        ItemEntry*& operator*() const { return *ptr; }
        iterator& operator++()
        {
            ++ptr;
            return *this;
        }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<ItemEntry**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<ItemEntry**>(data) + size); }
};

struct ItemOwner
{
    uint8_t unk00[0x100];
    ItemEntryArray entries;  // 100

    uint16_t TESQuest_GetStageIndexForStageItem(ItemForm* form);
};

// Returns the id of the first entry that resolves to the form, or 0.
uint16_t ItemOwner::TESQuest_GetStageIndexForStageItem(ItemForm* form)
{
    bool found = false;
    uint16_t result = 0;
    for (ItemEntryArray::iterator it = entries.begin(); it != entries.end() && !found; ++it)
    {
        if (*it && form == (*it)->TESQuestStage_GetStageItem(form->kind))
        {
            found = true;
            result = (*it)->id;
        }
    }
    return result;
}
}   // namespace ns_TESQuest_GetStageIndexForStageItem

// @f4 0x1405d9090
namespace ns_TESQuest_Revert {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
static __forceinline void FreeBlock(void *p) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  MemoryManager_Instance_cbuffer.Deallocate(p, false);
}

class BGSLoadFormBuffer {
public:
  char pad[0x44];
  unsigned flags;
  bool Test(unsigned bit) const { return (flags >> bit) & 1; }
};

struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  void LockForWrite();
  void UnlockWrite();
};
struct WriteLock {
  BSReadWriteLock *lock;
  explicit WriteLock(BSReadWriteLock *l) : lock(l) { lock->LockForWrite(); }
  ~WriteLock() {
    if (lock)
      lock->UnlockWrite();
  }
};

class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *ptr;
  BSTArrayIterator(T *p) : ptr(p) {}
  T &operator*() const { return *ptr; }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(T *o) const { return ptr != o; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  T *items() const { return static_cast<T *>(data); }
  iterator begin() const {
    if (!size)
      return iterator(0);
    return iterator(items());
  }
  T *end() const {
    if (!size)
      return 0;
    return items() + size;
  }
  void clear() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};

class TESQuestStage {
public:
  char pad[0x1a];
  unsigned char flags;
};
class BGSQuestObjective {
public:
  char pad[0x1f];
  bool flag;
};
class BGSQuestInstanceText;
extern void BGSQuestInstanceText_dtor(BGSQuestInstanceText *);

class BGSStoryEvent {
public:
  static void operator delete(void *p) { FreeBlock(p); }
};

class IOTask {
public:
  virtual ~IOTask();
  char pad[0x28];
  long refCount;
};
class QueuedPromoteQuestTask : public IOTask {};
class IOManager;
extern IOManager *pIOManager_2;
extern void IOManager_CancelTask(IOManager *self, IOTask *apTask, void *apTaskOwner);

class BGSLocation;
struct LocEntry {
  unsigned key;
  BGSLocation *value;
  LocEntry *next;
};
extern void BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(unsigned const &, BGSLocation *const &);
struct LocMap {
  unsigned long long allocatorState;
  unsigned state, capacity;
  unsigned long long freeSlots;
  LocEntry *sentinel;
  void *allocator;
  LocEntry *entries;
  __forceinline void clear() {
    if (entries) {
      LocEntry *e = entries;
      for (unsigned remaining = capacity; remaining--; ++e) {
        if (e->next) {
          BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(e->key, e->value);
          e->next = 0;
        }
      }
      FreeBlock(entries);
      entries = 0;
    }
    capacity = 0;
    freeSlots = 0;
  }
};

class BSTSmallArrayHeapAllocatorCore {
public:
  void Deallocate();
};
struct HandleList : BSTSmallArrayHeapAllocatorCore {
  unsigned capacity, pad;
  union {
    unsigned local[2];
    unsigned *heap;
  };
  unsigned size, pad2;
  unsigned *items() { return (capacity & 0x80000000) ? local : heap; }
  void clear() {
    if (items()) {
      Deallocate();
      size = 0;
    }
  }
};

class TESForm;
class TESQuest;
extern void TESForm_Revert(TESForm *self, BGSLoadFormBuffer *);

class TESQuest {
public:
  virtual ~TESQuest();
  virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
  char pad08[0x30];
  BSTArray<BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  char pad54[0x34];
  LocMap pAliasedLocMap;
  BSTArray<HandleList> hAliasedHandlesA;
  BSReadWriteLock AliasAccessLock;
  char padd8[0x18];
  unsigned padf0[4];
  BSTArray<TESQuestStage *> m_listStages;
  BSTArray<BGSQuestObjective *> m_listObjectives;
  char pad130[0x2b0 - 0x130];
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  char pad2b7[0x2c8 - 0x2b7];
  BGSStoryEvent *pStartEventData;
  QueuedPromoteQuestTask *spPromoteTask;
  BSTArray<unsigned> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405d9090
void TESQuest::Revert(BGSLoadFormBuffer *apLoadGameBuffer) {
  WriteLock lock(&AliasAccessLock);
  TESForm_Revert(reinterpret_cast<TESForm *>(this), apLoadGameBuffer);
  if (apLoadGameBuffer->flags & 0x80000000) {
    BSTArray<TESQuestStage *>::iterator it = m_listStages.begin();
    TESQuestStage **end = m_listStages.end();
    for (; it != end; ++it)
      (*it)->flags &= 0xfe;
    usCurrentStage = 0;
  }
  if (apLoadGameBuffer->Test(29)) {
    BSTArray<BGSQuestObjective *>::iterator it = m_listObjectives.begin();
    BGSQuestObjective **end = m_listObjectives.end();
    for (; it != end; ++it)
      (*it)->flag = false;
  }
  if (apLoadGameBuffer->Test(28)) {
    delete pStartEventData;
    pStartEventData = 0;
  }
  if (apLoadGameBuffer->Test(27)) {
    uiCurrentInstanceID = 0;
    BSTArray<BGSQuestInstanceText *>::iterator it = InstanceDataA.begin();
    BGSQuestInstanceText **end = InstanceDataA.end();
    for (; it != end; ++it) {
      BGSQuestInstanceText *instance = *it;
      if (instance) {
        BGSQuestInstanceText_dtor(instance);
        FreeBlock(instance);
      }
    }
    InstanceDataA.clear();
  }
  if (apLoadGameBuffer->Test(26))
    bAlreadyRun = false;
  if (spPromoteTask) {
    IOManager_CancelTask(pIOManager_2, spPromoteTask, 0);
    QueuedPromoteQuestTask *task = spPromoteTask;
    if (task) {
      spPromoteTask = 0;
      if (_InterlockedDecrement(&task->refCount) == 0)
        delete task;
    }
  }
  PromotedRefsArray.clear();
  pAliasedLocMap.clear();
  {
    BSTArray<HandleList>::iterator it = hAliasedHandlesA.begin();
    HandleList *end = hAliasedHandlesA.end();
    for (; it != end; ++it)
      (*it).clear();
  }
  uiTotalRefsAliased = 0;
}
}   // namespace ns_TESQuest_Revert

// @f4 0x1405daa60
namespace ns_TESQuest_ClearAliases {
class BSTArrayIteratorBase {
public:
    ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
    T* current;
    explicit BSTArrayIterator(T* p) : current(p) {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
};

template<class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* buffer() const { return static_cast<T*>(data); }
    BSTArrayIterator<T> begin() const {
        T* current = 0;
        if (size) current = buffer();
        return BSTArrayIterator<T>(current);
     }
    BSTArrayIterator<T> end() const {
        T* last = 0;
        if (size) last = buffer() + size;
        return BSTArrayIterator<T>(last);
     }
    T& operator[](unsigned index) { return buffer()[index]; }
};
class BGSLocation;
class TESQuest;
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual bool Load() = 0;
    virtual void InitItem() = 0;
    virtual const BSFixedString& QType() const = 0;
    virtual TESQuest* QExternalQuest() const = 0;
    virtual void ClearExternalQuest() = 0;
    virtual void UpdateFromExternalAlias() const = 0;
    virtual BGSBaseAlias* GetLinkedAlias() const = 0;
    BSFixedString aliasName;
    TESQuest* owningQuest;
    unsigned aliasID, flags;
    bool HasExternalLink() const { return ((flags >> 20) & 1) != 0; }
    void DetachFromAlias(BGSBaseAlias*);
    void UpdateLinkedAliases() const;
};
class BSReadWriteLock {
    unsigned writerThread, lock;
public:
    void LockForWrite();
    void UnlockWrite();
};
struct BSWriteLockGuard {
    BSReadWriteLock* lock;
    explicit BSWriteLockGuard(BSReadWriteLock* ptr) : lock(ptr) { lock->LockForWrite(); }
    ~BSWriteLockGuard() { if (lock) lock->UnlockWrite(); }
};
class IOManager;
extern IOManager* pIOManager_2;
class IOTask {
public:
    virtual ~IOTask();
    char taskState[0x28];
    volatile long refCount;
};
class IOManager { public: void CancelTask(IOTask*, void*); };
struct HandleArray {
    unsigned capacity;
    union { unsigned local; unsigned* heap; };
    BSTArrayBase items;
    unsigned* buffer() { return capacity & 0x80000000 ? &local : heap; }
    void eraseFirst() {
        unsigned remaining = items.size - 1;
        unsigned count = remaining < 1 ? remaining : 1;
        unsigned source = items.size - count;
        items.MoveItems(buffer(), 0, source, count, sizeof(unsigned));
        --items.size;
    }
};
struct LocationEntry {
    unsigned key;
    BGSLocation* value;
    LocationEntry* next;
};
extern void BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(unsigned const&, BGSLocation* const&);
struct LocationMap {
    char metadata[12];
    unsigned capacity;
    unsigned freeCount, freeOffset;
    char allocator[16];
    LocationEntry* entries;
    __forceinline void clear() {
        if (entries) {
            LocationEntry* entry = entries;
            for (unsigned left = capacity; left--; ++entry) {
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(entry->key, entry->value);
                    entry->next = 0;
                }
            }
            LocationEntry* storage = entries;
            MemoryManager::Instance().Deallocate(storage, false);
            entries = 0;
            capacity = 0;
        } else {
            capacity = 0;
        }

        freeCount = 0;
        freeOffset = 0;
    }
};
struct RefPromoteAutoLock { RefPromoteAutoLock(); ~RefPromoteAutoLock(); };
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(RefPromoteAutoLock*);
extern void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(RefPromoteAutoLock*);
inline RefPromoteAutoLock::RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(this); }
inline RefPromoteAutoLock::~RefPromoteAutoLock() { BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(this); }
extern BSFixedString BGSRefAlias_Type, BGSRefAlias_CollType;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    unsigned value;
};
template<class T, class H> class BSPointerHandle : public H {
public:
    explicit BSPointerHandle(unsigned ref) { value = ref; }
    BSPointerHandle(const BSPointerHandle& ref) { value = ref.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
class BGSRefAlias : public BGSBaseAlias {
public:
    void RemoveFromRef(RefHandle) const;
};
class BGSDynamicPersistenceManager;
extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS;
extern void BGSDynamicPersistenceManager_DemoteReferences(BGSDynamicPersistenceManager*, const BSTArray<unsigned>*, TESForm*);
class TESQuest : public TESForm {
public:
    char instanceAndFileData[0x50];
    BSTArray<BGSBaseAlias*> pAliasesA;
    LocationMap pAliasedLocMap;
    BSTArray<HandleArray> hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    char questData[0x1d8];
    unsigned uiTotalRefsAliased;
    char stageAndEditorID[0x14];
    const class BGSStoryEvent* pStartEventData;
    IOTask* spPromoteTask;
    BSTArray<unsigned> PromotedRefsArray;
    void ReserveAliasedForms(bool) const;
    void ClearAliases();
};

// src: PC_PDB_2019 0x1405daa60
void TESQuest::ClearAliases() {
    RefPromoteAutoLock promotelocker;
    {
        BSWriteLockGuard guard(&AliasAccessLock);
        ReserveAliasedForms(false);
        if (spPromoteTask) {
            pIOManager_2->CancelTask(spPromoteTask, 0);
            IOTask* task = spPromoteTask;
            if (task) {
                spPromoteTask = 0;
                if (!_InterlockedDecrement(&task->refCount))
                    delete task;
            }
        }
        for (unsigned i = 0; i < pAliasesA.size; ++i) {
            BGSBaseAlias* alias = pAliasesA[i];
            if (alias && (alias->QType().pData == BGSRefAlias_Type.pData ||
                          alias->QType().pData == BGSRefAlias_CollType.pData)) {
                while (hAliasedHandlesA[i].items.size) {
                    RefHandle ref(hAliasedHandlesA[i].buffer()[0]);
                    hAliasedHandlesA[i].eraseFirst();
                    --uiTotalRefsAliased;
                    if (ref.value != BSUntypedPointerHandle_21_5_hNull)
                        static_cast<BGSRefAlias*>(alias)->RemoveFromRef(ref);
                }
            }
        }
        if (PromotedRefsArray.size) {
            BGSDynamicPersistenceManager_DemoteReferences(BSTSingletonExplicit_pInstanceS, &PromotedRefsArray, this);
            if (PromotedRefsArray.data) {
                PromotedRefsArray.Deallocate();
                PromotedRefsArray.size = 0;
            }
        }

        pAliasedLocMap.clear();
        void* eventData = const_cast<BGSStoryEvent*>(pStartEventData);
        MemoryManager::Instance().Deallocate(eventData, false);
        pStartEventData = 0;
        RemoveChange(0x10000000);
        for (auto alias : pAliasesA) {
            if (alias) {
                if (alias->HasExternalLink()) {
                    BGSBaseAlias* linked = alias->GetLinkedAlias();
                    if (linked)
                        alias->DetachFromAlias(linked);
                }
                alias->UpdateLinkedAliases();
            }
        }
    }
}
}   // namespace ns_TESQuest_ClearAliases

// @f4 0x1405dadd0
namespace ns_TESQuest_ClearPartialAliasFill {
class BGSLocation;
class BGSStoryEvent;
class TESObjectREFR;

// A read/write lock (private copy of the flag-only BSReadWriteLock.h with the two members called here).
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

// Holds a lock for writing for its scope.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// ---- BSTHashMap (the scatter table family; KillTable from the verified Clear of BGSScene::KillSDM 0x14058a7e0) ----
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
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

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true);

private:
    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        typename Traits::entry_type* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// BSTScatterTableKernel<...unsigned int, BGSLocation*...>::NoOpFunctor (0x14049d660): its decorated name is not in the
// shared symbol map, so the location map's Clear passes it under its address name
void BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation(const unsigned int& arKey, BGSLocation* const& arValue);

typedef BSTScatterTableTraits<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, BGSLocation*, BSTScatterTableDefaultKVStorage> >, 8>
    AliasedLocTraits;

template <>
inline void BSTScatterTableBase<AliasedLocTraits>::Clear(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel_NoOpFunctor_u_int_BGSLocation, abFreeMemory);
}

// ---- BSTSmallArray / BSTArray (the iterator recipe) ----
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();   // 0x141b11be0

    unsigned int uiCapacity : 31;   // 0x00
    unsigned int bLocal : 1;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() const { return bLocal ? const_cast<char*>(cLocalBuffer) : pHeapBuffer; }

    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[BUFFER_SIZE];
    };   // 0x08
};

template <class T, unsigned int COUNT>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray::Clear(bool), kept copies e.g. 0x141439fc0)
    void Clear(bool abFreeMemory = true)
    {
        if (this->QBuffer())
        {
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle<TESObjectREFR>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// The visitor TESQuest::ClearPartialAliasFill runs over its aliased references.  src: PC_PDB_2019
// (<lambda_70f841fb9da9444230baebd0b11ce1ca>, ForEachAliasedRef's functor; it captures nothing)
struct lambda_70f841fb9da9444230baebd0b11ce1ca
{
    // Q14: a lambda's closure has a constructor; built through it the empty temporary stores nothing (a value-initialized
    // POD struct would store a zero byte), and being a temporary it lets the unlock at the end become a tail call
    lambda_70f841fb9da9444230baebd0b11ce1ca() {}
};

// src: PC_PDB_2019 (TESQuest, 752 bytes): the members this function uses, at their PDB offsets
class TESQuest
{
public:
    void ClearPartialAliasFill();

    template <class F>
    void ForEachAliasedRef(const F& aFunctor) const;   // ForEachAliasedRef<lambda_70f841fb...> 0x1405e8d10

    char pad000[0x88];
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;                                                       // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;          // 0xb8
    BSReadWriteLock AliasAccessLock;                                                                            // 0xd0
    char pad0d8[0x2b0 - 0xd8];
    unsigned int uiTotalRefsAliased;                                                                            // 0x2b0
    unsigned short usCurrentStage;                                                                              // 0x2b4
    bool bAlreadyRun;                                                                                           // 0x2b6
    char pad2b7[0x2c8 - 0x2b7];
    const BGSStoryEvent* pStartEventData;                                                                       // 0x2c8
};

// src: PC_PDB_2019 0x1405dadd0
void TESQuest::ClearPartialAliasFill()
{
    BSAutoWriteLock kLock(&AliasAccessLock);
    ForEachAliasedRef(lambda_70f841fb9da9444230baebd0b11ce1ca());
    pAliasedLocMap.Clear();
    for (BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator>::iterator it = hAliasedHandlesA.begin(), itEnd = hAliasedHandlesA.end(); it != itEnd; ++it)
        (*it).Clear();
    uiTotalRefsAliased = 0;
    pStartEventData = 0;
}
}   // namespace ns_TESQuest_ClearPartialAliasFill

// @f4 0x1405daf40
namespace ns_TESQuest_ClearRefAlias {
// src: modding community
struct BSReadWriteLock {
    void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// Holds a write lock for a scope.  src: modding community (BSAutoWriteLock)
struct BSAutoWriteLock {
    explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

class GlobalLock {
public:
    GlobalLock();

    uint8_t unk00;
};

void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(GlobalLock* lock);

class RegisteredObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void** GetOwner();
};

extern void* BGSRefAlias_CollType;

struct ObjectRegistry {
    void TESQuest_ClearRefAlias(RegisteredObject* object);
    uint32_t TESQuest_GetAliasIndex_BGSBaseAlias(RegisteredObject* object);
    void TESQuest_ClearAliasAtIndex(uint32_t index);

    uint8_t unk000[0xd0];
    BSReadWriteLock lock;
};

// Unregisters the object unless it belongs to the global owner.
void ObjectRegistry::TESQuest_ClearRefAlias(RegisteredObject* object) {
    if (!object) {
        return;
    }
    if (*object->GetOwner() == BGSRefAlias_CollType) {
        return;
    }
    GlobalLock globalLock;
    {
        BSAutoWriteLock guard(&lock);
        uint32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(object);
        if (index != 0xffffffff) {
            TESQuest_ClearAliasAtIndex(index);
        }
    }
    BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&globalLock);
}
}   // namespace ns_TESQuest_ClearRefAlias

// @f4 0x1405db3c0
namespace ns_TESQuest_AddRefToCollectionAlias {
class GlobalLock {
public:
    GlobalLock();
};

void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(GlobalLock* lock);

class BSReadWriteLock {
public:
    void UnlockWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock {
    __forceinline explicit BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) {
        BSReadWriteLock_LockForWrite(lock);
    }
    __forceinline ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }

    BSReadWriteLock* lock;
};

struct Actor;
struct Package;
void TESObjectREFR_GetHandle(Package* package, uint32_t* id);
void BGSBaseAlias_UpdateLinkedAliases(Actor* actor);

struct PackageRegistry {
    void TESQuest_AddRefToCollectionAlias(Actor* actor, Package* package);
    int32_t TESQuest_GetAliasIndex_BGSBaseAlias(Actor* actor);
    bool TESQuest_AddUniqueAliasedRefAt(int32_t index, const uint32_t* id);
    void TESQuest_AddAliasToRef(Actor* actor, Package* package);

    uint8_t unk00[0xd0];
    BSReadWriteLock lock;
};

// Re-registers the actor's package when its slot accepts the package ID.
void PackageRegistry::TESQuest_AddRefToCollectionAlias(Actor* actor, Package* package) {
    GlobalLock global;
    {
        BSAutoWriteLock locker(&lock);
        int32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(actor);
        if (index != -1) {
            uint32_t id;
            TESObjectREFR_GetHandle(package, &id);
            uint32_t key = id;
            if (TESQuest_AddUniqueAliasedRefAt(index, &key)) {
                TESQuest_AddAliasToRef(actor, package);
            }
        }
        BGSBaseAlias_UpdateLinkedAliases(actor);
    }
    BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&global);
}
}   // namespace ns_TESQuest_AddRefToCollectionAlias

// @f4 0x1405db540
namespace ns_TESQuest_GetRefCollectionCount {
// Read/write lock guarding the quest's alias tables.  // src: PDB 1.10.155
struct BSReadWriteLock {
    uint32_t writerThread;
    uint32_t lock;
};

// One aliased ref collection: a small array of object handles (24 bytes).  // src: PDB 1.10.155
struct RefCollectionEntry {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t iSize;
    uint32_t pad14;
};

// Array of ref collections indexed by alias index.  // src: PDB 1.10.155
struct RefCollectionArray {
    RefCollectionEntry* pBuffer;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t iSize;
    uint32_t pad14;
};

class BGSRefCollectionAlias;
class TESQuest;

// BSReadWriteLock::LockForRead
void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
// BSReadWriteLock::UnlockRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
// TESQuest::GetAliasIndex  // src: PDB 1.10.155
unsigned int TESQuest_GetAliasIndex_BGSBaseAlias(TESQuest* quest, const BGSRefCollectionAlias* alias);

// Scoped read lock on a BSReadWriteLock.
struct AliasReadLock {
    AliasReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~AliasReadLock()
    {
        if (lock != nullptr) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

class TESQuest {
public:
    // TESQuest::GetRefCollectionCount  // src: PDB 1.10.155
    unsigned int GetRefCollectionCount(const BGSRefCollectionAlias* arAlias);

private:
    char pad0[0xb8];
    RefCollectionArray hAliasedHandlesA;  // src: PDB 1.10.155
    BSReadWriteLock AliasAccessLock;      // src: PDB 1.10.155
};

unsigned int TESQuest::GetRefCollectionCount(const BGSRefCollectionAlias* arAlias)
{
    AliasReadLock lock(&this->AliasAccessLock);
    unsigned int aliasIndex = TESQuest_GetAliasIndex_BGSBaseAlias(this, arAlias);
    unsigned int count;
    if (aliasIndex == -1) {
        count = 0;
    } else {
        count = this->hAliasedHandlesA.pBuffer[aliasIndex].iSize;
    }
    return count;
}
}   // namespace ns_TESQuest_GetRefCollectionCount

// @f4 0x1405db5b0
namespace ns_TESQuest_GetAtRefCollection {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    volatile unsigned int uiWriterThread;
    volatile unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    H kHandle;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arpSmartPointer);
};

template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity;
    union
    {
        T* pHeap;
        char cLocal[sizeof(T) * N];
    };
    T* GetBuffer() { return (uiCapacity & 0x80000000) ? (T*)cLocal : pHeap; }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int i) { return ((T*)data)[i]; }
};

class BGSBaseAlias;
class BGSRefAlias;
class BGSRefCollectionAlias;

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class TESQuest
{
public:
    void GetAtRefCollection(const BGSRefCollectionAlias& arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR>& arpOutRef);
private:
    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;
public:
    char pad00[0xb8];
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
};

// src: PC_PDB_2019 0x1405db5b0
void TESQuest::GetAtRefCollection(const BGSRefCollectionAlias& arAlias, unsigned int auiIndex, NiPointer<TESObjectREFR>& arpOutRef)
{
    BSAutoReadLock lock(&AliasAccessLock);
    arpOutRef = 0;
    unsigned int uiIndex = GetAliasIndex((const BGSBaseAlias&)arAlias);
    if (uiIndex != 0xFFFFFFFF)
    {
        BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& handles = hAliasedHandlesA[uiIndex];
        BSPointerHandle<TESObjectREFR> hRef = handles.GetSize() > auiIndex ? handles.GetBuffer()[auiIndex] : BSUntypedPointerHandle_21_5_hNull;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, arpOutRef);
    }
}
}   // namespace ns_TESQuest_GetAtRefCollection

// @f4 0x1405db890
namespace ns_TESQuest_ForceLocIntoAlias {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a130
// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline void SetAtVal(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class BGSLocation {
public:
    uint8_t unk00[0x14];
    uint32_t uiFormID;
};

class TESQuest;

class BGSBaseAlias {
public:
    struct ClassInfo {
        const void* pType;
    };

    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual ClassInfo* GetType() const;

    bool TestBoolFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    void UpdateLinkedAliases() const;

    uint8_t unk08[0x14];
    uint32_t uiFlags;
};

class BGSLocAlias : public BGSBaseAlias {
};

class BGSQuestInstanceText {
public:
    void UpdateValueForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);
};

extern BGSBaseAlias* TESQuest_pPlayerDefaultAlias;
extern const void* BGSLocAlias_Type;
extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TESQuest_ReservedFormMap;

class TESQuest {
public:
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLoc);

private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;
    void OnLocAliasRemoved(BGSLocation* apLoc, const BGSLocAlias& arAlias);

public:
    BGSQuestInstanceText* GetInstanceData(unsigned int auiInstanceID);
    void ClearCachedTextDataOnAliases();

    uint8_t unk00[0x50];
    unsigned int uiCurrentInstanceID;
    uint8_t unk54[0x1c];
    BGSBaseAlias** pAliasesA;
    uint8_t unk78[0x10];
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    uint8_t unkB8[0x18];
    BSReadWriteLock AliasAccessLock;
};

// src: PC_PDB_2019 0x1405db890
void TESQuest::ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLoc)
{
    BGSBaseAlias* pAlias = 0;
    if (auiAliasID == 0xFFFFFFFE)
        pAlias = TESQuest_pPlayerDefaultAlias;
    else {
        unsigned int uiIndex = GetAliasIndex(auiAliasID);
        if (uiIndex != 0xFFFFFFFF)
            pAlias = pAliasesA[uiIndex];
    }
    unsigned int uicount = 0;
    if (pAlias && pAlias->GetType()->pType == BGSLocAlias_Type && apLoc) {
        BSAutoWriteLock kLock(AliasAccessLock);
        BGSLocation* pOldLoc = 0;
        pAliasedLocMap.RemoveAt(auiAliasID, pOldLoc);
        OnLocAliasRemoved(pOldLoc, *static_cast<BGSLocAlias*>(pAlias));
        pAliasedLocMap.SetAt(auiAliasID, apLoc);
        if (pAlias->TestBoolFlag(0)) {
            TESQuest_ReservedFormMap.GetAt(apLoc->uiFormID, uicount);
            ++uicount;
            TESQuest_ReservedFormMap.SetAtVal(apLoc->uiFormID, uicount);
        }
        if (pAlias->TestBoolFlag(8)) {
            BGSQuestInstanceText* pInstance = GetInstanceData(uiCurrentInstanceID);
            if (pInstance) {
                pInstance->UpdateValueForAlias(pAlias, this);
                ClearCachedTextDataOnAliases();
            }
        }
        pAlias->UpdateLinkedAliases();
    }
}
}   // namespace ns_TESQuest_ForceLocIntoAlias

// @f4 0x1405dbf30
namespace ns_TESQuest_ReserveAliasedForms {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    template <class T>
    bool GetAndRemoveAt(Entry* table, unsigned int hash, const Key& key, T& value)
    {
        bool removed = false;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (!entry->IsEmpty()) {
                Entry* previous = 0;
                do {
                    if (Traits::Hasher::Equal(entry->GetKey(), key)) {
                        Entry* next = entry->GetNext();
                        value = entry->GetValue();
                        if (next == sentinel) {
                            if (previous)
                                previous->SetNext(sentinel);
                            entry->SetNext(0);
                        } else {
                            entry->SetNext(0);
                            entry->Relocate(*next);
                            next->SetNext(0);
                        }
                        ++freeCount;
                        removed = true;
                        break;
                    }
                    previous = entry;
                    entry = entry->GetNext();
                } while (entry != sentinel);
            }
        }
        return removed;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x14049a130
// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool RemoveAt(const typename Kernel::Key& key, typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAndRemoveAt(this->entries, hash, key, value);
    }

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline bool RemoveAt(const K& key, V& value) { return table.RemoveAt(key, value); }
    __forceinline void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    __forceinline void SetAtVal(K key, const V& value) { table.SetAt(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    uint32_t QHandleIndex() const { return static_cast<uint32_t>(refCount) >> 11; }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* object)
    {
        if (m_pObject != object) {
            if (object)
                object->IncRefCount();
            T* previous = m_pObject;
            m_pObject = object;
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

struct HandleEntry {
    uint32_t bits;
    BSHandleRefObject* object;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& smartPointer)
{
    uint32_t bits = handle.handle;
    if (bits) {
        uint32_t index = bits & 0x1fffff;
        uint32_t age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        smartPointer = static_cast<T*>(entry.object);
        uint32_t entryBits = entry.bits;
        if (!(entryBits & 0x4000000) || (entryBits & 0x3e00000) != age || smartPointer->QHandleIndex() != index)
            smartPointer = 0;
    } else {
        smartPointer = 0;
    }
    return smartPointer != 0;
}


class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char cLocal[8];
    };
};

extern BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

struct ReserveFunctor {
    bool& abReserve;
    void lambda_eee2d8e3_operator_call(unsigned int auiFormID) const;
};

struct ReserveHandleFunctor {
    const ReserveFunctor& reserver;
};

template <class T, int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocatorCore {
public:
    T* GetData() { return bLocal ? reinterpret_cast<T*>(cLocal) : static_cast<T*>(pHeap); }
    const T& GetFirst()
    {
        if (0 < uiSize)
            return GetData()[0];
        return BSUntypedPointerHandle_21_5_hNull;
    }

    void BSTArray_ForEach_lambda_efb4f767(const ReserveHandleFunctor& functor);

    uint32_t uiSize;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock& target) : lock(&target) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }

    BSReadWriteLock* lock;
};

class BGSLocation {
public:
    uint8_t unk00[0x14];
    uint32_t uiFormID;
};

class BGSBaseAlias {
public:
    struct ClassInfo {
        const void* pType;
    };

    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual ClassInfo* GetType() const;

    bool TestBoolFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint8_t unk08[0x10];
    uint32_t uiAliasID;
    uint32_t uiFlags;
    unsigned short usFillType;
};

extern const void* BGSRefAlias_CollType;
extern const void* BGSRefAlias_Type;
extern const void* BGSLocAlias_Type;

template <class T>
class BSTArray {
public:
    T& operator[](uint32_t i) { return data[i]; }
    const T& operator[](uint32_t i) const { return data[i]; }

    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};


class TESQuest {
public:
    void ReserveAliasedForms(bool abReserve) const;

    uint8_t unk00[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>* hAliasedHandlesA;
    uint8_t unkC0[0x10];
    mutable BSReadWriteLock AliasAccessLock;
};

inline bool IsFlag14(const TESForm* apForm) { return (apForm->iFormFlags >> 14) & 1; }
inline bool IsRefAlias(const BGSBaseAlias* apAlias)
{
    return apAlias && (apAlias->GetType()->pType == BGSRefAlias_Type || apAlias->GetType()->pType == BGSRefAlias_CollType);
}

// src: PC_PDB_2019 0x1405dbf30
void TESQuest::ReserveAliasedForms(bool abReserve) const
{
    BSAutoReadLock kLock(AliasAccessLock);
    ReserveFunctor reserver = { abReserve };
    const BSTArray<BGSBaseAlias*>& aliases = pAliasesA;
    uint32_t uiCount = aliases.size;
    for (uint32_t i = 0; i < uiCount; ++i) {
        if (aliases[i]->TestBoolFlag(0)) {
            if (aliases[i] && aliases[i]->GetType()->pType == BGSRefAlias_CollType) {
                ReserveHandleFunctor functor = { reserver };
                hAliasedHandlesA[i].BSTArray_ForEach_lambda_efb4f767(functor);
            } else if (IsRefAlias(aliases[i])) {
                BSPointerHandle<TESObjectREFR> href = 0 < hAliasedHandlesA[i].uiSize ? hAliasedHandlesA[i].GetData()[0] : BSUntypedPointerHandle_21_5_hNull;
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(href, spref);
                if (spref) {
                    if (aliases[i]->usFillType != 4 || !IsFlag14(spref))
                        reserver.lambda_eee2d8e3_operator_call(spref->iFormID);
                }
            } else if (aliases[i] && aliases[i]->GetType()->pType == BGSLocAlias_Type) {
                BGSLocation* pLoc;
                if (pAliasedLocMap.GetAt(aliases[i]->uiAliasID, pLoc) && pLoc)
                    reserver.lambda_eee2d8e3_operator_call(pLoc->uiFormID);
            }
        }
    }
}
}   // namespace ns_TESQuest_ReserveAliasedForms

// @f4 0x1405dcf60
namespace ns_TESQuest_GetAliasedRef {
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
    BSReadWriteLock* pLock;
};

template <int A, int B> class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    BSPointerHandle() {}
    H handle;
};

class TESObjectREFR;

class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t aiAliasID) const;
private:
    BSPointerHandle<TESObjectREFR> DoGetAliasedRef(uint32_t aiAliasID) const;
public:
    char pad0[0xd0];
    mutable BSReadWriteLock kAliasLock;
};

// src: PC_PDB_2019 0x1405dcf60
BSPointerHandle<TESObjectREFR> TESQuest::GetAliasedRef(uint32_t aiAliasID) const
{
    BSAutoReadLock kLock(&kAliasLock);
    return DoGetAliasedRef(aiAliasID);
}
}   // namespace ns_TESQuest_GetAliasedRef

// @f4 0x1405dd290
namespace ns_TESQuest_GetGoodLocationsTestCharacter {
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x1405dd290
class TESForm{public:virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void slot4();virtual void slot5();virtual void slot6();virtual void slot7();virtual void slot8();virtual void slot9();virtual void slot10();virtual void slot11();virtual void slot12();virtual void slot13();virtual void slot14();virtual void slot15();virtual void slot16();virtual void slot17();virtual void slot18();virtual void slot19();virtual void slot20();virtual void slot21();virtual void slot22();virtual void slot23();virtual void slot24();virtual void slot25();virtual void slot26();virtual void slot27();virtual void slot28();virtual void slot29();virtual void slot30();virtual void slot31();virtual void slot32();virtual void slot33();virtual void slot34();virtual void slot35();virtual void slot36();virtual void slot37();virtual void slot38();virtual void slot39();virtual void slot40();virtual void slot41();virtual void slot42();virtual void slot43();virtual void slot44();virtual void slot45();virtual void slot46();virtual void slot47();virtual void slot48();virtual void slot49();virtual void slot50();virtual void slot51();virtual void slot52();virtual void slot53();virtual void slot54();virtual void slot55();virtual void slot56();virtual void slot57();virtual void slot58();virtual void slot59();virtual void slot60();virtual void slot61();virtual void slot62();virtual void slot63();virtual void slot64();virtual void slot65();virtual void slot66();virtual void slot67();virtual void slot68();virtual void slot69();virtual void slot70();virtual void slot71();virtual void slot72();virtual void slot73();virtual void slot74();virtual void slot75();virtual void slot76();virtual void slot77();virtual void slot78();virtual void slot79();virtual void slot80();virtual void slot81();virtual void slot82();virtual void slot83();virtual void slot84();virtual void slot85();virtual void slot86();virtual void slot87();virtual void slot88();virtual void slot89();virtual void slot90();virtual void slot91();virtual void slot92();virtual void slot93();virtual void slot94();virtual void slot95();virtual void slot96();virtual void slot97();virtual void slot98();virtual void slot99();virtual void slot100();virtual void slot101();virtual void slot102();virtual void slot103();virtual void slot104();virtual void slot105();virtual void slot106();virtual void slot107();virtual void slot108();virtual void slot109();virtual void slot110();virtual void slot111();virtual void slot112();virtual void slot113();virtual void slot114();virtual void slot115();virtual void slot116();virtual void slot117();virtual void slot118();virtual void slot119();virtual void slot120();virtual void slot121();virtual void slot122();virtual void slot123();virtual void slot124();virtual void slot125();virtual void slot126();virtual void slot127();virtual void slot128();virtual void slot129();virtual void slot130();virtual void slot131();virtual void slot132();virtual void slot133();virtual void slot134();virtual void slot135();virtual void slot136();virtual void slot137();virtual void slot138();virtual void slot139();virtual void slot140();virtual void slot141();virtual void slot142();virtual void slot143();virtual void slot144();virtual void slot145();virtual void slot146();virtual void slot147();virtual void slot148();virtual void slot149();virtual void slot150();virtual void slot151();virtual void slot152();virtual void slot153();virtual void slot154();virtual void slot155();virtual void slot156();virtual void slot157();virtual void slot158();virtual void slot159();virtual void slot160();virtual void slot161();virtual void slot162();virtual void slot163();virtual void slot164();virtual void slot165();virtual void slot166();virtual void slot167();virtual void slot168();virtual void slot169();virtual void SetBase(void*);void*f8;void*f10;void*f18;void SetTemporary();};class RefBase{public:virtual void slot0();virtual void DeleteThis();long refs;void Inc(){_InterlockedIncrement(&refs);}void Dec(){long next=_InterlockedExchangeAdd(&refs,-1)-1;if((next&0x3ff)==0)DeleteThis();}};class TESObjectREFR:public TESForm,public RefBase{public:void*f30;void*f38;void*f40;void*f48;void*f50;void*f58;void*f60;void*f68;void*f70;void*f78;void*f80;void*f88;void*f90;void*f98;void*fa0;void*fa8;void*fb0;void*fb8;void*fc0;void*fc8;void*fd0;void*fd8;void*fe0;void*fe8;void*ff0;void*ff8;void*f100;void*f108;TESObjectREFR();};template<class T>class NiPointer{public:T*m_pObject;NiPointer(T*p):m_pObject(p){if(p)p->Inc();m_pObject=p;}NiPointer(const NiPointer&o):m_pObject(o.m_pObject){if(m_pObject)m_pObject->Inc();}~NiPointer(){if(m_pObject)m_pObject->Dec();}};extern TESObjectREFR*TESQuest_pLocationsTestCharacter;extern void*pXMarker_2;
class TESQuest{public:static NiPointer<TESObjectREFR>GetGoodLocationsTestCharacter();};
NiPointer<TESObjectREFR> TESQuest::GetGoodLocationsTestCharacter(){Tag tag(0x57);if(!TESQuest_pLocationsTestCharacter){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(TESObjectREFR),0x10,true);TESObjectREFR*next=memory?new(memory)TESObjectREFR:0;TESObjectREFR*current=TESQuest_pLocationsTestCharacter;if(current!=next){TESObjectREFR*old=current;if(next)next->Inc();current=next;TESQuest_pLocationsTestCharacter=next;if(old){old->Dec();current=TESQuest_pLocationsTestCharacter;}}current->SetTemporary();TESQuest_pLocationsTestCharacter->SetBase(pXMarker_2);}return NiPointer<TESObjectREFR>(TESQuest_pLocationsTestCharacter);}
}   // namespace ns_TESQuest_GetGoodLocationsTestCharacter

// @f4 0x1405de200
namespace ns_TESQuest_LoadAllChildData {
// src: PC_PDB_2019 0x1405de200
// Loads every child form of a quest from each file that touches it, initializes the
// loaded forms, then finishes the scenes and marks the quest's children as loaded.

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern __declspec(thread) bool TESDataHandler_bSaveLoad;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSScrapArray()
    {
        pHeap = 0;
        pBuffer = 0;
        uiBufferSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    struct iterator
    {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)pBuffer); }
    iterator end() const { return iterator(!size ? 0 : (T*)pBuffer + size); }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& ar) const { return p != ar.p; }
        T* p;
    };
    iterator begin() const { return iterator(!size ? 0 : (T*)data); }
    iterator end() const { return iterator(!size ? 0 : (T*)data + size); }
};

class TESFile;

struct TESFileArray
{
    TESFile** pFiles;
    uint32_t uiCount;
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex);
    void InitItem();

    bool GetInitialized() const { return (uiFormFlags >> 3) & 1; }
    uint32_t GetFileCount() const { return pSourceFiles ? pSourceFiles->uiCount : 0; }

    TESFileArray* pSourceFiles;  // +0x08
    uint32_t uiFormFlags;        // +0x10
    uint32_t uiFormID;           // +0x14
    uint16_t usInGameFormFlags;  // +0x18
    uint8_t cFormType;           // +0x1a
};

class BGSScene : public TESForm
{
public:
    void CopyInheritedPhasesAndActions();
};

class IOManager
{
public:
    void Pause();
    void Resume();

    bool PauseIfOtherThread()
    {
        if (GetCurrentThreadId() != uiThreadID)
        {
            Pause();
            return true;
        }
        return false;
    }

    uint8_t unk0000[0x1420];
    uint32_t uiThreadID;  // +0x1420
};
extern IOManager* pIOManager_2;

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
    void InitForms(bool abFull);

    bool GetLoading() const { return (uiFlags >> 1) & 1; }

    uint8_t unk000[0x360];
    uint32_t uiFlags;  // +0x360
};
extern BGSSaveLoadGame* pSaveLoadGame_2;

struct QUEST_DATA
{
    float fQuestDelayTime;
    uint16_t usFlags;
    uint8_t cPriority;
    uint8_t cQuestType;
};

class TESQuest : public TESForm
{
public:
    void LoadAllChildData();
    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedForms);

    struct TopicInfoInit
    {
        char unused;
    };
    void ForEachTopicInfo(TopicInfoInit& arFunctor);

    bool GetChildDataLoaded() const { return (data.usFlags >> 15) & 1; }

    uint8_t unk020[0xf0 - 0x20];
    QUEST_DATA data;                  // +0xf0
    uint8_t unk0f8[0x290 - 0xf8];
    BSTArray<BGSScene*> ScenesA;      // +0x290
};

void TESQuest::LoadAllChildData()
{
    if (GetChildDataLoaded())
        return;

    const bool bpaused = pIOManager_2->PauseIfOtherThread();

    const bool bold = TESDataHandler_bSaveLoad;
    TESDataHandler_bSaveLoad = true;

    BSScrapArray<TESForm*> loadedformsA;
    const uint32_t uiFiles = GetFileCount();
    for (uint32_t i = 0; i < uiFiles; ++i)
        LoadAllChildDataFromFile(GetFile(i), loadedformsA);

    for (TESForm* pform : loadedformsA)
    {
        if (pform && !pform->GetInitialized())
            pform->InitItem();
    }
    for (TESForm* pform : loadedformsA)
    {
        if (pform->cFormType == 0x7e)
            static_cast<BGSScene*>(pform)->CopyInheritedPhasesAndActions();
    }

    TopicInfoInit kinit = TopicInfoInit();
    ForEachTopicInfo(kinit);

    for (BGSScene* pscene : ScenesA)
    {
        pSaveLoadGame_2->LoadForm(pscene);
        pscene->uiFormFlags &= ~0x200000;
    }
    if (!pSaveLoadGame_2->GetLoading())
        pSaveLoadGame_2->InitForms(false);

    TESDataHandler_bSaveLoad = bold;
    data.usFlags |= 0x8000;
    if (bpaused)
        pIOManager_2->Resume();
}
}   // namespace ns_TESQuest_LoadAllChildData

// @f4 0x1405df6f0
namespace ns_TESQuest_IsSafeToFreeInfos {
// src: PC_PDB_2019 0x1405df6f0

class AIProcess;
class BGSScene;
class DialogueItem;
class TESTopicInfo;
class TESQuest;
class HandleManager;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

template <int V0, int V1>
class BSUntypedPointerHandle;

template <>
class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};

template <class T0, class T1>
class BSPointerHandle : public T1
{
public:
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Q14: iterator wrapper for begin() paired with const T* end() matches the game's register assignment for both loops
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const T* apOther) const { return p != apOther; }
    };

    const_iterator cbegin() const
    {
        if (!size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(data));
    }

    const T* end() const
    {
        if (!size)
            return nullptr;
        return static_cast<const T*>(data) + size;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(Func& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        const_iterator it = cbegin();
        const T* endIt = end();
        for (; it != endIt; ++it)
        {
            eResult = arFunc.Check(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030; uint64_t unk038; uint64_t unk040; uint64_t unk048;
    uint64_t unk050; uint64_t unk058; uint64_t unk060; uint64_t unk068;
    uint64_t unk070; uint64_t unk078; uint64_t unk080; uint64_t unk088;
    uint64_t unk090; uint64_t unk098; uint64_t unk0a0; uint64_t unk0a8;
    uint64_t unk0b0; uint64_t unk0b8; uint64_t unk0c0; uint64_t unk0c8;
    uint64_t unk0d0; uint64_t unk0d8; uint64_t unk0e0; uint64_t unk0e8;
    uint64_t unk0f0; uint64_t unk0f8; uint64_t unk100; uint64_t unk108;
    uint64_t unk110; uint64_t unk118; uint64_t unk120; uint64_t unk128;
    uint64_t unk130; uint64_t unk138; uint64_t unk140; uint64_t unk148;
    uint64_t unk150; uint64_t unk158; uint64_t unk160; uint64_t unk168;
    uint64_t unk170; uint64_t unk178; uint64_t unk180; uint64_t unk188;
    uint64_t unk190; uint64_t unk198; uint64_t unk1a0; uint64_t unk1a8;
    uint64_t unk1b0; uint64_t unk1b8; uint64_t unk1c0; uint64_t unk1c8;
    uint64_t unk1d0; uint64_t unk1d8; uint64_t unk1e0; uint64_t unk1e8;
    uint64_t unk1f0; uint64_t unk1f8; uint64_t unk200; uint64_t unk208;
    uint64_t unk210; uint64_t unk218; uint64_t unk220; uint64_t unk228;
    uint64_t unk230; uint64_t unk238; uint64_t unk240; uint64_t unk248;
    uint64_t unk250; uint64_t unk258; uint64_t unk260; uint64_t unk268;
    uint64_t unk270; uint64_t unk278; uint64_t unk280; uint64_t unk288;
    uint64_t unk290; uint64_t unk298; uint64_t unk2a0; uint64_t unk2a8;
    uint64_t unk2b0; uint64_t unk2b8; uint64_t unk2c0; uint64_t unk2c8;
    uint64_t unk2d0; uint64_t unk2d8; uint64_t unk2e0; uint64_t unk2e8;
    uint64_t unk2f0; uint64_t unk2f8;
    AIProcess* pCurrentProcess; // 0x300
};

class AIProcess
{
public:
    DialogueItem* GetGreetingInfo();
};

class ProcessLists
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> HighActorHandleArray; // 0x40
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;

class BGSScene : public TESForm
{
public:
    uint64_t unk20;
    uint32_t m_uFlags; // 0x28
};

class DialogueItem
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    TESTopicInfo* pInfo; // 0x18
    uint64_t unk20;
    TESQuest* pQuest; // 0x28
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias reflects that GetSmartPointer does not retain spActor's address across later calls
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

class TESQuest : public TESForm
{
public:
    bool IsSafeToFreeInfos();

    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150; uint64_t unk158;
    uint64_t unk160; uint64_t unk168; uint64_t unk170; uint64_t unk178;
    uint64_t unk180; uint64_t unk188; uint64_t unk190; uint64_t unk198;
    uint64_t unk1a0; uint64_t unk1a8; uint64_t unk1b0; uint64_t unk1b8;
    uint64_t unk1c0; uint64_t unk1c8; uint64_t unk1d0; uint64_t unk1d8;
    uint64_t unk1e0; uint64_t unk1e8; uint64_t unk1f0; uint64_t unk1f8;
    uint64_t unk200; uint64_t unk208; uint64_t unk210; uint64_t unk218;
    uint64_t unk220; uint64_t unk228; uint64_t unk230; uint64_t unk238;
    uint64_t unk240; uint64_t unk248; uint64_t unk250; uint64_t unk258;
    uint64_t unk260; uint64_t unk268; uint64_t unk270; uint64_t unk278;
    uint64_t unk280; uint64_t unk288;
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA; // 0x290
};

namespace
{
    struct ActorDialogueChecker
    {
        TESQuest* pQuest;
        bool bSafe;

        ActorDialogueChecker(TESQuest* apQuest) : pQuest(apQuest), bSafe(true) {}

        // Q14: the game inlines operator() inside HighActorHandleArray.ForEach while calling 0x1405f01c0 out of line for the player handle; noalias reflects that pQuest is not modified across loop calls
        __declspec(noalias) BSContainer::ForEachResult operator()(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor);

        BSContainer::ForEachResult Check(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor)
        {
            NiPointer<Actor> spActor;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
            if (spActor)
            {
                AIProcess* pProcess = spActor->pCurrentProcess;
                DialogueItem* pGreeting = pProcess ? pProcess->GetGreetingInfo() : nullptr;
                bSafe = !pGreeting || !pGreeting->pInfo || pGreeting->pQuest != pQuest;
            }
            return bSafe ? BSContainer::Continue : BSContainer::Stop;
        }
    };
}

bool TESQuest::IsSafeToFreeInfos()
{
    // Q14: folded entry branch keeps this's home slot unused so hActor, hPlayer, and spActor occupy [rsp+0x78..0x88]
    bool bSkip = false;
    if (bSkip)
        return false;

    ActorDialogueChecker actorchecker(this);
    BSTSingletonSDMBase_pinstanceS_15->HighActorHandleArray.ForEach(actorchecker);
    if (actorchecker.bSafe)
        actorchecker(hPlayer_2);
    bool bSafe = actorchecker.bSafe;
    if (bSafe)
    {
        BSTArray<BGSScene*, BSTArrayHeapAllocator>::const_iterator it = ScenesA.cbegin();
        BGSScene* const* endIt = ScenesA.end();
        for (; it != endIt; ++it)
        {
            bSafe = ((*it)->m_uFlags & 1) == 0;
            if (!bSafe)
                break;
        }
    }
    return bSafe;
}
}   // namespace ns_TESQuest_IsSafeToFreeInfos

// @f4 0x1405e3650
namespace ns_lambda_2c176e51_operator_call {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class BGSKeyword;

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The captures of the lambda: the found flag by reference and the form ID to look for.
struct Unknown_Lambda {
    // Sets the flag when the handle's reference has the form ID; stops once it is set.
    BSContainer::ForEachResult lambda_2c176e51_operator_call(uint32_t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;

    bool& rbFound;
    uint32_t uiFormID;
};

// src: PC_PDB_2019 0x1405e3650 (a lambda's operator())
BSContainer::ForEachResult Unknown_Lambda::lambda_2c176e51_operator_call(uint32_t, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    if (spref && spref->iFormID == uiFormID) {
        rbFound = true;
    }
    return rbFound ? BSContainer::FOR_EACH_STOP : BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace ns_lambda_2c176e51_operator_call

// @f4 0x1405e3780
#pragma push_macro("MemoryManager_1405e3780")
namespace ns_AddConditionCache {
// addr: 0x1405e3780
// src: public symbol PC_PDB_2019 0x1405e3780 (anonymous namespace AddConditionCache)

#define MemoryManager_1405e3780 MemoryManager
class MemoryManager_1405e3780
{
    friend void AddConditionCache_TESQuest(void* apConditions, const void* arLoadedRefArray, const void* arUnloadedRefArray);
protected:
    static void UpdateInitState(char* a, unsigned int* b);
public:
    void* Allocate(uint64_t size, uint32_t alignment, bool fromEnd);
};

extern MemoryManager_1405e3780 MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);
void BSTArray_CopyTo_BGSLocation(const void* source, void* destination);
void BSTArray_CopyTo_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator(const void* source, void* destination);

struct ConditionCacheArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
extern ConditionCacheArray ConditionCacheA;

struct RefArray
{
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    RefArray();
};

inline RefArray::RefArray()
{
    BSTArrayHeapAllocator_ctor(&alloc);
    BSTArrayBase_ctor(&base);
}

struct ConditionCache
{
    void* pConditions;
    RefArray loaded;
    RefArray unloaded;
};

void AddConditionCache_TESQuest(void* apConditions, const void* arLoadedRefArray, const void* arUnloadedRefArray)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_1405e3780::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false);
    ConditionCache* cache = mem ? new (mem) ConditionCache : 0;

    cache->pConditions = apConditions;
    BSTArray_CopyTo_BGSLocation(arLoadedRefArray, &cache->loaded);
    BSTArray_CopyTo_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator(arUnloadedRefArray, &cache->unloaded);

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&ConditionCacheA.allocator);
    uint32_t index = ConditionCacheA.base.AddUninitialized(functor, ConditionCacheA.allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1))
    {
        void** slot = static_cast<void**>(ConditionCacheA.allocator.data) + index;
        if (slot)
            *slot = cache;
    }
}
}   // namespace ns_AddConditionCache
#pragma pop_macro("MemoryManager_1405e3780")

// @f4 0x1405e3cd0
namespace ns_lambda_7f5663dd_operator_call {
// A form; its id is at +0x14 and its 59th virtual function returns its name.
class TESForm {
public:
    virtual void Slot00() throw();
    virtual void Slot01() throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void Slot05() throw();
    virtual void Slot06() throw();
    virtual void Slot07() throw();
    virtual void Slot08() throw();
    virtual void Slot09() throw();
    virtual void Slot10() throw();
    virtual void Slot11() throw();
    virtual void Slot12() throw();
    virtual void Slot13() throw();
    virtual void Slot14() throw();
    virtual void Slot15() throw();
    virtual void Slot16() throw();
    virtual void Slot17() throw();
    virtual void Slot18() throw();
    virtual void Slot19() throw();
    virtual void Slot20() throw();
    virtual void Slot21() throw();
    virtual void Slot22() throw();
    virtual void Slot23() throw();
    virtual void Slot24() throw();
    virtual void Slot25() throw();
    virtual void Slot26() throw();
    virtual void Slot27() throw();
    virtual void Slot28() throw();
    virtual void Slot29() throw();
    virtual void Slot30() throw();
    virtual void Slot31() throw();
    virtual void Slot32() throw();
    virtual void Slot33() throw();
    virtual void Slot34() throw();
    virtual void Slot35() throw();
    virtual void Slot36() throw();
    virtual void Slot37() throw();
    virtual void Slot38() throw();
    virtual void Slot39() throw();
    virtual void Slot40() throw();
    virtual void Slot41() throw();
    virtual void Slot42() throw();
    virtual void Slot43() throw();
    virtual void Slot44() throw();
    virtual void Slot45() throw();
    virtual void Slot46() throw();
    virtual void Slot47() throw();
    virtual void Slot48() throw();
    virtual void Slot49() throw();
    virtual void Slot50() throw();
    virtual void Slot51() throw();
    virtual void Slot52() throw();
    virtual void Slot53() throw();
    virtual void Slot54() throw();
    virtual void Slot55() throw();
    virtual void Slot56() throw();
    virtual void Slot57() throw();
    virtual const char* GetName() throw();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct ObjectRefHandle {
    uint32_t value;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const ObjectRefHandle* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const ObjectRefHandle& handle) throw()
{
    TESObjectREFR* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &reference);
    return reference;
}

// Keeps the count taken on a resolved reference and gives it back at the end.
struct ResolvedReference {
    ResolvedReference(TESObjectREFR* reference) throw() : reference(reference) {}
    ~ResolvedReference() throw()
    {
        if (reference) {
            reference->DecRef();
        }
    }

    TESObjectREFR* reference;
};

struct BSFixedString;
const char* BSFixedString_QString(const BSFixedString* string) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    const char* c_str() const throw() { return BSFixedString_QString(this); }

    void* data;
};

// A named collection of references.
struct ReferenceCollection {
    uint64_t unk00;
    BSFixedString name;
};

struct ConsoleLog;
void ConsoleLog_PrintLine(ConsoleLog* log, const char* format, ...);
extern ConsoleLog* BSTSingletonSDMBase_pinstanceS_54;

// Prints the members of a collection, one per call, counting them.
struct PrintCollectionFunctor {
    uint32_t lambda_7f5663dd_operator_call(const ObjectRefHandle& handle);

    ReferenceCollection** collection;
    uint32_t* index;
};

// Prints one member: its name and form id, or NONE when the handle no longer refers to anything.
uint32_t PrintCollectionFunctor::lambda_7f5663dd_operator_call(const ObjectRefHandle& handle)
{
    ResolvedReference resolved(Resolve(handle));
    TESObjectREFR* reference = resolved.reference;
    if (reference) {
        uint32_t formID = reference->formID;
        const char* collectionName = (*collection)->name.c_str();
        ConsoleLog* log = BSTSingletonSDMBase_pinstanceS_54;
        ConsoleLog_PrintLine(log, "REF COLL '%s' %u -> '%s' (%08X)", collectionName, *index, reference->GetName(), formID);
    } else {
        ConsoleLog_PrintLine(BSTSingletonSDMBase_pinstanceS_54, "REF COLL '%s' %u -> NONE", (*collection)->name.c_str(), *index);
    }
    ++*index;
    return 1;
}
}   // namespace ns_lambda_7f5663dd_operator_call

// @f4 0x1405e3f70
namespace ns_lambda_aef0cb91_operator_call {
class HandleManager;
class ExtraDataList;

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

// src: RTTI (BGSLocation: a TESForm; its members are not needed here)
class BGSLocation : public TESForm
{
};

// src: RTTI (BGSLocationRefType: a TESForm; its members are not needed here)
class BGSLocationRefType : public TESForm
{
};

// src: PC_PDB_2019 (ExtraDataList; only the functions used here)
class ExtraDataList
{
public:
    BGSLocation* GetLocation() const;          // src: PC_PDB_2019 0x140090360
    BGSLocation* GetEditorLocation() const;    // src: PC_PDB_2019 0x140090470
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSLocationRefType* GetFirstLocationRefType() const;   // src: PC_PDB_2019 0x140480c70

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: PC_PDB_2019 (TESObjectREFR tail: parent cell, rotation, position, base object, loaded data,
    // inventory, extra data; 0x110 bytes)
    void* parentCell;                       // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    TESForm* data_objectReference;          // e0
    uint64_t unke8;                         // e8
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    ExtraDataList* spExtraList;             // 100
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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

// src: PC_PDB_2019 (BGSSaveGameBuffer; only the members used here)
// src: reasoned layout (the buffer at 08, its size at 10, the write position at 14)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();   // 00

    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    // src: PC_PDB_2019 0x140d09eb0
    void SaveDataEndian(const void* apData, unsigned int auiCount, unsigned int auiSize, unsigned int auiFlags);

    // src: PC_PDB_2019 (BGSSaveGameBuffer::SaveData, one overload per value type; 0x140043f00 is the byte one)
    // Saves auiCount values: a single value is copied straight to the write position, growing the buffer first
    // when it is full; several values go through SaveDataEndian.
    template <class T>
    void SaveData(const T* apData, unsigned int auiCount, unsigned int auiFlags)
    {
        if (auiCount == 1)
        {
            T value = *apData;
            uint32_t uiNewPosition = iBufferPosition + sizeof(T);
            if (uiNewPosition > iBufferSize)
                ExpandBuffer(uiNewPosition);
            *reinterpret_cast<T*>(pBuffer + iBufferPosition) = value;
            iBufferPosition = uiNewPosition;
        }
        else
        {
            SaveDataEndian(apData, auiCount, sizeof(T), auiFlags);
        }
    }

protected:
    // src: PC_PDB_2019 0x140d0a110
    void ExpandBuffer(unsigned int auiSize);

public:
    uint8_t* pBuffer;               // 08
    uint32_t iBufferSize;           // 10
    uint32_t iBufferPosition;       // 14
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (<lambda_aef0cb9124e0518d5e0daec59236e7f7>, a TESQuest.cpp lambda)
// src: reasoned layout (the save buffer and the count of saved entries, both captured by reference)
struct lambda_aef0cb9124e0518d5e0daec59236e7f7
{
    BSContainer::ForEachResult operator()(uint32_t auiID, BSPointerHandle<TESObjectREFR>& ahRef) const;

    BGSSaveGameBuffer& rSaveGameBuffer;   // 00
    uint32_t& ruiCount;                   // 08
};

// src: PC_PDB_2019 0x1405e3f70
// Saves one entry: its ID, whether the location data of its reference follows, the reference and, if so,
// the reference's base object, its locations and its first location reference type.
BSContainer::ForEachResult lambda_aef0cb9124e0518d5e0daec59236e7f7::operator()(uint32_t auiID,
    BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle.
    // Q14: the lookup goes through an inline helper whose result is copied into the owning holder; an owning
    // holder handed straight to GetSmartPointer re-reads the pointer from the stack after every call.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
    // The location data is saved for a reference with form flag 0x4000.
    bool btemp = spref ? ((spref->iFormFlags >> 14) & 1) != 0 : false;
    rSaveGameBuffer.SaveData(&auiID, 1, 0);
    rSaveGameBuffer.SaveData(&btemp, 1, 0);
    rSaveGameBuffer.SaveFormID(spref, 0);
    if (spref && btemp)
    {
        rSaveGameBuffer.SaveFormID(spref->data_objectReference, 0);
        rSaveGameBuffer.SaveFormID(spref->spExtraList->GetLocation(), 0);
        rSaveGameBuffer.SaveFormID(spref->spExtraList->GetEditorLocation(), 0);
        rSaveGameBuffer.SaveFormID(spref->GetFirstLocationRefType(), 0);
    }
    ++ruiCount;
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_aef0cb91_operator_call

// @f4 0x1405e7150
namespace ns_ProcessLists_ForAllActors_CheckRefAgainstConditionsFunc {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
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
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace
{
    struct CheckRefAgainstConditionsFunc;
}

// src: PC_PDB_2019 0x1405f02a0 (`anonymous namespace'::CheckRefAgainstConditionsFunc::operator())
BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckRefAgainstConditionsFunc, a functor of
    // Shared/TESForms/Character/TESQuest.cpp that tests references against conditions)
    struct CheckRefAgainstConditionsFunc
    {
        // Looks the actor of a handle up as a reference and tests it; a handle that no longer resolves is
        // passed over and the walk goes on.
        BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahActor));
            if (spref)
                eResult = CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(this, spref);
            return eResult;
        }
    };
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
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    // Hands every element to the functor in order and stops early when the functor asks to.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        // Q14: the answer is declared before the two iterators; declared after them, it is set to kContinue
        // again in front of every array instead of keeping the value the outer loop has just tested.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        iterator it = ElementsBegin();
        iterator itEnd = ElementsEnd();
        for (; it != itEnd; ++it)
        {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const iterator& itCurrent = it;
            eResult = functor(*itCurrent);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForAllActors(const Visitor& aVisitor) const;

    void* pEventSinkVtbl;                                                       // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                                    // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                                     // 10
    float fCrimeUpdateTimer;                                                    // 18
    float fRemoveExcessDeadTimer;                                               // 1c
    int iNumberHighActors;                                                      // 20
    int iNumberFullyEnabledHighActors;                                          // 24
    int iCrimeNumber;                                                           // 28
    BSPointerHandle<Actor> hStatdetect;                                         // 2c
    bool bRunDetection;                                                         // 30
    bool bShowDetectionStats;                                                   // 31
    bool bProcessHigh;                                                          // 32
    bool bProcessLow;                                                           // 33
    bool bProcessMHigh;                                                         // 34
    bool bProcessMLow;                                                          // 35
    bool bProcessSche;                                                          // 36
    bool bShowSubtitle;                                                         // 37
    bool bUpdatingLowList;                                                      // 38
    float fSecondsPassedNoProcess;                                              // 3c
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> HighActorHandleArray;        // 40
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> LowActorHandleArray;         // 58
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MiddleHighActorHandleArray;  // 70
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MiddleLowActorHandleArray;   // 88
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>* AllProcessArrays[4];        // a0  the four arrays above
};

// src: PC_PDB_2019 0x1405e7150
// Hands every actor of the four process lists to the visitor, until the visitor asks to stop.
template <>
BSContainer::ForEachResult ProcessLists::ForAllActors<CheckRefAgainstConditionsFunc>(
    const CheckRefAgainstConditionsFunc& aVisitor) const
{
    // Q14: the count is tested before the visitor's answer; with the answer tested first, or with a plain loop over
    // the four lists that returns early, the loop is laid out differently.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < 4 && eResult == BSContainer::kContinue; ++i)
        eResult = AllProcessArrays[i]->ForEach(aVisitor);
    return eResult;
}
}   // namespace ns_ProcessLists_ForAllActors_CheckRefAgainstConditionsFunc

// @f4 0x1405e8590
namespace ns_BSTArray_ForEach_TESQuest {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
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
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace
{
    struct CheckRefAgainstConditionsFunc;
}

// src: PC_PDB_2019 0x1405f02a0 (`anonymous namespace'::CheckRefAgainstConditionsFunc::operator())
BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckRefAgainstConditionsFunc, a functor of
    // Shared/TESForms/Character/TESQuest.cpp that tests references against conditions)
    struct CheckRefAgainstConditionsFunc
    {
        // Looks the actor of a handle up as a reference and tests it; a handle that no longer resolves is
        // passed over and the walk goes on.
        BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahActor));
            if (spref)
                eResult = CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(this, spref);
            return eResult;
        }
    };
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
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// Hands every element to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1405e8590
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach<CheckRefAgainstConditionsFunc>(
    const CheckRefAgainstConditionsFunc& functor)
{
    iterator it = ElementsBegin();
    iterator itEnd = ElementsEnd();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd; ++it)
    {
        // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
        // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const iterator& itCurrent = it;
        eResult = functor(*itCurrent);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_ForEach_TESQuest

// @f4 0x1405e8d10
namespace ns_TESQuest_ForEachAliasedRef_lambda_70f841fb {
class HandleManager;
class BGSKeyword;
class BGSBaseAlias;
class BGSQuestInstanceText;
class TESFile;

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
    // Q14: a written-out copy constructor; with the implicit one the copy handed to RemoveReference is made in a
    // register instead of in memory and the body changes.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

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

class TESObjectREFR;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    // src: PC_PDB_2019 0x1403b6850
    void RemoveReference(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: reasoned name (form flag bit 14: the reference is persistent)
    bool IsPersistentRef() const { return ((formFlags >> 14) & 1) != 0; }

    // src: PC_PDB_2019 0x140481020
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    // src: PC_PDB_2019 0x1405f3550
    static void Destroy(BSPointerHandle<T>& handle);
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

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<4>)
// src: modding-community layout (the capacity with the local-buffer flag in its top bit, then the buffer)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements: the local buffer, or the heap block)
    void* GetBuffer() const { return (capacity & 0x80000000) ? const_cast<char*>(local) : heap; }

    uint32_t capacity;          // 00
    union
    {
        void* heap;
        char local[N];
    };                          // 08
};

// src: reasoned name (the elements of a heap-allocated array)
inline void* GetElements(const BSTArrayHeapAllocator& arAllocator) { return arAllocator.data; }

// src: reasoned name (the elements of a small array)
template <uint32_t N>
inline void* GetElements(const BSTSmallArrayHeapAllocator<N>& arAllocator) { return arAllocator.GetBuffer(); }

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(GetElements(*this))[index]; }
};

// src: PC_PDB_2019 (BSTSmallArray<T,N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<TESFile *,unsigned int>)
template <class T1, class T2>
struct BSTTuple;

// src: PC_PDB_2019 (BSTHashMap<unsigned int,BGSLocation *,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (the scatter table members)
class BSTHashMapLocations
{
public:
    uint64_t unk00;             // 00
    uint32_t unk08;             // 08
    uint32_t uiCapacity;        // 0c
    uint32_t uiFree;            // 10
    uint32_t uiLastFree;        // 14
    void* pSentinel;            // 18
    uint64_t unk20;             // 20
    void* pEntries;             // 28
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the lambda of Shared/TESForms/Character/TESQuest.cpp handed to ForEachAliasedRef)
struct lambda_70f841fb9da9444230baebd0b11ce1ca
{
    // Removes a persistent aliased reference from its cell, clears its linked reference and frees its handle.
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias, BSPointerHandle<TESObjectREFR> ahRef) const
    {
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        if (spref && spref->IsPersistentRef())
        {
            TESObjectCELL* pCell = spref->parentCell;
            if (pCell)
                pCell->RemoveReference(ahRef);
            spref->SetLinkedRef(0, 0);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(ahRef);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (TESQuest; 0x2f0 bytes: BGSStoryManagerTreeForm at 00, TESFullName at 28, then the members)
class TESQuest : public TESForm
{
public:
    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;

    // src: modding-community layout (BGSStoryManagerTreeForm's last visitor, then TESFullName's members)
    uint32_t uiLastVisitorID;                                                       // 20
    void* fullNameVtable;                                                           // 28
    const char* pFullName;                                                          // 30
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;           // 38
    uint32_t uiCurrentInstanceID;                                                   // 50
    BSTArray<BSTTuple<TESFile*, uint32_t>, BSTArrayHeapAllocator> FileOffsetA;      // 58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;                       // 70
    BSTHashMapLocations pAliasedLocMap;                                             // 88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;  // b8
};

// Hands every aliased reference handle, with its alias, to the functor, and stops early when the functor asks to.
// src: PC_PDB_2019 0x1405e8d10
template <>
void TESQuest::ForEachAliasedRef<lambda_70f841fb9da9444230baebd0b11ce1ca>(
    const lambda_70f841fb9da9444230baebd0b11ce1ca& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < pAliasesA.size && eResult == BSContainer::kContinue; ++i)
    {
        const BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& handles = hAliasedHandlesA[i];
        for (uint32_t j = 0; j < handles.size && eResult == BSContainer::kContinue; ++j)
            eResult = arFunc(pAliasesA[i], handles[j]);
    }
}
}   // namespace ns_TESQuest_ForEachAliasedRef_lambda_70f841fb

// @f4 0x1405ea7c0
namespace ns_TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc {
void BSSpinLock_Lock(BSSpinLock* lock, int spinCount);
int CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(void* context, void* item);

struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct LockedContainer {
    char field_00[0x70];
    ItemArray items;
    char field_88[0x38];
    BSSpinLock lock;
};

struct SpinLockGuard {
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

// Calls a function on each element, last to first, while it keeps returning one.
int TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(LockedContainer* container, void* context)
{
    SpinLockGuard guard(&container->lock);
    int result = 1;
    for (int64_t index = static_cast<int>(container->items.base.size) - 1; index >= 0 && result == 1; --index) {
        void* item = static_cast<void**>(container->items.allocator.data)[index];
        result = CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(context, item);
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc

// @f4 0x1405edea0
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_ctor {
// The constructor of ConcreteObjectFormFactory<TESQuest, 80, 46, 5>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 80 (0x50); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESQuest;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405edea0 {
public:
    IFormFactory_1405edea0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405edea0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1405edea0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405edea0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405edea0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESQuest, 80, 46, 5>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_ctor

// @f4 0x1405ee390
namespace ns_GetAllGoodLocationsFunctor_ctor {
class BGSLocAlias;
class BGSLocation;
class BGSKeyword;

template <class T>
class BSScrapArray;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arOther.m_pObject;
            if (pNew)
            {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

class TESQuest
{
public:
    static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();
};

namespace
{

class GetAllGoodLocationsFunctor
{
public:
    GetAllGoodLocationsFunctor(
        BGSLocAlias* apAlias,
        TESQuest const* apQuest,
        BSScrapArray<BGSLocation*>& arClearedLocs,
        BSScrapArray<BGSLocation*>& arUnclearedLocs,
        BGSKeyword* apForcedKeyword);

    BGSLocAlias* pAlias;
    NiPointer<TESObjectREFR> spCharacter;
    BSScrapArray<BGSLocation*>& rClearedLocs;
    BSScrapArray<BGSLocation*>& rUnclearedLocs;
    TESQuest const* pQuest;
    BGSKeyword* pForcedKeyword;
    bool bFoundGoodLocation;
};

// src: PC_PDB_2019 0x1405ee390
GetAllGoodLocationsFunctor::GetAllGoodLocationsFunctor(
    BGSLocAlias* apAlias,
    TESQuest const* apQuest,
    BSScrapArray<BGSLocation*>& arClearedLocs,
    BSScrapArray<BGSLocation*>& arUnclearedLocs,
    BGSKeyword* apForcedKeyword)
    : pAlias(apAlias)
    , spCharacter()
    , rClearedLocs(arClearedLocs)
    , rUnclearedLocs(arUnclearedLocs)
    , pQuest(apQuest)
    , pForcedKeyword(apForcedKeyword)
    , bFoundGoodLocation(false)
{
    spCharacter = TESQuest::GetGoodLocationsTestCharacter();
}

}
}   // namespace ns_GetAllGoodLocationsFunctor_ctor

// @f4 0x1405ee570
namespace ns_QueuedPromoteQuestTask_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abStart);
    virtual ~IOTask();

    char taskState[0x38];
};

class TESObjectREFR;
class TESQuest;
class TESForm;

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESForm* apOwner) : IOTask(IO_TASK_PRIORITY_MID, true), pOwner(apOwner) {}
    virtual ~QueuedPromoteReferencesTask();

    BSTArray<TESObjectREFR*> PromotedRefsA;
    BSTArray<TESObjectREFR*> PendingRefsA;
    TESForm* pOwner;
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteQuestTask(TESQuest* apQuest);
    virtual ~QueuedPromoteQuestTask();

    TESQuest* pQuest;
    BSTArray<TESObjectREFR*> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405ee570
QueuedPromoteQuestTask::QueuedPromoteQuestTask(TESQuest* apQuest)
    : QueuedPromoteReferencesTask(reinterpret_cast<TESForm*>(apQuest)), pQuest(apQuest)
{
}
}   // namespace ns_QueuedPromoteQuestTask_ctor

// @f4 0x1405ef3b0
namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_dtor {
// The destructor of ConcreteFormFactory<TESQuest, 80>: clears the factory slot of form type 80 (0x50), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESQuest;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESQuest_80_46_5_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESQuest_80_46_5_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESQuest, 80>::ConcreteObjectFormFactory_TESQuest_80_46_5_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESQuest_80_46_5_dtor

// @f4 0x1405ef5c0
namespace ns_SharedConditionCache_dtor {

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~HeapArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct ArrayPair {
    uint64_t unk00;
    HeapArray first;
    HeapArray second;

    ~ArrayPair();
};

// src: reasoned name (destructor of an unidentified class that holds two heap arrays)
ArrayPair::~ArrayPair()
{
}
}   // namespace ns_SharedConditionCache_dtor

// @f4 0x1405f03c0
namespace ns_CheckRefAgainstConditionsFunc_operator_call_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace {
struct CheckRefAgainstConditionsFunc;
}
BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace {
struct CheckRefAgainstConditionsFunc {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> ahRef) const;
    void* pUnknown00;
};
}


// src: PC_PDB_2019 0x1405f03c0
BSContainer::ForEachResult CheckRefAgainstConditionsFunc::operator()(BSPointerHandle<TESObjectREFR> ahRef) const {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spref);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    if (spref) {
        result = CheckRefAgainstConditionsFunc_operator_call_TESObjectREFR(this, spref.m_pObject);
    }
    return result;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_operator_call_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x1405f1b00
namespace ns_QueuedPromoteQuestTask_AddReference {

extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's allocation context for the lifetime of the scope.
struct Unknown_ContextScope {
    explicit Unknown_ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~Unknown_ContextScope() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class BGSLocation;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

struct Unknown_IdArray;

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors, and the copy constructor of a
// BSTArray<unsigned int>.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BSTArray_u_int_BSTArrayHeapAllocator(Unknown_IdArray* array, const Unknown_IdArray& other);

// A BSTArray<unsigned int> on the heap allocator.
struct Unknown_IdArray {
    Unknown_IdArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    Unknown_IdArray(const Unknown_IdArray& other) { BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BSTArray_u_int_BSTArrayHeapAllocator(this, other); }
    ~Unknown_IdArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The references of one location.  src: PC_PDB_2019 BGSLocationReferenceIDArray
struct BGSLocationReferenceIDArray {
    BGSLocation* pLocation;
    Unknown_IdArray ReferenceIDArray;
};

// A BSTArray<BGSLocationReferenceIDArray> on the heap allocator.
struct Unknown_LocationArray {
    uint32_t Add(const BGSLocationReferenceIDArray& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(BGSLocationReferenceIDArray));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BGSLocationReferenceIDArray*>(allocator.data) + index) BGSLocationReferenceIDArray(item);
        }
        return index;
    }

    BGSLocationReferenceIDArray* Data() const { return static_cast<BGSLocationReferenceIDArray*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESForm;
class TESQuest;

// A queued I/O task.  src: PC_PDB_2019 IOTask
class IOTask {
public:
    virtual ~IOTask();

    uint64_t iKey;
    IOTask* pLeft;
    IOTask* pRight;
    IOTask** ppRoot;
    uint64_t uiParentAndBlack;
    int32_t iRefCount;
    uint32_t eState;
    bool bPausable;
};

// A BSTArray on the heap allocator whose items this function does not touch.
struct Unknown_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A task that promotes references.  src: PC_PDB_2019 QueuedPromoteReferencesTask
class QueuedPromoteReferencesTask : public IOTask {
public:
    Unknown_Array RefDataArray;
    Unknown_Array PromotedRefsArray;
    TESForm* pOwner;
};

// A task that promotes the references of a quest's locations.  src: PC_PDB_2019 QueuedPromoteQuestTask
class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask {
public:
    void AddReference(uint32_t aiFormID, BGSLocation* apLocation);

    TESQuest* pQuest;
    Unknown_LocationArray LocationReferencesArray;
};

// Adds a reference to the list of its location, starting a list for a location not seen yet.
// src: PC_PDB_2019 0x1405f1b00
void QueuedPromoteQuestTask::AddReference(uint32_t aiFormID, BGSLocation* apLocation)
{
    Unknown_ContextScope scope(100);
    BGSLocationReferenceIDArray* refIDArray = nullptr;
    for (uint32_t i = 0; i < LocationReferencesArray.base.size; ++i) {
        if (LocationReferencesArray.Data()[i].pLocation == apLocation) {
            refIDArray = &LocationReferencesArray.Data()[i];
            break;
        }
    }
    if (!refIDArray) {
        BGSLocationReferenceIDArray newArray;
        newArray.pLocation = apLocation;
        uint32_t index = LocationReferencesArray.Add(newArray);
        refIDArray = &LocationReferencesArray.Data()[index];
    }
    refIDArray->ReferenceIDArray.Add(aiFormID);
}
}   // namespace ns_QueuedPromoteQuestTask_AddReference

// @f4 0x1429d7450
namespace ns_init_sInvalidTagString {
// src: PC_PDB_2019 0x1429d7450: sInvalidTagString. One definition, two functions: its dynamic initializer 0x1429d7450 and its atexit
// destructor 0x142b6f1d0.
SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");
}   // namespace ns_init_sInvalidTagString

// @f4 0x142b6f1d0
namespace ns_atexit_sInvalidTagString {
// src: PC_PDB_2019 0x1429d7450: sInvalidTagString. One definition, two functions: its dynamic initializer 0x1429d7450 and its atexit
// destructor 0x142b6f1d0.
SettingT<GameSettingCollection> sInvalidTagString("sInvalidTagString", "[...]");
}   // namespace ns_atexit_sInvalidTagString

// @f4 0x142b6f210
namespace ns_atexit_sQuestFactory {
// Destroys the global ConcreteFormFactory<TESQuest, 80>: clears the factory slot of form type 80 (0x50), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESQuest;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESQuest (form type 80).
extern ConcreteFormFactory<TESQuest, 80> sQuestFactory;

// Destroys the global factory at shutdown.
void atexit_sQuestFactory()
{
    sQuestFactory.ConcreteFormFactory<TESQuest, 80>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sQuestFactory
