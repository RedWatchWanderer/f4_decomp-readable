#include "f4_common.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>
#include <memory>
#include <new>
#include "BSTEventSource.h"
#include "BSTEventSink.h"
#include "BSFixedString.h"
#include "types/ScrapHeap.h"
#include "types/TESContainerChangedEvent.h"
#include "types/HolotapePlayEvent.h"

typedef unsigned __int64 VMHandle;
enum BSEventNotifyControl { kContinue, kStop };
class GameVM;
struct TESEquipEvent;

struct HolotapeChatterEvent {
  TESForm *spRef;
  void *strChatter;
  void *second;
  TESForm *spTapeRef;
  unsigned uiTapeBaseID;
  unsigned short usTapeUniqueID;
};

namespace BSScript {
class IStackCallbackFunctor {
public:
  virtual ~IStackCallbackFunctor();
  long refs;
  unsigned DecRefCount() { return _InterlockedDecrement(&refs); }
};
} // namespace BSScript

template <class T> class ScriptPointer {
  T *pPtr;
  static void ReleaseIfSet(T *p) {
    if (p && p->DecRefCount() == 0)
      delete p;
  }

public:
  ScriptPointer() : pPtr(0) {}
  ~ScriptPointer() { ReleaseIfSet(pPtr); }
};
typedef ScriptPointer<BSScript::IStackCallbackFunctor> Callback;

// Q14: the lambda's std::_Func_impl vtable is named by a hashed lambda type, so the function object is built by hand
// in the shape of VS2012's std::function allocator constructor (library L0247).
extern char std_Func_impl_vftable_lambda_ce7b2ef8;

namespace GameScript {
class InventoryEventHandler;
}
// The lambda's captures. Q14: the member-wise copy assignment is what keeps the vtable store ahead of the two
// capture stores, as in the game.
struct Closure {
  const HolotapeChatterEvent *pEvent;
  GameScript::InventoryEventHandler *pHandler;
  Closure &operator=(const Closure &c) {
    pEvent = c.pEvent;
    pHandler = c.pHandler;
    return *this;
  }
};
template <class T> class BSTThreadScrapSTLAllocator : public std::allocator<T> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
  BSTThreadScrapSTLAllocator() {}
  template <class U>
  BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U> &) {}
  ~BSTThreadScrapSTLAllocator() {}
  T *allocate(size_t count) {
    return static_cast<T *>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(
        count * sizeof(T), __alignof(T)));
  }
  void deallocate(T *, size_t) {}
};
template <>
class BSTThreadScrapSTLAllocator<void> : public std::allocator<void> {
public:
  template <class U> struct rebind {
    typedef BSTThreadScrapSTLAllocator<U> other;
  };
};

struct FuncImpl {
  void (**vtable)(FuncImpl *, bool);
  Closure closure;
  BSTThreadScrapSTLAllocator<FuncImpl> myalloc;
  void DeleteThis(bool deallocate) { vtable[4](this, deallocate); }
  FuncImpl(const Closure &c, const BSTThreadScrapSTLAllocator<FuncImpl> &ax = BSTThreadScrapSTLAllocator<FuncImpl>())
      : myalloc(ax) {
    vtable = reinterpret_cast<void (**)(FuncImpl *, bool)>(&std_Func_impl_vftable_lambda_ce7b2ef8);
    closure = c;
  }
};
struct ScrapFunction {
  void *Functor__Space[3];
  FuncImpl *Functor__Impl;
  ScrapFunction() : Functor__Impl(0) {}
  template <class A>
  ScrapFunction(std::allocator_arg_t, const A &ax, const Closure &c) {
    ResetAlloc(c, ax);
  }
  template <class A> void ResetAlloc(const Closure &c, A ax) { DoAlloc(c, ax); }
  template <class A> void DoAlloc(const Closure &c, A ax) {
    void *vptr = 0;
    FuncImpl *ptr = 0;
    if (sizeof(FuncImpl) <= sizeof(Functor__Space)) {
      vptr = &Functor__Space;
      ptr = ::new (vptr) FuncImpl(c);
    } else {
      typename A::template rebind<FuncImpl>::other al = ax;
      vptr = al.allocate(1);
      ptr = ::new (vptr) FuncImpl(c, al);
    }
    Functor__Impl = ptr;
  }
  ~ScrapFunction() {
    if (Functor__Impl) {
      Functor__Impl->DeleteThis(Functor__Impl != reinterpret_cast<FuncImpl *>(this));
      Functor__Impl = 0;
    }
  }
};

