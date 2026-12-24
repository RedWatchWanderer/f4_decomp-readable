// Functions of shared/tesforms/world/TESObjectCELL in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include <intrin.h>

// @f4 0x1403be790
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_SkipVisibleDistantFadeForLoadedCells {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class TESObjectREFR;
template <class T>
class NiPointer {
public:
  T *ptr;
};

class TESObjectCELL;
class TES {
public:
  char pad00[0x68];
  TESObjectCELL **pInteriorBuffer;
};
extern TES *tes_2;
extern unsigned int TES_GetExteriorBufferSize(TES const *self); // TES::GetInteriorBufferSize

struct LOADED_CELL_DATA {
  char pad00[0x1f8];
  unsigned __int64 uiVisibleDistantFadeInTime;
  char pad200[8];
  int iQueuedDistantRefCount;
};

extern int SkipVisibleDistantFadeFunc(NiPointer<TESObjectREFR> &aspRef);

struct BSSafeSleep {
  unsigned uiAttempts;
  BSSafeSleep() : uiAttempts(0) {}
  void Wait() {
    if (uiAttempts < 10000) {
      ++uiAttempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};

// BSSpinLock::Lock as the game inlines it here (BSSpinLock.h declares it out of line).
static inline void LockCell(BSSpinLock &lock) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lock.lockCount;
  if (lock.owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep sleeper;
    while (_InterlockedCompareExchange(count, 1, 0))
      sleeper.Wait();
    lock.owningThread = thread;
    _mm_mfence();
  }
}

class TESObjectCELL {
public:
  char pad00[0x70];
  BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;
  char pad88[0xc0 - 0x88];
  BSSpinLock kSpinLock;
  void *pWorldSpace;
  LOADED_CELL_DATA *pLoadedData;
  static void SkipVisibleDistantFadeForLoadedCells();

private:
  void CellRefLockEnter();
};

// src: PC_PDB_2019 0x1403be790
void TESObjectCELL::SkipVisibleDistantFadeForLoadedCells() {
  for (unsigned i = 0; i < TES_GetExteriorBufferSize(tes_2); ++i) {
    TESObjectCELL *pCell = tes_2->pInteriorBuffer[i];
    if (pCell) {
      pCell->pLoadedData->uiVisibleDistantFadeInTime = 0;
      pCell->pLoadedData->iQueuedDistantRefCount = 0;
      pCell->CellRefLockEnter();
      LockCell(pCell->kSpinLock);
      int result = 1;
      for (int j = pCell->ReferencesA.size - 1; j >= 0 && result == 1; --j)
        result = SkipVisibleDistantFadeFunc(static_cast<NiPointer<TESObjectREFR> *>(pCell->ReferencesA.QBuffer())[static_cast<unsigned>(j)]);
      pCell->kSpinLock.Unlock();
      pCell->kSpinLock.Unlock();
    }
  }
}
}   // namespace ns_TESObjectCELL_SkipVisibleDistantFadeForLoadedCells
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
