// Functions of shared/ai/BGSProcedureStayAway in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x140027a80
namespace ns_BGSProcedureStayAwayExecState_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 (bound name)
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);
// A BSTArray on the heap with room reserved for some items.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct ReservedArray {
    explicit ReservedArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(T));
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A request for a path.  src: PC_PDB_2019 (class name)
class BSPathingRequest;
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer();
    T* pointer;
};

// The running state of one procedure in an actor's package tree.  src: PC_PDB_2019 (class name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
// Names the concrete type of an item.  src: PC_PDB_2019 (class name)
template <class T, class Base>
class BGSTypedItem : public Base {
};

// The state of a stay-away procedure: the distances to keep and the references to avoid.  src: PC_PDB_2019 (class
// name, field names)
class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureStayAwayExecState();
    virtual ~BGSProcedureStayAwayExecState();
    BSTSmartPointer<BSPathingRequest> spRequest;
    float fStayAwayDist;
    float fDestinationRadius;
    float fAvoidNodeRadius;
    // Handles (BSPointerHandle<TESObjectREFR>) of the references to avoid.  src: PC_PDB_2019 (field name)
    ReservedArray<uint32_t> AvoidRefsA;
    bool bQuiet;
    bool bFaceTarget;
};

BGSProcedureStayAwayExecState::BGSProcedureStayAwayExecState()
    : fStayAwayDist(512.0f), fDestinationRadius(256.0f), fAvoidNodeRadius(256.0f), AvoidRefsA(4), bQuiet(false),
      bFaceTarget(false)
{
}
}   // namespace ns_BGSProcedureStayAwayExecState_ctor

// @f4 0x140027b20
namespace ns_BGSProcedureStayAwayExecState_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Clear()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp)
        {
            if (pTemp->DecRef() == 0)
                delete pTemp;
        }
    }

    T* pObject;
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() {}
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

struct ObjectRefHandle;

class BGSProcedureStayAwayExecState : public BGSTypedItem<BGSProcedureStayAwayExecState, IProcedureTreeExecState>
{
public:
    virtual ~BGSProcedureStayAwayExecState();

    BSTSmartPointer<BSPathingRequest> spRequest;
    float fStayAwayDist;
    float fDestinationRadius;
    float fAvoidNodeRadius;
    BSTArray<ObjectRefHandle> AvoidRefsA;
    bool bQuiet;
    bool bFaceTarget;
};

// src: PC_PDB_2019 0x140027b20
BGSProcedureStayAwayExecState::~BGSProcedureStayAwayExecState()
{
    AvoidRefsA.Clear();
}
}   // namespace ns_BGSProcedureStayAwayExecState_dtor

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

// @f4 0x1400298d0
namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList
{
    UnkList() { unk18 = false; }

    UnkArray unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureStayAway : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureStayAway();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Create()
{
    return new BGSProcedureStayAway();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureStayAway_IProcedure_Create
