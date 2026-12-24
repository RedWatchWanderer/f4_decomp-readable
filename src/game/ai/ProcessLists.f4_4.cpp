// Functions of game/ai/ProcessLists in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x140f0e900
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ProcessLists_AreHostileActorsNear {
#define BSTARRAY_SPECIAL_MEMBERS
class Actor;
class TESObjectREFR;
inline bool IsBitSet(unsigned int auiFlags, unsigned int auiBit) {
  return ((auiFlags >> auiBit) & 1) != 0;
}

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0) {
      DeleteThis();
    }
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() {
    if (m_pObject) {
      m_pObject->DecRefCount();
    }
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject) {
        apObject->IncRefCount();
      }
      m_pObject = apObject;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
    return *this;
  }
  NiPointer &operator=(const NiPointer &arOther) {
    T *old = m_pObject;
    if (old != arOther.m_pObject) {
      if (arOther.m_pObject)
        arOther.m_pObject->IncRefCount();
      m_pObject = arOther.m_pObject;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};

class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  explicit BSPointerHandleSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle,
                                                                       *this);
  }
};
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};

template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *pCurrent;
  explicit BSTArrayIterator(T *p) : pCurrent(p) {}
  T &operator*() const { return *pCurrent; }
  BSTArrayIterator &operator++() {
    ++pCurrent;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &arOther) const {
    return pCurrent != arOther.pCurrent;
  }
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef BSTArrayIterator<T> Iterator;
  Iterator begin() { return Iterator(!size ? 0 : static_cast<T *>(data)); }
  Iterator end() { return Iterator(!size ? 0 : static_cast<T *>(data) + size); }
  T &operator[](unsigned int auiIndex) {
    return static_cast<T *>(data)[auiIndex];
  }
};

class AIProcess {
public:
  ActorHandle GetCommandingActor() const;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool GetInterior() const;
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
};
struct ActorMethods {
  void *referenceMethods[192];
  bool (*IsDead)(const Actor *, bool);
};
class Actor : public TESObjectREFR {
public:
  char refAndActorState[0x100];
  unsigned movementBits : 14;
  unsigned flyState : 3;
  char actorData[0x1cc];
  AIProcess *pCurrentProcess;
  bool IsDead(bool notEssential) const {
    return (*reinterpret_cast<const ActorMethods *const *>(this))
        ->IsDead(this, notEssential);
  }
  bool IsInCombatWithActor(Actor *) const;
  bool GetShouldAttackActor(Actor *, char);
};
extern Actor *pPlayer_2;
extern float fHostileActorInteriorDistance_uValue_str, fHostileActorExteriorDistance_uValue_str, fHostileFlyingActorExteriorDistance_uValue_str;
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  void Add(const T &item) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                         capacity, sizeof(T));
    if (index != UINT_MAX)
      new (static_cast<T *>(data) + index) T(item);
  }
};
class ProcessLists {
public:
  char processState[64];
  BSTArray<ActorHandle> HighActorHandleArray;
  bool AreHostileActorsNear(BSScrapArray<ActorHandle> *);
};
// src: PC_PDB_2019 0x140f0e900
bool ProcessLists::AreHostileActorsNear(
    BSScrapArray<ActorHandle> *apHostileActorArray) {
  float distance = pPlayer_2->GetInterior() ? fHostileActorInteriorDistance_uValue_str : fHostileActorExteriorDistance_uValue_str;
  float nearSquared = distance * distance;
  float flyingSquared = fHostileFlyingActorExteriorDistance_uValue_str * fHostileFlyingActorExteriorDistance_uValue_str;
  bool found = false;
  for (ActorHandle hActor : HighActorHandleArray) {
    NiPointer<Actor> spactor;
    ActorManager::GetSmartPointer(hActor, spactor);
    if (spactor && spactor != pPlayer_2 && !spactor->IsDead(false) &&
        !IsBitSet(spactor->iFormFlags, 11)) {
      if (spactor->pCurrentProcess) {
        BSPointerHandleSmartPointer<Actor> spcommanding(
            spactor->pCurrentProcess->GetCommandingActor());
        if (spcommanding)
          spactor = spcommanding;
      }
      float distSq = pPlayer_2->GetDistanceSqFromReference(spactor, false,
                                                               false, true);
      if (!(distSq > nearSquared) ||
          (spactor->flyState && spactor->flyState != 5 &&
           !(distSq > flyingSquared))) {
        if (spactor->IsInCombatWithActor(pPlayer_2) ||
            spactor->GetShouldAttackActor(pPlayer_2, -1)) {
          found = true;
          if (apHostileActorArray)
            apHostileActorArray->Add(hActor);
        }
      }
    }
  }
  return found;
}
}   // namespace ns_ProcessLists_AreHostileActorsNear
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f148f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator {
// src: PC_PDB_2019 0x140f148f0
#define BSTARRAY_SPECIAL_MEMBERS

class BSTempEffect : public NiRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& arSource) : m_pObject(arSource.m_pObject)
    {
        T* pObject = arSource.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    T* m_pObject;
};

typedef NiPointer<BSTempEffect> TempEffectPointer;

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<TempEffectPointer, BSTArrayHeapAllocator>::AppendTo<TempEffectPointer, BSTArrayHeapAllocator>(
    BSTArray<TempEffectPointer, BSTArrayHeapAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTArray_NiPointer_BSTempEffect_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
