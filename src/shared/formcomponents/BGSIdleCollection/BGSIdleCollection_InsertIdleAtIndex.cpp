#include <string.h>
#include "MemoryManager.h"

inline void *operator new[](size_t aSize) {
  return MemoryManager::Instance().Allocate(aSize, 0, false);
}
inline void operator delete[](void *apMem) {
  MemoryManager::Instance().Deallocate(apMem, false);
}

extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(etMemContextS) { etMemContextS = category; }
  ~MemoryContext() { etMemContextS = previous; }
};

class TESIdleForm;

class BGSIdleCollection {
  void *vtable;
  unsigned char cIdleFlags, cIdleCount;
  TESIdleForm **pIdleArray;
  float fTimerCheckForIdle;

public:
  void InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex);
};

// src: PC_PDB_2019 0x140140550
void BGSIdleCollection::InsertIdleAtIndex(TESIdleForm *apIdle, unsigned aiIndex) {
  MemoryContext context(0x62);
  if (apIdle) {
    if (!cIdleCount) {
      cIdleCount = 1;
      pIdleArray = new TESIdleForm *[1];
      pIdleArray[0] = apIdle;
    } else {
      ++cIdleCount;
      if (aiIndex > static_cast<unsigned>(cIdleCount - 1))
        aiIndex = cIdleCount - 1;
      TESIdleForm **parray = new TESIdleForm *[cIdleCount];
      if (aiIndex)
        memcpy(parray, pIdleArray, aiIndex * sizeof(TESIdleForm *));
      parray[aiIndex] = apIdle;
      unsigned remaining = cIdleCount - aiIndex - 1;
      if (remaining)
        memcpy(&parray[aiIndex + 1], &pIdleArray[aiIndex], remaining * sizeof(TESIdleForm *));
      delete[] pIdleArray;
      pIdleArray = parray;
    }
  }
}
