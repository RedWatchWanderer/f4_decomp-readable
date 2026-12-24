// Functions of game/ai/movement/MovementControllerNPC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140f27500
namespace ns_MovementControllerNPC_ctor {
void BSTArrayBase_ctor(BSTArrayBase* p);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* p);

class MovementControllerAI {
public:
    MovementControllerAI(unsigned int a);
    virtual ~MovementControllerAI() {}
    unsigned char pad[0x118];
};

class IMovementMessageInterface { public: virtual ~IMovementMessageInterface() {} };
class IMovementMotionDrivenControl { public: virtual ~IMovementMotionDrivenControl() {} };
class IMovementSelectIdle { public: virtual ~IMovementSelectIdle() {} };
class IMovementDirectControl { public: virtual ~IMovementDirectControl() {} };
class IMovementPlannerDirectControl { public: virtual ~IMovementPlannerDirectControl() {} };
class IMovementQueryAnimDeltas { public: virtual ~IMovementQueryAnimDeltas() {} };

struct InitSpinLock : BSSpinLock {
    InitSpinLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct MovementMessage {};
struct MovementMessagePlayIdle {};
struct OptWarpToMessage {};

template <class T, class Allocator>
struct BSTArray {
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    Allocator allocator;
    BSTArrayBase base;
};

enum MOVEMENT_TYPE { MOVEMENT_TYPE_DEFAULT = 2 };
enum QUEUED_MOVEMENT_TYPE_CHANGE { QUEUED_NONE = 0 };

class MovementControllerNPC : public MovementControllerAI,
    public IMovementMessageInterface,
    public IMovementMotionDrivenControl,
    public IMovementSelectIdle,
    public IMovementDirectControl,
    public IMovementPlannerDirectControl,
    public IMovementQueryAnimDeltas
{
public:
    MovementControllerNPC(Actor* apControlledActor); // src: PC_PDB_2019 0x140f27500

private:
    InitSpinLock MessageLock;
    BSTArray<MovementMessage*, BSTArrayHeapAllocator> spMessagesA;
    BSTArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
    MovementMessagePlayIdle* spIdleMessage;
    Actor* pActor;
    MOVEMENT_TYPE eMovementType;
    QUEUED_MOVEMENT_TYPE_CHANGE eQueuedChange;
    bool bFlying;
    bool bControlsDriven;
    bool bDirectControl;
    bool bPlannerDirectControl;
    bool bSetLoaded;
    bool bFullSetLoaded;
    bool bStaticPath;
    bool bCurrentlyInSmallDeltaUpdate;
};

MovementControllerNPC::MovementControllerNPC(Actor* apControlledActor)
    : MovementControllerAI(apControlledActor ? apControlledActor->iFormID : 0),
      MessageLock(),
      spMessagesA(),
      WarpToMessagesA(),
      spIdleMessage(nullptr),
      pActor(apControlledActor),
      eMovementType(MOVEMENT_TYPE_DEFAULT),
      eQueuedChange(QUEUED_NONE),
      bFlying(false),
      bControlsDriven(false),
      bDirectControl(false),
      bPlannerDirectControl(false),
      bSetLoaded(false),
      bFullSetLoaded(false),
      bStaticPath(false),
      bCurrentlyInSmallDeltaUpdate(false)
{
}
}   // namespace ns_MovementControllerNPC_ctor

// @f4 0x140f28150
namespace ns_MovementControllerNPC_StopIdle {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 2 };
    struct Data { float fData; Data(float value) : fData(value) {} };
protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);
public:
    virtual ~ActionInput();
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    ACTIONPRIORITY ePriority;
    Data actionData;
};
class ActionOutput {
public:
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned int uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    BGSActionData(TESObjectREFR* ref, BGSAction* action, const Data& data)
        : ActionInput(kNormal, ref, action, 0, data), uiFlags(0) {}
    virtual ~BGSActionData() {}
    unsigned int uiFlags;
};
class TESActionData : public BGSActionData {
public:
    TESActionData(TESObjectREFR* ref, BGSAction* action, const Data& data) : BGSActionData(ref, action, data) {}
    virtual bool DoIt();
};
class IAnimationGraphManagerHolder {
public:
    bool SetGraphVariable(const BSFixedString&, float);
};
class BGSDefaultObjectManager {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    BGSAction* pObjectArray[394];
};
class MovementControllerNPC {
public:
    virtual bool StopIdle(float afIdleStopTime) const;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    TESObjectREFR* actor;
};
extern BSFixedString FixedStrings_strIdleStopTime;
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

