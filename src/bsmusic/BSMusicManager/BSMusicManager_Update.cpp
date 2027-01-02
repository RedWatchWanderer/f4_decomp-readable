#include "BSSpinLock.h"
#include "BSTArray.h"
#include "types/BSIMusicTrack.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
inline bool BSSpinLock::TryLock() {
  unsigned thread = GetCurrentThreadId();
  if (owningThread == thread) {
    _InterlockedIncrement((long *)&lockCount);
    return true;
  }
  bool acquired = _InterlockedCompareExchange((long *)&lockCount, 1, 0) == 0;
  if (acquired) {
    owningThread = thread;
    _mm_mfence();
  }
  return acquired;
}
class BSIMusicType {
public:
  virtual void DoUpdate();
  virtual void DoPlay();
  virtual void DoPause();
  virtual void DoFinish(bool);
  virtual void DoApplyDuckingAttenuation(unsigned short);
  virtual void DoClearDucking();
  virtual void DoPrepare();
  unsigned uiFlags;
  unsigned char ucPriority, ucPadding;
  unsigned short usDucksOtherMusicBy;
  float fFadeTime;
  unsigned uiCurrentTrackIndex;
  struct TrackArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
  } TrackHistoryA, TracksA;
  unsigned eTypeStatus;
  bool IsFlagSet(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern BSIMusicType *pCurrent;
extern BSIMusicType NoMusicType;
extern BSSpinLock MusicLock;
extern unsigned BSTBinaryHeap_MoveDown_BSIMusicType(void *, unsigned);
struct MusicHeap {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  void RemoveAt(unsigned i) {
    if (i == count.size - 1)
      --count.size;
    else {
      BSIMusicType *&item = Items()[i];
      BSIMusicType *&last = Items()[count.size - 1];
      BSIMusicType *tmp = item;
      item = last;
      last = tmp;
      --count.size;
      BSTBinaryHeap_MoveDown_BSIMusicType(this, i);
    }
  }
  BSIMusicType **Items() const {
    return static_cast<BSIMusicType **>(allocator.data);
  }
};
extern MusicHeap MusicQueue;
namespace BSMusicManager {
// src: PC_PDB_2019 0x142486f30
void Update() {
  if (!MusicLock.TryLock())
    return;
  if (pCurrent) {
    BSIMusicType *phighestPriorityMusic = 0;
    if (MusicQueue.count.size)
      phighestPriorityMusic = MusicQueue.Items()[0];
    if (phighestPriorityMusic != pCurrent) {
      bool bwasPaused = pCurrent->eTypeStatus == BSIMusicTrack::MS_PAUSED;
      bool duck = phighestPriorityMusic->IsFlagSet(5);
      if (duck)
        pCurrent->DoApplyDuckingAttenuation(phighestPriorityMusic->usDucksOtherMusicBy);
      else {
        if (pCurrent->eTypeStatus != BSIMusicTrack::MS_FINISHING && pCurrent->eTypeStatus != BSIMusicTrack::MS_FINISHED)
          pCurrent->DoFinish(phighestPriorityMusic->IsFlagSet(1));
      }
      if (!duck && pCurrent->eTypeStatus != BSIMusicTrack::MS_FINISHED)
        goto update;
      if (pCurrent->IsFlagSet(4)) {
        pCurrent->uiFlags &= ~16u;
        for (unsigned i = 0; i < MusicQueue.count.size; ++i) {
          if (MusicQueue.Items()[i] == pCurrent) {
            MusicQueue.RemoveAt(i);
            i = MusicQueue.count.size;
          }
        }
      }
      pCurrent = phighestPriorityMusic;
      if (pCurrent->eTypeStatus != BSIMusicTrack::MS_PLAYING) {
        pCurrent->DoPrepare();
        pCurrent->DoPlay();
      }
      pCurrent->DoClearDucking();
      if (bwasPaused)
        pCurrent->DoPause();
    } else if (pCurrent->eTypeStatus == BSIMusicTrack::MS_FINISHED && pCurrent->IsFlagSet(4)) {
      pCurrent->uiFlags &= ~16u;
      for (unsigned i = 0; i < MusicQueue.count.size; ++i) {
        if (MusicQueue.Items()[i] == pCurrent) {
          MusicQueue.RemoveAt(i);
          i = MusicQueue.count.size;
        }
      }
      pCurrent = &NoMusicType;
    } else if (pCurrent->eTypeStatus == BSIMusicTrack::MS_INACTIVE)
      pCurrent->DoPlay();
  update:
    pCurrent->DoUpdate();
  }
  MusicLock.Unlock();
}
} // namespace BSMusicManager
