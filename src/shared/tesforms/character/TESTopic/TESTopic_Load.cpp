#include "f4_common.h"
#include "MemoryManager.h"

void *__cdecl operator new[](size_t);

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion, formVersionFlags;
  unsigned currentChunk;
  unsigned uiChunkSize;
  unsigned unk2bc;
  unsigned uiFileOffset;
};
class TESForm;
class TESTopic;
extern void TESForm_SetInitialized(TESForm *self, bool abInit) throw();
extern unsigned char TESFile_GetTESForm(TESFile *self) throw();
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile) throw();
extern int TESFile_GetTESChunk(TESFile *self) throw();
extern bool TESFile_GetChunkData_void_u_int(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile) throw();
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile) throw();
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile) throw();
extern bool TESFile_NextChunk(TESFile *self) throw();
extern void TESFullName_LoadFullNameChunk(void *apName, TESFile *apFile) throw();
extern unsigned short TESTopic_GetDialogueSubtypeFrom4CC(unsigned int auiID) throw();
extern TESFile *TESForm_GetFile(TESForm *self, int aiIndex) throw();
extern void TESForm_AddCompileIndex(unsigned int &auiFormID, TESFile *apFile) throw();
extern TESForm *TESForm_GetFormByNumericID(unsigned int auiFormID) throw();

class TESForm {
public:
  virtual ~TESForm() throw();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData() throw();
  virtual bool Load(TESFile *) throw();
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
  virtual void LoadBoundObjectData(TESFile *) throw();
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *) throw();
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
  virtual bool SetFormEditorID(const char *) throw();
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate() throw();
  char formData[0x18];
};

class TESQuest : public TESForm {};
class BGSDialogueBranch;
class BGSKeyword;
class TESTopicInfo;

struct DIALOGUE_DATA {
  unsigned char cFlags;
  unsigned char cType;
  unsigned short sSubtype;
};
struct TopicTypeInfo_140618cc0 {
  unsigned char cType;
  char pad[39];
};
extern TopicTypeInfo_140618cc0 pTopicSubtypeData_0_eType[];

class TESTopic : public TESForm {
public:
  virtual bool Load(TESFile *pFile) throw();
  void SetTopicPriority(float afPriority) throw();
  __forceinline void SetJournalIndex(unsigned short asIndex) { uiJournalIndex = asIndex; }
  void *pFullNameVtbl;
  const char *pFullName;
  DIALOGUE_DATA m_Data;
  unsigned uiJournalIndex : 24;
  unsigned uiPriority : 8;
  BGSDialogueBranch *pOwnerBranch;
  TESQuest *pOwnerQuest;
  BGSKeyword *pSubtypeKeyword;
  TESTopicInfo **pTopicInfosA;
  void *pInfoTree;
  unsigned uiNumTopicInfos;
  unsigned uiTopicInfoAllocSize;
  unsigned uiFirstFileOffset;
  const char *cFormEditorID;
};
extern TESTopic *TESTopic_pLastTopic;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned) throw();
static inline unsigned HashFormPointer(const void *p) {
  unsigned value;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(value, reinterpret_cast<unsigned __int64>(p), 0);
  return value;
}
struct NoOpPreviousValueFunctor {};
struct QuestTopicTable {
  char header[32];
  void *entries;
  bool BSTScatterTableKernel_SetAt_TESTopic(void *, unsigned, TESTopic *const &, const unsigned &,
                     NoOpPreviousValueFunctor &) throw();
  void BSTScatterTableBase_Rehash_TESTopic() throw();
  __forceinline void Insert(TESTopic *const &key, const unsigned &value,
                            NoOpPreviousValueFunctor &previous) {
    const unsigned hash = HashFormPointer(key);
    while (!BSTScatterTableKernel_SetAt_TESTopic(entries, hash, key, value, previous))
      BSTScatterTableBase_Rehash_TESTopic();
  }
  __forceinline void SetAt(TESTopic *const &key, const unsigned &value, NoOpPreviousValueFunctor &previous) {
    Insert(key, value, previous);
  }
};
extern QuestTopicTable OldFileFormIDMap_at_8;