// src: PC_PDB_2019 0x140f28150
bool MovementControllerNPC::StopIdle(float afIdleStopTime) const
{
    if (actor) {
        IAnimationGraphManagerHolder* holder = (IAnimationGraphManagerHolder*)((char*)actor + 0x48);
        holder->SetGraphVariable(FixedStrings_strIdleStopTime, afIdleStopTime);
        TESActionData action(actor, BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pObjectArray[70], ActionInput::Data(0.0f));
        return action.DoIt();
    }
    return false;
}
}   // namespace ns_MovementControllerNPC_StopIdle

// @f4 0x140f28620
namespace ns_MovementControllerNPC_GetSprinting {
class BSFixedString {
    const char* value;
public:
    BSFixedString(const char*);
    ~BSFixedString();
};

struct IMovementInterface {
    virtual ~IMovementInterface();
};

class IMovementSetSprinting : public IMovementInterface {
public:
    virtual void SetSprinting(bool) = 0;
    virtual bool GetSprinting() const = 0;
};

extern BSFixedString IMovementSetSprinting_QClassType_typeString;
extern unsigned int IMovementSetSprinting_QClassType_local_static_guard;
void atexit_IMovementSetSprinting_QClassType_typeString();

class MovementControllerAI {
public:
    virtual ~MovementControllerAI();
    virtual void UnknownMovementSlot1();
    virtual IMovementInterface* GetInterface(const BSFixedString&);
    virtual const IMovementInterface* GetInterface(const BSFixedString&) const;
};

class MovementControllerNPC : public MovementControllerAI {
public:
    bool GetSprinting() const;
};

// src: PC_PDB_2019 0x140f28620
bool MovementControllerNPC::GetSprinting() const {
    if (!(IMovementSetSprinting_QClassType_local_static_guard & 1)) {
        IMovementSetSprinting_QClassType_local_static_guard |= 1;
        new (&IMovementSetSprinting_QClassType_typeString) BSFixedString("IMovementSetSprinting");
        atexit(atexit_IMovementSetSprinting_QClassType_typeString);
    }
    bool bResult = false;
    const IMovementSetSprinting* sprinting = static_cast<const IMovementSetSprinting*>(GetInterface(IMovementSetSprinting_QClassType_typeString));
    if (sprinting) {
        bResult = sprinting->GetSprinting();
    }
    return bResult;
}
}   // namespace ns_MovementControllerNPC_GetSprinting

// @f4 0x140f28c40
namespace ns_MovementControllerNPC_SetAIDriven {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetAIDriven();
};

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28c40
void MovementControllerNPC::SetAIDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x0) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x0;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace ns_MovementControllerNPC_SetAIDriven

// @f4 0x140f28ce0
namespace ns_MovementControllerNPC_SetControlsDriven {
typedef uint64_t vfunc_t(...);

class MovementControllerNPC;
class MovementControllerNPC {
public:
    void SetControlsDriven();
};

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140f28ce0
void MovementControllerNPC::SetControlsDriven()
{
    uint8_t *self = (uint8_t *)this;
    char v2;
    uint8_t *v4;

    MemoryContextScope ctx0(0x4c);
    if (self[0x1a1] != (uint8_t)0x1) {
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)(self + 0x130) + 0x28)))((self + 0x130));
        self[0x1a1] = (uint8_t)0x1;
        v4 = self + 0x128;
        v2 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x20)))(v4));
        if (v2 != '\0') {
            (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x10)))(v4);
            return;
        }
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 8)))(v4);
    }
    return;
}
}   // namespace ns_MovementControllerNPC_SetControlsDriven

