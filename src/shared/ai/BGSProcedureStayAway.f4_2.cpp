// Functions of shared/ai/BGSProcedureStayAway in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include <new>

// @f4 0x140028070
namespace ns_BGSProcedureStayAwayExecState_GetClosestAvoidedRef {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class H> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class M>
bool BSPointerHandleManagerInterface<T, M>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESForm {
public:
  virtual ~TESForm();
  virtual void Unk001();
  virtual void Unk002();
  virtual void Unk003();
  virtual void Unk004();
  virtual void Unk005();
  virtual void Unk006();
  virtual void Unk007();
  virtual void Unk008();
  virtual void Unk009();
  virtual void Unk010();
  virtual void Unk011();
  virtual void Unk012();
  virtual void Unk013();
  virtual void Unk014();
  virtual void Unk015();
  virtual void Unk016();
  virtual void Unk017();
  virtual void Unk018();
  virtual void Unk019();
  virtual void Unk020();
  virtual void Unk021();
  virtual void Unk022();
  virtual void Unk023();
  virtual void Unk024();
  virtual void Unk025();
  virtual void Unk026();
  virtual void Unk027();
  virtual void Unk028();
  virtual void Unk029();
  virtual void Unk030();
  virtual void Unk031();
  virtual void Unk032();
  virtual void Unk033();
  virtual void Unk034();
  virtual void Unk035();
  virtual void Unk036();
  virtual void Unk037();
  virtual void Unk038();
  virtual void Unk039();
  virtual void Unk040();
  virtual void Unk041();
  virtual void Unk042();
  virtual void Unk043();
  virtual void Unk044();
  virtual void Unk045();
  virtual void Unk046();
  virtual void Unk047();
  virtual void Unk048();
  virtual void Unk049();
  virtual void Unk050();
  virtual void Unk051();
  virtual void Unk052();
  virtual void Unk053();
  virtual void Unk054();
  virtual void Unk055();
  virtual void Unk056();
  virtual void Unk057();
  virtual void Unk058();
  virtual void Unk059();
  virtual void Unk060();
  virtual void Unk061();
  virtual void Unk062();
  virtual void Unk063();
  virtual void Unk064();
  virtual void Unk065();
  virtual void Unk066();
  virtual void Unk067();
  virtual void Unk068();
  virtual void Unk069();
  virtual void Unk070();
  virtual void Unk071();
  virtual void Unk072();
  virtual void Unk073();
  virtual void Unk074();
  virtual void Unk075();
  virtual void Unk076();
  virtual void Unk077();
  virtual void Unk078();
  virtual void Unk079();
  virtual void Unk080();
  virtual void Unk081();
  virtual void Unk082();
  virtual void Unk083();
  virtual void Unk084();
  virtual void Unk085();
  virtual void Unk086();
  virtual void Unk087();
  virtual void Unk088();
  virtual void Unk089();
  virtual void Unk090();
  virtual void Unk091();
  virtual void Unk092();
  virtual void Unk093();
  virtual void Unk094();
  virtual void Unk095();
  virtual void Unk096();
  virtual void Unk097();
  virtual void Unk098();
  virtual void Unk099();
  virtual void Unk100();
  virtual void Unk101();
  virtual void Unk102();
  virtual void Unk103();
  virtual void Unk104();
  virtual void Unk105();
  virtual void Unk106();
  virtual void Unk107();
  virtual void Unk108();
  virtual void Unk109();
  virtual void Unk110();
  virtual void Unk111();
  virtual void Unk112();
  virtual void Unk113();
  virtual void Unk114();
  virtual void Unk115();
  virtual void Unk116();
  virtual void Unk117();
  virtual void Unk118();
  virtual void Unk119();
  virtual void Unk120();
  virtual void Unk121();
  virtual void Unk122();
  virtual void Unk123();
  virtual void Unk124();
  virtual void Unk125();
  virtual void Unk126();
  virtual void Unk127();
  virtual void Unk128();
  virtual void Unk129();
  virtual void Unk130();
  virtual void Unk131();
  virtual void Unk132();
  virtual void Unk133();
  virtual void Unk134();
  virtual void Unk135();
  virtual void Unk136();
  virtual void Unk137();
  virtual void Unk138();
  virtual void Unk139();
  virtual void Unk140();
  virtual void Unk141();
  virtual void Unk142();
  virtual void Unk143();
  virtual void Unk144();
  virtual void Unk145();
  virtual void Unk146();
  virtual void Unk147();
  virtual void Unk148();
  virtual void Unk149();
  virtual void Unk150();
  virtual void Unk151();
  virtual void Unk152();
  virtual void Unk153();
  virtual void Unk154();
  virtual void Unk155();
  virtual void Unk156();
  virtual void Unk157();
  virtual void Unk158();
  virtual void Unk159();
  virtual void Unk160();
  virtual void Unk161();
  virtual void Unk162();
  virtual void Unk163();
  virtual void Unk164();
  virtual void Unk165();
  virtual void Unk166();
  virtual void Unk167();
  virtual void Unk168();
  virtual void Unk169();
  virtual void Unk170();
  virtual void Unk171();
  virtual void Unk172();
  virtual void Unk173();
  virtual void Unk174();
  virtual void Unk175();
  virtual void Unk176();
  virtual void Unk177();
  virtual void Unk178();
  virtual void Unk179();
  virtual void Unk180();
  virtual void Unk181();
  virtual void Unk182();
  virtual void Unk183();
  virtual void Unk184();
  virtual void Unk185();
  virtual void Unk186();
  virtual void Unk187();
  virtual void Unk188();
  virtual void Unk189();
  virtual void Unk190();
  virtual void Unk191();
  bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
  void *sourceFiles;
  uint32_t formFlags;
  uint32_t formID;
  char pad18[8];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual bool IsDead(bool abNotEssential) const;
  bool IsDeadNT(bool abNotEssential) const throw() { return IsDead(abNotEssential); }
  float GetDistanceSqFromReference(const TESObjectREFR *apRef, bool abDisabled,
                                   bool abSameSpace,
                                   bool abDiffZHeight) const throw();
};

class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;
typedef BSPointerHandle<TESObjectREFR> RefrHandle;

extern const RefrHandle BSUntypedPointerHandle_21_5_hNull;
extern const float real_7f7fffff;

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin()  {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end()  {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
  void clear() {
    if (data)
      size = 0;
  }
  void RemoveAt(uint32_t auiIndex) {
    if (size == 1) {
      clear();
    } else {
      MoveItems(data, auiIndex, auiIndex + 1, size - auiIndex - 1, sizeof(T));
      --size;
    }
  }
};

class IProcedureTreeExecState {
public:
  virtual ~IProcedureTreeExecState();
};

template <class T, class Base> class BGSTypedItem : public Base {};

class BSPathingRequest;

class BGSProcedureStayAwayExecState
    : public BGSTypedItem<BGSProcedureStayAwayExecState,
                          IProcedureTreeExecState> {
protected:
  BSPathingRequest *spRequest;
  float fStayAwayDist;
  float fDestinationRadius;
  float fAvoidNodeRadius;
  BSTArray<RefrHandle> AvoidRefsA;
  bool bQuiet;
  bool bFaceTarget;

  RefrHandle GetClosestAvoidedRef(RefrHandle ahRef);
};

// src: PC_PDB_2019 0x140028070
RefrHandle BGSProcedureStayAwayExecState::GetClosestAvoidedRef(RefrHandle ahRef) {
  NiPointer<TESObjectREFR> spfromref;
  RefrHandles::GetSmartPointer(ahRef, spfromref);
  RefrHandle hClosest = BSUntypedPointerHandle_21_5_hNull;
  float fClosestDistSq = real_7f7fffff;
  uint32_t uiIndex = 0;
  for (RefrHandle href : AvoidRefsA) {
    NiPointer<TESObjectREFR> spref;
    RefrHandles::GetSmartPointer(href, spref);
    if (!spref || spref->IsDisabled() || spref->IsDeadNT(false)) {
      AvoidRefsA.RemoveAt(uiIndex);
      break;
    }
    float fDistSq = spref->GetDistanceSqFromReference(spfromref, false, false,
                                                      true);
    if (fDistSq < fClosestDistSq) {
      hClosest = href;
      fClosestDistSq = fDistSq;
    }
    ++uiIndex;
  }
  return hClosest;
}
}   // namespace ns_BGSProcedureStayAwayExecState_GetClosestAvoidedRef

// @f4 0x140028390
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BGSProcedureStayAwayExecState_CreateAvoidNodeArray {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template<class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* object) {
        if (m_pObject != object) {
            T* old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T* m_pObject;
};

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) ||
            (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

extern __declspec(thread) unsigned etMemContextS;
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];

struct AvoidFunctor {
  AvoidFunctor(BSTArrayHeapAllocator *allocator) : allocator(allocator) {
    vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
  }
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};

class BSPathingAvoidNode {
public:
  // A single-point obstacle leaves Point2 unused.
  NiPoint3 Point1, Point2;
  float fRadius, fCost;
  int eType;
  BSPathingAvoidNode(const NiPoint3 &pos, float radius, float cost)
      : Point1(pos), fRadius(radius), fCost(cost), eType(0) {}
};

struct AvoidNodeStorage : BSTArrayHeapAllocator, BSTArrayBase {};

class BSPathingAvoidNodeArray : public AvoidNodeStorage, public BSIntrusiveRefCounted {
public:
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  BSPathingAvoidNodeArray() { uiRefCount = 0; }
  void Reserve(unsigned count) {
    unsigned allocated = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    SetAllocSize(functor, allocated, count, sizeof(BSPathingAvoidNode));
  }
  void Add(const BSPathingAvoidNode& node) {
    unsigned allocated = capacity;
    AvoidFunctor functor(this);
    unsigned index = AddUninitialized(reinterpret_cast<const IAllocatorFunctor&>(functor),
                                      allocated, sizeof(node));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<BSPathingAvoidNode*>(data) + index) BSPathingAvoidNode(node);
  }
};

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x70; }
  ~MemoryContext() { etMemContextS = previous; }
};

