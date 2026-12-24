// Functions of game/ai/combat/Hazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140fbad50
namespace ns_Hazard_Manager_RemoveAll {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
};

namespace Hazard
{
    class Manager
    {
    public:
    public:
        void RemoveAll();

    private:
        void RemoveAtChecked(uint32_t aiIndex);

        char pad00[8];
        BSTArrayHeapAllocator alloc;    // 0x08
        BSTArrayBase listSize;          // 0x18
    };
}

// src: PC_PDB_2019 0x140fbad50
void Hazard::Manager::RemoveAll()
{
    ScopedMemoryContext scope(0x5b);
    while (listSize.size != 0)
        RemoveAtChecked(0);
}
}   // namespace ns_Hazard_Manager_RemoveAll

// @f4 0x140fbade0
namespace ns_Hazard_Manager_Update_float {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm
{
public:
    virtual ~TESForm();

    bool IsCreated() const;
    bool IsDeleted() const { return (formFlags >> 5) & 1; }
    bool IsDisabled() const { return (formFlags >> 11) & 1; }

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

// TESObjectREFR::GetPersistFlagValue (not bound in the symbol map).
bool TESObjectREFR_GetRefPersists(TESObjectREFR* apRef);

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& arHandle);
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject)
        {
            T* pOld = pObject;
            if (apObject)
                apObject->IncRefCount();
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class HandleManager;

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it. This form clears a stale handle.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Fills the entry's place with the last one.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        uint32_t uiAfter = size - auiIndex - auiCount;
        if (uiAfter < uiMoveCount)
            uiMoveCount = uiAfter;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

class BSTSingletonSDMOpStaticBuffer
{
};

template <class T>
struct BSTSDMTraits
{
};

template <class Traits, class Policy>
class BSTSingletonSDMBase : public Traits, public Policy
{
};

// Layout as in the public modding-community headers: only empty bases. With two empty bases MSVC
// gives the singleton one byte, so listData lands at +0x08 as the pdb says.

template <class T, class Policy>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T>, Policy>
{
};

class Hazard : public TESObjectREFR
{
public:
    void Update(float afSecondsElapsed);

    class Manager : public BSTSingletonSDM<Manager, BSTSingletonSDMOpStaticBuffer>
    {
    public:
        void Update(float afSecondsElapsed);

        BSTArray<BSPointerHandle<Hazard>, BSTArrayHeapAllocator> listData;
    };
};

// src: PC_PDB_2019 0x140fbade0
void Hazard::Manager::Update(float afSecondsElapsed)
{
    for (uint32_t i = 0; i < listData.size; ++i)
    {
        NiPointer<Hazard> spref;
        BSPointerHandleManagerInterface<Hazard, HandleManager>::GetSmartPointer(listData[i], spref);
        if (spref)
        {
            if (!spref->IsDisabled() && !spref->IsDeleted())
                spref->Update(afSecondsElapsed);

            if (spref->IsDeleted() && !TESObjectREFR_GetRefPersists(spref))
            {
                if (spref->IsCreated())
                    DeferredDeleter::Add(spref->GetHandle());
                listData.RemoveFast(i, 1);
                --i;
            }
        }
        else
        {
            listData.RemoveFast(i, 1);
            --i;
        }
    }
}
}   // namespace ns_Hazard_Manager_Update_float

// @f4 0x140fbaf50
namespace ns_Hazard_Manager_CheckHazardLimit {
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x110 - 0x30];
};
class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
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
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface> class BSPointerHandleSmartPointer;
template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > aHandle) throw() {
    BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(aHandle, *this);
  }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BGSHazard {
public:
  char formState[0xc0];
  unsigned int uiLimit;
  float fRadius;
};
class ActorCause {
public:
  ActorHandle hActor;
};
class TESObjectCELL;
struct SpawnData {
  BGSHazard *pHazard;
  TESObjectCELL *pCell;
  NiPoint3 Location, ImpactNormal, ForwardVector;
  ActorCause *pActorCause;
};

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) throw() : current(p) {}
  T &operator*() const throw() { return *current; }
  BSTArrayIterator &operator++() throw() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const throw() { return current != other.current; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() throw() {
    T *first;
    if (!size)
      first = 0;
    else
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
};

extern Actor *TESObjectREFR_pPlayerRefr;

class Hazard : public TESObjectREFR {
public:
  char hazardState[8];
  unsigned int uiSourceActor;
  float fAge;
  char hazardData[0x130 - 0x120];
  BGSHazard *pHazardForm;
  char hazardTail[0x148 - 0x138];
  unsigned int uiFlags;
  void Kill() throw();
  bool GetFlag(unsigned bit) const throw() { return ((uiFlags >> bit) & 1) != 0; }
  typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > Handle;
  class Manager {
  public:
    void *singleton;
    BSTArray<Handle> listData;
    void CheckHazardLimit(const SpawnData &arSpawnData);
  };
};
typedef BSPointerHandleManagerInterface<Hazard, HandleManager> HazardHandleInterface;

// src: PC_PDB_2019 0x140fbaf50
void Hazard::Manager::CheckHazardLimit(const SpawnData &arSpawnData) {
  if (arSpawnData.pHazard->uiLimit && arSpawnData.pActorCause) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spsourceActor(
        arSpawnData.pActorCause->hActor);
    if (spsourceActor.m_pObject && spsourceActor.m_pObject == TESObjectREFR_pPlayerRefr) {
      unsigned int uiCount = 0;
      Hazard *pOldest = 0;
      for (Handle &hHazard : listData) {
        Handle hCopy = hHazard;
        NiPointer<Hazard> spHazard;
        HazardHandleInterface::GetSmartPointer(hCopy, spHazard);
        if (spHazard.m_pObject) {
          if (arSpawnData.pActorCause && arSpawnData.pActorCause->hActor.iBits == spHazard->uiSourceActor &&
              spHazard->pHazardForm == arSpawnData.pHazard && !spHazard->GetFlag(3)) {
            ++uiCount;
            if (!pOldest || spHazard->fAge > pOldest->fAge)
              pOldest = spHazard.m_pObject;
          }
        }
      }
      if (uiCount >= arSpawnData.pHazard->uiLimit && pOldest)
        pOldest->Kill();
    }
  }
}
}   // namespace ns_Hazard_Manager_CheckHazardLimit