// @f4 0x140f28e20
namespace ns_MovementControllerNPC_SetFlying {
// src: PC_PDB_2019 0x140f28e20 (MovementControllerNPC::SetFlying, Game/AI/Movement/MovementControllerNPC.cpp)
// Runs in the AI memory context (0x4c). When the flying flag changes and the controller is motion driven, the
// motion-driven controls are set up again.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiSaved; }

    uint32_t uiSaved;
};

// src: RTTI (IMovementMotionDrivenControl); slot names from the MovementControllerNPC vtable for this interface
class IMovementMotionDrivenControl
{
public:
    virtual ~IMovementMotionDrivenControl();
    virtual void SetAnimationDriven();   // 01
    virtual void SetMotionDriven();      // 02
    virtual void Unk03();                // 03
    virtual bool IsMotionDriven();       // 04  reasoned: true for the motion-driven movement types
};

// src: PC_PDB_2019 (MovementControllerNPC: MovementControllerAI at 0, interfaces from 0x120)
class MovementControllerNPC
{
public:
    void SetFlying(bool abFlying);

    char MovementControllerAIBase[0x128];                     // 000 MovementControllerAI + IMovementMessageInterface
    IMovementMotionDrivenControl MotionDrivenControl;         // 128
    char OtherInterfaces[0x1a0 - 0x130];
    bool bFlying;                                             // 1a0
};

void MovementControllerNPC::SetFlying(bool abFlying)
{
    MemoryContextScope scope(0x4c);
    if (abFlying != bFlying)
    {
        bFlying = abFlying;
        if (MotionDrivenControl.IsMotionDriven())
            MotionDrivenControl.SetMotionDriven();
    }
}
}   // namespace ns_MovementControllerNPC_SetFlying

// @f4 0x140f29510
namespace ns_MovementControllerNPC_LoadGame {
class BGSLoadGameBuffer {};
class BGSLoadFormBuffer : public BGSLoadGameBuffer {};
class BSPathingStreamRead {
public:
  void Read(unsigned &value) { DoRead(value); }
  void Read(bool &value) { DoRead(value); }
  void Read(float &value) { DoRead(value); }
  void Read(NiPoint3 &value) {
    Read(value.x);
    Read(value.y);
    Read(value.z);
  }
  virtual bool DoRead(bool &);
  virtual bool DoRead(char &);
  virtual bool DoRead(unsigned char &);
  virtual bool DoRead(short &);
  virtual bool DoRead(unsigned short &);
  virtual bool DoRead(int &);
  virtual bool DoRead(unsigned &);
  virtual bool DoRead(__int64 &);
  virtual bool DoRead(unsigned __int64 &);
  virtual bool DoRead(float &);
  virtual bool DoRead(BSFixedString &);
  virtual ~BSPathingStreamRead();
};
class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *);
  virtual ~PathingStreamLoadGame();
  virtual unsigned GetDynamicDataVersionNumber() const;
  BGSLoadGameBuffer *apLoadGameBuffer;
};
class MovementMessage {
public:
  virtual ~MovementMessage();
  virtual unsigned GetMessageType() const;
  virtual unsigned GetClassType() const;
  virtual void Write(class BSPathingStreamWrite &) const;
  virtual void Read(BSPathingStreamRead &);
  volatile long uiRefCount;
};
class MovementMessagePlayIdle : public MovementMessage {
public:
  MovementMessagePlayIdle();
  char idleData[0xb8 - 0x10];
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *ptr) {
    MemoryManager::Instance().Deallocate(ptr, false);
  }
};
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPointer;
  void Set(T *next) {
    T *old = pPointer;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->uiRefCount);
      pPointer = next;
      if (old && !_InterlockedDecrement(&old->uiRefCount))
        delete old;
    }
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool SetSize(unsigned count);
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void Read(BSPathingStreamRead &);
};
struct OptWarpToMessage {
  BSPathingLocation Location;
  NiPoint3 Angle;
  unsigned uiMessageCount;
  void Read(BSPathingStreamRead &stream) {
    Location.Read(stream);
    stream.Read(Angle);
    stream.Read(uiMessageCount);
  }
};
struct IMovementInterface {
  virtual ~IMovementInterface();
};
class IMovementMotionDrivenControl : public IMovementInterface {
public:
  virtual ~IMovementMotionDrivenControl();
  virtual void SetAnimationDriven();
  virtual void SetMotionDriven();
};
class Actor;
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual bool RegisterInterface(const BSFixedString &,
                                 struct IMovementInterface &);
  virtual IMovementInterface *GetInterface(const BSFixedString &);
  virtual const IMovementInterface *GetInterface(const BSFixedString &) const;
  char controllerData[0x150 - 8];
  BSSpinLock MessageLock;
  BSTArray<BSTSmartPointer<MovementMessage>> spMessagesA;
  BSTArray<OptWarpToMessage> WarpToMessagesA;
  BSTSmartPointer<MovementMessagePlayIdle> spIdleMessage;
  Actor *pActor;
  enum MOVEMENT_TYPE { MOTION_DRIVEN = 1 };
  MOVEMENT_TYPE eMovementType;
  unsigned eQueuedChange;
  bool bFlying, bControlsDriven, bDirectControl, bPlannerDirectControl,
      bSetLoaded, bFullSetLoaded, bStaticPath;
  void LoadGame(BGSLoadFormBuffer &arStream);