struct ReferenceMethods {
  void* preceding[192];
  bool (*IsDead)(const TESObjectREFR*, bool);
};
static inline bool IsDead(const TESObjectREFR* ref) {
  const ReferenceMethods* methods = *reinterpret_cast<const ReferenceMethods* const*>(ref);
  return methods->IsDead(ref, false);
}
static inline bool HasFormFlag(const TESObjectREFR* ref, unsigned bit) {
  return ((ref->iFormFlags >> bit) & 1) != 0;
}
struct AvoidRefs : BSTArrayHeapAllocator, BSTArrayBase {
  struct IteratorBase { ~IteratorBase() {} };
  struct Iter : IteratorBase {
    ObjectRefHandle *ptr;
    explicit Iter(ObjectRefHandle* p) : ptr(p) {}
    bool operator!=(const Iter& rhs) const { return ptr != rhs.ptr; }
    Iter& operator++() { ++ptr; return *this; }
    ObjectRefHandle& operator*() const { return *ptr; }
  };
  Iter begin() { return Iter(!size ? nullptr : static_cast<ObjectRefHandle*>(data)); }
  Iter end() { return Iter(!size ? nullptr : static_cast<ObjectRefHandle*>(data) + size); }
  void Remove(unsigned i) {
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, i, i + 1, size - i - 1, sizeof(ObjectRefHandle));
      --size;
    }
  }
};
class BGSProcedureStayAwayExecState {
  void *vtable;
  void *spRequest;
  float fStayAwayDist, fDestinationRadius, fAvoidNodeRadius;
  AvoidRefs AvoidRefsA;

protected:
  BSPathingAvoidNodeArray *CreateAvoidNodeArray();
};
// src: PC_PDB_2019 0x140028390
BSPathingAvoidNodeArray *BGSProcedureStayAwayExecState::CreateAvoidNodeArray() {
  MemoryContext context;
  BSPathingAvoidNodeArray *nodes = new BSPathingAvoidNodeArray;
  nodes->Reserve(AvoidRefsA.size);
  unsigned index = 0;
  for (ObjectRefHandle iter : AvoidRefsA) {
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(iter, spref);
    TESObjectREFR *ref = spref.m_pObject;
    if (!ref || HasFormFlag(ref, 11) || IsDead(ref)) {
      AvoidRefsA.Remove(index);
      break;
    }
    const float cost = fAvoidNodeRadius * fAvoidNodeRadius;
    BSPathingAvoidNode avoidNode(ref->data.Location, fAvoidNodeRadius,
                                 cost > 100.0f ? cost : 100.0f);
    nodes->Add(avoidNode);
    ++index;
  }
  return nodes;
}
}   // namespace ns_BGSProcedureStayAwayExecState_CreateAvoidNodeArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
