// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"

// @f4 0x1424ef460
namespace ns_BSTArray_Add_MovementControllerAI {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown_Object {
public:
    virtual ~Unknown_Object();

    uint32_t refCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    Unknown_Ref(const Unknown_Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }

    Unknown_Object* object;
};

// An item of the array: a held object whose pointer carries a flag in its lowest bit.
struct Unknown_Item {
    Unknown_Item(const Unknown_Ref& ref, bool flag) : ref(ref)
    {
        Bits() &= ~static_cast<uintptr_t>(1);
        Bits() |= static_cast<uintptr_t>(flag);
    }

    uintptr_t& Bits() { return *reinterpret_cast<uintptr_t*>(&ref.object); }

    Unknown_Ref ref;
};

// The allocator of a BSTSmallArray with room for one item in place: the top bit of the capacity word says the item
// is in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown_Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData;
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

inline void Unknown_Construct(Unknown_Item* item, Unknown_Ref ref, bool flag)
{
    new (item) Unknown_Item(ref, flag);
}

// A BSTSmallArray of flagged references.
class Unknown {
public:
    Unknown_Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown_Item*>(items);
    }
    Unknown_Item& operator[](uint32_t index) { return Data()[index]; }

    uint32_t BSTArray_Add_MovementControllerAI(Unknown_Ref ref, bool flag);

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Adds a flagged reference at the end; returns its index.
uint32_t Unknown::BSTArray_Add_MovementControllerAI(Unknown_Ref ref, bool flag)
{
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 8);
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != 0xffffffff) {
        Unknown_Construct(&(*this)[index], ref, flag);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MovementControllerAI

// @f4 0x1424ef550
namespace ns_BSTArray_Add_MovementControllerAI_2 {
// src: PC_PDB_2019 0x1424ef550

class MovementArbiter;
struct BSTSmartPointerIntrusiveRefCount {};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
    public:
        unsigned __int64 m_value;
    };
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : pPtr(o.pPtr) {
        if (pPtr) _InterlockedIncrement(&((RefCountedBase*)pPtr)->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

template <unsigned int NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };
    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

extern "C" { extern char BSTArrayBase_IAllocatorFunctor_vftable[]; }

// src: PC_PDB_2019 0x1424ef550
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(
        (BSTSmallArrayHeapAllocator<16>*)this);
    uint32_t index = ((BSTArrayBase*)((char*)this + 24))->AddUninitialized(
        functor, ((BSTSmallArrayHeapAllocator<16>*)this)->capacity & 0x7fffffffu, 8);
    *(void**)&functor = (void*)BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != (uint32_t)-1) {
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> value(aP0);
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>* pv = &value;
        MovementControllerAI::ActiveArbiterSmartPtr* item =
            (MovementControllerAI::ActiveArbiterSmartPtr*)((BSTSmallArrayHeapAllocator<16>*)this)->Data() + index;
        if (item) {
            item->m_value = (unsigned __int64)pv->pPtr;
            if (pv->pPtr) _InterlockedIncrement(&((RefCountedBase*)pv->pPtr)->refCount);
            item->m_value &= ~1ull;
            item->m_value |= (unsigned char)aP1;
        }
    }
    return index;
}

template uint32_t BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> >::Add<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool);
}   // namespace ns_BSTArray_Add_MovementControllerAI_2

// @f4 0x1424f1860
namespace ns_MovementControllerAI_KillAgentFunctor_operator_call {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

template <class A, class B> struct BSTTuple {
  A first;
  B second;
};

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  const T *GetData() const { return static_cast<const T *>(data); }
  const T &operator[](unsigned int aiIndex) const { return GetData()[aiIndex]; }
};

class MovementArbiter {
public:
  virtual ~MovementArbiter();
  virtual void *GetArbiterType();
  virtual void unresolved_vfunc_2();
  virtual void unresolved_vfunc_3();
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void unresolved_vfunc_8();
  virtual void unresolved_vfunc_9();
  virtual void unresolved_vfunc_10();
  virtual void unresolved_vfunc_11();
  virtual void unresolved_vfunc_12();
  virtual void unresolved_vfunc_13();
  virtual void unresolved_vfunc_14();
  virtual void unresolved_vfunc_15();
  virtual void DetachAgent(class BSTSmartPointerMovementAgent &arAgent);
  long refCount;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual void *CanDetach(void *apArbiterType);
  virtual void unresolved_vfunc_4();
  virtual void unresolved_vfunc_5();
  virtual void unresolved_vfunc_6();
  virtual void unresolved_vfunc_7();
  virtual void Kill0();
  virtual void Kill1();
  virtual void Kill2();
  long refCount;
};