private:
  void ForceCurrentMovementType(MOVEMENT_TYPE);
};
struct LoadAgent {
  MovementControllerNPC *pController;
};
struct LoadArbiter {
  MovementControllerNPC *pController;
};
template <class T, template <class> class Policy, unsigned N>
class BSTPathingFactoryManager {
public:
  static bool Read(BSPathingStreamRead &, BSTSmartPointer<T, Policy> &);
};
extern void ForEachArbiterInPathingStream_LoadArbiter(LoadArbiter &, BSPathingStreamRead &);
extern void ForEachAgentInPathingStream_LoadAgent(LoadAgent &, BSPathingStreamRead &);
extern BSFixedString IMovementSetTweener_TypeString;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned saved;
  MemoryContext(unsigned value) : saved(etMemContextS_2) {
    etMemContextS_2 = value;
  }
  ~MemoryContext() { etMemContextS_2 = saved; }
};

// src: PC_PDB_2019 0x140f29510
void MovementControllerNPC::LoadGame(BGSLoadFormBuffer &arStream) {
  MemoryContext context(76);
  PathingStreamLoadGame loadStream(&arStream);
  unsigned messageCount;
  loadStream.Read(messageCount);
  spMessagesA.SetSize(messageCount);
  for (unsigned i = 0; i < messageCount; ++i)
    BSTPathingFactoryManager<MovementMessage, BSTSmartPointerIntrusiveRefCount,
                             64>::Read(loadStream, spMessagesA[i]);

  unsigned warpCount;
  loadStream.Read(warpCount);
  WarpToMessagesA.SetSize(warpCount);
  for (unsigned i = 0; i < warpCount; ++i)
    WarpToMessagesA[i].Read(loadStream);
  unsigned temp;
  loadStream.Read(temp);
  eMovementType = static_cast<MOVEMENT_TYPE>(temp);
  loadStream.Read(bFlying);
  loadStream.Read(bControlsDriven);
  loadStream.Read(bDirectControl);
  loadStream.Read(bPlannerDirectControl);
  loadStream.Read(bSetLoaded);
  loadStream.Read(bFullSetLoaded);
  loadStream.Read(bStaticPath);
  ForceCurrentMovementType(eMovementType);
  LoadArbiter loadArbiters = {this};
  ForEachArbiterInPathingStream_LoadArbiter(loadArbiters, loadStream);
  LoadAgent loadAgents = {this};
  ForEachAgentInPathingStream_LoadAgent(loadAgents, loadStream);
  bool bshouldLoad = true;
  loadStream.Read(bshouldLoad);
  if (bshouldLoad) {
    spIdleMessage.Set(0);
    bool breadIdleMessage = false;
    loadStream.Read(breadIdleMessage);
    if (breadIdleMessage) {
      spIdleMessage.Set(new MovementMessagePlayIdle());
      spIdleMessage.pPointer->Read(loadStream);
    }
  }
  if (eMovementType == MOTION_DRIVEN) {
    IMovementMotionDrivenControl *control =
        static_cast<IMovementMotionDrivenControl *>(
            GetInterface(IMovementSetTweener_TypeString));
    if (control)
      control->SetMotionDriven();
  }
  if (loadStream.GetDynamicDataVersionNumber() >= 2 &&
      loadStream.GetDynamicDataVersionNumber() < 4) {
    bool temp = false;
    loadStream.Read(temp);
  }
}
}   // namespace ns_MovementControllerNPC_LoadGame

