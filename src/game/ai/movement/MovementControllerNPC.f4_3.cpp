// Functions of game/ai/movement/MovementControllerNPC in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSSpinLock.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSmallArrayHeapAllocator_16.h"
#include "BSTSmallArrayHeapAllocator_8.h"
#include <intrin.h>
#include <new>

// @f4 0x140f28eb0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementControllerNPC_SaveGame {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class Actor;
// The animation test takes the actor returned by the buffer as its only argument.
extern bool Actor_ShouldSaveAnimationData(const Actor *self);
class TESForm;
class TESObjectREFR;

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  virtual TESForm *GetForm();
  virtual TESObjectREFR *GetReference();
  virtual Actor *GetActor();
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

namespace BSPathingStream { template <class T> struct Trait; }
class BSPathingStreamWrite {
public:
  virtual ~BSPathingStreamWrite();
  template <class T> bool Write(const T &arValue) { return BSPathingStream::Trait<T>::Write(*this, arValue); }
  virtual bool WriteFloat(float afValue);
  virtual void Reserved02();
  virtual void Reserved03();
  virtual bool WriteUInt(unsigned auiValue);
  virtual void Reserved05();
  virtual void Reserved06();
  virtual void Reserved07();
  virtual void Reserved08();
  virtual void Reserved09();
  virtual bool WriteBool(bool abValue);
};

namespace BSPathingStream {
template <> struct Trait<float> {
  static bool Write(BSPathingStreamWrite &arStream, const float &arValue) {
    return arStream.WriteFloat(arValue);
  }
};
template <> struct Trait<bool> {
  static bool Write(BSPathingStreamWrite &arStream, const bool &arValue) {
    return arStream.WriteBool(arValue);
  }
};
template <> struct Trait<unsigned> {
  static bool Write(BSPathingStreamWrite &arStream, const unsigned &arValue) {
    return arStream.WriteUInt(arValue);
  }
};
template <> struct Trait<NiPoint3> {
  static bool Write(BSPathingStreamWrite &arStream, const NiPoint3 &arValue) {
    arStream.Write(arValue.x);
    arStream.Write(arValue.y);
    return arStream.Write(arValue.z);
  }
};
}

class PathingStreamSaveGame : public BSPathingStreamWrite {
public:
  PathingStreamSaveGame(BGSSaveGameBuffer *apBuffer);
  virtual ~PathingStreamSaveGame();
  BGSSaveGameBuffer *pBuffer;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
  virtual ~MovementMessage();
  virtual unsigned GetMessageType() const;
  virtual unsigned GetClassType() const;
  virtual void Save(BSPathingStreamWrite &arStream) const;
};
class MovementMessagePlayIdle : public MovementMessage {};

extern unsigned MovementMessagePlayIdle_GetClassType();
extern unsigned MovementMessageWarpToLocation_GetClassType();

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld) {
      if (_InterlockedDecrement(reinterpret_cast<long *>(&pOld->uiRefCount)) == 0)
        delete pOld;
    }
  }
  operator bool() const { return pPtr != 0; }
  T *get() const { return pPtr; }
  T *operator->() const { return get(); }
  T *pPtr;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  template <class T2, class Allocator2> BSTArray(const BSTArray<T2, Allocator2> &aOther);
  ~BSTArray() {
    if (QData()) {
      Destruct(QData(), size);
      this->Deallocate();
      size = 0;
    }
  }
  static void Destruct(T *apItems, unsigned auiCount) {
    for (unsigned i = 0; i < auiCount; ++i)
      apItems[i].~T();
  }
  T *QData() { return static_cast<T *>(this->QBuffer()); }
  const T *QData() const { return const_cast<BSTArray *>(this)->QData(); }
  unsigned QSize() const { return size; }
  bool QEmpty() const { return QSize() == 0; }
  T &operator[](unsigned auiIndex) { return QData()[auiIndex]; }
  const T &operator[](unsigned auiIndex) const { return QData()[auiIndex]; }
  const T *begin() const { return QEmpty() ? 0 : QData(); }
  const T *end() const { return QEmpty() ? 0 : QData() + QSize(); }
  void Clear() {
    if (QData()) {
      Destruct(QData(), size);
      size = 0;
    }
  }
  bool Reserve(unsigned auiCount) { return InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T)); }
  static void Construct(T *apDst, const T &arSrc) {
    new (apDst) T(arSrc);
  }
  unsigned Add(const T &aValue) {
    unsigned uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
    if (uiIndex != 0xffffffff)
      Construct(&QData()[uiIndex], aValue);
    return uiIndex;
  }
  void Remove(unsigned auiIndex) {
    if (size == 1) {
      Clear();
    } else {
      QData()[auiIndex].~T();
      MoveItems(QData(), auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
      --size;
    }
  }
};

// The location copy and destruction calls receive the embedded location as their first argument.
extern void BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation &aRhs);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern void BSPathingLocation_Write(const BSPathingLocation *self, BSPathingStreamWrite &aStream);

struct OptWarpToMessage {
  BSPathingLocation Location;
  NiPoint3 Angle;
  unsigned uiMessageCount;
  OptWarpToMessage(const OptWarpToMessage &aRhs) {
    BSPathingLocation_ctor_BSPathingLocation(&Location, aRhs.Location);
    Angle = aRhs.Angle;
    uiMessageCount = aRhs.uiMessageCount;
  }
  ~OptWarpToMessage() { BSPathingLocation_dtor(&Location); }
};

namespace {
struct SaveArbiter {
  BSPathingStreamWrite *pStream;
};
struct SaveAgent {
  BSPathingStreamWrite *pStream;
};
}

