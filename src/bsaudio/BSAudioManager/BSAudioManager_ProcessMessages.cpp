#include "BSSpinLock.h"
#include "enums/BSContainer.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class BSSafeSleep {
  unsigned uiCounter;

public:
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

class BSSoundMessage;
enum PROCESS_AUDIO_MESSAGE_RESULT { PAMR_PROCESSED, PAMR_DEFERRED, PAMR_THREAD_SUSPENDED };
class SoundMessageList {
public:
  BSSoundMessage *pHead, *pTail;
  SoundMessageList() : pHead(0), pTail(0) {}
  ~SoundMessageList();
  bool IsEmpty() const;
  BSSoundMessage *RemoveHead();
  void SwapContents(SoundMessageList &);
};
class SoundMessageStack {
public:
  void Push(BSSoundMessage *&);
  BSSoundMessage *Pop();
};
class BSGameSound {
public:
  char playbackState[0xa4];
  float fCurrentVolume;
  void SetVolume(float);
};
class BSAudioManager {
public:
  int iMessageListIndex, iMessageProcessingListIndex;
  SoundMessageList *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;

protected:
  void ProcessMessages();
  PROCESS_AUDIO_MESSAGE_RESULT ProcessMessage(BSSoundMessage *);
  void FreeMessage(BSSoundMessage *);
};
// The drained local list still has a cleanup call at scope exit.
extern void SoundMessageList_dtor(SoundMessageList *);
inline SoundMessageList::~SoundMessageList() { SoundMessageList_dtor(this); }
extern SoundMessageList DeferredMessages;
extern BSSpinLock MessageSpinLock;
enum MEM_CONTEXT { MC_AUDIO_SOUND = 47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern unsigned S11_BSAudioManager;
extern uint64_t uilastUpdateTime;

struct SoundNode {
  BSGameSound *Entries[6];
  SoundNode *pNodes[7];
  unsigned uiUsedEntries;
};
class ScrapHeap;
struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};
struct SoundSet : BSTObjectArenaScrapAlloc {
  unsigned Map_uiActiveEntry, Map_uiAllocatedSize;
  SoundNode *Map_pRoot;
  void *Map_pAvailNodes;
};
struct FadeTable;
struct UpdateFade {
  BSAudioManager *__this;
  uint64_t *uideltaMS;
};
struct UpdateCategory {
  uint64_t *uideltaMS;
  BSAudioManager *__this;
  SoundSet *soundsToTouch;
};
struct RefreshSoundVolume {};
struct RefreshEach {
  const RefreshSoundVolume *rFunctor;
};
extern FadeTable VolumeFadeMap_at_8, CategoryFadeMap_at_8, CategoryChangeCrossfadeM_at_8;
// Each fade table receives a callback with references to its update state.
extern void BSTScatterTableBase_ConditionalRemoveImpl_VolumeFadeDesc(FadeTable *, const UpdateFade &);
// The arena initializes its heap before the root allocation.
extern void BSTObjectArenaScrapAllocBase_ctor(BSTObjectArenaScrapAllocBase *);
extern void BSTScatterTableBase_ConditionalRemoveImpl_BSISoundCategory(FadeTable *, const UpdateCategory &);
extern void BSTScatterTableBase_ConditionalRemoveImpl_CategoryChangeCrossfade(FadeTable *, const UpdateCategory &);
// The child visitor returns one to continue.
extern int BSTBTreePolicy_IterateNode_BSGameSound(const SoundNode *, const RefreshEach &);
// Both traversal exits destroy the same set.
extern void BSTBTreePolicy_dtor_BSGameSound(SoundSet *);