// @f4 0x140f298f0
namespace ns_MovementControllerNPC_ProcessMessages {
class MovementMessage {
public:
  virtual ~MovementMessage();
  long refCount;
};
struct MessagePtr {
  MovementMessage *ptr;
  MessagePtr(const MessagePtr &m) {
    if (m.ptr) {
      MovementMessage *p = m.ptr;
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    } else
      ptr = 0;
  }
  ~MessagePtr() {
    MovementMessage *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class BSPathingLocation {
  char pathData[0x30];

public:
  ~BSPathingLocation();
};
struct OptWarpToMessage {
  BSPathingLocation location;
  NiPoint3 rotation;
  unsigned index;
};
class MovementMessageWarpToLocation : public MovementMessage {
public:
  char warpData[0x50 - sizeof(MovementMessage)];
  MovementMessageWarpToLocation(const BSPathingLocation &, const NiPoint3 &);
  virtual ~MovementMessageWarpToLocation();
};
struct BSScrapArrayAllocator {
  void *heap, *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
template <class T, class A> struct MessageArray : A, BSTArrayBase {
  void clear() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      size = 0;
    }
  }
};
template <class T>
struct ScrapMessages : MessageArray<T, BSScrapArrayAllocator> {
  ScrapMessages() { BSTArrayBase_ctor(this); }
  ~ScrapMessages() {
    T *p = static_cast<T *>(this->data);
    if (p) {
      if (this->size) {
        size_t n = this->size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
};
extern bool BSTArray_CopyTo_MovementControllerNPC(void *, void *);
extern bool BSTArray_CopyTo_BSTArray_OptWarpToMessage_BSScrapArrayAllocator(void *, void *);
extern int Actor_GetProcessLevel(const Actor *);
extern int Actor_ProcessMessage(Actor *, const MovementMessage &);
extern int Actor_GetDesiredProcessLevel(const Actor *);
class MovementControllerNPC {
public:
  char movementState[0x150];
  BSSpinLock MessageLock;
  MessageArray<MessagePtr, BSTArrayHeapAllocator> spMessagesA;
  MessageArray<OptWarpToMessage, BSTArrayHeapAllocator> WarpToMessagesA;
  MovementMessage *spIdleMessage;
  Actor *pActor;
  int dispatch(const MovementMessage &message, int level) {
    int result = Actor_ProcessMessage(pActor, message);
    if (Actor_GetDesiredProcessLevel(pActor) != level ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 11) & 1) ||
        (static_cast<unsigned char>(pActor->iFormFlags >> 5) & 1))
      result = 0;
    return result;
  }
  void ProcessMessages();
};
// src: PC_PDB_2019 0x140f298f0
void MovementControllerNPC::ProcessMessages() {
  ScrapMessages<MessagePtr> messages;
  ScrapMessages<OptWarpToMessage> warpToMessages;
  {
    BSAutoLock<BSSpinLock> guard(MessageLock);
    BSTArray_CopyTo_MovementControllerNPC(&spMessagesA, &messages);
    spMessagesA.clear();
    BSTArray_CopyTo_BSTArray_OptWarpToMessage_BSScrapArrayAllocator(&WarpToMessagesA, &warpToMessages);
    WarpToMessagesA.clear();
  }
  if (pActor) {
    int level = Actor_GetProcessLevel(pActor);
    int result = 1;
    unsigned warp = 0;
    for (unsigned i = 0; i < messages.size && result == 1; ++i) {
      for (; warp < warpToMessages.size && warpToMessages[warp].index <= i &&
             result == 1;
           ++warp) {
        OptWarpToMessage &item = warpToMessages[warp];
        result = dispatch(
            MovementMessageWarpToLocation(item.location, item.rotation), level);
      }
      if (result == 1) {
        MessagePtr message = messages[i];
        if (message.ptr)
          result = dispatch(*message.ptr, level);
      }
    }
    for (; warp < warpToMessages.size && result == 1; ++warp) {
      OptWarpToMessage &item = warpToMessages[warp];
      result = dispatch(
          MovementMessageWarpToLocation(item.location, item.rotation), level);
    }
  }
}
}   // namespace ns_MovementControllerNPC_ProcessMessages

// @f4 0x140f29c90
namespace ns_MovementControllerNPC_HasNewPathMessage {
// src: PC_PDB_2019 0x140f29c90

namespace BSCRC32 {
enum ForceCaseMode { FCM_NONE = 0 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, unsigned int auiStart);
}

// MovementMessageNewPath::GetClassType's lazily computed type CRC (bss, runtime-initialized).
extern unsigned int MovementMessageNewPath_GetClassType_icrc;

class MovementMessage {
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const;  // forwards to GetType
    virtual unsigned int GetType() const = 0;