class BSTSmartPointerMovementAgent {
public:
  MovementAgent *pObject;
  explicit BSTSmartPointerMovementAgent(MovementAgent *apObject) : pObject(apObject) {
    if (apObject)
      _InterlockedIncrement(&apObject->refCount);
  }
  ~BSTSmartPointerMovementAgent() {
    MovementAgent *pagent = pObject;
    if (pagent && _InterlockedDecrement(&pagent->refCount) == 0)
      delete pagent;
  }
  operator MovementAgent *() const { return pObject; }
  MovementAgent *operator->() const { return pObject; }
};

// @f4-second-body 0x1424f3200
unsigned int TupleFirstIndexMapping_BSTTuple_u_int_u_int(const BSTTuple<unsigned int, unsigned int> &arTuple) {
  return arTuple.first;
}

class MovementControllerAI {
public:
  class ActiveAgentSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementAgent *Get() const { return reinterpret_cast<MovementAgent *>(taggedPointer & ~uintptr_t(1)); }
    MovementAgent *operator->() const { return Get(); }
    void ClearFlag() { taggedPointer &= ~uintptr_t(1); }
  };
  class ActiveArbiterSmartPtr {
  public:
    uintptr_t taggedPointer;
    MovementArbiter *Get() const { return reinterpret_cast<MovementArbiter *>(taggedPointer & ~uintptr_t(1)); }
  };

  struct SmallArbiterArray {
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union {
      void *heap;
      ActiveArbiterSmartPtr local[2];
    };
    unsigned int size;
    const ActiveArbiterSmartPtr &operator[](unsigned int aiIndex) const {
      const ActiveArbiterSmartPtr *pitems = uiUsingInternalBuffer ? local : static_cast<const ActiveArbiterSmartPtr *>(heap);
      return pitems[aiIndex];
    }
  };

  struct KillAgentFunctor {
    struct DetachAgentFromArbiter {
      BSTSmartPointerMovementAgent spAgent;
      explicit DetachAgentFromArbiter(MovementAgent *apAgent) : spAgent(apAgent) {}
      BSContainer::ForEachResult operator()(MovementArbiter *apArbiter) {
        if (spAgent->CanDetach(apArbiter->GetArbiterType()))
          apArbiter->DetachAgent(spAgent);
        return BSContainer::kContinue;
      }
    };
    MovementControllerAI &rMovementController;
    const BSScrapArray<BSTTuple<unsigned int, unsigned int> > &rArbitersActiveInDescription;
    BSContainer::ForEachResult operator()(ActiveAgentSmartPtr &arAgent);
  };

  // src: PC_PDB_2019 0x1424f0130
  template <class MappingFunctorT, class ModifyFunctorT, class MappingElemT>
  bool ForEachArbiterMapping(
      MappingFunctorT &arMappingFunctor,
      ModifyFunctorT &arModifyFunctor,
      const BSScrapArray<MappingElemT> &arMappingArray) {
    for (unsigned int i = 0; i < arMappingArray.size; ++i) {
      unsigned int uiIndex = arMappingFunctor(arMappingArray.GetData()[i]);
      if (arModifyFunctor(spArbitersA[uiIndex].Get()) == BSContainer::kStop)
        return false;
    }
    return true;
  }

  void *vtbl;
  char pad8[0x10 - 8];
  SmallArbiterArray spArbitersA;
};

// src: PC_PDB_2019 0x1424f1860
BSContainer::ForEachResult MovementControllerAI::KillAgentFunctor::operator()(ActiveAgentSmartPtr &arAgent) {
  DetachAgentFromArbiter detachAgent(arAgent.Get());
  rMovementController.ForEachArbiterMapping(TupleFirstIndexMapping_BSTTuple_u_int_u_int, detachAgent, rArbitersActiveInDescription);
  arAgent.ClearFlag();
  arAgent->Kill0();
  arAgent->Kill1();
  arAgent->Kill2();
  return BSContainer::kContinue;
}
}   // namespace ns_MovementControllerAI_KillAgentFunctor_operator_call