// src: PC_PDB_2019 0x140618cc0
bool TESTopic::Load(TESFile *pFile) throw() {
  if (TESFile_GetTESForm(pFile) != 0x4e)
    return false;
  if (uiFirstFileOffset == 0)
    uiFirstFileOffset = pFile->uiFileOffset;
  TESForm_LoadForm(this, pFile);
  union {
    unsigned uinumInfos;
    unsigned uiID;
    NoOpPreviousValueFunctor previous;
  } temp;
  int chunk;
  while ((chunk = TESFile_GetTESChunk(pFile)) != 0) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext context(0x62);
      MemoryManager::AutoScrapBuffer scrap(pFile->uiChunkSize, 8);
      char *buffer = static_cast<char *>(scrap.pPtr);
      TESFile_GetChunkData_void_u_int(pFile, buffer, pFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DAMV':
      TESForm_LoadVMData(this, pFile);
      break;
    case 'CFIT':
      if (uiNumTopicInfos == 0) {
        temp.uinumInfos = 0;
        TESFile_GetChunkData_void_u_int(pFile, &temp.uinumInfos, 4);
        if (temp.uinumInfos) {
          pTopicInfosA = new TESTopicInfo *[temp.uinumInfos];
          for (unsigned i = 0; i < temp.uinumInfos; ++i)
            pTopicInfosA[i] = 0;
        }
        uiTopicInfoAllocSize = temp.uinumInfos;
        uiNumTopicInfos = temp.uinumInfos;
      }
      break;
    case 'ATAD':
      TESFile_GetChunkData_void_u_int(pFile, &m_Data, 4);
      break;
    case 'DNBO':
      LoadBoundObjectData(pFile);
      break;
    case 'ETBO':
    case 'LMBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, pFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(&pFullNameVtbl, pFile);
      break;
    case 'MANB': {
      unsigned iid;
      TESFile_GetChunkData_void_u_int(pFile, &iid, 4);
      pOwnerBranch = reinterpret_cast<BGSDialogueBranch *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'MANS': {
      temp.uiID = 0;
      TESFile_GetChunkData_void_u_int(pFile, &temp.uiID, 4);
      m_Data.sSubtype = TESTopic_GetDialogueSubtypeFrom4CC(temp.uiID);
      if (m_Data.sSubtype == 0x7d)
        m_Data.sSubtype = 0;
      m_Data.cType = pTopicSubtypeData_0_eType[m_Data.sSubtype].cType;
      break;
    }
    case 'MANQ': {
      unsigned uiid;
      TESFile_GetChunkData_void_u_int(pFile, &uiid, 4);
      pOwnerQuest = reinterpret_cast<TESQuest *>(static_cast<uintptr_t>(uiid));
      uiid = static_cast<unsigned>(reinterpret_cast<uintptr_t>(pOwnerQuest));
      if (uiid) {
        TESForm_AddCompileIndex(uiid, TESForm_GetFile(this, -1));
        pOwnerQuest = dynamic_cast<TESQuest *>(TESForm_GetFormByNumericID(uiid));
        if (!pOwnerQuest)
          OldFileFormIDMap_at_8.SetAt(this, uiid, temp.previous);
      }
      break;
    }
    case 'MANP': {
      float fpriority = 0.0f;
      TESFile_GetChunkData_void_u_int(pFile, &fpriority, 4);
      SetTopicPriority(fpriority);
      break;
    }
    case 'MANK': {
      unsigned iid;
      TESFile_GetChunkData_void_u_int(pFile, &iid, 4);
      pSubtypeKeyword = reinterpret_cast<BGSKeyword *>(static_cast<uintptr_t>(iid));
      break;
    }
    case 'NRTP':
      LoadPreviewTransform(pFile);
      break;
    case 'XDIX': {
      int ijournalIndex;
      TESFile_GetChunkData_void_u_int(pFile, &ijournalIndex, 4);
      SetJournalIndex(static_cast<unsigned short>(ijournalIndex));
      break;
    }
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, pFile);
      break;
    }
    if (!TESFile_NextChunk(pFile))
      break;
  }
  TESForm_SetInitialized(this, false);
  TESTopic_pLastTopic = this;
  return true;
}