struct HandlePolicy {
  void **methods;
  VMHandle GetHandle(unsigned type, const void *obj) {
    typedef VMHandle (*Get)(HandlePolicy *, unsigned, const void *);
    return reinterpret_cast<Get>(methods[7])(this, type, obj);
  }
};

namespace BSScript {
class IVirtualMachine {
public:
  void **methods;
  void SendEvent(VMHandle handle, const BSFixedString &name,
                 const ScrapFunction &args, const ScrapFunction &filter,
                 const Callback &callback) {
    typedef void (*Send)(IVirtualMachine *, VMHandle, const BSFixedString &,
                         const ScrapFunction &, const ScrapFunction &,
                         const Callback &);
    reinterpret_cast<Send>(methods[43])(this, handle, name, args, filter,
                                        callback);
  }
};
} // namespace BSScript
using BSScript::IVirtualMachine;

extern VMHandle GameScript_HandlePolicy_GetHandleForInventoryID(unsigned short, unsigned);
extern void GameVM_SendEventToRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const ScrapFunction &, const ScrapFunction &,
                          const Callback &);
extern void GameVM_SendEventToObjectAndRelated(const GameVM *, VMHandle, const BSFixedString &,
                          const ScrapFunction &, const ScrapFunction &,
                          const Callback &);
extern BSFixedString sOnHolotapeChatterEventC;
extern __declspec(thread) unsigned etMemContextS;

struct ScriptContext {
  unsigned previous;
  ScriptContext() : previous(etMemContextS) { etMemContextS = 18; }
  ~ScriptContext() { etMemContextS = previous; }
};

namespace GameScript {
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
  char singleton;
  GameVM &rGameVM;
  HandlePolicy &rHandlePolicy;
  IVirtualMachine *pVM;

public:
  virtual BSEventNotifyControl
  ProcessEvent(const HolotapeChatterEvent &arEvt,
               BSTEventSource<HolotapeChatterEvent> *);
};

// src: PC_PDB_2019 0x141327640
BSEventNotifyControl
InventoryEventHandler::ProcessEvent(const HolotapeChatterEvent &arEvt,
                                    BSTEventSource<HolotapeChatterEvent> *) {
  ScriptContext context;
  {
    VMHandle hobjHandle = rHandlePolicy.GetHandle(arEvt.spRef->cFormType,
                                              arEvt.spRef);
    ScrapFunction filter;
    Closure c = {&arEvt, this};
    ScrapFunction args(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), c);
    GameVM_SendEventToObjectAndRelated(&rGameVM, hobjHandle, sOnHolotapeChatterEventC, args, filter, Callback());
  }
  if (arEvt.usTapeUniqueID || arEvt.spTapeRef) {
    bool bhasValidUniqueID = arEvt.usTapeUniqueID != 0;
    if (bhasValidUniqueID) {
      VMHandle effect = GameScript_HandlePolicy_GetHandleForInventoryID(arEvt.usTapeUniqueID, arEvt.uiTapeBaseID);
      ScrapFunction filter;
      Closure c = {&arEvt, this};
      ScrapFunction args(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), c);
      pVM->SendEvent(effect, sOnHolotapeChatterEventC, args, filter, Callback());
    }
    if (arEvt.spTapeRef) {
      VMHandle handle =
          rHandlePolicy.GetHandle(arEvt.spTapeRef->cFormType, arEvt.spTapeRef);
      if (bhasValidUniqueID) {
        ScrapFunction filter;
        Closure c = {&arEvt, this};
        ScrapFunction args(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), c);
        GameVM_SendEventToRelated(&rGameVM, handle, sOnHolotapeChatterEventC, args, filter,
                      Callback());
      } else {
        ScrapFunction filter;
        Closure c = {&arEvt, this};
        ScrapFunction args(std::allocator_arg, BSTThreadScrapSTLAllocator<void>(), c);
        GameVM_SendEventToObjectAndRelated(&rGameVM, handle, sOnHolotapeChatterEventC, args, filter,
                      Callback());
      }
    }
  }
  return kContinue;
}
} // namespace GameScript
