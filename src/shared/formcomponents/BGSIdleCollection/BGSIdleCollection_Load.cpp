#include "f4_common.h"
void *operator new[](size_t);
void operator delete[](void *);

enum IdleChunk {
  IDLA = 'ALDI',
  IDLB = 'BLDI',
  IDLC = 'CLDI',
  IDLF = 'FLDI',
  IDLN = 'NLDI',
  IDLT = 'TLDI'
};
class TESIdleForm;
class TESFile {
public:
  char fileState[0x2b8];
  unsigned iChunkSize;
};
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_void_u_int(TESFile *self, void *apData, unsigned auiMaxSize);
extern void LoadBGSIdleCollectionHelper_LoadIdleArray(TESFile *apFile, unsigned char count,
                          TESIdleForm **&array);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS_2) {
    etMemContextS_2 = category;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void Load(TESFile *apFile);
  static bool IsIdleChunk(int chunk) {
    switch (chunk) {
    case IDLA:
    case IDLB:
    case IDLC:
    case IDLF:
    case IDLN:
    case IDLT:
      return true;
    default:
      return false;
    }
  }
};

// src: PC_PDB_2019 0x140140330
void BGSIdleCollection::Load(TESFile *apFile) {
  int chunk = TESFile_GetTESChunk(apFile);
  if (IsIdleChunk(chunk)) {
    switch (chunk) {
    case IDLF:
      TESFile_GetChunkData_void_u_int(apFile, &cIdleFlags, sizeof(cIdleFlags));
      break;
    case IDLC: {
      MemoryContext context(0x62);
      if (apFile->iChunkSize == 1) {
        TESFile_GetChunkData_void_u_int(apFile, &cIdleCount, sizeof(cIdleCount));
      } else {
        unsigned icount = 0;
        TESFile_GetChunkData_void_u_int(apFile, &icount, sizeof(icount));
        cIdleCount = static_cast<unsigned char>(icount);
      }
      if (cIdleCount) {
        if (pIdleArray)
          delete[] pIdleArray;
        pIdleArray = new TESIdleForm *[cIdleCount];
        memset(pIdleArray, 0, cIdleCount * sizeof(*pIdleArray));
      }
      break;
    }
    case IDLA:
      LoadBGSIdleCollectionHelper_LoadIdleArray(apFile, cIdleCount, pIdleArray);
      break;
    case IDLT:
      TESFile_GetChunkData_void_u_int(apFile, &fTimerCheckForIdle, sizeof(fTimerCheckForIdle));
      break;
    }
  }
}