class AutoMemContext {
public:
  MEM_CONTEXT iOldMemContext;
  AutoMemContext(MEM_CONTEXT memContext, bool overridable = true, const char *apFile = 0,
                 int aiLine = 0) {
    Enter(memContext, overridable, apFile, aiLine);
  }
  void Enter(MEM_CONTEXT memContext, bool, const char *, int) {
    iOldMemContext = etMemContextS;
    etMemContextS = memContext;
  }
  ~AutoMemContext() { Leave(); }
  void Leave() { etMemContextS = iOldMemContext; }
};
// src: PC_PDB_2019 0x141acdf00
void BSAudioManager::ProcessMessages() {
  AutoMemContext context(MC_AUDIO_SOUND);
  bool breturnFromThreadSuspension = false;
  BSSoundMessage *pmsg = 0;
  SoundMessageList *messages = pMessages[iMessageProcessingListIndex];
  if (DeferredMessages.pHead || DeferredMessages.pTail) {
    SoundMessageList localDeferredMessages;
    DeferredMessages.SwapContents(localDeferredMessages);
    while (localDeferredMessages.pHead || localDeferredMessages.pTail) {
      pmsg = localDeferredMessages.RemoveHead();
      if (ProcessMessage(pmsg) == PAMR_PROCESSED)
        pGarbageMessages->Push(pmsg);
    }
  }
  if (messages) {
    while (!messages->IsEmpty() && !breturnFromThreadSuspension) {
      pmsg = messages->RemoveHead();
      PROCESS_AUDIO_MESSAGE_RESULT eresult = ProcessMessage(pmsg);
      breturnFromThreadSuspension = eresult == PAMR_THREAD_SUSPENDED;
      if (eresult == PAMR_PROCESSED)
        pGarbageMessages->Push(pmsg);
    }
    if (!breturnFromThreadSuspension) {
      unsigned thread = GetCurrentThreadId();
      if (MessageSpinLock.owningThread == thread) {
        _InterlockedIncrement((long *)&MessageSpinLock.lockCount);
      } else {
        BSSafeSleep waiter;
        while (_InterlockedCompareExchange((long *)&MessageSpinLock.lockCount, 1, 0)) {
          waiter.Sleep();
        }
        MessageSpinLock.owningThread = thread;
        _mm_mfence();
      }
      iMessageListIndex = (iMessageListIndex - 1) & 1;
      iMessageProcessingListIndex = (iMessageListIndex - 1) & 1;
      MessageSpinLock.Unlock();
      while ((pmsg = pGarbageMessages->Pop()) != 0)
        FreeMessage(pmsg);
    }
  }
  if (!(S11_BSAudioManager & 1)) {
    S11_BSAudioManager |= 1;
    uilastUpdateTime = GetTickCount64();
  }
  uint64_t uicurTime = GetTickCount64();
  uint64_t uideltaMS = uicurTime - uilastUpdateTime;
  uilastUpdateTime = uicurTime;
  UpdateFade fade = {this, &uideltaMS};
  BSTScatterTableBase_ConditionalRemoveImpl_VolumeFadeDesc(&VolumeFadeMap_at_8, fade);
  SoundSet soundsToTouch;
  BSTObjectArenaScrapAllocBase_ctor(&soundsToTouch);
  soundsToTouch.Map_uiActiveEntry = 0;
  soundsToTouch.Map_uiAllocatedSize = 6;
  soundsToTouch.Map_pRoot = 0;
  soundsToTouch.Map_pAvailNodes = 0;
  SoundNode *node = static_cast<SoundNode *>(soundsToTouch.Allocate(128));
  node->uiUsedEntries = 0;
  node->pNodes[0] = 0;
  soundsToTouch.Map_pRoot = node;
  UpdateCategory category = {&uideltaMS, this, &soundsToTouch};
  BSTScatterTableBase_ConditionalRemoveImpl_BSISoundCategory(&CategoryFadeMap_at_8, category);
  UpdateCategory sound = {&uideltaMS, this, &soundsToTouch};
  BSTScatterTableBase_ConditionalRemoveImpl_CategoryChangeCrossfade(&CategoryChangeCrossfadeM_at_8, sound);
  const RefreshSoundVolume refresh = {};
  RefreshEach visitor = {&refresh};
  node = soundsToTouch.Map_pRoot;
  if (node && node->uiUsedEntries) {
    unsigned remaining = node->uiUsedEntries;
    BSGameSound **entry = node->Entries;
    SoundNode **child = node->pNodes;
    do {
      if (*child && BSTBTreePolicy_IterateNode_BSGameSound(*child, visitor) != BSContainer::Continue)
        goto finishedRefresh; // A stopped visitor skips the last child but still releases the tree.
      (*entry)->SetVolume((*entry)->fCurrentVolume);
      ++entry;
      ++child;
    } while (--remaining);
    if (*child)
      BSTBTreePolicy_IterateNode_BSGameSound(*child, visitor);
  }
finishedRefresh:
  BSTBTreePolicy_dtor_BSGameSound(&soundsToTouch);
}