class MovementControllerAI : public BSIntrusiveRefCounted {
public:
  class ActiveArbiterSmartPtr;
  class ActiveAgentSmartPtr;
  typedef BSTArray<ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> > ActiveArbiterArray;
  typedef BSTArray<ActiveAgentSmartPtr, BSTSmallArrayHeapAllocator<8> > ActiveAgentArray;

  virtual ~MovementControllerAI();
  ActiveArbiterArray spArbitersA;
  ActiveAgentArray spAgentsA;
  char Interfaces[0x120 - 0x48];
};

// Each call takes the active array and the address of its stream visitor.
extern int BSTArray_ForEach_SaveArbiter(const MovementControllerAI::ActiveArbiterArray *self, SaveArbiter &functor);
extern int BSTArray_ForEach_SaveAgent(const MovementControllerAI::ActiveAgentArray *self, const SaveAgent &functor);

template <class MessageArray>
__forceinline void SaveMessages(BSPathingStreamWrite &arStream, const MessageArray &arMessages) {
  unsigned uiMessageCount = arMessages.QSize();
  arStream.Write(uiMessageCount);
  for (unsigned i = 0; i < uiMessageCount; ++i) {
    const BSTSmartPointer<MovementMessage> &rspMessage = arMessages[i];
    if (rspMessage) {
      arStream.Write(rspMessage->GetClassType());
      rspMessage->Save(arStream);
    } else {
      arStream.Write(0u);
    }
  }
}

template <class WarpArray>
__forceinline void SaveWarpMessages(BSPathingStreamWrite &arStream, const WarpArray &arWarpToMessages) {
  unsigned uiWarpCount = arWarpToMessages.QSize();
  arStream.Write(uiWarpCount);
  for (unsigned i = 0; i < uiWarpCount; ++i) {
    const OptWarpToMessage &rMessage = arWarpToMessages[i];
    BSPathingLocation_Write(&rMessage.Location, arStream);
    arStream.Write(rMessage.Angle);
    arStream.Write(rMessage.uiMessageCount);
  }
}

class MovementControllerNPC : public MovementControllerAI {
public:
  char aInterfaces[0x150 - 0x120];
  BSSpinLock MessageLock;
  BSTArray<BSTSmartPointer<MovementMessage>, BSTArrayHeapAllocator> spMessagesA;
  BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
  BSTSmartPointer<MovementMessagePlayIdle> spIdleMessage;
  Actor *pActor;
  unsigned eMovementType;
  unsigned eQueuedChange;
  bool bFlying;
  bool bControlsDriven;
  bool bDirectControl;
  bool bPlannerDirectControl;
  bool bSetLoaded;
  bool bFullSetLoaded;
  bool bStaticPath;
  bool bCurrentlyInSmallDeltaUpdate;

  void SaveGame(BGSSaveFormBuffer &arStream) const;
};

// src: PC_PDB_2019 0x140f28eb0
void MovementControllerNPC::SaveGame(BGSSaveFormBuffer &arStream) const {
  PathingStreamSaveGame saveStream(&arStream);
  Actor *pSavedActor = arStream.GetActor();
  if (pSavedActor && Actor_ShouldSaveAnimationData(pSavedActor)) {
    SaveMessages(saveStream, spMessagesA);
    SaveWarpMessages(saveStream, WarpToMessagesA);
  } else {
    BSTArray<BSTSmartPointer<MovementMessage>, BSScrapArrayAllocator> messagesToSave(spMessagesA);
    BSTArray<OptWarpToMessage, BSScrapArrayAllocator> warpToMessagesToSave;
    warpToMessagesToSave.Reserve(WarpToMessagesA.QSize());
    const OptWarpToMessage *pBegin = WarpToMessagesA.begin(), *pEnd = WarpToMessagesA.end();
    for (const OptWarpToMessage *pMessage = pBegin; pMessage != pEnd; ++pMessage)
      warpToMessagesToSave.Add(*pMessage);

    unsigned uiClassType = MovementMessagePlayIdle_GetClassType();
    for (unsigned i = 0; i < messagesToSave.QSize(); ++i) {
      if (messagesToSave[i] && messagesToSave[i]->GetClassType() == uiClassType) {
        messagesToSave.Remove(i);
        for (unsigned j = 0; j < warpToMessagesToSave.QSize(); ++j) {
          if (warpToMessagesToSave[j].uiMessageCount > i)
            --warpToMessagesToSave[j].uiMessageCount;
        }
        --i;
      }
    }
    if (uiClassType == MovementMessageWarpToLocation_GetClassType())
      warpToMessagesToSave.Clear();
    SaveMessages(saveStream, messagesToSave);
    SaveWarpMessages(saveStream, warpToMessagesToSave);
  }

  saveStream.Write(eMovementType);
  saveStream.Write(bFlying);
  saveStream.Write(bControlsDriven);
  saveStream.Write(bDirectControl);
  saveStream.Write(bPlannerDirectControl);
  saveStream.Write(bSetLoaded);
  saveStream.Write(bFullSetLoaded);
  saveStream.Write(bStaticPath);

  saveStream.Write(spArbitersA.size);
  SaveArbiter saveArbiters;
  saveArbiters.pStream = &saveStream;
  BSTArray_ForEach_SaveArbiter(&spArbitersA, saveArbiters);
  saveStream.Write(spAgentsA.size);
  SaveAgent saveAgents;
  saveAgents.pStream = &saveStream;
  BSTArray_ForEach_SaveAgent(&spAgentsA, saveAgents);

  if (pSavedActor && Actor_ShouldSaveAnimationData(pSavedActor)) {
    saveStream.Write(true);
    if (spIdleMessage) {
      saveStream.Write(true);
      spIdleMessage->Save(saveStream);
    } else {
      saveStream.Write(false);
    }
  } else {
    saveStream.Write(false);
  }
}
}   // namespace ns_MovementControllerNPC_SaveGame
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