    volatile long iRefCount;
};

class MovementMessageNewPath : public MovementMessage {
public:
    static unsigned int GetClassType() {
        if (MovementMessageNewPath_GetClassType_icrc == 0) {
            BSCRC32::GenerateCRC(MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", BSCRC32::FCM_NONE, 0);
        }
        return MovementMessageNewPath_GetClassType_icrc;
    }
};

template <class T>
struct BSTSmartPointer {
    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

class MovementControllerNPC {
public:
    bool HasNewPathMessage() const;

    // MovementControllerAI and the six interface bases (0x000-0x150) are not modelled.
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    mutable BSSpinLock MessageLock;
    BSTArray<BSTSmartPointer<MovementMessage>, BSTArrayHeapAllocator> spMessagesA;
};

bool MovementControllerNPC::HasNewPathMessage() const
{
    BSAutoLock<BSSpinLock> lock(MessageLock);
    bool bFound = false;
    for (uint32_t i = 0; !bFound && i < spMessagesA.size; ++i) {
        MovementMessage* pMessage = spMessagesA[i].pObject;
        bFound = pMessage && pMessage->GetType() == MovementMessageNewPath::GetClassType();
    }
    return bFound;
}
}   // namespace ns_MovementControllerNPC_HasNewPathMessage

// @f4 0x140f2b8f0
namespace ns_BSTArray_Add_BSPathingLocation_NiPoint3_u_int {

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class BSNavmeshInfo;

// A 3-float point.  src: PC_PDB_2019 NiPoint3
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}

    float x;
    float y;
    float z;
};

// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);

    NiPoint3 Position;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A request to warp to a location.  src: PC_PDB_2019 OptWarpToMessage
struct OptWarpToMessage {
    OptWarpToMessage(const BSPathingLocation& arLocation, const NiPoint3& arAngle, uint32_t auiMessageCount)
        : Location(arLocation), Angle(arAngle), uiMessageCount(auiMessageCount)
    {
    }

