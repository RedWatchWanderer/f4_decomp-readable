#include "IKeywordFormBase.h"
#include "BaseFormComponent.h"
#include <stddef.h>

class ScrapHeap;
class TESFile;
class BGSKeyword;

extern __declspec(thread) unsigned int etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize) throw();
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
class MemoryManager;
extern ScrapHeap *MemoryManager_GetThreadScrapHeap(MemoryManager *self) throw();
extern void *ScrapHeap_Allocate(ScrapHeap *self, unsigned __int64 aSize, unsigned __int64 aAlignment) throw();
class MemoryManager {
public:
  ScrapHeap *GetThreadScrapHeap() { return MemoryManager_GetThreadScrapHeap(this); }
  void *AllocateScrap(unsigned __int64 aSize) { return ScrapHeap_Allocate(GetThreadScrapHeap(), aSize, 8); }
};
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern bool TESFile_NextChunk(TESFile *self) throw();
extern void ScrapHeap_Deallocate(ScrapHeap *self, void *apMem) throw();

class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* SourceFiles;
  unsigned int iFormFlags;
  unsigned int iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
  static void AddCompileIndex(unsigned int &aiID, TESFile *apFile) throw();
  static TESForm *GetFormByNumericID(unsigned int aiSearchID) throw();
};

inline MemoryManager *GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}
enum MemoryManagerAllocation { kMemoryManager };
inline void *operator new[](size_t aSize, MemoryManagerAllocation) {
  return MemoryManager_Allocate(GetMemoryManager(), aSize, 0, false);
}
struct MemoryContext {
  unsigned int uiPrevious;
  explicit MemoryContext(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
  ~MemoryContext() { etMemContextS = uiPrevious; }
};
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
  BGSKeyword **pKeywordsA;
  unsigned int uiNumKeywords;
  void Load(TESFile *apFile);
};

// src: PC_PDB_2019 0x1401410d0
void BGSKeywordForm::Load(TESFile *apFile) {
  MemoryContext context(98);
  if (apFile) {
    TESFile_GetChunkData_uint(apFile, &uiNumKeywords, 4);
    if (uiNumKeywords)
      pKeywordsA = new (kMemoryManager) BGSKeyword *[uiNumKeywords];
    TESFile_NextChunk(apFile);
    unsigned int uiindex = 0;
    unsigned int kwdBuffer[32];
    unsigned int *ptempArray = kwdBuffer;
    if (uiNumKeywords > 32)
      ptempArray = static_cast<unsigned int *>(GetMemoryManager()->AllocateScrap(sizeof(unsigned int) * uiNumKeywords));
    TESFile_GetChunkData_uint(apFile, ptempArray, uiNumKeywords * sizeof(unsigned int));
    for (unsigned int i = 0; i < uiNumKeywords; ++i) {
      unsigned int v = ptempArray[i];
      TESForm::AddCompileIndex(v, apFile);
      TESForm *pform = TESForm::GetFormByNumericID(v);
      if (pform && pform->cFormType == 4)
        pKeywordsA[uiindex++] = reinterpret_cast<BGSKeyword *>(pform);
    }
    if (uiNumKeywords > 32)
      ScrapHeap_Deallocate(GetMemoryManager()->GetThreadScrapHeap(), ptempArray);
    uiNumKeywords = uiindex;
  }
}