    BSPathingLocation Location;
    NiPoint3 Angle;
    uint32_t uiMessageCount;
};

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140f2b8f0
class Unknown : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Add<const BSPathingLocation&, const NiPoint3&, unsigned int>: appends a message and returns its index.
    // src: PC_PDB_2019 0x140f2b8f0
    uint32_t BSTArray_Add_BSPathingLocation_NiPoint3_u_int(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2);
};

uint32_t Unknown::BSTArray_Add_BSPathingLocation_NiPoint3_u_int(const BSPathingLocation& aP0, const NiPoint3& aP1, uint32_t aP2)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(OptWarpToMessage));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        new (static_cast<OptWarpToMessage*>(data) + index) OptWarpToMessage(aP0, aP1, aP2);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPathingLocation_NiPoint3_u_int

// @f4 0x140f2baa0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSPathingLocation_NiPoint3_u_int {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3() {}
};
class BSPathingLocation;
extern void BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation*, const BSPathingLocation*);
class BSPathingLocation {
    NiPoint3 Location;
    const void* pNavMesh;
    const void* pNavMeshes;
    void* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation& rhs) { BSPathingLocation_ctor_BSPathingLocation(this, &rhs); }
};
struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned uiMessageCount;
    OptWarpToMessage(const BSPathingLocation& location, const NiPoint3& angle, unsigned count)
        : Location(location), Angle(angle), uiMessageCount(count) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1, class P2>
    void ConstructItems(unsigned, unsigned, P0, P1, P2);
};
template<> template<>
// src: PC_PDB_2019 0x140f2baa0
void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::ConstructItems<
    const BSPathingLocation&, const NiPoint3&, unsigned>(
    unsigned aiStartIndex, unsigned aiCount, const BSPathingLocation& aP0,
    const NiPoint3& aP1, unsigned aP2)
{
    OptWarpToMessage* next = static_cast<OptWarpToMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) OptWarpToMessage(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSPathingLocation_NiPoint3_u_int

// @f4 0x140f2de20
namespace ns_LoadArbiter_operator_call {

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

void BSFixedString_ctor_void(BSFixedString* string);

class Unknown_Arg {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40(bool* value);
};

void MovementArbiter_GetTypeFromSaveType(bool value, BSFixedString* string);

// A reference-counted object whose count sits at 0x08.
class Unknown_Object {
public:
    virtual ~Unknown_Object();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70(Unknown_Arg* arg);

    uint32_t refCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ptr {
public:
    Unknown_Ptr() : object(nullptr) {}
    ~Unknown_Ptr()
    {
        Unknown_Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }
    Unknown_Ptr& operator=(Unknown_Object* other)
    {
        if (other != object) {
            Unknown_Object* old = object;
            if (other) {
                _InterlockedIncrement(reinterpret_cast<long*>(&other->refCount));
            }
            object = other;
            if (old && !_InterlockedDecrement(reinterpret_cast<long*>(&old->refCount))) {
                delete old;
            }
        }
        return *this;
    }

    Unknown_Object* object;
};

class Unknown_Value {
public:
    virtual void Unk00();
    virtual Unknown_Object* Unk08();
};

struct Unknown_Entry {
    const char* key;
    Unknown_Value* value;
    Unknown_Entry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed);

// A manager holding a hash table of values keyed by name, its entries in a buffer of its own.
class Unknown140f2f950 {
public:
    Unknown_Entry* Find(const BSFixedString& key) const
    {
        Unknown_Entry* result = nullptr;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key.data, 0);
        if (entries) {
            Unknown_Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key.data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk14;
    Unknown_Entry* sentinel;
    Unknown_Entry buffer[32];
    Unknown_Entry* entries;
};

Unknown140f2f950* BSTSingletonImplicit_QInstance_MovementControllerNPC_2();

class Unknown1424ee570;
bool MovementControllerAI_GetMovementArbiter(Unknown1424ee570* owner, BSFixedString* name, Unknown_Ptr* out);

class Unknown140f2de20 {
public:
    Unknown1424ee570* unk00;

    int LoadArbiter_operator_call(Unknown_Arg* arg);
};

// Reads a flag from the argument and builds a name from it, then looks the object up by that name, first through the
// owner and then through the manager's table, and lets the object found read the argument.
int Unknown140f2de20::LoadArbiter_operator_call(Unknown_Arg* arg)
{
    int result = 1;
    BSFixedString name;
    BSFixedString_ctor_void(&name);
    bool flag;
    arg->Unk40(&flag);
    MovementArbiter_GetTypeFromSaveType(flag, &name);
    Unknown_Ptr object;
    if (!MovementControllerAI_GetMovementArbiter(unk00, &name, &object)) {
        Unknown_Object* found = nullptr;
        Unknown_Entry* entry = BSTSingletonImplicit_QInstance_MovementControllerNPC_2()->Find(name);
        if (entry) {
            Unknown_Value* value = entry->value;
            if (value) {
                found = value->Unk08();
            }
        }
        object = found;
    }
    if (object.object) {
        object.object->Unk70(arg);
    } else {
        result = 0;
    }
    return result;
}
}   // namespace ns_LoadArbiter_operator_call
